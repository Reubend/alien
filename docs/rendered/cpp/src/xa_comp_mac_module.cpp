// [Alien pure view (cpp) | 208 fns, 0 structs | 0 effectful]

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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] AlVal xa_mod_collect_typs_unqual(auto ks, auto unqual, auto modmap, auto acc);
[[nodiscard]] AlVal xa_mod_ret_result_p(auto t0, auto p0, auto env, auto tpset);
[[nodiscard]] AlVal xa_mod_result_tn(auto env);
[[nodiscard]] AlVal xa_mod_rw_where_cons(auto cs, auto tpset, auto env, auto acc);
[[nodiscard]] AlVal xa_mod_rw_type_all(auto ts, auto tpset, auto env, auto acc);
[[nodiscard]] AlVal xa_mod_rw_super_spec(auto spec, auto env);
[[nodiscard]] AlVal xa_mod_rw_super_list(auto es, auto env, auto acc);
[[nodiscard]] AlVal xa_mod_rw_super_entry(auto e, auto env);
[[nodiscard]] AlVal xa_mod_rw_impl_method(auto d, auto curmod, auto env, auto tdisp);
[[nodiscard]] AlVal xa_mod_rw_assoc_decl(auto e, auto curmod, auto env, auto tdisp);
[[nodiscard]] AlVal xa_mod_rw_assoc_bind(auto e, auto env);
[[nodiscard]] AlVal xa_mod_rw_cimpl_form(auto f, auto env);
[[nodiscard]] AlVal xa_mod_rw_pimpl_form(auto f, auto env);
[[nodiscard]] AlVal xa_mod_pimpl_tp_set(auto ps, auto acc);
[[nodiscard]] AlVal xa_mod_rw_pimpl_tps(auto ps, auto env, auto acc);
[[nodiscard]] AlVal xa_mod_ifm_types(auto ifm, auto acc);
[[nodiscard]] AlVal xa_expand_modules_with_mods_ext(auto forms, auto outer_types, auto seed_mods, auto tr_ifm, auto partial);
[[nodiscard]] AlVal xa_mod_chk_expr_loop(auto stk);
[[nodiscard]] AlVal xa_mod_decl_names(auto hn, auto f);
[[nodiscard]] AlVal xa_mod_trait_members(auto ms, auto acc);
[[nodiscard]] AlVal xa_mod_impl_members(auto xs, auto acc);
[[nodiscard]] AlVal xa_mod_chk_names_own(auto names, auto own);
[[nodiscard]] AlVal xa_mod_chk_mtop_members(auto hn, auto f);
[[nodiscard]] AlVal xa_tr_impl_helper_p(auto nm);
[[nodiscard]] AlVal xa_mod_chk_gen_collisions(auto forms, auto seen);
[[nodiscard]] AlVal xa_mod_gen_own_all(auto own, auto xs, auto rest);
[[nodiscard]] AlVal xa_mod_gen_own_rev(auto own, auto xs, auto acc);
[[nodiscard]] AlVal xa_mod_gen_units(auto stk, auto acc);
[[nodiscard]] AlVal xa_mod_gen_scan(auto rest, auto units, auto seen, auto pins, auto decls);
[[nodiscard]] AlVal xa_mod_gen_note_all(auto names, auto own, auto form, auto units, auto seen, auto pins, auto decls);
[[nodiscard]] AlVal xa_mod_gen_note(auto nm, auto own, auto form, auto units, auto seen, auto pins, auto decls);
[[nodiscard]] AlVal xa_mod_gen_scope(auto own);
[[nodiscard]] AlVal xa_mod_gen_decl_names(auto hn, auto f, auto decls);
[[nodiscard]] AlVal xa_mod_gen_sfields(auto hdr, auto r2, auto decls);
[[nodiscard]] AlVal xa_mod_gen_sure_type_p(auto x, auto hdr, auto decls);
[[nodiscard]] AlVal xa_mod_gen_builtin_type_p(auto s);
[[nodiscard]] AlVal xa_mod_gen_decls(auto forms, auto acc);
[[nodiscard]] AlVal xa_mod_chk_decl_members(auto hn, auto f, auto decls);
[[nodiscard]] AlVal xa_mod_chk_variant_members(auto vars, auto pfx);
[[nodiscard]] AlVal xa_mod_chk_no_slash_names(auto specs);
[[nodiscard]] AlVal xa_mod_gen_sure_fields(auto r2);
[[nodiscard]] AlVal xa_mod_gen_sym_in_p(auto s, auto xs);
[[nodiscard]] AlVal xa_mod_gen_variant_names(auto vars, auto acc);
[[nodiscard]] AlVal xa_mod_gen_same_p(auto a, auto b, auto pins);
[[nodiscard]] AlVal xa_mod_gen_canon(auto stk, auto acc, auto idmap, auto nid, auto pins);
[[nodiscard]] AlVal xa_mod_gen_pins(auto units, auto acc, auto decls);
[[nodiscard]] AlVal xa_mod_gen_pin_strs(auto strs, auto acc);
[[nodiscard]] AlVal xa_mod_gen_pin_walk(auto stk, auto acc);
[[nodiscard]] AlVal xa_mod_gen_pin_rec(auto its, auto d, auto rem);
[[nodiscard]] AlVal xa_mod_gen_pin_vec(auto v, auto i, auto n, auto rem);
[[nodiscard]] AlVal xa_mod_gen_pin_clauses(auto cls, auto d, auto rem);
[[nodiscard]] AlVal xa_def_hdr_name(auto hdr);
[[nodiscard]] AlVal xa_ta_sd_mark_nt(auto nm, auto nt_p, auto sdmap);
[[nodiscard]] AlVal xa_ta_exp_eval_at(auto texpr, auto submap, auto vis, auto sdmap, auto tamap, auto kstk, auto steps);
[[nodiscard]] AlVal xa_ta_exp_cont(auto val, auto sdmap, auto tamap, auto kstk, auto steps);
[[nodiscard]] AlVal xa_ta_unwrap_nt(auto ty, auto submap, auto nts);
[[nodiscard]] AlVal xa_ta_unwrap_nt_list(auto xs, auto submap, auto nts, auto acc);
[[nodiscard]] AlVal xa_ta_rw_some_inits(auto es, auto submap, auto sdmap, auto tamap, auto tlim, auto acc);
[[nodiscard]] AlVal xa_ta_rw_some_ents(auto bs, auto submap, auto sdmap, auto tamap, auto tlim, auto acc);
[[nodiscard]] AlVal xa_ta_rw_pat(auto pat, auto submap, auto sdmap, auto tamap, auto tlim);
[[nodiscard]] AlVal xa_ta_rw_pslots(auto slots, auto submap, auto sdmap, auto tamap, auto tlim, auto acc);
[[nodiscard]] AlVal xa_ta_rw_bnd_lhs(auto b, auto submap, auto sdmap, auto tamap, auto tlim);
[[nodiscard]] AlVal xa_ta_rw_need_let(auto args, auto kind, auto rest, auto stk);
[[nodiscard]] AlVal xa_ta_rw_expr_eval(auto expr, auto submap, auto sdmap, auto tamap, auto tlim, auto kstk);
[[nodiscard]] AlVal xa_ta_rw_expr_cont(auto val, auto submap, auto sdmap, auto tamap, auto tlim, auto kstk);
[[nodiscard]] AlVal xa_ta_rw_params(auto ps, auto submap, auto sdmap, auto tamap, auto tlim, auto acc);
[[nodiscard]] AlVal xa_expand_type_aliases_lim(auto forms, auto ifm, auto nodelim);
[[nodiscard]] AlVal xa_ta_expand_lim_d(auto forms, auto ifm, auto nodelim);
[[nodiscard]] AlVal xa_ta_chk_foreign_refined(auto low, auto ent);
[[nodiscard]] AlVal xa_ta_own_metas_d(auto forms, auto ifm);
[[nodiscard]] AlVal xa_ta_xif_expand_d(auto forms, auto ifm);
[[nodiscard]] AlVal xa_expand_macros_pre_b(auto forms00, auto nodelim);
[[nodiscard]] AlVal xa_expand_macros_post_b(auto pre, auto nodelim);

/// Merges local module type arities with unqualified imported exported types into one lookup map.
[[nodiscard]] AlVal xa_mod_all_types_env(auto env) {
  const auto typmap = al_nth(int64_t{2}, env);
  const auto unqual = al_nth(int64_t{4}, env);
  const auto modmap = al_nth(int64_t{6}, env);
  return xa_mod_collect_typs_unqual(
    xa_avl_keys_stk(al_list(unqual), nullptr),
    unqual,
    modmap,
    typmap
  );
}

/// Populates an AVL map with generic arities of all unqualified imported exported types.
[[nodiscard]] AlVal xa_mod_collect_typs_unqual(auto ks, auto unqual, auto modmap, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto tmod = al_head(al_tail(xa_avl_get(k, unqual)));
    const auto ar = xa_mod_exported_type_arity(tmod, k, modmap);
    if (!al_is_null(ar)) {
      return xa_mod_collect_typs_unqual(al_tail(ks), unqual, modmap, xa_avl_put(k, ar, acc));
    } else {
      return xa_mod_collect_typs_unqual(al_tail(ks), unqual, modmap, acc);
    }
  }
}

/// Resolves the declared generic type-parameter arity of a bare or alias-qualified type symbol in the
/// current module env.
[[nodiscard]] AlVal xa_mod_type_arity(auto t0, auto env) {
  if (al_is_null(al_is_sym(t0))) {
    return nullptr;
  } else {
    const auto nm = al_string_downcase(al_str(t0));
    const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
    if (sl < int64_t{0}) {
      const auto typmap = xa_mod_all_types_env(env);
      const auto thit = xa_avl_get(nm, typmap);
      if (!al_is_null(thit)) {
        return al_tail(thit);
      } else {
        const auto tophit = xa_avl_get(nm, xa_nth_safe(int64_t{12}, env));
        if (al_is_null(tophit)) {
          return nullptr;
        } else {
          return al_tail(tophit);
        }
      }
    } else {
      const auto pfx = al_sub(nm, int64_t{0}, sl);
      const auto mem = al_sub(nm, (sl + int64_t{1}), al_len(nm));
      const auto ahit = xa_avl_get(pfx, al_nth(int64_t{5}, env));
      if (al_is_null(ahit)) {
        return nullptr;
      } else {
        const auto rec = al_tail(ahit);
        const auto tm = al_nth(int64_t{0}, rec);
        if (al_is_null(xa_sb_has_p(mem, al_nth(int64_t{2}, rec))) ||
          al_is_null(xa_sb_has_p(mem, al_nth(int64_t{1}, rec)))) {
          return nullptr;
        } else {
          return xa_mod_exported_type_arity(tm, mem, al_nth(int64_t{6}, env));
        }
      }
    }
  }
}

/// Qualifies a `->` return annotation, distinguishing generic type args from `(Type (pred result ...))` refinements.
/// A compound head (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped
/// `pred` (`xa-ref-ret-pred-form-p`) is a refinement whose head keeps the parameters and `result` in scope too
/// (`xa-mod-rw-type-lex`): qualified with an empty scope, a parameter `lim` read by
/// `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`. A one-field `(record (:a Foo))` is no
/// `(T pred)` either: its field rewritten as a predicate expression, a parameter `Foo` hid the module type `m/Foo`. A type
/// application keeps that scope as well, so a container's element spec still reads a parameter `lim` in `-> (vec (i64 p
/// (funcall lim p)))`, and a container whose element types reach a spec (`xa-mod-ctr-spec-p`) is that type even when the
/// spec reads `result`: as a predicate, `(i64 p (> p (len result)))` had its binder `p` qualified like a module helper.
[[nodiscard]] AlVal xa_mod_rw_ret_sig(auto rawret, auto lex, auto env) {
  const auto typmap = xa_mod_all_types_env(env);
  const auto fntps = xa_nth_safe(int64_t{11}, env);
  if (al_is_pair(rawret) &&
    al_truthy(xa_proper_list_p(rawret)) &&
    al_is_pair(al_tail(rawret)) &&
    al_is_null(al_tail(al_tail(rawret)))) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_nth(int64_t{1}, rawret);
    const auto rlex = xa_avl_put("result", true, lex);
    const auto res_is_tp = ((!al_is_null(fntps)) && (!(al_is_null(xa_sb_has_p("result", fntps)))));
    const auto ment_res = al_and(al_is_null(res_is_tp), [&]() -> AlVal { return xa_ret_mentions_result_p(p0); });
    if (al_is_pair(t0) && al_truthy(xa_ref_ret_pred_form_p(p0, xa_mod_result_tn(env), fntps))) {
      return al_list(xa_mod_rw_type_lex(t0, fntps, env, rlex), xa_mod_rw_expr(p0, rlex, env));
    } else if (al_truthy(xa_mod_ret_result_p(t0, p0, env, fntps))) {
      return al_list(xa_mod_rw_type(t0, fntps, env), xa_mod_rw_expr(p0, rlex, env));
    } else if (al_is_null(al_is_pair(p0))) {
      return xa_mod_rw_type(rawret, fntps, env);
    } else if (al_is_sym(t0)) {
      const auto ts = al_string_downcase(al_str(t0));
      if (al_truthy(xa_xif_lenvec_ret_p(rawret)) ||
        al_truthy(xa_str_in(ts, "values", "fn", "struct", "?", "tuple", "record", "!record"))) {
        return xa_mod_rw_type_lex(
          rawret,
          fntps,
          env,
          al_if(al_truthy(xa_str_in(ts, "values", "?", "record", "!record")), [&]() { return rlex; }, [&]() { return nullptr; })
        );
      } else {
        const auto ar = xa_mod_type_arity(t0, env);
        if (((!al_is_null(ar)) && al_equal(ar, int64_t{1}) && al_is_null(ment_res)) ||
          (al_truthy(xa_str_in(ts, "list", "vec", "pvec", "!vec", "future", "pid")) &&
            al_is_null(ment_res) &&
            al_is_null(xa_ret_pred_head_ctx_p(p0, al_list(al_sym("env"), env)))) ||
          al_truthy(xa_mod_ctr_spec_p(rawret, fntps, env))) {
          return xa_mod_rw_type_lex(rawret, fntps, env, rlex);
        } else {
          return al_list(xa_mod_rw_type(t0, fntps, env), xa_mod_rw_expr(p0, rlex, env));
        }
      }
    } else {
      return al_list(xa_mod_rw_type(t0, fntps, env), xa_mod_rw_expr(p0, rlex, env));
    }
  } else {
    return xa_mod_rw_type_lex(rawret, fntps, env, xa_avl_put("result", true, lex));
  }
}

/// True when the `result` of a two-element `(T result)` return is its predicate rather than a type argument, as
/// alien-eval's `xae-mod-rw-ret-sig` reads it: `T` is a template hole or a symbol heading no wrapper or compound type,
/// and neither a type parameter nor a 0-arity type the module sees is named `result`, the one type a bare `result` can
/// stand for. Qualified as a type, `-> (Port result)` beside an imported `(Result a e)` became `(Port r/result)`.
[[nodiscard]] AlVal xa_mod_ret_result_p(auto t0, auto p0, auto env, auto tpset) {
  return al_and(
    al_is_sym(p0),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_ref_low2(p0), "result"),
        [&]() -> AlVal {
          return al_and(
            al_or(
              xa_mtp_hole_p(t0),
              [&]() -> AlVal {
                return (al_is_sym(t0) &&
                  (!al_is_null(t0)) &&
                  al_is_null(xa_str_in(
                    xa_ref_low(t0),
                    "values",
                    "fn",
                    "function",
                    "struct",
                    "?",
                    "tuple",
                    "record",
                    "!record"
                  )));
              }
            ),
            [&]() -> AlVal {
              return (al_is_null(xa_sb_has_p("result", tpset)) &&
                (!(al_equal(xa_mod_type_arity(p0, env), int64_t{0}))));
            }
          );
        }
      );
    }
  );
}

/// The type arities `xa-ref-ret-pred-form-p` reads for a module or template return: `result` at arity 0 when a 0-arity
/// type of that name is in scope (`xa-mod-type-arity`), else none. Read with none, a compound-head `((? Port) result)` or
/// `((record ...) result)` beside a 0-arity `Result` compiled as a refinement inside a module, while the same return at
/// top level is the invalid type it spells.
[[nodiscard]] AlVal xa_mod_result_tn(auto env) {
  if (al_equal(xa_mod_type_arity(al_sym("result"), env), int64_t{0})) {
    return xa_avl_put("result", int64_t{0}, nullptr);
  } else {
    return nullptr;
  }
}

/// Qualifies field type annotations on a `struct`/`defstruct` or ADT variant while preserving generic type parameters.
/// Extra spec elements and an improper tail are kept verbatim, so the field validator still rejects them after expansion.
[[nodiscard]] AlVal xa_mod_rw_struct_fields(auto fields, auto tpset, auto env, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else if (!al_is_pair(fields)) {
    return xa_rev_prepend(acc, fields);
  } else {
    const auto sp = al_head(fields);
    if (al_is_pair(sp) && al_is_pair(al_tail(sp))) {
      return xa_mod_rw_struct_fields(
        al_tail(fields),
        tpset,
        env,
        al_cons(al_cons(al_head(sp), al_cons(xa_mod_rw_type_lex(al_nth(int64_t{1}, sp), tpset, env, xa_mod_field_lex(sp)), xa_mod_rw_field_tail(sp, env))), acc)
      );
    } else {
      return xa_mod_rw_struct_fields(al_tail(fields), tpset, env, al_cons(sp, acc));
    }
  }
}

/// Qualifies ADT variant constructor names with the current module prefix, auto-promotes bare 0-arity type
/// fields in the module's scope before qualifying each variant's field types, and keeps malformed variants
/// and an improper variant tail verbatim for the post-expansion `data` validator.
[[nodiscard]] AlVal xa_mod_rw_data_vars(auto vars, auto curmod, auto alltyps, auto tpset, auto env, auto acc) {
  if (al_is_null(vars)) {
    return al_reverse(acc);
  } else if (!al_is_pair(vars)) {
    return xa_rev_prepend(acc, vars);
  } else {
    const auto v = al_head(vars);
    if (al_is_sym(v)) {
      const auto vn = al_string_downcase(al_str(v));
      const auto nv = al_if(al_is_null(curmod), [&]() { return v; }, [&]() { return al_sym(al_cat(curmod, al_cat("/", vn))); });
      return xa_mod_rw_data_vars(al_tail(vars), curmod, alltyps, tpset, env, al_cons(nv, acc));
    } else if (al_is_pair(v)) {
      const auto vn = al_string_downcase(al_str(al_head(v)));
      const auto nv = al_if(al_is_null(curmod), [&]() { return al_head(v); }, [&]() { return al_sym(al_cat(curmod, al_cat("/", vn))); });
      const auto fspecs = xa_mac_rewrite_fields_type_promote(al_tail(v), alltyps, tpset, nullptr);
      const auto rfs = xa_mod_rw_struct_fields(fspecs, tpset, env, nullptr);
      return xa_mod_rw_data_vars(
        al_tail(vars),
        curmod,
        alltyps,
        tpset,
        env,
        al_cons(al_cons(nv, rfs), acc)
      );
    } else {
      return xa_mod_rw_data_vars(al_tail(vars), curmod, alltyps, tpset, env, al_cons(v, acc));
    }
  }
}

/// Qualifies a top-level `struct`/`data` header symbol (or generic `(Name T...)` head) with the current module prefix.
[[nodiscard]] AlVal xa_mod_rw_top_hdr(auto hdr, auto curmod) {
  if (al_is_null(curmod)) {
    return hdr;
  } else if (al_is_sym(hdr)) {
    return al_sym(al_cat(curmod, al_cat("/", al_string_downcase(al_str(hdr)))));
  } else {
    return al_cons(al_sym(al_cat(curmod, al_cat("/", al_string_downcase(al_str(al_head(hdr)))))), al_tail(hdr));
  }
}

/// Attaches a function-scoped type-parameter set to slot 11 of a module rewrite environment so `tparams` stay unprefixed.
[[nodiscard]] AlVal xa_mod_env_with_tpset(auto env, auto tpset) {
  return al_list(
    xa_nth_safe(int64_t{0}, env),
    xa_nth_safe(int64_t{1}, env),
    xa_nth_safe(int64_t{2}, env),
    xa_nth_safe(int64_t{3}, env),
    xa_nth_safe(int64_t{4}, env),
    xa_nth_safe(int64_t{5}, env),
    xa_nth_safe(int64_t{6}, env),
    xa_nth_safe(int64_t{7}, env),
    xa_nth_safe(int64_t{8}, env),
    xa_nth_safe(int64_t{9}, env),
    xa_nth_safe(int64_t{10}, env),
    tpset,
    xa_nth_safe(int64_t{12}, env),
    xa_nth_safe(int64_t{13}, env)
  );
}

/// Resolves the trait names of one `(a Ord ...)` constrained type parameter of a `def` header in the module's
/// scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
[[nodiscard]] AlVal xa_mod_rw_hdr_tnames(auto ts, auto env, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else if (!al_is_pair(ts)) {
    return xa_rev_prepend(acc, ts);
  } else {
    return xa_mod_rw_hdr_tnames(
      al_tail(ts),
      env,
      al_cons(al_if(al_is_sym(al_head(ts)), [&]() { return xa_mod_rw_sym(al_head(ts), nullptr, nullptr, env); }, [&]() { return al_head(ts); }), acc)
    );
  }
}

/// Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched.
[[nodiscard]] AlVal xa_mod_rw_hdr_tcon(auto p, auto env) {
  if (al_is_pair(p) &&
    al_truthy(xa_proper_list_p(p)) &&
    al_is_sym(al_head(p)) &&
    al_is_pair(al_tail(p))) {
    return al_cons(al_head(p), xa_mod_rw_hdr_tnames(al_tail(p), env, nullptr));
  } else {
    return p;
  }
}

/// Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none.
[[nodiscard]] AlVal xa_mod_rw_hdr_tcons(auto ps, auto env, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (!al_is_pair(ps)) {
    return xa_rev_prepend(acc, ps);
  } else if (al_truthy(xa_trmp_kw_p(al_head(ps)))) {
    return xa_rev_prepend(
      acc,
      al_cons(al_head(ps), xa_mod_rw_where_cons(
        al_tail(ps),
        xa_mod_pimpl_tp_set(al_reverse(acc), xa_nth_safe(int64_t{11}, env)),
        env,
        nullptr
      ))
    );
  } else {
    return xa_mod_rw_hdr_tcons(
      al_tail(ps),
      env,
      al_cons(xa_mod_rw_hdr_tcon(al_head(ps), env), acc)
    );
  }
}

/// Resolves the Wave-T15 `:where` constraints of a generic header in the module's scope: each trait name, and
/// the associated type names and types of their arguments, with the header's own type parameters `tpset` kept.
[[nodiscard]] AlVal xa_mod_rw_where_cons(auto cs, auto tpset, auto env, auto acc) {
  if (al_is_null(al_is_pair(cs))) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cs);
    return xa_mod_rw_where_cons(
      al_tail(cs),
      tpset,
      env,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_trmp_eq_con_p(c))) {
          return al_cons(al_head(c), xa_mod_rw_type_all(al_tail(c), tpset, env, nullptr));
        } else if (al_is_pair(c) &&
          al_truthy(xa_proper_list_p(c)) &&
          al_is_sym(al_head(c)) &&
          (!al_is_null(al_head(c)))) {
          return al_cons(xa_mod_rw_sym(al_head(c), nullptr, nullptr, env), xa_mod_rw_type_all(al_tail(c), tpset, env, nullptr));
        } else {
          return c;
        }
      }(), acc)
    );
  }
}

/// Qualifies every type of a list in the module's scope.
[[nodiscard]] AlVal xa_mod_rw_type_all(auto ts, auto tpset, auto env, auto acc) {
  if (al_is_null(al_is_pair(ts))) {
    return al_reverse(acc);
  } else {
    return xa_mod_rw_type_all(
      al_tail(ts),
      tpset,
      env,
      al_cons(xa_mod_rw_type(al_head(ts), tpset, env), acc)
    );
  }
}

/// Resolves the trait constraints of a definition header before it is qualified.
[[nodiscard]] AlVal xa_mod_rw_def_hdr_cons(auto hdr, auto env) {
  if (al_is_pair(hdr) && al_truthy(xa_proper_list_p(hdr)) && al_is_sym(al_head(hdr))) {
    return al_cons(al_head(hdr), xa_mod_rw_hdr_tcons(al_tail(hdr), env, nullptr));
  } else {
    return hdr;
  }
}

/// Rewrites a `def`/`defun` form: qualifies its name, marks non-exported module defs `defun-local`, and
/// qualifies signature/body.
[[nodiscard]] AlVal xa_mod_rw_def_form(auto f, auto env) {
  const auto curmod = al_nth(int64_t{0}, env);
  const auto hn = al_string_downcase(al_str(al_head(f)));
  const auto hdr = al_nth(int64_t{1}, f);
  const auto isgen = al_is_pair(hdr);
  const auto hinfo = al_if(al_truthy(isgen), [&]() { return xa_parse_fn_hdr(hdr, "Function error"); }, [&]() { return nullptr; });
  const auto lowfn = al_if(al_truthy(isgen), [&]() { return al_nth(int64_t{0}, hinfo); }, [&]() { return al_string_downcase(al_str(hdr)); });
  const auto nhdr = xa_mod_rw_top_hdr(xa_mod_rw_def_hdr_cons(hdr, env), curmod);
  const auto env1 = al_if(al_truthy(isgen), [&]() { return xa_mod_env_with_tpset(env, xa_str_list_to_avl(al_nth(int64_t{2}, hinfo), nullptr)); }, [&]() { return env; });
  const auto expmap = al_if(al_is_null(curmod), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(xa_avl_get(curmod, al_nth(int64_t{6}, env)))); });
  const auto isloc = (al_equal(hn, "def-") ||
    al_equal(hn, "defun-local") ||
    ((!al_is_null(curmod)) && al_is_null(xa_sb_has_p(lowfn, expmap))));
  const auto outhd = (al_truthy(isloc) ? al_sym("defun-local") : al_sym("defun"));
  const auto pr = xa_mod_rw_params(al_nth(int64_t{2}, f), nullptr, env1);
  const auto nparams = al_nth(int64_t{0}, pr);
  const auto lex0 = al_nth(int64_t{1}, pr);
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
  const auto hasret = al_nth(int64_t{0}, sig);
  const auto nret = al_if(al_truthy(hasret), [&]() { return xa_mod_rw_ret_sig(al_nth(int64_t{1}, sig), lex0, env1); }, [&]() { return nullptr; });
  const auto hascap = al_nth(int64_t{2}, sig);
  const auto rawcap = al_nth(int64_t{3}, sig);
  const auto nbody = xa_mod_rw_contracts_body(al_nth(int64_t{4}, sig), lex0, env1, nullptr);
  const auto withcap = al_if(al_truthy(hascap), [&]() { return al_cons(rawcap, nbody); }, [&]() { return nbody; });
  const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(nret, withcap)); }, [&]() { return withcap; });
  return al_cons(outhd, al_cons(nhdr, al_cons(nparams, nrest)));
}

/// Copies module type-arity entries into a temporary `__typ_decl:` AVL table for `xa-mac-struct-fields-in-with`.
[[nodiscard]] AlVal xa_mod_put_tdecls(auto ks, auto typmap, auto stbl) {
  if (al_is_null(ks)) {
    return stbl;
  } else {
    const auto k = al_head(ks);
    const auto thit = xa_avl_get(k, typmap);
    const auto ar = al_if(al_is_null(thit), [&]() { return int64_t{0}; }, [&]() { return al_tail(thit); });
    return xa_mod_put_tdecls(
      al_tail(ks),
      typmap,
      xa_avl_put(al_cat("__typ_decl:", k), al_list(true, ar, nullptr), stbl)
    );
  }
}

/// Collects `defmacro` parameter names (including dotted rest args, ignoring `&rest`) into the macro's lexical scope.
[[nodiscard]] AlVal xa_mod_mac_param_lex(auto ps, auto lex) {
  if (al_is_null(ps)) {
    return lex;
  } else if (al_is_sym(ps)) {
    return xa_avl_put(al_string_downcase(al_str(ps)), true, lex);
  } else if (al_is_pair(ps)) {
    const auto p = al_head(ps);
    if (al_is_sym(p) && al_is_null(al_equal(al_string_downcase(al_str(p)), "&rest"))) {
      return xa_mod_mac_param_lex(al_tail(ps), xa_avl_put(al_string_downcase(al_str(p)), true, lex));
    } else {
      return xa_mod_mac_param_lex(al_tail(ps), lex);
    }
  } else {
    return lex;
  }
}

/// the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies
[[nodiscard]] AlVal xa_mod_env_mt(auto env) {
  return al_list(
    al_nth(int64_t{0}, env),
    al_nth(int64_t{1}, env),
    al_nth(int64_t{2}, env),
    al_nth(int64_t{3}, env),
    al_nth(int64_t{4}, env),
    al_nth(int64_t{5}, env),
    al_nth(int64_t{6}, env),
    true,
    al_nth(int64_t{8}, env),
    al_nth(int64_t{9}, env),
    al_nth(int64_t{10}, env),
    xa_nth_safe(int64_t{11}, env),
    xa_nth_safe(int64_t{12}, env),
    xa_nth_safe(int64_t{13}, env)
  );
}

