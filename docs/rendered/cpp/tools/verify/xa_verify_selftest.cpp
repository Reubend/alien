// [Alien pure view (cpp) | 41 fns, 0 structs | 13 effectful]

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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] XanRespair xan_st_all_rejected_with(XanStrlist srcs, std::string token, int64_t idx);
[[nodiscard]] AlVal xan_st_t11_good_core(auto eqtr, auto ordtr, auto ordim, auto modtr, auto ptr, auto pim);
[[nodiscard]] AlVal xan_st_t11_good_containers(auto eqtr, auto ptr, auto pim);
[[nodiscard]] AlVal xan_st_t11_bad_core(auto eqtr, auto ordtr, auto modtr, auto ptr, auto pim, auto deepty);
[[nodiscard]] AlVal xan_st_t11_bad_redteam(auto ptr, auto pim);

/// Round-6 soundness & regression suite: intra-clause `(or ...)` V-05 bypass rejection, exact impure op names
/// (`Node` ADT variant), n-ary subtraction, `(pair A B)` cons, bidirectional `if` ADT inference, empty `case` keys,
/// `cond`/`case` list fallthrough, and multi-field nested `(or ...)` ADT exhaustiveness.
// effects: (!io !try)
[[nodiscard]] AlVal xan_st_r6_soundness_and_regressions() {
  const auto ok_src = al_cat("(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n", "(def tree-leaf-p ((t0 (Tree i64))) -> i64 (ensures (or (= result 0) (= result 1))) (match t0 ((Leaf _) 1) ((Node _ _) 0)))\n", "(type IntOp (fn (i64) i64))\n", "(type BinOp (fn (i64 i64) i64))\n", "(def keep-pair-fn ((f IntOp) (g BinOp)) -> (pair IntOp BinOp) (cons f g))\n", "(def cond-list ((x i64)) -> (list i64) (ensures (>= (len result) 0)) (cond ((> x 0) (list x))))\n", "(def case-list ((x i64)) -> (list i64) (ensures (>= (len result) 0)) (case x (1 (list x)) (() (list 9))))\n", "(data (OptR6 a) (NoneR6) (SomeR6 (v a)))\n", "(def phantom-let ((x i64)) -> (OptR6 i64) (let ((o (if (> x 0) (NoneR6) (SomeR6 x)))) o))\n", "(data ColR6 (RedR6) (GreenR6) (BlueR6))\n", "(data WrapR6 (WrR6 (c ColR6) (n i64)))\n", "(def wrap-score ((w WrapR6)) -> i64 (ensures (and (>= result 0) (<= result 2)))\n", "  (match w ((WrR6 (or RedR6 GreenR6) n) :when (> n 0) 2) ((WrR6 (or RedR6 GreenR6) _) 1) ((WrR6 BlueR6 _) 0)))\n", "(def sub3 ((a i64) (b i64) (c i64)) -> i64\n", "  (requires (and (>= a 0) (<= a 100) (>= b 0) (<= b 100) (>= c 0) (<= c 100)))\n", "  (ensures (= result (- (- a b) c))) (- a b c))\n");
  const auto ok_r = xan_verify_source(ok_src);
  const auto bad_srcs = al_list(
    "(data ColE (RedE) (BlueE)) (data (QuadE a) (MkQE (c a) (d ColE) (u i64) (v i64))) (def evil ((q (QuadE ColE))) -> i64 (ensures (= result 1)) (match q ((MkQE c _ _ _) (match (MkQE c (RedE) 1 0) ((or (MkQE RedE RedE x _) (MkQE BlueE RedE x _) (MkQE _ _ _ x)) x)))))",
    "(data ColE (RedE) (BlueE)) (data (TrioE a) (MkTE (c a) (u i64) (v i64))) (def evil2 ((tr (TrioE ColE))) -> i64 (ensures (= result 1)) (match tr ((MkTE c _ _) (match (MkTE c 1 0) ((or (MkTE RedE x _) (MkTE BlueE x _) (MkTE _ _ x)) x)))))",
    "(data ColE (RedE) (BlueE)) (data (BoxE a) (MkBE (c a))) (def evil3 ((b (BoxE ColE))) -> i64 (ensures (= result 1)) (match b ((or (MkBE RedE) (MkBE BlueE) _) 1)))",
    "(data ColE (RedE) (BlueE)) (data (BoxE a) (MkBE (c a))) (def evil4 ((b (BoxE ColE))) -> i64 (ensures (= result 1)) (match b ((MkBE (or RedE BlueE _)) 1)))",
    "(data ColR6 (RedR6) (GreenR6) (BlueR6)) (data WrapR6 (WrR6 (c ColR6) (n i64))) (def bad-wrap ((w WrapR6)) -> i64 (match w ((WrR6 (or RedR6 GreenR6) _) 1)))"
  );
  const auto bad_r = xan_st_all_rejected(bad_srcs, int64_t{0});
  const auto ok = al_and(al_head(ok_r), [&]() -> AlVal { return al_head(bad_r); });
  return xan_st_report(
    "r6-soundness-and-regressions",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        const auto v = al_tail(ok_r);
        return al_cat("defuns=", al_str(al_at_c<0>(v)), " specs=", al_str(al_at_c<1>(v)), " ", xan_st_rej_count(bad_r, bad_srcs));
      } else if (al_is_null(al_head(ok_r))) {
        return al_cat("positive suite failed: ", al_str(al_tail(ok_r)));
      } else {
        return al_tail(bad_r);
      }
    }()
  );
}

/// Verify typed let/let*/par-let bindings (plain, !unique, with-arena, aliased, and module-qualified) and reject invalid let types.
// effects: (!io !try)
[[nodiscard]] AlVal xan_st_typed_lets() {
  const auto ok_src = al_cat("(type Pos i64)\n", "(def (typed-id a) ((x a)) -> a (let (((y a) x)) y))\n", "(def typed-let-any () -> i64 (let (((unused any) (typed-id 1))) 0))\n", "(module tm\n", "  (export wrap-id Box)\n", "  (struct Box (v i64))\n", "  (def wrap-id ((n i64 (>= n 0))) -> (i64 (>= result 0))\n", "    (let (((a i64) n)) a)))\n", "(module tm2\n", "  (import tm)\n", "  (export gid gid-imp)\n", "  (struct a (x i64))\n", "  (def (gid a) ((v a)) -> a\n", "    (let (((y a) v)) y))\n", "  (def (gid-imp Box) ((v Box)) -> Box\n", "    (if t (let* (((y Box) v)) y) v)))\n", "(import tm)\n", "(import tm2)\n", "(def typed-let-mod-gen ((n i64)) -> (i64 (= result n))\n", "  (gid-imp (gid n)))\n", "(def typed-let-i64 ((n i64 (and (>= n 0) (<= n 1000)))) -> (i64 (>= result 1))\n", "  (let (((a Pos) (+ n 1)))\n", "    (let* (((b i64) (+ a 1)))\n", "      (par-let (((c i64) a) ((d i64) b))\n", "        (+ (wrap-id c) (- d b))))))\n", "(def arena-typed-let ((n i64 (and (>= n 1) (<= n 1024)))) -> (i64 (= result n))\n", "  (with-arena\n", "    (let* (((v0 !i64-vec) (i64-vec-make n 0))\n", "           ((v1 !i64-vec) (i64-vec-set v0 0 42)))\n", "      (i64-vec-len v1))))\n");
  const auto ok_r = xan_verify_source(ok_src);
  const auto bad_srcs = al_list(
    "(def f () (let (((x i64) \"bad\")) 0))",
    "(def f () -> i64 (let (((x i64) \"bad\")) 0))",
    "(def f () -> i64 (let* (((x i64) 1) ((x str) x)) 0))",
    "(def f () -> i64 (par-let (((x i64) 1) ((y str) 2)) x))",
    "(def f ((n i64)) -> i64 (let (((x NoSuchType) n)) x))",
    "(def f ((v (vec i64))) -> i64 (let (((x (!vec !vec)) v)) 0))",
    "(def f ((n i64)) -> i64 (let (((x i64 extra) n)) x))"
  );
  const auto bad_r = xan_st_all_rejected(bad_srcs, int64_t{0});
  const auto ok = al_and(al_head(ok_r), [&]() -> AlVal { return al_head(bad_r); });
  return xan_st_report(
    "typed-let-bindings",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_cat("typed let/let*/par-let/!unique/with-arena proved, invalid let types and RHS mismatches rejected=", al_str(al_tail(bad_r)), "/", al_str(xan_proper_list_len(bad_srcs)));
      } else if (al_is_null(al_head(ok_r))) {
        return al_cat("valid typed-let suite failed: ", al_str(al_tail(ok_r)));
      } else {
        return al_tail(bad_r);
      }
    }()
  );
}

/// Verify Wave-8 verifier bug fixes: unguarded def (values ...), bare lambda params, unannotated lambda returns,
/// effectful typed-let auditing, T7 --equiv-orig (values/tuple/fn/!e), and (? T) cond/and/or narrowing.
// effects: (!io !try)
[[nodiscard]] AlVal xan_st_w8_bug_fixes() {
  const auto ok_src = al_cat("(def good-1v ((x i64)) -> (values i64) (requires (< x 100)) (values (+ x 1)))\n", "(def good-mv ((x i64)) -> (values i64 str) (values x \"ok\"))\n", "(def good-lam-mv ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) 0)))\n", "(def mk-typed () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (if (> x 1152921504606846975) (/ 1 0) (fx+ x 0))))\n", "(def mk-valid-unann () -> (fn (i64) i64) (lambda ((x i64)) (fx+ x 0)))\n", "(def eff-shadow () -> i64 !io (let (((lambda (fn (i64) i64)) (lambda ((z i64)) -> i64 z))) (lambda 2)))\n", "(def f-cond-opt ((x i64)) -> (? i64) (cond ((> x 0) x)))\n", "(def f-and-val ((x (? i64))) -> bool (and (not (null x)) (> x 0)))\n", "(def f-or-val ((x (? i64))) -> bool (or (null x) (> x 0)))\n", "(def f-or-cond ((x (? i64))) -> i64 (if (or (null x) (> x 0)) 1 0))\n", "(def f-or-else ((x (? i64)) (y (? i64))) -> i64 (if (or (null x) (null y)) 0 (if (and (< x 100) (< y 100) (> x -100) (> y -100)) (+ x y) 0)))\n");
  const auto ok_r = xan_verify_source(ok_src);
  const auto bad_srcs = al_list(
    "(def prove-false-1v ((v (vec i64))) -> (values i64) (ensures (<= result 1152921504606846975)) (values (vec-get-or v 0 0)))",
    "(def rec-mv ((n i64) (v (vec i64))) -> (values i64 i64) (requires (>= n 0)) (decreases n) (if (= n 0) (values (vec-get-or v 0 0) 0) (rec-mv (- n 1) v)))",
    "(def bad-def-mv ((v (vec i64))) -> (values i64 str) (values (vec-get-or v 0 0) \"ok\"))",
    "(def mk-bad () -> (fn (i64) i64) (lambda (x) -> i64 (if (> x 1152921504606846975) (/ 1 0) (fx+ x 0))))",
    "(def mk-bad-fx () -> (fn (i64) i64) (lambda (x) -> i64 (fx+ x 0)))",
    "(def mk-bad-tup () -> (fn ((tuple i64 str)) i64) (lambda (tp) -> i64 (if (= (vec-len tp) 2) 0 (/ 1 0))))",
    "(def mk-bad-ret ((v (vec i64))) -> (fn () i64) (lambda () (vec-get-or v 0 0)))",
    "(def mk-bad-ret-mv ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () (values (vec-get-or v 0 0) 0)))",
    "(def eff-bad () -> i64 !io (let (((x i64) (lambda ((v !vec)) -> !vec v))) 0))",
    "(def eff-bad-star () -> i64 !io (let* (((x i64) 1) ((y i64) (lambda ((v !vec)) -> i64 0))) 0))",
    "(def bad-opt-bool ((b (? bool))) -> bool (and (not (null b)) (equal b t)))",
    "(def bad-shadow-null ((x (? i64))) -> bool (let ((null (lambda ((z (? i64))) -> bool nil))) (and (not (null x)) (> x 0))))",
    "(def bad-or-bool ((b (? bool))) -> bool (or (null b) (equal b t)))"
  );
  const auto bad_r = xan_st_all_rejected(bad_srcs, int64_t{0});
  const auto eq_good = al_list(
    al_cons("(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 0) \"ok\"))\n(def f-tup ((n i64)) -> (tuple i64 str) (vec (fx+ n 0) \"ok\"))", "(def f-val ((n i64)) -> (values i64 str) (values n \"ok\"))\n(def f-tup ((n i64)) -> (tuple i64 str) (vec n \"ok\"))"),
    al_cons("(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 0)))", "(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 n))"),
    al_cons("(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))", "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e n)")
  );
  const auto eq_bad = al_list(
    al_cons("(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 0) \"ok\"))", "(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 1) \"ok\"))"),
    al_cons("(def f-tup ((n i64)) -> (tuple i64 str) (vec (fx+ n 0) \"ok\"))", "(def f-tup ((n i64)) -> (tuple i64 str) (vec n \"bad\"))"),
    al_cons("(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 0)))", "(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 1)))"),
    al_cons("(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))", "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 1))"),
    al_cons("(def (eff-imp !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (funcall g (fx+ n 0)))", "(def (eff-imp !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (funcall g n))"),
    al_cons("(type Foo i64)\n(def (f !e) ((n i64)) -> (fn (i64) i64) !e (lambda ((x Foo)) -> i64 0))", "(type Foo any)\n(def (f !e) ((n i64)) -> (fn (i64) i64) !e (lambda ((x Foo)) -> i64 (if (> x 1152921504606846975) (/ 1 0) 0)))")
  );
  const auto eq_fail = xan_st_equiv_suite_fail(
    eq_good,
    eq_bad,
    "eq",
    "an invalid T7 equivalence was unexpectedly accepted",
    int64_t{1}
  );
  const auto ok = al_and(
    al_head(ok_r),
    [&]() -> AlVal {
      return al_and(al_head(bad_r), [&]() -> AlVal { return al_is_null(eq_fail); });
    }
  );
  return xan_st_report(
    "w8-bug-fixes",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_cat("positive=ok ", xan_st_rej_count(bad_r, bad_srcs), xan_st_equiv_counts(eq_good, eq_bad));
      } else if (al_is_null(al_head(ok_r))) {
        return al_cat("positive suite failed: ", al_str(al_tail(ok_r)));
      } else if (al_is_null(al_head(bad_r))) {
        return al_tail(bad_r);
      } else {
        return eq_fail;
      }
    }()
  );
}

/// Self-test table chunk 1/2 of xan-st-t9a-unions-pid-rest ok-src (source lines).
// local
[[nodiscard]] AlVal xan_st_t9a_unions_pid_rest_ok_src_1() {
  return al_cat("(type IntPid (pid i64))\n", "(type (BoxPid m) (pid m))\n", "(struct Worker (w (pid i64)) (id i64))\n", "(data Target (TNone) (TWorker (wp (pid i64))))\n", "(def pid-id ((p (pid i64))) -> IntPid p)\n", "(def pid-opt ((p (? (pid i64)))) -> (? (pid i64)) (if (null p) nil p))\n", "(def pid-union-msg ((p (pid (or i64 str)))) -> (pid (or str i64)) p)\n", "(def pid-list-msg ((p (pid (list i64)))) -> (pid (list i64)) p)\n", "(def (pid-poly m) ((p (pid m))) -> (BoxPid m) p)\n", "(def pid-let-bind ((p (pid i64))) -> (pid i64)\n", "  (let (((q (pid i64)) p))\n", "    (bind ((r (pid i64)) (n i64)) (values q 1) r)))\n", "(def pid-lam () -> (fn ((pid i64)) (pid i64))\n", "  (lambda ((p (pid i64))) -> (pid i64) p))\n", "(def pid-struct ((p (pid i64))) -> i64\n", "  (ensures (= result 7))\n", "  (let ((wk (make-worker p 7))) (worker-id wk)))\n", "(def pid-data ((tgt Target)) -> i64\n", "  (match tgt (TNone 0) ((TWorker p) 1)))\n", "(def pid-narrow ((x (or (pid i64) i64))) -> i64\n", "  (if (pidp x) 1 (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def pid-opt-narrow ((x (? (pid i64)))) -> i64\n", "  (if (pidp x) 1 (if (null x) 0 (/ 1 0))))\n", "(type Atom (or i64 str sym))\n", "(type (Either a b) (or a b))\n", "(type (Maybe a) (or a nil))\n", "(type FlatU (or i64 (or str sym)))\n", "(type CollI (or i64 i64))\n", "(type CollInt (or i64 fixnum))\n", "(struct Cell (v (or i64 str)))\n", "(data UBox (UVal (v (or i64 str))))\n", "(def u-from-int ((n i64)) -> (or i64 str) n)\n", "(def u-from-str ((s str)) -> (or i64 str) s)\n", "(def u-reorder ((x (or i64 str))) -> (or str i64) x)\n", "(def u-flat ((x FlatU)) -> Atom x)\n", "(def u-widen ((x (or i64 str))) -> Atom x)\n", "(def u-collapse-i ((x CollI) (y CollInt)) -> i64\n", "  (requires (and (>= x 0) (< x 100) (>= y 0) (< y 100)))\n", "  (ensures (= result (+ x y)))\n", "  (+ x y))\n", "(def u-maybe-opt ((x (Maybe i64))) -> (? i64) x)\n", "(def u-opt-maybe ((x (? i64))) -> (or nil i64) x)\n", "(def u-opt-union ((x (or (? i64) str))) -> (? (or i64 str)) x)\n", "(def u-nil-union ((x (or i64 str nil))) -> (or (? i64) str) x)\n", "(def u-let-bind ((x (or i64 str))) -> (or i64 str)\n", "  (let (((y (or i64 str)) x))\n", "    (bind ((z (or i64 str)) (k i64)) (values y 1) z)))\n", "(def u-lam () -> (fn ((or i64 str)) i64)\n", "  (lambda ((x (or i64 str))) -> i64 (if (stringp x) (len x) 0)))\n", "(def u-struct-data ((x (or i64 str))) -> i64\n", "  (let ((c (make-cell x)) (b (UVal x)))\n", "    (match b ((UVal v) 1))))\n", "(def n-if-num ((x (or i64 str))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (numberp x)\n", "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)\n", "    (len x)))\n", "(def n-if-str ((x (or i64 str))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (stringp x)\n", "    (len x)\n", "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-if-not ((x (or i64 str))) -> i64\n", "  (if (not (numberp x)) (len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-if-sym ((x (or i64 sym))) -> i64\n", "  (if (symbolp x)\n", "    (if (eq x 'ok) 1 2)\n", "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-cond-tri ((x Atom)) -> i64\n", "  (ensures (>= result 0))\n", "  (cond\n", "    ((numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0))\n", "    ((stringp x) (len x))\n", "    ((symbolp x) (if (eq x 'a) 1 2))\n", "    (t (/ 1 0))))\n", "(def n-and-chain ((x Atom)) -> bool\n", "  (and (not (stringp x)) (not (symbolp x)) (> x 0)))\n", "(def n-or-demorgan ((x Atom)) -> bool\n", "  (or (stringp x) (symbolp x) (> x 0)))\n", "(def n-or-not ((x (or i64 str))) -> bool\n", "  (or (not (numberp x)) (> x 0)))\n", "(def n-opt-union-null ((x (or i64 str nil))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (null x)\n", "    0\n", "    (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x))))\n", "(def n-opt-union-direct ((x (or i64 str nil))) -> i64\n", "  (ensures (>= result 0))\n", "  (cond\n", "    ((numberp x) 1)\n", "    ((stringp x) (len x))\n", "    ((null x) 0)\n", "    (t (/ 1 0))))\n", "(def n-pair-int ((x (or (pair i64 str) i64))) -> i64\n", "  (if (pairp x) 1 (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-list-str ((x (or (list i64) str))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (pairp x) (len x) (if (stringp x) (len x) (len x))))\n", "(def n-vec-int ((x (or (vec i64) i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (vecp x) (vec-len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-i64vec-int ((x (or i64-vec i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (i64-vecp x) (i64-vec-len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-req-narrow ((x (or i64 str))) -> i64\n", "  (requires (and (numberp x) (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 1)))\n");
}

