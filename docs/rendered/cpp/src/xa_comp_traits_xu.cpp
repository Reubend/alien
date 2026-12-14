// [Alien pure view (cpp) | 114 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_trxu_note_vfields(auto tlow, auto vds, auto tvs, auto ctx);
[[nodiscard]] AlVal xa_trxu_meta_vdecls(auto vs, auto raws, auto acc);
[[nodiscard]] AlVal xa_trxu_zip_fields(auto ns, auto ts, auto acc);
[[nodiscard]] AlVal xa_trxu_tdef_traits(auto ts, auto ctx, auto defs, auto infos);
[[nodiscard]] AlVal xa_trxu_tdef_methods(auto recs, auto tlow, auto trec, auto defs, auto infos);
[[nodiscard]] AlVal xa_trxu_tdef_def(auto nm, auto tlow, auto trec, auto mrec);
[[nodiscard]] AlVal xa_trxu_any_dmethod_p(auto ms);
[[nodiscard]] AlVal xa_trxu_pp_recs(auto tlow, auto recs, auto acc);
[[nodiscard]] AlVal xa_trxu_p_rec(auto k, auto rec, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trxu_refusal(auto nk);
[[nodiscard]] AlVal xa_trxu_fwd_mrec(auto mrec, auto tname);
[[nodiscard]] AlVal xa_trxu_param_syms(auto ps, auto acc);
[[nodiscard]] AlVal xa_trxu_norm_defs(auto defs, auto links, auto frees, auto acc);
[[nodiscard]] AlVal xa_trxu_owners(auto defs, auto own, auto ctx);
[[nodiscard]] AlVal xa_trxu_seed_pimpl(auto r, auto ctx);
[[nodiscard]] AlVal xa_trxu_seed_p1(auto tlow, auto targets, auto ivars, auto ctx);
[[nodiscard]] AlVal xa_trxu_sym_list_p(auto xs);
[[nodiscard]] AlVal xa_trxu_seed_pp(auto tlow, auto r, auto ctx);
[[nodiscard]] AlVal xa_trxu_find_old_pimpl(auto tlow, auto chead, auto ifm);
[[nodiscard]] AlVal xa_trxu_seed_pp_old(auto tlow, auto r, auto ctx);
[[nodiscard]] AlVal xa_trxu_split_pp(auto recs, auto comp, auto hit, auto acc);
[[nodiscard]] AlVal xa_trxu_comp_loop(auto s, auto i, auto n);
[[nodiscard]] AlVal xa_trxu_strs_p(auto xs);
[[nodiscard]] AlVal xa_trxu_meth_p(auto s);
[[nodiscard]] AlVal xa_trxu_inh_walk(auto fs, auto forms, auto ifm, auto acc);
[[nodiscard]] AlVal xa_trxu_find_trait_meta(auto tlow, auto ifm);
[[nodiscard]] AlVal xa_trxu_xinh_stubs(auto f, auto h, auto tlow, auto ifm);
[[nodiscard]] AlVal xa_trxu_xinh_sigma(auto f, auto s);
[[nodiscard]] AlVal xa_trxu_impl_sigma(auto f, auto eps);
[[nodiscard]] AlVal xa_trxu_xinh_loop(auto ms, auto dms, auto have, auto tlow, auto comp, auto env, auto bm, auto sg, auto acc);
[[nodiscard]] AlVal xa_trxu_xinh_stub(auto mt, auto nm, auto env, auto bm, auto sg);
[[nodiscard]] AlVal xa_trxu_stub_params(auto ps, auto env, auto bm, auto sg, auto acc);
[[nodiscard]] AlVal xa_trxu_subst(auto ty, auto env, auto bm);
[[nodiscard]] AlVal xa_trxu_subst1(auto ty, auto env, auto bm);
[[nodiscard]] AlVal xa_trxu_bind_of(auto s, auto bm);
[[nodiscard]] AlVal xa_trxu_meta_inh(auto m, auto forms, auto ifm);
[[nodiscard]] AlVal xa_trxu_defaulted_of(auto tlow, auto forms, auto ifm);
[[nodiscard]] AlVal xa_trxu_form_defaults(auto ms, auto acc);
[[nodiscard]] AlVal xa_trxu_mangled_pfx(auto e);
[[nodiscard]] AlVal xa_trxu_add_inh(auto dms, auto ms, auto pfx, auto acc);
[[nodiscard]] AlVal xa_trxu_gen_list(auto names, auto funs, auto sigs, auto objid, auto acc);
[[nodiscard]] AlVal xa_trxu_gen_set(auto gen, auto acc);
[[nodiscard]] AlVal xa_trxu_ref_map(auto gen, auto gset, auto acc);
[[nodiscard]] AlVal xa_trxu_mentions(auto stk, auto gset, auto acc);
[[nodiscard]] AlVal xa_trxu_push_new(auto xs, auto seen, auto work);
[[nodiscard]] AlVal xa_trxu_group_loop(auto gen, auto rmap, auto all, auto tbl);
[[nodiscard]] AlVal xa_trxu_all_gen(auto gen, auto acc);
[[nodiscard]] AlVal xa_trxu_scc_members(auto ks, auto v, auto rmap, auto full, auto acc);
[[nodiscard]] AlVal xa_trxu_group_put(auto mem, auto tbl);
[[nodiscard]] AlVal xa_trxu_order(auto mem);
[[nodiscard]] AlVal xa_trxu_order_keys(auto ms, auto all, auto acc);
[[nodiscard]] AlVal xa_trxu_anon(auto s, auto ms, auto rep);
[[nodiscard]] AlVal xa_trxu_replace(auto s, auto pat, auto rep, auto i, auto acc);
[[nodiscard]] AlVal xa_trxu_delim_p(auto s, auto k);
[[nodiscard]] AlVal xa_trxu_group_text(auto ord, auto all, auto i, auto acc);
[[nodiscard]] AlVal xa_trxu_index_refs(auto s, auto all, auto i);
[[nodiscard]] AlVal xa_trxu_group_assign(auto ord, auto txt, auto i, auto tbl);
[[nodiscard]] AlVal xa_trxu_tnames_p(auto xs);
[[nodiscard]] AlVal xa_trxu_ivars_in_p(auto es, auto ts);
[[nodiscard]] AlVal xa_trxu_targets_comp(auto ts, auto ivs, auto acc);
[[nodiscard]] AlVal xa_trxu_pimpl_shape_ok_p(auto comp, auto targets, auto ivars);
[[nodiscard]] AlVal xa_trxu_seed_sig(auto nm, auto stub0, auto ifm, auto ctx);
[[nodiscard]] AlVal xa_trxu_stub_sig(auto stub, auto hdr);
[[nodiscard]] AlVal xa_trxu_plain_hdr_p(auto xs);

/// Name of the template one default method of a trait is published under: the shared naming contract's z-encoded
/// trait and method base name, in the reserved `__xat_` namespace no source definition can take.
[[nodiscard]] AlVal xa_trxu_tdef_name(auto tlow, auto m) {
  return al_cat("__xat_tdef_", al_cat(xa_tr_zenc(tlow), al_cat("_", xa_tr_zenc(xa_tr_base_name(al_string_downcase(m))))));
}

/// Tests whether a lowered name is a default-method template.
[[nodiscard]] AlVal xa_trxu_tdef_name_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) > int64_t{11}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{11}), "__xat_tdef_"));
}

/// Tests whether a head names a parameterized-impl transport record or its refusal.
[[nodiscard]] AlVal xa_trxu_pimpl_head_p(auto h) {
  return xa_str_in(h, "__xa_pimpl_meta", "__xa_pimpl_none");
}

/// Tests whether a head names a default-method transport record or its refusal.
[[nodiscard]] AlVal xa_trxu_tdef_head_p(auto h) {
  return xa_str_in(h, "__xa_tdef_meta", "__xa_tdef_none");
}

/// Records the variant field types of a sibling ADT from its `__xa_data_meta` (`vf:` entries, as a local `data`
/// declaration does): slot 3 names each variant's fields, slot 6 keeps their raw types under the slot 5 type
/// parameters. Pass B then types a sibling's variant arguments and wraps its nullary `(C)` at an expected instance
/// (`xa-trdyn-null-wrap`); the checker still proves the callee a generated constructor. No `acc:` entry is added: a
/// sibling accessor's result is instantiated from its interface stub (`xa-trxu-xf-ty`), never read as an open `a`.
[[nodiscard]] AlVal xa_trxu_seed_vfields(auto f, auto tlow, auto ctx) {
  const auto vs = xa_nth_safe(int64_t{3}, f);
  const auto raws = xa_nth_safe(int64_t{6}, f);
  const auto tps = xa_nth_safe(int64_t{5}, f);
  if (al_is_null(al_is_pair(vs)) ||
    al_is_null(al_is_pair(raws)) ||
    al_is_null(xa_asm_proper_list_p(tps)) ||
    al_is_null(xa_trxu_strs_p(tps))) {
    return ctx;
  } else {
    return xa_trxu_note_vfields(
      tlow,
      xa_trxu_meta_vdecls(vs, raws, nullptr),
      xa_tr_low_list(tps, nullptr),
      ctx
    );
  }
}

/// `vf:<variant>` field records of rebuilt sibling variant declarations `(C (field T) ...)`.
[[nodiscard]] AlVal xa_trxu_note_vfields(auto tlow, auto vds, auto tvs, auto ctx) {
  if (al_is_null(vds)) {
    return ctx;
  } else {
    return xa_trxu_note_vfields(
      tlow,
      al_tail(vds),
      tvs,
      xa_trmp_note_fields(
        al_cat("vf:", al_string_downcase(al_str(al_head(al_head(vds))))),
        tlow,
        tvs,
        al_tail(al_head(vds)),
        ctx
      )
    );
  }
}