/// names of the module's function definitions that some flowing position names (they get a macro-time copy)
[[nodiscard]] AlVal xa_mfl_copyset(auto forms, auto fv, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto fn0 = al_if((al_is_pair(f) && al_is_pair(al_tail(f))), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
    return xa_mfl_copyset(
      al_tail(forms),
      fv,
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          al_is_sym(al_head(f)) &&
          (!al_is_null(fn0)) &&
          al_is_pair(al_tail(al_tail(f))) &&
          al_truthy([&]() -> AlVal {
            const auto hn = al_string_downcase(al_str(al_head(f)));
            return (al_equal(hn, "def") ||
              al_equal(hn, "defun") ||
              al_equal(hn, "def-") ||
              al_equal(hn, "defun-local"));
          }()) &&
          (!(al_is_null(xa_sb_has_p(al_string_downcase(al_str(fn0)), fv))))) {
          return xa_avl_put(al_string_downcase(al_str(fn0)), true, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name
[[nodiscard]] AlVal xa_mod_rw_def_copy(auto f, auto env) {
  const auto curmod = al_nth(int64_t{0}, env);
  const auto hdr = al_nth(int64_t{1}, f);
  const auto fn0 = xa_def_hdr_name(hdr);
  const auto lowfn = al_if(al_is_null(fn0), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(fn0)); });
  if ((!al_is_null(curmod)) &&
    (!al_is_null(fn0)) &&
    (!(al_is_null(xa_sb_has_p(lowfn, al_nth(int64_t{10}, env)))))) {
    const auto mhsym = al_sym(al_cat("__xa_mh_", lowfn));
    const auto mhhdr = al_if(al_is_pair(hdr), [&]() { return al_cons(mhsym, al_tail(hdr)); }, [&]() { return mhsym; });
    const auto cf = xa_mod_rw_def_form(
      al_cons(al_head(f), al_cons(mhhdr, al_tail(al_tail(f)))),
      xa_mod_env_mt(env)
    );
    return al_cons(al_sym("defun-local"), al_tail(cf));
  } else {
    return nullptr;
  }
}

/// Qualifies a `defmacro` name and rewrites its body in macro-time hygiene mode (`xa-mod-env-mt`).
[[nodiscard]] AlVal xa_mod_rw_defmacro_form(auto f, auto env) {
  if (al_is_null(xa_proper_list_p(f)) ||
    (xa_list_len(f) < int64_t{4}) ||
    al_is_null(al_is_sym(al_nth(int64_t{1}, f)))) {
    throw std::runtime_error(al_str("Malformed defmacro: expected (defmacro name (params...) body...)"));
  } else {
    const auto curmod = al_nth(int64_t{0}, env);
    const auto fnm = al_nth(int64_t{1}, f);
    const auto lowfn = al_string_downcase(al_str(fnm));
    const auto nfnm = al_if(al_is_null(curmod), [&]() { return fnm; }, [&]() { return al_sym(al_cat(curmod, al_cat("/", lowfn))); });
    const auto ps = al_nth(int64_t{2}, f);
    const auto lex0 = xa_mod_mac_param_lex(ps, nullptr);
    const auto env2 = [&]() -> AlVal {
      if (al_is_null(curmod) &&
        al_is_null(al_nth(int64_t{4}, env)) &&
        al_is_null(al_nth(int64_t{5}, env))) {
        return env;
      } else {
        return xa_mod_env_mt(env);
      }
    }();
    const auto nbody = xa_mod_rw_exprs_rev(al_tail(al_tail(al_tail(f))), lex0, env2, nullptr);
    return al_cons(al_sym("defmacro"), al_cons(nfnm, al_cons(ps, nbody)));
  }
}

/// Qualifies the name a `trait` declaration binds inside a module (`Ord` -> `m/Ord`). A declared name is a
/// binder, never a reference, so a `/` written by hand is rejected with the trait pass's own diagnostic: a
/// qualified binder would otherwise claim a name another module owns.
[[nodiscard]] AlVal xa_mod_rw_trait_name(auto s, auto curmod) {
  const auto nm = al_string_downcase(al_str(s));
  if (al_string_find(nm, "/", int64_t{0}) >= int64_t{0}) {
    throw std::runtime_error(al_str(al_cat("Trait error: invalid trait name ", nm)));
  } else if (al_is_null(curmod)) {
    return al_sym(nm);
  } else {
    return al_sym(al_cat(curmod, al_cat("/", nm)));
  }
}

/// Qualifies a method name a `trait` or `impl` block declares inside a module (`cmp` -> `m/cmp`). An impl of
/// another module's trait defines its methods under the module writing it, which is what keeps each impl body
/// with the privacy of its own module; a `/` written by hand is rejected as in a trait declaration.
[[nodiscard]] AlVal xa_mod_rw_method_name(auto s, auto curmod, auto tdisp) {
  const auto nm = al_string_downcase(al_str(s));
  if (al_string_find(nm, "/", int64_t{0}) >= int64_t{0}) {
    throw std::runtime_error(al_str(al_cat("Trait error: invalid method name ", al_cat(nm, al_cat(" in trait ", tdisp)))));
  } else if (al_is_null(curmod)) {
    return al_sym(nm);
  } else {
    return al_sym(al_cat(curmod, al_cat("/", nm)));
  }
}

/// Collects the type-parameter names of a `(Name a)` trait header into a lexical set, so the trait's own type
/// parameter stays unqualified in every method signature.
[[nodiscard]] AlVal xa_mod_tp_set(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return acc;
  } else {
    return xa_mod_tp_set(
      al_tail(ps),
      al_if(al_is_sym(al_head(ps)), [&]() { return xa_avl_put(al_string_downcase(al_str(al_head(ps))), true, acc); }, [&]() { return acc; })
    );
  }
}

/// Qualifies the `requires` / `ensures` / `decreases` clauses that may follow a trait method's signature (no body
/// follows them, so unlike a function's contracts every remaining clause is one).
[[nodiscard]] AlVal xa_mod_rw_trait_ctrs(auto cs, auto lex, auto env, auto acc) {
  if (al_is_null(al_is_pair(cs))) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cs);
    if (al_is_pair(c) && al_is_sym(al_head(c)) && al_truthy(xa_proper_list_p(c))) {
      const auto elex = al_if(al_equal(al_string_downcase(al_str(al_head(c))), "ensures"), [&]() { return xa_avl_put("result", true, lex); }, [&]() { return lex; });
      return xa_mod_rw_trait_ctrs(
        al_tail(cs),
        lex,
        env,
        al_cons(al_cons(al_head(c), xa_mod_rw_exprs(al_tail(c), elex, env)), acc)
      );
    } else {
      return xa_mod_rw_trait_ctrs(al_tail(cs), lex, env, al_cons(c, acc));
    }
  }
}

/// Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
/// the trait validator to report. The return goes through `xa-mod-rw-ret-sig`, as an impl method's does: read as a
/// plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became `m/pos-p`, and every
/// impl was rejected for returning a different type.
[[nodiscard]] AlVal xa_mod_rw_trait_msig(auto rest, auto lex, auto env) {
  if (al_is_null((al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(al_str(al_head(rest)), "->") &&
    al_is_pair(al_tail(rest))))) {
    return rest;
  } else {
    const auto nret = xa_mod_rw_ret_sig(al_nth(int64_t{1}, rest), lex, env);
    const auto tail = al_tail(al_tail(rest));
    const auto has = al_and(al_is_pair(tail), [&]() -> AlVal { return xa_tr_cap_spec_p(al_head(tail)); });
    const auto ctrs = xa_mod_rw_trait_ctrs(
      al_if(al_truthy(has), [&]() { return al_tail(tail); }, [&]() { return tail; }),
      lex,
      env,
      nullptr
    );
    const auto wcap = al_if(al_truthy(has), [&]() { return al_cons(al_head(tail), ctrs); }, [&]() { return ctrs; });
    return al_cons(al_head(rest), al_cons(nret, wcap));
  }
}

/// Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
/// module and every type and contract expression is resolved in the module's scope. A Wave-T11 default method
/// `(def le ((x a) (y a)) -> bool ...)` is qualified like an impl method, so the module prefix lands on the
/// method name (`m/le`, a real exported member) and never on the `def` keyword that heads the entry.
[[nodiscard]] AlVal xa_mod_rw_trait_method(auto m, auto curmod, auto tpset, auto env, auto tdisp) {
  if (al_is_null(xa_tr_chk_trait_entry(m, tdisp))) {
    return m;
  } else if (al_truthy(xa_mod_trait_def_entry_p(m))) {
    return xa_mod_rw_impl_method(m, curmod, xa_mod_env_with_tpset(env, tpset), tdisp);
  } else if (al_is_null(al_and(
    al_is_pair(m),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(m)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(m))),
            [&]() -> AlVal {
              return al_and(xa_proper_list_p(m), [&]() -> AlVal { return al_is_pair(al_tail(m)); });
            }
          );
        }
      );
    }
  ))) {
    return m;
  } else {
    const auto nm = xa_mod_rw_method_name(al_head(m), curmod, tdisp);
    const auto env1 = xa_mod_env_with_tpset(env, tpset);
    const auto pr = xa_mod_rw_params(al_nth(int64_t{1}, m), nullptr, env1);
    const auto nsig = xa_mod_rw_trait_msig(al_tail(al_tail(m)), al_nth(int64_t{1}, pr), env1);
    return al_cons(nm, al_cons(al_nth(int64_t{0}, pr), nsig));
  }
}

/// Qualifies every method declaration of one trait, parsing an optional `:super <spec>` clause rather than
/// mistaking the keyword's spec for a method declaration. The spec's trait names resolve in the module's own
/// scope, so `:super (Eq a)` written inside `(module m ...)` becomes `:super (m/Eq a)` and `:super (m1/Eq a)`
/// keeps the one canonical identity of the imported trait; `((Eq a) (Show a))` resolves each entry. Neither the
/// `:super` keyword nor any entry of its spec is ever qualified as a trait method.
[[nodiscard]] AlVal xa_mod_rw_trait_methods(auto ms, auto curmod, auto tpset, auto env, auto tdisp, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return al_reverse(acc);
  } else if (al_truthy(xa_tr_super_kw_p(al_head(ms))) && al_is_pair(al_tail(ms))) {
    return xa_mod_rw_trait_methods(
      al_tail(al_tail(ms)),
      curmod,
      tpset,
      env,
      tdisp,
      al_cons(xa_mod_rw_super_spec(al_nth(int64_t{1}, ms), env), al_cons(al_head(ms), acc))
    );
  } else if (al_truthy(xa_trmp_assoc_entry_p(al_head(ms)))) {
    return xa_mod_rw_trait_methods(
      al_tail(ms),
      curmod,
      tpset,
      env,
      tdisp,
      al_cons(xa_mod_rw_assoc_decl(al_head(ms), curmod, env, tdisp), acc)
    );
  } else {
    return xa_mod_rw_trait_methods(
      al_tail(ms),
      curmod,
      tpset,
      env,
      tdisp,
      al_cons(xa_mod_rw_trait_method(al_head(ms), curmod, tpset, env, tdisp), acc)
    );
  }
}

/// Resolves the trait names of a `:super` clause spec in the module's scope. A single `(Eq a)` entry and the
/// `((Eq a) (Show a))` list of several are told apart exactly as `xa-tr-split-super` tells them apart, by
/// whether the spec's first element is the trait name or a nested entry; a malformed spec is left for the
/// trait validator to report.
[[nodiscard]] AlVal xa_mod_rw_super_spec(auto spec, auto env) {
  if (al_is_null(al_and(al_is_pair(spec), [&]() -> AlVal { return xa_proper_list_p(spec); }))) {
    return spec;
  } else if (al_is_sym(al_head(spec))) {
    return xa_mod_rw_super_entry(spec, env);
  } else {
    return xa_mod_rw_super_list(spec, env, nullptr);
  }
}

/// Resolves each entry of a multi-supertrait `:super` spec.
[[nodiscard]] AlVal xa_mod_rw_super_list(auto es, auto env, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else if (!al_is_pair(es)) {
    return xa_rev_prepend(acc, es);
  } else {
    return xa_mod_rw_super_list(
      al_tail(es),
      env,
      al_cons(xa_mod_rw_super_entry(al_head(es), env), acc)
    );
  }
}

/// Resolves one `(Super a)` entry of a `:super` clause: only the trait name is qualified, the declaring trait's
/// own type parameter stays exactly as written.
[[nodiscard]] AlVal xa_mod_rw_super_entry(auto e, auto env) {
  if (al_is_pair(e) &&
    al_truthy(xa_proper_list_p(e)) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e)))) {
    return al_cons(xa_mod_rw_sym(al_head(e), nullptr, nullptr, env), al_tail(e));
  } else {
    return e;
  }
}

/// Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name` and
/// each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept private
/// and aliased exactly as a struct or a function of the same module is.
[[nodiscard]] AlVal xa_mod_rw_trait_form(auto f, auto env) {
  const auto curmod = al_nth(int64_t{0}, env);
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_truthy(xa_proper_list_p(f)) &&
      al_is_pair(hdr) &&
      al_truthy(xa_proper_list_p(hdr)) &&
      al_is_sym(al_head(hdr))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)"));
    }
  }();
  const auto tdisp = al_string_downcase(al_str(al_head(hdr)));
  const auto nname = xa_mod_rw_trait_name(al_head(hdr), curmod);
  const auto tpset = xa_mod_tp_set(al_tail(hdr), nullptr);
  const auto nms = xa_mod_rw_trait_methods(al_tail(al_tail(f)), curmod, tpset, env, tdisp, nullptr);
  return al_cons(al_head(f), al_cons(al_cons(nname, al_tail(hdr)), nms));
}

/// Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
/// module writing the impl, and its signature, contracts and body are resolved in that module's scope.
[[nodiscard]] AlVal xa_mod_rw_impl_method(auto d, auto curmod, auto env, auto tdisp) {
  if (al_is_null(al_and(
    al_is_pair(d),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(d)),
        [&]() -> AlVal {
          return al_and(
            xa_proper_list_p(d),
            [&]() -> AlVal {
              return al_and(
                xa_str_in(al_string_downcase(al_str(al_head(d))), "def", "defun", "def-", "defun-local"),
                [&]() -> AlVal {
                  return (al_is_pair(al_tail(d)) &&
                    al_is_sym(al_nth(int64_t{1}, d)) &&
                    (!(al_is_null(al_nth(int64_t{1}, d)))) &&
                    al_is_pair(al_tail(al_tail(d))));
                }
              );
            }
          );
        }
      );
    }
  ))) {
    return d;
  } else {
    const auto nm = xa_mod_rw_method_name(al_nth(int64_t{1}, d), curmod, tdisp);
    const auto pr = xa_mod_rw_params(al_nth(int64_t{2}, d), nullptr, env);
    const auto lex = al_nth(int64_t{1}, pr);
    const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(d))));
    const auto hasret = al_nth(int64_t{0}, sig);
    const auto nret = al_if(al_truthy(hasret), [&]() { return xa_mod_rw_ret_sig(al_nth(int64_t{1}, sig), lex, env); }, [&]() { return nullptr; });
    const auto hascap = al_nth(int64_t{2}, sig);
    const auto nbody = xa_mod_rw_contracts_body(al_nth(int64_t{4}, sig), lex, env, nullptr);
    const auto withcap = al_if(al_truthy(hascap), [&]() { return al_cons(al_nth(int64_t{3}, sig), nbody); }, [&]() { return nbody; });
    const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(nret, withcap)); }, [&]() { return withcap; });
    return al_cons(al_head(d), al_cons(nm, al_cons(al_nth(int64_t{0}, pr), nrest)));
  }
}

/// Qualifies every method of one impl block.
[[nodiscard]] AlVal xa_mod_rw_impl_methods(auto ds, auto curmod, auto env, auto tdisp, auto acc) {
  if (al_is_null(al_is_pair(ds))) {
    return al_reverse(acc);
  } else {
    return xa_mod_rw_impl_methods(
      al_tail(ds),
      curmod,
      env,
      tdisp,
      al_cons(al_if(al_truthy(xa_trmp_assoc_entry_p(al_head(ds))), [&]() { return xa_mod_rw_assoc_bind(al_head(ds), env); }, [&]() { return xa_mod_rw_impl_method(al_head(ds), curmod, env, tdisp); }), acc)
    );
  }
}

/// Qualifies a trait's `(:type Name Bound ...)` entry inside a module: the name becomes the member `m/Name` (the
/// spelling the module's type scope resolves `Name` to) and each bound resolves as a trait.
[[nodiscard]] AlVal xa_mod_rw_assoc_decl(auto e, auto curmod, auto env, auto tdisp) {
  if (al_truthy(xa_proper_list_p(e)) &&
    al_is_pair(al_tail(e)) &&
    al_is_sym(al_nth(int64_t{1}, e)) &&
    (!(al_is_null(al_nth(int64_t{1}, e))))) {
    return al_cons(al_head(e), al_cons(xa_mod_rw_method_name(al_nth(int64_t{1}, e), curmod, tdisp), xa_mod_rw_hdr_tnames(al_tail(al_tail(e)), env, nullptr)));
  } else {
    return e;
  }
}

/// Qualifies an impl's `(:type Name T)` binding: the name resolves as a type-scope member, `T` as a type (the
/// impl's own type parameters are already in the environment's type-parameter scope).
[[nodiscard]] AlVal xa_mod_rw_assoc_bind(auto e, auto env) {
  if (al_truthy(xa_proper_list_p(e)) &&
    al_equal(xa_list_len(e), int64_t{3}) &&
    al_is_sym(al_nth(int64_t{1}, e)) &&
    (!(al_is_null(al_nth(int64_t{1}, e))))) {
    return al_list(
      al_head(e),
      xa_mod_rw_sym(al_nth(int64_t{1}, e), xa_nth_safe(int64_t{11}, env), true, env),
      xa_mod_rw_type(al_nth(int64_t{2}, e), xa_nth_safe(int64_t{11}, env), env)
    );
  } else {
    return e;
  }
}

/// Qualifies an `(impl ...)` declaration, concrete or parameterized. The two spellings are told apart by the
/// one shared predicate Pass A uses (`xa-tr-pimpl-form-p`), so module flattening and trait lowering can never
/// disagree about which shape a form has.
[[nodiscard]] AlVal xa_mod_rw_impl_form(auto f, auto env) {
  if (al_truthy(xa_tr_pimpl_form_p(f))) {
    return xa_mod_rw_pimpl_form(f, env);
  } else {
    return xa_mod_rw_cimpl_form(f, env);
  }
}

/// Qualifies a concrete `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
/// declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps private),
/// and the target type through the same type scope every signature uses, so one `(trait, type)` pair names one
/// impl across the whole program wherever either side was declared.
[[nodiscard]] AlVal xa_mod_rw_cimpl_form(auto f, auto env) {
  const auto curmod = al_nth(int64_t{0}, env);
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_truthy(xa_proper_list_p(f)) &&
      al_is_pair(hdr) &&
      al_truthy(xa_proper_list_p(hdr)) &&
      al_is_sym(al_head(hdr)) &&
      al_is_pair(al_tail(hdr))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)"));
    }
  }();
  const auto tdisp = al_string_downcase(al_str(al_head(hdr)));
  const auto ntr = xa_mod_rw_sym(al_head(hdr), nullptr, nullptr, env);
  const auto ntys = xa_mod_rw_type_all(al_tail(hdr), nullptr, env, nullptr);
  const auto nds = xa_mod_rw_impl_methods(al_tail(al_tail(f)), curmod, env, tdisp, nullptr);
  return al_cons(al_head(f), al_cons(al_cons(ntr, ntys), nds));
}

/// Qualifies a parameterized `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` declaration, the
/// bare `(impl (a) ...)` spelling of an unconstrained parameter included. The impl's own type parameters are
/// put in scope first, so they stay unqualified in the target type and in every method signature, while each
/// constraint trait, the header trait and the target constructor resolve exactly as in a concrete impl. Before
/// Wave-T11 this form fell into the concrete shape check and failed any program that declared a module.
[[nodiscard]] AlVal xa_mod_rw_pimpl_form(auto f, auto env) {
  const auto curmod = al_nth(int64_t{0}, env);
  const auto tpsraw = al_nth(int64_t{1}, f);
  const auto hdr = al_nth(int64_t{2}, f);
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_truthy(xa_proper_list_p(f)) &&
      al_truthy(xa_proper_list_p(tpsraw)) &&
      al_truthy(xa_proper_list_p(hdr)) &&
      al_is_sym(al_head(hdr)) &&
      al_is_pair(al_tail(hdr))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)"));
    }
  }();
  const auto tpset = xa_mod_pimpl_tp_set(tpsraw, xa_nth_safe(int64_t{11}, env));
  const auto env1 = xa_mod_env_with_tpset(env, tpset);
  const auto tdisp = al_string_downcase(al_str(al_head(hdr)));
  const auto ntps = xa_mod_rw_pimpl_tps(tpsraw, env, nullptr);
  const auto ntr = xa_mod_rw_sym(al_head(hdr), nullptr, nullptr, env);
  const auto ntys = xa_mod_rw_type_all(al_tail(hdr), tpset, env1, nullptr);
  const auto nds = xa_mod_rw_impl_methods(al_tail(al_tail(al_tail(f))), curmod, env1, tdisp, nullptr);
  return al_cons(al_head(f), al_cons(ntps, al_cons(al_cons(ntr, ntys), nds)));
}

/// Collects the type-parameter names a parameterized impl declares, the bare `a` and the constrained
/// `(a Trait ...)` spellings alike, onto the enclosing type-parameter scope.
[[nodiscard]] AlVal xa_mod_pimpl_tp_set(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return acc;
  } else {
    return xa_mod_pimpl_tp_set(
      al_tail(ps),
      [&]() -> AlVal {
        const auto p = al_head(ps);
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

/// Resolves the trait names constraining each type parameter of a parameterized impl through the module's
/// scope (and the `:where` constraints after a keyword, as in a generic header), leaving a bare or malformed
/// parameter for the trait validator to report.
[[nodiscard]] AlVal xa_mod_rw_pimpl_tps(auto ps, auto env, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (!al_is_pair(ps)) {
    return xa_rev_prepend(acc, ps);
  } else if (al_truthy(xa_trmp_kw_p(al_head(ps)))) {
    return xa_rev_prepend(
      acc,
      al_cons(al_head(ps), xa_mod_rw_where_cons(
        al_tail(ps),
        xa_mod_pimpl_tp_set(al_reverse(acc), xa_nth_safe(int64_t{11}, env)),
        env,
        nullptr
      ))
    );
  } else {
    return xa_mod_rw_pimpl_tps(
      al_tail(ps),
      env,
      al_cons(xa_mod_rw_hdr_tcon(al_head(ps), env), acc)
    );
  }
}

/// Explicit-stack Pass 2 of module expansion returning `(rewritten-forms . top-unqual)`: flattens `module` bodies,
/// processes `import`s, emits helper copies, and qualifies forms while preserving top-level unqualified imports.
[[nodiscard]] AlVal xa_mod_rw_top_list_u(auto global_decls, auto partial, auto forms, auto env, auto stk, auto acc) {
  if (al_is_null(forms)) {
    if (al_is_null(stk)) {
      return al_cons(al_reverse(acc), al_nth(int64_t{4}, env));
    } else {
      const auto top = al_head(stk);
      return xa_mod_rw_top_list_u(
        global_decls,
        partial,
        al_tail(top),
        al_head(top),
        al_tail(stk),
        acc
      );
    }
  } else {
    const auto f = al_head(forms);
    const auto curmod = al_nth(int64_t{0}, env);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module")) {
        const auto mname = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
        const auto mrec = al_tail(xa_avl_get(mname, al_nth(int64_t{6}, env)));
        const auto mfl = xa_mfl_module(al_tail(al_tail(f)));
        const auto menv = al_list(
          mname,
          al_nth(int64_t{1}, mrec),
          al_nth(int64_t{2}, mrec),
          al_nth(int64_t{3}, mrec),
          nullptr,
          nullptr,
          al_nth(int64_t{6}, env),
          nullptr,
          al_tail(mfl),
          al_head(mfl),
          al_if(al_is_null(al_head(mfl)), [&]() { return nullptr; }, [&]() { return xa_mfl_copyset(al_tail(al_tail(f)), al_head(mfl), nullptr); }),
          nullptr,
          xa_nth_safe(int64_t{12}, env),
          xa_nth_safe(int64_t{13}, env)
        );
        return xa_mod_rw_top_list_u(
          global_decls,
          partial,
          al_tail(al_tail(f)),
          menv,
          al_cons(al_cons(env, al_tail(forms)), stk),
          acc
        );
      } else if (al_equal(hn, "import")) {
        const auto res = xa_mod_process_import(
          f,
          curmod,
          al_nth(int64_t{1}, env),
          al_nth(int64_t{4}, env),
          al_nth(int64_t{5}, env),
          al_nth(int64_t{6}, env),
          partial
        );
        const auto nenv = al_list(
          curmod,
          al_nth(int64_t{1}, env),
          al_nth(int64_t{2}, env),
          al_nth(int64_t{3}, env),
          al_head(res),
          al_tail(res),
          al_nth(int64_t{6}, env),
          nullptr,
          al_nth(int64_t{8}, env),
          al_nth(int64_t{9}, env),
          al_nth(int64_t{10}, env),
          xa_nth_safe(int64_t{11}, env),
          xa_nth_safe(int64_t{12}, env),
          xa_nth_safe(int64_t{13}, env)
        );
        return xa_mod_rw_top_list_u(global_decls, partial, al_tail(forms), nenv, stk, acc);
      } else if (al_equal(hn, "export")) {
        if (al_is_null(curmod)) {
          return xa_mod_rw_top_list_u(global_decls, partial, al_tail(forms), env, stk, al_cons(f, acc));
        } else {
          return xa_mod_rw_top_list_u(global_decls, partial, al_tail(forms), env, stk, acc);
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        const auto cp = xa_mod_rw_def_copy(f, env);
        return xa_mod_rw_top_list_u(
          global_decls,
          partial,
          al_tail(forms),
          env,
          stk,
          al_if(al_is_null(cp), [&]() { return al_cons(xa_mod_rw_def_form(f, env), acc); }, [&]() { return al_cons(cp, al_cons(xa_mod_rw_def_form(f, env), acc)); })
        );
      } else if (al_equal(hn, "trait")) {
        return xa_mod_rw_top_list_u(
          global_decls,
          partial,
          al_tail(forms),
          env,
          stk,
          al_cons(xa_mod_rw_trait_form(f, env), acc)
        );
      } else if (al_equal(hn, "impl")) {
        return xa_mod_rw_top_list_u(
          global_decls,
          partial,
          al_tail(forms),
          env,
          stk,
          al_cons(xa_mod_rw_impl_form(f, env), acc)
        );
      } else if (al_equal(hn, "defmacro")) {
        return xa_mod_rw_top_list_u(
          global_decls,
          partial,
          al_tail(forms),
          env,
          stk,
          al_cons(xa_mod_rw_defmacro_form(f, env), acc)
        );
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Struct error");
        [[maybe_unused]] const auto _pchk = [&]() -> AlVal {
          if (al_truthy(xa_proper_list_p(f))) {
            return true;
          } else {
            throw std::runtime_error(al_str("Struct error: malformed struct form"));
          }
        }();
        const auto tpset = xa_str_list_to_avl(al_nth(int64_t{2}, hinfo), nullptr);
        const auto alltypmap = xa_mod_all_types_env(env);
        const auto alltyps = xa_mod_put_tdecls(
          xa_avl_keys_stk(al_list(alltypmap), nullptr),
          alltypmap,
          xa_avl_put("__all_tparams", tpset, global_decls)
        );
        const auto fields0 = xa_mac_struct_fields_in_with(f, alltyps, tpset);
        const auto fields = xa_mac_rewrite_fields_type_promote(fields0, alltyps, tpset, nullptr);
        const auto qname = al_if(al_is_null(curmod), [&]() { return al_nth(int64_t{0}, hinfo); }, [&]() { return al_cat(curmod, al_cat("/", al_nth(int64_t{0}, hinfo))); });
        [[maybe_unused]] const auto _fchk = xa_mac_validate_fields(fields, "Struct error", qname, nullptr);
        const auto nhdr = xa_mod_rw_top_hdr(al_nth(int64_t{1}, f), curmod);
        const auto nfs = xa_mod_rw_struct_fields(fields, tpset, env, nullptr);
        return xa_mod_rw_top_list_u(
          global_decls,
          partial,
          al_tail(forms),
          env,
          stk,
          al_cons(al_cons(al_head(f), al_cons(nhdr, nfs)), acc)
        );
      } else if (al_equal(hn, "data")) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Data error");
        const auto tpset = xa_str_list_to_avl(al_nth(int64_t{2}, hinfo), nullptr);
        const auto alltypmap = xa_mod_all_types_env(env);
        const auto alltyps = xa_mod_put_tdecls(
          xa_avl_keys_stk(al_list(alltypmap), nullptr),
          alltypmap,
          xa_avl_put("__all_tparams", tpset, global_decls)
        );
        const auto nhdr = xa_mod_rw_top_hdr(al_nth(int64_t{1}, f), curmod);
        const auto nvs = xa_mod_rw_data_vars(al_tail(al_tail(f)), curmod, alltyps, tpset, env, nullptr);
        return xa_mod_rw_top_list_u(
          global_decls,
          partial,
          al_tail(forms),
          env,
          stk,
          al_cons(al_cons(al_sym("data"), al_cons(nhdr, nvs)), acc)
        );
      } else if (al_equal(hn, "type")) {
        if (al_is_null(xa_proper_list_p(f)) || (!(al_equal(xa_list_len(f), int64_t{3})))) {
          throw std::runtime_error(al_str("Type error: expected (type Name Target)"));
        } else {
          const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error");
          const auto tpset = xa_str_list_to_avl(al_nth(int64_t{2}, hinfo), nullptr);
          const auto nhdr = xa_mod_rw_top_hdr(al_nth(int64_t{1}, f), curmod);
          const auto ntgt = xa_mod_rw_type(al_nth(int64_t{2}, f), tpset, env);
          return xa_mod_rw_top_list_u(
            global_decls,
            partial,
            al_tail(forms),
            env,
            stk,
            al_cons(al_list(al_sym("type"), nhdr, ntgt), acc)
          );
        }
      } else {
        const auto nf = xa_mod_rw_expr(f, nullptr, env);
        const auto outf = al_if(al_is_null(curmod), [&]() { return nf; }, [&]() { return al_list(al_sym("__xa_mod_top"), curmod, nf); });
        return xa_mod_rw_top_list_u(
          global_decls,
          partial,
          al_tail(forms),
          env,
          stk,
          al_cons(outf, acc)
        );
      }
    } else {
      const auto nf = xa_mod_rw_expr(f, nullptr, env);
      const auto outf = al_if(al_is_null(curmod), [&]() { return nf; }, [&]() { return al_list(al_sym("__xa_mod_top"), curmod, nf); });
      return xa_mod_rw_top_list_u(
        global_decls,
        partial,
        al_tail(forms),
        env,
        stk,
        al_cons(outf, acc)
      );
    }
  }
}

/// Records every non-exported `mod/name` symbol of one module into the module-privacy map.
[[nodiscard]] AlVal xa_mod_priv_keys_loop(auto ks, auto mname, auto expmap, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto d = al_head(ks);
    const auto nacc = al_if(al_is_null(xa_sb_has_p(d, expmap)), [&]() { return xa_avl_put(al_cat(mname, al_cat("/", d)), mname, acc); }, [&]() { return acc; });
    return xa_mod_priv_keys_loop(al_tail(ks), mname, expmap, nacc);
  }
}