/// Self-test table chunk 2/2 of xan-st-t9a-unions-pid-rest ok-src (source lines).
// local
[[nodiscard]] AlVal xan_st_t9a_unions_pid_rest_ok_src_2() {
  return al_cat("  (+ x 1))\n", "(def n-either ((x (Either i64 str))) -> i64\n", "  (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x)))\n", "(type IntList (list i64))\n", "(def rest-typed ((tag str) &rest (xs (list i64))) -> i64 !io (print tag) 0)\n", "(def rest-only (&rest (xs (list str))) -> i64 !io 0)\n", "(def rest-alias ((a i64) &rest (xs IntList)) -> i64 !io a)\n", "(def rest-bare-list (&rest (xs list)) -> i64 !io 0)\n", "(def rest-untyped (a &rest xs) !io a)\n", "(def rest-lam-eff () -> i64 !io\n", "  (let ((f (lambda ((a i64) &rest (xs (list str))) -> i64 a))) 0))\n", "(def rest-syn-or (&rest (xs (or (list i64) (list fixnum)))) -> i64 !io 0)\n", "(def (pid-eff-or !e) ((p (pid (or (fn (i64) i64 !e) i64)))) -> (pid (or (fn (i64) i64 !e) i64)) !e p)\n", "(def (list-eff-or !e) ((xs (list (or (fn (i64) i64 !e) i64)))) -> (list (or (fn (i64) i64 !e) i64)) xs)\n", "(module t9am\n", "  (export Msg MsgPid MBox handle-msg log-msgs box-or pid-ref-or)\n", "  (type Msg (or i64 str))\n", "  (type MsgPid (pid Msg))\n", "  (struct (MBox a) (v a))\n", "  (def m-ok () -> bool t)\n", "  (def box-or ((msg (MBox (or Msg str)))) -> (MBox (or Msg str)) msg)\n", "  (def pid-ref-or ((p pid)) -> (pid (or (m-ok) (= 1 1))) p)\n", "  (def handle-msg ((m Msg)) -> i64\n", "    (ensures (>= result 0))\n", "    (if (stringp m) (len m) (if (and (>= m 0) (< m 100)) (+ m 1) 0)))\n", "  (def log-msgs ((p MsgPid) &rest (ms (list Msg))) -> i64 !io 0))\n", "(import t9am :as m9)\n", "(def use-m9 ((m m9/Msg) (p m9/MsgPid)) -> i64\n", "  (ensures (>= result 0))\n", "  (m9/handle-msg m))\n");
}

/// Assemble the ok-src table of xan-st-t9a-unions-pid-rest from its ordered chunks.
// local
[[nodiscard]] AlVal xan_st_t9a_unions_pid_rest_ok_src() {
  return al_cat(xan_st_t9a_unions_pid_rest_ok_src_1(), xan_st_t9a_unions_pid_rest_ok_src_2());
}

/// Self-test table: the bad-srcs binding of xan-st-t9a-unions-pid-rest.
// local
[[nodiscard]] AlVal xan_st_t9a_unions_pid_rest_bad_srcs() {
  return al_list(
    "(def bad ((p (pid))) -> i64 0)",
    "(def bad ((p (pid i64 str))) -> i64 0)",
    "(def bad ((p (pid !vec))) -> i64 0)",
    "(def bad ((p (pid (!vec i64)))) -> i64 0)",
    "(type UV (!vec i64)) (def bad ((p (pid UV))) -> i64 0)",
    "(def bad ((p (pid nil))) -> i64 0)",
    "(def bad ((p (pid (values i64 str)))) -> i64 0)",
    "(def bad ((p (pid i64))) -> (pid str) p)",
    "(def bad ((p (pid i64))) -> i64 (send p 1))",
    "(def bad () -> i64 (recv))",
    "(def bad () -> i64 (recv-timeout 10))",
    "(def bad () -> (pid i64) (self))",
    "(def bad () -> (pid i64) (make-pid 1 2))",
    "(def bad ((p (pid i64))) -> i64 (monitor p))",
    "(def bad () -> i64 (spawn (lambda () 0) nil))",
    "(def bad () -> i64 (recv-match (x x)))",
    "(def bad ((x (or))) -> i64 0)",
    "(def bad ((x (or i64))) -> i64 0)",
    "(def bad ((x (or nil))) -> i64 0)",
    "(def bad ((x (or nil nil))) -> i64 0)",
    "(def bad ((x (or i64 !vec))) -> i64 0)",
    "(def bad ((x (or i64 (!vec i64)))) -> i64 0)",
    "(type UV (!vec i64)) (def bad ((x (or i64 UV))) -> i64 0)",
    "(type UV (!vec i64)) (def bad ((x (or UV UV))) -> i64 0)",
    "(type or i64)",
    "(def bad ((x (or i64 any))) -> (or i64 any) x)",
    "(def bad ((x (or i64 any))) -> i64 (if (numberp x) (fx+ x 0) 0))",
    "(def bad ((x (or i64 (values i64 str)))) -> i64 0)",
    "(def bad () -> (or i64 str) (+ 1152921504606846975 1))",
    "(def bad () -> (or i64 str) nil)",
    "(def bad ((x (or i64 str))) -> i64 (+ x 1))",
    "(def bad ((x (or i64 str))) -> i64 (len x))",
    "(def bad ((x (or i64 str))) -> bool (< x 10))",
    "(def bad ((x (or i64 str))) -> i64 x)",
    "(def bad ((x (or i64 str))) -> bool (if x t nil))",
    "(def bad ((x (or i64 str))) -> bool (equal x 1))",
    "(def bad ((x (or i64 str))) -> i64 (if (numberp x) (len x) 0))",
    "(def bad ((x (or i64 str))) -> i64 (if (stringp x) 0 (len x)))",
    "(def bad ((x (or i64 str sym))) -> i64 (if (stringp x) (len x) (+ x 1)))",
    "(def bad ((x (or (vec i64) (pvec i64)))) -> i64 (if (vecp x) (vec-len x) 0))",
    "(def bad ((x (or (list i64) str))) -> i64 (if (pairp x) 0 (len x)))",
    "(def bad ((x (or bool i64))) -> bool (and (not (numberp x)) (equal x t)))",
    "(def bad ((x (or bool i64))) -> i64 (if (numberp x) (fx+ x 0) 0))",
    "(def bad ((v (vec (or i64 str)))) -> i64 (requires (> (len v) 0)) (let ((x (vec-ref v 0))) (if (symbolp x) (/ 1 0) 0)))",
    "(def bad ((x (or i64 str))) -> bool (let ((numberp (lambda ((z (or i64 str))) -> bool t))) (and (numberp x) (> x 0))))",
    "(def bad ((a i64)) -> i64 (let ((x (= a 0))) (if (symbolp x) (/ 1 0) 0)))",
    "(def bad () -> i64 (if (symbolp t) (/ 1 0) 0))",
    "(def bad () -> bool (ensures (not (symbolp result))) t)",
    "(def bad ((a i64)) -> i64 (bind ((x (or bool i64)) (y i64)) (values (= a 0) 1) (if (symbolp x) (/ 1 0) 0)))",
    "(def bad ((x (or i64 str))) -> i64 (let ((r (or (numberp x) (len x)))) (if (symbolp r) (/ 1 0) 0)))",
    "(def bad ((m (map str (or i64 str)))) -> i64 (let ((v (map-get-or m \"k\" (+ 1152921504606846975 1)))) 0))",
    "(def __xa_recv_mbox_raw () -> i64 0)",
    "(def bad ((a i64) &rest (xs (list i64))) -> i64 a)",
    "(def bad (a &rest xs) a)",
    "(def bad () -> i64 (let ((f (lambda ((a i64) &rest (xs (list i64))) -> i64 a))) 0))",
    "(def bad (a &rest) !io a)",
    "(def bad (a &rest xs ys) !io a)",
    "(def bad (&rest &rest) !io 0)",
    "(def bad ((a i64) &rest (a (list i64))) -> i64 !io a)",
    "(def bad (&rest (xs i64)) -> i64 !io 0)",
    "(def bad (&rest (xs (vec i64))) -> i64 !io 0)",
    "(def bad (&rest (xs (? (list i64)))) -> i64 !io 0)",
    "(def bad (&rest (xs (list !vec))) -> i64 !io 0)",
    "(type UV (!vec i64)) (def bad (&rest (xs (list UV))) -> i64 !io 0)",
    "(def bad () -> i64 !io (let ((f (lambda (&rest (xs i64)) -> i64 0))) 0))",
    "(def bad () -> i64 (let ((&rest 1)) 0))",
    "(def bad () -> i64 (let (((&rest i64) 1)) 0))",
    "(def bad () -> i64 (let* ((&rest 1)) 0))",
    "(def bad () -> i64 (par-let (((&rest i64) 1)) 0))",
    "(module mrest (def bad () -> i64 (let ((&rest 1)) 0)))"
  );
}

/// Test 18: Wave-T9A (pid M), (or T1 T2 ...) unions + flow-sensitive narrowing, and &rest (xs (list T)) validation.
// effects: (!io !try)
[[nodiscard]] AlVal xan_st_t9a_unions_pid_rest() {
  const auto ok_src = xan_st_t9a_unions_pid_rest_ok_src();
  const auto ok_r = xan_verify_source(ok_src);
  const auto bad_srcs = xan_st_t9a_unions_pid_rest_bad_srcs();
  const auto bad_r = xan_st_all_rejected(bad_srcs, int64_t{0});
  const auto eq_good = al_list(
    al_cons("(def f ((x (or i64 (or str sym)))) -> (or i64 str sym) x)", "(def f ((x (or i64 str sym))) -> (or (or i64 str) sym) x)"),
    al_cons("(def f ((x (or i64 nil))) -> (or nil i64) (if (null x) nil x))", "(def f ((x (? i64))) -> (? i64) (if (null x) nil x))"),
    al_cons("(def f ((x (or i64 i64))) -> i64 (requires (and (>= x 0) (< x 100))) (+ x 0))", "(def f ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) x)"),
    al_cons("(def f ((x (or i64 str))) -> i64 (if (numberp x) (fx+ x 0) (len x)))", "(def f ((x (or i64 str))) -> i64 (if (stringp x) (len x) x))"),
    al_cons("(def f ((x (or i64 fixnum))) -> i64 x)", "(def f ((x i64)) -> i64 x)")
  );
  const auto eq_bad = al_list(
    al_cons("(def f ((x (or i64 str))) -> (or i64 str) x)", "(def f ((x (or i64 sym))) -> (or i64 sym) x)"),
    al_cons("(def f ((x (or i64 str))) -> i64 (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 0) 0) (len x)))", "(def f ((x (or i64 str))) -> i64 (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x)))"),
    al_cons("(def f ((p (pid i64))) -> (pid i64) p)", "(def f ((p (pid str))) -> (pid str) p)"),
    al_cons("(def f ((xs (list i64))) -> i64 !io 0)", "(def f (&rest (xs (list i64))) -> i64 !io 0)"),
    al_cons("(def f ((a i64)) -> i64 (if (symbolp (= a 0)) 1 0))", "(def f ((a i64)) -> i64 0)")
  );
  const auto eq_fail = xan_st_equiv_suite_fail(
    eq_good,
    eq_bad,
    "eq",
    "an invalid T9A equivalence was unexpectedly accepted",
    int64_t{1}
  );
  const auto ok = al_and(
    al_head(ok_r),
    [&]() -> AlVal {
      return al_and(al_head(bad_r), [&]() -> AlVal { return al_is_null(eq_fail); });
    }
  );
  return xan_st_report(
    "t9a-unions-pid-rest",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_cat("positive=ok ", xan_st_rej_count(bad_r, bad_srcs), xan_st_equiv_counts(eq_good, eq_bad));
      } else if (al_is_null(al_head(ok_r))) {
        return al_cat("positive suite failed: ", al_str(al_tail(ok_r)));
      } else if (al_is_null(al_head(bad_r))) {
        return al_tail(bad_r);
      } else {
        return eq_fail;
      }
    }()
  );
}

/// Self-test table: the ok-src binding of xan-st-t9b-eff-data-and-len-vecs.
// local
[[nodiscard]] AlVal xan_st_t9b_eff_data_and_len_vecs_ok_src() {
  return al_cat("(type (Handler !e) (fn (i64) i64 !e))\n", "(type Vec4 (i64-vec 4))\n", "(struct (Router !e) (handler (fn (i64) i64 !e)) (tag i64))\n", "(struct (Slot a !e) (h (fn (a) a !e)) (n i64))\n", "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n", "(def (r-tag !e) ((r (Router !e))) -> i64 (ensures (= result (Router-tag r))) (Router-tag r))\n", "(def r-tag-io ((r (Router !io))) -> i64 (Router-tag r))\n", "(def r-tag-pure ((r (Router ()))) -> i64 (Router-tag r))\n", "(def (r-mk !e) ((h (Handler !e))) -> (Router !e) (make-Router h 7))\n", "(def (p-mk !e) () -> (Pipe i64 !e) (PNone))\n", "(def h-io ((h (Handler !io))) -> i64 1)\n", "(def (read-slot-n !e) ((p (Slot i64 !e))) -> i64 (Slot-n p))\n", "(def (pipe-tag !e) ((p (Pipe i64 !e))) -> i64\n", "  (ensures (>= result 0))\n", "  (match p ((PNone) 0) ((PStep f) 1)))\n", "(def len-i64 ((v (i64-vec 4))) -> i64 (ensures (= result 4)) (i64-vec-len v))\n", "(def get-u8 ((v (u8-vec 4))) -> i64\n", "  (ensures (and (>= result 0) (<= result 255)))\n", "  (u8-vec-ref v 3))\n", "(def sum-i32 ((v (i32-vec 2))) -> i64 (+ (i32-vec-ref v 0) (i32-vec-ref v 1)))\n", "(def third ((v (vec i64 3))) -> i64 (vec-ref v 2))\n", "(def uniq-len ((v (!i64-vec 8))) -> i64 (ensures (= result 8)) (i64-vec-len v))\n", "(def uniq-vec ((v (!vec i64 3))) -> i64 (ensures (= result 3)) (vec-len v))\n", "(def zero-len ((v (i64-vec 0))) -> i64 (ensures (= result 0)) (i64-vec-len v))\n", "(def big-ok ((v (u8-vec 1048576))) -> i64 (ensures (= result 1048576)) (u8-vec-len v))\n", "(def alias-len ((v Vec4)) -> i64 (ensures (= result 4)) (i64-vec-len v))\n", "(def eff-len ((v (i64-vec 4))) -> i64 !io (i64-vec-len v))\n", "(def mk4 () -> (i64-vec 4) (i64-vec-make 4 0))\n", "(def chain () -> i64 (ensures (= result 4)) (len-i64 (mk4)))\n", "(module t9bm\n", "  (export Gate Gate-tag gate-sum)\n", "  (struct (Gate !e) (h (fn (i64) i64 !e)) (tag i64))\n", "  (def gate-sum ((v (u8-vec 2))) -> i64\n", "    (ensures (>= result 0))\n", "    (+ (u8-vec-ref v 0) (u8-vec-ref v 1))))\n", "(import t9bm :as g9)\n", "(def use-g9 ((v (u8-vec 2))) -> i64 (ensures (>= result 0)) (g9/gate-sum v))\n", "(def use-gate ((r (g9/Gate !io))) -> i64 (g9/Gate-tag r))\n", "(struct (Two !a !b) (f (fn (i64) i64 !a)) (g (fn (i64) i64 !b)))\n", "(def (two-same !a !b) ((x (Two !a !b))) -> (fn (i64) i64 !a) (Two-f x))\n", "(def two-mk-io ((h (fn (i64) i64 !io))) -> (Router !io) (make-Router h 1))\n", "(def two-pure ((r (Router ()))) -> (fn (i64) i64) (Router-handler r))\n", "(type (WrapEff !e) (fn (i64) i64 (!io !e)))\n", "(type (WrapEff2 !e) (Handler (!io !e)))\n", "(def wrap-eff-pure ((h (WrapEff !pure))) -> (fn (i64) i64 !io) h)\n", "(def wrap-eff-empty ((h (WrapEff ()))) -> (fn (i64) i64 !io) h)\n", "(def wrap-eff-list ((h (WrapEff (!fs !net)))) -> (fn (i64) i64 (!io !fs !net)) h)\n", "(def wrap-eff2-pure ((h (WrapEff2 !pure))) -> (fn (i64) i64 !io) h)\n");
}

/// Self-test table: the bad-srcs binding of xan-st-t9b-eff-data-and-len-vecs.
// local
[[nodiscard]] AlVal xan_st_t9b_eff_data_and_len_vecs_bad_srcs() {
  return al_list(
    "(struct (S !io) (x i64))",
    "(struct (S !dyn) (x i64))",
    "(data (D !io) (Mk (x i64)))",
    "(type (Tz !io) (fn (i64) i64 !io))",
    "(struct (S !vec) (x i64))",
    "(struct (S !i64-vec) (x i64))",
    "(struct (S !pure) (x i64))",
    "(struct (S !e !e) (x i64))",
    "(struct (S !) (x i64))",
    "(struct (S !e2) (h (fn (i64) i64 !e)))",
    "(data (D !e2) (Mk (f (fn (i64) i64 !e))))",
    "(type (Tz !e2) (fn (i64) i64 !e))",
    "(struct (Router !e) (tag i64)) (def bad ((r (Router i64))) -> i64 (Router-tag r))",
    "(struct (Router !e) (tag i64)) (def bad ((r (Router !vec))) -> i64 (Router-tag r))",
    "(struct (Router !e) (tag i64)) (def bad ((r Router)) -> i64 (Router-tag r))",
    "(struct (Router !e) (tag i64)) (def bad ((r (Router !e !io))) -> i64 7)",
    "(struct (Router !e) (tag i64)) (def bad ((r (Router !e))) -> i64 7)",
    "(struct (Router a) (tag a)) (def bad ((r (Router !io))) -> i64 7)",
    "(struct (S !e) (x i64)) (def bad ((s (S i64))) -> i64 (S-x s))",
    "(type (Handler !e) (fn (i64) i64 !e)) (def bad ((h (Handler i64))) -> i64 7)",
    al_cat("(struct (Two !a !b) (f (fn (i64) i64 !a)) (g (fn (i64) i64 !b)))", " (def (p !a !b) ((x (Two !b !a))) -> (fn (i64) i64 !a) (Two-f x))"),
    al_cat("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))", " (def (f !e) ((r (Router !io))) -> (fn (i64) i64 !e) (Router-h r))"),
    al_cat("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))", " (def bad ((r (Router !io))) -> (fn (i64) i64) (Router-h r))"),
    al_cat("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))", " (def bad ((h (fn (i64) i64 !io))) -> (Router ()) (make-Router h 1))"),
    al_cat("(struct (Router !e) (h (fn (i64) i64 !e)))", " (def (c !e) ((s (Router !e)) (x i64)) -> i64 (funcall (Router-h s) x))"),
    al_cat("(struct (Router !e) (tag i64)) (def p ((r (Router ()))) -> i64 (Router-tag r))", " (def q ((r (Router !io))) -> i64 (p r))"),
    "(def bad ((v (i64-vec -1))) -> i64 0)",
    "(def bad ((v (i64-vec 1048577))) -> i64 0)",
    "(def bad ((v (i64-vec x))) -> i64 0)",
    "(def bad ((v (i64-vec))) -> i64 0)",
    "(def bad ((v (i64-vec 4 4))) -> i64 0)",
    "(def bad ((v (vec i64 -3))) -> i64 0)",
    "(def bad ((v (vec i64 4 4))) -> i64 0)",
    "(def bad ((v (!vec i64 -1))) -> i64 0)",
    "(def bad ((v (!i64-vec -1))) -> i64 0)",
    "(def bad ((v (u8-vec \"4\"))) -> i64 0)",
    "(def bad ((v (pvec i64 3))) -> i64 0)",
    "(def bad ((v (map i64 str 2))) -> i64 0)",
    "(struct S (v (i64-vec -2)))",
    "(def bad ((v (list (i64-vec -1)))) -> i64 0)",
    "(type Vec4 (i64-vec 4)) (def bad ((v (Vec4 3))) -> i64 0)",
    "(struct Holder (v (i64-vec 4)) (k i64))",
    "(data Dv (Mk (v (u8-vec 4))))",
    "(def bad () -> i64 (let (((w (u8-vec 4)) (u8-vec-make 1 0))) 7))",
    "(def bad () -> i64 (let ((g (lambda ((v (i64-vec 4))) -> i64 0))) 0))",
    "(def bad () -> i64 (let ((g (lambda ((v i64)) -> (i64-vec 4) (i64-vec-make 4 0)))) 0))",
    "(def bad ((v (list (i64-vec 4)))) -> i64 0)",
    "(def bad ((v (vec (i64-vec 2) 3))) -> i64 0)",
    "(def bad ((p (pair (i64-vec 4) i64))) -> i64 0)",
    "(def bad ((v (? (i64-vec 4)))) -> i64 0)",
    "(def bad ((v (or (i64-vec 4) str))) -> i64 0)",
    "(def bad (&rest (xs (list (i64-vec 4)))) -> i64 !io 0)",
    "(def bad () -> (values (i64-vec 4) i64) (values (i64-vec-make 4 0) 1))",
    "(type Vec4 (i64-vec 4)) (struct Holder (v Vec4))",
    "(def bad ((v (u8-vec 4))) -> i64 (u8-vec-ref v 4))",
    "(def bad ((v (i32-vec 2))) -> i64 (i32-vec-ref v 2))",
    "(def bad ((v (vec i64 3))) -> i64 (vec-ref v 3))",
    "(def bad ((v (u8-vec 4))) -> i64 (ensures (= result 5)) (u8-vec-len v))",
    "(def bad () -> (i64-vec 4) (i64-vec-make 5 0))",
    "(def g3 ((v (u8-vec 4))) -> i64 (u8-vec-ref v 3)) (def bad ((w u8-vec)) -> i64 (g3 w))",
    "(def g3 ((v (u8-vec 4))) -> i64 (u8-vec-ref v 3)) (def bad ((w (u8-vec 3))) -> i64 (g3 w))",
    "(def bad-f64 ((v (f64-vec 8))) -> (f64-vec 4) v)",
    "(def bad-f32 ((v (f32-vec 8))) -> (f32-vec 4) v)",
    "(def bad ((v (f64-vec 4))) -> (f64-vec 4) v)",
    "(def bad ((v (f32-vec 2))) -> (f32-vec 2) v)",
    "(def bad ((v (f64-vec 4))) -> i64 7)",
    "(def bad ((v (!f64-vec 4))) -> i64 7)",
    "(def bad ((v (!f32-vec 4))) -> i64 7)",
    "(def bad ((v f64-vec)) -> (f64-vec 4) v)",
    "(def bad ((v f32-vec)) -> (f32-vec 4) v)",
    "(type Cells (f64-vec 4)) (def bad ((v Cells)) -> i64 7)",
    "(struct Lanes (v (f64-vec 4)))",
    "(def bad ((v (list (f64-vec 4)))) -> i64 0)",
    "(def bad ((v (f32-vec 4))) -> i64 (ensures (= result 4)) (f32-vec-len v))",
    "(def bad ((v (f64-vec 4))) -> f64 (f64-vec-ref v 0))"
  );
}