/// Variant declarations `(C (field T) ...)` rebuilt from a data meta's descriptors `("c" tag (field ...) ...)` and raw
/// variants `("c" T ...)`, pairing them by name; a variant whose field names and types disagree in count is skipped.
[[nodiscard]] AlVal xa_trxu_meta_vdecls(auto vs, auto raws, auto acc) {
  if (al_is_null(al_is_pair(vs)) || al_is_null(al_is_pair(raws))) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vs);
    const auto r = al_head(raws);
    const auto ok = al_and(
      al_is_pair(v),
      [&]() -> AlVal {
        return al_and(
          al_is_str(al_head(v)),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(v)),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(r),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_str(al_head(r)),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(al_head(v), al_head(r)),
                          [&]() -> AlVal {
                            return al_and(
                              xa_asm_proper_list_p(xa_nth_safe(int64_t{2}, v)),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_asm_proper_list_p(al_tail(r)),
                                  [&]() -> AlVal {
                                    return al_equal(xa_list_len(xa_nth_safe(int64_t{2}, v)), xa_list_len(al_tail(r)));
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
    return xa_trxu_meta_vdecls(
      al_tail(vs),
      al_tail(raws),
      al_if(al_truthy(ok), [&]() { return al_cons(al_cons(al_sym(al_head(v)), xa_trxu_zip_fields(xa_nth_safe(int64_t{2}, v), al_tail(r), nullptr)), acc); }, [&]() { return acc; })
    );
  }
}

/// `(name type)` field entries from parallel name and raw type lists.
[[nodiscard]] AlVal xa_trxu_zip_fields(auto ns, auto ts, auto acc) {
  if (al_is_null(ns) || al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    return xa_trxu_zip_fields(
      al_tail(ns),
      al_tail(ts),
      al_cons(al_list(al_head(ns), al_head(ts)), acc)
    );
  }
}

/// Tests whether a metadata form is any Wave-T18E transport record.
[[nodiscard]] AlVal xa_trxu_meta_p(auto m) {
  const auto h = xa_mpat_hn(m);
  return al_or(xa_trxu_pimpl_head_p(h), [&]() -> AlVal { return xa_trxu_tdef_head_p(h); });
}

/// Lowercase names of the traits a unit declares at its top level (module flattening already ran).
[[nodiscard]] AlVal xa_trxu_own_traits(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_equal(xa_mpat_hn(al_head(forms)), "trait") &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_pair(al_nth(int64_t{1}, al_head(forms))) &&
    al_is_sym(al_head(al_nth(int64_t{1}, al_head(forms)))) &&
    (!(al_is_null(al_head(al_nth(int64_t{1}, al_head(forms))))))) {
    return xa_trxu_own_traits(
      al_tail(forms),
      al_cons(al_string_downcase(al_str(al_head(al_nth(int64_t{1}, al_head(forms))))), acc)
    );
  } else {
    return xa_trxu_own_traits(al_tail(forms), acc);
  }
}

/// Pass A result `(forms . ctx)` extended with one default-method template per defaulted method of every trait the
/// unit declares, and the `" ?tdefs"` list `((trait method template) ...)` the template planner reads back.
[[nodiscard]] AlVal xa_trxu_pass_a_post(auto forms, auto r) {
  const auto ts = xa_trxu_own_traits(forms, nullptr);
  if (al_is_null(ts)) {
    return r;
  } else {
    const auto tr = xa_trxu_tdef_traits(ts, al_tail(r), nullptr, nullptr);
    if (al_is_null(al_head(tr))) {
      return r;
    } else {
      return al_cons(xa_append_fast(al_head(r), al_head(tr)), xa_avl_put(" ?tdefs", al_tail(tr), al_tail(r)));
    }
  }
}

/// Walks the declared traits: `(templates . infos)`.
[[nodiscard]] AlVal xa_trxu_tdef_traits(auto ts, auto ctx, auto defs, auto infos) {
  if (al_is_null(ts)) {
    return al_cons(al_reverse(defs), al_reverse(infos));
  } else {
    const auto trec = xa_trmp_trec(al_head(ts), ctx);
    const auto r = al_if(al_is_null(trec), [&]() { return al_cons(defs, infos); }, [&]() { return xa_trxu_tdef_methods(al_nth(int64_t{2}, trec), al_head(ts), trec, defs, infos); });
    return xa_trxu_tdef_traits(al_tail(ts), ctx, al_head(r), al_tail(r));
  }
}

/// Adds the template of each defaulted method record of one trait.
[[nodiscard]] AlVal xa_trxu_tdef_methods(auto recs, auto tlow, auto trec, auto defs, auto infos) {
  if (al_is_null(recs)) {
    return al_cons(defs, infos);
  } else if (al_is_null(xa_nth_safe(int64_t{7}, al_head(recs)))) {
    return xa_trxu_tdef_methods(al_tail(recs), tlow, trec, defs, infos);
  } else {
    const auto m = xa_tr_base_name(al_nth(int64_t{0}, al_head(recs)));
    const auto nm = xa_trxu_tdef_name(tlow, m);
    return xa_trxu_tdef_methods(
      al_tail(recs),
      tlow,
      trec,
      al_cons(xa_trxu_tdef_def(nm, tlow, trec, al_head(recs)), defs),
      al_cons(al_list(tlow, m, nm), infos)
    );
  }
}

/// The default-method template of one method record: a constrained generic over the trait's own parameters (`(a T)`
/// for one parameter, `a b :where (T a b)` for several or when the trait declares effect parameters, which then
/// follow its type parameters, `a !e :where (T a !e)`, as rule 10 requires), with the method's parameters, return
/// type, capability clause, `requires`/`ensures` clauses and body exactly as the trait declares them.
[[nodiscard]] AlVal xa_trxu_tdef_def(auto nm, auto tlow, auto trec, auto mrec) {
  const auto tps = xa_trmp_trec_tps(trec);
  const auto eps = xa_tref_trec_eps(trec);
  const auto vs = xa_append_fast(xa_mac_strs_to_syms(tps, nullptr), xa_mac_strs_to_syms(eps, nullptr));
  const auto hdr = [&]() -> AlVal {
    if (al_is_null(al_tail(tps)) && al_is_null(eps)) {
      return al_list(al_sym(nm), al_list(al_sym(al_head(tps)), al_sym(tlow)));
    } else {
      return xa_append_fast(
        al_cons(al_sym(nm), vs),
        al_list(al_sym(":where"), al_cons(al_sym(tlow), vs))
      );
    }
  }();
  const auto ps = xa_tr_default_params(al_nth(int64_t{2}, mrec), nullptr, nullptr, nullptr);
  const auto cap = xa_tr_default_caps(al_nth(int64_t{4}, mrec));
  const auto body = xa_append_fast(
    xa_tr_carry_ctrs(xa_nth_safe(int64_t{6}, mrec), nullptr, nullptr),
    al_nth(int64_t{7}, mrec)
  );
  const auto tail = al_if(al_is_null(cap), [&]() { return body; }, [&]() { return al_cons(cap, body); });
  return al_cons(al_sym("defun"), al_cons(hdr, al_cons(ps, al_cons(al_sym("->"), al_cons(al_nth(int64_t{3}, mrec), tail)))));
}

/// Drops the default-method templates from a unit's forms before its own Pass B: they exist only to be published
/// (and planned), never compiled or checked in the declaring unit, whose impls inherit defaults through Pass A.
[[nodiscard]] AlVal xa_trxu_drop_tdefs(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_trxu_tdef_name_p(xa_tgx_def_name(xa_tgx_unwrap(al_head(forms)))))) {
    return xa_trxu_drop_tdefs(al_tail(forms), acc);
  } else {
    return xa_trxu_drop_tdefs(al_tail(forms), al_cons(al_head(forms), acc));
  }
}

/// Tests whether any form of a list is a default-method template.
[[nodiscard]] AlVal xa_trxu_has_tdefs_p(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (al_truthy(xa_trxu_tdef_name_p(xa_tgx_def_name(xa_tgx_unwrap(al_head(forms)))))) {
    return true;
  } else {
    return xa_trxu_has_tdefs_p(al_tail(forms));
  }
}

/// Forms without default-method templates, sharing the input list when it holds none.
[[nodiscard]] AlVal xa_trxu_strip_tdefs(auto forms) {
  if (al_truthy(xa_trxu_has_tdefs_p(forms))) {
    return xa_trxu_drop_tdefs(forms, nullptr);
  } else {
    return forms;
  }
}

/// Cheap gate extension of `xa-tgx-maybe-p`: a parameterized impl or a trait with a default method may need
/// publishing.
[[nodiscard]] AlVal xa_trxu_maybe_form_p(auto hn, auto f) {
  if (al_equal(hn, "impl")) {
    return xa_tr_pimpl_form_p(f);
  } else if (al_equal(hn, "trait")) {
    return xa_trxu_any_dmethod_p(al_tail(al_tail(f)));
  } else {
    return nullptr;
  }
}

/// Tests whether a trait body holds a default method entry.
[[nodiscard]] AlVal xa_trxu_any_dmethod_p(auto ms) {
  if (al_is_null(al_is_pair(ms))) {
    return nullptr;
  } else if (al_truthy(xa_tr_dmethod_p(al_head(ms)))) {
    return true;
  } else {
    return xa_trxu_any_dmethod_p(al_tail(ms));
  }
}

/// Every `__xat_bimpl_` and `__xat_tdef_` template of an expanded unit, by name.
[[nodiscard]] AlVal xa_trxu_spec_table(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else {
    const auto f = xa_tgx_unwrap(al_head(forms));
    const auto nm = xa_tgx_def_name(f);
    return xa_trxu_spec_table(
      al_tail(forms),
      al_if((al_truthy(nm) && (al_truthy(xa_tr_bimpl_name_p(nm)) || al_truthy(xa_trxu_tdef_name_p(nm)))), [&]() { return xa_avl_put(nm, f, acc); }, [&]() { return acc; })
    );
  }
}