/// Builds the whole-program privacy map (`mod/name -> owning-mod`) across all declared modules.
[[nodiscard]] AlVal xa_mod_build_privmap_loop(auto mnames, auto modmap, auto acc) {
  if (al_is_null(mnames)) {
    return acc;
  } else {
    const auto mname = al_head(mnames);
    const auto mrec = al_tail(xa_avl_get(mname, modmap));
    const auto expmap = al_nth(int64_t{0}, mrec);
    const auto defmap = al_nth(int64_t{1}, mrec);
    const auto nacc = xa_mod_priv_keys_loop(xa_avl_keys_stk(al_list(defmap), nullptr), mname, expmap, acc);
    return xa_mod_build_privmap_loop(al_tail(mnames), modmap, nacc);
  }
}

/// Increments the authorized definition count for a module-qualified `fn:`/`mac:`/`typ:` key.
[[nodiscard]] AlVal xa_mod_ac_inc(auto key, auto acc) {
  const auto hit = xa_avl_get(key, acc);
  return xa_avl_put(
    key,
    al_if(al_is_null(hit), [&]() { return int64_t{1}; }, [&]() { return (al_tail(hit) + int64_t{1}); }),
    acc
  );
}

/// Increments authorized definition counts for a list of generated symbol keys.
[[nodiscard]] AlVal xa_mod_ac_inc_list(auto keys, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    return xa_mod_ac_inc_list(al_tail(keys), xa_mod_ac_inc(al_head(keys), acc));
  }
}

/// Consumes one authorized slot for a module-qualified definition, failing if user/macro code forged an
/// unauthorized `mod/name` def.
[[nodiscard]] AlVal xa_mod_ac_consume(auto key, auto acc) {
  const auto hit = xa_avl_get(key, acc);
  if (al_is_null(hit) || (al_tail(hit) <= int64_t{0})) {
    return al_cons(nullptr, acc);
  } else {
    return al_cons(true, xa_avl_put(key, (al_tail(hit) - int64_t{1}), acc));
  }
}

/// Generates authorized `fn:` keys for a module-qualified struct's `<name>-<field>` and `<name>-with-<field>` functions
/// (an improper tail is skipped: the expanded declaration is rejected later by the field validator).
[[nodiscard]] AlVal xa_mod_struct_field_keys(auto sname, auto fields, auto acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    const auto fnm = al_string_downcase(al_str(xa_mac_field_name(al_head(fields))));
    return xa_mod_struct_field_keys(
      sname,
      al_tail(fields),
      al_cons(al_cat("fn:", al_cat(sname, al_cat("-", fnm))), al_cons(al_cat("fn:", al_cat(sname, al_cat("-with-", fnm))), acc))
    );
  }
}

/// Generates the complete list of authorized `fn:` keys (`make-*`, `*-p`, accessors/updaters) for a module struct.
[[nodiscard]] AlVal xa_mod_struct_gen_keys(auto sname, auto fields) {
  const auto mp = xa_split_mod_prefix(sname);
  const auto mk = al_cat("fn:", al_cat(al_head(mp), al_cat("make-", al_tail(mp))));
  const auto pr = al_cat("fn:", al_cat(sname, "-p"));
  return xa_mod_struct_field_keys(sname, fields, al_list(mk, pr));
}

/// Generates authorized `fn:` keys for an ADT variant's `<variant>-<field>` accessors, skipping an improper tail that the
/// expanded `data` validator rejects.
[[nodiscard]] AlVal xa_mod_data_field_keys(auto vname, auto fspecs, auto acc) {
  if (!al_is_pair(fspecs)) {
    return acc;
  } else {
    const auto fnm = al_string_downcase(al_str(xa_mac_field_name(al_head(fspecs))));
    return xa_mod_data_field_keys(
      vname,
      al_tail(fspecs),
      al_cons(al_cat("fn:", al_cat(vname, al_cat("-", fnm))), acc)
    );
  }
}

/// Generates authorized `fn:` keys for every ADT variant's constructor, `-p` predicate, and field accessors, tolerating
/// malformed variants (rejected later by the expanded `data` validator).
[[nodiscard]] AlVal xa_mod_data_var_keys(auto vars, auto acc) {
  if (!al_is_pair(vars)) {
    return acc;
  } else {
    const auto v = al_head(vars);
    const auto vname = al_string_downcase(al_str(al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; })));
    const auto fspecs = al_if(al_is_sym(v), [&]() { return nullptr; }, [&]() { return al_tail(v); });
    const auto a1 = al_cons(al_cat("fn:", vname), al_cons(al_cat("fn:", al_cat(vname, "-p")), acc));
    return xa_mod_data_var_keys(al_tail(vars), xa_mod_data_field_keys(vname, fspecs, a1));
  }
}

/// Generates the complete list of authorized `fn:` keys for a module-qualified `data` declaration.
[[nodiscard]] AlVal xa_mod_data_gen_keys(auto tname, auto vars) {
  return xa_mod_data_var_keys(vars, al_list(al_cat("fn:", al_cat(tname, "-p"))));
}

/// Associates a module-qualified struct/data type with its expansion-authorized `fn:` keys under `"exp:<tname>"`.
[[nodiscard]] AlVal xa_mod_put_exp_keys(auto tname, auto gkeys, auto acc) {
  const auto ehit = xa_avl_get(al_cat("exp:", tname), acc);
  const auto prev = al_if(al_is_null(ehit), [&]() { return nullptr; }, [&]() { return al_tail(ehit); });
  return xa_avl_put(al_cat("exp:", tname), xa_append_fast(gkeys, prev), acc);
}

/// Tallies every legitimate module-qualified function, macro, struct, ADT, trait (`trt:<name>`) and impl (`imp:<module>`,
/// one per impl block a module writes) emitted by `xa-expand-modules` to block forged `/` declarations.
[[nodiscard]] AlVal xa_mod_build_authcounts(auto stbl, auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if ((al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-")) &&
        (!(al_is_null(xa_def_hdr_name(al_nth(int64_t{1}, f)))))) {
        const auto low = al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, f))));
        if (al_string_find(low, "/", int64_t{0}) >= int64_t{0}) {
          return xa_mod_build_authcounts(stbl, al_tail(forms), xa_mod_ac_inc(al_cat("fn:", low), acc));
        } else {
          return xa_mod_build_authcounts(stbl, al_tail(forms), acc);
        }
      } else if (al_equal(hn, "trait") || al_equal(hn, "impl")) {
        const auto names = xa_mod_decl_names(hn, f);
        const auto own = al_if(al_is_null(names), [&]() { return nullptr; }, [&]() { return xa_tr_name_mod(al_head(names)); });
        return xa_mod_build_authcounts(
          stbl,
          al_tail(forms),
          [&]() -> AlVal {
            if (al_is_null(own)) {
              return acc;
            } else if (al_equal(hn, "trait")) {
              return xa_mod_ac_inc(al_cat("trt:", al_head(names)), acc);
            } else {
              return xa_mod_ac_inc(al_cat("imp:", own), acc);
            }
          }()
        );
      } else if (al_equal(hn, "defmacro") && al_is_sym(al_nth(int64_t{1}, f))) {
        const auto low = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
        if (al_string_find(low, "/", int64_t{0}) >= int64_t{0}) {
          return xa_mod_build_authcounts(stbl, al_tail(forms), xa_mod_ac_inc(al_cat("mac:", low), acc));
        } else {
          return xa_mod_build_authcounts(stbl, al_tail(forms), acc);
        }
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Struct error");
        const auto sname = al_nth(int64_t{0}, hinfo);
        if (al_string_find(sname, "/", int64_t{0}) >= int64_t{0}) {
          const auto tpset = xa_str_list_to_avl(al_nth(int64_t{2}, hinfo), nullptr);
          const auto fields = xa_mac_struct_fields_in_with(f, stbl, tpset);
          const auto gkeys = xa_mod_struct_gen_keys(sname, fields);
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = xa_mod_ac_inc(al_cat("typ:", sname), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_mod_put_exp_keys(sname, gkeys, _x_th_2);
          return xa_mod_build_authcounts(stbl, al_tail(forms), _x_th_3);
        } else {
          return xa_mod_build_authcounts(stbl, al_tail(forms), acc);
        }
      } else if (al_equal(hn, "data")) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Data error");
        const auto tname = al_nth(int64_t{0}, hinfo);
        if (al_string_find(tname, "/", int64_t{0}) >= int64_t{0}) {
          const auto gkeys = xa_mod_data_gen_keys(tname, al_tail(al_tail(f)));
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = xa_mod_ac_inc(al_cat("typ:", tname), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_mod_put_exp_keys(tname, gkeys, _x_th_2);
          return xa_mod_build_authcounts(stbl, al_tail(forms), _x_th_3);
        } else {
          return xa_mod_build_authcounts(stbl, al_tail(forms), acc);
        }
      } else if (al_equal(hn, "type")) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error");
        const auto tname = al_nth(int64_t{0}, hinfo);
        if (al_string_find(tname, "/", int64_t{0}) >= int64_t{0}) {
          return xa_mod_build_authcounts(stbl, al_tail(forms), xa_mod_ac_inc(al_cat("typ:", tname), acc));
        } else {
          return xa_mod_build_authcounts(stbl, al_tail(forms), acc);
        }
      } else {
        return xa_mod_build_authcounts(stbl, al_tail(forms), acc);
      }
    } else {
      return xa_mod_build_authcounts(stbl, al_tail(forms), acc);
    }
  }
}

/// Collects lowercase symbol names from a top-level import's `:only` list without throwing on malformed input.
[[nodiscard]] AlVal xa_mod_imp_only_set(auto syms, auto acc) {
  if (al_is_null(syms)) {
    return al_cons(true, acc);
  } else if (al_is_pair(syms) && al_is_sym(al_head(syms)) && (!al_is_null(al_head(syms)))) {
    return xa_mod_imp_only_set(
      al_tail(syms),
      xa_avl_put(al_string_downcase(al_str(al_head(syms))), true, acc)
    );
  } else {
    return nullptr;
  }
}

/// Parses top-level import options to detect unqualified imports (`:as` absent) and any `:only` filter without throwing.
[[nodiscard]] AlVal xa_mod_imp_unqual_opts(auto opts, auto hasonly, auto onlyset) {
  if (al_is_null(opts)) {
    return al_list(true, hasonly, onlyset);
  } else if (al_is_null(al_is_sym(al_head(opts)))) {
    return nullptr;
  } else {
    const auto ks = al_string_downcase(al_str(al_head(opts)));
    if (al_equal(ks, ":as")) {
      return nullptr;
    } else if (al_equal(ks, ":only")) {
      if (al_truthy(hasonly) ||
        al_is_null(al_is_pair(al_tail(opts))) ||
        al_is_null(xa_proper_list_p(al_nth(int64_t{1}, opts)))) {
        return nullptr;
      } else {
        const auto os = xa_mod_imp_only_set(al_nth(int64_t{1}, opts), nullptr);
        if (al_is_null(os)) {
          return nullptr;
        } else {
          return xa_mod_imp_unqual_opts(al_tail(al_tail(opts)), true, al_tail(os));
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Adds unqualified-imported exported type declarations from one module into `stbl` for top-level struct parsing.
[[nodiscard]] AlVal xa_mod_imp_add_types(auto ks, auto expmap, auto typmap, auto hasonly, auto onlyset, auto stbl) {
  if (al_is_null(ks)) {
    return stbl;
  } else {
    const auto k = al_head(ks);
    if ((!(al_is_null(xa_sb_has_p(k, expmap)))) &&
      (al_is_null(hasonly) || (!(al_is_null(xa_sb_has_p(k, onlyset)))))) {
      const auto thit = xa_avl_get(k, typmap);
      const auto ar = al_if(al_is_null(thit), [&]() { return int64_t{0}; }, [&]() { return al_tail(thit); });
      return xa_mod_imp_add_types(
        al_tail(ks),
        expmap,
        typmap,
        hasonly,
        onlyset,
        xa_avl_put(al_cat("__typ_decl:", k), al_list(true, ar, nullptr), stbl)
      );
    } else {
      return xa_mod_imp_add_types(al_tail(ks), expmap, typmap, hasonly, onlyset, stbl);
    }
  }
}

/// Extends `stbl` with exported type declarations brought into scope by an unqualified top-level `(import ...)`.
[[nodiscard]] AlVal xa_mod_imp_types_step(auto impform, auto modmap, auto stbl) {
  if (al_is_null(xa_proper_list_p(impform)) ||
    al_is_null(al_is_pair(al_tail(impform))) ||
    al_is_null(al_is_sym(al_nth(int64_t{1}, impform)))) {
    return stbl;
  } else {
    const auto mhit = xa_avl_get(al_string_downcase(al_str(al_nth(int64_t{1}, impform))), modmap);
    if (al_is_null(mhit)) {
      return stbl;
    } else {
      const auto opts = xa_mod_imp_unqual_opts(al_tail(al_tail(impform)), nullptr, nullptr);
      if (al_is_null(opts)) {
        return stbl;
      } else {
        const auto mrec = al_tail(mhit);
        const auto typmap = al_nth(int64_t{2}, mrec);
        return xa_mod_imp_add_types(
          xa_avl_keys_stk(al_list(typmap), nullptr),
          al_nth(int64_t{0}, mrec),
          typmap,
          al_nth(int64_t{1}, opts),
          al_nth(int64_t{2}, opts),
          stbl
        );
      }
    }
  }
}

/// Adds the names a top-level `struct`/`data`/`type`/`trait` declaration defines (type or trait name, constructor,
/// predicate, field accessors and updaters) to the top-level definition set, tracking unqualified imported types in
/// source order so single-field structs referencing imported types parse accurately before collision checks.
[[nodiscard]] AlVal xa_mod_top_decl_defs(auto forms, auto modmap, auto stbl, auto defs) {
  if (al_is_null(forms)) {
    return defs;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "import")) {
        return xa_mod_top_decl_defs(
          al_tail(forms),
          modmap,
          xa_mod_imp_types_step(f, modmap, stbl),
          defs
        );
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Struct error");
        const auto sname = al_nth(int64_t{0}, hinfo);
        const auto d0 = xa_avl_put(
          sname,
          true,
          xa_avl_put(al_cat("make-", sname), true, xa_avl_put(al_cat(sname, "-p"), true, defs))
        );
        const auto d1 = [&]() -> AlVal {
          if (al_truthy(xa_proper_list_p(f))) {
            const auto fields = xa_mac_struct_fields_in_with(
              f,
              stbl,
              xa_str_list_to_avl(al_nth(int64_t{2}, hinfo), nullptr)
            );
            if (al_truthy(xa_proper_list_p(fields))) {
              return xa_mod_add_struct_defs(sname, fields, d0);
            } else {
              return d0;
            }
          } else {
            return d0;
          }
        }();
        return xa_mod_top_decl_defs(al_tail(forms), modmap, stbl, d1);
      } else if (al_equal(hn, "data")) {
        const auto tname = al_nth(int64_t{0}, xa_parse_type_hdr(al_nth(int64_t{1}, f), "Data error"));
        return xa_mod_top_decl_defs(
          al_tail(forms),
          modmap,
          stbl,
          xa_avl_put(tname, true, xa_avl_put(al_cat(tname, "-p"), true, defs))
        );
      } else if (al_equal(hn, "type")) {
        const auto tname = al_nth(int64_t{0}, xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error"));
        return xa_mod_top_decl_defs(al_tail(forms), modmap, stbl, xa_avl_put(tname, true, defs));
      } else if (al_equal(hn, "trait") &&
        al_is_pair(al_nth(int64_t{1}, f)) &&
        al_is_sym(al_head(al_nth(int64_t{1}, f))) &&
        (!(al_is_null(al_head(al_nth(int64_t{1}, f)))))) {
        return xa_mod_top_decl_defs(
          al_tail(forms),
          modmap,
          stbl,
          xa_avl_put(al_string_downcase(al_str(al_head(al_nth(int64_t{1}, f)))), true, defs)
        );
      } else {
        return xa_mod_top_decl_defs(al_tail(forms), modmap, stbl, defs);
      }
    } else {
      return xa_mod_top_decl_defs(al_tail(forms), modmap, stbl, defs);
    }
  }
}

/// Checks whether `xs` is a proper list of non-empty strings (for validating `__xa_mod_meta` lists).
[[nodiscard]] AlVal xa_mod_valid_str_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_is_str(al_head(xs)) && (al_len(al_head(xs)) > int64_t{0})) {
    return xa_mod_valid_str_list_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Checks whether `xs` is a proper list of `(name . arity)` pairs with non-empty string names and non-negative fixnum arities.
[[nodiscard]] AlVal xa_mod_valid_typ_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else {
    const auto e = al_head(xs);
    if (al_is_pair(e) &&
      al_is_str(al_head(e)) &&
      (al_len(al_head(e)) > int64_t{0}) &&
      al_is_int(al_tail(e)) &&
      al_truthy(xa_fixnum_fits(al_tail(e))) &&
      (al_tail(e) >= int64_t{0})) {
      return xa_mod_valid_typ_list_p(al_tail(xs));
    } else {
      return nullptr;
    }
  }
}

/// Validates the shape and invariants of an `(__xa_mod_meta name exps typs nullaries macs)` XIF record.
[[nodiscard]] AlVal xa_mod_valid_meta_p(auto m) {
  return al_and(
    al_is_pair(m),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(m),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_list_len(m), int64_t{6}),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(m)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_string_downcase(al_str(al_head(m))), "__xa_mod_meta"),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_str(al_nth(int64_t{1}, m)),
                        [&]() -> AlVal {
                          return al_and(
                            xa_mod_valid_name_p(al_string_downcase(al_nth(int64_t{1}, m))),
                            [&]() -> AlVal {
                              return al_and(
                                xa_mod_valid_str_list_p(al_nth(int64_t{2}, m)),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_mod_valid_typ_list_p(al_nth(int64_t{3}, m)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_mod_valid_str_list_p(al_nth(int64_t{4}, m)),
                                        [&]() -> AlVal {
                                          return xa_mod_valid_str_list_p(al_nth(int64_t{5}, m));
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

/// Inserts every lowercased string in `xs` into an AVL map bound to `val`.
[[nodiscard]] AlVal xa_mod_avl_from_strs(auto xs, auto val, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_mod_avl_from_strs(
      al_tail(xs),
      val,
      xa_avl_put(al_string_downcase(al_head(xs)), val, acc)
    );
  }
}

/// Inserts every `(name . arity)` entry in `xs` into a type-arity AVL map.
[[nodiscard]] AlVal xa_mod_avl_from_typs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto e = al_head(xs);
    return xa_mod_avl_from_typs(
      al_tail(xs),
      xa_avl_put(al_string_downcase(al_head(e)), al_tail(e), acc)
    );
  }
}

/// Extracts sibling `(__xa_mod_meta ...)` records from XIF metadata into an initial `modmap` for cross-unit imports.
[[nodiscard]] AlVal xa_mod_ifm_mods(auto ifm, auto acc) {
  if (al_is_null(ifm)) {
    return acc;
  } else {
    const auto m = al_head(ifm);
    if (al_is_pair(m) &&
      al_is_sym(al_head(m)) &&
      al_equal(al_string_downcase(al_str(al_head(m))), "__xa_mod_meta")) {
      if (al_is_null(xa_mod_valid_meta_p(m))) {
        throw std::runtime_error(al_str("Module error: malformed __xa_mod_meta record"));
      } else {
        const auto mnm = al_string_downcase(al_nth(int64_t{1}, m));
        const auto expmap = xa_mod_avl_from_strs(al_nth(int64_t{2}, m), true, nullptr);
        const auto typmap = xa_mod_avl_from_typs(al_nth(int64_t{3}, m), nullptr);
        const auto adtset = xa_mod_avl_from_strs(al_nth(int64_t{4}, m), al_sym("nullary"), nullptr);
        const auto macset = xa_mod_avl_from_strs(al_nth(int64_t{5}, m), true, nullptr);
        const auto mrec = al_list(expmap, expmap, typmap, adtset, macset);
        return xa_mod_ifm_mods(al_tail(ifm), xa_avl_put(mnm, mrec, acc));
      }
    } else {
      return xa_mod_ifm_mods(al_tail(ifm), acc);
    }
  }
}

/// Seeds `mod-exptyps` (module -> exported type-arity AVL map) from pre-seeded sibling module interfaces.
[[nodiscard]] AlVal xa_mod_seed_exptyps(auto ks, auto modmap, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto mrec = al_tail(xa_avl_get(k, modmap));
    const auto expmap = al_nth(int64_t{0}, mrec);
    const auto typmap = al_nth(int64_t{2}, mrec);
    const auto exptyps = xa_mod_filter_exp_types(
      xa_avl_keys_stk(al_list(typmap), nullptr),
      typmap,
      expmap,
      nullptr
    );
    return xa_mod_seed_exptyps(al_tail(ks), modmap, xa_avl_put(k, exptyps, acc));
  }
}

/// Collects exported `(name . arity)` pairs from a module's `typmap` and `expmap`.
[[nodiscard]] AlVal xa_mod_exported_typ_pairs(auto ks, auto typmap, auto expmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    if (!(al_is_null(xa_sb_has_p(k, expmap)))) {
      return xa_mod_exported_typ_pairs(
        al_tail(ks),
        typmap,
        expmap,
        al_cons(al_cons(k, al_tail(xa_avl_get(k, typmap))), acc)
      );
    } else {
      return xa_mod_exported_typ_pairs(al_tail(ks), typmap, expmap, acc);
    }
  }
}

/// Collects exported nullary ADT variant names from a module's `adtset` and `expmap`.
[[nodiscard]] AlVal xa_mod_exported_nullaries(auto ks, auto adtset, auto expmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    if ((!(al_is_null(xa_sb_has_p(k, expmap)))) && al_truthy(xa_mod_is_nullary_adt_p(k, adtset))) {
      return xa_mod_exported_nullaries(al_tail(ks), adtset, expmap, al_cons(k, acc));
    } else {
      return xa_mod_exported_nullaries(al_tail(ks), adtset, expmap, acc);
    }
  }
}

/// Collects exported `defmacro` names from a module's `macset` and `expmap`.
[[nodiscard]] AlVal xa_mod_exported_macs(auto ks, auto expmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    if (!(al_is_null(xa_sb_has_p(k, expmap)))) {
      return xa_mod_exported_macs(al_tail(ks), expmap, al_cons(k, acc));
    } else {
      return xa_mod_exported_macs(al_tail(ks), expmap, acc);
    }
  }
}

/// Serializes one module's collected interface `mrec` into an XIF `(__xa_mod_meta ...)` form.
[[nodiscard]] AlVal xa_mod_mrec_to_meta(auto mname, auto mrec) {
  const auto expmap = al_nth(int64_t{0}, mrec);
  const auto typmap = al_nth(int64_t{2}, mrec);
  const auto adtset = al_nth(int64_t{3}, mrec);
  const auto macset = al_nth(int64_t{4}, mrec);
  const auto exps = xa_avl_keys_stk(al_list(expmap), nullptr);
  const auto typs = xa_mod_exported_typ_pairs(
    xa_avl_keys_stk(al_list(typmap), nullptr),
    typmap,
    expmap,
    nullptr
  );
  const auto nullaries = xa_mod_exported_nullaries(
    xa_avl_keys_stk(al_list(adtset), nullptr),
    adtset,
    expmap,
    nullptr
  );
  const auto macs = xa_mod_exported_macs(xa_avl_keys_stk(al_list(macset), nullptr), expmap, nullptr);
  return al_list(al_sym("__xa_mod_meta"), mname, exps, typs, nullaries, macs);
}

/// Extracts `(__xa_mod_meta ...)` forms and local module names for all `(module ...)` blocks declared in `forms`.
[[nodiscard]] AlVal xa_mod_extract_metas_loop(auto forms, auto modmap, auto macc, auto nacc) {
  if (al_is_null(forms)) {
    return al_cons(al_reverse(macc), al_reverse(nacc));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f))) {
      const auto mname = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
      const auto mhit = xa_avl_get(mname, modmap);
      if (al_is_null(mhit)) {
        return xa_mod_extract_metas_loop(al_tail(forms), modmap, macc, nacc);
      } else {
        return xa_mod_extract_metas_loop(
          al_tail(forms),
          modmap,
          al_cons(xa_mod_mrec_to_meta(mname, al_tail(mhit)), macc),
          al_cons(mname, nacc)
        );
      }
    } else {
      return xa_mod_extract_metas_loop(al_tail(forms), modmap, macc, nacc);
    }
  }
}

/// Computes `(mod-metas . privmap)` for all `(module ...)` blocks declared in a compilation unit, seeded by sibling `ifm`.
[[nodiscard]] AlVal xa_mod_unit_iface(auto forms, auto ifm) {
  const auto outer_types = xa_mod_ifm_types(ifm, nullptr);
  const auto seed_mods = xa_mod_ifm_mods(ifm, nullptr);
  const auto global_types = xa_mod_prescan_types(forms, outer_types);
  const auto global_decls = xa_mod_put_tdecls(
    xa_avl_keys_stk(al_list(global_types), nullptr),
    global_types,
    nullptr
  );
  const auto mod_exptyps = xa_mod_prescan_mod_exptyps(
    forms,
    xa_mod_seed_exptyps(xa_avl_keys_stk(al_list(seed_mods), nullptr), seed_mods, nullptr)
  );
  const auto col = xa_mod_collect_loop(
    forms,
    seed_mods,
    nullptr,
    nullptr,
    nullptr,
    global_decls,
    mod_exptyps
  );
  const auto modmap = al_nth(int64_t{0}, col);
  const auto ex = xa_mod_extract_metas_loop(forms, modmap, nullptr, nullptr);
  const auto privmap = xa_mod_build_privmap_loop(al_tail(ex), modmap, nullptr);
  return al_cons(al_head(ex), privmap);
}

/// Rewrites generated `defun`/`def` forms that `xa-mod-priv-hit` finds private in `privmap` to `defun-local` so private
/// module struct/data helpers, impl helpers of private traits and specializations of private generics stay unexported.
[[nodiscard]] AlVal xa_mod_localize_priv_defs(auto forms, auto privmap, auto acc) {
  if (al_is_null(privmap)) {
    return forms;
  } else if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    const auto nf = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        al_is_pair(al_tail(f)) &&
        al_truthy([&]() -> AlVal {
          const auto hn = al_string_downcase(al_str(al_head(f)));
          return (al_equal(hn, "defun") || al_equal(hn, "def"));
        }())) {
        const auto fn0 = xa_def_hdr_name(al_nth(int64_t{1}, f));
        if ((!al_is_null(fn0)) &&
          (!(al_is_null(xa_mod_priv_hit(al_string_downcase(al_str(fn0)), privmap))))) {
          return al_cons(al_sym("defun-local"), al_tail(f));
        } else {
          return f;
        }
      } else {
        return f;
      }
    }();
    return xa_mod_localize_priv_defs(al_tail(forms), privmap, al_cons(nf, acc));
  }
}

/// Filters a list of generated `defun` forms to only those `xa-mod-priv-hit` does not find module-private in
/// `privmap` (impl helpers of private traits and specializations of private generics included), returning
/// `(pub-defs . pub-name-set)`.
[[nodiscard]] AlVal xa_mod_filter_pub_defs(auto defs, auto privmap, auto dacc, auto nset) {
  if (al_is_null(defs)) {
    return al_cons(al_reverse(dacc), nset);
  } else {
    const auto f = al_head(defs);
    const auto fn0 = al_if((al_is_pair(f) && al_is_pair(al_tail(f))), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
    const auto low = al_if(al_is_null(fn0), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(fn0)); });
    if ((!al_is_null(privmap)) &&
      (!al_is_null(fn0)) &&
      (!(al_is_null(xa_mod_priv_hit(low, privmap))))) {
      return xa_mod_filter_pub_defs(al_tail(defs), privmap, dacc, nset);
    } else {
      return xa_mod_filter_pub_defs(
        al_tail(defs),
        privmap,
        al_cons(f, dacc),
        al_if(al_is_null(fn0), [&]() { return nset; }, [&]() { return xa_avl_put(low, true, nset); })
      );
    }
  }
}

/// Checks whether any public generated function name in `ks` has prefix `pfx` (`"<struct>-"`).
[[nodiscard]] AlVal xa_mod_any_key_prefix_p(auto ks, auto pfx, auto plen) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if ((al_len(al_head(ks)) >= plen) && al_equal(al_sub(al_head(ks), int64_t{0}, plen), pfx)) {
    return true;
  } else {
    return xa_mod_any_key_prefix_p(al_tail(ks), pfx, plen);
  }
}

/// Checks whether any variant constructor, predicate, or field accessor of a `data` meta is publicly exported in `pub-set`.
[[nodiscard]] AlVal xa_mod_any_vmeta_pub_p(auto vmeta, auto pub_set, auto pub_keys) {
  if (al_is_null(vmeta)) {
    return nullptr;
  } else {
    const auto vname = al_string_downcase(al_head(al_head(vmeta)));
    const auto vpfx = al_cat(vname, "-");
    if ((!(al_is_null(xa_sb_has_p(vname, pub_set)))) ||
      (!(al_is_null(xa_sb_has_p(al_cat(vname, "-p"), pub_set)))) ||
      al_truthy(xa_mod_any_key_prefix_p(pub_keys, vpfx, al_len(vpfx)))) {
      return true;
    } else {
      return xa_mod_any_vmeta_pub_p(al_tail(vmeta), pub_set, pub_keys);
    }
  }
}