/// Test 19: Wave-T9B effect-parameterized struct/data/type headers and length-indexed vectors, proving bounds
/// obligations discharge from the injected length invariant alone and that every unmodelled form fails closed.
// effects: (!io !try)
[[nodiscard]] AlVal xan_st_t9b_eff_data_and_len_vecs() {
  const auto ok_src = xan_st_t9b_eff_data_and_len_vecs_ok_src();
  const auto ok_r = xan_verify_source(ok_src);
  const auto bad_srcs = xan_st_t9b_eff_data_and_len_vecs_bad_srcs();
  const auto bad_r = xan_st_all_rejected(bad_srcs, int64_t{0});
  const auto eq_good = al_list(
    al_cons("(def f ((v (i64-vec 4))) -> i64 (+ (i64-vec-len v) 0))", "(def f ((v (i64-vec 4))) -> i64 4)"),
    al_cons(al_cat("(struct (Router !e) (tag i64))", " (def (f !e) ((r (Router !e)) (x i64)) -> i64", " (requires (and (>= x 0) (< x 100))) (+ x 0))"), al_cat("(struct (Router !e) (tag i64))", " (def (f !e) ((r (Router !e)) (x i64)) -> i64", " (requires (and (>= x 0) (< x 100))) x)")),
    al_cons("(def f ((v (vec i64 3))) -> i64 (vec-len v))", "(def f ((v (vec i64 3))) -> i64 3)")
  );
  const auto eq_bad = al_list(
    al_cons("(def f ((v (i64-vec 4))) -> i64 (i64-vec-len v))", "(def f ((v (i64-vec 4))) -> i64 5)"),
    al_cons("(def f ((v (i64-vec 4))) -> i64 (i64-vec-len v))", "(def f ((v (i64-vec 5))) -> i64 (i64-vec-len v))"),
    al_cons("(def f ((v (u8-vec 4))) -> i64 (u8-vec-ref v 3))", "(def f ((v (u8-vec 4))) -> i64 (u8-vec-ref v 2))"),
    al_cons(al_cat("(struct (Router !e) (tag i64))", " (def f ((r (Router !io)) (x i64)) -> i64", " (requires (and (>= x 0) (< x 100))) x)"), al_cat("(struct (Router !e) (tag i64))", " (def f ((r (Router ())) (x i64)) -> i64", " (requires (and (>= x 0) (< x 100))) x)"))
  );
  const auto eq_fail = xan_st_equiv_suite_fail(
    eq_good,
    eq_bad,
    "eq",
    "an invalid T9B equivalence was unexpectedly accepted",
    int64_t{1}
  );
  const auto ok = al_and(
    al_head(ok_r),
    [&]() -> AlVal {
      return al_and(al_head(bad_r), [&]() -> AlVal { return al_is_null(eq_fail); });
    }
  );
  return xan_st_report(
    "t9b-eff-data-and-len-vecs",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_cat("positive=ok ", xan_st_rej_count(bad_r, bad_srcs), xan_st_equiv_counts(eq_good, eq_bad));
      } else if (al_is_null(al_head(ok_r))) {
        return al_cat("positive suite failed: ", al_str(al_tail(ok_r)));
      } else if (al_is_null(al_head(bad_r))) {
        return al_tail(bad_r);
      } else {
        return eq_fail;
      }
    }()
  );
}

/// Self-test table: the ok-src binding of xan-st-t9c-traits-constrained-generics.
// local
[[nodiscard]] AlVal xan_st_t9c_traits_constrained_generics_ok_src(auto ord, auto ord_impl) {
  return al_cat(ord, "(trait (Show b) (shw ((x b)) -> i64 (ensures (>= result 0))))\n", "(trait (Tag c) (tg ((x c)) -> i64))\n", ord_impl, "(impl (Show i64) (def shw ((x i64)) -> i64 (ensures (>= result 1)) 1))\n", "(impl (Show str) (def shw ((x str)) -> i64 2))\n", "(impl (Tag bool) (def tg ((x bool)) -> i64 (if x 1 0)))\n", "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a\n", "  (ensures (and (>= result x) (>= result y)))\n", "  (if (>= (cmp x y) 0) x y))\n", "(def (tagged (b Show)) ((v b)) -> i64 (ensures (>= result 0)) (shw v))\n", "(def (flag (c Tag)) ((v c)) -> i64\n", "  (ensures (>= result 0))\n", "  (let ((r (tg v))) (if (>= r 0) r 0)))\n", "(def max-i64 ((p i64) (q i64)) -> i64\n", "  (ensures (and (>= result p) (>= result q))) (max-of p q 0))\n", "(def max-i64-str ((p i64) (q i64)) -> i64 (ensures (>= result q)) (max-of p q \"k\"))\n", "(def tag-both ((n i64) (s str)) -> i64 (ensures (>= result 0)) (+ (tagged n) (tagged s)))\n", "(def flag-bool ((b bool)) -> i64 (ensures (>= result 0)) (flag b))\n", "(def cmp-direct ((p i64) (q i64)) -> i64\n", "  (ensures (or (not (>= result 0)) (>= p q))) (cmp p q))\n", "(def let-recv ((p i64)) -> i64 (ensures (>= result 1)) (let (((u i64) p)) (shw u)))\n", "(def sum-recv ((p i64)) -> i64 (requires (and (>= p 0) (< p 100)))\n", "  (ensures (>= result 1)) (shw (+ p 1)))\n", "(def nested ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (shw (max-of p q 7)))\n", "(def threaded ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (->> p (max-of q 7) (shw)))\n", "(def (ord-show (a Ord Show)) ((x a) (y a)) -> i64\n", "  (ensures (>= result 1))\n", "  (if (>= (cmp x y) 0) (shw x) (shw y)))\n", "(def use-ord-show ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (ord-show p q))\n", "(def ens-result-trait ((p i64)) -> i64\n", "  (requires (and (>= p 0) (< p 100)))\n", "  (ensures (>= (cmp result p) 0))\n", "  (+ p 1))\n", "(def ref-param-trait ((p i64 (> p 0))) -> i64 (ensures (>= result 1)) (shw p))\n", "(def parlet-rebind-trait ((x i64)) -> i64 (ensures (= result 2)) (par-let ((x \"k\")) (shw x)))\n");
}

/// Self-test table: the str-src binding of xan-st-t9c-traits-constrained-generics.
// local
[[nodiscard]] AlVal xan_st_t9c_traits_constrained_generics_str_src(auto ordb, auto ordb_impl) {
  return al_cat("(struct Score (tag str) (pts i64))\n", "(struct Seg (tag str) (lo Score))\n", "(data Lvl (Low) (High (n i64)))\n", ordb, ordb_impl, "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64\n", "  (cond ((fx< (Score-pts x) (Score-pts y)) -1) ((fx> (Score-pts x) (Score-pts y)) 1) (t 0))))\n", "(impl (Ord Seg) (def cmp ((x Seg) (y Seg)) -> i64 (cmp (Seg-lo x) (Seg-lo y))))\n", "(def- lvl-rank ((l Lvl)) -> i64 (match l ((Low) 0) ((High n) 1)))\n", "(impl (Ord Lvl) (def cmp ((x Lvl) (y Lvl)) -> i64 (cmp (lvl-rank x) (lvl-rank y))))\n", "(def ctor-recv ((s str) (p i64)) -> i64\n", "  (ensures (and (>= result -1) (<= result 1))) (cmp (make-Score s p) (make-Score s p)))\n", "(def (bigger (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))\n", "(def top-score ((p Score) (q Score)) -> Score (bigger p q))\n", "(def top-lvl ((p Lvl) (q Lvl)) -> Lvl (bigger p q))\n", "(def (vhead (a Ord)) ((v (vec a 4))) -> i64\n", "  (ensures (and (>= result -1) (<= result 1))) (cmp (vec-ref v 0) (vec-ref v 1)))\n", "(def vhead-score ((v (vec Score 4))) -> i64\n", "  (ensures (and (>= result -1) (<= result 1))) (vhead v))\n");
}

/// Self-test table chunk 1/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items).
// local
[[nodiscard]] AlVal xan_st_t9c_traits_constrained_generics_bad_srcs_1(auto ord, auto ord_impl, auto ordb, auto ord_plain, auto sh_plain) {
  return al_list(
    al_cat("(struct Bad (tag str) (v f64)) ", ord, "(impl (Ord Bad) (def cmp ((x Bad) (y Bad)) -> i64 0))"),
    al_cat(ord, "(impl (Ord Nope) (def cmp ((x Nope) (y Nope)) -> i64 0))"),
    al_cat("(struct Box (tag str) (v (list i64))) ", ord, "(impl (Ord Box) (def cmp ((x Box) (y Box)) -> i64 0))"),
    al_cat("(struct (G a) (tag str) (v a)) ", ord, "(impl (Ord G) (def cmp ((x G) (y G)) -> i64 0))"),
    al_cat("(data Bad (A) (B (v f64))) ", ord, "(impl (Ord Bad) (def cmp ((x Bad) (y Bad)) -> i64 0))"),
    al_cat("(struct A (tag str) (v B)) (struct B (tag str) (v f64)) ", ord, "(impl (Ord A) (def cmp ((x A) (y A)) -> i64 0))"),
    al_cat("(struct Score (tag str) (pts i64)) ", ordb, "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64 5))"),
    al_cat("(struct Score (tag str) (pts i64)) ", ordb, "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64 0))", " (def h ((xs (list Score))) -> i64 (cmp xs xs))"),
    al_cat(ord, ord_impl, "(trait (Sh b) (shw ((x b)) -> i64))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (b Sh)) ((xs (list b))) -> i64 (cmp (car xs) (car xs)))", " (def top ((v (list i64))) -> i64 (g v))"),
    al_cat(ord, ord_impl, "(trait (Sh b) (shw ((x b)) -> i64))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (inner (b Sh)) ((ys (list b))) -> i64 (if (null ys) 0 (shw (car ys))))", " (def (outer (a Ord)) ((xs (list a))) -> i64 (inner xs))", " (def top ((v (list i64))) -> i64 (outer v))"),
    al_cat("(struct A (tag str) (v i64)) (trait (Tag x) (tag ((p x)) -> i64))", " (impl (Tag i64) (def tag ((p i64)) -> i64 1))", " (impl (Tag A) (def tag ((p A)) -> i64 2))", " (def (foo a) ((x a)) -> i64 (ensures (= result 2)) (tag x))", " (def top () -> i64 (ensures (= result 2)) (foo 42))"),
    al_cat(ord_plain, sh_plain, " (def (id a) ((x a)) -> a x)", " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0)) (cmp (id x) (id x)))", " (def top () -> i64 (bad 5))"),
    al_cat(ord_plain, sh_plain, " (def (ord-vec (a Ord)) ((v (vec a 2))) -> i64 0)", " (def (bad (b Sh)) ((v (vec b 2))) -> (vec b 2) (ensures (= (ord-vec result) 0)) v)", " (def top ((v (vec i64 2))) -> (vec i64 2) (bad v))"),
    al_cat(ord_plain, sh_plain, " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0))", "   (bind ((y b) (z b)) (if t (values x x) (values x x)) (cmp y z)))", " (def top () -> i64 (bad 5))"),
    al_cat(ord_plain, sh_plain, " (def (bad (a Ord) (b Sh)) ((x a) (y b)) -> i64 (ensures (= result 0)) (cmp x y))", " (def top () -> i64 (bad 1 2))"),
    al_cat("(trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1))", " (def top () -> i64 (ensures (= result 1)) (let (((y any) 42)) (tg y)))"),
    al_cat("(trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1))", " (impl (Tag str) (def tg ((x str)) -> i64 2))", " (def (g (a Tag)) ((x (vec a 2)) (y (vec a 2))) -> i64 (tg (vec-ref y 0)))", " (def top ((x (vec i64 2)) (y (vec str 2))) -> i64 (ensures (= result 1)) (g x y))"),
    al_cat("(struct S1 (tag str) (v i64)) (struct S2 (tag str) (v i64))", " (struct S3 (tag str) (v i64)) (struct S4 (tag str) (v i64))", " (trait (Tag a) (tg ((x a)) -> i64))", " (impl (Tag i64) (def tg ((x i64)) -> i64 1))", " (impl (Tag S1) (def tg ((x S1)) -> i64 1)) (impl (Tag S2) (def tg ((x S2)) -> i64 1))", " (impl (Tag S3) (def tg ((x S3)) -> i64 1)) (impl (Tag S4) (def tg ((x S4)) -> i64 1))", " (def (big (p Tag) (q Tag) (r Tag)) ((a p) (b q) (c r)) -> i64 (tg a))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64", " (requires (and (>= x 0) (< x 100))) (ensures (>= result 0))))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (if (fx< x y) 0 1)))", " (def h ((v (vec i64 4))) -> i64 (ensures (>= result 0)) (cmp (vec-ref v 0) 1))"),
    al_cat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
    al_cat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64", " (cond ((< x y) 1) ((> x y) -1) (t 0))))"),
    al_cat(ord, ord_impl, "(impl (Ord bool) (def cmp ((x bool) (y bool)) -> i64 0))"),
    "(trait Ord (cmp ((x a) (y a)) -> i64))",
    "(trait (Ord a b) (cmp ((x a) (y a)) -> i64))",
    "(trait (Ord a))",
    "(trait (i64 a) (cmp ((x a) (y a)) -> i64))",
    "(trait (Ord i64) (cmp ((x i64) (y i64)) -> i64))",
    "(trait (Ord !e) (cmp ((x !e) (y !e)) -> i64))",
    "(trait (Ord a) (cmp ((x a) (y a)) i64))",
    "(trait (Ord a) (cmp ((x a) (y f64)) -> i64))",
    "(trait (Ord a) (cmp ((x a) (y a)) -> f64))",
    "(trait (Ord a) (cmp ((x i64) (y a)) -> i64))",
    "(trait (Ord a) (cmp () -> i64))",
    "(trait (Ord a) (cmp ((x a) (x a)) -> i64))",
    "(trait (Ord a) (cmp ((x a) (y a)) -> i64 0))",
    "(trait (Ord a) (cmp ((x a) (y a)) -> i64 !io))",
    "(trait (Ord a) (cmp ((x a) (y a)) -> i64) (cmp ((x a)) -> i64))",
    "(trait (P a) (len ((x a)) -> i64)) (impl (P str) (def len ((x str)) -> i64 0))",
    "(trait (P a) (+ ((x a) (y a)) -> i64)) (impl (P i64) (def + ((x i64) (y i64)) -> i64 0))",
    "(trait (P a) (>= ((x a) (y a)) -> bool)) (impl (P i64) (def >= ((x i64) (y i64)) -> bool t))",
    "(trait (P a) (if ((x a)) -> i64)) (impl (P i64) (def if ((x i64)) -> i64 0))",
    "(trait (P a) (and ((x a)) -> i64)) (impl (P i64) (def and ((x i64)) -> i64 0))",
    "(trait (P a) (ensures ((x a)) -> i64)) (impl (P i64) (def ensures ((x i64)) -> i64 0))",
    "(trait (P a) (decreases ((x a)) -> i64)) (impl (P i64) (def decreases ((x i64)) -> i64 0))",
    "(trait (P a) (case ((x a)) -> i64)) (impl (P i64) (def case ((x i64)) -> i64 0))",
    "(trait (P a) (result ((x a)) -> i64)) (impl (P i64) (def result ((x i64)) -> i64 0))"
  );
}