/// The parameterized impls the unit lowered itself, `((trait comp targets ivars) ...)`: Wave-T15 records with a
/// mangled component (seeded ones have none) and Wave-T11 `p:` records of single-parameter traits.
[[nodiscard]] AlVal xa_trxu_local_pimpls(auto ks, auto ctx, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    return xa_trxu_local_pimpls(
      al_tail(ks),
      ctx,
      [&]() -> AlVal {
        if ((al_len(k) > int64_t{3}) && al_equal(al_sub(k, int64_t{0}, int64_t{3}), "pp:")) {
          return xa_trxu_pp_recs(al_sub(k, int64_t{3}, al_len(k)), al_tail(xa_avl_get(k, ctx)), acc);
        } else if ((al_len(k) > int64_t{2}) && al_equal(al_sub(k, int64_t{0}, int64_t{2}), "p:")) {
          return xa_trxu_p_rec(k, al_tail(xa_avl_get(k, ctx)), ctx, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Adds the local records of one `pp:` entry.
[[nodiscard]] AlVal xa_trxu_pp_recs(auto tlow, auto recs, auto acc) {
  if (al_is_null(al_is_pair(recs))) {
    return acc;
  } else if (al_is_str(al_nth(int64_t{4}, al_head(recs)))) {
    return xa_trxu_pp_recs(
      tlow,
      al_tail(recs),
      al_cons(al_list(
        tlow,
        al_nth(int64_t{4}, al_head(recs)),
        al_nth(int64_t{5}, al_head(recs)),
        al_nth(int64_t{1}, al_head(recs))
      ), acc)
    );
  } else {
    return xa_trxu_pp_recs(tlow, al_tail(recs), acc);
  }
}

/// Adds one Wave-T11 `p:<xa-tr-k2 trait ctor>` record (a Wave-T15 trait's `p:` twin of a `pp:` record is skipped).
[[nodiscard]] AlVal xa_trxu_p_rec(auto k, auto rec, auto ctx, auto acc) {
  const auto parts = xa_tr_k2_split(k, int64_t{2});
  const auto tlow = al_if(al_is_null(parts), [&]() { return ""; }, [&]() { return al_head(parts); });
  const auto trec = xa_trmp_trec(tlow, ctx);
  if (al_is_null(parts) ||
    al_is_null(trec) ||
    al_truthy(xa_trmp_mp_trec_p(trec)) ||
    al_is_null(al_is_pair(al_nth(int64_t{2}, rec)))) {
    return acc;
  } else {
    return al_cons(al_list(
      tlow,
      xa_tr_zenc(al_tail(parts)),
      al_list(al_nth(int64_t{2}, rec)),
      al_nth(int64_t{0}, rec)
    ), acc);
  }
}

/// Lowercase, list-shaped impl variables `(("a" "ord") ...)` of a `((name . traits) ...)` declaration.
[[nodiscard]] AlVal xa_trxu_pub_ivars(auto ivs, auto acc) {
  if (al_is_null(al_is_pair(ivs))) {
    return al_reverse(acc);
  } else {
    return xa_trxu_pub_ivars(
      al_tail(ivs),
      al_cons(al_cons(al_string_downcase(al_head(al_head(ivs))), xa_tr_low_list(al_tail(al_head(ivs)), nullptr)), acc)
    );
  }
}

/// Looks up the templates of a list of names, skipping absent ones.
[[nodiscard]] AlVal xa_trxu_pick_defs(auto names, auto stab, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto hit = xa_avl_get(al_head(names), stab);
    return xa_trxu_pick_defs(
      al_tail(names),
      stab,
      al_if(al_is_null(hit), [&]() { return acc; }, [&]() { return al_cons(al_tail(hit), acc); })
    );
  }
}

/// Method template names of one parameterized impl: one per method of its trait.
[[nodiscard]] AlVal xa_trxu_bimpl_names(auto recs, auto tlow, auto comp, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    return xa_trxu_bimpl_names(
      al_tail(recs),
      tlow,
      comp,
      al_cons(xa_tr_bimpl_name(tlow, comp, al_nth(int64_t{0}, al_head(recs))), acc)
    );
  }
}

/// Template closure of several root templates: `(templates . functions)` as `xa-tgx-closure` returns it.
[[nodiscard]] AlVal xa_trxu_roots_closure(auto defs, auto dtab, auto work, auto fs) {
  if (al_is_null(defs)) {
    return xa_tgx_closure(work, dtab, nullptr, fs);
  } else {
    const auto r = xa_tgx_classify(xa_tgx_def_syms(al_head(defs)), "", dtab, work, fs);
    return xa_trxu_roots_closure(al_tail(defs), dtab, al_head(r), al_tail(r));
  }
}

/// Link list of a group of templates: one entry per ordinary unit function any of their bodies names.
[[nodiscard]] AlVal xa_trxu_group_links(auto defs, auto dtab, auto privmap) {
  return xa_tgx_links(
    xa_avl_keys_stk(
      al_list(xa_tgx_syms(xa_std_undeco_rev(defs, nullptr), nullptr)),
      nullptr
    ),
    "",
    dtab,
    privmap,
    nullptr
  );
}

/// Sorted union of the free references of a group of templates.
[[nodiscard]] AlVal xa_trxu_group_frees(auto defs, auto dtab, auto acc) {
  if (al_is_null(defs)) {
    return xa_avl_keys_stk(al_list(acc), nullptr);
  } else {
    return xa_trxu_group_frees(
      al_tail(defs),
      dtab,
      xa_str_list_to_avl(xa_tgx_frees(al_head(defs), dtab), acc)
    );
  }
}

/// Plans the parameterized impls of a unit: `(records templates functions)`, the transport (or refusal) records and
/// the template and function sets grown by the closures of the published ones.
[[nodiscard]] AlVal xa_trxu_plan_pimpls(auto pis, auto stab, auto dtab, auto privmap, auto ctx, auto ts, auto fs, auto acc) {
  if (al_is_null(pis)) {
    return al_list(al_reverse(acc), ts, fs);
  } else {
    const auto pi = al_head(pis);
    const auto trec = xa_trmp_trec(al_nth(int64_t{0}, pi), ctx);
    const auto names = [&]() -> AlVal {
      if (al_is_null(trec)) {
        return nullptr;
      } else {
        return xa_trxu_bimpl_names(
          al_nth(int64_t{2}, trec),
          al_nth(int64_t{0}, pi),
          al_nth(int64_t{1}, pi),
          nullptr
        );
      }
    }();
    const auto defs = xa_trxu_pick_defs(names, stab, nullptr);
    if (al_is_null(defs)) {
      return xa_trxu_plan_pimpls(al_tail(pis), stab, dtab, privmap, ctx, ts, fs, acc);
    } else {
      const auto c = xa_trxu_roots_closure(defs, dtab, nullptr, nullptr);
      const auto fks = xa_avl_keys_stk(al_list(al_tail(c)), nullptr);
      const auto nk = xa_tgx_first_unlinkable(fks, dtab, privmap);
      const auto own = xa_avl_get(al_cat("io:", al_head(names)), ctx);
      return xa_trxu_plan_pimpls(
        al_tail(pis),
        stab,
        dtab,
        privmap,
        ctx,
        al_if(al_is_null(nk), [&]() { return xa_str_list_to_avl(xa_avl_keys_stk(al_list(al_head(c)), nullptr), ts); }, [&]() { return ts; }),
        al_if(al_is_null(nk), [&]() { return xa_str_list_to_avl(fks, fs); }, [&]() { return fs; }),
        al_cons([&]() -> AlVal {
          if (al_is_null(xa_trxu_pimpl_shape_ok_p(
            al_nth(int64_t{1}, pi),
            al_nth(int64_t{2}, pi),
            al_nth(int64_t{3}, pi)
          ))) {
            return al_list(
              al_sym("__xa_pimpl_none"),
              al_nth(int64_t{0}, pi),
              al_nth(int64_t{1}, pi),
              "its target types have no transportable shape"
            );
          } else if (al_is_null(nk)) {
            return al_list(
              al_sym("__xa_pimpl_meta"),
              al_nth(int64_t{0}, pi),
              al_nth(int64_t{1}, pi),
              al_nth(int64_t{2}, pi),
              xa_trxu_pub_ivars(al_nth(int64_t{3}, pi), nullptr),
              al_if(al_is_null(own), [&]() { return ""; }, [&]() { return al_tail(own); }),
              defs,
              xa_trxu_group_links(defs, dtab, privmap),
              xa_trxu_group_frees(defs, dtab, nullptr)
            );
          } else {
            return al_list(
              al_sym("__xa_pimpl_none"),
              al_nth(int64_t{0}, pi),
              al_nth(int64_t{1}, pi),
              xa_trxu_refusal(nk)
            );
          }
        }(), acc)
      );
    }
  }
}

/// Reason a template cannot be published: the first function of its closure no sibling unit can link.
[[nodiscard]] AlVal xa_trxu_refusal(auto nk) {
  return al_cat("it calls ", al_cat(nk, ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)"));
}

/// Plans the default-method templates of a unit (`" ?tdefs"` infos): `(records templates functions)`.
[[nodiscard]] AlVal xa_trxu_plan_tdefs(auto tds, auto stab, auto dtab, auto privmap, auto ts, auto fs, auto acc) {
  if (al_is_null(tds)) {
    return al_list(al_reverse(acc), ts, fs);
  } else {
    const auto td = al_head(tds);
    const auto hit = xa_avl_get(al_nth(int64_t{2}, td), stab);
    if (al_is_null(hit)) {
      return xa_trxu_plan_tdefs(al_tail(tds), stab, dtab, privmap, ts, fs, acc);
    } else {
      const auto defs = al_list(al_tail(hit));
      const auto c = xa_trxu_roots_closure(defs, dtab, nullptr, nullptr);
      const auto fks = xa_avl_keys_stk(al_list(al_tail(c)), nullptr);
      const auto nk = xa_tgx_first_unlinkable(fks, dtab, privmap);
      const auto own = xa_tr_name_mod(al_nth(int64_t{0}, td));
      return xa_trxu_plan_tdefs(
        al_tail(tds),
        stab,
        dtab,
        privmap,
        al_if(al_is_null(nk), [&]() { return xa_str_list_to_avl(xa_avl_keys_stk(al_list(al_head(c)), nullptr), ts); }, [&]() { return ts; }),
        al_if(al_is_null(nk), [&]() { return xa_str_list_to_avl(fks, fs); }, [&]() { return fs; }),
        al_cons([&]() -> AlVal {
          if (al_is_null(nk)) {
            return al_list(
              al_sym("__xa_tdef_meta"),
              al_nth(int64_t{0}, td),
              al_nth(int64_t{1}, td),
              al_if(al_is_null(own), [&]() { return ""; }, [&]() { return own; }),
              al_tail(hit),
              xa_trxu_group_links(defs, dtab, privmap),
              xa_trxu_group_frees(defs, dtab, nullptr)
            );
          } else {
            return al_list(
              al_sym("__xa_tdef_none"),
              al_nth(int64_t{0}, td),
              al_nth(int64_t{1}, td),
              xa_trxu_refusal(nk)
            );
          }
        }(), acc)
      );
    }
  }
}

/// Wave-T18E part of `xa-tgx-plan`: `(records templates functions)` for the unit's parameterized impls and default
/// methods, given the Wave-T14 template and function sets `ts` / `fs` (AVL name sets) it extends.
[[nodiscard]] AlVal xa_trxu_plan_xu(auto forms, auto dtab, auto privmap, auto ctx, auto ts, auto fs) {
  if (al_is_null(ctx)) {
    return al_list(nullptr, ts, fs);
  } else {
    const auto stab = xa_trxu_spec_table(forms, nullptr);
    const auto pis = al_if(al_is_null(stab), [&]() { return nullptr; }, [&]() { return xa_trxu_local_pimpls(xa_avl_keys_stk(al_list(ctx), nullptr), ctx, nullptr); });
    const auto r1 = xa_trxu_plan_pimpls(pis, stab, dtab, privmap, ctx, ts, fs, nullptr);
    const auto tdh = xa_avl_get(" ?tdefs", ctx);
    const auto r2 = xa_trxu_plan_tdefs(
      al_if((al_is_null(tdh) || al_is_null(stab)), [&]() { return nullptr; }, [&]() { return al_tail(tdh); }),
      stab,
      dtab,
      privmap,
      al_nth(int64_t{1}, r1),
      al_nth(int64_t{2}, r1),
      nullptr
    );
    return al_list(
      xa_append_fast(al_nth(int64_t{0}, r1), al_nth(int64_t{0}, r2)),
      al_nth(int64_t{1}, r2),
      al_nth(int64_t{2}, r2)
    );
  }
}

/// Seeds one sibling default-method record into Pass A's trait table: `td:<trait>|<method>` -> `(template owner)`,
/// or for a refusal `tdn:<trait>|<method>` -> reason, read by `xa-trxu-inherit-x`.
[[nodiscard]] AlVal xa_trxu_seed_tdef(auto f, auto ctx) {
  const auto k = xa_tr_k2(al_nth(int64_t{1}, f), al_nth(int64_t{2}, f));
  if (al_equal(xa_mpat_hn(f), "__xa_tdef_meta")) {
    return xa_avl_put(
      al_cat("td:", k),
      al_list(
        xa_trxu_tdef_name(al_nth(int64_t{1}, f), al_nth(int64_t{2}, f)),
        al_nth(int64_t{3}, f)
      ),
      ctx
    );
  } else {
    return xa_avl_put(al_cat("tdn:", k), al_nth(int64_t{3}, f), ctx);
  }
}

/// Inherited definition of a defaulted method an impl omits, when its trait comes from a sibling unit: a forwarding
/// helper under the impl helper name whose body calls the sibling's published default template with the method's
/// own parameters, so Pass B instantiates the template at the impl's types and every instance is checked like local
/// code. A refused default and a defaulted method no record covers are errors.
[[nodiscard]] AlVal xa_trxu_inherit_x(auto mrec, auto tlow, auto tp, auto tdisp, auto tycomp, auto tydisp, auto tysym, auto hps, auto ctx) {
  const auto k = xa_tr_k2(tlow, xa_tr_base_name(al_nth(int64_t{0}, mrec)));
  const auto hit = xa_avl_get(al_cat("td:", k), ctx);
  const auto nh = al_if(al_is_null(hit), [&]() { return xa_avl_get(al_cat("tdn:", k), ctx); }, [&]() { return nullptr; });
  if (al_truthy(hit)) {
    return xa_tr_default_def(
      xa_trxu_fwd_mrec(mrec, al_nth(int64_t{0}, al_tail(hit))),
      tlow,
      tp,
      tycomp,
      tysym,
      hps,
      ctx
    );
  } else if (al_truthy(nh)) {
    throw std::runtime_error(al_str(al_cat("Impl error: default method ", al_cat(al_nth(int64_t{1}, mrec), al_cat(" of trait ", al_cat(tdisp, al_cat(" cannot be inherited from its separately compiled unit: ", al_cat(al_tail(nh), "; define it in this impl"))))))));
  } else {
    throw std::runtime_error(al_str(al_cat("Impl error: impl of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, al_cat(" is missing method ", al_nth(int64_t{1}, mrec))))))));
  }
}

/// A method record whose default body is one call of the published template with the method's parameters.
[[nodiscard]] AlVal xa_trxu_fwd_mrec(auto mrec, auto tname) {
  return al_list(
    al_nth(int64_t{0}, mrec),
    al_nth(int64_t{1}, mrec),
    al_nth(int64_t{2}, mrec),
    al_nth(int64_t{3}, mrec),
    al_nth(int64_t{4}, mrec),
    al_nth(int64_t{5}, mrec),
    nullptr,
    al_list(al_cons(al_sym(tname), xa_trxu_param_syms(al_nth(int64_t{2}, mrec), nullptr)))
  );
}

/// Parameter name symbols of a `(name . type)` list.
[[nodiscard]] AlVal xa_trxu_param_syms(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_trxu_param_syms(al_tail(ps), al_cons(al_sym(al_head(al_head(ps))), acc));
  }
}

/// Tests whether a defaulted method of a seeded trait is covered by a sibling default-method record.
[[nodiscard]] AlVal xa_trxu_tdef_known_p(auto tlow, auto m, auto ctx) {
  return xa_sb_has_p(al_cat("td:", xa_tr_k2(tlow, xa_tr_base_name(m))), ctx);
}

/// Rewrites a list of Wave-T14/T18E records into the Wave-T14 import shape `(__xa_tgen_meta <name> t <def> <links>
/// <frees>)`, one per transported template (the link list rides on a group's first template); refusals are dropped
/// (Pass B seeding turns them into diagnostics) and Wave-T14 records pass through.
[[nodiscard]] AlVal xa_trxu_norm_recs(auto recs, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(recs);
    const auto h = xa_mpat_hn(r);
    return xa_trxu_norm_recs(
      al_tail(recs),
      [&]() -> AlVal {
        if (al_equal(h, "__xa_pimpl_meta")) {
          return xa_trxu_norm_defs(
            al_nth(int64_t{6}, r),
            al_nth(int64_t{7}, r),
            al_nth(int64_t{8}, r),
            acc
          );
        } else if (al_equal(h, "__xa_tdef_meta")) {
          return al_cons(al_list(
            al_sym("__xa_tgen_meta"),
            xa_tgx_def_name(al_nth(int64_t{4}, r)),
            true,
            al_nth(int64_t{4}, r),
            al_nth(int64_t{5}, r),
            al_nth(int64_t{6}, r)
          ), acc);
        } else if (al_equal(h, "__xa_pimpl_none") || al_equal(h, "__xa_tdef_none")) {
          return acc;
        } else {
          return al_cons(r, acc);
        }
      }()
    );
  }
}

/// One import-shape record per template of a group.
[[nodiscard]] AlVal xa_trxu_norm_defs(auto defs, auto links, auto frees, auto acc) {
  if (al_is_null(al_is_pair(defs))) {
    return acc;
  } else {
    return xa_trxu_norm_defs(
      al_tail(defs),
      nullptr,
      frees,
      al_cons(al_list(
        al_sym("__xa_tgen_meta"),
        xa_tgx_def_name(al_head(defs)),
        true,
        al_head(defs),
        links,
        frees
      ), acc)
    );
  }
}

/// Pass B trait table extended with a sibling's transported impls and defaults: each parameterized impl becomes
/// instantiable here (a Wave-T11 `p:` record, or the mangled component of the seeded Wave-T15 `pp:` record), its
/// refusal is kept for the diagnostic, and every transported template records its owning module (`io:`), so the
/// instances it yields keep that module's privacy.
[[nodiscard]] AlVal xa_trxu_seed_b(auto recs, auto ctx) {
  if (al_is_null(recs)) {
    return ctx;
  } else {
    const auto r = al_head(recs);
    const auto h = xa_mpat_hn(r);
    return xa_trxu_seed_b(
      al_tail(recs),
      [&]() -> AlVal {
        if (al_equal(h, "__xa_pimpl_meta")) {
          return xa_trxu_owners(al_nth(int64_t{6}, r), al_nth(int64_t{5}, r), xa_trxu_seed_pimpl(r, ctx));
        } else if (al_equal(h, "__xa_pimpl_none")) {
          return xa_avl_put(
            al_cat("pn:", xa_tr_k2(al_nth(int64_t{1}, r), al_nth(int64_t{2}, r))),
            al_nth(int64_t{3}, r),
            ctx
          );
        } else if (al_equal(h, "__xa_tdef_meta") && (al_len(al_nth(int64_t{3}, r)) > int64_t{0})) {
          return xa_avl_put(
            al_cat("io:", xa_tgx_def_name(al_nth(int64_t{4}, r))),
            al_nth(int64_t{3}, r),
            ctx
          );
        } else {
          return ctx;
        }
      }()
    );
  }
}

/// Records the owning module of each template of a group (none for a top-level impl).
[[nodiscard]] AlVal xa_trxu_owners(auto defs, auto own, auto ctx) {
  if (al_is_null(al_is_pair(defs)) || al_equal(own, "")) {
    return ctx;
  } else {
    return xa_trxu_owners(
      al_tail(defs),
      own,
      xa_avl_put(al_cat("io:", xa_tgx_def_name(al_head(defs))), own, ctx)
    );
  }
}

/// Makes one sibling parameterized impl instantiable here.
[[nodiscard]] AlVal xa_trxu_seed_pimpl(auto r, auto ctx) {
  const auto tlow = al_nth(int64_t{1}, r);
  const auto trec = xa_trmp_trec(tlow, ctx);
  if (al_is_null(trec)) {
    return ctx;
  } else if (al_truthy(xa_trmp_mp_trec_p(trec))) {
    return xa_trxu_seed_pp(tlow, r, ctx);
  } else {
    return xa_trxu_seed_p1(tlow, al_nth(int64_t{3}, r), al_nth(int64_t{4}, r), ctx);
  }
}

/// Wave-T11 path: registers `p:<trait>|<ctor>` exactly as `xa-tr-lower-pimpl` would for a local impl.
[[nodiscard]] AlVal xa_trxu_seed_p1(auto tlow, auto targets, auto ivars, auto ctx) {
  const auto tysym = al_head(targets);
  const auto chead = xa_tr_ty_head(tysym);
  const auto pkey = al_cat("p:", xa_tr_k2(tlow, al_if(al_is_null(chead), [&]() { return ""; }, [&]() { return chead; })));
  if (al_is_null(chead) ||
    al_is_null(al_is_pair(tysym)) ||
    al_is_null(xa_trxu_sym_list_p(al_tail(tysym))) ||
    al_is_null(al_equal(xa_list_len(al_tail(tysym)), xa_list_len(ivars)))) {
    throw std::runtime_error(al_str(al_cat("Impl error: malformed parameterized impl record of trait ", tlow)));
  } else if (al_truthy(xa_sb_has_p(pkey, ctx))) {
    throw std::runtime_error(al_str(al_cat("Impl error: overlapping impls of trait ", al_cat(tlow, al_cat(" for ", al_cat(xa_tr_ty_show(tysym), " and for an impl of the same constructor in a separately compiled unit"))))));
  } else {
    return xa_avl_put(
      pkey,
      al_list(ivars, xa_tr_lows(al_tail(tysym), nullptr), tysym, xa_tr_ty_show(tysym)),
      ctx
    );
  }
}

/// Tests whether a list holds only non-nil symbols.
[[nodiscard]] AlVal xa_trxu_sym_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    return xa_trxu_sym_list_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Wave-T15 path: the seeded `pp:` record whose patterns mangle to the transport's component gets that component
/// (making it instantiable) and is re-registered through `xa-trmp-reg-pimpl`, so a single-parameter trait gets its `p:`
/// twin. A trait this unit declares itself seeds no sibling impl records (they are read before its own traits), so the
/// transport is left unused there. For a sibling trait, a pure impl its unit published as the 5-slot Wave-T11 record
/// seeds its record from the transport (`xa-trxu-seed-pp-old`); a transport without any impl record is malformed.
[[nodiscard]] AlVal xa_trxu_seed_pp(auto tlow, auto r, auto ctx) {
  const auto comp = al_nth(int64_t{2}, r);
  const auto old = xa_avl_get(al_cat("pp:", tlow), ctx);
  const auto sp = xa_trxu_split_pp(
    al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return al_tail(old); }),
    comp,
    nullptr,
    nullptr
  );
  const auto ifm = xa_avl_get(" ?ifm", ctx);
  const auto ms = al_if(al_is_null(ifm), [&]() { return nullptr; }, [&]() { return al_tail(ifm); });
  if (al_is_null(al_head(sp)) && al_is_null(xa_trxu_find_trait_meta(tlow, ms))) {
    return ctx;
  } else if (al_is_null(al_head(sp)) &&
    al_truthy(xa_trxu_find_old_pimpl(tlow, xa_tr_bimpl_chead(al_head(al_nth(int64_t{3}, r))), ms))) {
    return xa_trxu_seed_pp_old(tlow, r, ctx);
  } else if (al_is_null(al_head(sp))) {
    throw std::runtime_error(al_str(al_cat("Impl error: parameterized impl record of trait ", al_cat(tlow, " has no matching impl record"))));
  } else {
    const auto rec = al_head(sp);
    return xa_trmp_reg_pimpl(
      al_list(
        tlow,
        tlow,
        al_nth(int64_t{0}, rec),
        al_nth(int64_t{5}, rec),
        al_nth(int64_t{2}, rec),
        al_nth(int64_t{1}, rec),
        al_nth(int64_t{3}, rec),
        comp
      ),
      xa_avl_put(al_cat("pp:", tlow), al_tail(sp), ctx)
    );
  }
}

/// The 5-slot Wave-T11 `__xa_impl_meta` record a sibling published for a parameterized impl of `tlow` at the
/// constructor `chead`, among interface metas, or nil.
[[nodiscard]] AlVal xa_trxu_find_old_pimpl(auto tlow, auto chead, auto ifm) {
  if (al_is_null(chead) || al_is_null(al_is_pair(ifm))) {
    return nullptr;
  } else if (al_equal(xa_mpat_hn(al_head(ifm)), "__xa_impl_meta") &&
    al_equal(xa_list_len(al_head(ifm)), int64_t{5}) &&
    al_equal(al_nth(int64_t{1}, al_head(ifm)), tlow) &&
    al_equal(al_nth(int64_t{2}, al_head(ifm)), chead)) {
    return al_head(ifm);
  } else {
    return xa_trxu_find_old_pimpl(tlow, chead, al_tail(ifm));
  }
}

/// Seeds the `pp:` record of a sibling's pure parameterized impl of a Wave-T15 trait, which its unit, not seeing the
/// trait, published as the effect-free 5-slot Wave-T11 record that `xa-tr-seed-impl` skips (`xa-trmp-seed-note-old`
/// covers the concrete case): the transport's one target `(C v ...)`, whose arguments must be exactly its impl
/// variables, becomes the `(k c v ...)` pattern a local impl yields, instantiable at the transport's component and
/// joined to the overlap check. No `pe:` record is written, so `xa-tref-inst-effs` reads every instance as pure.
[[nodiscard]] AlVal xa_trxu_seed_pp_old(auto tlow, auto r, auto ctx) {
  const auto targets = al_nth(int64_t{3}, r);
  const auto ty = al_head(targets);
  const auto ivars = al_nth(int64_t{4}, r);
  const auto vs = al_if(al_is_pair(ty), [&]() { return xa_tr_lows(al_tail(ty), nullptr); }, [&]() { return nullptr; });
  const auto pats = al_list(al_cons(al_sym("k"), al_cons(xa_tr_bimpl_chead(ty), vs)));
  const auto tydisp = xa_tr_ty_show(ty);
  if (al_is_pair(al_tail(targets)) ||
    al_is_null(vs) ||
    al_is_null(xa_trxu_sym_list_p(al_tail(ty))) ||
    al_is_null(al_equal(xa_list_len(vs), xa_list_len(ivars))) ||
    al_is_null(xa_trmp_all_in_p(xa_tr_binder_syms(ivars, nullptr), vs)) ||
    al_is_null(al_equal(xa_trmp_patterns_comp(pats, nullptr), al_nth(int64_t{2}, r)))) {
    throw std::runtime_error(al_str(al_cat("Impl error: malformed parameterized impl record of trait ", tlow)));
  } else {
    [[maybe_unused]] const auto _ov = xa_trmp_chk_overlap(pats, tydisp, tlow, xa_trmp_ip_of(tlow, ctx));
    return xa_trmp_reg_pimpl(
      al_list(tlow, tlow, pats, targets, tydisp, ivars, nullptr, al_nth(int64_t{2}, r)),
      xa_trmp_note_ip(tlow, pats, tydisp, ctx)
    );
  }
}

/// Splits a `pp:` list into `(matching-seeded-record . others)`.
[[nodiscard]] AlVal xa_trxu_split_pp(auto recs, auto comp, auto hit, auto acc) {
  if (al_is_null(al_is_pair(recs))) {
    return al_cons(hit, al_reverse(acc));
  } else if (al_is_null(hit) &&
    al_is_null(al_nth(int64_t{4}, al_head(recs))) &&
    al_equal(xa_trmp_patterns_comp(al_nth(int64_t{0}, al_head(recs)), nullptr), comp)) {
    return xa_trxu_split_pp(al_tail(recs), comp, al_head(recs), acc);
  } else {
    return xa_trxu_split_pp(al_tail(recs), comp, hit, al_cons(al_head(recs), acc));
  }
}

/// The refusal reason a sibling recorded for its parameterized impl of a trait at a component, or nil.
[[nodiscard]] AlVal xa_trxu_pimpl_refusal(auto tlow, auto comp, auto ctx) {
  const auto h = xa_avl_get(al_cat("pn:", xa_tr_k2(tlow, comp)), ctx);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_tail(h);
  }
}

/// Error for an instantiation of a sibling parameterized impl its unit could not publish.
[[nodiscard]] AlVal xa_trxu_refused(auto tdisp, auto tydisp, auto reason) {
  throw std::runtime_error(al_str(al_cat("Type error: ", al_cat(tdisp, al_cat(" ", al_cat(tydisp, al_cat(" from a separately compiled unit cannot be instantiated across units: ", reason)))))));
}

/// Owning module of a transported default-method template (Pass B worklist owner), or nil.
[[nodiscard]] AlVal xa_trxu_gen_owner(auto hn, auto ctx) {
  if (al_truthy(xa_trxu_tdef_name_p(hn))) {
    const auto h = xa_avl_get(al_cat("io:", hn), ctx);
    if (al_is_null(h)) {
      return nullptr;
    } else {
      return al_tail(h);
    }
  } else {
    return nullptr;
  }
}

/// Validates a published trait name: a non-empty lowercase string, a plain or `mod/name` name outside `__xat_`.
[[nodiscard]] AlVal xa_trxu_tname_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) > int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            al_equal(s, al_string_downcase(s)),
            [&]() -> AlVal {
              return al_and(
                xa_tr_qual_name_ok_p(s),
                [&]() -> AlVal {
                  return al_is_null(xa_tr_reserved_name_p(s));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Validates a mangled component: a non-empty string of lowercase letters, digits and `_`.
[[nodiscard]] AlVal xa_trxu_comp_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) > int64_t{0}),
        [&]() -> AlVal {
          return xa_trxu_comp_loop(s, int64_t{0}, al_len(s));
        }
      );
    }
  );
}