/// Filters XIF1 metas to omit completely private module types unless referenced in an exported function's signature (`sig-types`),
/// keeping `(__xa_data_base name base)` reservations for private `data` ADTs so whole-program tag-base allocation never collides.
[[nodiscard]] AlVal xa_mod_filter_pub_metas(auto metas, auto privmap, auto pub_set, auto pub_keys, auto sig_types, auto acc) {
  if (al_is_null(privmap)) {
    return metas;
  } else if (al_is_null(metas)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(metas);
    const auto mh = al_if((al_is_pair(m) && al_is_sym(al_head(m))), [&]() { return al_string_downcase(al_str(al_head(m))); }, [&]() { return ""; });
    const auto nm = al_if((al_is_pair(m) && al_is_pair(al_tail(m)) && al_is_str(al_nth(int64_t{1}, m))), [&]() { return al_string_downcase(al_nth(int64_t{1}, m)); }, [&]() { return ""; });
    const auto in_sig = ((!al_is_null(sig_types)) && (!(al_is_null(xa_sb_has_p(nm, sig_types)))));
    const auto keep = [&]() -> AlVal {
      if (al_equal(mh, "__xa_type_meta")) {
        return al_or(al_is_null(xa_sb_has_p(nm, privmap)), [&]() -> AlVal { return in_sig; });
      } else if (al_truthy(xa_str_in(mh, "__xa_struct_meta", "__xa_newtype_meta"))) {
        if (al_is_null(xa_sb_has_p(nm, privmap)) || al_truthy(in_sig)) {
          return true;
        } else {
          const auto mp = xa_split_mod_prefix(nm);
          const auto mk = al_cat(al_head(mp), al_cat("make-", al_tail(mp)));
          const auto spfx = al_cat(nm, "-");
          return al_or(
            (!(al_is_null(xa_sb_has_p(mk, pub_set)))),
            [&]() -> AlVal {
              return al_or(
                (!(al_is_null(xa_sb_has_p(al_cat(nm, "-p"), pub_set)))),
                [&]() -> AlVal {
                  return xa_mod_any_key_prefix_p(pub_keys, spfx, al_len(spfx));
                }
              );
            }
          );
        }
      } else if (al_equal(mh, "__xa_data_meta")) {
        if (al_is_null(xa_sb_has_p(nm, privmap)) || al_truthy(in_sig)) {
          return true;
        } else {
          return al_or(
            (!(al_is_null(xa_sb_has_p(al_cat(nm, "-p"), pub_set)))),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(al_tail(al_tail(m)))),
                [&]() -> AlVal {
                  return xa_mod_any_vmeta_pub_p(al_nth(int64_t{3}, m), pub_set, pub_keys);
                }
              );
            }
          );
        }
      } else {
        return true;
      }
    }();
    const auto acc1 = [&]() -> AlVal {
      if (al_truthy(keep)) {
        return al_cons(m, acc);
      } else if (al_equal(mh, "__xa_data_meta") && al_is_pair(al_tail(al_tail(m)))) {
        return al_cons(al_list(al_sym("__xa_data_base"), nm, al_nth(int64_t{2}, m)), acc);
      } else {
        return acc;
      }
    }();
    return xa_mod_filter_pub_metas(al_tail(metas), privmap, pub_set, pub_keys, sig_types, acc1);
  }
}

/// Collects XIF type names for field parsing without treating them as local module members.
[[nodiscard]] AlVal xa_mod_ifm_types(auto ifm, auto acc) {
  if (al_is_null(ifm)) {
    return acc;
  } else {
    const auto m = al_head(ifm);
    const auto hn = al_if((al_is_pair(m) && al_is_sym(al_head(m))), [&]() { return al_head(m); }, [&]() { return nullptr; });
    if (al_is_null(hn) ||
      al_equal(hn, al_sym("__xa_mod_meta")) ||
      al_equal(hn, al_sym("__xa_data_base"))) {
      return xa_mod_ifm_types(al_tail(ifm), acc);
    } else {
      const auto nm = al_string_downcase(al_nth(int64_t{1}, m));
      const auto arity = [&]() -> AlVal {
        if (al_equal(hn, al_sym("__xa_type_meta")) || al_equal(hn, al_sym("__xa_newtype_meta"))) {
          return al_nth(int64_t{2}, m);
        } else if (al_is_pair(al_tail(al_tail(al_tail(al_tail(m))))) && al_is_int(al_nth(int64_t{4}, m))) {
          return al_nth(int64_t{4}, m);
        } else {
          return int64_t{0};
        }
      }();
      return xa_mod_ifm_types(al_tail(ifm), xa_avl_put(nm, arity, acc));
    }
  }
}

/// Module-system expander returning `(expanded-forms . top-unqual)` with optional sibling metadata and trait checks.
[[nodiscard]] AlVal xa_expand_modules_if_ext(auto forms, auto ifm) {
  return xa_expand_modules_with_mods_ext(
    forms,
    xa_mod_ifm_types(ifm, nullptr),
    xa_mod_ifm_mods(ifm, nullptr),
    ifm,
    nullptr
  );
}

/// Module-system expander with optional sibling type and module metadata and Phase-1 XIF partial-discovery flag.
[[nodiscard]] AlVal xa_expand_modules_if_opt(auto forms, auto ifm, auto partial) {
  return al_head(xa_expand_modules_with_mods_ext(
    forms,
    xa_mod_ifm_types(ifm, nullptr),
    xa_mod_ifm_mods(ifm, nullptr),
    ifm,
    partial
  ));
}

/// Module-system expander with optional sibling type and module metadata for XAO builds.
[[nodiscard]] AlVal xa_expand_modules_if(auto forms, auto ifm) {
  return xa_expand_modules_if_opt(forms, ifm, nullptr);
}

/// Flatten modules with outer types and pre-seeded sibling interfaces, rejecting unqualified imports (and module-body
/// bindings, `xa-mod-chk-scope-traits`) that collide with trait methods in `forms` or `tr-ifm`; returns
/// `(expanded-forms . top-unqual)` for macro-wave and XAO checks.
[[nodiscard]] AlVal xa_expand_modules_with_mods_ext(auto forms, auto outer_types, auto seed_mods, auto tr_ifm, auto partial) {
  const auto global_types = xa_mod_prescan_types(forms, outer_types);
  const auto global_decls = xa_mod_put_tdecls(
    xa_avl_keys_stk(al_list(global_types), nullptr),
    global_types,
    nullptr
  );
  const auto seed_exptyps = al_if(al_is_null(seed_mods), [&]() { return nullptr; }, [&]() { return xa_mod_seed_exptyps(xa_avl_keys_stk(al_list(seed_mods), nullptr), seed_mods, nullptr); });
  const auto mod_exptyps = xa_mod_prescan_mod_exptyps(forms, seed_exptyps);
  const auto col = xa_mod_collect_loop(
    forms,
    seed_mods,
    nullptr,
    nullptr,
    nullptr,
    global_decls,
    mod_exptyps
  );
  const auto modmap = al_nth(int64_t{0}, col);
  const auto toptypes = al_nth(int64_t{2}, col);
  const auto topadt = al_nth(int64_t{3}, col);
  const auto topdefs = xa_mod_top_decl_defs(forms, modmap, global_decls, al_nth(int64_t{1}, col));
  const auto topmfl = al_if(al_is_null(modmap), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_mfl_module(forms); });
  const auto env0 = al_list(
    nullptr,
    topdefs,
    toptypes,
    topadt,
    nullptr,
    nullptr,
    modmap,
    nullptr,
    al_tail(topmfl),
    al_head(topmfl),
    nullptr,
    nullptr,
    toptypes,
    topadt
  );
  const auto rwp = xa_mod_rw_top_list_u(global_decls, partial, forms, env0, nullptr, nullptr);
  const auto rws = al_head(rwp);
  const auto top_unqual = al_tail(rwp);
  [[maybe_unused]] const auto _tic = xa_tr_chk_unqual_imports(forms, tr_ifm, top_unqual);
  [[maybe_unused]] const auto _msc = xa_mod_chk_scope_traits(forms, tr_ifm, modmap);
  const auto out = [&]() -> AlVal {
    if (al_is_null(modmap)) {
      return rws;
    } else {
      const auto privmap = xa_mod_build_privmap_loop(xa_avl_keys_stk(al_list(modmap), nullptr), modmap, nullptr);
      const auto authcounts = xa_mod_build_authcounts(global_decls, rws, nullptr);
      return al_cons(al_list(al_sym("__xa_mod_priv_meta"), privmap, authcounts), rws);
    }
  }();
  return al_cons(out, top_unqual);
}

/// Flatten modules with outer types and pre-seeded sibling module interfaces available; `partial` defers unknown
/// sibling imports and local/import collisions only during isolated Phase-1 XIF discovery before sibling metas arrive.
[[nodiscard]] AlVal xa_expand_modules_with_mods_opt(auto forms, auto outer_types, auto seed_mods, auto partial) {
  return al_head(xa_expand_modules_with_mods_ext(forms, outer_types, seed_mods, nullptr, partial));
}

/// Standalone module expansion has no sibling XIF metadata.
[[nodiscard]] AlVal xa_expand_modules(auto forms) {
  return xa_expand_modules_if(forms, nullptr);
}

/// Pushes parameter refinement predicates onto a worklist for nested-module or privacy validation (a non-list or dotted
/// parameter list stops the walk, leaving its diagnostic to the frontend shape check).
[[nodiscard]] AlVal xa_mod_push_param_preds(auto ps, auto stk) {
  if (!al_is_pair(ps)) {
    return stk;
  } else {
    const auto p = al_head(ps);
    const auto ns = al_if((al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))), [&]() { return al_cons(al_nth(int64_t{2}, p), stk); }, [&]() { return stk; });
    return xa_mod_push_param_preds(al_tail(ps), ns);
  }
}

/// Pushes `case`/`match`/`recv-match` clause bodies onto a validation stack while skipping keys/patterns.
[[nodiscard]] AlVal xa_mod_push_clause_bodies(auto cls, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    const auto ns = al_if(al_is_pair(cl), [&]() { return xa_rev_prepend(al_tail(cl), xa_rev_prepend(xa_mpat_dflt_exprs(al_head(cl)), stk)); }, [&]() { return stk; });
    return xa_mod_push_clause_bodies(al_tail(cls), ns);
  }
}

/// Pushes all elements (including improper tails) of a list onto a module-validation stack.
[[nodiscard]] AlVal xa_mod_push_any(auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xa_mod_push_any(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return al_cons(xs, stk);
  }
}

/// Pushes only compound `pairp` elements of a list onto a module-validation stack, skipping atoms inline.
[[nodiscard]] AlVal xa_mod_push_pairs(auto xs, auto stk) {
  if (al_is_pair(xs)) {
    const auto el = al_head(xs);
    return xa_mod_push_pairs(
      al_tail(xs),
      al_if(al_is_pair(el), [&]() { return al_cons(el, stk); }, [&]() { return stk; })
    );
  } else {
    return stk;
  }
}

/// Case-folded fallback step of `xa-mod-chk-expr-loop` for heads containing uppercase letters or internal `__xa_` prefixes.
[[nodiscard]] AlVal xa_mod_chk_expr_slow(auto hn, auto args, auto rem) {
  if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
    return xa_mod_chk_expr_loop(rem);
  } else if (al_equal(hn, "quasiquote")) {
    return xa_mod_chk_expr_loop(
      xa_chk_push_qq_unq_raw(
        al_if(al_is_pair(args), [&]() { return al_list(al_cons(al_head(args), int64_t{0})); }, [&]() { return nullptr; }),
        rem
      )
    );
  } else if (al_equal(hn, "defmacro")) {
    const auto mbody = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_tail(al_tail(args)); }, [&]() { return nullptr; });
    return xa_mod_chk_expr_loop(xa_mod_push_pairs(mbody, rem));
  } else if (al_equal(hn, "module")) {
    throw std::runtime_error(al_str("Module error: module must be at top level"));
  } else if (al_equal(hn, "import")) {
    throw std::runtime_error(al_str("Module error: (import ...) is only allowed at top level or inside (module ...)"));
  } else if (al_equal(hn, "defun") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "def") ||
    al_equal(hn, "def-")) {
    if (al_is_pair(args) && al_is_pair(al_tail(args))) {
      return xa_mod_chk_expr_loop(
        xa_mod_push_param_preds(
          al_nth(int64_t{1}, args),
          xa_mod_push_pairs(al_tail(al_tail(args)), rem)
        )
      );
    } else {
      return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem));
    }
  } else if (al_equal(hn, "struct") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "type")) {
    return xa_mod_chk_expr_loop(rem);
  } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
    if (al_is_pair(args)) {
      return xa_mod_chk_expr_loop(xa_mod_push_pairs(al_tail(args), xa_push_mc_rhss_safe(al_head(args), rem)));
    } else {
      return xa_mod_chk_expr_loop(rem);
    }
  } else if (al_equal(hn, "lambda")) {
    if (al_is_pair(args)) {
      return xa_mod_chk_expr_loop(xa_mod_push_pairs(al_nth(int64_t{4}, xa_parse_lambda_hdr(args)), rem));
    } else {
      return xa_mod_chk_expr_loop(rem);
    }
  } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
    if (al_is_pair(args) && al_is_pair(al_tail(args))) {
      return xa_mod_chk_expr_loop(al_cons(al_nth(int64_t{1}, args), xa_mod_push_pairs(al_tail(al_tail(args)), rem)));
    } else {
      return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem));
    }
  } else if (al_equal(hn, "__xa_setq")) {
    if (al_is_pair(args) && al_is_pair(al_tail(args))) {
      return xa_mod_chk_expr_loop(al_cons(al_nth(int64_t{1}, args), rem));
    } else {
      return xa_mod_chk_expr_loop(rem);
    }
  } else if (al_equal(hn, "match") || al_equal(hn, "case")) {
    if (al_is_pair(args)) {
      return xa_mod_chk_expr_loop(al_cons(al_head(args), xa_mod_push_clause_bodies(al_tail(args), rem)));
    } else {
      return xa_mod_chk_expr_loop(rem);
    }
  } else if (al_equal(hn, "recv-match")) {
    return xa_mod_chk_expr_loop(xa_mod_push_clause_bodies(args, rem));
  } else {
    return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem));
  }
}

/// Explicit-stack check ensuring `(module ...)` and `(import ...)` never appear nested inside expressions or
/// definitions.
[[nodiscard]] AlVal xa_mod_chk_expr_loop(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(e))) {
      return xa_mod_chk_expr_loop(rem);
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      if (al_is_null(al_is_sym(hd))) {
        return xa_mod_chk_expr_loop(xa_mod_push_pairs(e, rem));
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("quote"))) {
          return xa_mod_chk_expr_loop(rem);
        } else if (al_equal(xar_case_k, al_sym("quasiquote"))) {
          return xa_mod_chk_expr_loop(
            xa_chk_push_qq_unq_raw(
              al_if(al_is_pair(args), [&]() { return al_list(al_cons(al_head(args), int64_t{0})); }, [&]() { return nullptr; }),
              rem
            )
          );
        } else if (al_equal(xar_case_k, al_sym("defmacro"))) {
          const auto mbody = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_tail(al_tail(args)); }, [&]() { return nullptr; });
          return xa_mod_chk_expr_loop(xa_mod_push_pairs(mbody, rem));
        } else if (al_equal(xar_case_k, al_sym("module"))) {
          throw std::runtime_error(al_str("Module error: module must be at top level"));
        } else if (al_equal(xar_case_k, al_sym("import"))) {
          throw std::runtime_error(al_str("Module error: (import ...) is only allowed at top level or inside (module ...)"));
        } else if (al_equal(xar_case_k, al_sym("defun")) || al_equal(xar_case_k, al_sym("defun-local")) || al_equal(xar_case_k, al_sym("def")) || al_equal(xar_case_k, al_sym("def-"))) {
          if (al_is_pair(args) && al_is_pair(al_tail(args))) {
            return xa_mod_chk_expr_loop(
              xa_mod_push_param_preds(
                al_nth(int64_t{1}, args),
                xa_mod_push_pairs(al_tail(al_tail(args)), rem)
              )
            );
          } else {
            return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem));
          }
        } else if (al_equal(xar_case_k, al_sym("struct")) || al_equal(xar_case_k, al_sym("defstruct")) || al_equal(xar_case_k, al_sym("data")) || al_equal(xar_case_k, al_sym("type"))) {
          return xa_mod_chk_expr_loop(rem);
        } else if (al_equal(xar_case_k, al_sym("let")) || al_equal(xar_case_k, al_sym("let*")) || al_equal(xar_case_k, al_sym("par-let"))) {
          if (al_is_pair(args)) {
            return xa_mod_chk_expr_loop(xa_mod_push_pairs(al_tail(args), xa_push_mc_rhss_safe(al_head(args), rem)));
          } else {
            return xa_mod_chk_expr_loop(rem);
          }
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          if (al_is_pair(args)) {
            return xa_mod_chk_expr_loop(xa_mod_push_pairs(al_nth(int64_t{4}, xa_parse_lambda_hdr(args)), rem));
          } else {
            return xa_mod_chk_expr_loop(rem);
          }
        } else if (al_equal(xar_case_k, al_sym("mv-let")) || al_equal(xar_case_k, al_sym("bind"))) {
          if (al_is_pair(args) && al_is_pair(al_tail(args))) {
            return xa_mod_chk_expr_loop(al_cons(al_nth(int64_t{1}, args), xa_mod_push_pairs(al_tail(al_tail(args)), rem)));
          } else {
            return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem));
          }
        } else if (al_equal(xar_case_k, al_sym("match")) || al_equal(xar_case_k, al_sym("case"))) {
          if (al_is_pair(args)) {
            return xa_mod_chk_expr_loop(al_cons(al_head(args), xa_mod_push_clause_bodies(al_tail(args), rem)));
          } else {
            return xa_mod_chk_expr_loop(rem);
          }
        } else if (al_equal(xar_case_k, al_sym("recv-match"))) {
          return xa_mod_chk_expr_loop(xa_mod_push_clause_bodies(args, rem));
        } else {
          const auto raw = al_str(hd);
          const auto n = al_len(raw);
          if ((n > int64_t{0}) &&
            (!(al_at_c<0>(raw) == int64_t{95})) &&
            al_is_null(xa_str_has_upper_p(raw, int64_t{0}, n))) {
            return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem));
          } else {
            return xa_mod_chk_expr_slow(al_string_downcase(raw), args, rem);
          }
        }
      }
    }
  }
}

/// Pushes non-`import` forms of a top-level `module` body onto the nested-module/import check stack.
[[nodiscard]] AlVal xa_mod_chk_modbody(auto body, auto stk) {
  if (al_is_null(body)) {
    return stk;
  } else {
    const auto f = al_head(body);
    const auto ns = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        al_equal(al_string_downcase(al_str(al_head(f))), "import")) {
        return stk;
      } else {
        return al_cons(f, stk);
      }
    }();
    return xa_mod_chk_modbody(al_tail(body), ns);
  }
}

/// Pushes top-level forms (unwrapping top-level `module` bodies and allowing top-level `import`) for nesting validation.
[[nodiscard]] AlVal xa_mod_chk_top_push(auto forms, auto stk) {
  if (al_is_null(forms)) {
    return stk;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module")) {
        return xa_mod_chk_top_push(al_tail(forms), xa_mod_chk_modbody(al_tail(al_tail(f)), stk));
      } else if (al_equal(hn, "import")) {
        return xa_mod_chk_top_push(al_tail(forms), stk);
      } else {
        return xa_mod_chk_top_push(al_tail(forms), al_cons(f, stk));
      }
    } else {
      return xa_mod_chk_top_push(al_tail(forms), al_cons(f, stk));
    }
  }
}

/// Preflight gate rejecting misplaced `(module ...)` or `(import ...)` forms anywhere outside top level.
[[nodiscard]] AlVal xa_mod_chk_nested_modimp(auto forms) {
  return xa_mod_chk_expr_loop(xa_mod_chk_top_push(forms, nullptr));
}

/// Extracts the owning module name before the final `/` of a qualified function name (or nil if top-level).
[[nodiscard]] AlVal xa_mod_priv_of_fn(auto fnm) {
  const auto low = al_string_downcase(fnm);
  const auto sl = xa_mod_last_slash(low, int64_t{0}, int64_t{-1});
  if (sl < int64_t{0}) {
    return nullptr;
  } else {
    return al_sub(low, int64_t{0}, sl);
  }
}

/// Walks quoted/quasiquoted data to ensure macro expansions cannot smuggle private `mod/sym` references across modules.
[[nodiscard]] AlVal xa_mod_chk_priv_quote(auto stk, auto privmap, auto ownmod) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto stk0 = al_if(al_is_pair(stk), [&]() { return stk; }, [&]() { return al_list(stk); });
    const auto q = al_head(stk0);
    const auto rem = al_tail(stk0);
    if (al_is_sym(q)) {
      [[maybe_unused]] const auto _ok = xa_mod_priv_fail(al_string_downcase(al_str(q)), privmap, ownmod);
      return xa_mod_chk_priv_quote(rem, privmap, ownmod);
    } else if (al_is_pair(q)) {
      return xa_mod_chk_priv_quote(al_cons(al_head(q), al_cons(al_tail(q), rem)), privmap, ownmod);
    } else {
      return xa_mod_chk_priv_quote(rem, privmap, ownmod);
    }
  }
}

/// Collects type expressions from typed `(var Type ...)` parameter or `bind`/`mv-let` binder entries.
[[nodiscard]] AlVal xa_mod_push_param_types(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return acc;
  } else {
    const auto p = al_head(ps);
    return xa_mod_push_param_types(
      al_tail(ps),
      al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_cons(al_nth(int64_t{1}, p), acc); }, [&]() { return acc; })
    );
  }
}

/// Collects type expressions from typed `((var Type) init)` bindings in `let`/`let*`/`par-let`.
[[nodiscard]] AlVal xa_mod_push_let_lhs_types(auto bnds, auto acc) {
  if (al_is_null(al_is_pair(bnds))) {
    return acc;
  } else {
    const auto b = al_head(bnds);
    return xa_mod_push_let_lhs_types(
      al_tail(bnds),
      al_if((al_is_pair(b) && al_is_pair(al_head(b)) && al_is_pair(al_tail(al_head(b)))), [&]() { return al_cons(al_nth(int64_t{1}, al_head(b)), acc); }, [&]() { return acc; })
    );
  }
}

/// Explicit-stack post-expansion privacy enforcer ensuring no code outside a module references its non-exported symbols
/// (checking inline `let`/`lambda`/`bind` type annotations too when `chk-types-p` is non-nil; a dotted tail such as an
/// improper field spec is walked as one more element, leaving its diagnostic to the validators).
[[nodiscard]] AlVal xa_mod_chk_priv_loop_ex(auto stk, auto privmap, auto ownmod, auto chk_types_p) {
  if (al_is_null(privmap) || al_is_null(stk)) {
    return true;
  } else {
    const auto stk0 = al_if(al_is_pair(stk), [&]() { return stk; }, [&]() { return al_list(stk); });
    const auto e = al_head(stk0);
    const auto rem = al_tail(stk0);
    if (al_is_sym(e)) {
      [[maybe_unused]] const auto _ok = xa_mod_priv_fail(al_string_downcase(al_str(e)), privmap, ownmod);
      return xa_mod_chk_priv_loop_ex(rem, privmap, ownmod, chk_types_p);
    } else if (al_is_null(al_is_pair(e))) {
      return xa_mod_chk_priv_loop_ex(rem, privmap, ownmod, chk_types_p);
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      if (al_is_sym(hd)) {
        const auto hn = al_string_downcase(al_str(hd));
        if (al_equal(hn, "__xa_vec_lit") || al_equal(hn, "quote") || al_equal(hn, "quasiquote")) {
          [[maybe_unused]] const auto _qok = xa_mod_chk_priv_quote(args, privmap, ownmod);
          return xa_mod_chk_priv_loop_ex(rem, privmap, ownmod, chk_types_p);
        } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
          [[maybe_unused]] const auto _tok = [&]() -> AlVal {
            if (al_truthy(chk_types_p) && al_is_pair(args)) {
              return xa_mod_chk_priv_quote(
                xa_mod_push_let_lhs_types(al_head(args), nullptr),
                privmap,
                ownmod
              );
            } else {
              return true;
            }
          }();
          return xa_mod_chk_priv_loop_ex(
            xa_rev_prepend_safe(al_tail(args), xa_push_mc_rhss_safe(al_head(args), rem)),
            privmap,
            ownmod,
            chk_types_p
          );
        } else if (al_equal(hn, "lambda")) {
          const auto lh = xa_parse_lambda_hdr(args);
          [[maybe_unused]] const auto _tok = [&]() -> AlVal {
            if (al_truthy(chk_types_p)) {
              const auto ts0 = xa_mod_push_param_types(al_nth(int64_t{0}, lh), nullptr);
              const auto ts1 = al_if(al_truthy(al_nth(int64_t{2}, lh)), [&]() { return al_cons(al_nth(int64_t{3}, lh), ts0); }, [&]() { return ts0; });
              return xa_mod_chk_priv_quote(ts1, privmap, ownmod);
            } else {
              return true;
            }
          }();
          return xa_mod_chk_priv_loop_ex(
            xa_rev_prepend_safe(al_nth(int64_t{4}, lh), rem),
            privmap,
            ownmod,
            chk_types_p
          );
        } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
          [[maybe_unused]] const auto _tok = al_if((al_truthy(chk_types_p) && al_is_pair(args)), [&]() { return xa_mod_chk_priv_quote(xa_mod_push_param_types(al_head(args), nullptr), privmap, ownmod); }, [&]() { return true; });
          return xa_mod_chk_priv_loop_ex(
            al_cons(al_nth(int64_t{1}, args), xa_rev_prepend_safe(al_tail(al_tail(args)), rem)),
            privmap,
            ownmod,
            chk_types_p
          );
        } else if (al_equal(hn, "case")) {
          return xa_mod_chk_priv_loop_ex(
            al_cons(al_head(args), xa_mod_push_clause_bodies(al_tail(args), rem)),
            privmap,
            ownmod,
            chk_types_p
          );
        } else if (al_equal(hn, "__xa_setq")) {
          return xa_mod_chk_priv_loop_ex(
            al_cons(al_head(args), al_cons(al_nth(int64_t{1}, args), rem)),
            privmap,
            ownmod,
            chk_types_p
          );
        } else if (al_equal(hn, "__xa_uniq")) {
          return xa_mod_chk_priv_uniq(args, rem, privmap, ownmod, chk_types_p);
        } else {
          return xa_mod_chk_priv_loop_ex(
            al_cons(hd, xa_rev_prepend_safe(args, rem)),
            privmap,
            ownmod,
            chk_types_p
          );
        }
      } else {
        return xa_mod_chk_priv_loop_ex(
          al_cons(hd, xa_rev_prepend_safe(args, rem)),
          privmap,
          ownmod,
          chk_types_p
        );
      }
    }
  }
}

/// Rejects top-level `(export ...)` declarations that try to re-export a private module-qualified symbol (impl helpers
/// and specializations included, through `xa-mod-priv-hit`).
[[nodiscard]] AlVal xa_mod_chk_export_priv(auto syms, auto privmap) {
  if (al_is_null(syms)) {
    return true;
  } else {
    const auto s = al_head(syms);
    [[maybe_unused]] const auto _ok = [&]() -> AlVal {
      if (al_is_sym(s)) {
        const auto low = al_string_downcase(al_str(s));
        if (!(al_is_null(xa_mod_priv_hit(low, privmap)))) {
          throw std::runtime_error(al_str(al_cat("Module error: cannot export private module symbol ", al_str(s))));
        } else {
          return true;
        }
      } else {
        return true;
      }
    }();
    return xa_mod_chk_export_priv(al_tail(syms), privmap);
  }
}

/// Enforces module privacy across a `defun`'s parameter types/predicates, return type/refinement, and body under `ownmod`.
[[nodiscard]] AlVal xa_mod_chk_defun_priv_in_ex(auto f, auto privmap, auto ownmod, auto chk_types_p) {
  const auto fntps = [&]() -> AlVal {
    if (al_is_pair(al_nth(int64_t{1}, f))) {
      return xa_str_list_to_avl(
        al_nth(int64_t{2}, xa_parse_fn_hdr(al_nth(int64_t{1}, f), "Function error")),
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto s0 = xa_mod_push_param_preds(al_nth(int64_t{2}, f), nullptr);
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
  const auto sp = al_if(al_truthy(al_head(sig)), [&]() { return xa_split_ret_refinement_tp(al_nth(int64_t{1}, sig), nullptr, nullptr, fntps); }, [&]() { return al_cons(nullptr, nullptr); });
  [[maybe_unused]] const auto _tok = [&]() -> AlVal {
    if (al_truthy(chk_types_p)) {
      const auto ts0 = xa_mod_push_param_types(al_nth(int64_t{2}, f), nullptr);
      const auto ts1 = al_if((al_truthy(al_head(sig)) && (!al_is_null(al_head(sp)))), [&]() { return al_cons(al_head(sp), ts0); }, [&]() { return ts0; });
      return xa_mod_chk_priv_quote(ts1, privmap, ownmod);
    } else {
      return true;
    }
  }();
  const auto s1 = al_if((!al_is_null(al_tail(sp))), [&]() { return al_cons(al_tail(sp), s0); }, [&]() { return s0; });
  const auto s2 = xa_rev_prepend_safe(al_nth(int64_t{4}, sig), s1);
  return xa_mod_chk_priv_loop_ex(s2, privmap, ownmod, chk_types_p);
}

/// Scans expanded forms for `__xa_mod_priv_meta` and `__xa_mod_top` markers to recover `privmap` and `authcounts`.
[[nodiscard]] AlVal xa_mod_find_privmeta(auto forms, auto hasmeta, auto privmap, auto hasauth, auto authcounts) {
  if (al_is_null(forms)) {
    return al_list(hasmeta, privmap, hasauth, authcounts);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "__xa_mod_priv_meta")) {
        const auto npm = al_if(al_is_null(privmap), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return privmap; });
        const auto nha = al_or(hasauth, [&]() -> AlVal { return al_is_pair(al_tail(al_tail(f))); });
        const auto nac = al_if((al_is_null(authcounts) && al_is_pair(al_tail(al_tail(f)))), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return authcounts; });
        return xa_mod_find_privmeta(al_tail(forms), true, npm, nha, nac);
      } else if (al_equal(hn, "__xa_mod_top")) {
        return xa_mod_find_privmeta(al_tail(forms), true, privmap, hasauth, authcounts);
      } else {
        return xa_mod_find_privmeta(al_tail(forms), hasmeta, privmap, hasauth, authcounts);
      }
    } else {
      return xa_mod_find_privmeta(al_tail(forms), hasmeta, privmap, hasauth, authcounts);
    }
  }
}

/// Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
/// definition or type name, the variant and field names a declaration derives definitions from
/// (`xa-mod-chk-mtop-members`), and every name a trait, impl or `extern-c` binds (module flattening leaves its own
/// trait and impl declarations unwrapped, so a wrapped one is macro output).
[[nodiscard]] AlVal xa_mod_chk_mtop_inner_def(auto inner) {
  if (al_is_pair(inner) && al_is_sym(al_head(inner)) && al_is_pair(al_tail(inner))) {
    const auto hn = al_string_downcase(al_str(al_head(inner)));
    if (al_equal(hn, "defun") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defmacro")) {
      const auto fn0 = xa_def_hdr_name(al_nth(int64_t{1}, inner));
      if (!al_is_null(fn0)) {
        return xa_mod_check_no_slash_sym(fn0, hn);
      } else {
        return true;
      }
    } else if (al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type")) {
      const auto hinfo = xa_parse_type_hdr(
        al_nth(int64_t{1}, inner),
        [&]() -> AlVal {
          if (al_equal(hn, "data")) {
            return "Data error";
          } else if (al_equal(hn, "type")) {
            return "Type error";
          } else {
            return "Struct error";
          }
        }()
      );
      const auto tname = al_nth(int64_t{0}, hinfo);
      if (al_string_find(tname, "/", int64_t{0}) >= int64_t{0}) {
        throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", tname)));
      } else {
        return xa_mod_chk_mtop_members(hn, inner);
      }
    } else if (al_truthy(xa_str_in(hn, "trait", "impl", "extern-c"))) {
      return xa_mod_chk_names_own(xa_mod_decl_names(hn, inner), nullptr);
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/// The lowercase names declaration `f` (head `hn`) binds globally, in order: a trait's name (`""` when its header is
/// malformed) and then its members (`xa-mod-trait-members`), an impl's methods, or an `extern-c` binding.
[[nodiscard]] AlVal xa_mod_decl_names(auto hn, auto f) {
  const auto a1 = al_if(al_is_pair(al_tail(f)), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
  if (al_equal(hn, "trait")) {
    return al_cons(al_if((al_is_pair(a1) && al_is_sym(al_head(a1)) && (!al_is_null(al_head(a1)))), [&]() { return al_string_downcase(al_str(al_head(a1))); }, [&]() { return ""; }), al_reverse(xa_mod_trait_members(
      al_if(al_is_pair(al_tail(f)), [&]() { return al_tail(al_tail(f)); }, [&]() { return nullptr; }),
      nullptr
    )));
  } else if (al_equal(hn, "impl")) {
    return al_reverse(xa_mod_impl_members(al_tail(f), nullptr));
  } else if (al_is_sym(a1) && (!al_is_null(a1))) {
    return al_list(al_string_downcase(al_str(a1)));
  } else {
    return nullptr;
  }
}

/// The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
/// method `(def m ...)` and associated type `(:type Name ...)`; the `:super` clause names other traits and is skipped.
[[nodiscard]] AlVal xa_mod_trait_members(auto ms, auto acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else if (al_truthy(xa_tr_super_kw_p(al_head(ms))) && al_is_pair(al_tail(ms))) {
    return xa_mod_trait_members(al_tail(al_tail(ms)), acc);
  } else {
    const auto m = al_head(ms);
    const auto s = [&]() -> AlVal {
      if (!al_is_pair(m)) {
        return nullptr;
      } else if (al_truthy(xa_trmp_assoc_entry_p(m)) || al_truthy(xa_mod_trait_def_entry_p(m))) {
        return xa_nth_safe(int64_t{1}, m);
      } else {
        return al_head(m);
      }
    }();
    return xa_mod_trait_members(
      al_tail(ms),
      al_if((al_is_sym(s) && (!al_is_null(s))), [&]() { return al_cons(al_string_downcase(al_str(s)), acc); }, [&]() { return acc; })
    );
  }
}

/// The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed), each read as
/// `xa-tr-impl-owner-loop` reads the first (whose module owns the impl).
[[nodiscard]] AlVal xa_mod_impl_members(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    const auto x = al_head(xs);
    return xa_mod_impl_members(
      al_tail(xs),
      [&]() -> AlVal {
        if (al_is_pair(x) &&
          al_is_sym(al_head(x)) &&
          (!al_is_null(al_head(x))) &&
          al_truthy(xa_str_in(al_string_downcase(al_str(al_head(x))), "def", "defun", "def-", "defun-local")) &&
          al_is_pair(al_tail(x)) &&
          al_is_sym(al_nth(int64_t{1}, x)) &&
          (!(al_is_null(al_nth(int64_t{1}, x))))) {
          return al_cons(al_string_downcase(al_str(al_nth(int64_t{1}, x))), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
/// `own/<member>`, so a top-level declaration (nil `own`) or one that macro output wraps binds `/`-free names only.
[[nodiscard]] AlVal xa_mod_chk_names_own(auto names, auto own) {
  if (al_is_null(names)) {
    return true;
  } else if ((al_string_find(al_head(names), "/", int64_t{0}) >= int64_t{0}) &&
    (al_is_null(own) || (!(al_equal(xa_tr_name_mod(al_head(names)), own))))) {
    throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", al_head(names))));
  } else {
    return xa_mod_chk_names_own(al_tail(names), own);
  }
}

/// The `xa-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
/// member names that are names under every struct reading (`xa-mod-gen-sure-fields`); the guard checks the rest.
[[nodiscard]] AlVal xa_mod_chk_mtop_members(auto hn, auto f) {
  if (al_equal(hn, "data")) {
    return xa_mod_chk_variant_members(al_tail(al_tail(f)), "");
  } else if (al_equal(hn, "type")) {
    return true;
  } else {
    return xa_mod_chk_no_slash_names(xa_mod_gen_sure_fields(al_tail(al_tail(f))));
  }
}

/// Reports whether `nm` is a generated XAO prelude-mangled name `__xam_p<digits>_...`, whose embedded `/` is
/// internal mangling rather than a module qualifier.
[[nodiscard]] AlVal xa_mod_xam_mangled_p(auto nm) {
  return al_and(
    (al_len(nm) >= int64_t{8}),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_sub(nm, int64_t{0}, int64_t{7}), "__xam_p"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto c = al_at_c<7>(nm);
            return ((c >= int64_t{48}) && (c <= int64_t{57}));
          }();
        }
      );
    }
  );
}

/// Owning module of a definition the enforcement pass walks: the module prefix of a `mod/name` definition, or,
/// for an impl helper the trait lowering generated under the shared global naming contract, the module whose
/// `(impl ...)` wrote it, recorded by Pass B under `__xat_own:<helper>`.
[[nodiscard]] AlVal xa_mod_own_of_def(auto lowfn, auto hassl, auto privmap) {
  if (al_truthy(hassl)) {
    return xa_mod_priv_of_fn(lowfn);
  } else {
    const auto hit = al_if((al_truthy(xa_tr_impl_helper_p(lowfn)) || al_truthy(xa_tr_bimpl_name_p(lowfn))), [&]() { return xa_avl_get(al_cat("__xat_own:", lowfn), privmap); }, [&]() { return nullptr; });
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      return al_tail(hit);
    }
  }
}

/// Tests whether a name is one of the `__xat_impl_` helpers the trait lowering owns.
[[nodiscard]] AlVal xa_tr_impl_helper_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) >= int64_t{11}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{11}), "__xat_impl_"));
}

/// Post-expansion module security pass stripping `__xa_mod_*` wrappers, enforcing privacy, and verifying
/// authorized `/` defs (`chk-types-p` enables type-annotation privacy checks before type-alias expansion).
[[nodiscard]] AlVal xa_mod_enforce_loop(auto forms, auto privmap, auto hasauth, auto authcounts, auto chk_types_p, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "__xa_mod_priv_meta")) {
        return xa_mod_enforce_loop(al_tail(forms), privmap, hasauth, authcounts, chk_types_p, acc);
      } else if (al_equal(hn, "__xa_type_meta")) {
        return xa_mod_enforce_loop(
          al_tail(forms),
          privmap,
          hasauth,
          authcounts,
          chk_types_p,
          al_cons(f, acc)
        );
      } else if (al_equal(hn, "__xa_mod_top")) {
        const auto ownmod = al_nth(int64_t{1}, f);
        const auto inner = al_nth(int64_t{2}, f);
        [[maybe_unused]] const auto _ns = xa_mod_chk_mtop_inner_def(inner);
        [[maybe_unused]] const auto _ok = xa_mod_chk_priv_loop_ex(al_list(inner), privmap, ownmod, chk_types_p);
        return xa_mod_enforce_loop(
          al_tail(forms),
          privmap,
          hasauth,
          authcounts,
          chk_types_p,
          al_cons(inner, acc)
        );
      } else if (al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-")) {
        const auto fn0 = al_if(al_is_pair(al_tail(f)), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
        if ((!al_is_null(fn0)) && al_is_pair(al_tail(al_tail(f)))) {
          const auto lowfn = al_string_downcase(al_str(fn0));
          const auto is_xamp = xa_mod_xam_mangled_p(lowfn);
          const auto hassl = ((!al_truthy(is_xamp)) && (al_string_find(lowfn, "/", int64_t{0}) >= int64_t{0}));
          const auto cr = al_if((al_truthy(hassl) && al_truthy(hasauth)), [&]() { return xa_mod_ac_consume(al_cat("fn:", lowfn), authcounts); }, [&]() { return al_cons(true, authcounts); });
          [[maybe_unused]] const auto _auth = [&]() -> AlVal {
            if (al_is_null(al_head(cr))) {
              throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", al_str(fn0))));
            } else {
              return true;
            }
          }();
          const auto ownmod = xa_mod_own_of_def(lowfn, hassl, privmap);
          [[maybe_unused]] const auto _ok = xa_mod_chk_defun_priv_in_ex(f, privmap, ownmod, chk_types_p);
          const auto nf = [&]() -> AlVal {
            if ((al_equal(hn, "defun") || al_equal(hn, "def")) &&
              (!(al_is_null(xa_mod_priv_hit(lowfn, privmap))))) {
              return al_cons(al_sym("defun-local"), al_tail(f));
            } else {
              return f;
            }
          }();
          return xa_mod_enforce_loop(
            al_tail(forms),
            privmap,
            hasauth,
            al_tail(cr),
            chk_types_p,
            al_cons(nf, acc)
          );
        } else {
          [[maybe_unused]] const auto _ok = xa_mod_chk_priv_loop_ex(al_list(f), privmap, nullptr, chk_types_p);
          return xa_mod_enforce_loop(
            al_tail(forms),
            privmap,
            hasauth,
            authcounts,
            chk_types_p,
            al_cons(f, acc)
          );
        }
      } else if (al_equal(hn, "defmacro")) {
        if (al_is_pair(al_tail(f)) && al_is_sym(al_nth(int64_t{1}, f))) {
          const auto lowfn = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
          const auto is_xamp = xa_mod_xam_mangled_p(lowfn);
          const auto hassl = ((!al_truthy(is_xamp)) && (al_string_find(lowfn, "/", int64_t{0}) >= int64_t{0}));
          const auto cr = al_if((al_truthy(hassl) && al_truthy(hasauth)), [&]() { return xa_mod_ac_consume(al_cat("mac:", lowfn), authcounts); }, [&]() { return al_cons(true, authcounts); });
          [[maybe_unused]] const auto _auth = [&]() -> AlVal {
            if (al_is_null(al_head(cr))) {
              throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", al_str(al_nth(int64_t{1}, f)))));
            } else {
              return true;
            }
          }();
          const auto ownmod = al_if(al_truthy(hassl), [&]() { return xa_mod_priv_of_fn(lowfn); }, [&]() { return nullptr; });
          [[maybe_unused]] const auto _ok = xa_mod_chk_priv_loop_ex(al_tail(al_tail(al_tail(f))), privmap, ownmod, chk_types_p);
          return xa_mod_enforce_loop(
            al_tail(forms),
            privmap,
            hasauth,
            al_tail(cr),
            chk_types_p,
            al_cons(f, acc)
          );
        } else {
          [[maybe_unused]] const auto _ok = xa_mod_chk_priv_loop_ex(al_list(f), privmap, nullptr, chk_types_p);
          return xa_mod_enforce_loop(
            al_tail(forms),
            privmap,
            hasauth,
            authcounts,
            chk_types_p,
            al_cons(f, acc)
          );
        }
      } else if (al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type")) {
        if (al_is_pair(al_tail(f))) {
          const auto hinfo = xa_parse_type_hdr(
            al_nth(int64_t{1}, f),
            [&]() -> AlVal {
              if (al_equal(hn, "data")) {
                return "Data error";
              } else if (al_equal(hn, "type")) {
                return "Type error";
              } else {
                return "Struct error";
              }
            }()
          );
          const auto tname = al_nth(int64_t{0}, hinfo);
          const auto hassl = (al_string_find(tname, "/", int64_t{0}) >= int64_t{0});
          const auto cr = al_if((al_truthy(hassl) && al_truthy(hasauth)), [&]() { return xa_mod_ac_consume(al_cat("typ:", tname), authcounts); }, [&]() { return al_cons(true, authcounts); });
          [[maybe_unused]] const auto _auth = [&]() -> AlVal {
            if (al_is_null(al_head(cr))) {
              throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", tname)));
            } else {
              return true;
            }
          }();
          const auto ownmod = al_if(al_truthy(hassl), [&]() { return xa_mod_priv_of_fn(tname); }, [&]() { return nullptr; });
          [[maybe_unused]] const auto _ok = xa_mod_chk_priv_loop_ex(al_tail(al_tail(f)), privmap, ownmod, chk_types_p);
          return xa_mod_enforce_loop(
            al_tail(forms),
            privmap,
            hasauth,
            al_tail(cr),
            chk_types_p,
            al_cons(f, acc)
          );
        } else {
          [[maybe_unused]] const auto _ok = xa_mod_chk_priv_loop_ex(al_list(f), privmap, nullptr, chk_types_p);
          return xa_mod_enforce_loop(
            al_tail(forms),
            privmap,
            hasauth,
            authcounts,
            chk_types_p,
            al_cons(f, acc)
          );
        }
      } else if (al_equal(hn, "export")) {
        [[maybe_unused]] const auto _ok = xa_mod_chk_export_priv(al_tail(f), privmap);
        return xa_mod_enforce_loop(
          al_tail(forms),
          privmap,
          hasauth,
          authcounts,
          chk_types_p,
          al_cons(f, acc)
        );
      } else if (al_truthy(xa_str_in(hn, "trait", "impl", "extern-c"))) {
        const auto names = xa_mod_decl_names(hn, f);
        const auto own = al_if((al_is_null(names) || al_equal(hn, "extern-c")), [&]() { return nullptr; }, [&]() { return xa_tr_name_mod(al_head(names)); });
        [[maybe_unused]] const auto _m = xa_mod_chk_names_own(names, own);
        const auto cr = [&]() -> AlVal {
          if (al_truthy(own) && al_truthy(hasauth)) {
            return xa_mod_ac_consume(
              al_if(al_equal(hn, "trait"), [&]() { return al_cat("trt:", al_head(names)); }, [&]() { return al_cat("imp:", own); }),
              authcounts
            );
          } else {
            return al_cons(true, authcounts);
          }
        }();
        [[maybe_unused]] const auto _auth = [&]() -> AlVal {
          if (al_truthy(al_head(cr))) {
            return true;
          } else {
            throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", al_head(names))));
          }
        }();
        [[maybe_unused]] const auto _ok = xa_mod_chk_priv_loop_ex(al_list(f), privmap, own, chk_types_p);
        return xa_mod_enforce_loop(
          al_tail(forms),
          privmap,
          hasauth,
          al_tail(cr),
          chk_types_p,
          al_cons(f, acc)
        );
      } else if (al_truthy(xa_str_in(hn, "__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta"))) {
        if (al_truthy(hasauth) &&
          al_is_pair(al_tail(f)) &&
          al_is_str(al_nth(int64_t{1}, f)) &&
          al_is_null(xa_trdyn_name_p(al_nth(int64_t{1}, f)))) {
          const auto tname = al_nth(int64_t{1}, f);
          if (al_string_find(tname, "/", int64_t{0}) >= int64_t{0}) {
            const auto cr = xa_mod_ac_consume(al_cat("typ:", tname), authcounts);
            [[maybe_unused]] const auto _auth = [&]() -> AlVal {
              if (al_is_null(al_head(cr))) {
                throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", tname)));
              } else {
                return true;
              }
            }();
            const auto ehit = xa_avl_get(al_cat("exp:", tname), al_tail(cr));
            const auto ac2 = al_if(al_is_null(ehit), [&]() { return al_tail(cr); }, [&]() { return xa_mod_ac_inc_list(al_tail(ehit), al_tail(cr)); });
            return xa_mod_enforce_loop(al_tail(forms), privmap, hasauth, ac2, chk_types_p, al_cons(f, acc));
          } else {
            return xa_mod_enforce_loop(
              al_tail(forms),
              privmap,
              hasauth,
              authcounts,
              chk_types_p,
              al_cons(f, acc)
            );
          }
        } else {
          return xa_mod_enforce_loop(
            al_tail(forms),
            privmap,
            hasauth,
            authcounts,
            chk_types_p,
            al_cons(f, acc)
          );
        }
      } else {
        [[maybe_unused]] const auto _ok = xa_mod_chk_priv_loop_ex(al_list(f), privmap, nullptr, chk_types_p);
        return xa_mod_enforce_loop(
          al_tail(forms),
          privmap,
          hasauth,
          authcounts,
          chk_types_p,
          al_cons(f, acc)
        );
      }
    } else {
      [[maybe_unused]] const auto _ok = xa_mod_chk_priv_loop_ex(al_list(f), privmap, nullptr, chk_types_p);
      return xa_mod_enforce_loop(
        al_tail(forms),
        privmap,
        hasauth,
        authcounts,
        chk_types_p,
        al_cons(f, acc)
      );
    }
  }
}

/// Entry point running post-expansion module privacy and authorization enforcement with explicit `chk-types-p`.
[[nodiscard]] AlVal xa_mod_enforce_privs_opts(auto forms, auto chk_types_p) {
  const auto mr = xa_mod_find_privmeta(forms, nullptr, nullptr, nullptr, nullptr);
  if (al_is_null(al_nth(int64_t{0}, mr))) {
    return forms;
  } else {
    [[maybe_unused]] const auto _gc = xa_mod_chk_gen_collisions(forms, nullptr);
    return xa_mod_enforce_loop(
      forms,
      al_nth(int64_t{1}, mr),
      al_nth(int64_t{2}, mr),
      al_nth(int64_t{3}, mr),
      chk_types_p,
      nullptr
    );
  }
}

/// Generated-name collision guard. Macro output in a `__xa_mod_top` wrapper defines global names (by design), so a
/// same-named definition with a different form from another scope (a module, or top-level code) would silently rebind
/// the first scope's calls; such a pair is rejected. Tracked: every `/`-free `def`/`def-`/`defun`/`defun-local` name
/// and every helper a `/`-free `struct`/`defstruct`/`data` declaration generates. One scope may repeat a name (last
/// wins) until a second scope binds it; from then on every definition of it, from any scope, must be equivalent. Every
/// declaration's member names are checked for a forged `/` too (`xa-mod-chk-decl-members`).
[[nodiscard]] AlVal xa_mod_chk_gen_collisions(auto forms, auto seen) {
  const auto units = xa_mod_gen_units(xa_mod_gen_own_all(nullptr, forms, nullptr), nullptr);
  return xa_mod_gen_scan(units, units, seen, nullptr, xa_mod_gen_decls(forms, nullptr));
}

/// Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`.
[[nodiscard]] AlVal xa_mod_gen_own_all(auto own, auto xs, auto rest) {
  return xa_append_fast(xa_mod_gen_own_rev(own, xs, nullptr), rest);
}

/// `(own . x)` for each form x of `xs`, preserving order.
[[nodiscard]] AlVal xa_mod_gen_own_rev(auto own, auto xs, auto acc) {
  if (al_is_pair(xs)) {
    return xa_mod_gen_own_rev(own, al_tail(xs), al_cons(al_cons(own, al_head(xs)), acc));
  } else {
    return al_reverse(acc);
  }
}

/// Lowercase head of a top-level form with at least one argument, or "".
[[nodiscard]] AlVal xa_mod_gen_head(auto f) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    (!al_is_null(al_head(f))) &&
    al_is_pair(al_tail(f))) {
    return al_string_downcase(al_str(al_head(f)));
  } else {
    return "";
  }
}

/// The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
/// a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
[[nodiscard]] AlVal xa_mod_gen_units(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else {
    const auto u = al_head(stk);
    const auto f = al_tail(u);
    const auto hn = xa_mod_gen_head(f);
    if (al_equal(hn, "__xa_mod_top") && al_is_pair(al_tail(al_tail(f)))) {
      return xa_mod_gen_units(
        al_cons(al_cons(al_nth(int64_t{1}, f), al_nth(int64_t{2}, f)), al_tail(stk)),
        acc
      );
    } else if (al_equal(hn, "progn") && al_truthy(xa_proper_list_p(f))) {
      return xa_mod_gen_units(xa_mod_gen_own_all(al_head(u), al_tail(f), al_tail(stk)), acc);
    } else {
      return xa_mod_gen_units(al_tail(stk), al_cons(u, acc));
    }
  }
}

/// Lowercase header name of a definition or type declaration `f`, or "" when it has none.
[[nodiscard]] AlVal xa_mod_gen_hdr_str(auto f) {
  const auto nm0 = xa_def_hdr_name(al_nth(int64_t{1}, f));
  if (al_is_sym(nm0) && (!al_is_null(nm0))) {
    return al_string_downcase(al_str(nm0));
  } else {
    return "";
  }
}

/// Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xa-mod-gen-note`, `decls` the declared
/// types of `xa-mod-gen-decls`.
[[nodiscard]] AlVal xa_mod_gen_scan(auto rest, auto units, auto seen, auto pins, auto decls) {
  if (al_is_null(rest)) {
    return true;
  } else {
    const auto own = al_head(al_head(rest));
    const auto f = al_tail(al_head(rest));
    const auto hn = xa_mod_gen_head(f);
    const auto r = [&]() -> AlVal {
      if (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local"))) {
        const auto nm = xa_mod_gen_hdr_str(f);
        if (al_equal(nm, "") || (al_string_find(nm, "/", int64_t{0}) >= int64_t{0})) {
          return al_cons(seen, pins);
        } else {
          return xa_mod_gen_note(
            nm,
            own,
            al_cons((al_truthy(xa_str_in(hn, "def", "defun")) ? al_sym("def") : al_sym("def-")), al_tail(f)),
            units,
            seen,
            pins,
            decls
          );
        }
      } else if (al_truthy(xa_str_in(hn, "struct", "defstruct", "data"))) {
        [[maybe_unused]] const auto _m = xa_mod_chk_decl_members(hn, f, decls);
        return xa_mod_gen_note_all(
          xa_mod_gen_decl_names(hn, f, decls),
          own,
          al_list(
            al_sym("__xa_gen_decl"),
            al_cons((al_equal(hn, "data") ? al_sym("data") : al_sym("struct")), al_tail(f))
          ),
          units,
          seen,
          pins,
          decls
        );
      } else {
        return al_cons(seen, pins);
      }
    }();
    return xa_mod_gen_scan(al_tail(rest), units, al_head(r), al_tail(r), decls);
  }
}

/// `xa-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`.
[[nodiscard]] AlVal xa_mod_gen_note_all(auto names, auto own, auto form, auto units, auto seen, auto pins, auto decls) {
  if (al_is_null(names)) {
    return al_cons(seen, pins);
  } else {
    const auto r = xa_mod_gen_note(al_head(names), own, form, units, seen, pins, decls);
    return xa_mod_gen_note_all(al_tail(names), own, form, units, al_head(r), al_tail(r), decls);
  }
}

/// Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
/// `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
/// redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
/// definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
/// until a comparison first needs `(list (xa-mod-gen-pins units nil decls))`.
[[nodiscard]] AlVal xa_mod_gen_note(auto nm, auto own, auto form, auto units, auto seen, auto pins, auto decls) {
  const auto hit = xa_avl_get(nm, seen);
  if (al_is_null(hit)) {
    return al_cons(xa_avl_put(nm, al_list(own, nullptr, nullptr, form), seen), pins);
  } else if (al_is_null(al_nth(int64_t{1}, al_tail(hit))) &&
    al_equal(own, al_nth(int64_t{0}, al_tail(hit)))) {
    return al_cons(xa_avl_put(nm, al_list(own, nullptr, nullptr, form), seen), pins);
  } else {
    const auto e = al_tail(hit);
    const auto pins1 = al_if(((!al_is_null(pins)) || al_equal(al_nth(int64_t{3}, e), form)), [&]() { return pins; }, [&]() { return al_list(xa_mod_gen_pins(units, nullptr, decls)); });
    if (al_truthy(xa_mod_gen_same_p(al_nth(int64_t{3}, e), form, al_head(pins1)))) {
      return al_cons(al_if(al_truthy(al_nth(int64_t{1}, e)), [&]() { return seen; }, [&]() { return xa_avl_put(nm, al_list(al_nth(int64_t{0}, e), true, own, al_nth(int64_t{3}, e)), seen); }), pins1);
    } else {
      throw std::runtime_error(al_str(al_cat("Module error: generated definition `", nm, "` in ", xa_mod_gen_scope(own), " conflicts with the one in ", xa_mod_gen_scope(al_if((al_truthy(al_nth(int64_t{1}, e)) && al_equal(own, al_nth(int64_t{0}, e))), [&]() { return al_nth(int64_t{2}, e); }, [&]() { return al_nth(int64_t{0}, e); })), " (macro-generated definition names are global; give each expansion a distinct name)")));
    }
  }
}

/// Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil.
[[nodiscard]] AlVal xa_mod_gen_scope(auto own) {
  if (al_is_null(own)) {
    return "top-level code";
  } else {
    return al_cat("module ", al_str(own));
  }
}

/// The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
/// qualified or unnamed one. `decls` as in `xa-mod-gen-sfields`.
[[nodiscard]] AlVal xa_mod_gen_decl_names(auto hn, auto f, auto decls) {
  const auto nm = xa_mod_gen_hdr_str(f);
  if (al_equal(nm, "") || (al_string_find(nm, "/", int64_t{0}) >= int64_t{0})) {
    return nullptr;
  } else if (al_equal(hn, "data")) {
    return xa_mod_gen_variant_names(al_tail(al_tail(f)), al_list(al_cat(nm, "-p")));
  } else {
    return xa_mres_field_names(
      nm,
      xa_mod_gen_sfields(al_nth(int64_t{1}, f), al_tail(al_tail(f)), decls),
      al_list(al_cat("make-", nm), al_cat(nm, "-p"))
    );
  }
}

/// Field specs of struct specs `r2` (header `hdr`), read as `xa-mac-struct-fields-in-with` does: a lone list spec
/// `(a X)`, or `(a X (pred ...))` with an inline refinement, is the typed field `a` when X is surely a type
/// (`xa-mod-gen-sure-type-p`, with the declared types `decls`); otherwise it may be the old-syntax field list `a X ...`,
/// decided later against the type table, whose names include the typed reading's, so its elements are returned.
[[nodiscard]] AlVal xa_mod_gen_sfields(auto hdr, auto r2, auto decls) {
  const auto f0 = al_if((al_is_pair(r2) && al_is_null(al_tail(r2))), [&]() { return al_head(r2); }, [&]() { return nullptr; });
  if (!al_is_pair(f0)) {
    return r2;
  } else if (al_is_sym(al_head(f0)) &&
    al_is_pair(al_tail(f0)) &&
    al_truthy(xa_ref_field_tail_ok_p(al_tail(al_tail(f0)))) &&
    al_truthy(xa_mod_gen_sure_type_p(al_nth(int64_t{1}, f0), hdr, decls))) {
    return r2;
  } else {
    return f0;
  }
}

/// Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
/// `(C ...)`, a `/`-qualified name, a `!` name (a unique container or an effect), a builtin type the reader takes bare
/// (`xa-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters.
[[nodiscard]] AlVal xa_mod_gen_sure_type_p(auto x, auto hdr, auto decls) {
  if (al_is_pair(x)) {
    return al_and(
      al_is_sym(al_head(x)),
      [&]() -> AlVal {
        return al_and((!al_is_null(al_head(x))), [&]() -> AlVal { return xa_proper_list_p(x); });
      }
    );
  } else if (al_is_sym(x) && (!al_is_null(x))) {
    const auto s = al_string_downcase(al_str(x));
    return al_or(
      (al_string_find(s, "/", int64_t{0}) >= int64_t{0}),
      [&]() -> AlVal {
        return al_or(
          ((al_len(s) > int64_t{1}) && al_equal(al_at_c<0>(s), int64_t{33})),
          [&]() -> AlVal {
            return al_or(
              xa_mod_gen_builtin_type_p(s),
              [&]() -> AlVal {
                return al_or(
                  (!(al_is_null(xa_avl_get(s, decls)))),
                  [&]() -> AlVal {
                    return al_and(al_is_pair(hdr), [&]() -> AlVal { return xa_mod_gen_sym_in_p(s, al_tail(hdr)); });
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

/// Builtin type names the struct reader takes as a bare field type: every primitive name (`xa-prim-type-name-p`, with
/// `num` and `number`, types even when a declaration shadows them) but the keywords `xa-is-type-expr-loop` refuses.
[[nodiscard]] AlVal xa_mod_gen_builtin_type_p(auto s) {
  return al_and(
    xa_prim_type_name_p(s),
    [&]() -> AlVal {
      return (!(al_truthy(xa_str_in(
        s,
        "values",
        "struct",
        "data",
        "type",
        "module",
        "import",
        "t",
        "nil",
        "_",
        "?",
        "or",
        "tuple"
      ))));
    }
  );
}

/// The lowercase names (a set) of the struct, defstruct, data and type declarations the struct reader knows as declared
/// types: each written directly at top level or as the form of a `(__xa_mod_top mod form)` wrapper, whose headers
/// `xa-mac-collect-hdrs` registers (a `progn` body is not registered, so its types stay unknown to the reader).
[[nodiscard]] AlVal xa_mod_gen_decls(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f0 = al_head(forms);
    const auto f = al_if((al_equal(xa_mod_gen_head(f0), "__xa_mod_top") && al_is_pair(al_tail(al_tail(f0)))), [&]() { return al_nth(int64_t{2}, f0); }, [&]() { return f0; });
    const auto decl_p = al_and(
      al_is_pair(f),
      [&]() -> AlVal {
        return al_and(
          al_is_sym(al_head(f)),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(f)),
              [&]() -> AlVal {
                return xa_str_in(al_string_downcase(al_str(al_head(f))), "struct", "defstruct", "data", "type");
              }
            );
          }
        );
      }
    );
    const auto nm = al_if(al_truthy(decl_p), [&]() { return xa_mod_gen_hdr_str(f); }, [&]() { return ""; });
    return xa_mod_gen_decls(
      al_tail(forms),
      al_if(al_equal(nm, ""), [&]() { return acc; }, [&]() { return xa_avl_put(nm, true, acc); })
    );
  }
}

/// Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`), whose generated
/// constructor, predicate or accessor would define another module's qualified function: every struct field (read with
/// `decls`, `xa-mod-gen-sfields`) and variant field must be `/`-free under any type name, and every variant too under an
/// unqualified type; a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/`.
[[nodiscard]] AlVal xa_mod_chk_decl_members(auto hn, auto f, auto decls) {
  const auto nm = xa_mod_gen_hdr_str(f);
  const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if (al_equal(hn, "data")) {
    return xa_mod_chk_variant_members(
      al_tail(al_tail(f)),
      al_if((sl < int64_t{0}), [&]() { return ""; }, [&]() { return al_sub(nm, int64_t{0}, (sl + int64_t{1})); })
    );
  } else {
    return xa_mod_chk_no_slash_names(xa_mod_gen_sfields(al_nth(int64_t{1}, f), al_tail(al_tail(f)), decls));
  }
}

/// Checks data variants `vars` for `xa-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
/// of its qualified type (empty for an unqualified type), and a variant field never.
[[nodiscard]] AlVal xa_mod_chk_variant_members(auto vars, auto pfx) {
  if (!al_is_pair(vars)) {
    return true;
  } else {
    const auto v = al_head(vars);
    const auto vs = al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; });
    const auto vn = al_if((al_is_sym(vs) && (!al_is_null(vs))), [&]() { return al_string_downcase(al_str(vs)); }, [&]() { return ""; });
    const auto own_p = ((al_len(pfx) > int64_t{0}) &&
      (al_len(vn) >= al_len(pfx)) &&
      al_equal(al_sub(vn, int64_t{0}, al_len(pfx)), pfx));
    [[maybe_unused]] const auto _vn = [&]() -> AlVal {
      if (al_string_find(vn, "/", (al_truthy(own_p) ? al_len(pfx) : int64_t{0})) >= int64_t{0}) {
        throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", al_str(vs))));
      } else {
        return true;
      }
    }();
    [[maybe_unused]] const auto _vf = al_if(al_is_pair(v), [&]() { return xa_mod_chk_no_slash_names(al_tail(v)); }, [&]() { return true; });
    return xa_mod_chk_variant_members(al_tail(vars), pfx);
  }
}

/// Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`).
[[nodiscard]] AlVal xa_mod_chk_no_slash_names(auto specs) {
  if (!al_is_pair(specs)) {
    return true;
  } else {
    const auto fs = xa_mac_field_name(al_head(specs));
    [[maybe_unused]] const auto _ok = [&]() -> AlVal {
      if (al_is_sym(fs) &&
        (!al_is_null(fs)) &&
        (al_string_find(al_str(fs), "/", int64_t{0}) >= int64_t{0})) {
        throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", al_str(fs))));
      } else {
        return true;
      }
    }();
    return xa_mod_chk_no_slash_names(al_tail(specs));
  }
}

/// The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)` or
/// `(a X (pred ...))` gives only `a` (X is a field only when it is no type, so then it carries no `/`, and only the
/// declared-type-aware guard can tell a refinement from a field); every other spec list is all fields.
[[nodiscard]] AlVal xa_mod_gen_sure_fields(auto r2) {
  const auto f0 = al_if((al_is_pair(r2) && al_is_null(al_tail(r2))), [&]() { return al_head(r2); }, [&]() { return nullptr; });
  if (!al_is_pair(f0)) {
    return r2;
  } else if (al_is_sym(al_head(f0)) &&
    al_is_pair(al_tail(f0)) &&
    al_truthy(xa_ref_field_tail_ok_p(al_tail(al_tail(f0))))) {
    return al_list(al_head(f0));
  } else {
    return f0;
  }
}

/// Whether some symbol of list `xs` has the lowercase name `s`.
[[nodiscard]] AlVal xa_mod_gen_sym_in_p(auto s, auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_equal(al_string_downcase(al_str(al_head(xs))), s)) {
    return true;
  } else {
    return xa_mod_gen_sym_in_p(s, al_tail(xs));
  }
}

/// The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`.
[[nodiscard]] AlVal xa_mod_gen_variant_names(auto vars, auto acc) {
  if (!al_is_pair(vars)) {
    return acc;
  } else {
    const auto v = al_head(vars);
    const auto vs = al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; });
    const auto vn = al_if((al_is_sym(vs) && (!al_is_null(vs))), [&]() { return al_string_downcase(al_str(vs)); }, [&]() { return ""; });
    return xa_mod_gen_variant_names(
      al_tail(vars),
      [&]() -> AlVal {
        if (al_equal(vn, "") || (al_string_find(vn, "/", int64_t{0}) >= int64_t{0})) {
          return acc;
        } else if (al_is_pair(v)) {
          return xa_mres_vfield_names(vn, al_tail(v), al_cons(vn, al_cons(al_cat(vn, "-p"), acc)));
        } else {
          return al_cons(vn, al_cons(al_cat(vn, "-p"), acc));
        }
      }()
    );
  }
}

/// True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
/// their local names, so two expansions of one hygienic macro match. A gensym in `pins` (it names a global or is used as
/// data somewhere) must match exactly: copies that call their own expansion's hidden helper, or compare against their
/// own expansion's quoted tag, never compare equal.
[[nodiscard]] AlVal xa_mod_gen_same_p(auto a, auto b, auto pins) {
  return al_or(
    al_equal(a, b),
    [&]() -> AlVal {
      return xa_mpm_tokens_eq(
        xa_mod_gen_canon(al_list(a), nullptr, nullptr, int64_t{0}, pins),
        xa_mod_gen_canon(al_list(b), nullptr, nullptr, int64_t{0}, pins)
      );
    }
  );
}

/// `xa-mpm-canon-loop` keeping every symbol of `pins` (lowercase names) as a plain symbol.
[[nodiscard]] AlVal xa_mod_gen_canon(auto stk, auto acc, auto idmap, auto nid, auto pins) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x)) {
      return xa_mod_gen_canon(rem, al_cons(al_cons("n", nullptr), acc), idmap, nid, pins);
    } else if (al_is_sym(x)) {
      const auto s = al_str(x);
      const auto ls = al_string_downcase(s);
      const auto sp = al_if(al_is_null(xa_avl_get(ls, pins)), [&]() { return xa_mpm_mg_span(ls); }, [&]() { return nullptr; });
      if (al_is_null(sp)) {
        return xa_mod_gen_canon(rem, al_cons(al_cons("s", s), acc), idmap, nid, pins);
      } else {
        const auto id = al_sub(s, (al_head(sp) + int64_t{5}), al_tail(sp));
        const auto hit = xa_avl_get(id, idmap);
        const auto k = al_if(al_is_null(hit), [&]() { return nid; }, [&]() { return al_tail(hit); });
        return xa_mod_gen_canon(
          rem,
          al_cons(al_cons("g", al_cat(al_sub(s, int64_t{0}, al_head(sp)), "__mg_c", al_str(k), al_sub(s, al_tail(sp), al_len(s)))), acc),
          al_if(al_is_null(hit), [&]() { return xa_avl_put(id, k, idmap); }, [&]() { return idmap; }),
          al_if(al_is_null(hit), [&]() { return (nid + int64_t{1}); }, [&]() { return nid; }),
          pins
        );
      }
    } else if (al_is_pair(x)) {
      return xa_mod_gen_canon(
        al_cons(al_head(x), al_cons(al_tail(x), rem)),
        al_cons(al_cons("p", nullptr), acc),
        idmap,
        nid,
        pins
      );
    } else if (al_is_vec(x)) {
      return xa_mod_gen_canon(
        xa_umac_push_vec(x, int64_t{0}, al_len(x), rem),
        al_cons(al_cons("v", al_len(x)), acc),
        idmap,
        nid,
        pins
      );
    } else {
      return xa_mod_gen_canon(rem, al_cons(al_cons("a", x), acc), idmap, nid, pins);
    }
  }
}

/// The gensym-bearing (`__mg_`) names (lowercase set) that `xa-mod-gen-same-p` must compare exactly, over the top-level
/// `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
/// and every gensym used as data (`xa-mod-gen-pin-walk`); in any other top-level form, every gensym. What is left is a
/// gensym used only as a local name inside one definition, whose consistent renaming keeps the definition's meaning.
[[nodiscard]] AlVal xa_mod_gen_pins(auto units, auto acc, auto decls) {
  if (al_is_null(units)) {
    return acc;
  } else {
    const auto f = al_tail(al_head(units));
    const auto hn = xa_mod_gen_head(f);
    return xa_mod_gen_pins(
      al_tail(units),
      [&]() -> AlVal {
        if (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local"))) {
          return xa_mod_gen_pin_walk(
            al_list(al_cons(f, nullptr)),
            xa_mod_gen_pin_strs(al_list(xa_mod_gen_hdr_str(f)), acc)
          );
        } else if (al_truthy(xa_str_in(hn, "struct", "defstruct", "data"))) {
          return xa_mod_gen_pin_walk(
            al_list(al_cons(f, nullptr)),
            xa_mod_gen_pin_strs(
              al_cons(xa_mod_gen_hdr_str(f), xa_mod_gen_decl_names(hn, f, decls)),
              acc
            )
          );
        } else {
          return xa_mod_gen_pin_walk(al_list(al_cons(f, true)), acc);
        }
      }(),
      decls
    );
  }
}

/// Adds each gensym-bearing name of `strs` to the set `acc`.
[[nodiscard]] AlVal xa_mod_gen_pin_strs(auto strs, auto acc) {
  if (al_is_null(strs)) {
    return acc;
  } else if (al_string_find(al_head(strs), "__mg_", int64_t{0}) >= int64_t{0}) {
    return xa_mod_gen_pin_strs(al_tail(strs), xa_avl_put(al_head(strs), true, acc));
  } else {
    return xa_mod_gen_pin_strs(al_tail(strs), acc);
  }
}

/// Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
/// that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
/// form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a
/// `quasiquote` template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code.
[[nodiscard]] AlVal xa_mod_gen_pin_walk(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(al_head(stk));
    const auto d = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    const auto hn = al_if((al_is_pair(x) && al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))), [&]() { return al_string_downcase(al_str(al_head(x))); }, [&]() { return ""; });
    if (al_is_sym(x) && (!al_is_null(x))) {
      return xa_mod_gen_pin_walk(
        rem,
        al_if(al_truthy(d), [&]() { return xa_mod_gen_pin_strs(al_list(al_string_downcase(al_str(x))), acc); }, [&]() { return acc; })
      );
    } else if (al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit"))) {
      return xa_mod_gen_pin_walk(al_cons(al_cons(al_tail(x), true), rem), acc);
    } else if (al_equal(hn, "quasiquote")) {
      return xa_mod_gen_pin_walk(
        al_cons(al_cons(al_tail(x), [&]() -> AlVal {
          if (al_is_null(d)) {
            return int64_t{1};
          } else if (al_eq(d, true)) {
            return true;
          } else {
            return (d + int64_t{1});
          }
        }()), rem),
        acc
      );
    } else if (al_truthy(xa_str_in(hn, "unquote", "unquote-splicing")) && al_is_int(d)) {
      return xa_mod_gen_pin_walk(
        al_cons(al_cons(al_tail(x), al_if((d > int64_t{1}), [&]() { return (d - int64_t{1}); }, [&]() { return nullptr; })), rem),
        acc
      );
    } else if (al_equal(hn, "case") && al_is_pair(al_tail(x))) {
      return xa_mod_gen_pin_walk(
        al_cons(al_cons(al_nth(int64_t{1}, x), d), xa_mod_gen_pin_clauses(al_tail(al_tail(x)), d, rem)),
        acc
      );
    } else if (al_truthy(xa_str_in(hn, "record", "!record"))) {
      return xa_mod_gen_pin_walk(xa_mod_gen_pin_rec(al_tail(x), d, rem), acc);
    } else if (al_is_pair(x)) {
      return xa_mod_gen_pin_walk(
        al_cons(al_cons(al_head(x), d), al_cons(al_cons(al_tail(x), d), rem)),
        acc
      );
    } else if (al_is_vec(x)) {
      return xa_mod_gen_pin_walk(xa_mod_gen_pin_vec(x, int64_t{0}, al_len(x), rem), acc);
    } else {
      return xa_mod_gen_pin_walk(rem, acc);
    }
  }
}

/// Pushes the items `its` of a record type onto `rem` for `xa-mod-gen-pin-walk`: each field's key as data, the rest of
/// the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d`.
[[nodiscard]] AlVal xa_mod_gen_pin_rec(auto its, auto d, auto rem) {
  if (!al_is_pair(its)) {
    return al_cons(al_cons(its, d), rem);
  } else if (al_is_pair(al_head(its))) {
    return xa_mod_gen_pin_rec(
      al_tail(its),
      d,
      al_cons(al_cons(al_head(al_head(its)), true), al_cons(al_cons(al_tail(al_head(its)), d), rem))
    );
  } else {
    return xa_mod_gen_pin_rec(al_tail(its), d, al_cons(al_cons(al_head(its), d), rem));
  }
}

/// Pushes the elements of vector `v` from index `i` onto `rem` as data items.
[[nodiscard]] AlVal xa_mod_gen_pin_vec(auto v, auto i, auto n, auto rem) {
  if (i >= n) {
    return rem;
  } else {
    return xa_mod_gen_pin_vec(v, (i + int64_t{1}), n, al_cons(al_cons(al_at(v, i), true), rem));
  }
}

/// Pushes the `case` clauses `cls` onto `rem` for `xa-mod-gen-pin-walk`: each clause's keys as data, its body as `d`.
[[nodiscard]] AlVal xa_mod_gen_pin_clauses(auto cls, auto d, auto rem) {
  if (!al_is_pair(cls)) {
    return al_cons(al_cons(cls, d), rem);
  } else if (al_is_pair(al_head(cls))) {
    return xa_mod_gen_pin_clauses(
      al_tail(cls),
      d,
      al_cons(al_cons(al_head(al_head(cls)), true), al_cons(al_cons(al_tail(al_head(cls)), d), rem))
    );
  } else {
    return xa_mod_gen_pin_clauses(al_tail(cls), d, al_cons(al_cons(al_head(cls), d), rem));
  }
}

/// Non-stripping pre-pass checking module privacy and `authcounts` before alias expansion or between macro waves.
[[nodiscard]] AlVal xa_mod_chk_privs_pre(auto forms) {
  const auto mr = xa_mod_find_privmeta(forms, nullptr, nullptr, nullptr, nullptr);
  if (al_is_null(al_nth(int64_t{0}, mr))) {
    return true;
  } else {
    [[maybe_unused]] const auto _ok = xa_mod_enforce_loop(
      forms,
      al_nth(int64_t{1}, mr),
      al_nth(int64_t{2}, mr),
      al_nth(int64_t{3}, mr),
      true,
      nullptr
    );
    return true;
  }
}

/// Entry point running post-expansion module privacy and authorization enforcement whenever module metadata is present.
[[nodiscard]] AlVal xa_mod_enforce_privs(auto forms) {
  return xa_mod_enforce_privs_opts(forms, true);
}

/// Extracts the function name symbol from either a plain symbol or a generic `(name tp1 ...)` header.
[[nodiscard]] AlVal xa_def_hdr_name(auto hdr) {
  if (al_is_sym(hdr)) {
    return hdr;
  } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
    return al_head(hdr);
  } else {
    return nullptr;
  }
}

/// Fast-path scan checking whether top-level forms or XIF metas contain any `(type ...)` alias definitions.
[[nodiscard]] AlVal xa_ta_has_alias_p(auto forms, auto ifm) {
  if (al_is_pair(forms)) {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "type")) {
      return true;
    } else {
      return xa_ta_has_alias_p(al_tail(forms), ifm);
    }
  } else if (al_is_pair(ifm)) {
    const auto m = al_head(ifm);
    if (al_is_pair(m) &&
      al_is_sym(al_head(m)) &&
      al_equal(al_string_downcase(al_str(al_head(m))), "__xa_type_meta")) {
      return true;
    } else {
      return xa_ta_has_alias_p(nullptr, al_tail(ifm));
    }
  } else {
    return nullptr;
  }
}

/// Collects lowercased `struct`/`defstruct`/`data` and XIF meta type names with arities to detect alias collisions.
[[nodiscard]] AlVal xa_ta_collect_sd_loop(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data")) {
        const auto hinfo = xa_parse_type_hdr(
          al_nth(int64_t{1}, f),
          (al_equal(hn, "data") ? "Data error" : "Struct error")
        );
        return xa_ta_collect_sd_loop(
          al_tail(forms),
          xa_ta_sd_mark_nt(
            al_nth(int64_t{0}, hinfo),
            xa_nt_carrier_p(f),
            xa_avl_put(al_nth(int64_t{0}, hinfo), al_nth(int64_t{1}, hinfo), acc)
          )
        );
      } else if (al_truthy(xa_nt_meta_form_p(f))) {
        return xa_ta_collect_sd_loop(
          al_tail(forms),
          xa_ta_sd_mark_nt(
            al_nth(int64_t{1}, f),
            true,
            xa_avl_put(al_nth(int64_t{1}, f), al_nth(int64_t{2}, f), acc)
          )
        );
      } else if (al_equal(hn, "__xa_struct_meta") || al_equal(hn, "__xa_data_meta")) {
        const auto nt = al_if((al_is_pair(al_tail(al_tail(al_tail(al_tail(f))))) && al_is_int(al_nth(int64_t{4}, f))), [&]() { return al_nth(int64_t{4}, f); }, [&]() { return int64_t{0}; });
        return xa_ta_collect_sd_loop(al_tail(forms), xa_avl_put(al_nth(int64_t{1}, f), nt, acc));
      } else {
        return xa_ta_collect_sd_loop(al_tail(forms), acc);
      }
    } else {
      return xa_ta_collect_sd_loop(al_tail(forms), acc);
    }
  }
}

/// Adds newtype name `nm` (when `nt-p`, for a carrier struct or a newtype record) to the reserved ` ?nts` name set of
/// `sdmap`, which tells `xa-ta-rw-type` a newtype from a declared struct; `xa-ta-put-decls` skips the key.
[[nodiscard]] AlVal xa_ta_sd_mark_nt(auto nm, auto nt_p, auto sdmap) {
  if (al_truthy(nt_p)) {
    return xa_avl_put(" ?nts", xa_avl_put(nm, true, xa_sb_get_val(" ?nts", sdmap)), sdmap);
  } else {
    return sdmap;
  }
}

/// Validates that a `__xa_type_meta` type-parameter list is a proper list of distinct non-reserved strings.
/// An `!e` entry is an EFFECT parameter and is accepted under the same rules a `(type (Handler !e) ...)`
/// header parses, so a cross-unit effect-parameterized alias survives XIF/XAO interface validation.
[[nodiscard]] AlVal xa_ta_valid_tparams_p(auto tps, auto seen) {
  if (al_is_null(tps)) {
    return true;
  } else if (al_is_null(al_is_pair(tps))) {
    return nullptr;
  } else {
    const auto p = al_head(tps);
    if (al_is_null(al_is_str(p))) {
      return nullptr;
    } else {
      const auto low = al_string_downcase(p);
      if (al_equal(al_len(p), int64_t{0}) || (al_string_find(p, "/", int64_t{0}) >= int64_t{0})) {
        return nullptr;
      } else if (al_equal(al_at_c<0>(p), int64_t{33})) {
        const auto en = al_if((al_len(low) > int64_t{1}), [&]() { return al_sub(low, int64_t{1}, al_len(low)); }, [&]() { return ""; });
        if (al_equal(al_len(en), int64_t{0}) ||
          al_equal(en, "pure") ||
          al_truthy(xa_cap_name_valid_p(en)) ||
          al_truthy(xa_type_fbip_base_p(en)) ||
          (!(al_is_null(xa_sb_has_p(low, seen))))) {
          return nullptr;
        } else {
          return xa_ta_valid_tparams_p(al_tail(tps), xa_avl_put(low, true, seen));
        }
      } else if (al_truthy(xa_prim_type_name_p(low))) {
        return nullptr;
      } else if (!(al_is_null(xa_sb_has_p(low, seen)))) {
        return nullptr;
      } else {
        return xa_ta_valid_tparams_p(al_tail(tps), xa_avl_put(low, true, seen));
      }
    }
  }
}

/// Validates the shape and invariants of an `(__xa_type_meta name arity tparams target [refined])` XIF record.
/// The optional 6th slot is the Wave-T12 refined-alias marker and may only be `t`: XIF1 carries an alias
/// TARGET but not its refinement predicate, so the marker is what lets an importing unit fail closed.
[[nodiscard]] AlVal xa_ta_valid_meta_p(auto m) {
  return al_and(
    al_is_pair(m),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(m),
        [&]() -> AlVal {
          return al_and(
            al_or(
              al_equal(xa_list_len(m), int64_t{5}),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_list_len(m), int64_t{6}),
                  [&]() -> AlVal {
                    return al_or(
                      al_eq(al_nth(int64_t{5}, m), true),
                      [&]() -> AlVal {
                        return xa_ref_mark_shape_p(al_nth(int64_t{5}, m));
                      }
                    );
                  }
                );
              }
            ),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(m)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_string_downcase(al_str(al_head(m))), "__xa_type_meta"),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto nm = al_nth(int64_t{1}, m);
                        const auto ar = al_nth(int64_t{2}, m);
                        const auto tps = al_nth(int64_t{3}, m);
                        return al_and(
                          al_is_str(nm),
                          [&]() -> AlVal {
                            return al_and(
                              (al_len(nm) > int64_t{0}),
                              [&]() -> AlVal {
                                return al_and(
                                  (!(al_equal(al_at_c<0>(nm), int64_t{33}))),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_is_null(xa_builtin_type_name_p(al_string_downcase(nm))),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_is_int(ar),
                                          [&]() -> AlVal {
                                            return al_and(
                                              xa_fixnum_fits(ar),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  (ar >= int64_t{0}),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      xa_ta_valid_tparams_p(tps, nullptr),
                                                      [&]() -> AlVal {
                                                        return al_equal(xa_list_len(tps), ar);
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
      );
    }
  );
}

/// Seeds the type-alias table from sibling-module `(__xa_type_meta name arity tparams target)` XIF records,
/// rejecting malformed records, builtin hijacks, and struct/data collisions.
[[nodiscard]] AlVal xa_ta_seed_metas(auto ifm, auto sdmap, auto tamap) {
  if (al_is_null(ifm)) {
    return tamap;
  } else {
    const auto m = al_head(ifm);
    if (al_is_pair(m) &&
      al_is_sym(al_head(m)) &&
      al_equal(al_string_downcase(al_str(al_head(m))), "__xa_type_meta")) {
      if (al_is_null(xa_ta_valid_meta_p(m))) {
        throw std::runtime_error(al_str("Type error: malformed __xa_type_meta record"));
      } else {
        const auto nm = al_string_downcase(al_nth(int64_t{1}, m));
        const auto ent = [&]() -> AlVal {
          if (al_equal(xa_list_len(m), int64_t{6})) {
            return al_list(
              al_nth(int64_t{2}, m),
              al_nth(int64_t{3}, m),
              al_nth(int64_t{4}, m),
              al_nth(int64_t{5}, m)
            );
          } else {
            return al_list(al_nth(int64_t{2}, m), al_nth(int64_t{3}, m), al_nth(int64_t{4}, m));
          }
        }();
        const auto prev = xa_avl_get(nm, tamap);
        if (!(al_is_null(xa_sb_has_p(nm, sdmap)))) {
          throw std::runtime_error(al_str(al_cat("Type error: type alias ", al_cat(nm, " conflicts with struct/data definition"))));
        } else if ((!al_is_null(prev)) && (!(al_equal(al_tail(prev), ent)))) {
          throw std::runtime_error(al_str(al_cat("Type error: duplicate type alias ", nm)));
        } else {
          return xa_ta_seed_metas(al_tail(ifm), sdmap, xa_avl_put(nm, ent, tamap));
        }
      }
    } else {
      return xa_ta_seed_metas(al_tail(ifm), sdmap, tamap);
    }
  }
}

/// Collects and validates top-level `(type hdr target)` definitions, rejecting builtins, duplicates, and struct/data collisions.
[[nodiscard]] AlVal xa_ta_collect_aliases(auto forms, auto sdmap, auto tamap, auto order) {
  if (al_is_null(forms)) {
    return al_cons(tamap, al_reverse(order));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "type")) {
      if (al_is_null(xa_proper_list_p(f)) || (!(al_equal(xa_list_len(f), int64_t{3})))) {
        throw std::runtime_error(al_str("Type error: expected (type Name Target)"));
      } else {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error");
        const auto tname = al_nth(int64_t{0}, hinfo);
        const auto ar = al_nth(int64_t{1}, hinfo);
        const auto tps = al_nth(int64_t{2}, hinfo);
        const auto tgt = al_nth(int64_t{2}, f);
        [[maybe_unused]] const auto _effok = xa_validate_tdecl_effs(al_list(tgt), xa_hdr_effparams_only(tps, nullptr));
        if (al_equal(al_len(tname), int64_t{0}) || al_equal(al_at_c<0>(tname), int64_t{33})) {
          throw std::runtime_error(al_str(al_cat("Type error: invalid type alias name ", tname)));
        } else if (al_equal(al_at_c<0>(tname), int64_t{32})) {
          return xa_rec_chk_decl_name(tname);
        } else if (al_truthy(xa_builtin_type_name_p(tname))) {
          throw std::runtime_error(al_str(al_cat("Type error: cannot redefine builtin type ", tname)));
        } else if (!(al_is_null(xa_sb_has_p(tname, tamap)))) {
          throw std::runtime_error(al_str(al_cat("Type error: duplicate type alias ", tname)));
        } else if (!(al_is_null(xa_sb_has_p(tname, sdmap)))) {
          throw std::runtime_error(al_str(al_cat("Type error: type alias ", al_cat(tname, " conflicts with struct/data definition"))));
        } else {
          return xa_ta_collect_aliases(
            al_tail(forms),
            sdmap,
            xa_avl_put(tname, al_list(ar, tps, tgt), tamap),
            al_cons(tname, order)
          );
        }
      }
    } else {
      return xa_ta_collect_aliases(al_tail(forms), sdmap, tamap, order);
    }
  }
}

/// Builds an identity substitution map for enclosing generic type parameters so they shadow top-level type aliases.
[[nodiscard]] AlVal xa_ta_tpset_submap(auto tps, auto acc) {
  if (al_is_null(tps)) {
    return acc;
  } else {
    return xa_ta_tpset_submap(al_tail(tps), xa_avl_put(al_head(tps), al_sym(al_head(tps)), acc));
  }
}

/// Zips formal type-alias parameters with already-expanded argument types into a fresh capture-avoiding substitution map.
[[nodiscard]] AlVal xa_ta_bind_submap(auto tps, auto vals, auto acc) {
  if (al_is_null(tps) || al_is_null(vals)) {
    return acc;
  } else {
    return xa_ta_bind_submap(
      al_tail(tps),
      al_tail(vals),
      xa_avl_put(al_head(tps), al_head(vals), acc)
    );
  }
}

/// Explicit-stack type-alias expander enforcing arity, capture-avoiding substitution (wrapping bare 0-arity
/// struct/data names inside alias bodies as `(struct Name)`), cycle detection, and a work bound: `steps0` starts at
/// minus the budget and every visited node (plus every alias application) counts one step until it passes 0.
[[nodiscard]] AlVal xa_ta_exp_eval(auto texpr, auto submap, auto vis, auto sdmap, auto tamap, auto kstk, auto steps0) {
  const auto steps = (steps0 + int64_t{1});
  return xa_ta_exp_eval_at(texpr, submap, vis, sdmap, tamap, kstk, steps);
}

/// Dispatch body of `xa-ta-exp-eval` for one node once its visit has been charged to `steps`.
[[nodiscard]] AlVal xa_ta_exp_eval_at(auto texpr, auto submap, auto vis, auto sdmap, auto tamap, auto kstk, auto steps) {
  if (steps > int64_t{0}) {
    throw std::runtime_error(al_str("Type error: type alias expansion limit exceeded"));
  } else if (al_is_sym(texpr)) {
    const auto low = al_string_downcase(al_str(texpr));
    const auto shit = xa_avl_get(low, submap);
    if (!al_is_null(shit)) {
      return xa_ta_exp_cont(al_tail(shit), sdmap, tamap, kstk, steps);
    } else {
      const auto ent = xa_sb_get_val(low, tamap);
      if (al_is_null(ent)) {
        const auto arity = al_if(al_truthy(vis), [&]() { return xa_sb_get_val(low, sdmap); }, [&]() { return nullptr; });
        if (al_equal(arity, int64_t{0})) {
          return xa_ta_exp_cont(al_list(al_sym("struct"), texpr), sdmap, tamap, kstk, steps);
        } else {
          return xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps);
        }
      } else {
        [[maybe_unused]] const auto _fr = xa_ta_chk_foreign_refined(low, ent);
        const auto ar = al_head(ent);
        const auto tgt = al_nth(int64_t{2}, ent);
        if (ar > int64_t{0}) {
          throw std::runtime_error(al_str(al_cat("Type error: Type alias ", al_cat(low, al_cat(" expects ", al_cat(al_str(ar), (al_equal(ar, int64_t{1}) ? " type argument, got 0" : " type arguments, got 0")))))));
        } else if (!(al_is_null(xa_sb_has_p(low, vis)))) {
          throw std::runtime_error(al_str(al_cat("Type error: cyclic type alias ", low)));
        } else {
          return xa_ta_exp_eval(
            tgt,
            nullptr,
            xa_avl_put(low, true, vis),
            sdmap,
            tamap,
            kstk,
            (steps + int64_t{1})
          );
        }
      }
    }
  } else if (al_is_pair(texpr) && al_truthy(xa_proper_list_p(texpr)) && al_is_sym(al_head(texpr))) {
    const auto hd = al_head(texpr);
    const auto hs = al_string_downcase(al_str(hd));
    const auto args = al_tail(texpr);
    if (al_equal(hs, "struct") || al_equal(hs, "quote")) {
      return xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps);
    } else if (al_equal(hs, "fn")) {
      const auto alen = xa_list_len(args);
      if ((al_equal(alen, int64_t{2}) || al_equal(alen, int64_t{3})) &&
        al_truthy(xa_proper_list_p(al_head(args)))) {
        const auto fps = al_head(args);
        const auto fret = al_nth(int64_t{1}, args);
        const auto haseff = al_equal(alen, int64_t{3});
        const auto feff = al_if(al_equal(alen, int64_t{3}), [&]() { return xa_ta_sub_eff(al_nth(int64_t{2}, args), submap); }, [&]() { return nullptr; });
        if (al_is_null(fps)) {
          return xa_ta_exp_eval(
            fret,
            submap,
            vis,
            sdmap,
            tamap,
            al_cons(al_list(int64_t{2}, hd, nullptr, haseff, feff), kstk),
            steps
          );
        } else {
          return xa_ta_exp_eval(
            al_head(fps),
            submap,
            vis,
            sdmap,
            tamap,
            al_cons(al_list(int64_t{1}, hd, nullptr, al_tail(fps), fret, submap, vis, haseff, feff), kstk),
            steps
          );
        }
      } else {
        return xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps);
      }
    } else {
      const auto ent = xa_sb_get_val(hs, tamap);
      if (al_truthy(ent)) {
        [[maybe_unused]] const auto _fr = xa_ta_chk_foreign_refined(hs, ent);
        const auto ar = al_head(ent);
        const auto tps = al_nth(int64_t{1}, ent);
        const auto tgt = al_nth(int64_t{2}, ent);
        const auto got = xa_list_len(args);
        if (!(al_equal(ar, got))) {
          throw std::runtime_error(al_str(al_cat("Type error: Type alias ", al_cat(hs, al_cat(" expects ", al_cat(al_str(ar), al_cat((al_equal(ar, int64_t{1}) ? " type argument, got " : " type arguments, got "), al_str(got))))))));
        } else if (!(al_is_null(xa_sb_has_p(hs, vis)))) {
          throw std::runtime_error(al_str(al_cat("Type error: cyclic type alias ", hs)));
        } else if (al_is_null(args)) {
          return xa_ta_exp_eval(
            tgt,
            nullptr,
            xa_avl_put(hs, true, vis),
            sdmap,
            tamap,
            kstk,
            (steps + int64_t{1})
          );
        } else {
          return xa_ta_exp_eval(
            al_head(args),
            submap,
            vis,
            sdmap,
            tamap,
            al_cons(al_list(int64_t{3}, hs, tps, tgt, nullptr, al_tail(args), submap, vis), kstk),
            (steps + int64_t{1})
          );
        }
      } else if (al_is_null(args)) {
        return xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps);
      } else {
        return xa_ta_exp_eval(
          al_head(args),
          submap,
          vis,
          sdmap,
          tamap,
          al_cons(al_list(int64_t{0}, hd, nullptr, al_tail(args), submap, vis), kstk),
          steps
        );
      }
    }
  } else {
    return xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps);
  }
}