/// Self-test table chunk 2/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items).
// local
[[nodiscard]] AlVal xan_st_t9c_traits_constrained_generics_bad_srcs_2(auto ord, auto ord_impl, [[maybe_unused]] auto ordb, [[maybe_unused]] auto ord_plain, [[maybe_unused]] auto sh_plain) {
  return al_list(
    al_cat("(trait (P a) (quasiquote ((x a)) -> i64))", " (impl (P i64) (def quasiquote ((x i64)) -> i64 0))", " (def h ((n i64)) -> i64 (ensures (= result 0)) `5)"),
    "(trait (P a) (assert ((x a)) -> i64)) (impl (P i64) (def assert ((x i64)) -> i64 0))",
    "(trait (P a) (when ((x a)) -> i64)) (impl (P i64) (def when ((x i64)) -> i64 0))",
    "(trait (P a) (unless ((x a)) -> i64)) (impl (P i64) (def unless ((x i64)) -> i64 0))",
    "(trait (P a) (defmacro ((x a)) -> i64)) (impl (P i64) (def defmacro ((x i64)) -> i64 0))",
    "(trait (P a) (unquote ((x a)) -> i64)) (impl (P i64) (def unquote ((x i64)) -> i64 0))",
    "(trait (P a) (setq ((x a)) -> i64)) (impl (P i64) (def setq ((x i64)) -> i64 0))",
    al_cat("(extern-c c-strlen \"strlen\" ((p i64)) -> i64)", " (trait (P a) (c-strlen ((x a)) -> i64))", " (impl (P i64) (def c-strlen ((x i64)) -> i64 0))", " (def h ((n i64)) -> i64 (ensures (= result 0)) (c-strlen n))"),
    al_cat("(module a (export f) (def f ((x i64)) -> i64 (requires (> x 0)) (ensures (> result 0)) x))", " (import a) (trait (Q b) (f ((x b)) -> i64)) (impl (Q i64) (def f ((x i64)) -> i64 0))", " (def g ((n i64)) -> i64 (ensures (= result 0)) (f -5))"),
    al_cat("(type Alias9 i64) (trait (Q b) (Alias9 ((x b)) -> i64))", " (impl (Q i64) (def Alias9 ((x i64)) -> i64 0))"),
    al_cat("(struct P ((v i64))) (trait (Q a) (make-P ((x a)) -> i64))", " (impl (Q i64) (def make-P ((x i64)) -> i64 0))", " (def f ((n i64)) -> i64 (ensures (= result 0)) (make-P n))"),
    al_cat("(data Opt (Some (v i64)) None) (trait (Q a) (none-p ((x a)) -> bool))", " (impl (Q i64) (def none-p ((x i64)) -> bool t))", " (def f ((n i64)) -> bool (ensures result) (none-p n))"),
    al_cat("(data shape (circ r)) (trait (P zz) (ff ((x zz)) -> i64))", " (impl (P i64) (def ff ((x i64)) -> i64 0)) (def h ((n i64)) -> i64 (ff n))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Shw b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Shw str) (def shw ((x str)) -> i64 0))", " (def (gen (a Ord) (b Shw)) ((p a) (q b)) -> i64 (let ((q p) (r q)) (cmp r r)))", " (def top ((n i64) (s str)) -> i64 (gen n s))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord str) (def cmp ((x str) (y str)) -> i64 0))", " (def (len (a Ord)) ((x a)) -> i64 (ensures (= result 0)) 0)", " (def f ((s str)) -> i64 (ensures (= result 0)) (len s))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def (not (a Ord)) ((x a)) -> i64 0) (def f ((p i64)) -> i64 (not p))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64))", " (trait (Cmp2 b) (cmp ((x b) (y b)) -> i64))"),
    al_cat(ord, ord),
    "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))",
    al_cat(ord, "(impl (Ord f64) (def cmp ((x f64) (y f64)) -> i64 0))"),
    al_cat(ord, "(impl (Ord (vec i64)) (def cmp ((x i64) (y i64)) -> i64 0))"),
    al_cat(ord, "(impl Ord (def cmp ((x i64) (y i64)) -> i64 0))"),
    al_cat(ord, "(impl (Ord i64))"),
    al_cat(ord, ord_impl, ord_impl),
    al_cat(ord, "(impl (Ord i64) (def cmp ((x i64)) -> i64 0))"),
    al_cat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> bool t))"),
    al_cat(ord, "(impl (Ord i64) (def cmp ((p i64) (q i64)) -> i64 0))"),
    al_cat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 !io 0))"),
    al_cat(ord, "(impl (Ord i64) (def- cmp ((x i64) (y i64)) -> i64 0))"),
    al_cat(ord, "(impl (Ord i64) (struct S (v i64)))"),
    al_cat(ord, "(impl (Ord i64) (def zzz ((x i64)) -> i64 0))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqv ((x a) (y a)) -> bool))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
    al_cat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0)))", " (def cmp ((x i64) (y i64)) -> i64 0))"),
    al_cat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cmp x y)))"),
    al_cat(ord, ord_impl, "(def (f (a Ord) b) ((x a) (y b)) -> i64 (cmp x x))"),
    al_cat(ord, ord_impl, "(def (f (a Ord) (a Ord)) ((x a) (y a)) -> i64 (cmp x y))"),
    al_cat(ord, ord_impl, "(def (f (a Nope)) ((x a)) -> i64 (cmp x x))"),
    al_cat(ord, ord_impl, "(def (f (a Ord) (b Ord)) ((x a) &rest (ys (list b))) -> i64 (cmp x x))"),
    al_cat(ord, ord_impl, "(def (f (i64 Ord)) ((x i64)) -> i64 (cmp x x))"),
    al_cat(ord, "(def (f (a Ord)) ((x a)) -> i64 (cmp x x))"),
    al_cat("(trait (Show b) (shw ((x b)) -> i64 (ensures (>= result 0))))", " (impl (Show i64) (def shw ((x i64)) -> i64 1))", " (impl (Show str) (def shw ((x str)) -> i64 0))", " (def (g (b Show)) ((v b)) -> i64 (ensures (>= result 1)) (shw v))"),
    al_cat(ord, ord_impl, " (def (mx (a Ord)) ((x a) (y a)) -> a (ensures (> result x)) (if (>= (cmp x y) 0) x y))"),
    al_cat(ord, ord_impl, "(def h ((v (vec i64))) -> i64 (cmp (vec-ref v 0) 1))"),
    al_cat(ord, ord_impl, "(def h ((x i64)) -> i64 (cmp x))"),
    al_cat(ord, ord_impl, "(def h ((x i64)) -> i64 (cmp x x x))"),
    al_cat(ord, ord_impl, "(def h ((x i64)) -> i64 (funcall cmp x x))"),
    al_cat(ord, ord_impl, "(def h ((s str)) -> i64 (cmp s s))"),
    al_cat(ord, ord_impl, "(def h ((x bool)) -> i64 (cmp x x))"),
    al_cat(ord, ord_impl, "(trait (Show b) (shw ((x b)) -> i64))", " (impl (Show i64) (def shw ((x i64)) -> i64 1))", " (def (g (a Show)) ((x a)) -> i64 (cmp x x))"),
    al_cat(ord, ord_impl, "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def h ((x i64)) -> i64 (mx x))"),
    al_cat(ord, ord_impl, "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def h ((x i64) (s str)) -> i64 (mx x s))"),
    al_cat(ord, ord_impl, "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def h ((x i64)) -> i64 (funcall mx x x))"),
    al_cat(ord, ord_impl, "(def h ((x i64)) -> i64 (let ((cmp 1)) (+ cmp 1)))"),
    al_cat(ord, ord_impl, "(def h ((cmp i64)) -> i64 (+ cmp 1))"),
    al_cat(ord, ord_impl, "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def h ((x i64)) -> i64 (let ((mx 1)) (+ mx 1)))"),
    al_cat(ord, ord_impl, "(def cmp ((x i64)) -> i64 0)"),
    al_cat("(struct P (v i64)) ", ord_impl, "(trait (Q a) (P-v ((x a)) -> i64)) (impl (Q i64) (def P-v ((x i64)) -> i64 0))"),
    al_cat("(struct P (v i64)) (trait (Q a) (make-P ((x a)) -> i64))", " (impl (Q i64) (def make-P ((x i64)) -> i64 0))"),
    al_cat("(data D (A) (B (n i64))) (trait (Q a) (B ((x a)) -> i64))", " (impl (Q i64) (def B ((x i64)) -> i64 0))"),
    al_cat("(data D (A) (B (n i64))) (trait (Q a) (cmp ((x a)) -> i64))", " (impl (Q i64) (def cmp ((x i64)) -> i64 0))", " (def (d-p (a Q)) ((x a)) -> i64 0)")
  );
}

/// Self-test table chunk 3/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items).
// local
[[nodiscard]] AlVal xan_st_t9c_traits_constrained_generics_bad_srcs_3(auto ord, auto ord_impl, [[maybe_unused]] auto ordb, [[maybe_unused]] auto ord_plain, [[maybe_unused]] auto sh_plain) {
  return al_list(
    al_cat("(trait (Sh a) (shw ((x a)) -> i64)) (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def f () -> i64 (ensures (= result 2)) (case 'shw (shw 1) (else 2)))"),
    al_cat("(trait (Sh a) (shw ((x a)) -> i64)) (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def f ((s sym)) -> i64 (ensures (= result 2)) (case s (shw 1) (else 2)))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (b Sh)) ((v b)) -> i64 (let ((u v)) (cmp u u)))", " (def top ((n i64)) -> i64 (g n))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (a Ord) (b Sh)) ((u a) (v b)) -> i64 (ensures (= result 0)) (par-let ((u v)) (cmp u u)))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (a Ord) (b Sh)) ((u a) (v b)) -> i64 (ensures (= result 0)) (bind (u) (values v) (cmp u u)))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (cmp (if t v v) v))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (let ((u (if t v v))) (cmp u u)))"),
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (f (a Ord)) ((x a)) -> i64 (cmp x x))", " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (f v))"),
    al_cat(ord, ord_impl, "(def (f (a Ord Ord)) ((x a)) -> i64 (cmp x x))"),
    al_cat(ord, ord_impl, "(trait (OnlyStr b) (os ((x b)) -> i64))", " (impl (OnlyStr str) (def os ((x str)) -> i64 0))", " (def (f (a Ord OnlyStr)) ((x a)) -> i64 (cmp x x))"),
    al_cat(ord, ord_impl, "(def __xat_impl_ord_i64_cmp ((x i64) (y i64)) -> i64 0)"),
    al_cat(ord, ord_impl, "(def h ((__xat_x i64)) -> i64 __xat_x)"),
    al_cat(ord, ord_impl, "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def h ((x i64)) -> i64 (mx__xat_i64 x x))"),
    al_cat("(module m (export f) ", ord, ord_impl, " (def f ((x i64)) -> i64 (cmp x x)))", " (module n (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
    al_cat("(module m (export f)", " (trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqp ((x a) (y a)) -> bool))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def f ((x i64)) -> i64 (cmp x x)))")
  );
}

/// Assemble the bad-srcs table of xan-st-t9c-traits-constrained-generics from its ordered chunks.
// local
[[nodiscard]] AlVal xan_st_t9c_traits_constrained_generics_bad_srcs(auto ord, auto ord_impl, auto ordb, auto ord_plain, auto sh_plain) {
  return al_append(xan_st_t9c_traits_constrained_generics_bad_srcs_1(
    ord,
    ord_impl,
    ordb,
    ord_plain,
    sh_plain
  ), al_append(xan_st_t9c_traits_constrained_generics_bad_srcs_2(
    ord,
    ord_impl,
    ordb,
    ord_plain,
    sh_plain
  ), xan_st_t9c_traits_constrained_generics_bad_srcs_3(
    ord,
    ord_impl,
    ordb,
    ord_plain,
    sh_plain
  )));
}

/// Self-test table: the eq-good binding of xan-st-t9c-traits-constrained-generics.
// local
[[nodiscard]] AlVal xan_st_t9c_traits_constrained_generics_eq_good(auto tag) {
  return al_list(
    al_cons(al_cat(tag, "(def h ((p i64)) -> i64 (+ (tg p) 0))"), al_cat(tag, "(def h ((p i64)) -> i64 (tg p))")),
    al_cons(al_cat("(trait (Tag c) (tg ((x c)) -> i64))", " (impl (Tag i64) (def tg ((x i64)) -> i64 (+ 7 0)))", " (def h ((p i64)) -> i64 (tg p))"), al_cat(tag, "(def h ((p i64)) -> i64 (tg p))")),
    al_cons(al_cat(tag, "(def (gg (c Tag)) ((x c)) -> i64 (+ (tg x) 0))", " (def h ((p i64)) -> i64 (gg p))"), al_cat(tag, "(def (gg (c Tag)) ((x c)) -> i64 (tg x))", " (def h ((p i64)) -> i64 (gg p))"))
  );
}

/// Self-test table: the eq-bad binding of xan-st-t9c-traits-constrained-generics.
// local
[[nodiscard]] AlVal xan_st_t9c_traits_constrained_generics_eq_bad(auto tag) {
  return al_list(
    al_cons(al_cat(tag, "(def h ((p i64)) -> i64 (tg p))"), al_cat("(trait (Tag c) (tg ((x c)) -> i64))", " (impl (Tag i64) (def tg ((x i64)) -> i64 8))", " (def h ((p i64)) -> i64 (tg p))")),
    al_cons(al_cat(tag, "(def (gg (c Tag)) ((x c)) -> i64 (tg x))", " (def h ((p i64)) -> i64 (gg p))"), al_cat(tag, "(def (gg (c Tag)) ((x c)) -> i64 (+ (tg x) 1))", " (def h ((p i64)) -> i64 (gg p))")),
    al_cons(al_cat(tag, "(def h ((p i64)) -> i64 (tg p))"), al_cat("(trait (Tag c) (tg ((x c)) -> i64 (ensures (>= result 7))))", " (impl (Tag i64) (def tg ((x i64)) -> i64 7))", " (def h ((p i64)) -> i64 (tg p))")),
    al_cons(al_cat(tag, "(def h ((p i64)) -> i64 (tg p))"), al_cat("(trait (Tag c) (tg ((x c)) -> i64))", " (impl (Tag i64) (def tg ((x i64)) -> i64 7))", " (impl (Tag str) (def tg ((x str)) -> i64 7))", " (def h ((p i64)) -> i64 (tg p))"))
  );
}

/// Self-test table: the launder-srcs binding of xan-st-t9c-traits-constrained-generics.
// local
[[nodiscard]] AlVal xan_st_t9c_traits_constrained_generics_launder_srcs(auto sink, auto lst_top) {
  return al_list(
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0))", " (let (((u b) (bind ((y b)) (if t (values x) (values x)) y))) (cmp u u))) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64", " (fl (bind ((y (list b))) (if t (values v) (values v)) y) 5))", lst_top),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (fl (list x) 5)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (fv (vec x x) 5)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (let ((l (list x))) (fl l 5))) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (fp (pvec x) 5)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (fv (vec-make 2 x) 5)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b) (v (vec b))) -> i64 (fv (vec-set v 0 x) 5))", " (def top ((w (vec i64))) -> i64 (bad 5 w))"),
    al_cat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (append v v) 5))", lst_top),
    al_cat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (reverse v) 5))", lst_top),
    al_cat(sink, " (def (bad (b Sh)) ((x b) (pv (pvec b))) -> i64 (fp (pvec-push pv x) 5))", " (def top ((w (pvec i64))) -> i64 (bad 5 w))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b) (pv (pvec b))) -> i64 (fp (pvec-set pv 0 x) 5))", " (def top ((w (pvec i64))) -> i64 (bad 5 w))"),
    al_cat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (if t v) 5))", lst_top),
    al_cat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (and t v) 5))", lst_top),
    al_cat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64 (match v (z (fl z 5))))", lst_top),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (cmp (fx+ x 1) 0)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (cmp (string-length x) 0)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (cmp (char-code x) 0)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def len ((x any)) -> any x) (def (bad (b Sh)) ((x b)) -> i64 (cmp (len x) 0))", " (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (let ((len (lambda (q) x))) (cmp (len 1) 0)))", " (def top () -> i64 (bad 5))")
  );
}