/// Byte loop of `xa-trxu-comp-p`.
[[nodiscard]] AlVal xa_trxu_comp_loop(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_tr_mangle_ok_p(al_at(s, i))) || al_equal(al_at(s, i), int64_t{95})) {
    return xa_trxu_comp_loop(s, (i + int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// Validates an owner slot: "" or a valid module name.
[[nodiscard]] AlVal xa_trxu_owner_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_or(al_equal(s, ""), [&]() -> AlVal { return xa_mod_valid_name_p(s); });
    }
  );
}

/// Validates the impl variable slot: proper lists of non-empty lowercase strings, distinct variable names without a
/// module qualifier, each constraint a valid trait name.
[[nodiscard]] AlVal xa_trxu_ivars_p(auto es, auto seen) {
  if (al_is_null(es)) {
    return true;
  } else if (al_is_null(al_is_pair(es))) {
    return nullptr;
  } else if (al_is_pair(al_head(es)) &&
    al_truthy(xa_asm_proper_list_p(al_head(es))) &&
    al_truthy(xa_trxu_strs_p(al_head(es))) &&
    al_truthy(xa_trxu_meth_p(al_head(al_head(es)))) &&
    al_truthy(xa_trxu_tnames_p(al_tail(al_head(es)))) &&
    al_is_null(xa_sb_has_p(al_head(al_head(es)), seen))) {
    return xa_trxu_ivars_p(al_tail(es), xa_avl_put(al_head(al_head(es)), true, seen));
  } else {
    return nullptr;
  }
}