/// Continuation machine for `xa-ta-exp-eval` rebuilding expanded type constructors, `fn` signatures, and alias instantiations
/// (a bottom `(4)` frame returns `(value . steps)` so callers can charge the work to a shared budget).
[[nodiscard]] AlVal xa_ta_exp_cont(auto val, auto sdmap, auto tamap, auto kstk, auto steps) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{2}, fr));
      const auto todo = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_ta_exp_cont(
          al_cons(al_nth(int64_t{1}, fr), al_reverse(ndone)),
          sdmap,
          tamap,
          rem,
          steps
        );
      } else {
        return xa_ta_exp_eval(
          al_head(todo),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          sdmap,
          tamap,
          al_cons(al_list(
            int64_t{0},
            al_nth(int64_t{1}, fr),
            ndone,
            al_tail(todo),
            al_nth(int64_t{4}, fr),
            al_nth(int64_t{5}, fr)
          ), rem),
          steps
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto ndone = al_cons(val, al_nth(int64_t{2}, fr));
      const auto todo = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_ta_exp_eval(
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          al_nth(int64_t{6}, fr),
          sdmap,
          tamap,
          al_cons(al_list(
            int64_t{2},
            al_nth(int64_t{1}, fr),
            al_reverse(ndone),
            al_nth(int64_t{7}, fr),
            al_nth(int64_t{8}, fr)
          ), rem),
          steps
        );
      } else {
        return xa_ta_exp_eval(
          al_head(todo),
          al_nth(int64_t{5}, fr),
          al_nth(int64_t{6}, fr),
          sdmap,
          tamap,
          al_cons(al_list(
            int64_t{1},
            al_nth(int64_t{1}, fr),
            ndone,
            al_tail(todo),
            al_nth(int64_t{4}, fr),
            al_nth(int64_t{5}, fr),
            al_nth(int64_t{6}, fr),
            al_nth(int64_t{7}, fr),
            al_nth(int64_t{8}, fr)
          ), rem),
          steps
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      if (al_truthy(al_nth(int64_t{3}, fr))) {
        return xa_ta_exp_cont(
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), val, al_nth(int64_t{4}, fr)),
          sdmap,
          tamap,
          rem,
          steps
        );
      } else {
        return xa_ta_exp_cont(
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), val),
          sdmap,
          tamap,
          rem,
          steps
        );
      }
    } else if (al_equal(kind, int64_t{4})) {
      return al_cons(val, steps);
    } else {
      const auto ndone = al_cons(val, al_nth(int64_t{4}, fr));
      const auto todo = al_nth(int64_t{5}, fr);
      if (al_is_null(todo)) {
        const auto sub1 = xa_ta_bind_submap(al_nth(int64_t{2}, fr), al_reverse(ndone), nullptr);
        return xa_ta_exp_eval(
          al_nth(int64_t{3}, fr),
          sub1,
          xa_avl_put(al_nth(int64_t{1}, fr), true, al_nth(int64_t{7}, fr)),
          sdmap,
          tamap,
          rem,
          (steps + int64_t{1})
        );
      } else {
        return xa_ta_exp_eval(
          al_head(todo),
          al_nth(int64_t{6}, fr),
          al_nth(int64_t{7}, fr),
          sdmap,
          tamap,
          al_cons(al_list(
            int64_t{3},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            ndone,
            al_tail(todo),
            al_nth(int64_t{6}, fr),
            al_nth(int64_t{7}, fr)
          ), rem),
          steps
        );
      }
    }
  }
}

/// Per-expansion type size/work cap (`tlim`): 2048 nodes in the Tier-1 sandbox (`nodelim` > 0), 100000 otherwise.
[[nodiscard]] AlVal xa_ta_type_lim(auto nodelim) {
  if (nodelim > int64_t{0}) {
    return int64_t{2048};
  } else {
    return int64_t{100000};
  }
}

/// Total budget for eagerly expanding every declared alias (used or not): the sandbox node limit, else 1000000.
[[nodiscard]] AlVal xa_ta_total_lim(auto nodelim) {
  if (nodelim > int64_t{0}) {
    return nodelim;
  } else {
    return int64_t{1000000};
  }
}

/// Rejects an expanded type whose tree size (shared alias arguments counted once per occurrence) exceeds `lim`
/// nodes, so every later tree walk over it stays bounded; returns the node count otherwise.
[[nodiscard]] AlVal xa_ta_chk_size(auto etgt, auto lim) {
  const auto n = al_if(al_is_pair(etgt), [&]() { return xa_mac_count_nodes_lim(al_list(etgt), int64_t{0}, lim); }, [&]() { return int64_t{1}; });
  if (n > lim) {
    throw std::runtime_error(al_str("Type error: type alias expansion exceeds the type size budget"));
  } else {
    return n;
  }
}

/// Expands all type aliases inside a single surface type expression under active type-parameter shadowing `submap`,
/// bounding both the expansion work and the expanded tree size by `tlim`.
[[nodiscard]] AlVal xa_ta_rw_type(auto texpr, auto submap, auto sdmap, auto tamap, auto tlim) {
  const auto et = xa_ta_exp_eval(texpr, submap, nullptr, sdmap, tamap, nullptr, (int64_t{0} - tlim));
  [[maybe_unused]] const auto _n = xa_ta_chk_size(et, tlim);
  const auto nts = xa_sb_get_val(" ?nts", sdmap);
  if (al_is_null(nts)) {
    return et;
  } else {
    return xa_ta_unwrap_nt(et, submap, nts);
  }
}

/// Gives back the nominal `N` for every `(struct N)` reference the expansion wrote for a newtype `N` of the name set
/// `nts`, unless a type variable of `submap` shadows `N` (there the reference keeps the newtype apart from the variable):
/// an alias naming a newtype stands for the newtype, as the bare name does, and not for its carrier struct.
[[nodiscard]] AlVal xa_ta_unwrap_nt(auto ty, auto submap, auto nts) {
  if (al_is_null(al_is_pair(ty))) {
    return ty;
  } else if (al_is_sym(al_head(ty)) && al_equal(al_str(al_head(ty)), "quote")) {
    return ty;
  } else if (al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "struct") &&
    al_is_pair(al_tail(ty)) &&
    al_is_null(al_tail(al_tail(ty))) &&
    al_is_sym(al_nth(int64_t{1}, ty)) &&
    (!(al_is_null(al_nth(int64_t{1}, ty))))) {
    const auto low = al_string_downcase(al_str(al_nth(int64_t{1}, ty)));
    if (al_truthy(xa_sb_has_p(low, nts)) && al_is_null(xa_avl_get(low, submap))) {
      return al_nth(int64_t{1}, ty);
    } else {
      return ty;
    }
  } else {
    return xa_ta_unwrap_nt_list(ty, submap, nts, nullptr);
  }
}

/// Spine walk of `xa-ta-unwrap-nt`, preserving a dotted tail.
[[nodiscard]] AlVal xa_ta_unwrap_nt_list(auto xs, auto submap, auto nts, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_rev_prepend(acc, xs);
  } else {
    return xa_ta_unwrap_nt_list(
      al_tail(xs),
      submap,
      nts,
      al_cons(xa_ta_unwrap_nt(al_head(xs), submap, nts), acc)
    );
  }
}

/// Validates a fully expanded type-alias target expression against declared types and the alias's own `tpset`.
[[nodiscard]] AlVal xa_ta_check_target(auto etgt, auto declstbl, auto tpset) {
  [[maybe_unused]] const auto _v = xa_norm_type_validate_loop(
    al_list(al_cons(etgt, nullptr)),
    declstbl,
    nullptr,
    tpset,
    nullptr
  );
  if (al_is_sym(etgt)) {
    const auto s = al_string_downcase(al_str(etgt));
    if ((al_len(s) > int64_t{0}) && al_equal(al_at_c<0>(s), int64_t{33})) {
      return true;
    } else if (al_truthy(xa_prim_type_name_in_p(s, declstbl, nullptr))) {
      if (al_equal(s, "values") ||
        al_equal(s, "struct") ||
        al_equal(s, "data") ||
        al_equal(s, "type") ||
        al_equal(s, "module") ||
        al_equal(s, "import") ||
        al_equal(s, "t") ||
        al_equal(s, "nil") ||
        al_equal(s, "_") ||
        al_equal(s, "?") ||
        al_equal(s, "tuple")) {
        throw std::runtime_error(al_str(al_cat("Type error: invalid type alias target ", s)));
      } else {
        return true;
      }
    } else if ((!al_is_null(tpset)) && (!(al_is_null(xa_sb_has_p(s, tpset))))) {
      return true;
    } else if (!(al_is_null(xa_lookup_tdecl_info(s, declstbl, nullptr)))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: unknown type ", s)));
    }
  } else if (al_is_pair(etgt)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: invalid type alias target ", al_str(etgt))));
  }
}

/// Eagerly expands every declared alias body to catch unused cycles/arity/unknown-type errors and builds `__xa_type_meta`
/// records. Expansion work plus expanded size of all aliases share one `budget` (each also capped by `tlim`), so even
/// unused declarations (`(type (D1 a) (D0 (D0 a)))` chains) fail fast before any tree walk over their targets.
[[nodiscard]] AlVal xa_ta_validate_all(auto order, auto sdmap, auto declstbl, auto tamap, auto strict, auto tlim, auto budget, auto acc) {
  if (al_is_null(order)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(order);
    const auto ent = xa_sb_get_val(nm, tamap);
    const auto ar = al_nth(int64_t{0}, ent);
    const auto tps = al_nth(int64_t{1}, ent);
    const auto tgt = al_nth(int64_t{2}, ent);
    const auto tpset = xa_str_list_to_avl(tps, nullptr);
    const auto sub0 = xa_ta_tpset_submap(tps, nullptr);
    const auto vis0 = xa_avl_put(nm, true, nullptr);
    const auto cap = al_if((budget < tlim), [&]() { return budget; }, [&]() { return tlim; });
    const auto r = xa_ta_exp_eval(
      tgt,
      sub0,
      vis0,
      sdmap,
      tamap,
      al_list(al_list(int64_t{4})),
      (int64_t{0} - cap)
    );
    const auto etgt = al_head(r);
    const auto used = (cap + al_tail(r));
    const auto rest = (budget - used);
    const auto n = xa_ta_chk_size(
      etgt,
      al_if((rest < tlim), [&]() { return rest; }, [&]() { return tlim; })
    );
    [[maybe_unused]] const auto _chk = al_if(al_truthy(strict), [&]() { return xa_ta_check_target(etgt, declstbl, tpset); }, [&]() { return true; });
    return xa_ta_validate_all(
      al_tail(order),
      sdmap,
      declstbl,
      tamap,
      strict,
      tlim,
      (rest - n),
      al_cons(al_list(al_sym("__xa_type_meta"), nm, ar, tps, etgt), acc)
    );
  }
}

/// Explicit-stack helper expanding alias types inside a list of expressions.
[[nodiscard]] AlVal xa_ta_rw_expr_list(auto xs, auto submap, auto sdmap, auto tamap, auto tlim, auto kstk) {
  if (al_is_null(xs)) {
    return xa_ta_rw_expr_cont(nullptr, submap, sdmap, tamap, tlim, kstk);
  } else {
    return xa_ta_rw_expr_eval(
      al_head(xs),
      submap,
      sdmap,
      tamap,
      tlim,
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs)), kstk)
    );
  }
}

/// Explicit-stack helper expanding alias types inside `case`/`match`/`recv-match` clause bodies while keeping keys/patterns intact.
[[nodiscard]] AlVal xa_ta_rw_expr_clauses(auto cls, auto isrecv, auto submap, auto sdmap, auto tamap, auto tlim, auto kstk) {
  if (al_is_null(cls)) {
    return xa_ta_rw_expr_cont(nullptr, submap, sdmap, tamap, tlim, kstk);
  } else {
    const auto cl0 = al_head(cls);
    if (al_is_null(al_is_pair(cl0))) {
      return xa_ta_rw_expr_clauses(al_tail(cls), isrecv, submap, sdmap, tamap, tlim, kstk);
    } else if (al_truthy(isrecv) &&
      al_is_pair(al_head(cl0)) &&
      al_is_sym(al_head(al_head(cl0))) &&
      al_equal(al_string_downcase(al_str(al_head(al_head(cl0)))), ":after") &&
      al_is_pair(al_tail(al_head(cl0)))) {
      return xa_ta_rw_expr_eval(
        al_nth(int64_t{1}, al_head(cl0)),
        submap,
        sdmap,
        tamap,
        tlim,
        al_cons(al_list(int64_t{5}, nullptr, al_tail(cls), al_tail(cl0), isrecv), kstk)
      );
    } else {
      return xa_ta_rw_expr_list(
        al_tail(cl0),
        submap,
        sdmap,
        tamap,
        tlim,
        al_cons(al_list(
          int64_t{4},
          nullptr,
          al_tail(cls),
          xa_ta_rw_pat(al_head(cl0), submap, sdmap, tamap, tlim),
          isrecv
        ), kstk)
      );
    }
  }
}

/// Expands aliases in the typed binders and initializers of an `if-some` / `when-some` binding spec.
[[nodiscard]] AlVal xa_ta_rw_some_spec(auto spec, auto submap, auto sdmap, auto tamap, auto tlim) {
  if (al_is_pair(spec) && al_is_sym(al_head(spec))) {
    return al_cons(al_head(spec), xa_ta_rw_some_inits(al_tail(spec), submap, sdmap, tamap, tlim, nullptr));
  } else {
    return xa_ta_rw_some_ents(spec, submap, sdmap, tamap, tlim, nullptr);
  }
}

/// Rewrites initializer expressions of one binding entry.
[[nodiscard]] AlVal xa_ta_rw_some_inits(auto es, auto submap, auto sdmap, auto tamap, auto tlim, auto acc) {
  if (al_is_null(al_is_pair(es))) {
    return xa_rev_prepend(acc, es);
  } else {
    return xa_ta_rw_some_inits(
      al_tail(es),
      submap,
      sdmap,
      tamap,
      tlim,
      al_cons(xa_ta_rw_expr_eval(al_head(es), submap, sdmap, tamap, tlim, nullptr), acc)
    );
  }
}

/// Rewrites binding-list entries: typed binder types as types, initializers as expressions.
[[nodiscard]] AlVal xa_ta_rw_some_ents(auto bs, auto submap, auto sdmap, auto tamap, auto tlim, auto acc) {
  if (al_is_null(al_is_pair(bs))) {
    return xa_rev_prepend(acc, bs);
  } else {
    const auto b = al_head(bs);
    const auto nb = al_if(al_is_pair(b), [&]() { return al_cons(xa_ta_rw_bnd_lhs(b, submap, sdmap, tamap, tlim), xa_ta_rw_some_inits(al_tail(b), submap, sdmap, tamap, tlim, nullptr)); }, [&]() { return b; });
    return xa_ta_rw_some_ents(al_tail(bs), submap, sdmap, tamap, tlim, al_cons(nb, acc));
  }
}

/// Expands aliases in the types of a clause pattern's type patterns and walks its record defaults as expressions.
[[nodiscard]] AlVal xa_ta_rw_pat(auto pat, auto submap, auto sdmap, auto tamap, auto tlim) {
  if (al_is_null(xa_mpat_pslots_p(pat))) {
    return pat;
  } else {
    return xa_mpat_pfill(
      pat,
      xa_ta_rw_pslots(xa_mpat_pslots(pat), submap, sdmap, tamap, tlim, nullptr)
    );
  }
}

/// Rewrites pattern slots: types through `xa-ta-rw-type`, defaults through `xa-ta-rw-expr-eval`.
[[nodiscard]] AlVal xa_ta_rw_pslots(auto slots, auto submap, auto sdmap, auto tamap, auto tlim, auto acc) {
  if (al_is_null(slots)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(slots);
    return xa_ta_rw_pslots(
      al_tail(slots),
      submap,
      sdmap,
      tamap,
      tlim,
      al_cons(al_if(al_equal(al_head(s), "T"), [&]() { return xa_ta_rw_type(al_nth(int64_t{1}, s), submap, sdmap, tamap, tlim); }, [&]() { return xa_ta_rw_expr_eval(al_nth(int64_t{1}, s), submap, sdmap, tamap, tlim, nullptr); }), acc)
    );
  }
}

/// Rewrites a single `let`/`let*`/`par-let` binding LHS to expand any type alias in `((x T) init)`; a malformed typed
/// binder keeps its extra elements or dotted tail so `xa-mac-rw-bnd-type-in` still rejects it.
[[nodiscard]] AlVal xa_ta_rw_bnd_lhs(auto b, auto submap, auto sdmap, auto tamap, auto tlim) {
  if (al_is_pair(b) && al_is_pair(al_head(b)) && al_is_pair(al_tail(al_head(b)))) {
    return al_cons(al_head(al_head(b)), al_cons(xa_ta_rw_type(al_nth(int64_t{1}, al_head(b)), submap, sdmap, tamap, tlim), al_tail(al_tail(al_head(b)))));
  } else if (al_is_pair(b)) {
    return al_head(b);
  } else {
    return b;
  }
}

/// Tests whether a binding list holds only proper untyped `(name init)` pairs, which `xa-ta-rw-expr-eval` rebuilds
/// unchanged (a typed `((x T) init)` binder or any other shape may be rewritten or rejected).
[[nodiscard]] AlVal xa_ta_rw_bnds_plain_p(auto bnds) {
  if (al_is_null(bnds)) {
    return true;
  } else if (al_is_null(al_is_pair(bnds))) {
    return nullptr;
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) &&
      al_is_pair(al_tail(b)) &&
      al_is_null(al_tail(al_tail(b))) &&
      (!(al_is_pair(al_head(b)) && al_is_pair(al_tail(al_head(b)))))) {
      return xa_ta_rw_bnds_plain_p(al_tail(bnds));
    } else {
      return nullptr;
    }
  }
}

/// Compound-expression step of `xa-rw-need-loop` mode 1, dispatching on the head exactly as `xa-ta-rw-expr-eval` does
/// (symbols are interned case-folded); every form that can carry a type (typed binders, `lambda`, `mv-let`, `bind`,
/// `recv-match`) counts as needing the rewrite.
[[nodiscard]] AlVal xa_ta_rw_need_expr(auto x, auto kind, auto rest, auto stk) {
  const auto hd = al_head(x);
  const auto args = al_tail(x);
  if (al_is_null(al_is_sym(hd))) {
    return xa_rw_need_loop(int64_t{0}, x, xa_rw_need_push(kind, rest, stk), int64_t{1});
  } else {
    const auto xar_case_k = hd;
    if (al_equal(xar_case_k, al_sym("quote")) || al_equal(xar_case_k, al_sym("quasiquote"))) {
      return xa_rw_need_loop(kind, rest, stk, int64_t{1});
    } else if (al_equal(xar_case_k, al_sym("let")) || al_equal(xar_case_k, al_sym("let*"))) {
      return xa_ta_rw_need_let(args, kind, rest, stk);
    } else if (al_equal(xar_case_k, al_sym("par-let"))) {
      if (al_is_pair(args) && al_truthy(xa_mod_bnds_pair_list_p(al_head(args)))) {
        return xa_ta_rw_need_let(args, kind, rest, stk);
      } else {
        return xa_rw_need_loop(int64_t{0}, args, xa_rw_need_push(kind, rest, stk), int64_t{1});
      }
    } else if (al_equal(xar_case_k, al_sym("lambda")) || al_equal(xar_case_k, al_sym("mv-let")) || al_equal(xar_case_k, al_sym("bind"))) {
      if (al_is_pair(args)) {
        return true;
      } else {
        return xa_rw_need_loop(kind, rest, stk, int64_t{1});
      }
    } else if (al_equal(xar_case_k, al_sym("cond"))) {
      if (al_is_null(args)) {
        return xa_rw_need_loop(kind, rest, stk, int64_t{1});
      } else {
        return xa_rw_need_loop(int64_t{2}, args, xa_rw_need_push(kind, rest, stk), int64_t{1});
      }
    } else if (al_equal(xar_case_k, al_sym("case")) || al_equal(xar_case_k, al_sym("match"))) {
      if (al_is_pair(args)) {
        return xa_rw_need_loop(int64_t{4}, args, xa_rw_need_push(kind, rest, stk), int64_t{1});
      } else {
        return xa_rw_need_loop(kind, rest, stk, int64_t{1});
      }
    } else if (al_equal(xar_case_k, al_sym("recv-match"))) {
      return true;
    } else {
      const auto hn = al_str(hd);
      if (al_truthy(xa_str_in(hn, "if-some", "when-some", "if-match", "when-match"))) {
        return true;
      } else if (al_equal(hn, "__xa_vec_lit")) {
        return xa_rw_need_loop(kind, rest, stk, int64_t{1});
      } else if (al_equal(hn, "__xa_setq")) {
        if (al_is_pair(args)) {
          return xa_rw_need_loop(int64_t{0}, al_tail(args), xa_rw_need_push(kind, rest, stk), int64_t{1});
        } else {
          return xa_rw_need_loop(kind, rest, stk, int64_t{1});
        }
      } else {
        return xa_rw_need_loop(int64_t{0}, args, xa_rw_need_push(kind, rest, stk), int64_t{1});
      }
    }
  }
}

/// `let`/`let*`/`par-let` step of `xa-ta-rw-need-expr`: plain bindings are scanned (initializers, then the body),
/// anything else needs the rewrite.
[[nodiscard]] AlVal xa_ta_rw_need_let(auto args, auto kind, auto rest, auto stk) {
  if (al_is_pair(args) && al_truthy(xa_ta_rw_bnds_plain_p(al_head(args)))) {
    return xa_rw_need_loop(
      int64_t{1},
      al_head(args),
      xa_rw_need_push(int64_t{0}, al_tail(args), xa_rw_need_push(kind, rest, stk)),
      int64_t{1}
    );
  } else {
    return true;
  }
}

/// Explicit-stack expression walker expanding type aliases in typed `let`/`let*`/`par-let` bindings across function bodies.
[[nodiscard]] AlVal xa_ta_rw_expr_eval(auto expr, auto submap, auto sdmap, auto tamap, auto tlim, auto kstk) {
  if (al_is_null(al_is_pair(expr))) {
    return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_ta_rw_expr_list(expr, submap, sdmap, tamap, tlim, kstk);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "quasiquote")) {
        return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk);
      } else if (al_equal(hn, "let") ||
        al_equal(hn, "let*") ||
        (al_equal(hn, "par-let") &&
          al_is_pair(args) &&
          al_truthy(xa_mod_bnds_pair_list_p(al_head(args))))) {
        const auto bnds = al_head(args);
        const auto body = al_tail(args);
        if (al_is_null(bnds)) {
          return xa_ta_rw_expr_list(
            body,
            submap,
            sdmap,
            tamap,
            tlim,
            al_cons(al_list(int64_t{1}, al_list(hd, nullptr)), kstk)
          );
        } else {
          const auto b0 = al_head(bnds);
          const auto nlhs = xa_ta_rw_bnd_lhs(b0, submap, sdmap, tamap, tlim);
          return xa_ta_rw_expr_eval(
            al_nth(int64_t{1}, b0),
            submap,
            sdmap,
            tamap,
            tlim,
            al_cons(al_list(int64_t{2}, hd, nullptr, al_tail(bnds), body, nlhs), kstk)
          );
        }
      } else if (al_equal(hn, "lambda")) {
        if (al_is_pair(args)) {
          const auto lh = xa_parse_lambda_hdr(args);
          const auto nps = xa_ta_rw_params(al_nth(int64_t{0}, lh), submap, sdmap, tamap, tlim, nullptr);
          const auto pfx = [&]() -> AlVal {
            if (al_truthy(al_nth(int64_t{2}, lh))) {
              return al_list(
                hd,
                nps,
                al_sym("->"),
                xa_ta_rw_type(al_nth(int64_t{3}, lh), submap, sdmap, tamap, tlim)
              );
            } else {
              return al_list(hd, nps);
            }
          }();
          return xa_ta_rw_expr_list(
            al_nth(int64_t{4}, lh),
            submap,
            sdmap,
            tamap,
            tlim,
            al_cons(al_list(int64_t{1}, pfx), kstk)
          );
        } else {
          return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk);
        }
      } else if (al_truthy(xa_str_in(hn, "if-some", "when-some")) && al_is_pair(args)) {
        return xa_ta_rw_expr_list(
          al_tail(args),
          submap,
          sdmap,
          tamap,
          tlim,
          al_cons(al_list(
            int64_t{1},
            al_list(hd, xa_ta_rw_some_spec(al_head(args), submap, sdmap, tamap, tlim))
          ), kstk)
        );
      } else if (al_truthy(xa_str_in(hn, "if-match", "when-match")) && al_is_pair(args)) {
        return xa_ta_rw_expr_list(
          al_tail(args),
          submap,
          sdmap,
          tamap,
          tlim,
          al_cons(al_list(
            int64_t{1},
            al_list(hd, xa_ta_rw_pat(al_head(args), submap, sdmap, tamap, tlim))
          ), kstk)
        );
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
        if (al_is_pair(args)) {
          const auto nps = xa_ta_rw_params(al_head(args), submap, sdmap, tamap, tlim, nullptr);
          return xa_ta_rw_expr_list(
            al_tail(args),
            submap,
            sdmap,
            tamap,
            tlim,
            al_cons(al_list(int64_t{1}, al_list(hd, nps)), kstk)
          );
        } else {
          return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk);
        }
      } else if (al_equal(hn, "__xa_setq")) {
        if (al_is_pair(args)) {
          return xa_ta_rw_expr_list(
            al_tail(args),
            submap,
            sdmap,
            tamap,
            tlim,
            al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk)
          );
        } else {
          return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk);
        }
      } else if (al_equal(hn, "cond")) {
        if (al_is_null(args)) {
          return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk);
        } else {
          return xa_ta_rw_expr_list(
            al_head(args),
            submap,
            sdmap,
            tamap,
            tlim,
            al_cons(al_list(int64_t{3}, nullptr, al_tail(args)), al_cons(al_list(int64_t{1}, al_list(hd)), kstk))
          );
        }
      } else if (al_equal(hn, "case") || al_equal(hn, "match")) {
        if (al_is_pair(args)) {
          return xa_ta_rw_expr_eval(
            al_head(args),
            submap,
            sdmap,
            tamap,
            tlim,
            al_cons(al_list(int64_t{6}, hd, al_tail(args)), kstk)
          );
        } else {
          return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk);
        }
      } else if (al_equal(hn, "recv-match")) {
        return xa_ta_rw_expr_clauses(
          args,
          true,
          submap,
          sdmap,
          tamap,
          tlim,
          al_cons(al_list(int64_t{1}, al_list(hd)), kstk)
        );
      } else {
        return xa_ta_rw_expr_list(
          args,
          submap,
          sdmap,
          tamap,
          tlim,
          al_cons(al_list(int64_t{1}, al_list(hd)), kstk)
        );
      }
    }
  }
}

/// Continuation machine for `xa-ta-rw-expr-eval` reconstructing rewritten expression trees.
[[nodiscard]] AlVal xa_ta_rw_expr_cont(auto val, auto submap, auto sdmap, auto tamap, auto tlim, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_ta_rw_expr_cont(al_reverse(ndone), submap, sdmap, tamap, tlim, rem);
      } else {
        return xa_ta_rw_expr_eval(
          al_head(todo),
          submap,
          sdmap,
          tamap,
          tlim,
          al_cons(al_list(int64_t{0}, ndone, al_tail(todo)), rem)
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      return xa_ta_rw_expr_cont(
        xa_append_fast(al_nth(int64_t{1}, fr), val),
        submap,
        sdmap,
        tamap,
        tlim,
        rem
      );
    } else if (al_equal(kind, int64_t{2})) {
      const auto hd = al_nth(int64_t{1}, fr);
      const auto ndone = al_cons(al_list(al_nth(int64_t{5}, fr), val), al_nth(int64_t{2}, fr));
      const auto btodo = al_nth(int64_t{3}, fr);
      const auto body = al_nth(int64_t{4}, fr);
      if (al_is_null(btodo)) {
        return xa_ta_rw_expr_list(
          body,
          submap,
          sdmap,
          tamap,
          tlim,
          al_cons(al_list(int64_t{1}, al_list(hd, al_reverse(ndone))), rem)
        );
      } else {
        const auto bn = al_head(btodo);
        const auto nlhs = xa_ta_rw_bnd_lhs(bn, submap, sdmap, tamap, tlim);
        return xa_ta_rw_expr_eval(
          al_nth(int64_t{1}, bn),
          submap,
          sdmap,
          tamap,
          tlim,
          al_cons(al_list(int64_t{2}, hd, ndone, al_tail(btodo), body, nlhs), rem)
        );
      }
    } else if (al_equal(kind, int64_t{3})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_ta_rw_expr_cont(al_reverse(ndone), submap, sdmap, tamap, tlim, rem);
      } else {
        return xa_ta_rw_expr_list(
          al_head(todo),
          submap,
          sdmap,
          tamap,
          tlim,
          al_cons(al_list(int64_t{3}, ndone, al_tail(todo)), rem)
        );
      }
    } else if (al_equal(kind, int64_t{4})) {
      const auto ndone = al_cons(al_cons(al_nth(int64_t{3}, fr), val), al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      const auto isrecv = al_nth(int64_t{4}, fr);
      if (al_is_null(todo)) {
        return xa_ta_rw_expr_cont(al_reverse(ndone), submap, sdmap, tamap, tlim, rem);
      } else {
        const auto nxt = al_head(todo);
        if (al_truthy(isrecv) &&
          al_is_pair(al_head(nxt)) &&
          al_is_sym(al_head(al_head(nxt))) &&
          al_equal(al_string_downcase(al_str(al_head(al_head(nxt)))), ":after") &&
          al_is_pair(al_tail(al_head(nxt)))) {
          return xa_ta_rw_expr_eval(
            al_nth(int64_t{1}, al_head(nxt)),
            submap,
            sdmap,
            tamap,
            tlim,
            al_cons(al_list(int64_t{5}, ndone, al_tail(todo), al_tail(nxt), isrecv), rem)
          );
        } else {
          return xa_ta_rw_expr_list(
            al_tail(nxt),
            submap,
            sdmap,
            tamap,
            tlim,
            al_cons(al_list(
              int64_t{4},
              ndone,
              al_tail(todo),
              xa_ta_rw_pat(al_head(nxt), submap, sdmap, tamap, tlim),
              isrecv
            ), rem)
          );
        }
      }
    } else if (al_equal(kind, int64_t{5})) {
      return xa_ta_rw_expr_list(
        al_nth(int64_t{3}, fr),
        submap,
        sdmap,
        tamap,
        tlim,
        al_cons(al_list(
          int64_t{4},
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_list(al_sym(":after"), val),
          al_nth(int64_t{4}, fr)
        ), rem)
      );
    } else {
      return xa_ta_rw_expr_clauses(
        al_nth(int64_t{2}, fr),
        nullptr,
        submap,
        sdmap,
        tamap,
        tlim,
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem)
      );
    }
  }
}