/// Test 20: Wave-T9C traits, impls, and constrained generics. Every trait contract must prove at every impl,
/// every constrained generic must prove at every monomorphic instance, concrete callers must inherit those
/// contracts through the lowered names, and every unresolved, duplicated, impure, shadowed, or unmodelled trait
/// construct must fail closed instead of passing vacuously.
// effects: (!io !try)
[[nodiscard]] AlVal xan_st_t9c_traits_constrained_generics() {
  const auto ord = al_cat("(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64\n", "    (ensures (and (or (not (>= result 0)) (>= x y))\n", "                  (or (not (< result 0)) (< x y))))))\n");
  const auto ord_impl = al_cat("(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n");
  const auto tag = al_cat("(trait (Tag c) (tg ((x c)) -> i64))", " (impl (Tag i64) (def tg ((x i64)) -> i64 7)) ");
  const auto ordb = al_cat("(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1)))))\n");
  const auto ordb_impl = al_cat("(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64", " (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))\n");
  const auto ord_plain = al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))");
  const auto sh_plain = al_cat(" (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))");
  const auto ok_src = xan_st_t9c_traits_constrained_generics_ok_src(ord, ord_impl);
  const auto ok_r = xan_verify_source(ok_src);
  const auto str_src = xan_st_t9c_traits_constrained_generics_str_src(ordb, ordb_impl);
  const auto str_r = xan_verify_source(str_src);
  const auto bad_srcs = xan_st_t9c_traits_constrained_generics_bad_srcs(
    ord,
    ord_impl,
    ordb,
    ord_plain,
    sh_plain
  );
  const auto bad_r = xan_st_all_rejected(bad_srcs, int64_t{0});
  const auto eq_good = xan_st_t9c_traits_constrained_generics_eq_good(tag);
  const auto eq_bad = xan_st_t9c_traits_constrained_generics_eq_bad(tag);
  const auto eq_fail = xan_st_equiv_suite_fail(
    eq_good,
    eq_bad,
    "eq",
    "an invalid T9C equivalence was unexpectedly accepted",
    int64_t{1}
  );
  const auto sink = al_cat(ord_plain, sh_plain, " (def (fl (a Ord)) ((xs (list a)) (n a)) -> i64 (cmp n n))", " (def (fv (a Ord)) ((xs (vec a)) (n a)) -> i64 (cmp n n))", " (def (fp (a Ord)) ((xs (pvec a)) (n a)) -> i64 (cmp n n))");
  const auto lst_top = " (def top ((w (list i64))) -> i64 (bad w))";
  const auto ordb2 = al_cat(ord_plain, " (impl (Ord bool) (def cmp ((x bool) (y bool)) -> i64 (if x 1 0)))", sh_plain);
  const auto launder_srcs = xan_append_fast(
    xan_st_t9c_traits_constrained_generics_launder_srcs(sink, lst_top),
    xan_st_t9c_r55_launder_srcs(sink)
  );
  const auto launder_r = xan_st_all_rejected_with(launder_srcs, "Unconstrained", int64_t{0});
  const auto launder_ok_srcs = xan_append_fast(
    al_list(
      al_cat(sink, " (def (good (b Ord)) ((x b)) -> i64 (fl (list x) x)) (def top () -> i64 (good 5))"),
      al_cat(sink, " (def (good (b Ord Sh)) ((x b) (v (list b))) -> i64 (+ (fl (cons x v) x) (shw x)))", " (def top ((w (list i64))) -> i64 (good 5 w))"),
      al_cat(sink, " (def (good (b Ord)) ((x b)) -> i64", " (let (((u b) (bind ((y b)) (if t (values x) (values x)) y))) (cmp u u))) (def top () -> i64 (good 5))"),
      al_cat(ordb2, " (def (good (b Sh)) ((xs (list b))) -> i64 (cmp (len xs) 0))", " (def top ((w (list i64))) -> i64 (good w))"),
      al_cat(ordb2, " (def (good (b Sh)) ((x b) (y b)) -> i64 (+ (cmp (equal x y) t) (cmp (eq x y) t)))", " (def top () -> i64 (good 1 2))"),
      al_cat(ordb2, " (def (good (b Sh)) ((xs (list b))) -> i64 (cmp (null xs) nil))", " (def top ((w (list i64))) -> i64 (good w))")
    ),
    xan_st_t9c_r55_ok_srcs(sink)
  );
  const auto launder_ok_r = xan_st_all_rejected_not(launder_ok_srcs, int64_t{0});
  const auto bomb_r = xan_st_all_rejected_with(
    xan_st_t9c_r63_bomb_srcs(sink),
    "size limit exceeded",
    int64_t{0}
  );
  const auto cs_bomb_r = xan_st_all_rejected_with(
    xan_st_t9c_r65_callsub_bomb_srcs(sink),
    "type size budget",
    int64_t{0}
  );
  const auto ok = al_and(
    al_head(ok_r),
    [&]() -> AlVal {
      return al_and(
        al_head(str_r),
        [&]() -> AlVal {
          return al_and(
            al_head(bad_r),
            [&]() -> AlVal {
              return al_and(
                al_is_null(eq_fail),
                [&]() -> AlVal {
                  return al_and(
                    al_head(launder_r),
                    [&]() -> AlVal {
                      return al_and(
                        al_head(launder_ok_r),
                        [&]() -> AlVal {
                          return al_and(al_head(bomb_r), [&]() -> AlVal { return al_head(cs_bomb_r); });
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
  return xan_st_report(
    "t9c-traits-constrained-generics",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_cat("positive=ok defuns=", al_str(al_at_c<0>(al_tail(ok_r))), " kernel_certs=", al_str(al_at_c<4>(al_tail(ok_r))), " struct_adt_container_positive=ok defuns=", al_str(al_at_c<0>(al_tail(str_r))), " kernel_certs=", al_str(al_at_c<4>(al_tail(str_r))), " ", xan_st_rej_count(bad_r, bad_srcs), xan_st_equiv_counts(eq_good, eq_bad), " launder_rejected=", al_str(al_tail(launder_r)), "/", al_str(xan_proper_list_len(launder_srcs)), " launder_controls_ok=", al_str(al_tail(launder_ok_r)), "/", al_str(xan_proper_list_len(launder_ok_srcs)));
      } else if (al_is_null(al_head(ok_r))) {
        return al_cat("positive suite failed: ", al_str(al_tail(ok_r)));
      } else if (al_is_null(al_head(str_r))) {
        return al_cat("struct/ADT/container suite failed: ", al_str(al_tail(str_r)));
      } else if (al_is_null(al_head(bad_r))) {
        return al_tail(bad_r);
      } else if (al_is_null(al_head(launder_r))) {
        return al_tail(launder_r);
      } else if (al_is_null(al_head(launder_ok_r))) {
        return al_tail(launder_ok_r);
      } else if (al_is_null(al_head(bomb_r))) {
        return al_tail(bomb_r);
      } else if (al_is_null(al_head(cs_bomb_r))) {
        return al_tail(cs_bomb_r);
      } else {
        return eq_fail;
      }
    }()
  );
}

/// Assert that every source is rejected by the verifier with an error message containing `token`, so a case refused
/// for an unrelated reason (an unmodelled op checked later, say) cannot pass for the property under test.
[[nodiscard]] XanRespair xan_st_all_rejected_with(XanStrlist srcs, std::string token, int64_t idx) {
  if (al_is_null(srcs)) {
    return al_cons(true, idx);
  } else {
    const auto r = xan_verify_source(al_head(srcs));
    if (al_truthy(al_head(r))) {
      return al_cons(nullptr, al_cat("case #", al_str(idx), " unexpectedly PASSED: ", al_head(srcs)));
    } else if (al_string_find(al_str(al_tail(r)), token, int64_t{0}) < int64_t{0}) {
      return al_cons(nullptr, al_cat("case #", al_str(idx), " was rejected without '", token, "' (", al_str(al_tail(r)), "): ", al_head(srcs)));
    } else {
      return xan_st_all_rejected_with(al_tail(srcs), token, al_fx_add(idx, int64_t{1}));
    }
  }
}

/// Run --equiv-orig on each (orig-f . opt-f) pair over shared declarations and count the rejected pairs.
[[nodiscard]] AlVal xan_st_eqv_rejected(auto decls, auto pairs, auto n) {
  if (al_is_null(pairs)) {
    return n;
  } else {
    const auto r = xan_verify_opt_equiv(
      al_cat(decls, " ", al_head(al_head(pairs))),
      al_cat(decls, " ", al_tail(al_head(pairs)))
    );
    return xan_st_eqv_rejected(
      decls,
      al_tail(pairs),
      al_if(al_truthy(al_head(r)), [&]() { return n; }, [&]() { return al_fx_add(n, int64_t{1}); })
    );
  }
}

/// Return nil when every (orig-f . opt-f) pair is proved equivalent over shared declarations, else the first failure.
[[nodiscard]] AlVal xan_st_eqv_first_fail(auto decls, auto pairs) {
  if (al_is_null(pairs)) {
    return nullptr;
  } else {
    const auto r = xan_verify_opt_equiv(
      al_cat(decls, " ", al_head(al_head(pairs))),
      al_cat(decls, " ", al_tail(al_head(pairs)))
    );
    if (al_truthy(al_head(r))) {
      return xan_st_eqv_first_fail(decls, al_tail(pairs));
    } else {
      return al_cat(al_head(al_head(pairs)), ": ", al_tail(r));
    }
  }
}

/// Test 19 (R17): --equiv-orig trap model. Most bad pairs have equal values on every returning path, yet on a guard-passing
/// forged input (float or BigInt element, forged boxed field, payload-less ADT) exactly one side traps (live-verified at
/// -O1/-O2/GC64K/alien-eval, see tests/regress/sol3_r17_equiv_trap_asym.aln); the last two fail closed by design.
// effects: !io
[[nodiscard]] AlVal xan_st_equiv_trap_model() {
  const auto decls = al_cat("(data Sm (S0) (S1 (v i64))) (data W (Wr (m Sm))) (struct bx (a i64) (s str)) (struct (G a) (v a) (n i64)) ", "(def id64 ((x i64)) -> i64 x) (def h ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))");
  const auto bad = al_list(
    al_cons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) 1))"),
    al_cons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (> e 1152921504606846975) 1 0)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (let ((z (id64 e))) (if (> e 1152921504606846975) 1 0))))"),
    al_cons("(def f ((p bx)) -> i64 (let ((d (bx-a p))) 0))", "(def f ((p bx)) -> i64 0)"),
    al_cons("(def f ((m Sm)) -> i64 (match m ((S0) 0) ((S1 q) 0)))", "(def f ((m Sm)) -> i64 0)"),
    al_cons("(def f ((v (vec i64))) -> i64 (let ((d (h v))) 1))", "(def f ((v (vec i64))) -> i64 1)"),
    al_cons("(def f ((v (vec i64))) -> i64 (let ((z (+ (vec-get-or v 0 0) (vec-get-or v 1 0)))) 0))", "(def f ((v (vec i64))) -> i64 0)"),
    al_cons("(def f ((v (vec i64))) -> i64 (let ((w (S1 (vec-get-or v 0 0)))) 0))", "(def f ((v (vec i64))) -> i64 0)"),
    al_cons("(def f ((v (vec i64))) -> i64 (let ((w (make-bx (vec-get-or v 0 0) \"s\"))) 0))", "(def f ((v (vec i64))) -> i64 0)"),
    al_cons("(def f ((p bx) (v (vec i64))) -> i64 (let ((q (bx-with-a p (vec-get-or v 0 0)))) 0))", "(def f ((p bx) (v (vec i64))) -> i64 0)"),
    al_cons("(def f ((m Sm)) -> i64 (match m ((S0) 0) ((S1 q) 1)))", "(def f ((m Sm)) -> i64 (match m ((S0) 0) (_ 1)))"),
    al_cons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (= e 0) e 0)))", "(def f ((v (vec i64))) -> i64 0)"),
    al_cons("(def f ((m Sm)) -> i64 (match (Wr m) ((Wr (S1 q)) 1) ((Wr (S0)) 1)))", "(def f ((m Sm)) -> i64 1)"),
    al_cons("(def f ((g (G i64)) (w (vec i64))) -> i64 (let ((q (G-with-v g (vec-get-or w 0 0)))) 0))", "(def f ((g (G i64)) (w (vec i64))) -> i64 (let ((q (G-with-n g (vec-get-or w 0 0)))) 0))"),
    al_cons("(def f ((m Sm)) -> i64 (match m ((S1 q) :when (> q 0) 1) (_ 0)))", "(def f ((m Sm)) -> i64 (+ (match m ((S1 q) :when (> q 0) 1) (_ 0)) 0))"),
    al_cons("(def f ((v (vec i64))) -> (list i64) (list (+ (vec-get-or v 0 0) (vec-get-or v 1 0))))", "(def f ((v (vec i64))) -> (list i64) (list (+ (vec-get-or v 1 0) (vec-get-or v 0 0))))")
  );
  const auto good = al_list(
    al_cons("(def f ((v (vec i64)) (p bx) (m Sm)) -> i64 (mod (+ (+ (vec-get-or v 0 0) 1) (+ (bx-a p) (match m ((S0) 0) ((S1 q) 1)))) 100))", "(def f ((v (vec i64)) (p bx) (m Sm)) -> i64 (mod (+ (+ 1 (vec-get-or v 0 0)) (+ (+ (bx-a p) 0) (match m ((S0) 0) ((S1 r) 1)))) 100))"),
    al_cons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (< e 5) (> e 0)) (+ e 1) 0)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) (+ 1 e) 0)))"),
    al_cons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) e 0)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) (+ e 0) 0)))"),
    al_cons("(def f ((v (vec i64))) -> i64 (+ (h v) 0))", "(def f ((v (vec i64))) -> i64 (h v))"),
    al_cons("(def f ((v (vec i64))) -> Sm (S1 (vec-get-or v 0 0)))", "(def f ((v (vec i64))) -> Sm (let ((e (vec-get-or v 0 0))) (S1 e)))"),
    al_cons("(def f ((v (vec i64)) (p bx)) -> bx (bx-with-a p (vec-get-or v 0 0)))", "(def f ((v (vec i64)) (p bx)) -> bx (let ((e (vec-get-or v 0 0))) (bx-with-a p e)))"),
    al_cons("(def f ((v (vec i64))) -> i64 (let ((z (+ (vec-get-or v 0 0) (vec-get-or v 1 0)))) 0))", "(def f ((v (vec i64))) -> i64 (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (let ((z (+ a b))) 0)))"),
    al_cons("(def f ((v (vec i64))) -> i64 (* 2 (mod (+ (vec-get-or v 0 0) (vec-get-or v 1 0)) 9)))", "(def f ((v (vec i64))) -> i64 (let ((m (mod (+ (vec-get-or v 0 0) (vec-get-or v 1 0)) 9))) (+ m m)))"),
    al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 (+ x 1)) ((S1 q) (+ q 0)) ((S0) 0)))", "(def f ((x i64)) -> i64 (requires (< x 100)) (+ (+ x 1) 0))"),
    al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G (+ x 1) 0)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) (+ x 1))")
  );
  const auto rej = xan_st_eqv_rejected(decls, bad, int64_t{0});
  const auto gfail = xan_st_eqv_first_fail(decls, good);
  const auto nbad = xan_proper_list_len(bad);
  const auto dup_srcs = al_list(
    "(def f ((s str)) -> i64 (case s (\"abc\" 1) ((\"\" \"abc\") 2) (else 3)))",
    "(def f ((x i64)) -> i64 (case x ((1 2) 7) ((3 2) 8) (else 0)))",
    "(def f ((x i64)) -> i64 (case x ((4 4) 7) (else 0)))",
    "(def f ((y sym)) -> i64 (case y (aa 1) (bb 2) (aa 3) (else 0)))",
    "(def f ((x i64)) -> i64 (if (> x 0) 1 (if (< x 1) 0 (case x ((1 2) 7) ((3 2) 8) (else 0)))))",
    "(def f ((s str)) -> i64 (ensures (or (= result 1) (= 0 (case s (\"k\" 1) ((\"k\") 2) (else 0))))) 1)"
  );
  const auto dup_r = xan_st_all_rejected(dup_srcs, int64_t{0});
  const auto dup_ok = al_head(xan_verify_source("(def f ((s str)) -> i64 (case s (\"abc\" 1) ((\"\" \"k\") 2) (nil 4) (else 3)))"));
  const auto ok = al_and(
    (rej == nbad),
    [&]() -> AlVal {
      return al_and(
        al_is_null(gfail),
        [&]() -> AlVal {
          return al_and(al_head(dup_r), [&]() -> AlVal { return dup_ok; });
        }
      );
    }
  );
  return xan_st_report(
    "equiv-trap-model",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_cat("same runtime checks proved valid=", al_str(xan_proper_list_len(good)), "/", al_str(xan_proper_list_len(good)), " trap-asymmetric/fail-closed rejected=", al_str(rej), "/", al_str(nbad), " dup-case-keys rejected=", al_str(al_tail(dup_r)), "/", al_str(xan_proper_list_len(dup_srcs)));
      } else if (!al_is_null(gfail)) {
        return al_cat("valid trap-equivalent pair failed: ", gfail);
      } else if (!al_truthy(al_head(dup_r))) {
        return al_tail(dup_r);
      } else if (!al_truthy(dup_ok)) {
        return "a case with distinct keys was rejected";
      } else {
        return al_cat("a trap-asymmetric equivalence was accepted: rejected=", al_str(rej), "/", al_str(nbad));
      }
    }()
  );
}

/// Test 20 (R17): contracts never run, so a guarded call inside a requires/ensures/decreases predicate on an unvalidated
/// value must not assume its guard. All four bad programs were accepted before, yet `g`/`k` return 0 at runtime despite
/// `(ensures (= result 1))` (live-verified, see tests/regress/sol3_r17_contract_guard_leak.aln); validated uses verify.
// effects: !io
[[nodiscard]] AlVal xan_st_contract_guards() {
  const auto k_rec = al_cat("(def id64 ((x i64)) -> i64 x) ", "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ");
  const auto bad = al_list(
    al_cat(k_rec, "(ensures (= (id64 (list-head-or xs 0)) (id64 (list-head-or xs 0)))) (if (= n 0) 0 (k xs (- n 1)))) ", "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) ", "(let ((d (k xs 0))) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0))))"),
    al_cat("(def id64 ((x i64)) -> i64 x) ", "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (> (id64 (list-head-or xs 0)) 0))) ", "(decreases n) (ensures (= result 1)) ", "(if (= n 0) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0) (k xs (- n 1)))) ", "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) (if (> (+ (list-head-or xs 0) 0) 0) (k xs 0) 1))"),
    al_cat("(def gethead ((xs (list i64))) -> i64 (list-head-or xs 0)) ", "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ", "(ensures (= (gethead xs) (gethead xs))) (if (= n 0) 0 (k xs (- n 1)))) ", "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) ", "(let ((d (k xs 0))) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0))))"),
    al_cat("(def id64 ((x i64)) -> i64 x) ", "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (>= (+ (list-head-or xs 0) 0) 0))) ", "(decreases n (id64 (list-head-or xs 0))) (ensures (= result 1)) ", "(if (= n 0) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0) (k xs (- n 1))))")
  );
  const auto good = al_list(
    al_cat(k_rec, "(ensures (= result (id64 n))) (if (= n 0) 0 (+ 1 (k xs (- n 1))))) ", "(def g ((xs (list i64)) (m i64)) -> i64 (requires (and (>= m 0) (<= m 1000))) (ensures (= result m)) (k xs m))"),
    al_cat("(struct bx (a i64) (s str)) (def h ((p bx) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ", "(ensures (>= (bx-a p) (- result 1))) (if (= n 0) (bx-a p) (h p (- n 1)))) ", "(def f ((p bx)) -> i64 (+ (h p 0) 0))")
  );
  const auto bad_r = xan_st_all_rejected(bad, int64_t{0});
  const auto good_r = xan_st_all_rejected_not(good, int64_t{0});
  const auto ok = al_and(al_head(bad_r), [&]() -> AlVal { return al_head(good_r); });
  return xan_st_report(
    "contract-guards-never-run",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_cat("guarded calls on unvalidated values in requires/ensures/decreases rejected=", al_str(al_tail(bad_r)), "/", al_str(xan_proper_list_len(bad)), ", validated uses verified=", al_str(xan_proper_list_len(good)), "/", al_str(xan_proper_list_len(good)));
      } else if (!al_truthy(al_head(bad_r))) {
        return al_tail(bad_r);
      } else {
        return al_cat("valid contract suite failed: ", al_str(al_tail(good_r)));
      }
    }()
  );
}

/// Return nil when every (src . needle) case is rejected with an error mentioning needle, else the first case that
/// verified or failed for another reason (a fail-closed regression must fail for its intended reason).
[[nodiscard]] AlVal xan_st_rejected_why(auto cases) {
  if (al_is_null(cases)) {
    return nullptr;
  } else {
    const auto r = xan_verify_source(al_head(al_head(cases)));
    if (al_truthy(al_head(r))) {
      return al_cat("unexpectedly PASSED: ", al_head(al_head(cases)));
    } else if (!(al_truthy(xan_str_contains_p(al_str(al_tail(r)), al_tail(al_head(cases)))))) {
      return al_cat("rejected for another reason (", al_str(al_tail(r)), "), expected '", al_tail(al_head(cases)), "': ", al_head(al_head(cases)));
    } else {
      return xan_st_rejected_why(al_tail(cases));
    }
  }
}

/// Return nil when every (orig opt needle) --equiv-orig case over shared declarations is rejected with an error
/// mentioning needle, else the first pair that was accepted or rejected for another reason.
[[nodiscard]] AlVal xan_st_eqv_rejected_why(auto decls, auto cases) {
  if (al_is_null(cases)) {
    return nullptr;
  } else {
    const auto c = al_head(cases);
    const auto r = xan_verify_opt_equiv(
      al_cat(decls, " ", al_nth(int64_t{0}, c)),
      al_cat(decls, " ", al_nth(int64_t{1}, c))
    );
    if (al_truthy(al_head(r))) {
      return al_cat("trap-asymmetric pair unexpectedly ACCEPTED: ", al_nth(int64_t{0}, c));
    } else if (!(al_truthy(xan_str_contains_p(al_str(al_tail(r)), al_nth(int64_t{2}, c))))) {
      return al_cat("pair rejected for another reason (", al_str(al_tail(r)), "), expected '", al_nth(int64_t{2}, c), "': ", al_nth(int64_t{0}, c));
    } else {
      return xan_st_eqv_rejected_why(decls, al_tail(cases));
    }
  }
}