/// Tests whether a proper list holds only non-empty lowercase strings.
[[nodiscard]] AlVal xa_trxu_strs_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) &&
    al_is_str(al_head(xs)) &&
    (al_len(al_head(xs)) > int64_t{0}) &&
    al_equal(al_head(xs), al_string_downcase(al_head(xs)))) {
    return xa_trxu_strs_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Validates the target slot: a non-empty proper list of type expressions.
[[nodiscard]] AlVal xa_trxu_targets_p(auto ts) {
  return al_and(
    al_is_pair(ts),
    [&]() -> AlVal {
      return al_and(xa_asm_proper_list_p(ts), [&]() -> AlVal { return xa_trmp_tgx_tyx_p(al_list(ts)); });
    }
  );
}

/// Validates one parameterized-impl method template: a proper definition whose header names a template of this
/// impl (`__xat_bimpl_<trait>_<comp>_<m>`) over valid generic parameters, with proper parameters and a body.
[[nodiscard]] AlVal xa_trxu_bdef_p(auto f, auto pfx) {
  return al_and(
    al_is_pair(f),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(f),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(f) >= int64_t{4}),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(f)),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(al_head(f))),
                    [&]() -> AlVal {
                      return al_and(
                        xa_str_in(al_string_downcase(al_str(al_head(f))), "def", "def-", "defun", "defun-local"),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(al_nth(int64_t{1}, f)),
                            [&]() -> AlVal {
                              return al_and(
                                xa_asm_proper_list_p(al_nth(int64_t{1}, f)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_sym(al_head(al_nth(int64_t{1}, f))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_is_null(al_head(al_nth(int64_t{1}, f))))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            [&]() -> AlVal {
                                              const auto nm = al_string_downcase(al_str(al_head(al_nth(int64_t{1}, f))));
                                              return al_and(
                                                (al_len(nm) > al_len(pfx)),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_equal(al_sub(nm, int64_t{0}, al_len(pfx)), pfx),
                                                    [&]() -> AlVal {
                                                      return xa_trxu_comp_p(al_sub(nm, al_len(pfx), al_len(nm)));
                                                    }
                                                  );
                                                }
                                              );
                                            }(),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_is_pair(al_tail(al_nth(int64_t{1}, f))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_tgx_valid_tps_p(al_tail(al_nth(int64_t{1}, f))),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_asm_proper_list_p(al_nth(int64_t{2}, f)),
                                                        [&]() -> AlVal {
                                                          return xa_tgx_has_body_p(al_tail(al_tail(al_tail(f))));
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
          );
        }
      );
    }
  );
}

/// Validates every template of a group, with distinct names.
[[nodiscard]] AlVal xa_trxu_bdefs_p(auto ds, auto pfx, auto seen) {
  if (al_is_null(ds)) {
    return true;
  } else if (al_is_null(al_is_pair(ds))) {
    return nullptr;
  } else if (al_truthy(xa_trxu_bdef_p(al_head(ds), pfx)) &&
    al_is_null(xa_sb_has_p(xa_tgx_def_name(al_head(ds)), seen))) {
    return xa_trxu_bdefs_p(al_tail(ds), pfx, xa_avl_put(xa_tgx_def_name(al_head(ds)), true, seen));
  } else {
    return nullptr;
  }
}

/// Validates a transported group's link list: Wave-T14 entry shapes (`xa-tgx-valid-links-p` per entry, against the
/// entry's own module), and a private entry only for a module-qualified function of the owning module.
[[nodiscard]] AlVal xa_trxu_links_p(auto ls, auto own) {
  if (al_is_null(ls)) {
    return true;
  } else if (al_is_null(al_is_pair(ls))) {
    return nullptr;
  } else if (al_is_pair(al_head(ls)) &&
    al_truthy(xa_asm_proper_list_p(al_head(ls))) &&
    al_equal(xa_list_len(al_head(ls)), int64_t{6}) &&
    al_truthy(xa_tgx_valid_name_p(al_nth(int64_t{0}, al_head(ls)))) &&
    al_truthy(xa_tgx_valid_links_p(
      al_list(al_head(ls)),
      xa_tr_name_mod(al_nth(int64_t{0}, al_head(ls)))
    )) &&
    (al_equal(al_nth(int64_t{4}, al_head(ls)), true) ||
      ((al_len(own) > int64_t{0}) &&
        al_equal(xa_tr_name_mod(al_nth(int64_t{0}, al_head(ls))), own)))) {
    return xa_trxu_links_p(al_tail(ls), own);
  } else {
    return nullptr;
  }
}