/// Expands type aliases across a function's formal parameter types and any inline refinement predicates; any other
/// shape (extra elements, a dotted entry, a bare-symbol or dotted list tail) is kept verbatim for the later checks.
[[nodiscard]] AlVal xa_ta_rw_params(auto ps, auto submap, auto sdmap, auto tamap, auto tlim, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (!al_is_pair(ps)) {
    return xa_rev_prepend(acc, ps);
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_is_pair(al_tail(p))) {
      const auto nt = xa_ta_rw_type(al_nth(int64_t{1}, p), submap, sdmap, tamap, tlim);
      const auto tl = al_tail(al_tail(p));
      return xa_ta_rw_params(
        al_tail(ps),
        submap,
        sdmap,
        tamap,
        tlim,
        al_cons(al_if(al_is_pair(tl), [&]() { return al_cons(al_head(p), al_cons(nt, al_cons(xa_ta_rw_expr_eval(al_head(tl), submap, sdmap, tamap, tlim, nullptr), al_tail(tl)))); }, [&]() { return al_cons(al_head(p), al_cons(nt, tl)); }), acc)
      );
    } else {
      return xa_ta_rw_params(al_tail(ps), submap, sdmap, tamap, tlim, al_cons(p, acc));
    }
  }
}

/// Expands type aliases in a `->` return annotation, separating `(Type (pred result ...))` refinements from parameterized types.
/// A quoted datum is a singleton type, never a predicate (`xa-split-ret-refinement-tp`), so `(Port 'foo)` stays the type
/// application the alias arity check rejects instead of expanding to `(i64 'foo)`.
[[nodiscard]] AlVal xa_ta_rw_ret(auto rawret, auto submap, auto sdmap, auto tamap, auto tlim) {
  if (al_is_pair(rawret) &&
    al_truthy(xa_proper_list_p(rawret)) &&
    al_is_pair(al_tail(rawret)) &&
    al_is_null(al_tail(al_tail(rawret))) &&
    al_is_pair(al_nth(int64_t{1}, rawret)) &&
    al_is_null(xa_sym_type_quote_p(al_nth(int64_t{1}, rawret)))) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_nth(int64_t{1}, rawret);
    const auto res_is_tp = ((!al_is_null(submap)) && (!(al_is_null(xa_sb_has_p("result", submap)))));
    const auto ment_res = al_and(al_is_null(res_is_tp), [&]() -> AlVal { return xa_ret_mentions_result_p(p0); });
    if (al_is_sym(t0)) {
      const auto ts = al_string_downcase(al_str(t0));
      if (al_truthy(xa_xif_lenvec_ret_p(rawret)) ||
        al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple")) {
        return xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim);
      } else if (!(al_is_null(xa_avl_get(ts, tamap)))) {
        const auto ar = al_nth(int64_t{0}, al_tail(xa_avl_get(ts, tamap)));
        if (al_equal(ar, int64_t{1}) && al_is_null(ment_res)) {
          return xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim);
        } else {
          return al_list(
            xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
            xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, nullptr)
          );
        }
      } else if (!(al_is_null(xa_avl_get(ts, sdmap)))) {
        const auto ar = al_tail(xa_avl_get(ts, sdmap));
        if (al_equal(ar, int64_t{1}) && al_is_null(ment_res)) {
          return xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim);
        } else {
          return al_list(
            xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
            xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, nullptr)
          );
        }
      } else if (al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "future") ||
        al_equal(ts, "pid")) {
        if (al_truthy(ment_res) ||
          al_truthy(xa_ret_pred_head_ctx_p(p0, al_list(al_sym("ta"), sdmap, tamap)))) {
          return al_list(
            xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
            xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, nullptr)
          );
        } else {
          return xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim);
        }
      } else {
        return al_list(
          xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
          xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, nullptr)
        );
      }
    } else {
      return al_list(
        xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
        xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, nullptr)
      );
    }
  } else {
    return xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim);
  }
}

/// Expands type aliases across `struct`/`defstruct` or ADT variant field type annotations and, as `xa-ta-rw-params` does
/// for a parameter, inside a `(field T pred)` invariant, whose nested `(lambda ((a Pos)) ...)` otherwise reached the
/// generated constructor and accessor contracts with `Pos` unexpanded ("got struct:pos" under `--check-contracts`).
/// Extra spec elements and an improper tail stay verbatim so `xa-mac-validate-fields` still rejects them after this pass.
[[nodiscard]] AlVal xa_ta_rw_struct_fields(auto fields, auto submap, auto sdmap, auto tamap, auto tlim, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else if (!al_is_pair(fields)) {
    return xa_rev_prepend(acc, fields);
  } else {
    const auto sp = al_head(fields);
    if (al_is_pair(sp) && al_is_pair(al_tail(sp))) {
      const auto nt = xa_ta_rw_type(al_nth(int64_t{1}, sp), submap, sdmap, tamap, tlim);
      const auto tl = al_tail(al_tail(sp));
      return xa_ta_rw_struct_fields(
        al_tail(fields),
        submap,
        sdmap,
        tamap,
        tlim,
        al_cons(al_if(al_is_pair(tl), [&]() { return al_cons(al_head(sp), al_cons(nt, al_cons(xa_ta_rw_expr_eval(al_head(tl), submap, sdmap, tamap, tlim, nullptr), al_tail(tl)))); }, [&]() { return al_cons(al_head(sp), al_cons(nt, tl)); }), acc)
      );
    } else {
      return xa_ta_rw_struct_fields(al_tail(fields), submap, sdmap, tamap, tlim, al_cons(sp, acc));
    }
  }
}

/// Expands type aliases across all variant field lists of a `data` declaration, auto-promoting bare 0-arity
/// declared/alias/builtin/type-param fields first (an improper variant or field tail is kept verbatim).
[[nodiscard]] AlVal xa_ta_rw_data_vars(auto vars, auto declstbl, auto tpset, auto submap, auto sdmap, auto tamap, auto tlim, auto acc) {
  if (al_is_null(vars)) {
    return al_reverse(acc);
  } else if (!al_is_pair(vars)) {
    return xa_rev_prepend(acc, vars);
  } else {
    const auto v = al_head(vars);
    if (al_is_pair(v)) {
      const auto fspecs = xa_mac_rewrite_fields_type_promote(al_tail(v), declstbl, tpset, nullptr);
      return xa_ta_rw_data_vars(
        al_tail(vars),
        declstbl,
        tpset,
        submap,
        sdmap,
        tamap,
        tlim,
        al_cons(al_cons(al_head(v), xa_ta_rw_struct_fields(fspecs, submap, sdmap, tamap, tlim, nullptr)), acc)
      );
    } else {
      return xa_ta_rw_data_vars(
        al_tail(vars),
        declstbl,
        tpset,
        submap,
        sdmap,
        tamap,
        tlim,
        al_cons(v, acc)
      );
    }
  }
}

/// Populates a temporary `__typ_decl:` lookup table from struct/data/alias maps for single-field struct parsing.
[[nodiscard]] AlVal xa_ta_put_decls(auto ks, auto src, auto ista, auto stbl) {
  if (al_is_null(ks)) {
    return stbl;
  } else if (al_equal(al_head(ks), " ?nts")) {
    return xa_ta_put_decls(al_tail(ks), src, ista, stbl);
  } else {
    const auto k = al_head(ks);
    const auto v = al_tail(xa_avl_get(k, src));
    const auto ar = al_if(al_truthy(ista), [&]() { return al_nth(int64_t{0}, v); }, [&]() { return v; });
    return xa_ta_put_decls(
      al_tail(ks),
      src,
      ista,
      xa_avl_put(al_cat("__typ_decl:", k), al_list(true, ar, nullptr), stbl)
    );
  }
}

/// Top-level type-alias expansion driver: strips `(type ...)` forms and expands aliases in all type positions.
[[nodiscard]] AlVal xa_ta_rw_top_loop(auto forms, auto sdmap, auto declstbl, auto tamap, auto tlim, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "type")) {
        return xa_ta_rw_top_loop(al_tail(forms), sdmap, declstbl, tamap, tlim, acc);
      } else if (al_equal(hn, "export") ||
        al_equal(hn, "extern-c") ||
        al_equal(hn, "export-c") ||
        al_equal(hn, "__xa_mod_priv_meta") ||
        al_equal(hn, "__xa_struct_meta") ||
        al_equal(hn, "__xa_data_meta") ||
        al_equal(hn, "__xa_type_meta") ||
        al_equal(hn, "__xa_newtype_meta")) {
        return xa_ta_rw_top_loop(al_tail(forms), sdmap, declstbl, tamap, tlim, al_cons(f, acc));
      } else if (al_equal(hn, "__xa_mod_top")) {
        const auto ni = xa_ta_rw_expr_eval(al_nth(int64_t{2}, f), nullptr, sdmap, tamap, tlim, nullptr);
        return xa_ta_rw_top_loop(
          al_tail(forms),
          sdmap,
          declstbl,
          tamap,
          tlim,
          al_cons(al_list(al_sym("__xa_mod_top"), al_nth(int64_t{1}, f), ni), acc)
        );
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        const auto hdr = al_nth(int64_t{1}, f);
        const auto hinfo = xa_parse_type_hdr(hdr, "Struct error");
        const auto tps = al_nth(int64_t{2}, hinfo);
        const auto tpset = xa_str_list_to_avl(tps, nullptr);
        const auto sub0 = xa_ta_tpset_submap(tps, nullptr);
        const auto fields0 = xa_mac_struct_fields_in_with(f, declstbl, tpset);
        const auto fields = xa_mac_rewrite_fields_type_promote(fields0, declstbl, tpset, nullptr);
        const auto nfields = xa_ta_rw_struct_fields(fields, sub0, sdmap, tamap, tlim, nullptr);
        return xa_ta_rw_top_loop(
          al_tail(forms),
          sdmap,
          declstbl,
          tamap,
          tlim,
          al_cons(al_cons(al_head(f), al_cons(hdr, nfields)), acc)
        );
      } else if (al_equal(hn, "data")) {
        const auto hdr = al_nth(int64_t{1}, f);
        const auto hinfo = xa_parse_type_hdr(hdr, "Data error");
        const auto tps = al_nth(int64_t{2}, hinfo);
        const auto tpset = xa_str_list_to_avl(tps, nullptr);
        const auto sub0 = xa_ta_tpset_submap(tps, nullptr);
        const auto nvs = xa_ta_rw_data_vars(
          al_tail(al_tail(f)),
          declstbl,
          tpset,
          sub0,
          sdmap,
          tamap,
          tlim,
          nullptr
        );
        return xa_ta_rw_top_loop(
          al_tail(forms),
          sdmap,
          declstbl,
          tamap,
          tlim,
          al_cons(al_cons(al_head(f), al_cons(hdr, nvs)), acc)
        );
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        const auto hdr = al_nth(int64_t{1}, f);
        const auto tps = al_if(al_is_pair(hdr), [&]() { return al_nth(int64_t{2}, xa_parse_fn_hdr(hdr, "Function error")); }, [&]() { return nullptr; });
        const auto sub0 = xa_ta_tpset_submap(tps, nullptr);
        const auto nps = xa_ta_rw_params(al_nth(int64_t{2}, f), sub0, sdmap, tamap, tlim, nullptr);
        const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
        const auto hasret = al_nth(int64_t{0}, sig);
        const auto nret = al_if(al_truthy(hasret), [&]() { return xa_ta_rw_ret(al_nth(int64_t{1}, sig), sub0, sdmap, tamap, tlim); }, [&]() { return nullptr; });
        const auto hascap = al_nth(int64_t{2}, sig);
        const auto rawcap = al_nth(int64_t{3}, sig);
        const auto body = al_nth(int64_t{4}, sig);
        const auto nbody = al_if(al_truthy(xa_rw_need_loop(int64_t{0}, body, nullptr, int64_t{1})), [&]() { return xa_ta_rw_expr_list(body, sub0, sdmap, tamap, tlim, nullptr); }, [&]() { return body; });
        const auto withcap = al_if(al_truthy(hascap), [&]() { return al_cons(rawcap, nbody); }, [&]() { return nbody; });
        const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(nret, withcap)); }, [&]() { return withcap; });
        return xa_ta_rw_top_loop(
          al_tail(forms),
          sdmap,
          declstbl,
          tamap,
          tlim,
          al_cons(al_cons(al_head(f), al_cons(hdr, al_cons(nps, nrest))), acc)
        );
      } else {
        return xa_ta_rw_top_loop(
          al_tail(forms),
          sdmap,
          declstbl,
          tamap,
          tlim,
          al_cons(xa_ta_rw_expr_eval(f, nullptr, sdmap, tamap, tlim, nullptr), acc)
        );
      }
    } else {
      return xa_ta_rw_top_loop(al_tail(forms), sdmap, declstbl, tamap, tlim, al_cons(f, acc));
    }
  }
}

/// Expands all local and XIF-seeded type aliases across `forms` before struct/data collection and macro expansion.
[[nodiscard]] AlVal xa_expand_type_aliases_if(auto forms, auto ifm) {
  return xa_expand_type_aliases_lim(forms, ifm, int64_t{0});
}

/// Alias expansion under the size/work budgets selected by `nodelim` (> 0 in the Tier-1 sandbox, 0 for trusted builds),
/// after refinement desugaring has turned every refined alias into a plain alias plus inline refinements.
[[nodiscard]] AlVal xa_expand_type_aliases_lim(auto forms, auto ifm, auto nodelim) {
  return xa_ta_expand_lim_d(xa_ref_desugar_if(forms, ifm), ifm, nodelim);
}

/// Desugared worker of `xa-expand-type-aliases-lim`: collects, validates and expands the unit's plain aliases.
[[nodiscard]] AlVal xa_ta_expand_lim_d(auto forms, auto ifm, auto nodelim) {
  if (al_is_null(xa_ta_has_alias_p(forms, ifm))) {
    return forms;
  } else {
    const auto sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, nullptr));
    const auto ta0 = xa_ta_seed_metas(ifm, sdmap, nullptr);
    const auto col = xa_ta_collect_aliases(forms, sdmap, ta0, nullptr);
    const auto tamap = al_head(col);
    const auto order = al_tail(col);
    const auto tlim = xa_ta_type_lim(nodelim);
    const auto dst0 = xa_ta_put_decls(xa_avl_keys_stk(al_list(sdmap), nullptr), sdmap, nullptr, nullptr);
    const auto dst1 = xa_ta_put_decls(xa_avl_keys_stk(al_list(tamap), nullptr), tamap, true, dst0);
    const auto tmetas = xa_ta_validate_all(
      order,
      sdmap,
      dst0,
      tamap,
      true,
      tlim,
      xa_ta_total_lim(nodelim),
      nullptr
    );
    return xa_append_fast(tmetas, xa_ta_rw_top_loop(forms, sdmap, dst1, tamap, tlim, nullptr));
  }
}

/// Fails closed when a type alias seeded from ANOTHER compilation unit carries the legacy bare `t` refinement
/// marker in slot 5 of its `__xa_type_meta` record (an interface that names a refined alias without serializing
/// its predicate). A `(refine ...)` / `(ctr ...)` mark carries the predicate itself; the refinement pass seeded with
/// the same metas (`xa-ref-desugar-if`) has validated it and lowered every use, so expansion proceeds.
[[nodiscard]] AlVal xa_ta_chk_foreign_refined(auto low, auto ent) {
  if (al_is_pair(ent) &&
    al_equal(xa_list_len(ent), int64_t{4}) &&
    (!(al_is_null(al_nth(int64_t{3}, ent)))) &&
    al_is_null(xa_ref_mark_shape_p(al_nth(int64_t{3}, ent)))) {
    throw std::runtime_error(al_str(al_cat("Type error: refined type alias ", al_cat(low, " is declared in another compilation unit; its refinement predicate does not cross a unit boundary"))));
  } else {
    return true;
  }
}

/// Appends to each `__xa_type_meta` whose alias name has a refinement mark in `names` (`xa-ref-export-marks`) that
/// mark as slot 5, so a sibling unit importing the alias keeps its predicate instead of reading the bare base type.
[[nodiscard]] AlVal xa_ta_mark_refined_metas(auto metas, auto names, auto acc) {
  if (al_is_null(metas)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(metas);
    return xa_ta_mark_refined_metas(
      al_tail(metas),
      names,
      al_cons([&]() -> AlVal {
        if (al_is_pair(m) &&
          al_truthy(xa_proper_list_p(m)) &&
          al_equal(xa_list_len(m), int64_t{5}) &&
          al_is_str(al_nth(int64_t{1}, m)) &&
          (!(al_is_null(xa_sb_get_val(al_string_downcase(al_nth(int64_t{1}, m)), names))))) {
          return xa_append_fast(
            m,
            al_list(xa_sb_get_val(al_string_downcase(al_nth(int64_t{1}, m)), names))
          );
        } else {
          return m;
        }
      }(), acc)
    );
  }
}

/// The unit's own `(type ...)` aliases as validated `__xa_type_meta` records (expanded through sibling metas `ifm`),
/// or nil, without rewriting the forms: sibling signature stubs that name a caller-defined alias expand with them.
[[nodiscard]] AlVal xa_ta_own_metas(auto forms0, auto ifm) {
  if (al_is_null(xa_ta_has_alias_p(forms0, nullptr))) {
    return nullptr;
  } else {
    return xa_ta_mark_refined_metas(
      xa_ta_own_metas_d(xa_ref_desugar_if(forms0, ifm), ifm),
      xa_ref_export_marks(forms0, ifm),
      nullptr
    );
  }
}

/// Desugared worker of `xa-ta-own-metas`.
[[nodiscard]] AlVal xa_ta_own_metas_d(auto forms, auto ifm) {
  if (al_is_null(xa_ta_has_alias_p(forms, nullptr))) {
    return nullptr;
  } else {
    const auto sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, nullptr));
    const auto col = xa_ta_collect_aliases(forms, sdmap, xa_ta_seed_metas(ifm, sdmap, nullptr), nullptr);
    const auto tamap = al_head(col);
    const auto dst0 = xa_ta_put_decls(xa_avl_keys_stk(al_list(sdmap), nullptr), sdmap, nullptr, nullptr);
    return xa_ta_validate_all(
      al_tail(col),
      sdmap,
      dst0,
      tamap,
      nullptr,
      xa_ta_type_lim(int64_t{0}),
      xa_ta_total_lim(int64_t{0}),
      nullptr
    );
  }
}

/// `xa-ta-xif-expand-if` seeded with sibling XIF metas `ifm` (interface phase 2): foreign aliases and struct/data names
/// take part in expansion and single-field struct parsing, while only the unit's own aliases are returned as metas,
/// each refined one carrying its serialized refinement mark.
[[nodiscard]] AlVal xa_ta_xif_expand_if(auto forms0, auto ifm) {
  const auto r = xa_ta_xif_expand_d(xa_ref_desugar_if(forms0, ifm), ifm);
  return al_cons(al_head(r), xa_ta_mark_refined_metas(al_tail(r), xa_ref_export_marks(forms0, ifm), nullptr));
}

/// Desugared worker of `xa-ta-xif-expand-if`.
[[nodiscard]] AlVal xa_ta_xif_expand_d(auto forms, auto ifm) {
  if (al_is_null(xa_ta_has_alias_p(forms, ifm))) {
    return al_cons(forms, nullptr);
  } else {
    const auto sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, nullptr));
    const auto col = xa_ta_collect_aliases(forms, sdmap, xa_ta_seed_metas(ifm, sdmap, nullptr), nullptr);
    const auto tamap = al_head(col);
    const auto order = al_tail(col);
    const auto tlim = xa_ta_type_lim(int64_t{0});
    const auto dst0 = xa_ta_put_decls(xa_avl_keys_stk(al_list(sdmap), nullptr), sdmap, nullptr, nullptr);
    const auto dst1 = xa_ta_put_decls(xa_avl_keys_stk(al_list(tamap), nullptr), tamap, true, dst0);
    const auto tmetas = xa_ta_validate_all(
      order,
      sdmap,
      dst0,
      tamap,
      nullptr,
      tlim,
      xa_ta_total_lim(int64_t{0}),
      nullptr
    );
    return al_cons(xa_ta_rw_top_loop(forms, sdmap, dst1, tamap, tlim, nullptr), tmetas);
  }
}

/// Collects structs/ADTs, expands all top-level sugar/match/struct forms under an optional node budget, and
/// enforces privacy.
[[nodiscard]] AlVal xa_expand_macros_body(auto forms00, auto nodelim) {
  return xa_expand_macros_post_b(xa_expand_macros_pre_b(forms00, nodelim), nodelim);
}

/// Whole-program expansion up to (not including) trait Pass B: `(res0 pa stbl)`, with `pa` the Pass A result
/// `(forms . ctx)` or nil when the program uses no trait syntax. The Wave-T14 template planner reads `res0`, the one
/// point where every constrained generic is still a template written in fully expanded, module-qualified code.
[[nodiscard]] AlVal xa_expand_macros_pre_b(auto forms00, auto nodelim) {
  const auto forms0 = xa_ref_desugar(forms00);
  [[maybe_unused]] const auto _pre = xa_mod_chk_privs_pre(forms0);
  const auto need = xa_tr_needs_p(forms0);
  const auto pa = al_if(al_truthy(need), [&]() { return xa_tr_pass_a(forms0, xa_trat_refined_seed(forms00)); }, [&]() { return nullptr; });
  const auto forms = xa_expand_type_aliases_lim(
    al_if(al_truthy(need), [&]() { return al_head(pa); }, [&]() { return forms0; }),
    nullptr,
    nodelim
  );
  const auto stbl0 = xa_trat_mac_assoc_map(pa, xa_mac_collect_structs(forms, nullptr));
  const auto stbl = al_if((nodelim > int64_t{0}), [&]() { return xa_avl_put("__sbx_nodelim", nodelim, stbl0); }, [&]() { return stbl0; });
  const auto res0 = [&]() -> AlVal {
    const auto rf = xa_nt_rw_forms(forms, stbl0);
    return xa_mac_expand_top_loop(
      rf,
      stbl,
      al_cons(int64_t{1}, al_cons(al_sym("lazy"), rf)),
      nullptr
    );
  }();
  return al_list(res0, pa, stbl);
}

/// Finishes a `xa-expand-macros-pre-b` result: Pass B, the sandbox node-budget check and privacy enforcement.
[[nodiscard]] AlVal xa_expand_macros_post_b(auto pre, auto nodelim) {
  const auto res0 = al_nth(int64_t{0}, pre);
  const auto pa = al_nth(int64_t{1}, pre);
  const auto res = al_if(al_is_null(pa), [&]() { return res0; }, [&]() { return xa_tr_pass_b(res0, al_tail(pa)); });
  [[maybe_unused]] const auto _chk = al_if((nodelim > int64_t{0}), [&]() { return xa_mac_sbx_chk(res, al_nth(int64_t{2}, pre)); }, [&]() { return true; });
  return xa_mod_enforce_privs_opts(res, nullptr);
}

/// Bounded macro-expansion entry point that skips the pass only when `xa-mac-top-needs-p` finds no expandable forms
/// and `xa-tr-needs-p` finds neither trait syntax nor a binder taking the reserved `__xat_` namespace: a unit of
/// plain `defun` / `defun-local` / `extern-c` forms still reaches Pass A's reserved-name check, so it can never
/// define an impl helper or specialization name another unit links against.
[[nodiscard]] AlVal xa_expand_macros_lim(auto forms, auto nodelim) {
  if (al_is_null(xa_mac_top_needs_p(forms)) && al_is_null(xa_tr_needs_p(forms))) {
    return forms;
  } else {
    return xa_expand_macros_body(forms, nodelim);
  }
}

/// Unbounded macro-expansion entry point used by whole-program AOT and JIT compilation.
[[nodiscard]] AlVal xa_expand_macros(auto forms) {
  return xa_expand_macros_lim(forms, int64_t{0});
}

/// Returns the module's AIR quote-label table (metadata slot 22): `vec` data label -> list of `(payload . quote-id)`.
[[nodiscard]] AlVal xa_cmod_xcmqlbls(auto item) {
  return al_at_c<22>(al_tail(al_tail(al_tail(item))));
}

/// Returns the `-g` debug-info request (nil, or t when the ELF finisher must hand back its layout for DWARF).
[[nodiscard]] AlVal xa_cmod_xcmdbg(auto item) {
  return al_at_c<23>(al_tail(al_tail(al_tail(item))));
}

/// Finds the quote id recorded for the data entry whose payload object is `payload` (identity, not contents).
[[nodiscard]] AlVal xa_cmod_qlbl_find(auto ents, auto payload) {
  if (al_is_null(ents)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(ents)), payload)) {
    return al_tail(al_head(ents));
  } else {
    return xa_cmod_qlbl_find(al_tail(ents), payload);
  }
}

/// Quote id already registered for `vec` data label `lbl` with this payload, or nil; matching the payload object too
/// keeps two data namespaces that reuse one label name inside a module apart.
[[nodiscard]] AlVal xa_cmod_quote_lbl_get(auto lbl, auto payload, auto mod) {
  const auto tbl = xa_cmod_xcmqlbls(mod);
  if (al_is_null(tbl)) {
    return nullptr;
  } else {
    return xa_cmod_qlbl_find(xa_sb_get_val(al_str(lbl), tbl), payload);
  }
}

/// Registers normalized datum `qval` of `vec` data label `lbl` once per module, returning `(quote-id . mod)`: inlined
/// copies, the out-of-line copy and other functions' references to the label share one `xq_` object, so `eq` holds.
[[nodiscard]] AlVal xa_cmod_add_quote_lbl(auto lbl, auto payload, auto qval, auto mod) {
  const auto hit = xa_cmod_quote_lbl_get(lbl, payload, mod);
  if (!al_is_null(hit)) {
    return al_cons(hit, mod);
  } else {
    const auto key = al_str(lbl);
    const auto pr = xa_cmod_add_quote(qval, mod);
    const auto mod2 = al_tail(pr);
    const auto v = al_tail(al_tail(al_tail(mod2)));
    const auto tbl = al_at_c<22>(v);
    return al_cons(al_head(pr), xa_cmod_with_v(
      mod2,
      al_put(v, int64_t{22}, xa_sb_put(key, al_cons(al_cons(payload, al_head(pr)), xa_sb_get_val(key, tbl)), tbl))
    ));
  }
}

/// Pre-registers the quote of one `vec` or finite `f64` data entry so inlined and parallel references share one object.
[[nodiscard]] AlVal xa_cmod_prereg_quote(auto lbl, auto kind, auto payload, auto mod) {
  if ((al_equal(kind, "vec") ||
      (al_equal(kind, "f64") &&
        al_is_f64(payload) &&
        al_is_null(xa_be_x64_float_special_bits(al_str(payload))))) &&
    al_is_null(xa_cmod_quote_lbl_get(lbl, payload, mod))) {
    return al_tail(xa_cmod_add_quote_lbl(lbl, payload, xa_be_x64_norm_qval(payload), mod));
  } else {
    return mod;
  }
}

/// `xa-cmod-prereg-quote` for one AIR module data item `(label kind payload)`, run on the parent module before
/// parallel codegen workers fork so every worker resolves the label to the parent's single quote.
[[nodiscard]] AlVal xa_cmod_prereg_quote_item(auto it, auto mod) {
  return xa_cmod_prereg_quote(
    al_nth(int64_t{0}, it),
    al_str(al_nth(int64_t{1}, it)),
    al_nth(int64_t{2}, it),
    mod
  );
}

/// Pre-registers the `vec` entries among labels `ks` of `data-map` (label -> `(kind payload)`) in list order.
[[nodiscard]] AlVal xa_cmod_prereg_quote_keys(auto ks, auto data_map, auto mod) {
  if (al_is_null(ks)) {
    return mod;
  } else {
    const auto e = al_get(data_map, al_head(ks));
    return xa_cmod_prereg_quote_keys(
      al_tail(ks),
      data_map,
      [&]() -> AlVal {
        if (al_is_pair(e)) {
          return xa_cmod_prereg_quote(
            al_head(ks),
            al_str(al_nth(int64_t{0}, e)),
            al_nth(int64_t{1}, e),
            mod
          );
        } else {
          return mod;
        }
      }()
    );
  }
}

/// Data-map form of `xa-cmod-prereg-quote-item` (canonical `map-keys` order) for parallel codegen paths whose caller
/// holds no module data list.
[[nodiscard]] AlVal xa_cmod_prereg_quote_dm(auto data_map, auto mod) {
  if (al_is_null(data_map)) {
    return mod;
  } else {
    return xa_cmod_prereg_quote_keys(al_map_keys(data_map), data_map, mod);
  }
}