/// Test 21 (rev-1 R29): requires/ensures/decreases/law are never executed, so no runtime guard inside one may be assumed
/// and no trap event logged there may justify a body check. Every bad case verified OK before, yet at runtime returns 0
/// despite `(ensures (= result 1))` on a BigInt head, or has exactly one side trap on a forged input (live-verified at
/// -O1/-O2/GC64K/alien-eval, see tests/regress/sol4_r19_contract_mode.aln); each now fails closed for its intended reason.
// effects: !io
[[nodiscard]] AlVal xan_st_r29_contract_mode() {
  const auto big_ok = "(if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0)";
  const auto id64 = "(def id64 ((x i64)) -> i64 x) ";
  const auto gethead = "(def gethead ((xs (list i64))) -> i64 (list-head-or xs 0)) ";
  const auto bx = "(struct bx (a i64) (s str)) ";
  const auto k_hd = "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ";
  const auto g_hd = al_cat("(def g ((xs (list i64))) -> i64 (ensures (= result 1)) (let ((d (k xs 0))) ", big_ok, "))");
  const auto cg = "Contract calls ";
  const auto bad = al_list(
    al_cons(al_cat(id64, "(def g ((xs (list i64))) -> i64 (requires (= (id64 (list-head-or xs 0)) ", "(id64 (list-head-or xs 0)))) (ensures (= result 1)) ", big_ok, ")"), al_cat(cg, "id64")),
    al_cons(al_cat(gethead, "(def g ((xs (list i64))) -> i64 (requires (= (gethead xs) (gethead xs))) ", "(ensures (= result 1)) ", big_ok, ")"), "requires int operands"),
    al_cons(al_cat(gethead, "(def g ((xs (list i64))) -> i64 (requires (>= (gethead xs) 0)) (ensures (= result 1)) ", big_ok, ")"), "could not prove ensures in g"),
    al_cons(al_cat(bx, k_hd, "(ensures (= (bx-a (make-bx (list-head-or xs 0) \"s\")) (bx-a (make-bx (list-head-or xs 0) \"s\")))) ", "(if (= n 0) 0 (k xs (- n 1)))) ", g_hd), al_cat(cg, "make-bx")),
    al_cons(al_cat(bx, "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (>= (+ (list-head-or xs 0) 0) 0))) ", "(decreases n (bx-a (make-bx (list-head-or xs 0) \"s\"))) (ensures (= result 1)) ", "(if (= n 0) ", big_ok, " (k xs (- n 1))))"), al_cat(cg, "make-bx")),
    al_cons(al_cat(bx, "(def k ((p bx) (xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ", "(ensures (= (bx-a (bx-with-a p (list-head-or xs 0))) (bx-a (bx-with-a p (list-head-or xs 0))))) ", "(if (= n 0) 0 (k p xs (- n 1)))) ", "(def g ((p bx) (xs (list i64))) -> i64 (ensures (= result 1)) (let ((d (k p xs 0))) ", big_ok, "))"), al_cat(cg, "bx-with-a")),
    al_cons(al_cat(bx, "(def g ((xs (list i64))) -> i64 (requires (= (bx-a (make-bx (list-head-or xs 0) \"s\")) ", "(bx-a (make-bx (list-head-or xs 0) \"s\")))) (ensures (= result 1)) ", big_ok, ")"), al_cat(cg, "make-bx")),
    al_cons(al_cat("(data Sm (S0) (S1 (v i64))) (def g ((xs (list i64))) -> i64 ", "(requires (let ((w (S1 (list-head-or xs 0)))) (= 1 1))) (ensures (= result 1)) ", big_ok, ")"), al_cat(cg, "s1")),
    al_cons(al_cat(bx, "(def g ((xs (list i64))) -> i64 (requires (let ((w (make-bx (list-head-or xs 0) \"s\"))) (= 1 1))) ", "(ensures (= result 1)) ", big_ok, ")"), al_cat(cg, "make-bx")),
    al_cons(al_cat("(def f ((v (vec i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ", "(ensures (= result (+ (vec-get-or v 0 0) 0))) (if (= n 0) (vec-get-or v 0 0) (f v (- n 1)))) ", "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) (= (f v 0) (+ (vec-get-or v 0 0) 0)))) ", "(decreases n) (ensures (= result 1)) ", "(if (= n 0) (if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0) (k v (- n 1)))) ", "(def g ((v (vec i64))) -> i64 (ensures (= result 1)) (k v 0))"), "could not prove ensures in k")
  );
  const auto good = al_list(
    al_cat(id64, "(def g ((x i64)) -> i64 (requires (> (id64 x) 0)) (ensures (> result 0)) x)"),
    al_cat(bx, "(def h ((p bx)) -> i64 (requires (> (bx-a p) 0)) (ensures (> result 0)) (bx-a p)) ", "(def m ((x i64)) -> i64 (requires (and (> x 0) (< x 100))) (ensures (= result (bx-a (make-bx x \"s\")))) x)"),
    al_cat("(def s ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (decreases n) ", "(ensures (and (>= result 0) (<= result n))) (if (= n 0) 0 (+ 1 (s (- n 1))))) ", "(def u ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (ensures (and (= result (s n)) (>= result 0))) (s n))")
  );
  const auto eqv_decls = "(struct bx (a i64) (s str))";
  const auto eqv_bad = al_list(
    al_list(
      al_cat("(def f ((v (vec i64))) -> i64 (requires (= (+ (vec-get-or v 0 0) 0) (+ (vec-get-or v 0 0) 0))) ", "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      "(def f ((v (vec i64))) -> i64 (requires (= (+ (vec-get-or v 0 0) 0) (+ (vec-get-or v 0 0) 0))) 1)",
      "runtime check (int)"
    ),
    al_list(
      "(def f ((p bx)) -> i64 (requires (= (+ (bx-a p) 0) (+ (bx-a p) 0))) (let ((d (bx-a p))) 0))",
      "(def f ((p bx)) -> i64 (requires (= (+ (bx-a p) 0) (+ (bx-a p) 0))) 0)",
      "runtime check ((acc"
    ),
    al_list(
      "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e x) e))))",
      "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 x))",
      "runtime check (int)"
    ),
    al_list(
      "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 x))",
      "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e x) e))))",
      "runtime check (int)"
    ),
    al_list(
      al_cat("(def f ((v (vec i64))) -> (fn () (values i64 i64)) ", "(lambda () -> (values i64 i64) (let ((e (vec-get-or v 0 0))) (values (- (+ e 1) e) 0))))"),
      "(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values 1 0)))",
      "runtime check (int)"
    )
  );
  const auto eqv_good = al_list(
    al_cons("(def f ((v (vec i64))) -> i64 (requires (> (+ (vec-get-or v 0 0) 0) 0)) (mod (+ (vec-get-or v 0 0) 1) 10))", "(def f ((v (vec i64))) -> i64 (requires (> (+ (vec-get-or v 0 0) 0) 0)) (mod (+ 1 (vec-get-or v 0 0)) 10))"),
    al_cons("(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (mod (+ (vec-get-or v 0 0) x) 100)))", "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (mod (+ x (vec-get-or v 0 0)) 100)))"),
    al_cons(al_cat("(def f ((v (vec i64))) -> (fn (i64) i64) (let ((e (vec-get-or v 0 0))) (let ((z (+ e 0))) ", "(lambda ((x i64)) -> i64 (mod (+ e x) 100)))))"), al_cat("(def f ((v (vec i64))) -> (fn (i64) i64) (let ((e (vec-get-or v 0 0))) (let ((z (+ e 0))) ", "(lambda ((x i64)) -> i64 (mod (+ x z) 100)))))")),
    al_cons("(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) 0)))", "(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) (+ 0 0))))")
  );
  const auto bfail = xan_st_rejected_why(bad);
  const auto gr = xan_st_all_rejected_not(good, int64_t{0});
  const auto efail = xan_st_eqv_rejected_why(eqv_decls, eqv_bad);
  const auto egfail = xan_st_eqv_first_fail(eqv_decls, eqv_good);
  const auto ok = al_and(
    al_is_null(bfail),
    [&]() -> AlVal {
      return al_and(al_head(gr), [&]() -> AlVal { return (al_is_null(efail) && al_is_null(egfail)); });
    }
  );
  return xan_st_report(
    "r29-contract-mode",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_cat("contract-mode leaks rejected=", al_str(xan_proper_list_len(bad)), "/", al_str(xan_proper_list_len(bad)), " requires/lambda trap asymmetries rejected=", al_str(xan_proper_list_len(eqv_bad)), "/", al_str(xan_proper_list_len(eqv_bad)), " valid contracts verified=", al_str(xan_proper_list_len(good)), "/", al_str(xan_proper_list_len(good)), " valid equivalences proved=", al_str(xan_proper_list_len(eqv_good)), "/", al_str(xan_proper_list_len(eqv_good)));
      } else if (!al_is_null(bfail)) {
        return bfail;
      } else if (!al_truthy(al_head(gr))) {
        return al_cat("valid contract suite failed: ", al_str(al_tail(gr)));
      } else if (!al_is_null(efail)) {
        return efail;
      } else {
        return al_cat("valid equivalence failed: ", egfail);
      }
    }()
  );
}

/// MED-1 white-box check: a guarded lambda `(values ...)` slot holding an unvalidated non-int value is re-checked by the
/// slot's return guard, so normal mode logs that trap event (none for a validated slot), check mode demands it from the
/// log (failing closed on an empty one) and an unguarded `(values ...)` rejects the slot. Nil on success, else the failure.
[[nodiscard]] AlVal xan_st_values_slot_events() {
  const auto a1 = xan_st_alloc_fresh(xan_st_init(), std::vector<AlVal>{al_sym("var"), "s", al_sym("str")});
  const auto sid = al_head(a1);
  const auto a2 = xan_st_alloc_fresh(al_tail(a1), std::vector<AlVal>{al_sym("var"), "w", al_sym("str")});
  const auto wid = al_head(a2);
  const auto st = al_tail(a2);
  const auto uk = xan_utd_kind(al_sym("str"));
  const auto rn = xan_vc_check_values_ret_ranges(
    al_list(sid, wid),
    al_list(uk, al_sym("str")),
    al_list(al_sym("str"), al_sym("str")),
    true,
    st,
    "slot test"
  );
  const auto evs = al_if(al_truthy(al_head(rn)), [&]() { return xan_st_evs(al_tail(rn)); }, [&]() { return nullptr; });
  const auto rc = xan_vc_check_values_ret_ranges(
    al_list(sid),
    al_list(uk),
    al_list(al_sym("str")),
    true,
    xan_st_with_evs(st, nullptr, true),
    "slot test"
  );
  const auto ru = xan_vc_check_values_ret_ranges(
    al_list(sid),
    al_list(uk),
    al_list(al_sym("str")),
    nullptr,
    st,
    "slot test"
  );
  if (!al_truthy(al_head(rn))) {
    return al_cat("guarded (values str str) slot check failed: ", al_str(al_tail(rn)));
  } else if (!((xan_proper_list_len(evs) == int64_t{1}) &&
    al_equal(al_at_c<0>(al_head(evs)), xan_ev_guard_kind(al_sym("str"))) &&
    al_equal(al_at_c<1>(al_head(evs)), al_list(sid)))) {
    return al_cat("expected exactly one (ret . \"str\") event on the unvalidated slot, got ", al_str(evs));
  } else if (al_truthy(al_head(rc))) {
    return "check mode accepted an unjustified guarded (values ...) str slot re-check";
  } else if (!(al_truthy(xan_str_contains_p(al_str(al_tail(rc)), "runtime check")))) {
    return al_cat("check mode rejected the slot for another reason: ", al_str(al_tail(rc)));
  } else if (al_truthy(al_head(ru))) {
    return "an unguarded (values ...) accepted an unvalidated slot";
  } else {
    return nullptr;
  }
}

/// Test 22 (rev-1 R32): four more contract-mode and trap-model gaps, each verified OK before although it is unsound or
/// unguarded at runtime (live-verified at -O1/-O2/GC64K/alien-eval, see tests/regress/sol1_r21_contract_equiv.aln). An
/// opaque multi-value call bound inside a requires leaked its slots' fix61 facts (CRIT-1); dropping a guarded read of a
/// generic struct's concrete field or a (? T)/tuple field left no trap event (CRIT-2); generic struct/ADT constructors
/// and updaters skipped the contract guard check on concrete fields (HIGH-1); a guarded lambda (values ...) slot's
/// non-int re-check logged no trap event (MED-1). Each now fails closed for its intended reason.
// effects: !io
[[nodiscard]] AlVal xan_st_r32_contract_equiv() {
  const auto big_ok = "(if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0)";
  const auto mv_f = al_cat("(def id64 ((x i64)) -> i64 x) ", "(def f ((v (vec i64)) (n i64)) -> (values i64 i64) (requires (>= n 0)) (decreases n) ", "(if (= n 0) (values (id64 (vec-get-or v 0 0)) 0) (f v (- n 1)))) ", "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) ");
  const auto k_tl = al_cat(")) (decreases n) (ensures (= result 1)) (if (= n 0) ", big_ok, " (k v (- n 1))))");
  const auto kfail = "could not prove ensures in k";
  const auto gdecl = "(struct (G a) (v a) (n i64)) (struct (Gs a) (v a) (s str)) (data (D a) (C (x a) (n i64)) (E)) ";
  const auto cg = "Contract calls ";
  const auto bad = al_list(
    al_cons(al_cat(mv_f, "(bind (a b) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))", k_tl), kfail),
    al_cons(al_cat(mv_f, "(bind (a b) (f v 0) (>= a (+ (vec-get-or v 0 0) 0)))", k_tl), kfail),
    al_cons(al_cat(mv_f, "(bind ((a i64) (b i64)) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))", k_tl), kfail),
    al_cons(al_cat(mv_f, "(mv-let (a b) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))", k_tl), kfail),
    al_cons(al_cat(gdecl, "(def r ((xs (list i64))) -> i64 (requires (let ((q (make-G 1 (list-head-or xs 0)))) (= 1 1))) 0)"), al_cat(cg, "make-g ")),
    al_cons(al_cat(gdecl, "(def r ((xs (list i64)) (q (G i64))) -> i64 ", "(requires (let ((q2 (G-with-n q (list-head-or xs 0)))) (= 1 1))) 0)"), al_cat(cg, "g-with-n ")),
    al_cons(al_cat(gdecl, "(def r ((xs (list i64))) -> i64 (requires (let ((d (C 1 (list-head-or xs 0)))) (= 1 1))) 0)"), al_cat(cg, "c ")),
    al_cons(al_cat(gdecl, "(def r ((ss (list str))) -> i64 (requires (let ((q (make-Gs 1 (list-head-or ss \"\")))) (= 1 1))) 0)"), al_cat(cg, "make-gs ")),
    al_cons(al_cat(gdecl, "(def r ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ", "(ensures (let ((q (make-G 1 (list-head-or xs 0)))) (= 1 1))) (if (= n 0) 0 (r xs (- n 1))))"), al_cat(cg, "make-g "))
  );
  const auto good = al_list(
    al_cat("(def f ((v (vec i64)) (n i64)) -> (values i64 i64) (requires (>= n 0)) (decreases n) ", "(if (= n 0) (values 1 2) (f v (- n 1)))) ", "(def k ((v (vec i64)) (m i64)) -> i64 (requires (bind (a b) (f v 0) (= a m))) (ensures (= result m)) ", "(bind (a b) (f v 0) a))"),
    al_cat(gdecl, "(def r ((xs (list i64)) (m i64) (q (G i64))) -> i64 ", "(requires (let ((p (make-G (list-head-or xs 0) m)) (p2 (G-with-v q (list-head-or xs 0)))) (= 1 1))) 0)"),
    al_cat(gdecl, "(def r ((x i64) (q (G i64))) -> i64 (requires (and (> x 0) (< x 100) ", "(let ((p (make-G 1 x)) (p2 (G-with-n q x)) (d (C 2 x))) (= 1 1)))) (ensures (= result (+ x 0))) x)"),
    al_cat(gdecl, "(def r ((xs (list i64))) -> (G i64) (make-G 1 (list-head-or xs 0)))")
  );
  const auto eqv_decls = al_cat("(struct (G a) (v a) (n i64)) (struct (Gs a) (v a) (s str)) (struct (Gl a) (xs (list a))) ", "(struct mb (o (? i64)) (tp (tuple i64 i64))) (struct (Go a) (o (? a)) (b bool) (w any) (u a))");
  const auto acc = "runtime check ((acc";
  const auto eqv_bad = al_list(
    al_list(
      "(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))",
      "(def f ((g (G i64))) -> i64 0)",
      acc
    ),
    al_list(
      "(def f ((g (Gs i64))) -> i64 (let ((d (Gs-s g))) 0))",
      "(def f ((g (Gs i64))) -> i64 0)",
      acc
    ),
    al_list(
      "(def f ((g (Gl i64))) -> i64 (let ((d (Gl-xs g))) 0))",
      "(def f ((g (Gl i64))) -> i64 0)",
      acc
    ),
    al_list(
      "(def f ((p mb)) -> i64 (let ((d (mb-o p))) 0))",
      "(def f ((p mb)) -> i64 0)",
      acc
    ),
    al_list(
      "(def f ((p mb)) -> i64 (let ((d (mb-tp p))) 0))",
      "(def f ((p mb)) -> i64 0)",
      acc
    ),
    al_list(
      "(def f ((g (G i64))) -> i64 0)",
      "(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))",
      acc
    ),
    al_list(
      "(def f ((g (G i64))) -> i64 (let ((d (G-v g))) 0))",
      "(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))",
      acc
    )
  );
  const auto eqv_good = al_list(
    al_cons("(def f ((g (Go i64))) -> i64 (let ((d (Go-o g)) (e (Go-b g)) (w (Go-w g)) (u (Go-u g))) 0))", "(def f ((g (Go i64))) -> i64 0)"),
    al_cons("(def f ((g (G i64))) -> i64 (let ((d (G-n g))) (if (> d 0) 1 0)))", "(def f ((g (G i64))) -> i64 (let ((e (G-n g))) (if (> e 0) 1 0)))"),
    al_cons("(def f ((x i64)) -> i64 (let ((g (make-G 1 x))) (G-n g)))", "(def f ((x i64)) -> i64 (G-n (make-G 1 x)))"),
    al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G (+ x 1) 0)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) (+ x 1))"),
    al_cons(al_cat("(def f ((ss (list str))) -> (fn () (values i64 str)) ", "(lambda () -> (values i64 str) (values 1 (list-head-or ss \"\"))))"), al_cat("(def f ((ss (list str))) -> (fn () (values i64 str)) ", "(lambda () -> (values i64 str) (values (+ 0 1) (list-head-or ss \"\"))))"))
  );
  const auto bfail = xan_st_rejected_why(bad);
  const auto gr = xan_st_all_rejected_not(good, int64_t{0});
  const auto efail = xan_st_eqv_rejected_why(eqv_decls, eqv_bad);
  const auto egfail = xan_st_eqv_first_fail(eqv_decls, eqv_good);
  const auto mfail = xan_st_values_slot_events();
  const auto ok = al_and(
    al_is_null(bfail),
    [&]() -> AlVal {
      return al_and(
        al_head(gr),
        [&]() -> AlVal {
          return (al_is_null(efail) && al_is_null(egfail) && al_is_null(mfail));
        }
      );
    }
  );
  return xan_st_report(
    "r32-contract-equiv",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_cat("contract-mode leaks rejected=", al_str(xan_proper_list_len(bad)), "/", al_str(xan_proper_list_len(bad)), " accessor trap asymmetries rejected=", al_str(xan_proper_list_len(eqv_bad)), "/", al_str(xan_proper_list_len(eqv_bad)), " values-slot guard events=ok valid contracts verified=", al_str(xan_proper_list_len(good)), "/", al_str(xan_proper_list_len(good)), " valid equivalences proved=", al_str(xan_proper_list_len(eqv_good)), "/", al_str(xan_proper_list_len(eqv_good)));
      } else if (!al_is_null(bfail)) {
        return bfail;
      } else if (!al_truthy(al_head(gr))) {
        return al_cat("valid contract suite failed: ", al_str(al_tail(gr)));
      } else if (!al_is_null(efail)) {
        return efail;
      } else if (!al_is_null(egfail)) {
        return al_cat("valid equivalence failed: ", egfail);
      } else {
        return mfail;
      }
    }()
  );
}

/// HIGH-2 white-box check: an int-ok fact justifies exactly the read-backs of its constructor argument (the argument term
/// itself, an accessor applied directly to an smake of it, a derivation over such terms), never a term that a requires
/// equality made provably equal to the argument, nor an accessor on a receiver that is not an smake; and a check on such
/// a read-back, which can never trap, is not logged as a trap event. Nil on success, else the failure.
[[nodiscard]] AlVal xan_st_int_ok_readbacks() {
  const auto a1 = xan_st_alloc_fresh(xan_st_init(), std::vector<AlVal>{al_sym("var"), "x", al_sym("int")});
  const auto xid = al_head(a1);
  const auto a2 = xan_st_alloc_fresh(al_tail(a1), std::vector<AlVal>{al_sym("var"), "e", al_sym("int")});
  const auto eid = al_head(a2);
  const auto a3 = xan_st_alloc_fresh(
    al_tail(a2),
    std::vector<AlVal>{
      al_sym("var"),
      "p",
      al_list(al_sym("struct"), al_sym("g"), al_sym("int")),
    }
  );
  const auto pid = al_head(a3);
  const auto st0 = xan_st_add_ev_fact(
    xan_st_add_teq(al_tail(a3), xid, eid),
    al_sym("int-ok"),
    al_list(xid)
  );
  const auto cr = xan_st_int_const(st0, int64_t{0});
  const auto sm = xan_st_app(
    al_tail(cr),
    "smake:g",
    al_cons(al_sym("smake"), al_sym("g")),
    al_list(xid, al_head(cr)),
    al_list(al_sym("struct"), al_sym("g"), al_sym("int"))
  );
  const auto gv = xan_st_app(
    al_tail(sm),
    "sget:g:0",
    al_cons(al_sym("sget"), al_cons(al_sym("g"), int64_t{0})),
    al_list(al_head(sm)),
    al_sym("int")
  );
  const auto pv = xan_st_app(
    al_tail(gv),
    "sget:g:0",
    al_cons(al_sym("sget"), al_cons(al_sym("g"), int64_t{0})),
    al_list(pid),
    al_sym("int")
  );
  const auto ur = xan_st_alloc_cached(
    al_tail(pv),
    "utdarith:+:wb",
    std::vector<AlVal>{al_sym("var"), "__utd_arith", al_sym("int")}
  );
  const auto st = xan_st_add_ev_fact(al_tail(ur), al_sym("deriv"), al_list(al_head(ur), al_head(gv), xid));
  const auto nv = xan_st_event(st, al_sym("int"), al_list(al_head(gv)));
  const auto ne = xan_st_event(st, al_sym("int"), al_list(eid));
  const auto n0 = xan_proper_list_len(xan_st_evs(st));
  if (!(al_truthy(xan_ev_int_known_p(st, xid)))) {
    return "the validated constructor argument itself is not integer-known";
  } else if (!(al_truthy(xan_ev_int_known_p(st, al_head(gv))))) {
    return "an accessor read-back of a fresh smake argument is not integer-known";
  } else if (!(al_truthy(xan_ev_int_known_p(st, al_head(ur))))) {
    return "a derivation over read-backs is not integer-known";
  } else if (al_truthy(xan_ev_int_known_p(st, eid))) {
    return "a term equal to the argument only through a requires equality is integer-known";
  } else if (al_truthy(xan_ev_int_known_p(st, al_head(pv)))) {
    return "an accessor on a receiver that is not an smake is integer-known";
  } else if (!(al_truthy(al_head(nv)) && (xan_proper_list_len(xan_st_evs(al_tail(nv))) == n0))) {
    return "a vacuous integer check on a read-back was logged as a trap event";
  } else if (!(al_truthy(al_head(ne)) &&
    (xan_proper_list_len(xan_st_evs(al_tail(ne))) == al_fx_add(n0, int64_t{1})))) {
    return "a real integer check on an unvalidated term was not logged";
  } else {
    return nullptr;
  }
}