/// Validates a sibling's Wave-T18E record before it may seed this unit (`xa-xao-chk-ifitems`): every slot well
/// formed, and a transport's component exactly the one its targets mangle to, with every impl variable used in them
/// and constrained only by valid trait names. The linker's `xal-xu-valid-p` applies the same rules to the record text
/// (whose head spelling it also checks: this reader folds symbol case), and its `xal-xu-unit` ties each record to
/// the unit that publishes the trait or impl.
[[nodiscard]] AlVal xa_trxu_valid_meta_p(auto m) {
  const auto h = xa_mpat_hn(m);
  return al_and(
    xa_asm_proper_list_p(m),
    [&]() -> AlVal {
      return al_and(
        xa_trxu_tname_p(al_nth(int64_t{1}, m)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_equal(h, "__xa_pimpl_meta")) {
              return al_and(
                al_equal(xa_list_len(m), int64_t{9}),
                [&]() -> AlVal {
                  return al_and(
                    xa_trxu_comp_p(al_nth(int64_t{2}, m)),
                    [&]() -> AlVal {
                      return al_and(
                        xa_trxu_targets_p(al_nth(int64_t{3}, m)),
                        [&]() -> AlVal {
                          return al_and(
                            xa_asm_proper_list_p(al_nth(int64_t{4}, m)),
                            [&]() -> AlVal {
                              return al_and(
                                xa_trxu_ivars_p(al_nth(int64_t{4}, m), nullptr),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_trxu_owner_p(al_nth(int64_t{5}, m)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_trxu_ivars_in_p(al_nth(int64_t{4}, m), al_nth(int64_t{3}, m)),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(xa_trxu_targets_comp(
                                              al_nth(int64_t{3}, m),
                                              xa_tr_binder_syms(al_nth(int64_t{4}, m), nullptr),
                                              nullptr
                                            ), al_nth(int64_t{2}, m)),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_is_pair(al_nth(int64_t{6}, m)),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_trxu_bdefs_p(
                                                      al_nth(int64_t{6}, m),
                                                      xa_tr_bimpl_name(al_nth(int64_t{1}, m), al_nth(int64_t{2}, m), ""),
                                                      nullptr
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_trxu_links_p(al_nth(int64_t{7}, m), al_nth(int64_t{5}, m)),
                                                        [&]() -> AlVal {
                                                          return xa_tgx_valid_frees_p(al_nth(int64_t{8}, m));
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
            } else if (al_equal(h, "__xa_tdef_meta")) {
              return al_and(
                al_equal(xa_list_len(m), int64_t{7}),
                [&]() -> AlVal {
                  return al_and(
                    xa_trxu_meth_p(al_nth(int64_t{2}, m)),
                    [&]() -> AlVal {
                      return al_and(
                        xa_trxu_owner_p(al_nth(int64_t{3}, m)),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(al_nth(int64_t{3}, m), [&]() -> AlVal {
                              const auto md = xa_tr_name_mod(al_nth(int64_t{1}, m));
                              if (al_is_null(md)) {
                                return "";
                              } else {
                                return md;
                              }
                            }()),
                            [&]() -> AlVal {
                              return al_and(
                                xa_tgx_valid_def_p(
                                  al_nth(int64_t{4}, m),
                                  xa_trxu_tdef_name(al_nth(int64_t{1}, m), al_nth(int64_t{2}, m))
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_trxu_links_p(al_nth(int64_t{5}, m), al_nth(int64_t{3}, m)),
                                    [&]() -> AlVal {
                                      return xa_tgx_valid_frees_p(al_nth(int64_t{6}, m));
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
            } else if (al_equal(h, "__xa_pimpl_none")) {
              return al_and(
                al_equal(xa_list_len(m), int64_t{4}),
                [&]() -> AlVal {
                  return al_and(
                    xa_trxu_comp_p(al_nth(int64_t{2}, m)),
                    [&]() -> AlVal {
                      return (al_is_str(al_nth(int64_t{3}, m)) && (al_len(al_nth(int64_t{3}, m)) > int64_t{0}));
                    }
                  );
                }
              );
            } else if (al_equal(h, "__xa_tdef_none")) {
              return al_and(
                al_equal(xa_list_len(m), int64_t{4}),
                [&]() -> AlVal {
                  return al_and(
                    xa_trxu_meth_p(al_nth(int64_t{2}, m)),
                    [&]() -> AlVal {
                      return (al_is_str(al_nth(int64_t{3}, m)) && (al_len(al_nth(int64_t{3}, m)) > int64_t{0}));
                    }
                  );
                }
              );
            } else {
              return nullptr;
            }
          }();
        }
      );
    }
  );
}

/// Validates a published default-method name: a non-empty lowercase base name outside `__xat_`.
[[nodiscard]] AlVal xa_trxu_meth_p(auto s) {
  return (al_is_str(s) &&
    (al_len(s) > int64_t{0}) &&
    al_equal(s, al_string_downcase(s)) &&
    (al_string_find(s, "/", int64_t{0}) < int64_t{0}) &&
    al_is_null(xa_tr_reserved_name_p(s)));
}

/// Interface `def`s of a unit's impls extended with one `def` per default method a concrete impl inherits that no
/// earlier pass published: from a trait the unit declares itself (a single-parameter trait; `xa-trmp-inh-defs`
/// covers the Wave-T15 impls) or from a sibling trait whose default the sibling published (`__xa_tdef_meta` in
/// `ifm`), so a third unit calling the inherited method links against a published `S` stub.
[[nodiscard]] AlVal xa_trxu_iface_inh(auto forms, auto ifm, auto defs) {
  return xa_trxu_inh_walk(forms, forms, ifm, defs);
}

/// Walk of `xa-trxu-iface-inh`.
[[nodiscard]] AlVal xa_trxu_inh_walk(auto fs, auto forms, auto ifm, auto acc) {
  if (al_is_null(al_is_pair(fs))) {
    return acc;
  } else {
    const auto f = al_head(fs);
    const auto ok = al_and(
      xa_trm_impl_form_p(f),
      [&]() -> AlVal {
        return al_is_null(xa_trmp_pimpl_form_p(f));
      }
    );
    const auto h = al_if(al_truthy(ok), [&]() { return xa_trmp_impl_hdr(f); }, [&]() { return nullptr; });
    const auto tlow = [&]() -> AlVal {
      if (al_is_pair(h) &&
        al_is_sym(al_head(h)) &&
        (!al_is_null(al_head(h))) &&
        al_is_pair(al_tail(h))) {
        return al_string_downcase(al_str(al_head(h)));
      } else {
        return nullptr;
      }
    }();
    const auto tf = al_if(al_is_null(tlow), [&]() { return nullptr; }, [&]() { return xa_trmp_find_trait_form(tlow, forms); });
    return xa_trxu_inh_walk(
      al_tail(fs),
      forms,
      ifm,
      [&]() -> AlVal {
        if (al_is_null(tlow)) {
          return acc;
        } else if (al_truthy(tf)) {
          if (al_truthy(xa_trmp_iface_mp_impl_p(f))) {
            return acc;
          } else {
            return xa_append_fast(acc, xa_trmp_inh_stubs(f, h, tf));
          }
        } else {
          return xa_append_fast(acc, xa_trxu_xinh_stubs(f, h, tlow, ifm));
        }
      }()
    );
  }
}

/// The sibling trait record of `tlow` among interface metas, or nil.
[[nodiscard]] AlVal xa_trxu_find_trait_meta(auto tlow, auto ifm) {
  if (al_is_null(al_is_pair(ifm))) {
    return nullptr;
  } else if (al_truthy(xa_str_in(xa_mpat_hn(al_head(ifm)), "__xa_trait_meta", "__xa_trait_meta2")) &&
    al_equal(al_nth(int64_t{1}, al_head(ifm)), tlow)) {
    return al_head(ifm);
  } else {
    return xa_trxu_find_trait_meta(tlow, al_tail(ifm));
  }
}

/// Method names whose defaults a sibling published for `tlow`.
[[nodiscard]] AlVal xa_trxu_tdef_methods_of(auto tlow, auto ifm, auto acc) {
  if (al_is_null(al_is_pair(ifm))) {
    return acc;
  } else if (al_equal(xa_mpat_hn(al_head(ifm)), "__xa_tdef_meta") &&
    al_equal(al_nth(int64_t{1}, al_head(ifm)), tlow)) {
    return xa_trxu_tdef_methods_of(
      tlow,
      al_tail(ifm),
      al_cons(al_nth(int64_t{2}, al_head(ifm)), acc)
    );
  } else {
    return xa_trxu_tdef_methods_of(tlow, al_tail(ifm), acc);
  }
}

/// Stubs of the sibling defaults one concrete impl inherits: the trait's method signature with its parameters
/// instantiated at the impl's targets and its projections at the impl's associated type bindings. An impl whose
/// targets are not all named types is invalid (its compile reports why), so it publishes none.
[[nodiscard]] AlVal xa_trxu_xinh_stubs(auto f, auto h, auto tlow, auto ifm) {
  const auto tm = al_if(al_truthy(xa_trxu_sym_list_p(al_tail(h))), [&]() { return xa_trxu_find_trait_meta(tlow, ifm); }, [&]() { return nullptr; });
  const auto dms = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_trxu_tdef_methods_of(tlow, ifm, nullptr); });
  if (al_is_null(dms)) {
    return nullptr;
  } else {
    const auto mp = al_equal(xa_mpat_hn(tm), "__xa_trait_meta2");
    const auto tps = al_if(al_truthy(mp), [&]() { return al_nth(int64_t{3}, tm); }, [&]() { return al_list(al_nth(int64_t{3}, tm)); });
    const auto env = xa_tr_bind_ty_args(xa_tr_low_list(tps, nullptr), al_tail(h), nullptr);
    const auto body = al_tail(al_tail(f));
    const auto bm = xa_trmp_iface_binds(al_head(xa_trmp_split_assocs(body, nullptr, nullptr)), nullptr);
    const auto comp = al_if(al_truthy(mp), [&]() { return xa_trmp_tuple_comp(al_tail(h), nullptr); }, [&]() { return xa_tr_zenc(xa_tr_tyname(al_nth(int64_t{1}, h))); });
    const auto have = xa_trmp_iface_methods(body, tlow, comp, nullptr, nullptr);
    const auto sg = xa_trxu_xinh_sigma(
      f,
      al_if(al_truthy(mp), [&]() { return xa_nth_safe(int64_t{8}, tm); }, [&]() { return nullptr; })
    );
    if (al_is_null(comp)) {
      return nullptr;
    } else {
      return xa_trxu_xinh_loop(al_nth(int64_t{4}, tm), dms, have, tlow, comp, env, bm, sg, nullptr);
    }
  }
}

/// Effect substitution of the inherited stubs of a concrete impl: each effect parameter of the trait's meta2 `:eff`
/// slot `s` bound to the impl's effect argument (pure when omitted), or nil for a trait without effect parameters.
[[nodiscard]] AlVal xa_trxu_xinh_sigma(auto f, auto s) {
  return xa_trxu_impl_sigma(
    f,
    al_if(al_is_pair(s), [&]() { return al_nth(int64_t{1}, s); }, [&]() { return nullptr; })
  );
}

/// Effect substitution of a concrete impl `f` of a trait with the effect parameters `eps` (`"!e"` strings in header
/// order), read from the impl form alone: the substitution `xa-tref-impl-eff` builds in Pass A, nil without any.
[[nodiscard]] AlVal xa_trxu_impl_sigma(auto f, auto eps) {
  if (al_is_pair(eps)) {
    return xa_tref_mk_sigma(
      eps,
      xa_tref_pad(
        xa_tref_meta_sets(xa_tref_impl_effargs(f), nullptr),
        xa_list_len(eps),
        nullptr
      ),
      nullptr
    );
  } else {
    return nullptr;
  }
}

/// One stub per published default method the impl does not define.
[[nodiscard]] AlVal xa_trxu_xinh_loop(auto ms, auto dms, auto have, auto tlow, auto comp, auto env, auto bm, auto sg, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return al_reverse(acc);
  } else {
    const auto nm = xa_tr_base_name(al_string_downcase(al_nth(int64_t{0}, al_head(ms))));
    return xa_trxu_xinh_loop(
      al_tail(ms),
      dms,
      have,
      tlow,
      comp,
      env,
      bm,
      sg,
      al_if((al_is_null(xa_str_in_list_p(nm, dms)) || al_truthy(xa_trmp_ms_has_p(nm, have))), [&]() { return acc; }, [&]() { return al_cons(xa_trxu_xinh_stub(al_head(ms), al_sym(xa_tr_impl_name_c(tlow, comp, nm)), env, bm, sg), acc); })
    );
  }
}

/// Body-less `def` of one inherited method from its trait metadata tuple `("<m>" (("<p>" T) ...) R (eff ...) ...)`,
/// the trait's effect parameters instantiated at the impl's effect arguments (`sg`) in its clause and in its parameter
/// and return types (a callback's `fn` effects, a `dyn` effect argument), as `xa-tref-sigma-recs` instantiates the
/// helper the impl's unit compiles.
[[nodiscard]] AlVal xa_trxu_xinh_stub(auto mt, auto nm, auto env, auto bm, auto sg) {
  const auto ps = xa_trxu_stub_params(al_nth(int64_t{1}, mt), env, bm, sg, nullptr);
  const auto cap = xa_tr_default_caps(al_if(al_is_null(sg), [&]() { return al_nth(int64_t{3}, mt); }, [&]() { return xa_tref_norm(al_nth(int64_t{3}, mt), sg); }));
  const auto tail = al_if(al_is_null(cap), [&]() { return al_list(nullptr); }, [&]() { return al_list(cap, nullptr); });
  return al_cons(al_sym("def"), al_cons(nm, al_cons(ps, al_cons(al_sym("->"), al_cons(xa_tref_subst(xa_trxu_subst(al_nth(int64_t{2}, mt), env, bm), sg), tail)))));
}

/// Typed parameters `((x T) ...)` of a stub.
[[nodiscard]] AlVal xa_trxu_stub_params(auto ps, auto env, auto bm, auto sg, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_trxu_stub_params(
      al_tail(ps),
      env,
      bm,
      sg,
      al_cons(al_list(
        al_sym(al_nth(int64_t{0}, al_head(ps))),
        xa_tref_subst(xa_trxu_subst(al_nth(int64_t{1}, al_head(ps)), env, bm), sg)
      ), acc)
    );
  }
}

/// Substitutes trait parameters (`env`) and associated type projections (`bm`, `(("<assoc>" T) ...)` matched by
/// base name) inside a published type expression.
[[nodiscard]] AlVal xa_trxu_subst(auto ty, auto env, auto bm) {
  if (al_is_null(ty)) {
    return ty;
  } else if (al_is_sym(ty)) {
    const auto hit = xa_avl_get(al_string_downcase(al_str(ty)), env);
    if (al_is_null(hit)) {
      return ty;
    } else {
      return al_tail(hit);
    }
  } else if (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_truthy(xa_trxu_bind_of(al_head(ty), bm))) {
    return al_nth(int64_t{1}, xa_trxu_bind_of(al_head(ty), bm));
  } else if (al_is_pair(ty)) {
    return al_cons(xa_trxu_subst1(al_head(ty), env, bm), xa_trxu_subst1(al_tail(ty), env, bm));
  } else {
    return ty;
  }
}

/// Indirection keeping `xa-trxu-subst` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trxu_subst1(auto ty, auto env, auto bm) {
  return xa_trxu_subst(ty, env, bm);
}

/// Binding entry of an associated type name, matched by lowercase base name.
[[nodiscard]] AlVal xa_trxu_bind_of(auto s, auto bm) {
  if (al_is_null(al_is_pair(bm))) {
    return nullptr;
  } else if (al_equal(xa_tr_base_name(al_string_downcase(al_head(al_head(bm)))), xa_tr_base_name(al_string_downcase(al_str(s))))) {
    return al_head(bm);
  } else {
    return xa_trxu_bind_of(s, al_tail(bm));
  }
}

/// A unit's trait and impl metadata records with each concrete impl record's method list extended by the default
/// methods it inherits (from a trait the unit declares or a sibling default published in `ifm`), so a sibling
/// seeding the impl dispatches those methods to helpers the unit publishes.
[[nodiscard]] AlVal xa_trxu_metas_inh(auto metas, auto forms, auto ifm, auto acc) {
  if (al_is_null(al_is_pair(metas))) {
    return al_reverse(acc);
  } else {
    return xa_trxu_metas_inh(
      al_tail(metas),
      forms,
      ifm,
      al_cons(xa_trxu_meta_inh(al_head(metas), forms, ifm), acc)
    );
  }
}

/// One record of `xa-trxu-metas-inh`.
[[nodiscard]] AlVal xa_trxu_meta_inh(auto m, auto forms, auto ifm) {
  const auto h = xa_mpat_hn(m);
  const auto conc = ((al_equal(h, "__xa_impl_meta") && al_equal(xa_list_len(m), int64_t{4})) ||
    (al_equal(h, "__xa_impl_meta2") && al_is_null(al_nth(int64_t{4}, m))));
  const auto ms = al_if(al_truthy(conc), [&]() { return al_nth(int64_t{3}, m); }, [&]() { return nullptr; });
  const auto dms = al_if(al_is_pair(ms), [&]() { return xa_trxu_defaulted_of(al_nth(int64_t{1}, m), forms, ifm); }, [&]() { return nullptr; });
  const auto pfx = al_if(al_is_null(dms), [&]() { return nullptr; }, [&]() { return xa_trxu_mangled_pfx(al_head(ms)); });
  if (al_is_null(pfx)) {
    return m;
  } else {
    const auto ms2 = xa_trxu_add_inh(dms, ms, pfx, ms);
    if (al_equal(xa_list_len(ms2), xa_list_len(ms))) {
      return m;
    } else {
      return al_cons(al_nth(int64_t{0}, m), al_cons(al_nth(int64_t{1}, m), al_cons(al_nth(int64_t{2}, m), al_cons(ms2, al_tail(al_tail(al_tail(al_tail(m))))))));
    }
  }
}

/// Default method base names of a trait: from the unit's own trait form, else from sibling default records.
[[nodiscard]] AlVal xa_trxu_defaulted_of(auto tlow, auto forms, auto ifm) {
  const auto tf = xa_trmp_find_trait_form(tlow, forms);
  if (al_truthy(tf)) {
    return xa_trxu_form_defaults(al_tail(al_tail(tf)), nullptr);
  } else {
    return xa_trxu_tdef_methods_of(tlow, ifm, nullptr);
  }
}

/// Base names of the default method entries of a trait body.
[[nodiscard]] AlVal xa_trxu_form_defaults(auto ms, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return acc;
  } else if (al_truthy(xa_tr_dmethod_p(al_head(ms)))) {
    return xa_trxu_form_defaults(
      al_tail(ms),
      al_cons(xa_tr_base_name(al_string_downcase(al_str(al_nth(int64_t{1}, al_head(ms))))), acc)
    );
  } else {
    return xa_trxu_form_defaults(al_tail(ms), acc);
  }
}

/// Mangled-name prefix `__xat_impl_<trait>_<comp>_` of an impl record, from one `("<m>" "<mangled>")` entry.
[[nodiscard]] AlVal xa_trxu_mangled_pfx(auto e) {
  const auto m = xa_tr_zenc(xa_tr_base_name(al_nth(int64_t{0}, e)));
  const auto mg = al_nth(int64_t{1}, e);
  if (al_is_str(mg) &&
    (al_len(mg) > al_len(m)) &&
    al_equal(al_sub(mg, (al_len(mg) - al_len(m)), al_len(mg)), m)) {
    return al_sub(mg, int64_t{0}, (al_len(mg) - al_len(m)));
  } else {
    return nullptr;
  }
}

/// Appends `("<m>" "<prefix><m>")` for each defaulted method the list does not name.
[[nodiscard]] AlVal xa_trxu_add_inh(auto dms, auto ms, auto pfx, auto acc) {
  if (al_is_null(dms)) {
    return acc;
  } else if (al_truthy(xa_trmp_ms_has_p(al_head(dms), ms))) {
    return xa_trxu_add_inh(al_tail(dms), ms, pfx, acc);
  } else {
    return xa_trxu_add_inh(
      al_tail(dms),
      ms,
      pfx,
      xa_append_fast(
        acc,
        al_list(al_list(al_head(dms), al_cat(pfx, xa_tr_zenc(al_head(dms)))))
      )
    );
  }
}

/// Identity context of a unit's generated functions, `(sigs . table)`: `table` maps the lowercase name of every
/// member of a self- or mutually recursive group of generated (`__xat_`) functions to its group identity; any other
/// generated function keeps its own identity (`xa-trmp-gid-of`).
[[nodiscard]] AlVal xa_trxu_gid_ctx(auto names, auto funs, auto sigs, auto objid) {
  const auto gen = xa_trxu_gen_list(names, funs, sigs, objid, nullptr);
  const auto gset = xa_trxu_gen_set(gen, nullptr);
  const auto rmap = xa_trxu_ref_map(gen, gset, nullptr);
  return al_cons(sigs, xa_trxu_group_loop(gen, rmap, nullptr, nullptr));
}

/// Generated identity of one function from an identity context.
[[nodiscard]] AlVal xa_trxu_gid(auto nm, auto hit, auto gctx, auto objid) {
  const auto h = xa_avl_get(al_string_downcase(nm), al_tail(gctx));
  if (al_is_null(h)) {
    return xa_trmp_gid_of(nm, hit, al_head(gctx), objid);
  } else {
    return al_tail(h);
  }
}

/// `((low name text sig-text body) ...)` of every generated function of a unit, its text normalized as
/// `xa-trmp-gid-of` normalizes it.
[[nodiscard]] AlVal xa_trxu_gen_list(auto names, auto funs, auto sigs, auto objid, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    const auto low = al_string_downcase(nm);
    const auto hit = al_if((al_string_find(low, "__xat_", int64_t{0}) >= int64_t{0}), [&]() { return xa_sb_get(nm, funs); }, [&]() { return nullptr; });
    return xa_trxu_gen_list(
      al_tail(names),
      funs,
      sigs,
      objid,
      [&]() -> AlVal {
        if (al_is_null(hit)) {
          return acc;
        } else {
          const auto sh = al_if(al_is_null(sigs), [&]() { return nullptr; }, [&]() { return xa_sb_get(nm, sigs); });
          const auto stx = al_if(al_is_null(sh), [&]() { return "-"; }, [&]() { return al_format_sexp(al_tail(sh)); });
          const auto body = xa_trmp_fn_body_rec(hit);
          return al_cons(al_list(
            low,
            nm,
            xa_trmp_unprefix(al_format_sexp(body), objid, int64_t{0}, ""),
            stx,
            body
          ), acc);
        }
      }()
    );
  }
}

/// Lowercase name set of a generated list.
[[nodiscard]] AlVal xa_trxu_gen_set(auto gen, auto acc) {
  if (al_is_null(gen)) {
    return acc;
  } else {
    return xa_trxu_gen_set(al_tail(gen), xa_avl_put(al_nth(int64_t{0}, al_head(gen)), true, acc));
  }
}

/// Maps each generated function to the sorted generated names its body mentions.
[[nodiscard]] AlVal xa_trxu_ref_map(auto gen, auto gset, auto acc) {
  if (al_is_null(gen)) {
    return acc;
  } else {
    const auto ms = xa_trxu_mentions(al_list(al_nth(int64_t{4}, al_head(gen))), gset, nullptr);
    return xa_trxu_ref_map(
      al_tail(gen),
      gset,
      xa_avl_put(al_nth(int64_t{0}, al_head(gen)), xa_avl_keys_stk(al_list(ms), nullptr), acc)
    );
  }
}

/// Explicit-stack walk collecting the lowercase symbol and string atoms of a form that name generated functions.
[[nodiscard]] AlVal xa_trxu_mentions(auto stk, auto gset, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    if (al_is_pair(x)) {
      return xa_trxu_mentions(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))), gset, acc);
    } else if ((al_is_sym(x) && (!al_is_null(x))) || al_is_str(x)) {
      const auto l = al_string_downcase(al_str(x));
      return xa_trxu_mentions(
        al_tail(stk),
        gset,
        al_if(al_truthy(xa_sb_has_p(l, gset)), [&]() { return xa_avl_put(l, true, acc); }, [&]() { return acc; })
      );
    } else {
      return xa_trxu_mentions(al_tail(stk), gset, acc);
    }
  }
}

/// Names reachable from a worklist through at least one reference edge, as an AVL set.
[[nodiscard]] AlVal xa_trxu_reach(auto work, auto rmap, auto seen) {
  if (al_is_null(work)) {
    return seen;
  } else {
    const auto h = xa_avl_get(al_head(work), rmap);
    return xa_trxu_reach(
      xa_trxu_push_new(
        al_if(al_is_null(h), [&]() { return nullptr; }, [&]() { return al_tail(h); }),
        seen,
        al_tail(work)
      ),
      rmap,
      xa_str_list_to_avl(
        al_if(al_is_null(h), [&]() { return nullptr; }, [&]() { return al_tail(h); }),
        seen
      )
    );
  }
}

/// Pushes the names of a list not yet in `seen` onto a worklist.
[[nodiscard]] AlVal xa_trxu_push_new(auto xs, auto seen, auto work) {
  if (al_is_null(xs)) {
    return work;
  } else if (al_truthy(xa_sb_has_p(al_head(xs), seen))) {
    return xa_trxu_push_new(al_tail(xs), seen, work);
  } else {
    return xa_trxu_push_new(al_tail(xs), seen, al_cons(al_head(xs), work));
  }
}

/// Assigns the group identity of every recursive generated function not yet assigned.
[[nodiscard]] AlVal xa_trxu_group_loop(auto gen, auto rmap, auto all, auto tbl) {
  if (al_is_null(gen)) {
    return tbl;
  } else if (al_truthy(xa_sb_has_p(al_nth(int64_t{0}, al_head(gen)), tbl))) {
    return xa_trxu_group_loop(al_tail(gen), rmap, all, tbl);
  } else {
    const auto v = al_nth(int64_t{0}, al_head(gen));
    const auto rv = xa_trxu_reach(al_list(v), rmap, nullptr);
    if (al_is_null(xa_sb_has_p(v, rv))) {
      return xa_trxu_group_loop(
        al_tail(gen),
        rmap,
        al_if(al_is_null(all), [&]() { return xa_trxu_all_gen(gen, nullptr); }, [&]() { return all; }),
        tbl
      );
    } else {
      const auto full = al_if(al_is_null(all), [&]() { return xa_trxu_all_gen(gen, nullptr); }, [&]() { return all; });
      const auto mem = xa_trxu_scc_members(xa_avl_keys_stk(al_list(rv), nullptr), v, rmap, full, nullptr);
      return xa_trxu_group_loop(al_tail(gen), rmap, full, xa_trxu_group_put(mem, tbl));
    }
  }
}

/// Index `low -> entry` of the generated list (built once, at the first function it is needed for).
[[nodiscard]] AlVal xa_trxu_all_gen(auto gen, auto acc) {
  if (al_is_null(gen)) {
    return acc;
  } else {
    return xa_trxu_all_gen(
      al_tail(gen),
      xa_avl_put(al_nth(int64_t{0}, al_head(gen)), al_head(gen), acc)
    );
  }
}

/// Entries of the strongly connected component of `v`: `v` and every name it reaches that reaches it back.
[[nodiscard]] AlVal xa_trxu_scc_members(auto ks, auto v, auto rmap, auto full, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_equal(al_head(ks), v) ||
    al_truthy(xa_sb_has_p(v, xa_trxu_reach(al_list(al_head(ks)), rmap, nullptr)))) {
    const auto h = xa_avl_get(al_head(ks), full);
    return xa_trxu_scc_members(
      al_tail(ks),
      v,
      rmap,
      full,
      al_if(al_is_null(h), [&]() { return acc; }, [&]() { return al_cons(al_tail(h), acc); })
    );
  } else {
    return xa_trxu_scc_members(al_tail(ks), v, rmap, full, acc);
  }
}

/// Gives every member of one group its identity: members ordered by canonical signature, then by body text with
/// member references made anonymous, then by name; member references replaced by their local index; the group
/// text hashed with the member's own index, so two units' groups fold member by member exactly when the whole
/// groups agree.
[[nodiscard]] AlVal xa_trxu_group_put(auto mem, auto tbl) {
  const auto ord = xa_trxu_order(mem);
  const auto txt = xa_trxu_group_text(ord, ord, int64_t{0}, "");
  return xa_trxu_group_assign(ord, txt, int64_t{0}, tbl);
}

/// Members sorted by `(signature, anonymized body, name)`. Each key renders a member's text once per group member,
/// which is quadratic in the group size; trait instances form small groups.
[[nodiscard]] AlVal xa_trxu_order(auto mem) {
  const auto km = xa_trxu_order_keys(mem, mem, nullptr);
  return xa_trmp_env_vals(xa_avl_keys_stk(al_list(km), nullptr), km, nullptr);
}

/// AVL map from each member's sort key to its entry.
[[nodiscard]] AlVal xa_trxu_order_keys(auto ms, auto all, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    const auto e = al_head(ms);
    return xa_trxu_order_keys(
      al_tail(ms),
      all,
      xa_avl_put(
        al_cat(al_nth(int64_t{3}, e), al_cat(" |b ", al_cat(xa_trxu_anon(al_nth(int64_t{2}, e), all, "#<grp>"), al_cat(" |n ", al_nth(int64_t{0}, e))))),
        e,
        acc
      )
    );
  }
}

/// A text with every whole-token occurrence of each member's name replaced by `rep`.
[[nodiscard]] AlVal xa_trxu_anon(auto s, auto ms, auto rep) {
  if (al_is_null(ms)) {
    return s;
  } else {
    return xa_trxu_anon(
      xa_trxu_replace(s, al_nth(int64_t{1}, al_head(ms)), rep, int64_t{0}, ""),
      al_tail(ms),
      rep
    );
  }
}

/// Replaces every whole-token occurrence of `pat` in `s` (delimited by start, end, space, quote or a paren).
[[nodiscard]] AlVal xa_trxu_replace(auto s, auto pat, auto rep, auto i, auto acc) {
  const auto j = (al_equal(al_len(pat), int64_t{0}) ? int64_t{-1} : al_string_find(s, pat, i));
  if (j < int64_t{0}) {
    return al_cat(acc, al_sub(s, i, al_len(s)));
  } else if (al_truthy(xa_trxu_delim_p(s, (j - int64_t{1}))) &&
    al_truthy(xa_trxu_delim_p(s, (j + al_len(pat))))) {
    return xa_trxu_replace(
      s,
      pat,
      rep,
      (j + al_len(pat)),
      al_cat(acc, al_cat(al_sub(s, i, j), rep))
    );
  } else {
    return xa_trxu_replace(
      s,
      pat,
      rep,
      (j + al_len(pat)),
      al_cat(acc, al_sub(s, i, (j + al_len(pat))))
    );
  }
}

/// Tests whether position `k` of `s` is outside it or a token delimiter.
[[nodiscard]] AlVal xa_trxu_delim_p(auto s, auto k) {
  return al_or(
    (k < int64_t{0}),
    [&]() -> AlVal {
      return al_or(
        (k >= al_len(s)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto c = al_at(s, k);
            return (al_equal(c, int64_t{32}) ||
              al_equal(c, int64_t{34}) ||
              al_equal(c, int64_t{40}) ||
              al_equal(c, int64_t{41}) ||
              al_equal(c, int64_t{10}) ||
              al_equal(c, int64_t{58}));
          }();
        }
      );
    }
  );
}

/// Canonical text of an ordered group: each member's name, signature and body with member references as local
/// indices. The names keep two groups whose bodies agree but whose members are different symbols (`{even, odd1}`
/// against `{even, odd2}`) apart; references outside the group stay spelled by name in the bodies.
[[nodiscard]] AlVal xa_trxu_group_text(auto ord, auto all, auto i, auto acc) {
  if (al_is_null(ord)) {
    return acc;
  } else {
    return xa_trxu_group_text(
      al_tail(ord),
      all,
      (i + int64_t{1}),
      al_cat(acc, al_cat(" |m ", al_cat(al_nth(int64_t{0}, al_head(ord)), al_cat(" |s ", al_cat(al_nth(int64_t{3}, al_head(ord)), al_cat(" |b ", xa_trxu_index_refs(al_nth(int64_t{2}, al_head(ord)), all, int64_t{0})))))))
    );
  }
}

/// A member text with each member name replaced by `#<grp:i>`, `i` its position in the order.
[[nodiscard]] AlVal xa_trxu_index_refs(auto s, auto all, auto i) {
  if (al_is_null(all)) {
    return s;
  } else {
    return xa_trxu_index_refs(
      xa_trxu_replace(
        s,
        al_nth(int64_t{1}, al_head(all)),
        al_cat("#<grp:", al_cat(al_str(i), ">")),
        int64_t{0},
        ""
      ),
      al_tail(all),
      (i + int64_t{1})
    );
  }
}

/// Records `low -> identity` for each ordered member.
[[nodiscard]] AlVal xa_trxu_group_assign(auto ord, auto txt, auto i, auto tbl) {
  if (al_is_null(ord)) {
    return tbl;
  } else {
    return xa_trxu_group_assign(
      al_tail(ord),
      txt,
      (i + int64_t{1}),
      xa_avl_put(
        al_nth(int64_t{0}, al_head(ord)),
        (int64_t{1} | xa_trmp_gen_ident(al_cat(txt, al_cat(" |self ", al_str(i))))),
        tbl
      )
    );
  }
}

/// Tests whether every string of a list is a valid published trait name.
[[nodiscard]] AlVal xa_trxu_tnames_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xa_trxu_tname_p(al_head(xs)))) {
    return xa_trxu_tnames_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Tests whether every impl variable of a slot occurs in the targets.
[[nodiscard]] AlVal xa_trxu_ivars_in_p(auto es, auto ts) {
  if (al_is_null(al_is_pair(es))) {
    return true;
  } else if (al_truthy(xa_sb_has_p(al_head(al_head(es)), xa_tgx_syms(al_list(ts), nullptr)))) {
    return xa_trxu_ivars_in_p(al_tail(es), ts);
  } else {
    return nullptr;
  }
}

/// The mangled component a target list stands for under the parameterized-impl naming contract: per position `zv`
/// for an impl variable, the z-encoded name of a named type, the z-encoded head of a constructor pattern, joined by
/// `__`; nil for any other shape. It mirrors `xa-trmp-patterns-comp` (and `xa-tr-zenc` of the constructor for a
/// single-parameter trait), and the linker's `xal-xu-targets-comp`.
[[nodiscard]] AlVal xa_trxu_targets_comp(auto ts, auto ivs, auto acc) {
  if (al_is_null(al_is_pair(ts))) {
    return acc;
  } else {
    const auto t0 = al_head(ts);
    const auto c = [&]() -> AlVal {
      if (al_is_sym(t0) &&
        (!al_is_null(t0)) &&
        al_truthy(xa_str_in_list_p(al_string_downcase(al_str(t0)), ivs))) {
        return "zv";
      } else if (al_is_sym(t0) && (!al_is_null(t0))) {
        return xa_tr_zenc(al_str(t0));
      } else if (al_is_pair(t0) && al_is_sym(al_head(t0)) && (!al_is_null(al_head(t0)))) {
        return xa_tr_zenc(al_str(al_head(t0)));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(c)) {
      return nullptr;
    } else {
      return xa_trxu_targets_comp(
        al_tail(ts),
        ivs,
        al_if(al_is_null(acc), [&]() { return c; }, [&]() { return al_cat(acc, al_cat("__", c)); })
      );
    }
  }
}

/// Tests whether a parameterized impl can be transported: its targets mangle to its own component under
/// `xa-trxu-targets-comp` (an exotic target such as a record type is refused instead).
[[nodiscard]] AlVal xa_trxu_pimpl_shape_ok_p(auto comp, auto targets, auto ivars) {
  return al_equal(xa_trxu_targets_comp(
    targets,
    xa_tr_low_list(xa_tr_binder_syms(ivars, nullptr), nullptr),
    nullptr
  ), comp);
}

/// Drops the Wave-T18E records of traits a module keeps private, exactly as `xa-xif-pub-trait-metas` drops their
/// trait and impl records (the linker ties every such record to a published trait or impl record), keeping every
/// Wave-T14 record.
[[nodiscard]] AlVal xa_trxu_pub_recs(auto recs, auto privmap, auto sig_types, auto acc) {
  if (al_is_null(privmap)) {
    return recs;
  } else if (al_is_null(al_is_pair(recs))) {
    return al_reverse(acc);
  } else if (al_is_null(xa_trxu_meta_p(al_head(recs)))) {
    return xa_trxu_pub_recs(al_tail(recs), privmap, sig_types, al_cons(al_head(recs), acc));
  } else {
    const auto nm = al_string_downcase(al_nth(int64_t{1}, al_head(recs)));
    return xa_trxu_pub_recs(
      al_tail(recs),
      privmap,
      sig_types,
      al_if((al_is_null(xa_mod_priv_hit(nm, privmap)) || al_truthy(xa_sb_has_p(nm, sig_types))), [&]() { return al_cons(al_head(recs), acc); }, [&]() { return acc; })
    );
  }
}

/// Rejects a link entry of an imported template that claims a module-qualified function public (`pub` = t) while
/// that module, as this unit sees its `__xa_mod_meta`, does not export it, or while this unit sees no such module:
/// a forged claim would let the instance link another module's private helper. A private entry is tied to the
/// record's own module by validation, and the linker checks the same claims against the publishing unit.
[[nodiscard]] AlVal xa_trxu_chk_pub_link(auto nm, auto pub, auto mods) {
  const auto m = xa_tr_name_mod(nm);
  if (al_is_null(pub) || al_is_null(m)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto hit = xa_avl_get(m, mods);
    return al_and(
      hit,
      [&]() -> AlVal {
        return xa_sb_has_p(al_tail(xa_split_mod_prefix(nm)), al_nth(int64_t{0}, al_tail(hit)));
      }
    );
  }())) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Module error: ", al_cat(nm, " is linked as a public function by a template of a separately compiled unit, but its module does not export it"))));
  }
}

/// Pass B call-result types of sibling functions (Wave-T20): each plain `xif-sig` stub, its aliases expanded and its
/// dyn types rewritten to this unit's nominals, is recorded as `xf:<name>`, a fallback `xa-tr-call-ty` reads only
/// when no local definition answers, so `(read-key (mk-mem) "k")` dispatches on a sibling's `(dyn Source)` result.
[[nodiscard]] AlVal xa_trxu_seed_sigs(auto items, auto ifm, auto ctx) {
  if (al_is_null(items)) {
    return ctx;
  } else {
    const auto it = al_head(items);
    return xa_trxu_seed_sigs(
      al_tail(items),
      ifm,
      [&]() -> AlVal {
        if (al_truthy(xa_xif_item_kind_p(it, "xif-sig")) &&
          al_is_str(al_nth(int64_t{1}, it)) &&
          al_is_pair(al_tail(al_tail(al_tail(it))))) {
          return xa_trxu_seed_sig(al_nth(int64_t{1}, it), al_nth(int64_t{3}, it), ifm, ctx);
        } else {
          return ctx;
        }
      }()
    );
  }
}

/// Records one sibling stub `(def hdr params -> ret ...)` under its interface name and its header name.
[[nodiscard]] AlVal xa_trxu_seed_sig(auto nm, auto stub0, auto ifm, auto ctx) {
  const auto stub1 = [&]() -> AlVal {
    if (al_is_null(ifm)) {
      return stub0;
    } else {
      const auto ex = xa_expand_type_aliases_if(al_list(stub0), ifm);
      if (al_is_pair(ex)) {
        return al_head(ex);
      } else {
        return stub0;
      }
    }
  }();
  const auto specs = xa_trdyn_collect(al_list(stub1), nullptr, al_sym("all"));
  const auto ctx0 = al_if(al_is_null(specs), [&]() { return ctx; }, [&]() { return xa_trdyn_note_noms(xa_trdyn_collect(al_list(stub1), nullptr, ctx), ctx); });
  const auto stub = al_if(al_is_null(specs), [&]() { return stub1; }, [&]() { return xa_trdyn_rw(stub1, ctx0); });
  const auto hdr = al_if((al_is_pair(stub) && al_is_pair(al_tail(stub))), [&]() { return al_nth(int64_t{1}, stub); }, [&]() { return nullptr; });
  const auto sig = al_if((al_is_pair(hdr) && al_is_null(xa_trxu_plain_hdr_p(al_tail(hdr)))), [&]() { return nullptr; }, [&]() { return xa_trxu_stub_sig(stub, hdr); });
  if (al_is_null(sig)) {
    return ctx0;
  } else {
    const auto c1 = xa_avl_put(al_cat("xf:", al_string_downcase(nm)), sig, ctx0);
    const auto hn = xa_def_hdr_name(hdr);
    if (al_is_sym(hn) && (!al_is_null(hn))) {
      return xa_avl_put(al_cat("xf:", al_string_downcase(al_str(hn))), sig, c1);
    } else {
      return c1;
    }
  }
}

/// `(params ret-or-nil tpset ret)` of a stub with a declared return, the `f:` record shape; nil otherwise.
[[nodiscard]] AlVal xa_trxu_stub_sig(auto stub, auto hdr) {
  const auto sig = al_if(al_is_pair(al_tail(al_tail(stub))), [&]() { return xa_split_defun_sig(al_tail(al_tail(al_tail(stub)))); }, [&]() { return nullptr; });
  const auto tpset = al_if(al_is_pair(hdr), [&]() { return xa_str_list_to_avl(xa_fev_sym_names(al_tail(hdr), nullptr), nullptr); }, [&]() { return nullptr; });
  const auto ret = al_if((al_truthy(sig) && al_truthy(al_nth(int64_t{0}, sig))), [&]() { return al_nth(int64_t{1}, sig); }, [&]() { return nullptr; });
  if (al_is_null(ret)) {
    return nullptr;
  } else {
    return al_list(
      al_nth(int64_t{2}, stub),
      al_if(al_truthy(xa_tr_ty_open_p(ret, tpset)), [&]() { return nullptr; }, [&]() { return ret; }),
      tpset,
      ret
    );
  }
}

/// True when a generic stub header lists only type and effect parameter names (no constraint, no keyword).
[[nodiscard]] AlVal xa_trxu_plain_hdr_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    (!(al_equal(al_at_c<0>(al_str(al_head(xs))), int64_t{58})))) {
    return xa_trxu_plain_hdr_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// `xa-tr-call-ty` fallback for a name no local definition, constructor or accessor answers: a sibling function's
/// recorded result (instantiated at the call's argument types when generic), else the builtin's type.
[[nodiscard]] AlVal xa_trxu_xf_ty(auto hn0, auto hn, auto tys, auto ctx) {
  const auto xf = xa_avl_get(al_cat("xf:", hn0), ctx);
  if (al_is_null(xf)) {
    return xa_tr_builtin_ty(hn, tys);
  } else if (al_is_null(al_nth(int64_t{2}, al_tail(xf)))) {
    return al_nth(int64_t{1}, al_tail(xf));
  } else {
    return xa_tr_inst_ret(
      al_nth(int64_t{3}, al_tail(xf)),
      al_nth(int64_t{0}, al_tail(xf)),
      tys,
      al_nth(int64_t{2}, al_tail(xf))
    );
  }
}