/// LOW-1 white-box check: a guarded lambda forwarding an opaque `(values str i64)` producer re-checks its slots like an
/// explicit `(values ...)` of them: normal mode logs exactly one (ret . "str") event, on the producer's (val-slot 0) term
/// (the term a bind of the producer binds), check mode demands it (failing closed on an empty log, passing on the bind
/// form's log), and an unguarded return rejects the unvalidated slot. Nil on success, else the failure.
[[nodiscard]] AlVal xan_st_values_forward_events() {
  const auto a1 = xan_st_alloc_fresh(xan_st_init(), std::vector<AlVal>{al_sym("var"), "e", al_sym("str")});
  const auto pr = xan_st_app(
    al_tail(a1),
    "fn:mk",
    al_cons(al_sym("fn"), al_sym("mk")),
    al_list(al_head(a1)),
    al_list(al_sym("values"), al_sym("str"), al_sym("int"))
  );
  const auto rid = al_head(pr);
  const auto st = al_tail(pr);
  const auto rk = al_list(al_sym("values"), xan_utd_kind(al_sym("str")), al_sym("int"));
  const auto ret_k = al_list(al_sym("values"), al_sym("str"), al_sym("int"));
  const auto bp = xan_vc_project_val_slots(rid, al_tail(rk), int64_t{0}, st, nullptr, nullptr);
  const auto slot0 = al_head(al_at_c<0>(bp));
  const auto rn = xan_vc_check_ret_value(rid, rk, ret_k, true, st, "forward test");
  const auto evs = al_if(al_truthy(al_head(rn)), [&]() { return xan_st_evs(al_tail(rn)); }, [&]() { return nullptr; });
  const auto rc = xan_vc_check_ret_value(
    rid,
    rk,
    ret_k,
    true,
    xan_st_with_evs(st, nullptr, true),
    "forward test"
  );
  const auto rb = xan_vc_check_values_ret_ranges(
    al_at_c<0>(bp),
    al_at_c<1>(bp),
    al_tail(ret_k),
    true,
    al_at_c<2>(bp),
    "bind test"
  );
  const auto rj = [&]() -> AlVal {
    if (al_truthy(al_head(rb))) {
      return xan_vc_check_ret_value(
        rid,
        rk,
        ret_k,
        true,
        xan_st_with_evs(al_tail(rb), xan_st_evs(al_tail(rb)), true),
        "forward test"
      );
    } else {
      return rb;
    }
  }();
  const auto ru = xan_vc_check_ret_value(rid, rk, ret_k, nullptr, st, "forward test");
  if (!al_truthy(al_head(rn))) {
    return al_cat("guarded forwarding of (values str i64) failed: ", al_str(al_tail(rn)));
  } else if (!((xan_proper_list_len(evs) == int64_t{1}) &&
    al_equal(al_at_c<0>(al_head(evs)), xan_ev_guard_kind(al_sym("str"))) &&
    al_equal(al_at_c<1>(al_head(evs)), al_list(slot0)))) {
    return al_cat("expected exactly one (ret . \"str\") event on the producer's slot-0 term, got ", al_str(evs));
  } else if (al_truthy(al_head(rc))) {
    return "check mode accepted an unjustified forwarded slot re-check";
  } else if (!(al_truthy(xan_str_contains_p(al_str(al_tail(rc)), "runtime check")))) {
    return al_cat("check mode rejected the forwarded slot for another reason: ", al_str(al_tail(rc)));
  } else if (!al_truthy(al_head(rj))) {
    return al_cat("the bind form's slot event did not justify the forwarded re-check: ", al_str(al_tail(rj)));
  } else if (al_truthy(al_head(ru))) {
    return "an unguarded return accepted a forwarded unvalidated slot";
  } else {
    return nullptr;
  }
}

/// Test 23 (rev-1 R34): three more contract-mode and trap-model gaps, each verified OK before although it is unsound at
/// runtime (live-verified at -O1/-O2/GC64K/alien-eval/a64, see tests/regress/sol4_r22_*.aln). A self-recursive, 5-deep or
/// otherwise opaque call inside a contract kept a validated result kind, so a (? i64) narrowing assumed fix61, a tuple
/// vec-len assumed the length and a guarded callee skipped the contract guard check (CRIT-1); a polymorphic parameter with
/// a concrete outer type, guarded at runtime, skipped that check (HIGH-1); a constructor call on a validated x made every
/// term a requires equality equated with x "integer-known" in --equiv-orig, and a check that merely re-reads x out of such a
/// constructor (it can never trap) counted as a trap event that justified one on such a term (HIGH-2). A guarded lambda
/// forwarding an opaque (values ...) now logs its slot guards like an explicit (values ...) (LOW-1). Each fails closed for
/// its intended reason.
// effects: !io
[[nodiscard]] AlVal xan_st_r34_contract_equiv() {
  const auto big_ok = "(if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0)";
  const auto id64 = "(def id64 ((x i64)) -> i64 x) ";
  const auto frec = al_cat(id64, "(def f ((v (vec i64)) (n i64)) -> (? i64) (requires (>= n 0)) (decreases n) ", "(if (= n 0) (id64 (vec-get-or v 0 0)) (f v (- n 1)))) ");
  const auto deep = al_cat(id64, "(def d5 ((v (vec i64))) -> (? i64) (id64 (vec-get-or v 0 0))) ", "(def d4 ((v (vec i64))) -> (? i64) (d5 v)) (def d3 ((v (vec i64))) -> (? i64) (d4 v)) ", "(def d2 ((v (vec i64))) -> (? i64) (d3 v)) (def d1 ((v (vec i64))) -> (? i64) (d2 v)) ");
  const auto k_hd = "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) ";
  const auto k_tl = al_cat(")) (decreases n) (ensures (= result 1)) (if (= n 0) ", big_ok, " (k v (- n 1))))");
  const auto kfail = "could not prove ensures in k";
  const auto cg = "Contract calls ";
  const auto pdecl = al_cat("(struct (G a) (v a) (n i64)) (def (h-list a) ((xs (list a))) -> i64 0) ", "(def (h-g a) ((g (G a))) -> i64 0) (def (h-vec a) ((v (vec a))) -> i64 0) ", "(def (h-map k v) ((m (map k v))) -> i64 0) (def (h-pair a b) ((p (pair a b))) -> i64 0) ", "(def (h-fn a b) ((f (fn (a) b))) -> i64 0) (def (h-any a) ((x a)) -> i64 0) ");
  const auto bad = al_list(
    al_cons(al_cat(frec, k_hd, "(let ((o (f v 0))) (and (not (null o)) (= o (+ (vec-get-or v 0 0) 0))))", k_tl), kfail),
    al_cons(al_cat(deep, k_hd, "(let ((o (d1 v))) (and (not (null o)) (= o (+ (vec-get-or v 0 0) 0))))", k_tl), kfail),
    al_cons(al_cat(frec, "(def unwrap0 ((o (? i64))) -> i64 (if (null o) 0 o)) ", k_hd, "(= (unwrap0 (f v 0)) (+ (vec-get-or v 0 0) 0))", k_tl), "Type mismatch in call to unwrap0"),
    al_cons(al_cat(id64, "(def f ((v (vec i64)) (n i64)) -> (tuple i64 i64) (requires (>= n 0)) (decreases n) ", "(if (= n 0) (vec (id64 (vec-get-or v 0 0)) 0) (f v (- n 1)))) ", "(def k ((v (vec i64)) (w (vec i64)) (n i64)) -> i64 ", "(requires (and (>= n 0) (= (vec-len (f v 0)) (vec-len w)))) (decreases n) (ensures (= result 1)) ", "(if (= n 0) (if (= (vec-len w) 2) 1 0) (k v w (- n 1))))"), "vec-len unsupported on type (utd"),
    al_cons(al_cat("(struct bx (a i64) (s str)) ", id64, "(def f ((v (vec i64)) (n i64)) -> bx (requires (>= n 0)) (decreases n) ", "(if (= n 0) (make-bx (id64 (vec-get-or v 0 0)) \"s\") (f v (- n 1)))) ", "(def use-bx ((p bx)) -> i64 (bx-a p)) ", k_hd, "(= (use-bx (f v 0)) (+ (vec-get-or v 0 0) 0))", k_tl), al_cat(cg, "use-bx ")),
    al_cons(al_cat(pdecl, "(def r ((v (vec (list i64)))) -> i64 (requires (= (h-list (vec-get-or v 0 nil)) 0)) 0)"), al_cat(cg, "h-list ")),
    al_cons(al_cat(pdecl, "(def r ((v (vec (G i64)))) -> i64 (requires (= (h-g (vec-get-or v 0 (make-G 1 2))) 0)) 0)"), al_cat(cg, "h-g ")),
    al_cons(al_cat(pdecl, "(def r ((xs (list (vec i64))) (d (vec i64))) -> i64 (requires (= (h-vec (list-head-or xs d)) 0)) 0)"), al_cat(cg, "h-vec ")),
    al_cons(al_cat(pdecl, "(def r ((xs (list (map i64 i64))) (d (map i64 i64))) -> i64 ", "(requires (= (h-map (list-head-or xs d)) 0)) 0)"), al_cat(cg, "h-map ")),
    al_cons(al_cat(pdecl, "(def r ((xs (list (pair i64 i64))) (d (pair i64 i64))) -> i64 ", "(requires (= (h-pair (list-head-or xs d)) 0)) 0)"), al_cat(cg, "h-pair ")),
    al_cons(al_cat(pdecl, "(def r ((xs (list (fn (i64) i64))) (d (fn (i64) i64))) -> i64 ", "(requires (= (h-fn (list-head-or xs d)) 0)) 0)"), al_cat(cg, "h-fn "))
  );
  const auto good = al_list(
    al_cat("(def s ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (decreases n) ", "(ensures (and (>= result 0) (<= result n))) (if (= n 0) 0 (+ 1 (s (- n 1))))) ", "(def u ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (ensures (and (= result (s n)) (>= result 0))) (s n))"),
    al_cat("(def fo ((v (vec i64)) (n i64)) -> (? i64) (requires (>= n 0)) (decreases n) (if (= n 0) nil (fo v (- n 1)))) ", "(def w ((v (vec i64))) -> i64 (requires (null (fo v 0))) (ensures (= result 1)) 1) ", "(def even ((n i64)) -> bool (requires (>= n 0)) (decreases n) (if (= n 0) t (if (= n 1) nil (even (- n 2))))) ", "(def ev2 ((n i64)) -> i64 (requires (and (>= n 0) (even n))) (ensures (>= result 0)) n)"),
    al_cat(pdecl, "(def r ((xs (list i64)) (vs (list (vec i64))) (d (vec i64))) -> i64 ", "(requires (and (= (h-any (list-head-or xs 0)) 0) (= (h-list xs) 0) (= (h-vec d) 0))) 0)")
  );
  const auto eqv_decls = "(data Sm (S0) (S1 (v i64))) (struct bx (a i64) (s str)) (struct (G a) (v a) (n i64))";
  const auto rq = "(requires (= x (+ (vec-get-or v 0 0) 0))) ";
  const auto rq_le = "(requires (and (<= x (+ (vec-get-or v 0 0) 0)) (<= (+ (vec-get-or v 0 0) 0) x))) ";
  const auto rq_m = "(requires (match m ((S1 q) (= q x)) ((S0) nil))) ";
  const auto fxv = "(def f ((x i64) (v (vec i64))) -> i64 ";
  const auto rci = "runtime check (int)";
  const auto eqv_bad = al_list(
    al_list(
      al_cat(fxv, rq, "(let ((w (S1 x)) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      al_cat(fxv, rq, "(let ((w (S1 x))) 1))"),
      rci
    ),
    al_list(
      al_cat(fxv, rq, "(let ((w (make-G 1 x))) (vec-get-or v 0 0)))"),
      al_cat(fxv, rq, "(let ((w (make-G 1 x))) x))"),
      "runtime check (fix)"
    ),
    al_list(
      al_cat(fxv, rq_le, "(let ((w (S1 x)) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      al_cat(fxv, rq_le, "(let ((w (S1 x))) 1))"),
      rci
    ),
    al_list(
      al_cat(fxv, "(requires (= x (vec-get-or v 0 0))) (let ((w (make-bx x \"s\")) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      al_cat(fxv, "(requires (= x (vec-get-or v 0 0))) (let ((w (make-bx x \"s\"))) 1))"),
      rci
    ),
    al_list(
      al_cat("(def f ((x i64) (m Sm)) -> i64 ", rq_m, "(let ((w (S1 x))) (match m ((S1 q) (- (+ q 1) q)) ((S0) 1))))"),
      al_cat("(def f ((x i64) (m Sm)) -> i64 ", rq_m, "(let ((w (S1 x))) (match m ((S1 q) 1) ((S0) 1))))"),
      rci
    ),
    al_list(
      al_cat(fxv, rq, "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      al_cat(fxv, rq, "(- (+ (G-v (make-G x 0)) 1) x))"),
      rci
    ),
    al_list(
      al_cat(fxv, rq, "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      al_cat(fxv, rq, "(match (S1 x) ((S1 q) (- (+ q 1) x)) ((S0) 1)))"),
      rci
    ),
    al_list(
      al_cat(fxv, rq, "(vec-get-or v 0 0))"),
      al_cat(fxv, rq, "(G-v (make-G x 0)))"),
      "runtime check (fix)"
    )
  );
  const auto eqv_good = al_list(
    al_cons(al_cat(fxv, rq, "(match (S1 x) ((S1 q) (+ q 0)) ((S0) 0)))"), al_cat(fxv, rq, "x)")),
    al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G x 0)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) x)"),
    al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (G-with-v (make-G 0 0) x)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) (let ((w (S1 x))) x))"),
    al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 x) ((S1 q) (mod (+ q q) 9)) ((S0) 1)))", "(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 x) ((S1 r) (+ (mod (+ r r) 9) 0)) ((S0) 1)))"),
    al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (G-v (make-G x 0)))", "(def f ((x i64)) -> i64 (requires (< x 100)) x)")
  );
  const auto bfail = xan_st_rejected_why(bad);
  const auto gr = xan_st_all_rejected_not(good, int64_t{0});
  const auto efail = xan_st_eqv_rejected_why(eqv_decls, eqv_bad);
  const auto egfail = xan_st_eqv_first_fail(eqv_decls, eqv_good);
  const auto ifail = xan_st_int_ok_readbacks();
  const auto vfail = xan_st_values_forward_events();
  const auto ok = al_and(
    al_is_null(bfail),
    [&]() -> AlVal {
      return al_and(
        al_head(gr),
        [&]() -> AlVal {
          return (al_is_null(efail) && al_is_null(egfail) && al_is_null(ifail) && al_is_null(vfail));
        }
      );
    }
  );
  return xan_st_report(
    "r34-contract-equiv",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_cat("contract call/param leaks rejected=", al_str(xan_proper_list_len(bad)), "/", al_str(xan_proper_list_len(bad)), " int-ok requires-equality justifications rejected=", al_str(xan_proper_list_len(eqv_bad)), "/", al_str(xan_proper_list_len(eqv_bad)), " int-ok read-backs=ok values-forward slot events=ok", " valid contracts verified=", al_str(xan_proper_list_len(good)), "/", al_str(xan_proper_list_len(good)), " valid equivalences proved=", al_str(xan_proper_list_len(eqv_good)), "/", al_str(xan_proper_list_len(eqv_good)));
      } else if (!al_is_null(bfail)) {
        return bfail;
      } else if (!al_truthy(al_head(gr))) {
        return al_cat("valid contract suite failed: ", al_str(al_tail(gr)));
      } else if (!al_is_null(efail)) {
        return efail;
      } else if (!al_is_null(egfail)) {
        return al_cat("valid equivalence failed: ", egfail);
      } else if (!al_is_null(ifail)) {
        return ifail;
      } else {
        return vfail;
      }
    }()
  );
}

/// Test 26 (Wave-T11): the exact unbounded `int`, the numeric `num` union, module-scoped traits and impls,
/// and traits v2 (`:super` supertraits, default methods and parameterized impls monomorphized on demand).
/// Every positive carries real kernel certificates,
/// every negative fails closed for its own stated reason, and the equivalence checker still sees through the
/// lowered impls. The headline obligations are that `int` carries no fix61 range (so `fx` ops on one are
/// refused and a 2^62 literal is a fine `int` but never an `i64`), that nothing narrows back out of `int` or
/// `num` without a proof, and that a module's trait is private unless the module exports it.
// effects: (!io !try)
[[nodiscard]] AlVal xan_st_t11_int_num_modtraits_v2() {
  const auto eqtr = al_cat("(trait (Eqv a) (eqp ((x a) (y a)) -> bool))", " (impl (Eqv i64) (def eqp ((x i64) (y i64)) -> bool (= x y)))");
  const auto ordtr = al_cat("(trait (Ordr a) :super (Eqv a)", " (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1))))", " (def le ((x a) (y a)) -> bool (<= (cmp x y) 0)))");
  const auto ordim = al_cat("(impl (Ordr i64)", " (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))");
  const auto modtr = al_cat("(module m (export f)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def f ((x i64)) -> i64 (cmp x x)))");
  const auto ptr = al_cat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))");
  const auto pim = al_cat(" (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))");
  const auto deepty = "(list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list i64))))))))))))))))))";
  const auto good = al_append(xan_st_t11_good_core(eqtr, ordtr, ordim, modtr, ptr, pim), xan_st_t11_good_containers(eqtr, ptr, pim));
  const auto bad = al_append(xan_st_t11_bad_core(eqtr, ordtr, modtr, ptr, pim, deepty), xan_st_t11_bad_redteam(ptr, pim));
  const auto gr = xan_st_all_rejected_not(good, int64_t{0});
  const auto br = xan_st_all_rejected(bad, int64_t{0});
  const auto cnt = xan_verify_source(al_cat(eqtr, ordtr, ordim, " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))", " (def usesame ((p i64)) -> bool (same p p))", " (def usele ((p i64) (q i64)) -> bool (le p q))"));
  const auto eq1 = xan_verify_opt_equiv("(def f ((x int)) -> int (+ x 0))", "(def f ((x int)) -> int x)");
  const auto eq2 = xan_verify_opt_equiv(
    al_cat(modtr, " (import m) (def h ((p i64)) -> i64 (+ (m/f p) 0))"),
    al_cat(modtr, " (import m) (def h ((p i64)) -> i64 (m/f p))")
  );
  const auto eq3 = xan_verify_opt_equiv(
    al_cat(eqtr, ordtr, ordim, " (def h ((p i64) (q i64)) -> bool (le p q))"),
    al_cat(eqtr, ordtr, ordim, " (def h ((p i64) (q i64)) -> bool (le p q))")
  );
  const auto eqb1 = xan_verify_opt_equiv(
    "(def f ((x int)) -> int (+ x 0))",
    "(def f ((x int)) -> int (+ x 1))"
  );
  const auto eqb2 = xan_verify_opt_equiv(
    al_cat(eqtr, ordtr, ordim, " (def h ((p i64) (q i64)) -> bool (le p q))"),
    al_cat(eqtr, "(trait (Ordr a) :super (Eqv a)", " (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1))))", " (def le ((x a) (y a)) -> bool (< (cmp x y) 0)))", ordim, " (def h ((p i64) (q i64)) -> bool (le p q))")
  );
  const auto eqb3 = xan_verify_opt_equiv(
    al_cat(modtr, " (import m) (def h ((p i64)) -> i64 (m/f p))"),
    al_cat("(module m (export f)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 1))", " (def f ((x i64)) -> i64 (cmp x x)))", " (import m) (def h ((p i64)) -> i64 (m/f p))")
  );
  const auto ok = al_and(
    al_head(gr),
    [&]() -> AlVal {
      return al_and(
        al_head(br),
        [&]() -> AlVal {
          return al_and(
            al_head(cnt),
            [&]() -> AlVal {
              return al_and(
                al_head(eq1),
                [&]() -> AlVal {
                  return al_and(
                    al_head(eq2),
                    [&]() -> AlVal {
                      return al_and(
                        al_head(eq3),
                        [&]() -> AlVal {
                          return (al_is_null(al_head(eqb1)) && al_is_null(al_head(eqb2)) && al_is_null(al_head(eqb3)));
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
  return xan_st_report(
    "t11-int-num-modtraits-v2",
    ok,
    [&]() -> AlVal {
      if (!al_truthy(al_head(gr))) {
        return al_cat("positive suite failed: ", al_str(al_tail(gr)));
      } else if (!al_truthy(al_head(br))) {
        return al_cat("negative suite failed: ", al_str(al_tail(br)));
      } else if (!al_truthy(al_head(cnt))) {
        return al_cat("counted positive failed: ", al_str(al_tail(cnt)));
      } else if (!al_truthy(al_head(eq1))) {
        return al_cat("int equivalence failed: ", al_str(al_tail(eq1)));
      } else if (!al_truthy(al_head(eq2))) {
        return al_cat("module-trait equivalence failed: ", al_str(al_tail(eq2)));
      } else if (!al_truthy(al_head(eq3))) {
        return al_cat("default-method equivalence failed: ", al_str(al_tail(eq3)));
      } else if (al_truthy(al_head(eqb1))) {
        return "a drifted exact-int body was accepted as equivalent";
      } else if (al_truthy(al_head(eqb2))) {
        return "a drifted default-method body was accepted as equivalent";
      } else if (al_truthy(al_head(eqb3))) {
        return "a drifted module impl was accepted as equivalent";
      } else {
        return al_cat("positive=", al_str(al_tail(gr)), " rejected=", al_str(al_tail(br)), "/", al_str(al_tail(br)), " defuns=", al_str(al_at_c<0>(al_tail(cnt))), " vcs=", al_str(al_at_c<3>(al_tail(cnt))), " kernel_certs=", al_str(al_at_c<4>(al_tail(cnt))), " equiv_valid=3/3 equiv_bad_rejected=3/3");
      }
    }()
  );
}

/// Wave-T11 positives, part 1: exact `int` arithmetic and widening, traits at `int`, module-scoped traits and
/// impls, `:super` bounds, default methods, and the first parameterized-impl monomorphizations.
// local
[[nodiscard]] AlVal xan_st_t11_good_core(auto eqtr, auto ordtr, auto ordim, auto modtr, auto ptr, auto pim) {
  return al_list(
    "(def sq ((x int)) -> int (ensures (= result (* x x))) (* x x))",
    "(def addx ((x int) (y int)) -> int (+ x y))",
    "(def big () -> int 4611686018427387904)",
    "(def pos ((x int)) -> bool (> x 0))",
    "(def m0 ((x int)) -> int (match x (0 1) (_ (* x 2))))",
    "(def wid ((x i64)) -> int x)",
    "(def widn ((x i64)) -> num x)",
    "(def widi ((x int)) -> num x)",
    "(def keeps ((x i64)) -> int (requires (and (>= x 0) (<= x 10))) (fx+ x 1))",
    "(def passn ((x num)) -> num x)",
    "(def opti ((x (? int))) -> int (if (null x) 0 x))",
    "(struct Rec (v int) (n i64)) (def getv ((r Rec)) -> int (Rec-v r))",
    al_cat("(trait (Tg c) (tg ((x c)) -> i64))", " (impl (Tg int) (def tg ((x int)) -> i64 (cond ((< x 0) -1) (t 1))))", " (def useit ((p int)) -> i64 (tg p))"),
    modtr,
    al_cat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (module m (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
    al_cat("(module m (export f)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def- (mx (a Ordr)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def f ((x i64)) -> i64 (mx x x)))"),
    al_cat("(module m (export Ordr cmp)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))", " (module n (import m) (export h) (def h ((x i64)) -> i64 (cmp x x)))"),
    al_cat(eqtr, ordtr, ordim, " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))", " (def usesame ((p i64)) -> bool (same p p))"),
    al_cat(eqtr, ordtr, ordim, " (def usele ((p i64) (q i64)) -> bool (le p q))"),
    al_cat(eqtr, ordtr, " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0) (def le ((x i64) (y i64)) -> bool t))", " (def usele ((p i64) (q i64)) -> bool (le p q))"),
    al_cat("(module m (export f)", " (trait (Eqv a) (eqp ((x a) (y a)) -> bool))", " (trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64)", "   (def ne ((x a) (y a)) -> bool (not (eqp x y))))", " (impl (Eqv i64) (def eqp ((x i64) (y i64)) -> bool (= x y)))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def f ((p i64) (q i64)) -> bool (ne p q)))"),
    al_cat(eqtr, "(trait (Ordr a) :super ((Eqv a)) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))", " (def usesame ((p i64)) -> bool (same p p))"),
    al_cat(ptr, " (impl (Ordr (list i64)) (def cmp ((x (list i64)) (y (list i64))) -> i64 0))", " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    al_cat(ptr, pim, " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    al_cat(ptr, pim, " (def h ((xs (list (list i64)))) -> i64 (cmp xs xs))"),
    al_cat(ptr, pim, " (def h ((xs (list i64)) (n i64)) -> i64 (+ (cmp xs xs) (cmp n n)))"),
    al_cat(ptr, " (impl (Ordr str) (def cmp ((x str) (y str)) -> i64 0))", " (impl ((a Ordr) (b Ordr)) (Ordr (pair a b))", "  (def cmp ((x (pair a b)) (y (pair a b))) -> i64 7))", " (def h ((p (pair i64 str))) -> i64 (cmp p p))"),
    al_cat("(struct Score (tag str) (pts i64))", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64", "   (ensures (and (>= result -1) (<= result 1)))))", " (impl (Ordr Score) (def cmp ((x Score) (y Score)) -> i64 0))", " (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))", " (def h ((xs (list Score))) -> i64 (cmp xs xs))"),
    al_cat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr int)", "  (def cmp ((x int) (y int)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))", pim, " (def h ((xs (list int))) -> i64 (cmp xs xs))")
  );
}

/// Wave-T11 positives, part 2: constrained generics at container instances, supertrait chains over parameterized
/// impls, and the red-team and review-finding programs that must still verify.
// local
[[nodiscard]] AlVal xan_st_t11_good_containers(auto eqtr, auto ptr, auto pim) {
  return al_list(
    al_cat(ptr, pim, " (def (mx (c Ordr)) ((x c) (y c)) -> i64 (cmp x y))", " (def h ((xs (list i64))) -> i64 (mx xs xs))"),
    al_cat("(module m (export f)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))", " (def f ((xs (list i64))) -> i64 (cmp xs xs)))"),
    al_cat(eqtr, "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl ((a Eqv)) (Eqv (list a))", "  (def eqp ((x (list a)) (y (list a))) -> bool (null x)))", pim, " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    "(def f ((x int)) -> int (+ x x)) (def g ((x i64) (y int)) -> int (+ x y))",
    al_cat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64)", "  (def le ((x a) (y a)) -> bool (<= (cmp x y) 0)))", " (impl (Ordr (list i64))", "  (def cmp ((x (list i64)) (y (list i64))) -> i64 0))", " (def h ((xs (list i64))) -> bool (le xs xs))"),
    al_cat(ptr, " (module m (export f)", "  (def (f (a Ordr)) ((x a) (y a)) -> i64 (cmp x y)))"),
    al_cat("(module m (export Ordr cmp)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))", " (import m) (struct Bx (w i64))", " (impl (m/Ordr Bx) (def cmp ((x Bx) (y Bx)) -> i64 0))", " (def h ((b Bx)) -> i64 (cmp b b))"),
    al_cat("(module m (export Ordr)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64)", "  (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0)))))", " (import m) (def h ((p i64)) -> i64 (cmp p p))"),
    al_cat("(trait (Dbl a) (sq ((x a)) -> a))", " (impl (Dbl int) (def sq ((x int)) -> int (* x x)))", " (def main () -> int (sq 1000000000000000000000000))"),
    "(def f ((x int)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
    "(def f ((x num)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
    "(def f ((x int)) -> bool (fixnump x))",
    "(def f ((x int)) -> i64 (if (and (fixnump x) (fx> x 0)) (fx- x 1) 0))",
    "(def f ((x int)) -> (i64 (>= result 0)) (if (fixnump x) (if (fx>= x 0) x 0) 0))",
    al_cat("(trait (Ab a) (v ((x a)) -> i64)", " (def absv ((x a)) -> (i64 (>= result 0))", "  (let ((n (v x))) (if (fx>= n 0) n 0))))", " (impl (Ab i64) (def v ((x i64)) -> i64 x))", " (def g ((p i64)) -> i64 (absv p))"),
    al_cat("(trait (Sc a) (sc ((x a)) -> (i64 (>= result 0))))", " (impl (Sc i64) (def sc ((x i64)) -> (i64 (>= result 0)) 1))", " (def g ((p i64)) -> i64 (sc p))"),
    al_cat("(trait (Sc a) (sc ((x a) (y i64)) -> i64))", " (impl (Sc i64)", "  (def sc ((x i64 (and (>= x 0) (<= x 10))) (y i64 (and (> y 0) (< y 10)))) -> i64 (fx+ x y)))", " (def g ((p i64)) -> i64 (requires (and (>= p 0) (<= p 10))) (sc p 1))"),
    "(struct Num (v int)) (def f ((n Num)) -> int (Num-v n))",
    "(type Num i64) (def f ((n Num)) -> i64 n)",
    "(data Num (Small (v i64)) (Big (v int))) (def f ((n Num)) -> i64 (match n ((Small v) 0) ((Big v) 1)))",
    al_cat("(trait (Num a) (nv ((x a)) -> i64))", " (impl (Num i64) (def nv ((x i64)) -> i64 x))", " (def g ((p i64)) -> i64 (nv p))"),
    "(def f ((x num)) -> num x)"
  );
}

/// Wave-T11 negatives, part 1: fixnum-only operators and narrowing out of `int`/`num`, unmodelled `num` and `f64`
/// impl types, module trait privacy, supertrait and default-method obligations, and parameterized-impl errors.
// local
[[nodiscard]] AlVal xan_st_t11_bad_core(auto eqtr, auto ordtr, auto modtr, auto ptr, auto pim, auto deepty) {
  return al_list(
    "(def f ((x int)) -> int (fx+ x 1))",
    "(def f ((x int) (y int)) -> int (fx* x y))",
    "(def f ((x int) (y int)) -> bool (fx< x y))",
    "(def f ((x int)) -> int (fxshl x 2))",
    "(def f ((x int)) -> i64 x)",
    "(def f ((x num)) -> i64 x)",
    "(def f ((x num)) -> int x)",
    "(def f ((x int)) -> i64 (requires (and (>= x 0) (<= x 10))) x)",
    "(def big () -> i64 4611686018427387904)",
    "(def f ((v (vec i64)) (i int)) -> i64 (requires (and (>= i 0) (< i (len v)))) (vec-ref v i))",
    "(def f ((x num) (y num)) -> num (+ x y))",
    "(def f ((x num) (y num)) -> bool (< x y))",
    "(def f ((x num) (y num)) -> bool (= x y))",
    "(def f ((x (or i64 int))) -> int (+ x 0))",
    "(trait (Tg c) (tg ((x c)) -> i64)) (impl (Tg num) (def tg ((x num)) -> i64 0))",
    "(trait (Tg c) (tg ((x c)) -> i64)) (impl (Tg f64) (def tg ((x f64)) -> i64 0))",
    al_cat(modtr, " (module n (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
    al_cat("(module m (export f) (trait (Int a) (cm ((x a)) -> i64))", " (impl (Int i64) (def cm ((x i64)) -> i64 0)) (def f ((x i64)) -> i64 (cm x)))"),
    al_cat("(module m (export f)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64) (eqp ((x a) (y a)) -> bool))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def f ((x i64)) -> i64 (cmp x x)))"),
    "(trait (Ordr a) :super (Nope a) (cmp ((x a) (y a)) -> i64))",
    "(trait (Ordr a) :super (Ordr a) (cmp ((x a) (y a)) -> i64))",
    al_cat(eqtr, "(trait (Ordr a) :super (Eqv b) (cmp ((x a) (y a)) -> i64))"),
    al_cat(eqtr, "(trait (Ordr a) :super ((Eqv a) (Eqv a)) (cmp ((x a) (y a)) -> i64))"),
    al_cat("(trait (Eqv a) (eqp ((x a) (y a)) -> bool))", " (trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def u ((p i64)) -> i64 (cmp p p))"),
    al_cat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64", "   (ensures (and (>= result -1) (<= result 1))))", "  (def dbl ((x a) (y a)) -> i64 (ensures (>= result 0)) (cmp x y)))", " (impl (Ordr i64)", "  (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))"),
    al_cat(eqtr, "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64)", "  (shw ((x a)) -> str))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
    al_cat(eqtr, ordtr, " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)", "  (def zz ((x i64) (y i64)) -> bool t))"),
    al_cat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))", pim, " (def h ((xs (list str))) -> i64 (cmp xs xs))"),
    al_cat(ptr, pim, " (impl ((b Ordr)) (Ordr (list b)) (def cmp ((x (list b)) (y (list b))) -> i64 1))"),
    al_cat(ptr, pim, " (def h ((xs ", deepty, ")) -> i64 (cmp xs xs))"),
    al_cat(eqtr, "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", pim, " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    al_cat(ptr, " (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 (ensures (>= result 1)) 0))", " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    al_cat(ptr, " (impl ((a Ordr)) (Ordr a) (def cmp ((x a) (y a)) -> i64 0))"),
    al_cat(ptr, " (impl ((a Ordr) (b Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 0))"),
    al_cat(ptr, " (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> str !io 0))", " (def h ((n i64)) -> i64 n)"),
    al_cat(ptr, " (impl ((a Ordr)) (Ordr (list a))", "  (def zzz ((x (list a)) (y (list a))) -> i64 0))", " (def h ((n i64)) -> i64 n)"),
    al_cat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64) (shw ((x a)) -> str))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)", "  (def shw ((x i64)) -> str \"i\"))", " (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 0))", " (def h ((n i64)) -> i64 n)")
  );
}

/// Wave-T11 negatives, part 2: the red-team regressions and adversarial-review findings, each a verified-OK false
/// pass before this wave, which must now fail closed.
// local
[[nodiscard]] AlVal xan_st_t11_bad_redteam(auto ptr, auto pim) {
  return al_list(
    "(data Bxx (Mkx (v int))) (def f ((b Bxx)) -> i64 (match b ((Mkx v) (+ v v))))",
    "(def f ((x int)) -> i64 (let (((y i64) (+ x 0))) y))",
    "(struct ISx (n i64) (s str)) (def f ((x int)) -> ISx (make-ISx (+ x x) \"a\"))",
    al_cat("(def (id-rec a) ((n i64) (x a)) -> a (requires (>= n 0)) (decreases n)", "  (if (= n 0) x (id-rec (- n 1) x)))", " (def f ((x int)) -> i64 (ensures (<= result 1152921504606846975))", "  (+ (id-rec 0 x) (id-rec 0 x)))"),
    al_cat("(trait (Tgx a) (tgx ((x a)) -> i64))", " (impl (Tgx int) (def tgx ((x int)) -> i64 1))", " (impl (Tgx integer) (def tgx ((x integer)) -> i64 2))", " (def f ((x int)) -> i64 (ensures (= result 3)) (+ (tgx x) (tgx x)))"),
    "(def f ((x i64)) -> i64 (let (((y num) x)) (fx+ y 0)))",
    "(def f ((x i64)) -> i64 (bind ((y num)) (values x) (fx+ y 0)))",
    "(def f ((x i64)) -> i64 (let (((y int) x)) (fx+ y 0)))",
    al_cat("(module m (export f)", " (trait (Sec a) (sec ((x a)) -> i64))", " (impl (Sec i64) (def sec ((x i64)) -> i64 42))", " (def f ((x i64)) -> i64 (sec x)))", " (def g ((s i64)) -> i64 (m__sec s))"),
    al_cat(ptr, " (impl (Ordr (list i64))", "  (def cmp ((x (list i64)) (y (list i64))) -> i64 1))", pim, " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    al_cat("(module m (export Ordr cmp)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))", " (import m) (struct Bx (w i64))", " (impl (m/Ordr Bx) (def m/cmp ((x Bx) (y Bx)) -> i64 0))", " (def h ((b Bx)) -> i64 (cmp b b))"),
    "(def f ((x int)) -> i64 (if (fixnump x) 0 (fx+ x 0)))",
    "(def f ((x int)) -> i64 (if (not (fixnump x)) (fx+ x 0) 0))",
    "(def f ((x int) (b bool)) -> i64 (if b (fx+ x 0) 0))",
    "(def fixnump ((y int)) -> bool t) (def f ((x int)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
    "(def f ((x num)) -> i64 (if (fixnump x) 0 (fx+ x 0)))",
    al_cat("(trait (Dbl a) (sq ((x a)) -> a))", " (impl (Dbl i64) (def sq ((x i64)) -> i64 (fx* x x)))", " (def main () -> i64 (sq 1000000000000000000000000))"),
    al_cat("(trait (Ab a) (v ((x a)) -> i64) (def absv ((x a)) -> (i64 (>= result 0)) (fx- 0 1)))", " (impl (Ab i64) (def v ((x i64)) -> i64 x))", " (def g ((p i64)) -> i64 (absv p))"),
    al_cat("(trait (Sc a) (sc ((x a) (y i64)) -> i64))", " (impl (Sc i64)", "  (def sc ((x i64 (and (>= x 0) (<= x 10))) (y i64 (and (> y 0) (< y 10)))) -> i64 (fx+ x y)))", " (def g ((p i64)) -> i64 (sc p 1))"),
    "(trait (Ord num) (cmp ((x num)) -> i64)) (def f ((p i64)) -> i64 1)",
    "(trait (Ord number) (cmp ((x number)) -> i64)) (def f ((p i64)) -> i64 1)",
    al_cat("(trait (Shw a) (shw ((x a)) -> i64)) (impl (Shw i64) (def shw ((x i64)) -> i64 0))", " (def (pick (num Shw)) ((x num)) -> i64 (shw x)) (def g ((p i64)) -> i64 (pick p))"),
    al_cat("(trait (Shw a) (shw ((x a)) -> i64)) (impl (Shw i64) (def shw ((x i64)) -> i64 0))", " (impl ((num Shw)) (Shw (list num)) (def shw ((x (list num))) -> i64 1))", " (def g ((p (list i64))) -> i64 (shw p))")
  );
}

/// Build a nested Alien source fragment `pre` repeated `n` times around `core` with `suf` repeated `n` times.
// local
[[nodiscard]] std::string xan_st_nest_src(std::string pre, int64_t n, std::string core, std::string suf, std::vector<std::string> ps, std::vector<std::string> ss) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(xan_append_fast(ps, al_cons(core, ss)));
  } else {
    return xan_st_nest_src(
      pre,
      al_fx_sub(n, int64_t{1}),
      core,
      suf,
      al_cons(pre, ps),
      al_cons(suf, ss)
    );
  }
}

/// Verify deep `(cons 1 ...)`, `(and ...)`, and `(if ...)` chains discharge kernel-certified VCs without O(N^3) blowup.
// effects: !io
[[nodiscard]] bool xan_st_deep_vc_scaling() {
  const auto s_cons = al_cat("(def f () -> (list i64) ", xan_st_nest_src("(cons 1 ", int64_t{300}, "nil", ")", {}, {}), ")");
  const auto s_and = al_cat("(def f ((x i64)) -> bool (requires (fx> x 0)) ", xan_st_nest_src("(and (fx> x 0) ", int64_t{600}, "t", ")", {}, {}), ")");
  const auto s_if = al_cat("(def f ((x i64)) -> i64 (requires (fx>= x 0)) ", xan_st_nest_src("(if (fx> x 0) 1 ", int64_t{600}, "0", ")", {}, {}), ")");
  const auto r_cons = xan_verify_source(s_cons);
  const auto r_and = xan_verify_source(s_and);
  const auto r_if = xan_verify_source(s_if);
  const auto ok = al_and(
    al_head(r_cons),
    [&]() -> AlVal {
      return al_and(al_head(r_and), [&]() -> AlVal { return al_head(r_if); });
    }
  );
  (void)(al_print(al_cat((al_truthy(ok) ? "[PASS] " : "[FAIL] "), "deep-vc-scaling -- cons=300 and=600 if=600 kernel-certified ok")));
  return al_truthy(ok);
}

