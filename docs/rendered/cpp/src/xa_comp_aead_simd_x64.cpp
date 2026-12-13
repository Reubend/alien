// [Alien pure view (cpp) | 342 fns, 0 structs | 0 effectful]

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
inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }
template <typename A, typename B> inline auto al_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {
    return static_cast<double>(a) / static_cast<double>(b);
  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("division by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return static_cast<int64_t>(-9223372036854775807LL - 1);
    const int64_t q = x / y, r = x % y;
    return (r != 0 && ((x < 0) != (y < 0))) ? (q - 1) : q;
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_mod(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("modulo by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return int64_t{0};
    const int64_t m = x % y;
    return (m != 0 && ((m < 0) != (y < 0))) ? (m + y) : m;
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
  } else { (void)a; (void)b; return AlVal{}; }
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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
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

[[nodiscard]] AlVal xa_simd_p5_bcast_r8(auto acc, auto li);
[[nodiscard]] AlVal xa_simd_p5_bcast_s8(auto acc, auto li);
[[nodiscard]] AlVal xa_simd_p5_ld_r1(auto acc, auto li);
[[nodiscard]] AlVal xa_simd_cc16_ld(auto acc);
[[nodiscard]] AlVal xa_simd_cc16_fin(auto acc, auto ks);
[[nodiscard]] AlVal xa_simd_g1_init(auto acc, auto cslot, auto off);
[[nodiscard]] AlVal xa_simd_g1_dround(auto acc, auto off);
[[nodiscard]] AlVal xa_simd_g1_fin(auto acc, auto cslot, auto off);
[[nodiscard]] AlVal xa_simd_merge2(auto acc, auto r, auto v);
[[nodiscard]] AlVal xa_simd_ifma_bcast_lp(auto acc, auto base, auto li);
[[nodiscard]] AlVal xa_simd_cc16_mid(auto acc);
[[nodiscard]] AlVal xa_simd_cc16_otk(auto acc, auto base, auto disp);
[[nodiscard]] AlVal xa_simd_cc16_aadio(auto acc, auto p);
[[nodiscard]] AlVal xa_simd_cc16_io(auto acc);
[[nodiscard]] AlVal xa_simd_cc16_ifma_b0(auto acc, auto p, auto ks);
[[nodiscard]] AlVal xa_simd_cc16_more(auto acc, auto lbl);
[[nodiscard]] AlVal xa_simd_ks_tail(auto acc, auto p, auto rem, auto ks, auto done);
[[nodiscard]] AlVal xa_simd_push_n(auto acc, auto xs, auto n);
[[nodiscard]] AlVal xa_simd_vx(auto acc, auto l, auto pp, auto mm, auto w, auto v, auto opc, auto reg, auto rm, auto imm);
[[nodiscard]] AlVal xa_simd_vxm(auto acc, auto l, auto pp, auto mm, auto w, auto v, auto opc, auto reg, auto base, auto disp, auto imm);
[[nodiscard]] AlVal xa_simd_vy_ld(auto acc, auto y, auto base, auto disp);
[[nodiscard]] AlVal xa_simd_vy_st(auto acc, auto base, auto disp, auto y);
[[nodiscard]] AlVal xa_simd_vy_xor(auto acc, auto dst, auto a, auto b);
[[nodiscard]] AlVal xa_simd_vy_addq(auto acc, auto dst, auto a, auto b);
[[nodiscard]] AlVal xa_simd_vy_srlq(auto acc, auto dst, auto src, auto imm);
[[nodiscard]] AlVal xa_simd_vy_wipe(auto acc, auto off, auto n);

// local
[[nodiscard]] AlVal xa_simd_bytes_loop(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_simd_bytes_loop(al_tail(bs), al_cons(al_bytes_byte(al_head(bs)), acc));
  }
}

// local
[[nodiscard]] AlVal xa_simd_emit(auto acc, auto bs) {
  return xa_asm(acc, ascii(xa_simd_bytes_loop(bs, nullptr)));
}

// local
[[nodiscard]] AlVal xa_simd_le_loop(auto v, auto n, auto acc) {
  if (n == int64_t{0}) {
    return al_reverse(acc);
  } else {
    return xa_simd_le_loop(
      al_shr(v, int64_t{8}),
      (n - int64_t{1}),
      al_cons((v & int64_t{255}), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_simd_le(auto v, auto n) {
  return xa_simd_le_loop(v, n, nullptr);
}

// local
[[nodiscard]] AlVal xa_simd_modrm(auto reg, auto rm) {
  return (int64_t{192} + (al_mod(reg, int64_t{8}) * int64_t{8}) + al_mod(rm, int64_t{8}));
}

// local
[[nodiscard]] AlVal xa_simd_memopn(auto reg, auto base, auto disp, auto sc) {
  const auto r = al_mod(reg, int64_t{8});
  const auto b = al_mod(base, int64_t{8});
  const auto sib = al_if((b == int64_t{4}), [&]() { return sexp(int64_t{36}); }, [&]() { return nullptr; });
  const auto sd = al_div(disp, sc);
  if ((disp == int64_t{0}) && (!(b == int64_t{5}))) {
    return al_cons(((r * int64_t{8}) + b), sib);
  } else if (((sd * sc) == disp) && (sd >= int64_t{-128}) && (sd <= int64_t{127})) {
    return al_cons((int64_t{64} + (r * int64_t{8}) + b), al_append(sib, al_list((sd & int64_t{255}))));
  } else {
    return al_cons((int64_t{128} + (r * int64_t{8}) + b), al_append(sib, xa_simd_le(disp, int64_t{4})));
  }
}

// local
[[nodiscard]] AlVal xa_simd_memop(auto reg, auto base, auto disp) {
  return xa_simd_memopn(reg, base, disp, int64_t{1});
}

// local
[[nodiscard]] AlVal xa_simd_rex(auto reg, auto rm) {
  return (int64_t{64} + ((reg >= int64_t{8}) ? int64_t{4} : int64_t{0}) + ((rm >= int64_t{8}) ? int64_t{1} : int64_t{0}));
}

// local
[[nodiscard]] AlVal xa_simd_gm(auto acc, auto opcs, auto reg, auto base, auto disp, auto tail) {
  const auto rx = (int64_t{72} + ((reg >= int64_t{8}) ? int64_t{4} : int64_t{0}) + ((base >= int64_t{8}) ? int64_t{1} : int64_t{0}));
  return xa_simd_emit(
    acc,
    al_cons(rx, al_append(opcs, al_append(xa_simd_memop(reg, base, disp), tail)))
  );
}

// local
[[nodiscard]] AlVal xa_simd_ldq(auto acc, auto r, auto base, auto disp) {
  return xa_simd_gm(acc, sexp(int64_t{139}), r, base, disp, nullptr);
}

// local
[[nodiscard]] AlVal xa_simd_stq(auto acc, auto base, auto disp, auto r) {
  return xa_simd_gm(acc, sexp(int64_t{137}), r, base, disp, nullptr);
}

// local
[[nodiscard]] AlVal xa_simd_addq_m(auto acc, auto r, auto base, auto disp) {
  return xa_simd_gm(acc, sexp(int64_t{3}), r, base, disp, nullptr);
}

// local
[[nodiscard]] AlVal xa_simd_adcq_m(auto acc, auto r, auto base, auto disp) {
  return xa_simd_gm(acc, sexp(int64_t{19}), r, base, disp, nullptr);
}

// local
[[nodiscard]] AlVal xa_simd_xorq_m(auto acc, auto r, auto base, auto disp) {
  return xa_simd_gm(acc, sexp(int64_t{51}), r, base, disp, nullptr);
}

// local
[[nodiscard]] AlVal xa_simd_imulq_m(auto acc, auto r, auto base, auto disp) {
  return xa_simd_gm(acc, sexp(int64_t{15}, int64_t{175}), r, base, disp, nullptr);
}

// local
[[nodiscard]] AlVal xa_simd_adc_ri8(auto acc, auto r, auto imm) {
  return xa_simd_emit(
    acc,
    al_list(
      (int64_t{72} + ((r >= int64_t{8}) ? int64_t{1} : int64_t{0})),
      int64_t{131},
      (int64_t{208} + al_mod(r, int64_t{8})),
      (imm & int64_t{255})
    )
  );
}

// local
[[nodiscard]] AlVal xa_simd_store_u32s(auto acc, auto tmp, auto off, auto ws) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    return xa_simd_store_u32s(
      xa_asm(acc, mov_ri(tmp, al_head(ws)), mov_mr32(int64_t{4}, off, tmp)),
      tmp,
      (off + int64_t{4}),
      al_tail(ws)
    );
  }
}

/// EVEX prefix bytes (62 P0 P1 P2, unmasked, no broadcast) for vector length `ll` (0 xmm, 1 ymm, 2 zmm).
// local
[[nodiscard]] AlVal xa_simd_evp(auto ll, auto pp, auto mm, auto w, auto v, auto reg, auto rm, auto mem) {
  return al_list(
    int64_t{98},
    ((((reg & int64_t{8}) == int64_t{0}) ? int64_t{128} : int64_t{0}) + ((al_truthy(mem) || (rm < int64_t{16})) ? int64_t{64} : int64_t{0}) + (((rm & int64_t{8}) == int64_t{0}) ? int64_t{32} : int64_t{0}) + ((reg < int64_t{16}) ? int64_t{16} : int64_t{0}) + mm),
    ((w * int64_t{128}) + ((int64_t{15} - (v & int64_t{15})) * int64_t{8}) + int64_t{4} + pp),
    ((ll * int64_t{32}) + ((v < int64_t{16}) ? int64_t{8} : int64_t{0}))
  );
}

// local
[[nodiscard]] AlVal xa_simd_ev(auto acc, auto ll, auto pp, auto mm, auto w, auto v, auto opc, auto reg, auto rm, auto imm) {
  return xa_simd_emit(
    acc,
    al_append(xa_simd_evp(ll, pp, mm, w, v, reg, rm, nullptr), al_cons(opc, al_cons(xa_simd_modrm(reg, rm), al_if((imm < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(imm); }))))
  );
}

// local
[[nodiscard]] AlVal xa_simd_evm(auto acc, auto ll, auto pp, auto mm, auto w, auto v, auto opc, auto reg, auto base, auto disp, auto n, auto imm) {
  return xa_simd_emit(
    acc,
    al_append(xa_simd_evp(ll, pp, mm, w, v, reg, base, true), al_cons(opc, al_append(xa_simd_memopn(reg, base, disp, n), al_if((imm < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(imm); }))))
  );
}

/// ZMM (512-bit) EVEX helpers.
// local
[[nodiscard]] AlVal xa_simd_z3(auto acc, auto mm, auto w, auto opc, auto dst, auto a, auto b, auto imm) {
  return xa_simd_ev(acc, int64_t{2}, int64_t{1}, mm, w, a, opc, dst, b, imm);
}

// local
[[nodiscard]] AlVal xa_simd_zld(auto acc, auto z, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{111},
    z,
    base,
    disp,
    int64_t{64},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_zst(auto acc, auto base, auto disp, auto z) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{127},
    z,
    base,
    disp,
    int64_t{64},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_zxor(auto acc, auto dst, auto a, auto b) {
  return xa_simd_z3(acc, int64_t{1}, int64_t{0}, int64_t{239}, dst, a, b, int64_t{-1});
}

// local
[[nodiscard]] AlVal xa_simd_zxorm(auto acc, auto dst, auto a, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{239},
    dst,
    base,
    disp,
    int64_t{64},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_zaddd(auto acc, auto dst, auto a, auto b) {
  return xa_simd_z3(acc, int64_t{1}, int64_t{0}, int64_t{254}, dst, a, b, int64_t{-1});
}

// local
[[nodiscard]] AlVal xa_simd_zadddm(auto acc, auto dst, auto a, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{254},
    dst,
    base,
    disp,
    int64_t{64},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_zprold(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    dst,
    int64_t{114},
    int64_t{1},
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_zpshufd(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{112},
    dst,
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_zshuf64(auto acc, auto dst, auto a, auto b, auto imm) {
  return xa_simd_z3(acc, int64_t{3}, int64_t{1}, int64_t{67}, dst, a, b, imm);
}

// local
[[nodiscard]] AlVal xa_simd_zpunpckldq(auto acc, auto dst, auto a, auto b) {
  return xa_simd_z3(acc, int64_t{1}, int64_t{0}, int64_t{98}, dst, a, b, int64_t{-1});
}

// local
[[nodiscard]] AlVal xa_simd_zpunpckhdq(auto acc, auto dst, auto a, auto b) {
  return xa_simd_z3(acc, int64_t{1}, int64_t{0}, int64_t{106}, dst, a, b, int64_t{-1});
}

// local
[[nodiscard]] AlVal xa_simd_zbcast(auto acc, auto z, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{90},
    z,
    base,
    disp,
    int64_t{16},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_zbcastd(auto acc, auto z, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{88},
    z,
    base,
    disp,
    int64_t{4},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_zbcastq(auto acc, auto z, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{89},
    z,
    base,
    disp,
    int64_t{8},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_zbcastqr(auto acc, auto z, auto x) {
  return xa_simd_ev(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{89},
    z,
    x,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vmovq_rx(auto acc, auto gpr, auto x) {
  return xa_simd_ev(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{126},
    x,
    gpr,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vmovq_xr(auto acc, auto x, auto gpr) {
  return xa_simd_ev(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{110},
    x,
    gpr,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vmovq64(auto acc, auto ll, auto dst, auto src) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{111},
    dst,
    src,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vpxorq(auto acc, auto ll, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{239},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_pmadd52l(auto acc, auto ll, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{2},
    int64_t{1},
    a,
    int64_t{180},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_pmadd52h(auto acc, auto ll, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{2},
    int64_t{1},
    a,
    int64_t{181},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_zpmadd52lm(auto acc, auto dst, auto a, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{2},
    int64_t{1},
    a,
    int64_t{180},
    dst,
    base,
    disp,
    int64_t{64},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_zpmadd52hm(auto acc, auto dst, auto a, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{2},
    int64_t{1},
    a,
    int64_t{181},
    dst,
    base,
    disp,
    int64_t{64},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_zclmul(auto acc, auto dst, auto a, auto b, auto imm) {
  return xa_simd_z3(acc, int64_t{3}, int64_t{0}, int64_t{68}, dst, a, b, imm);
}

// local
[[nodiscard]] AlVal xa_simd_ztern(auto acc, auto dst, auto a, auto b, auto imm) {
  return xa_simd_z3(acc, int64_t{3}, int64_t{1}, int64_t{37}, dst, a, b, imm);
}

// local
[[nodiscard]] AlVal xa_simd_zslldq(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    dst,
    int64_t{115},
    int64_t{7},
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_zsrldq(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    dst,
    int64_t{115},
    int64_t{3},
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_xxor(auto acc, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{239},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_zaesenc(auto acc, auto dst, auto a, auto b, auto last) {
  return xa_simd_z3(
    acc,
    int64_t{2},
    int64_t{0},
    (al_truthy(last) ? int64_t{221} : int64_t{220}),
    dst,
    a,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_p5_unpckl(auto acc, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{108},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_p5_unpckh(auto acc, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{109},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_p5_mulq(auto acc, auto ll, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{244},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_p5_addq(auto acc, auto ll, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{212},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_p5_andq(auto acc, auto ll, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{219},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_p5_orq(auto acc, auto ll, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{235},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_p5_srlq(auto acc, auto ll, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    dst,
    int64_t{115},
    int64_t{2},
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_p5_sllq(auto acc, auto ll, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    dst,
    int64_t{115},
    int64_t{6},
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_xld64(auto acc, auto x, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{0},
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{111},
    x,
    base,
    disp,
    int64_t{16},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_xst64(auto acc, auto base, auto disp, auto x) {
  return xa_simd_evm(
    acc,
    int64_t{0},
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{127},
    x,
    base,
    disp,
    int64_t{16},
    int64_t{-1}
  );
}

/// YMM/XMM EVEX helpers (for 4-word AVX-512VL SHA-512 and 25-lane AVX-512VL Keccak-f[1600]).
// local
[[nodiscard]] AlVal xa_simd_xldq(auto acc, auto x, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{0},
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{126},
    x,
    base,
    disp,
    int64_t{8},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_xstq(auto acc, auto base, auto disp, auto x) {
  return xa_simd_evm(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{214},
    x,
    base,
    disp,
    int64_t{8},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_xmov64(auto acc, auto dst, auto src) {
  return xa_simd_ev(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{111},
    dst,
    src,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_xxorq(auto acc, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{239},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_xprolq(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    dst,
    int64_t{114},
    int64_t{1},
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_yld64(auto acc, auto y, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{1},
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{111},
    y,
    base,
    disp,
    int64_t{32},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_yst64(auto acc, auto base, auto disp, auto y) {
  return xa_simd_evm(
    acc,
    int64_t{1},
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{127},
    y,
    base,
    disp,
    int64_t{32},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_ypshufb(auto acc, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    a,
    int64_t{0},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_ypaddq(auto acc, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{212},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_ypaddqm(auto acc, auto dst, auto a, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{212},
    dst,
    base,
    disp,
    int64_t{32},
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_xpaddq(auto acc, auto dst, auto a, auto b) {
  return xa_simd_ev(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{212},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_yprorq(auto acc, auto ll, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    dst,
    int64_t{114},
    int64_t{0},
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_ysrlq(auto acc, auto ll, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    ll,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    dst,
    int64_t{115},
    int64_t{2},
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_ytern(auto acc, auto ll, auto dst, auto a, auto b, auto imm) {
  return xa_simd_ev(acc, ll, int64_t{1}, int64_t{3}, int64_t{1}, a, int64_t{37}, dst, b, imm);
}

// local
[[nodiscard]] AlVal xa_simd_yalignq(auto acc, auto dst, auto a, auto b, auto imm) {
  return xa_simd_ev(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{3},
    int64_t{1},
    a,
    int64_t{3},
    dst,
    b,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_yext128(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{3},
    int64_t{1},
    int64_t{0},
    int64_t{57},
    src,
    dst,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_yext32x4(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    int64_t{0},
    int64_t{57},
    src,
    dst,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_yins128(auto acc, auto dst, auto a, auto b, auto imm) {
  return xa_simd_ev(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{3},
    int64_t{1},
    a,
    int64_t{56},
    dst,
    b,
    imm
  );
}

/// Legacy SSE AES-NI / PCLMULQDQ / BMI1 / BMI2 helpers.
// local
[[nodiscard]] AlVal xa_simd_sse2(auto acc, auto opc2, auto dst, auto src) {
  const auto rx = xa_simd_rex(dst, src);
  return xa_simd_emit(
    acc,
    al_append(al_if((rx == int64_t{64}), [&]() { return sexp(int64_t{102}, int64_t{15}); }, [&]() { return al_list(int64_t{102}, rx, int64_t{15}); }), al_list(opc2, xa_simd_modrm(dst, src)))
  );
}

// local
[[nodiscard]] AlVal xa_simd_sse38(auto acc, auto opc3, auto dst, auto src) {
  const auto rx = xa_simd_rex(dst, src);
  return xa_simd_emit(
    acc,
    al_append(al_if((rx == int64_t{64}), [&]() { return sexp(int64_t{102}, int64_t{15}, int64_t{56}); }, [&]() { return al_list(int64_t{102}, rx, int64_t{15}, int64_t{56}); }), al_list(opc3, xa_simd_modrm(dst, src)))
  );
}

// local
[[nodiscard]] AlVal xa_simd_sse3a(auto acc, auto opc3, auto dst, auto src, auto imm) {
  const auto rx = xa_simd_rex(dst, src);
  return xa_simd_emit(
    acc,
    al_append(al_if((rx == int64_t{64}), [&]() { return sexp(int64_t{102}, int64_t{15}, int64_t{58}); }, [&]() { return al_list(int64_t{102}, rx, int64_t{15}, int64_t{58}); }), al_list(opc3, xa_simd_modrm(dst, src), imm))
  );
}

// local
[[nodiscard]] AlVal xa_simd_aesenc(auto acc, auto dst, auto src) {
  return xa_simd_sse38(acc, int64_t{220}, dst, src);
}

// local
[[nodiscard]] AlVal xa_simd_aesenclast(auto acc, auto dst, auto src) {
  return xa_simd_sse38(acc, int64_t{221}, dst, src);
}

// local
[[nodiscard]] AlVal xa_simd_aesimc(auto acc, auto dst, auto src) {
  return xa_simd_sse38(acc, int64_t{219}, dst, src);
}

// local
[[nodiscard]] AlVal xa_simd_aesdec(auto acc, auto dst, auto src) {
  return xa_simd_sse38(acc, int64_t{222}, dst, src);
}

// local
[[nodiscard]] AlVal xa_simd_aesdeclast(auto acc, auto dst, auto src) {
  return xa_simd_sse38(acc, int64_t{223}, dst, src);
}

// local
[[nodiscard]] AlVal xa_simd_aeskeygen(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_sse3a(acc, int64_t{223}, dst, src, imm);
}

// local
[[nodiscard]] AlVal xa_simd_pclmul(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_sse3a(acc, int64_t{68}, dst, src, imm);
}

// local
[[nodiscard]] AlVal xa_simd_pslldq(auto acc, auto dst, auto imm) {
  const auto rx = xa_simd_rex(int64_t{0}, dst);
  return xa_simd_emit(
    acc,
    al_append(al_if((rx == int64_t{64}), [&]() { return sexp(int64_t{102}, int64_t{15}); }, [&]() { return al_list(int64_t{102}, rx, int64_t{15}); }), al_list(int64_t{115}, xa_simd_modrm(int64_t{7}, dst), imm))
  );
}

// local
[[nodiscard]] AlVal xa_simd_pand(auto acc, auto dst, auto src) {
  return xa_simd_sse2(acc, int64_t{219}, dst, src);
}

// local
[[nodiscard]] AlVal xa_simd_por(auto acc, auto dst, auto src) {
  return xa_simd_sse2(acc, int64_t{235}, dst, src);
}

// local
[[nodiscard]] AlVal xa_simd_punpcklqdq(auto acc, auto dst, auto src) {
  return xa_simd_sse2(acc, int64_t{108}, dst, src);
}

// local
[[nodiscard]] AlVal xa_simd_paddd(auto acc, auto dst, auto src) {
  return xa_simd_sse2(acc, int64_t{254}, dst, src);
}

// local
[[nodiscard]] AlVal xa_simd_rorx(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_emit(
    acc,
    al_list(
      int64_t{196},
      (((dst >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + ((src >= int64_t{8}) ? int64_t{0} : int64_t{32}) + int64_t{3}),
      int64_t{251},
      int64_t{240},
      xa_simd_modrm(dst, src),
      imm
    )
  );
}

// local
[[nodiscard]] AlVal xa_simd_andn(auto acc, auto dst, auto a, auto b) {
  return xa_simd_emit(
    acc,
    al_list(
      int64_t{196},
      (((dst >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + ((b >= int64_t{8}) ? int64_t{0} : int64_t{32}) + int64_t{2}),
      (int64_t{128} + ((int64_t{15} - a) * int64_t{8})),
      int64_t{242},
      xa_simd_modrm(dst, b)
    )
  );
}

// local
[[nodiscard]] AlVal xa_simd_mulx(auto acc, auto hi, auto lo, auto src) {
  return xa_simd_emit(
    acc,
    al_list(
      int64_t{196},
      (((hi >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + ((src >= int64_t{8}) ? int64_t{0} : int64_t{32}) + int64_t{2}),
      (int64_t{128} + ((int64_t{15} - lo) * int64_t{8}) + int64_t{3}),
      int64_t{246},
      xa_simd_modrm(hi, src)
    )
  );
}

// local
[[nodiscard]] AlVal xa_simd_mulx_m(auto acc, auto hi, auto lo, auto base, auto disp) {
  return xa_simd_emit(
    acc,
    al_cons(int64_t{196}, al_cons((((hi >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + ((base >= int64_t{8}) ? int64_t{0} : int64_t{32}) + int64_t{2}), al_cons((int64_t{128} + ((int64_t{15} - lo) * int64_t{8}) + int64_t{3}), al_cons(int64_t{246}, xa_simd_memop(hi, base, disp)))))
  );
}

// local
[[nodiscard]] AlVal xa_simd_vzeroall(auto acc) {
  return xa_simd_emit(acc, sexp(int64_t{197}, int64_t{252}, int64_t{119}));
}

// local
[[nodiscard]] AlVal xa_simd_vzeroupper(auto acc) {
  return xa_simd_emit(acc, sexp(int64_t{197}, int64_t{248}, int64_t{119}));
}

// local
[[nodiscard]] AlVal xa_simd_zero_hi_zmms(auto acc, auto i, auto end) {
  if (i > end) {
    return acc;
  } else {
    return xa_simd_zero_hi_zmms(xa_simd_zxor(acc, i, i, i), (i + int64_t{1}), end);
  }
}

// local
[[nodiscard]] AlVal xa_simd_wipe64(auto acc, auto off, auto n) {
  if (n == int64_t{0}) {
    return acc;
  } else {
    return xa_simd_wipe64(
      xa_simd_zst(acc, int64_t{4}, off, int64_t{0}),
      (off + int64_t{64}),
      (n - int64_t{1})
    );
  }
}

// local
[[nodiscard]] AlVal xa_simd_wipe16(auto acc, auto off, auto n) {
  if (n == int64_t{0}) {
    return acc;
  } else {
    return xa_simd_wipe16(
      xa_asm(acc, movdqu_mx(int64_t{4}, off, int64_t{1})),
      (off + int64_t{16}),
      (n - int64_t{1})
    );
  }
}

// local
[[nodiscard]] AlVal xa_simd_zero_xmms(auto acc, auto i) {
  if (i > int64_t{15}) {
    return acc;
  } else {
    return xa_simd_zero_xmms(xa_asm(acc, pxor_xx(i, i)), (i + int64_t{1}));
  }
}

/// Accumulate 5-term Poly1305 dot product into `dst` (clobbers 29).
// local
[[nodiscard]] AlVal xa_simd_p5_dot(auto acc, auto ll, auto dst, auto b0, auto b1, auto b2, auto b3, auto b4) {
  const auto a0 = xa_simd_p5_mulq(acc, ll, dst, int64_t{0}, b0);
  const auto a1 = xa_simd_p5_addq(
    xa_simd_p5_mulq(a0, ll, int64_t{29}, int64_t{1}, b1),
    ll,
    dst,
    dst,
    int64_t{29}
  );
  const auto a2 = xa_simd_p5_addq(
    xa_simd_p5_mulq(a1, ll, int64_t{29}, int64_t{2}, b2),
    ll,
    dst,
    dst,
    int64_t{29}
  );
  const auto a3 = xa_simd_p5_addq(
    xa_simd_p5_mulq(a2, ll, int64_t{29}, int64_t{3}, b3),
    ll,
    dst,
    dst,
    int64_t{29}
  );
  return xa_simd_p5_addq(
    xa_simd_p5_mulq(a3, ll, int64_t{29}, int64_t{4}, b4),
    ll,
    dst,
    dst,
    int64_t{29}
  );
}

/// Multiply 5-limb radix-2^26 H (regs 0..4) by R (regs 5..9) and S=5*R[1..4] (regs 10..13), mask 0x3FFFFFF in 14.
/// Works identically at ll=0 (scalar XMM r^k setup) and ll=2 (8-way ZMM bulk). Clobbers 24..29.
// local
[[nodiscard]] AlVal xa_simd_p5_mul(auto acc, auto ll) {
  const auto a0 = xa_simd_p5_dot(
    acc,
    ll,
    int64_t{24},
    int64_t{5},
    int64_t{13},
    int64_t{12},
    int64_t{11},
    int64_t{10}
  );
  const auto a1 = xa_simd_p5_dot(
    a0,
    ll,
    int64_t{25},
    int64_t{6},
    int64_t{5},
    int64_t{13},
    int64_t{12},
    int64_t{11}
  );
  const auto a2 = xa_simd_p5_dot(
    a1,
    ll,
    int64_t{26},
    int64_t{7},
    int64_t{6},
    int64_t{5},
    int64_t{13},
    int64_t{12}
  );
  const auto a3 = xa_simd_p5_dot(
    a2,
    ll,
    int64_t{27},
    int64_t{8},
    int64_t{7},
    int64_t{6},
    int64_t{5},
    int64_t{13}
  );
  const auto a4 = xa_simd_p5_dot(
    a3,
    ll,
    int64_t{28},
    int64_t{9},
    int64_t{8},
    int64_t{7},
    int64_t{6},
    int64_t{5}
  );
  const auto a5 = xa_simd_p5_addq(
    xa_simd_p5_andq(
      xa_simd_p5_srlq(a4, ll, int64_t{29}, int64_t{24}, int64_t{26}),
      ll,
      int64_t{0},
      int64_t{24},
      int64_t{14}
    ),
    ll,
    int64_t{25},
    int64_t{25},
    int64_t{29}
  );
  const auto a6 = xa_simd_p5_addq(
    xa_simd_p5_andq(
      xa_simd_p5_srlq(a5, ll, int64_t{29}, int64_t{25}, int64_t{26}),
      ll,
      int64_t{1},
      int64_t{25},
      int64_t{14}
    ),
    ll,
    int64_t{26},
    int64_t{26},
    int64_t{29}
  );
  const auto a7 = xa_simd_p5_addq(
    xa_simd_p5_andq(
      xa_simd_p5_srlq(a6, ll, int64_t{29}, int64_t{26}, int64_t{26}),
      ll,
      int64_t{2},
      int64_t{26},
      int64_t{14}
    ),
    ll,
    int64_t{27},
    int64_t{27},
    int64_t{29}
  );
  const auto a8 = xa_simd_p5_addq(
    xa_simd_p5_andq(
      xa_simd_p5_srlq(a7, ll, int64_t{29}, int64_t{27}, int64_t{26}),
      ll,
      int64_t{3},
      int64_t{27},
      int64_t{14}
    ),
    ll,
    int64_t{28},
    int64_t{28},
    int64_t{29}
  );
  const auto a9 = xa_simd_p5_addq(
    xa_simd_p5_andq(
      xa_simd_p5_srlq(a8, ll, int64_t{29}, int64_t{28}, int64_t{26}),
      ll,
      int64_t{4},
      int64_t{28},
      int64_t{14}
    ),
    ll,
    int64_t{0},
    int64_t{0},
    int64_t{29}
  );
  const auto a10 = xa_simd_p5_addq(
    xa_simd_p5_sllq(a9, ll, int64_t{29}, int64_t{29}, int64_t{2}),
    ll,
    int64_t{0},
    int64_t{0},
    int64_t{29}
  );
  return xa_simd_p5_addq(
    xa_simd_p5_andq(
      xa_simd_p5_srlq(a10, ll, int64_t{29}, int64_t{0}, int64_t{26}),
      ll,
      int64_t{0},
      int64_t{0},
      int64_t{14}
    ),
    ll,
    int64_t{1},
    int64_t{1},
    int64_t{29}
  );
}

/// Unpack 8 x 16-byte ciphertext blocks at [rcx + 0..127] (advancing rcx += 128) in lane order (0,4,1,5,2,6,3,7)
/// and add them (+2^128 pad bit in zmm15) into ZMM limbs 0..4 (clobbers 24, 25, 29, 30).
// local
[[nodiscard]] AlVal xa_simd_p5_addchunk(auto acc) {
  const auto a0 = xa_simd_p5_unpckh(
    xa_simd_p5_unpckl(
      xa_simd_zld(
        xa_simd_zld(acc, int64_t{24}, int64_t{1}, int64_t{0}),
        int64_t{25},
        int64_t{1},
        int64_t{64}
      ),
      int64_t{29},
      int64_t{24},
      int64_t{25}
    ),
    int64_t{30},
    int64_t{24},
    int64_t{25}
  );
  const auto a1 = xa_simd_p5_addq(
    xa_simd_p5_andq(a0, int64_t{2}, int64_t{24}, int64_t{29}, int64_t{14}),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{24}
  );
  const auto a2 = xa_simd_p5_addq(
    xa_simd_p5_andq(
      xa_simd_p5_srlq(a1, int64_t{2}, int64_t{24}, int64_t{29}, int64_t{26}),
      int64_t{2},
      int64_t{24},
      int64_t{24},
      int64_t{14}
    ),
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{24}
  );
  const auto a3 = xa_simd_p5_addq(
    xa_simd_p5_andq(
      xa_simd_p5_orq(
        xa_simd_p5_sllq(
          xa_simd_p5_srlq(a2, int64_t{2}, int64_t{24}, int64_t{29}, int64_t{52}),
          int64_t{2},
          int64_t{25},
          int64_t{30},
          int64_t{12}
        ),
        int64_t{2},
        int64_t{24},
        int64_t{24},
        int64_t{25}
      ),
      int64_t{2},
      int64_t{24},
      int64_t{24},
      int64_t{14}
    ),
    int64_t{2},
    int64_t{2},
    int64_t{2},
    int64_t{24}
  );
  const auto a4 = xa_simd_p5_addq(
    xa_simd_p5_andq(
      xa_simd_p5_srlq(a3, int64_t{2}, int64_t{24}, int64_t{30}, int64_t{14}),
      int64_t{2},
      int64_t{24},
      int64_t{24},
      int64_t{14}
    ),
    int64_t{2},
    int64_t{3},
    int64_t{3},
    int64_t{24}
  );
  const auto a5 = xa_simd_p5_addq(
    xa_simd_p5_orq(
      xa_simd_p5_srlq(a4, int64_t{2}, int64_t{24}, int64_t{30}, int64_t{40}),
      int64_t{2},
      int64_t{24},
      int64_t{24},
      int64_t{15}
    ),
    int64_t{2},
    int64_t{4},
    int64_t{4},
    int64_t{24}
  );
  return xa_asm(a5, add_ri(int64_t{1}, int64_t{128}));
}

/// Store low 64 bits of xmm(li) (li=0..4) into lane `ln` of R_comb ([rsp+1536+64*li+8*ln]) and 5x into S_comb (li>=1).
// local
[[nodiscard]] AlVal xa_simd_p5_stlane(auto acc, auto li, auto ln) {
  if (li > int64_t{4}) {
    return acc;
  } else {
    const auto a0 = xa_asm(
      xa_simd_xst64(acc, int64_t{4}, int64_t{2720}, li),
      mov_rm(int64_t{0}, int64_t{4}, int64_t{2720}),
      mov_mr(int64_t{4}, (int64_t{1536} + (int64_t{64} * li) + (int64_t{8} * ln)), int64_t{0})
    );
    const auto a1 = [&]() -> AlVal {
      if (li > int64_t{0}) {
        return xa_asm(
          a0,
          mov_rr(int64_t{8}, int64_t{0}),
          shl_ri(int64_t{8}, int64_t{2}),
          add_rr(int64_t{8}, int64_t{0}),
          mov_mr(
            int64_t{4},
            (int64_t{1856} + (int64_t{64} * (li - int64_t{1})) + (int64_t{8} * ln)),
            int64_t{8}
          )
        );
      } else {
        return a0;
      }
    }();
    return xa_simd_p5_stlane(a1, (li + int64_t{1}), ln);
  }
}

/// Precompute r^1..r^8 into R_comb/S_comb (lanes 7,5,3,1,6,4,2,0 for k=1..8) and broadcast r^8 into R8/S8.
// local
[[nodiscard]] AlVal xa_simd_p5_pows(auto acc, auto lanes) {
  const auto ln = al_head(lanes);
  const auto a0 = xa_simd_p5_stlane(acc, int64_t{0}, ln);
  if (al_is_null(al_tail(lanes))) {
    const auto b0 = xa_simd_p5_bcast_r8(a0, int64_t{0});
    const auto b1 = xa_simd_p5_bcast_s8(b0, int64_t{1});
    return b1;
  } else {
    return xa_simd_p5_pows(xa_simd_p5_mul(a0, int64_t{0}), al_tail(lanes));
  }
}

// local
[[nodiscard]] AlVal xa_simd_p5_bcast_r8(auto acc, auto li) {
  if (li > int64_t{4}) {
    return acc;
  } else {
    const auto a0 = xa_asm(
      xa_simd_xst64(acc, int64_t{4}, int64_t{2720}, li),
      mov_rm(int64_t{0}, int64_t{4}, int64_t{2720}),
      mov_mr(int64_t{4}, int64_t{2728}, int64_t{0})
    );
    const auto a1 = xa_simd_zst(
      xa_simd_zbcast(a0, int64_t{24}, int64_t{4}, int64_t{2720}),
      int64_t{4},
      (int64_t{2112} + (int64_t{64} * li)),
      int64_t{24}
    );
    return xa_simd_p5_bcast_r8(a1, (li + int64_t{1}));
  }
}

// local
[[nodiscard]] AlVal xa_simd_p5_bcast_s8(auto acc, auto li) {
  if (li > int64_t{4}) {
    return acc;
  } else {
    const auto a0 = xa_asm(
      xa_simd_xst64(acc, int64_t{4}, int64_t{2720}, li),
      mov_rm(int64_t{0}, int64_t{4}, int64_t{2720}),
      mov_rr(int64_t{8}, int64_t{0}),
      shl_ri(int64_t{8}, int64_t{2}),
      add_rr(int64_t{8}, int64_t{0}),
      mov_mr(int64_t{4}, int64_t{2720}, int64_t{8}),
      mov_mr(int64_t{4}, int64_t{2728}, int64_t{8})
    );
    const auto a1 = xa_simd_zst(
      xa_simd_zbcast(a0, int64_t{24}, int64_t{4}, int64_t{2720}),
      int64_t{4},
      (int64_t{2432} + (int64_t{64} * (li - int64_t{1}))),
      int64_t{24}
    );
    return xa_simd_p5_bcast_s8(a1, (li + int64_t{1}));
  }
}

/// Initialize 8-way Poly1305 tables (R_comb, S_comb, R8, S8) + constants M26/PAD24, unpack scalar h_aad into H lane 0.
// local
[[nodiscard]] AlVal xa_simd_p5_init(auto acc) {
  const auto a0 = xa_simd_xld64(
    xa_asm(
      acc,
      mov_ri(int64_t{10}, int64_t{67108863}),
      mov_rr(int64_t{0}, int64_t{11}),
      and_rr(int64_t{0}, int64_t{10}),
      mov_mr(int64_t{4}, int64_t{1168}, int64_t{0}),
      mov_rr(int64_t{0}, int64_t{11}),
      shr_ri(int64_t{0}, int64_t{26}),
      and_rr(int64_t{0}, int64_t{10}),
      mov_mr(int64_t{4}, int64_t{1176}, int64_t{0}),
      mov_rm(int64_t{8}, int64_t{4}, int64_t{1064}),
      mov_rr(int64_t{0}, int64_t{11}),
      shr_ri(int64_t{0}, int64_t{52}),
      mov_rr(int64_t{9}, int64_t{8}),
      shl_ri(int64_t{9}, int64_t{12}),
      or_rr(int64_t{0}, int64_t{9}),
      and_rr(int64_t{0}, int64_t{10}),
      mov_mr(int64_t{4}, int64_t{1184}, int64_t{0}),
      mov_rr(int64_t{0}, int64_t{8}),
      shr_ri(int64_t{0}, int64_t{14}),
      and_rr(int64_t{0}, int64_t{10}),
      mov_mr(int64_t{4}, int64_t{1192}, int64_t{0}),
      mov_rr(int64_t{0}, int64_t{8}),
      shr_ri(int64_t{0}, int64_t{40}),
      mov_mr(int64_t{4}, int64_t{1200}, int64_t{0}),
      mov_mr(int64_t{4}, int64_t{2688}, int64_t{10}),
      mov_mr(int64_t{4}, int64_t{2696}, int64_t{10}),
      mov_ri(int64_t{0}, int64_t{16777216}),
      mov_mr(int64_t{4}, int64_t{2704}, int64_t{0}),
      mov_mr(int64_t{4}, int64_t{2712}, int64_t{0})
    ),
    int64_t{14},
    int64_t{4},
    int64_t{2688}
  );
  const auto a1 = xa_simd_p5_ld_r1(a0, int64_t{0});
  const auto a2 = xa_simd_p5_pows(
    a1,
    sexp(
      int64_t{7},
      int64_t{5},
      int64_t{3},
      int64_t{1},
      int64_t{6},
      int64_t{4},
      int64_t{2},
      int64_t{0}
    )
  );
  const auto a3 = xa_simd_wipe64(
    xa_simd_zxor(a2, int64_t{0}, int64_t{0}, int64_t{0}),
    int64_t{1216},
    int64_t{5}
  );
  const auto a4 = xa_asm(
    a3,
    mov_ri(int64_t{10}, int64_t{67108863}),
    mov_rr(int64_t{0}, int64_t{14}),
    and_rr(int64_t{0}, int64_t{10}),
    mov_mr(int64_t{4}, int64_t{1216}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{14}),
    shr_ri(int64_t{0}, int64_t{26}),
    and_rr(int64_t{0}, int64_t{10}),
    mov_mr(int64_t{4}, int64_t{1280}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{14}),
    shr_ri(int64_t{0}, int64_t{52}),
    mov_rr(int64_t{9}, int64_t{3}),
    shl_ri(int64_t{9}, int64_t{12}),
    or_rr(int64_t{0}, int64_t{9}),
    and_rr(int64_t{0}, int64_t{10}),
    mov_mr(int64_t{4}, int64_t{1344}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{3}),
    shr_ri(int64_t{0}, int64_t{14}),
    and_rr(int64_t{0}, int64_t{10}),
    mov_mr(int64_t{4}, int64_t{1408}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{3}),
    shr_ri(int64_t{0}, int64_t{40}),
    mov_rr(int64_t{9}, int64_t{5}),
    shl_ri(int64_t{9}, int64_t{24}),
    or_rr(int64_t{0}, int64_t{9}),
    mov_mr(int64_t{4}, int64_t{1472}, int64_t{0})
  );
  return a4;
}

// local
[[nodiscard]] AlVal xa_simd_p5_ld_r1(auto acc, auto li) {
  if (li > int64_t{4}) {
    return acc;
  } else {
    const auto a0 = xa_simd_xld64(
      xa_simd_xld64(
        xa_asm(
          acc,
          mov_rm(int64_t{0}, int64_t{4}, (int64_t{1168} + (int64_t{8} * li))),
          mov_mr(int64_t{4}, int64_t{2720}, int64_t{0}),
          xor_rr(int64_t{8}, int64_t{8}),
          mov_mr(int64_t{4}, int64_t{2728}, int64_t{8})
        ),
        li,
        int64_t{4},
        int64_t{2720}
      ),
      (li + int64_t{5}),
      int64_t{4},
      int64_t{2720}
    );
    const auto a1 = [&]() -> AlVal {
      if (li > int64_t{0}) {
        return xa_simd_p5_addq(
          xa_simd_p5_sllq(a0, int64_t{0}, (li + int64_t{9}), li, int64_t{2}),
          int64_t{0},
          (li + int64_t{9}),
          (li + int64_t{9}),
          li
        );
      } else {
        return a0;
      }
    }();
    return xa_simd_p5_ld_r1(a1, (li + int64_t{1}));
  }
}

/// Load ZMM Poly1305 state (H in 0..4, R in 5..9, S in 10..13, M26 in 14, PAD24 in 15) from stack offsets `roff`/`soff`.
// local
[[nodiscard]] AlVal xa_simd_p5_load_state(auto acc, auto roff, auto soff) {
  const auto a0 = xa_simd_zld(
    xa_simd_zld(
      xa_simd_zld(
        xa_simd_zld(
          xa_simd_zld(acc, int64_t{0}, int64_t{4}, int64_t{1216}),
          int64_t{1},
          int64_t{4},
          int64_t{1280}
        ),
        int64_t{2},
        int64_t{4},
        int64_t{1344}
      ),
      int64_t{3},
      int64_t{4},
      int64_t{1408}
    ),
    int64_t{4},
    int64_t{4},
    int64_t{1472}
  );
  const auto a1 = xa_simd_zld(
    xa_simd_zld(
      xa_simd_zld(
        xa_simd_zld(
          xa_simd_zld(a0, int64_t{5}, int64_t{4}, roff),
          int64_t{6},
          int64_t{4},
          (roff + int64_t{64})
        ),
        int64_t{7},
        int64_t{4},
        (roff + int64_t{128})
      ),
      int64_t{8},
      int64_t{4},
      (roff + int64_t{192})
    ),
    int64_t{9},
    int64_t{4},
    (roff + int64_t{256})
  );
  const auto a2 = xa_simd_zld(
    xa_simd_zld(
      xa_simd_zld(
        xa_simd_zld(a1, int64_t{10}, int64_t{4}, soff),
        int64_t{11},
        int64_t{4},
        (soff + int64_t{64})
      ),
      int64_t{12},
      int64_t{4},
      (soff + int64_t{128})
    ),
    int64_t{13},
    int64_t{4},
    (soff + int64_t{192})
  );
  return xa_simd_zbcast(
    xa_simd_zbcast(a2, int64_t{14}, int64_t{4}, int64_t{2688}),
    int64_t{15},
    int64_t{4},
    int64_t{2704}
  );
}

// local
[[nodiscard]] AlVal xa_simd_p5_store_h(auto acc) {
  return xa_simd_zst(
    xa_simd_zst(
      xa_simd_zst(
        xa_simd_zst(
          xa_simd_zst(acc, int64_t{4}, int64_t{1216}, int64_t{0}),
          int64_t{4},
          int64_t{1280},
          int64_t{1}
        ),
        int64_t{4},
        int64_t{1344},
        int64_t{2}
      ),
      int64_t{4},
      int64_t{1408},
      int64_t{3}
    ),
    int64_t{4},
    int64_t{1472},
    int64_t{4}
  );
}

/// Run `cnt` iterations of `H = mul5(H, R8) + chunk` (each chunk = 128 B).
// local
[[nodiscard]] AlVal xa_simd_p5_steps(auto acc, auto cnt) {
  if (cnt == int64_t{0}) {
    return acc;
  } else {
    return xa_simd_p5_steps(
      xa_simd_p5_addchunk(xa_simd_p5_mul(acc, int64_t{2})),
      (cnt - int64_t{1})
    );
  }
}

/// Horizontally sum all 8 qwords of zmm(li) (li=0..4) and store low 64 bits to [rsp + 1168 + 8*li] (uses 24).
// local
[[nodiscard]] AlVal xa_simd_p5_hsum(auto acc, auto li) {
  if (li > int64_t{4}) {
    return acc;
  } else {
    const auto a0 = xa_simd_p5_addq(
      xa_simd_zshuf64(acc, int64_t{24}, li, li, int64_t{238}),
      int64_t{2},
      li,
      li,
      int64_t{24}
    );
    const auto a1 = xa_simd_p5_addq(
      xa_simd_zshuf64(a0, int64_t{24}, li, li, int64_t{85}),
      int64_t{2},
      li,
      li,
      int64_t{24}
    );
    const auto a2 = xa_simd_p5_addq(
      xa_simd_zpshufd(a1, int64_t{24}, li, int64_t{78}),
      int64_t{2},
      li,
      li,
      int64_t{24}
    );
    const auto a3 = xa_asm(
      xa_simd_xst64(a2, int64_t{4}, int64_t{2720}, li),
      mov_rm(int64_t{0}, int64_t{4}, int64_t{2720}),
      mov_mr(int64_t{4}, (int64_t{1168} + (int64_t{8} * li)), int64_t{0})
    );
    return xa_simd_p5_hsum(a3, (li + int64_t{1}));
  }
}

/// Finalize 8-way ZMM Poly1305: multiply H by R_comb, horizontal sum, carry-propagate 5 limbs -> scalar (r14, rbx=3, rbp=5).
// local
[[nodiscard]] AlVal xa_simd_p5_finish(auto acc) {
  const auto a0 = xa_simd_p5_hsum(
    xa_simd_p5_mul(xa_simd_p5_load_state(acc, int64_t{1536}, int64_t{1856}), int64_t{2}),
    int64_t{0}
  );
  return xa_asm(
    a0,
    mov_rm(int64_t{8}, int64_t{4}, int64_t{1168}),
    mov_rm(int64_t{9}, int64_t{4}, int64_t{1176}),
    mov_rm(int64_t{10}, int64_t{4}, int64_t{1184}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{1192}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{1200}),
    mov_ri(int64_t{14}, int64_t{67108863}),
    mov_rr(int64_t{3}, int64_t{8}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{8}, int64_t{14}),
    add_rr(int64_t{9}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{9}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{9}, int64_t{14}),
    add_rr(int64_t{10}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{10}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{10}, int64_t{14}),
    add_rr(int64_t{2}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{2}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{2}, int64_t{14}),
    add_rr(int64_t{0}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{0}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{0}, int64_t{14}),
    add_rr(int64_t{8}, int64_t{3}),
    shl_ri(int64_t{3}, int64_t{2}),
    add_rr(int64_t{8}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{8}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{8}, int64_t{14}),
    add_rr(int64_t{9}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{9}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{9}, int64_t{14}),
    add_rr(int64_t{10}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{10}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{10}, int64_t{14}),
    add_rr(int64_t{2}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{2}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{2}, int64_t{14}),
    add_rr(int64_t{0}, int64_t{3}),
    mov_rr(int64_t{14}, int64_t{9}),
    shl_ri(int64_t{14}, int64_t{26}),
    or_rr(int64_t{14}, int64_t{8}),
    mov_rr(int64_t{3}, int64_t{10}),
    shl_ri(int64_t{3}, int64_t{52}),
    or_rr(int64_t{14}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{10}),
    shr_ri(int64_t{3}, int64_t{12}),
    shl_ri(int64_t{2}, int64_t{14}),
    or_rr(int64_t{3}, int64_t{2}),
    mov_rr(int64_t{5}, int64_t{0}),
    shl_ri(int64_t{5}, int64_t{40}),
    or_rr(int64_t{3}, int64_t{5}),
    mov_rr(int64_t{5}, int64_t{0}),
    shr_ri(int64_t{5}, int64_t{24})
  );
}

// local
[[nodiscard]] AlVal xa_simd_poly_blk(auto acc, auto base, auto disp) {
  const auto a0 = xa_simd_adc_ri8(
    xa_simd_adcq_m(
      xa_simd_addq_m(acc, int64_t{14}, base, disp),
      int64_t{3},
      base,
      (disp + int64_t{8})
    ),
    int64_t{5},
    int64_t{1}
  );
  const auto a1 = xa_simd_mulx_m(
    xa_simd_mulx(
      xa_asm(a0, mov_rr(int64_t{2}, int64_t{14})),
      int64_t{8},
      int64_t{14},
      int64_t{11}
    ),
    int64_t{10},
    int64_t{9},
    int64_t{4},
    int64_t{1064}
  );
  const auto a2 = xa_simd_mulx_m(
    xa_asm(a1, mov_rr(int64_t{2}, int64_t{3})),
    int64_t{3},
    int64_t{0},
    int64_t{4},
    int64_t{1072}
  );
  const auto a3 = xa_asm(
    xa_simd_mulx(
      xa_asm(a2, add_rr(int64_t{14}, int64_t{0}), adc_rr(int64_t{8}, int64_t{3})),
      int64_t{3},
      int64_t{0},
      int64_t{11}
    ),
    add_rr(int64_t{9}, int64_t{0}),
    adc_rr(int64_t{10}, int64_t{3})
  );
  const auto a4 = xa_simd_adc_ri8(
    xa_asm(
      xa_simd_imulq_m(
        xa_asm(a3, mov_rr(int64_t{3}, int64_t{5})),
        int64_t{3},
        int64_t{4},
        int64_t{1072}
      ),
      add_rr(int64_t{9}, int64_t{3}),
      mov_rr(int64_t{3}, int64_t{8})
    ),
    int64_t{10},
    int64_t{0}
  );
  return xa_simd_adc_ri8(
    xa_simd_adc_ri8(
      xa_asm(
        a4,
        imul_rr(int64_t{5}, int64_t{11}),
        add_rr(int64_t{3}, int64_t{9}),
        mov_ri(int64_t{0}, int64_t{-4}),
        adc_rr(int64_t{10}, int64_t{5}),
        and_rr(int64_t{0}, int64_t{10}),
        mov_rr(int64_t{5}, int64_t{10}),
        shr_ri(int64_t{10}, int64_t{2}),
        and_ri(int64_t{5}, int64_t{3}),
        add_rr(int64_t{0}, int64_t{10}),
        add_rr(int64_t{14}, int64_t{0})
      ),
      int64_t{3},
      int64_t{0}
    ),
    int64_t{5},
    int64_t{0}
  );
}

// local
[[nodiscard]] AlVal xa_simd_poly_buf(auto acc, auto p) {
  const auto a0 = xa_asm(
    acc,
    label(al_cat(p, "_16")),
    cmp_ri(int64_t{6}, int64_t{16}),
    jcc("b", al_cat(p, "_rem"))
  );
  const auto a1 = xa_asm(
    xa_simd_poly_blk(a0, int64_t{1}, int64_t{0}),
    add_ri(int64_t{1}, int64_t{16}),
    sub_ri(int64_t{6}, int64_t{16}),
    jmp(al_cat(p, "_16")),
    label(al_cat(p, "_rem")),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", al_cat(p, "_done")),
    xor_rr(int64_t{0}, int64_t{0})
  );
  const auto a2 = xa_asm(
    xa_simd_stq(
      xa_simd_stq(a1, int64_t{4}, int64_t{1024}, int64_t{0}),
      int64_t{4},
      int64_t{1032},
      int64_t{0}
    ),
    xor_rr(int64_t{7}, int64_t{7}),
    label(al_cat(p, "_cp")),
    movzx_rm8(int64_t{0}, int64_t{1}, int64_t{0}),
    mov_rr(int64_t{8}, int64_t{4}),
    add_ri(int64_t{8}, int64_t{1024}),
    add_rr(int64_t{8}, int64_t{7}),
    mov_mr8(int64_t{8}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{1}, int64_t{1}),
    add_ri(int64_t{7}, int64_t{1}),
    cmp_rr(int64_t{7}, int64_t{6}),
    jcc("b", al_cat(p, "_cp"))
  );
  return xa_asm(xa_simd_poly_blk(a2, int64_t{4}, int64_t{1024}), label(al_cat(p, "_done")));
}

// local
[[nodiscard]] AlVal xa_simd_cc16_ad(auto acc, auto rot) {
  const auto a0 = xa_simd_zaddd(
    xa_simd_zaddd(
      xa_simd_zaddd(
        xa_simd_zaddd(acc, int64_t{0}, int64_t{0}, int64_t{1}),
        int64_t{4},
        int64_t{4},
        int64_t{5}
      ),
      int64_t{8},
      int64_t{8},
      int64_t{9}
    ),
    int64_t{12},
    int64_t{12},
    int64_t{13}
  );
  const auto a1 = xa_simd_zxor(
    xa_simd_zxor(
      xa_simd_zxor(
        xa_simd_zxor(a0, int64_t{3}, int64_t{3}, int64_t{0}),
        int64_t{7},
        int64_t{7},
        int64_t{4}
      ),
      int64_t{11},
      int64_t{11},
      int64_t{8}
    ),
    int64_t{15},
    int64_t{15},
    int64_t{12}
  );
  return xa_simd_zprold(
    xa_simd_zprold(
      xa_simd_zprold(
        xa_simd_zprold(a1, int64_t{3}, int64_t{3}, rot),
        int64_t{7},
        int64_t{7},
        rot
      ),
      int64_t{11},
      int64_t{11},
      rot
    ),
    int64_t{15},
    int64_t{15},
    rot
  );
}

// local
[[nodiscard]] AlVal xa_simd_cc16_cb(auto acc, auto rot) {
  const auto a0 = xa_simd_zaddd(
    xa_simd_zaddd(
      xa_simd_zaddd(
        xa_simd_zaddd(acc, int64_t{2}, int64_t{2}, int64_t{3}),
        int64_t{6},
        int64_t{6},
        int64_t{7}
      ),
      int64_t{10},
      int64_t{10},
      int64_t{11}
    ),
    int64_t{14},
    int64_t{14},
    int64_t{15}
  );
  const auto a1 = xa_simd_zxor(
    xa_simd_zxor(
      xa_simd_zxor(
        xa_simd_zxor(a0, int64_t{1}, int64_t{1}, int64_t{2}),
        int64_t{5},
        int64_t{5},
        int64_t{6}
      ),
      int64_t{9},
      int64_t{9},
      int64_t{10}
    ),
    int64_t{13},
    int64_t{13},
    int64_t{14}
  );
  return xa_simd_zprold(
    xa_simd_zprold(
      xa_simd_zprold(
        xa_simd_zprold(a1, int64_t{1}, int64_t{1}, rot),
        int64_t{5},
        int64_t{5},
        rot
      ),
      int64_t{9},
      int64_t{9},
      rot
    ),
    int64_t{13},
    int64_t{13},
    rot
  );
}

// local
[[nodiscard]] AlVal xa_simd_cc16_shuf(auto acc, auto ib, auto ic, auto id) {
  const auto a0 = xa_simd_zpshufd(
    xa_simd_zpshufd(
      xa_simd_zpshufd(
        xa_simd_zpshufd(acc, int64_t{1}, int64_t{1}, ib),
        int64_t{5},
        int64_t{5},
        ib
      ),
      int64_t{9},
      int64_t{9},
      ib
    ),
    int64_t{13},
    int64_t{13},
    ib
  );
  const auto a1 = xa_simd_zpshufd(
    xa_simd_zpshufd(
      xa_simd_zpshufd(
        xa_simd_zpshufd(a0, int64_t{2}, int64_t{2}, ic),
        int64_t{6},
        int64_t{6},
        ic
      ),
      int64_t{10},
      int64_t{10},
      ic
    ),
    int64_t{14},
    int64_t{14},
    ic
  );
  return xa_simd_zpshufd(
    xa_simd_zpshufd(
      xa_simd_zpshufd(
        xa_simd_zpshufd(a1, int64_t{3}, int64_t{3}, id),
        int64_t{7},
        int64_t{7},
        id
      ),
      int64_t{11},
      int64_t{11},
      id
    ),
    int64_t{15},
    int64_t{15},
    id
  );
}

/// Pure 16-block ZMM ChaCha20 double round (full 4-IPC vector speed, zero scalar stalls).
// local
[[nodiscard]] AlVal xa_simd_cc16_dround(auto acc) {
  const auto a0 = xa_simd_cc16_cb(xa_simd_cc16_ad(acc, int64_t{16}), int64_t{12});
  const auto a1 = xa_simd_cc16_cb(xa_simd_cc16_ad(a0, int64_t{8}), int64_t{7});
  const auto a2 = xa_simd_cc16_cb(
    xa_simd_cc16_ad(
      xa_simd_cc16_shuf(a1, int64_t{57}, int64_t{78}, int64_t{147}),
      int64_t{16}
    ),
    int64_t{12}
  );
  const auto a3 = xa_simd_cc16_cb(xa_simd_cc16_ad(a2, int64_t{8}), int64_t{7});
  return xa_simd_cc16_shuf(a3, int64_t{147}, int64_t{78}, int64_t{57});
}

/// Feed-forward + 4x4 128-bit transpose of group `g` (4 blocks = 256 B) using zmm24..27; XOR into [rdi] or store tail.
// local
[[nodiscard]] AlVal xa_simd_cc16_out(auto acc, auto g, auto ks) {
  const auto a = (int64_t{4} * g);
  const auto b = (a + int64_t{1});
  const auto c = (a + int64_t{2});
  const auto d = (a + int64_t{3});
  const auto off = (int64_t{256} * g);
  const auto a0 = xa_simd_zaddd(
    xa_simd_zaddd(
      xa_simd_zaddd(xa_simd_zaddd(acc, a, a, int64_t{16}), b, b, int64_t{17}),
      c,
      c,
      int64_t{18}
    ),
    d,
    d,
    (int64_t{19} + g)
  );
  const auto a1 = xa_simd_zshuf64(
    xa_simd_zshuf64(
      xa_simd_zshuf64(
        xa_simd_zshuf64(a0, int64_t{24}, a, b, int64_t{68}),
        int64_t{25},
        a,
        b,
        int64_t{238}
      ),
      int64_t{26},
      c,
      d,
      int64_t{68}
    ),
    int64_t{27},
    c,
    d,
    int64_t{238}
  );
  const auto a2 = xa_simd_zshuf64(
    xa_simd_zshuf64(
      xa_simd_zshuf64(
        xa_simd_zshuf64(a1, a, int64_t{24}, int64_t{26}, int64_t{136}),
        b,
        int64_t{24},
        int64_t{26},
        int64_t{221}
      ),
      c,
      int64_t{25},
      int64_t{27},
      int64_t{136}
    ),
    d,
    int64_t{25},
    int64_t{27},
    int64_t{221}
  );
  if (al_truthy(ks)) {
    return xa_simd_zst(
      xa_simd_zst(
        xa_simd_zst(xa_simd_zst(a2, int64_t{4}, off, a), int64_t{4}, (off + int64_t{64}), b),
        int64_t{4},
        (off + int64_t{128}),
        c
      ),
      int64_t{4},
      (off + int64_t{192}),
      d
    );
  } else {
    const auto x0 = xa_simd_zst(xa_simd_zxorm(a2, a, a, int64_t{6}, off), int64_t{7}, off, a);
    const auto x1 = xa_simd_zst(
      xa_simd_zxorm(x0, b, b, int64_t{6}, (off + int64_t{64})),
      int64_t{7},
      (off + int64_t{64}),
      b
    );
    const auto x2 = xa_simd_zst(
      xa_simd_zxorm(x1, c, c, int64_t{6}, (off + int64_t{128})),
      int64_t{7},
      (off + int64_t{128}),
      c
    );
    return xa_simd_zst(
      xa_simd_zxorm(x2, d, d, int64_t{6}, (off + int64_t{192})),
      int64_t{7},
      (off + int64_t{192}),
      d
    );
  }
}

/// Load 16 blocks from zmm16..22, run 10 double rounds, output, step zmm19..22 += zmm23.
// local
[[nodiscard]] AlVal xa_simd_cc16_batch(auto acc, auto p, auto ks) {
  const auto a4 = xa_simd_cc16_dround(
    xa_asm(
      xa_simd_stq(
        xa_asm(xa_simd_cc16_ld(acc), mov_ri(int64_t{0}, int64_t{10})),
        int64_t{4},
        int64_t{1088},
        int64_t{0}
      ),
      label(al_cat(p, "_r"))
    )
  );
  const auto a5 = xa_simd_stq(
    xa_asm(
      xa_simd_ldq(a4, int64_t{0}, int64_t{4}, int64_t{1088}),
      sub_ri(int64_t{0}, int64_t{1})
    ),
    int64_t{4},
    int64_t{1088},
    int64_t{0}
  );
  return xa_simd_cc16_fin(xa_asm(a5, jcc("ne", al_cat(p, "_r"))), ks);
}

/// Load the 16 horizontal blocks zmm0..15 from rows zmm16..22 (zmm27 = 0).
// local
[[nodiscard]] AlVal xa_simd_cc16_ld(auto acc) {
  const auto a0 = xa_simd_zxor(
    xa_simd_zxor(
      xa_simd_zxor(
        xa_simd_zxor(
          xa_simd_zxor(acc, int64_t{27}, int64_t{27}, int64_t{27}),
          int64_t{0},
          int64_t{16},
          int64_t{27}
        ),
        int64_t{1},
        int64_t{17},
        int64_t{27}
      ),
      int64_t{2},
      int64_t{18},
      int64_t{27}
    ),
    int64_t{3},
    int64_t{19},
    int64_t{27}
  );
  const auto a1 = xa_simd_zxor(
    xa_simd_zxor(
      xa_simd_zxor(
        xa_simd_zxor(a0, int64_t{4}, int64_t{16}, int64_t{27}),
        int64_t{5},
        int64_t{17},
        int64_t{27}
      ),
      int64_t{6},
      int64_t{18},
      int64_t{27}
    ),
    int64_t{7},
    int64_t{20},
    int64_t{27}
  );
  const auto a2 = xa_simd_zxor(
    xa_simd_zxor(
      xa_simd_zxor(
        xa_simd_zxor(a1, int64_t{8}, int64_t{16}, int64_t{27}),
        int64_t{9},
        int64_t{17},
        int64_t{27}
      ),
      int64_t{10},
      int64_t{18},
      int64_t{27}
    ),
    int64_t{11},
    int64_t{21},
    int64_t{27}
  );
  return xa_simd_zxor(
    xa_simd_zxor(
      xa_simd_zxor(
        xa_simd_zxor(a2, int64_t{12}, int64_t{16}, int64_t{27}),
        int64_t{13},
        int64_t{17},
        int64_t{27}
      ),
      int64_t{14},
      int64_t{18},
      int64_t{27}
    ),
    int64_t{15},
    int64_t{22},
    int64_t{27}
  );
}

/// Output the 16 blocks (per `ks`) and step the row-3 counters zmm19..22 by 16.
// local
[[nodiscard]] AlVal xa_simd_cc16_fin(auto acc, auto ks) {
  const auto a8 = xa_simd_cc16_out(
    xa_simd_cc16_out(
      xa_simd_cc16_out(xa_simd_cc16_out(acc, int64_t{0}, ks), int64_t{1}, ks),
      int64_t{2},
      ks
    ),
    int64_t{3},
    ks
  );
  return xa_simd_zaddd(
    xa_simd_zaddd(
      xa_simd_zaddd(
        xa_simd_zaddd(a8, int64_t{19}, int64_t{19}, int64_t{23}),
        int64_t{20},
        int64_t{20},
        int64_t{23}
      ),
      int64_t{21},
      int64_t{21},
      int64_t{23}
    ),
    int64_t{22},
    int64_t{22},
    int64_t{23}
  );
}

/// Horizontal 16-block batch (label prefix `p`) stitched 1:1 with the GPR block-0 double rounds (block 0 at
/// [rsp + 1104..1135]), then the output per `ks` (XOR [rsi] -> [rdi] from the reloaded ctx pointers when nil).
// local
[[nodiscard]] AlVal xa_simd_cc16_batch_g1(auto acc, auto p, auto ks) {
  const auto a0 = xa_asm(
    xa_simd_g1_init(xa_simd_cc16_ld(acc), int64_t{1056}, int64_t{1104}),
    label(al_cat(p, "_r"))
  );
  const auto a1 = xa_simd_merge2(
    a0,
    al_reverse(xa_simd_g1_dround(nullptr, int64_t{1104})),
    al_reverse(xa_simd_cc16_dround(nullptr))
  );
  const auto a2 = xa_simd_g1_fin(
    xa_asm(
      xa_simd_gm(
        a1,
        sexp(int64_t{131}),
        int64_t{5},
        int64_t{4},
        int64_t{1152},
        sexp(int64_t{1})
      ),
      jcc("ne", al_cat(p, "_r"))
    ),
    int64_t{1056},
    int64_t{1104}
  );
  return xa_simd_cc16_fin(
    [&]() -> AlVal {
      if (al_truthy(ks)) {
        return a2;
      } else {
        return xa_asm(
          a2,
          mov_rm(int64_t{6}, int64_t{7}, int64_t{32}),
          mov_rm(int64_t{7}, int64_t{7}, int64_t{48})
        );
      }
    }(),
    ks
  );
}

/// Poly1305 key from block 0 at [rsp + 1104], then the AAD pass (label prefix `p`) with rsi/rdi saved around it and
/// rcx back at the ciphertext base (H_aad left in r14/rbx/rbp).
// local
[[nodiscard]] AlVal xa_simd_cc16_otk_aad(auto acc, auto p) {
  const auto a1 = xa_asm(
    xa_simd_stq(
      xa_simd_stq(
        xa_simd_cc16_otk(acc, int64_t{4}, int64_t{1104}),
        int64_t{4},
        int64_t{1104},
        int64_t{6}
      ),
      int64_t{4},
      int64_t{1112},
      int64_t{7}
    ),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{1056}),
    mov_rm(int64_t{1}, int64_t{0}, int64_t{16}),
    mov_rm(int64_t{6}, int64_t{0}, int64_t{24})
  );
  return xa_asm(
    xa_simd_poly_buf(a1, p),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{1104}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{1112}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{1096})
  );
}

/// One ChaCha20 step `x += y; z ^= x; z <<<= n` for each quarter round (a b c d GPRs) in `qs`, with x, y, z the words at
/// positions i, j, k (64-bit add/xor; the 32-bit rotate zero-extends, so only the low 32 bits of a word matter).
// local
[[nodiscard]] AlVal xa_simd_g1_step(auto acc, auto qs, auto i, auto j, auto k, auto n) {
  if (al_is_null(qs)) {
    return acc;
  } else {
    const auto x = al_nth(i, al_head(qs));
    const auto y = al_nth(j, al_head(qs));
    const auto z = al_nth(k, al_head(qs));
    return xa_simd_g1_step(
      xa_asm(acc, add_rr(x, y), xor_rr(z, x), ror_ri32(z, (int64_t{32} - n))),
      al_tail(qs),
      i,
      j,
      k,
      n
    );
  }
}

/// The 4 steps of the quarter rounds `qs`, interleaved step by step.
// local
[[nodiscard]] AlVal xa_simd_g1_qr(auto acc, auto qs) {
  return xa_simd_g1_step(
    xa_simd_g1_step(
      xa_simd_g1_step(
        xa_simd_g1_step(acc, qs, int64_t{0}, int64_t{1}, int64_t{3}, int64_t{16}),
        qs,
        int64_t{2},
        int64_t{3},
        int64_t{1},
        int64_t{12}
      ),
      qs,
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{8}
    ),
    qs,
    int64_t{2},
    int64_t{3},
    int64_t{1},
    int64_t{7}
  );
}

/// GPR ChaCha20 block 0 of (key = [[ctx]] 32 B, nonce = [[ctx + 8]] 12 B), ctx at [rsp + cslot]: x0..x9 and x12..x15
/// are pinned to the 14 GPRs below and x10/x11 share r11, swapping through [rsp + off + 32/40], so 4 independent
/// quarter-round chains run with 1-cycle rotates (a 1-block SIMD layout is latency-bound behind its row shuffles).
/// Prologue: saves r12, r13, r15 at [rsp + off + 56..79], round counter 10 at [rsp + off + 48], loads the state.
// local
[[nodiscard]] AlVal xa_simd_g1_init(auto acc, auto cslot, auto off) {
  return xa_asm(
    acc,
    mov_mr(int64_t{4}, (off + int64_t{56}), int64_t{12}),
    mov_mr(int64_t{4}, (off + int64_t{64}), int64_t{13}),
    mov_mr(int64_t{4}, (off + int64_t{72}), int64_t{15}),
    mov_ri(int64_t{0}, int64_t{10}),
    mov_mr(int64_t{4}, (off + int64_t{48}), int64_t{0}),
    mov_rm(int64_t{12}, int64_t{4}, cslot),
    mov_rm(int64_t{13}, int64_t{12}, int64_t{8}),
    mov_rm(int64_t{12}, int64_t{12}, int64_t{0}),
    mov_rm32(int64_t{5}, int64_t{12}, int64_t{0}),
    mov_rm32(int64_t{6}, int64_t{12}, int64_t{4}),
    mov_rm32(int64_t{7}, int64_t{12}, int64_t{8}),
    mov_rm32(int64_t{8}, int64_t{12}, int64_t{12}),
    mov_rm32(int64_t{9}, int64_t{12}, int64_t{16}),
    mov_rm32(int64_t{10}, int64_t{12}, int64_t{20}),
    mov_rm32(int64_t{11}, int64_t{12}, int64_t{24}),
    mov_rm32(int64_t{0}, int64_t{12}, int64_t{28}),
    mov_mr(int64_t{4}, (off + int64_t{40}), int64_t{0}),
    mov_rm32(int64_t{15}, int64_t{13}, int64_t{8}),
    mov_rm32(int64_t{14}, int64_t{13}, int64_t{4}),
    mov_rm32(int64_t{13}, int64_t{13}, int64_t{0}),
    xor_rr32(int64_t{12}, int64_t{12}),
    mov_ri(int64_t{0}, int64_t{1634760805}),
    mov_ri(int64_t{1}, int64_t{857760878}),
    mov_ri(int64_t{2}, int64_t{2036477234}),
    mov_ri(int64_t{3}, int64_t{1797285236})
  );
}

/// One GPR double round (column quarter rounds, x10 -> x11 swap, diagonal quarter rounds, x11 -> x10 swap).
// local
[[nodiscard]] AlVal xa_simd_g1_dround(auto acc, auto off) {
  const auto a1 = xa_asm(
    xa_simd_g1_qr(
      acc,
      sexp(
        sexp(int64_t{0}, int64_t{5}, int64_t{9}, int64_t{12}),
        sexp(int64_t{1}, int64_t{6}, int64_t{10}, int64_t{13}),
        sexp(int64_t{2}, int64_t{7}, int64_t{11}, int64_t{14})
      )
    ),
    mov_mr(int64_t{4}, (off + int64_t{32}), int64_t{11}),
    mov_rm(int64_t{11}, int64_t{4}, (off + int64_t{40}))
  );
  const auto a2 = xa_simd_g1_qr(
    xa_simd_g1_qr(a1, sexp(sexp(int64_t{3}, int64_t{8}, int64_t{11}, int64_t{15}))),
    sexp(
      sexp(int64_t{1}, int64_t{7}, int64_t{11}, int64_t{12}),
      sexp(int64_t{2}, int64_t{8}, int64_t{9}, int64_t{13}),
      sexp(int64_t{3}, int64_t{5}, int64_t{10}, int64_t{14})
    )
  );
  return xa_simd_g1_qr(
    xa_asm(
      a2,
      mov_mr(int64_t{4}, (off + int64_t{40}), int64_t{11}),
      mov_rm(int64_t{11}, int64_t{4}, (off + int64_t{32}))
    ),
    sexp(sexp(int64_t{0}, int64_t{6}, int64_t{11}, int64_t{15}))
  );
}

/// Epilogue: feed-forward words 0..7 and store them (the Poly1305 one-time key r || s) at [rsp + off .. off + 31],
/// scrub the other GPRs, restore r12, r13, r15 and reload rdi = ctx.
// local
[[nodiscard]] AlVal xa_simd_g1_fin(auto acc, auto cslot, auto off) {
  return xa_asm(
    acc,
    add_ri(int64_t{0}, int64_t{1634760805}),
    add_ri(int64_t{1}, int64_t{857760878}),
    add_ri(int64_t{2}, int64_t{2036477234}),
    add_ri(int64_t{3}, int64_t{1797285236}),
    mov_rm(int64_t{9}, int64_t{4}, cslot),
    mov_rm(int64_t{9}, int64_t{9}, int64_t{0}),
    mov_rm32(int64_t{10}, int64_t{9}, int64_t{0}),
    add_rr(int64_t{5}, int64_t{10}),
    mov_rm32(int64_t{10}, int64_t{9}, int64_t{4}),
    add_rr(int64_t{6}, int64_t{10}),
    mov_rm32(int64_t{10}, int64_t{9}, int64_t{8}),
    add_rr(int64_t{7}, int64_t{10}),
    mov_rm32(int64_t{10}, int64_t{9}, int64_t{12}),
    add_rr(int64_t{8}, int64_t{10}),
    mov_mr32(int64_t{4}, off, int64_t{0}),
    mov_mr32(int64_t{4}, (off + int64_t{4}), int64_t{1}),
    mov_mr32(int64_t{4}, (off + int64_t{8}), int64_t{2}),
    mov_mr32(int64_t{4}, (off + int64_t{12}), int64_t{3}),
    mov_mr32(int64_t{4}, (off + int64_t{16}), int64_t{5}),
    mov_mr32(int64_t{4}, (off + int64_t{20}), int64_t{6}),
    mov_mr32(int64_t{4}, (off + int64_t{24}), int64_t{7}),
    mov_mr32(int64_t{4}, (off + int64_t{28}), int64_t{8}),
    xor_rr(int64_t{0}, int64_t{0}),
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{3}, int64_t{3}),
    xor_rr(int64_t{5}, int64_t{5}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    xor_rr(int64_t{14}, int64_t{14}),
    mov_rm(int64_t{12}, int64_t{4}, (off + int64_t{56})),
    mov_rm(int64_t{13}, int64_t{4}, (off + int64_t{64})),
    mov_rm(int64_t{15}, int64_t{4}, (off + int64_t{72})),
    mov_rm(int64_t{7}, int64_t{4}, cslot)
  );
}

/// Alternate the instruction lists `r` and `v` one by one onto `acc` (stitching independent GPR and ZMM chains).
// local
[[nodiscard]] AlVal xa_simd_merge2(auto acc, auto r, auto v) {
  if (al_is_null(r) && al_is_null(v)) {
    return acc;
  } else if (al_is_null(r)) {
    return xa_simd_merge2(al_cons(al_head(v), acc), r, al_tail(v));
  } else if (al_is_null(v)) {
    return xa_simd_merge2(al_cons(al_head(r), acc), al_tail(r), v);
  } else {
    return xa_simd_merge2(al_cons(al_head(v), al_cons(al_head(r), acc)), al_tail(r), al_tail(v));
  }
}

/// AVX2 leaf, 449..511 bytes or any open above 448 bytes (.Lcc_mb): the keystream batch (blocks 1..8 at
/// [rsp + 384..895]) stitched with the GPR block 0, whose key is taken before the keystream store overwrites
/// [rsp + 384], then the AAD and the payload (.Lcc_tgo).
// local
[[nodiscard]] AlVal xa_simd_cc8_mid(auto acc) {
  const auto a0 = xa_asm(
    xa_simd_g1_init(
      xa_aead_cc8_ld(xa_asm(acc, label(".Lcc_mb"))),
      int64_t{912},
      int64_t{384}
    ),
    label(".Lcc_mb_r")
  );
  const auto a1 = xa_simd_merge2(
    a0,
    al_reverse(xa_simd_g1_dround(nullptr, int64_t{384})),
    al_reverse(xa_aead_cc8_dround(nullptr, nullptr, nullptr))
  );
  const auto a2 = xa_simd_g1_fin(
    xa_asm(
      xa_simd_gm(
        a1,
        sexp(int64_t{131}),
        int64_t{5},
        int64_t{4},
        int64_t{432},
        sexp(int64_t{1})
      ),
      jcc("ne", ".Lcc_mb_r")
    ),
    int64_t{912},
    int64_t{384}
  );
  return xa_asm(
    xa_aead_cc8_aad(
      xa_aead_cc8_fin(xa_aead_cc8_poly_key(a2, int64_t{384}), true),
      ".Lcc_maad"
    ),
    jmp(".Lcc_tgo")
  );
}

/// XOR 16 x 32 bytes at [rsi] with the keystream at [rsp + 384..895] into [rdi] through ymm0 (in == out safe).
// local
[[nodiscard]] AlVal xa_simd_ks_yxor(auto acc, auto i) {
  if (i > int64_t{15}) {
    return acc;
  } else {
    const auto o = (int64_t{32} * i);
    return xa_simd_ks_yxor(
      xa_aead_yst(
        xa_aead_ypxor_m(
          xa_aead_yld(acc, int64_t{0}, int64_t{6}, o),
          int64_t{0},
          int64_t{0},
          int64_t{4},
          (int64_t{384} + o)
        ),
        int64_t{7},
        o,
        int64_t{0}
      ),
      (i + int64_t{1})
    );
  }
}

/// VEX ymm ops for the 4-way Poly1305 below (VEX only: the AVX2 leaf also runs on hosts without AVX-512).
// local
[[nodiscard]] AlVal xa_simd_vy_mulqm(auto acc, auto dst, auto a, auto base, auto disp) {
  return xa_simd_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{244},
    dst,
    base,
    disp,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_and(auto acc, auto dst, auto a, auto b) {
  return xa_simd_vx(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{219},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_or(auto acc, auto dst, auto a, auto b) {
  return xa_simd_vx(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{235},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_orm(auto acc, auto dst, auto a, auto base, auto disp) {
  return xa_simd_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{235},
    dst,
    base,
    disp,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_sllq(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_vx(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    dst,
    int64_t{115},
    int64_t{6},
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_unpck(auto acc, auto dst, auto a, auto b, auto hi) {
  return xa_simd_vx(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    (al_truthy(hi) ? int64_t{109} : int64_t{108}),
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_blendm(auto acc, auto dst, auto a, auto base, auto disp, auto imm) {
  return xa_simd_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    a,
    int64_t{2},
    dst,
    base,
    disp,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_bcastq(auto acc, auto y, auto base, auto disp) {
  return xa_simd_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{89},
    y,
    base,
    disp,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vx_addq(auto acc, auto dst, auto a, auto b) {
  return xa_simd_vx(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{212},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vx_movq_xr(auto acc, auto x, auto gpr) {
  return xa_simd_vx(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{110},
    x,
    gpr,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vx_movq_rx(auto acc, auto gpr, auto x) {
  return xa_simd_vx(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{126},
    x,
    gpr,
    int64_t{-1}
  );
}

/// d[k] = sum over i of H[i] * (R[k - i] or 5 R[k - i + 5]) from [rsp + roff] / [rsp + soff].
// local
[[nodiscard]] AlVal xa_simd_p4_dot(auto acc, auto k, auto roff, auto soff, auto i) {
  if (i > int64_t{4}) {
    return acc;
  } else {
    const auto j = (k - i);
    const auto m = al_if((j < int64_t{0}), [&]() { return (soff + (int64_t{32} * (j + int64_t{4}))); }, [&]() { return (roff + (int64_t{32} * j)); });
    return xa_simd_p4_dot(
      [&]() -> AlVal {
        if (i == int64_t{0}) {
          return xa_simd_vy_mulqm(acc, (int64_t{5} + k), int64_t{0}, int64_t{4}, m);
        } else {
          return xa_simd_vy_addq(
            xa_simd_vy_mulqm(acc, int64_t{10}, i, int64_t{4}, m),
            (int64_t{5} + k),
            (int64_t{5} + k),
            int64_t{10}
          );
        }
      }(),
      k,
      roff,
      soff,
      (i + int64_t{1})
    );
  }
}

/// Two independent carries: limb[o1] = d[s1] & mask, d[n1] += d[s1] >> 26, and the same for (s2, o2, n2); one when
/// s1 = s2.
// local
[[nodiscard]] AlVal xa_simd_p4_carry2(auto acc, auto s1, auto o1, auto n1, auto s2, auto o2, auto n2) {
  if (s1 == s2) {
    return xa_simd_vy_addq(
      xa_simd_vy_and(xa_simd_vy_srlq(acc, int64_t{10}, s1, int64_t{26}), o1, s1, int64_t{15}),
      n1,
      n1,
      int64_t{10}
    );
  } else {
    const auto a0 = xa_simd_vy_and(
      xa_simd_vy_and(
        xa_simd_vy_srlq(
          xa_simd_vy_srlq(acc, int64_t{10}, s1, int64_t{26}),
          int64_t{11},
          s2,
          int64_t{26}
        ),
        o1,
        s1,
        int64_t{15}
      ),
      o2,
      s2,
      int64_t{15}
    );
    return xa_simd_vy_addq(xa_simd_vy_addq(a0, n1, n1, int64_t{10}), n2, n2, int64_t{11});
  }
}

/// H = H * (R at [rsp + roff], 5 R[1..4] at [rsp + soff]) mod 2^130 - 5, lazily carried into 26-bit limbs through two
/// interleaved chains (d0 -> d1 -> d2 -> h3 and d3 -> d4 -> 5 h0 -> h1), then h3 -> h4.
// local
[[nodiscard]] AlVal xa_simd_p4_mul(auto acc, auto roff, auto soff) {
  const auto a0 = xa_simd_p4_dot(
    xa_simd_p4_dot(
      xa_simd_p4_dot(
        xa_simd_p4_dot(
          xa_simd_p4_dot(acc, int64_t{0}, roff, soff, int64_t{0}),
          int64_t{1},
          roff,
          soff,
          int64_t{0}
        ),
        int64_t{2},
        roff,
        soff,
        int64_t{0}
      ),
      int64_t{3},
      roff,
      soff,
      int64_t{0}
    ),
    int64_t{4},
    roff,
    soff,
    int64_t{0}
  );
  const auto a1 = xa_simd_p4_carry2(
    a0,
    int64_t{5},
    int64_t{0},
    int64_t{6},
    int64_t{8},
    int64_t{3},
    int64_t{9}
  );
  const auto a2 = xa_simd_vy_and(
    xa_simd_vy_and(
      xa_simd_vy_srlq(
        xa_simd_vy_srlq(a1, int64_t{10}, int64_t{6}, int64_t{26}),
        int64_t{11},
        int64_t{9},
        int64_t{26}
      ),
      int64_t{1},
      int64_t{6},
      int64_t{15}
    ),
    int64_t{4},
    int64_t{9},
    int64_t{15}
  );
  const auto a3 = xa_simd_vy_addq(
    xa_simd_vy_addq(
      xa_simd_vy_sllq(
        xa_simd_vy_addq(a2, int64_t{7}, int64_t{7}, int64_t{10}),
        int64_t{12},
        int64_t{11},
        int64_t{2}
      ),
      int64_t{0},
      int64_t{0},
      int64_t{11}
    ),
    int64_t{0},
    int64_t{0},
    int64_t{12}
  );
  return xa_simd_p4_carry2(
    xa_simd_p4_carry2(
      a3,
      int64_t{7},
      int64_t{2},
      int64_t{3},
      int64_t{0},
      int64_t{0},
      int64_t{1}
    ),
    int64_t{3},
    int64_t{3},
    int64_t{4},
    int64_t{3},
    int64_t{3},
    int64_t{4}
  );
}

/// H += the 4 blocks at [rcx] (each with its 2^128 pad bit), rcx += 64.
// local
[[nodiscard]] AlVal xa_simd_p4_add(auto acc) {
  const auto a0 = xa_simd_vy_unpck(
    xa_simd_vy_ld(
      xa_simd_vy_ld(acc, int64_t{10}, int64_t{1}, int64_t{0}),
      int64_t{11},
      int64_t{1},
      int64_t{32}
    ),
    int64_t{12},
    int64_t{10},
    int64_t{11},
    nullptr
  );
  const auto a1 = xa_simd_vy_addq(
    xa_simd_vy_and(
      xa_simd_vy_unpck(a0, int64_t{13}, int64_t{10}, int64_t{11}, true),
      int64_t{10},
      int64_t{12},
      int64_t{15}
    ),
    int64_t{0},
    int64_t{0},
    int64_t{10}
  );
  const auto a2 = xa_simd_vy_addq(
    xa_simd_vy_and(
      xa_simd_vy_srlq(a1, int64_t{10}, int64_t{12}, int64_t{26}),
      int64_t{10},
      int64_t{10},
      int64_t{15}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{10}
  );
  const auto a3 = xa_simd_vy_or(
    xa_simd_vy_sllq(
      xa_simd_vy_srlq(a2, int64_t{10}, int64_t{12}, int64_t{52}),
      int64_t{11},
      int64_t{13},
      int64_t{12}
    ),
    int64_t{10},
    int64_t{10},
    int64_t{11}
  );
  const auto a4 = xa_simd_vy_srlq(
    xa_simd_vy_addq(
      xa_simd_vy_and(a3, int64_t{10}, int64_t{10}, int64_t{15}),
      int64_t{2},
      int64_t{2},
      int64_t{10}
    ),
    int64_t{10},
    int64_t{13},
    int64_t{14}
  );
  const auto a5 = xa_simd_vy_srlq(
    xa_simd_vy_addq(
      xa_simd_vy_and(a4, int64_t{10}, int64_t{10}, int64_t{15}),
      int64_t{3},
      int64_t{3},
      int64_t{10}
    ),
    int64_t{10},
    int64_t{13},
    int64_t{40}
  );
  return xa_asm(
    xa_simd_vy_addq(
      xa_simd_vy_orm(a5, int64_t{10}, int64_t{10}, int64_t{4}, int64_t{1600}),
      int64_t{4},
      int64_t{4},
      int64_t{10}
    ),
    add_ri(int64_t{1}, int64_t{64})
  );
}

/// Store ymm0..4 to [rsp + roff] and, when `s`, 5 * ymm1..4 to [rsp + soff].
// local
[[nodiscard]] AlVal xa_simd_p4_st(auto acc, auto roff, auto soff, auto s, auto i) {
  if (i > int64_t{4}) {
    return acc;
  } else {
    const auto a0 = xa_simd_vy_st(acc, int64_t{4}, (roff + (int64_t{32} * i)), i);
    return xa_simd_p4_st(
      [&]() -> AlVal {
        if ((i == int64_t{0}) || (!al_truthy(s))) {
          return a0;
        } else {
          return xa_simd_vy_st(
            xa_simd_vy_addq(
              xa_simd_vy_sllq(a0, int64_t{10}, i, int64_t{2}),
              int64_t{10},
              int64_t{10},
              i
            ),
            int64_t{4},
            (soff + (int64_t{32} * i) + int64_t{-32}),
            int64_t{10}
          );
        }
      }(),
      roff,
      soff,
      s,
      (i + int64_t{1})
    );
  }
}

/// Split the 130-bit value r14 (low), rbx (mid), rbp (top) into 26-bit limbs rax, r8, r9, r10, rdx (clobbers rbp).
// local
[[nodiscard]] AlVal xa_simd_p4_split(auto acc) {
  return xa_asm(
    acc,
    mov_ri(int64_t{2}, int64_t{67108863}),
    mov_rr(int64_t{0}, int64_t{14}),
    and_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{8}, int64_t{14}),
    shr_ri(int64_t{8}, int64_t{26}),
    and_rr(int64_t{8}, int64_t{2}),
    mov_rr(int64_t{9}, int64_t{14}),
    shr_ri(int64_t{9}, int64_t{52}),
    mov_rr(int64_t{10}, int64_t{3}),
    shl_ri(int64_t{10}, int64_t{12}),
    or_rr(int64_t{9}, int64_t{10}),
    and_rr(int64_t{9}, int64_t{2}),
    mov_rr(int64_t{10}, int64_t{3}),
    shr_ri(int64_t{10}, int64_t{14}),
    and_rr(int64_t{10}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{3}),
    shr_ri(int64_t{2}, int64_t{40}),
    shl_ri(int64_t{5}, int64_t{24}),
    or_rr(int64_t{2}, int64_t{5})
  );
}

/// Horizontal sum of the 4 lanes of ymm i into GPR g (vextracti128, vpaddq, vpshufd, vpaddq, vmovq through xmm10).
// local
[[nodiscard]] AlVal xa_simd_p4_hsum(auto acc, auto i, auto g) {
  const auto a0 = xa_simd_vx(
    xa_simd_vx_addq(
      xa_simd_vx(
        acc,
        int64_t{1},
        int64_t{1},
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{57},
        i,
        int64_t{10},
        int64_t{1}
      ),
      i,
      i,
      int64_t{10}
    ),
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{112},
    int64_t{10},
    i,
    int64_t{78}
  );
  return xa_simd_vx_movq_rx(xa_simd_vx_addq(a0, i, i, int64_t{10}), g, i);
}

/// RC limb i: r^4 (in ymm i) with lanes 1, 2, 3 blended from r^2, r^3 and r.
// local
[[nodiscard]] AlVal xa_simd_p4_rc(auto acc, auto i) {
  if (i > int64_t{4}) {
    return acc;
  } else {
    const auto o = (int64_t{32} * i);
    const auto a0 = xa_simd_vy_blendm(
      xa_simd_vy_blendm(acc, i, i, int64_t{4}, (int64_t{1920} + o), int64_t{12}),
      i,
      i,
      int64_t{4},
      (int64_t{2080} + o),
      int64_t{48}
    );
    return xa_simd_p4_rc(
      xa_simd_vy_blendm(a0, i, i, int64_t{4}, (int64_t{1632} + o), int64_t{192}),
      (i + int64_t{1})
    );
  }
}

/// Carry the summed limbs r8, r9, r10, rax (limb 3), rdx (limb 4) and pack them into r14 (low), rbx (mid), rbp (top).
// local
[[nodiscard]] AlVal xa_simd_p4_pack(auto acc) {
  return xa_asm(
    acc,
    mov_rr(int64_t{3}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{3}),
    mov_ri(int64_t{14}, int64_t{67108863}),
    mov_rr(int64_t{3}, int64_t{8}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{8}, int64_t{14}),
    add_rr(int64_t{9}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{9}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{9}, int64_t{14}),
    add_rr(int64_t{10}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{10}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{10}, int64_t{14}),
    add_rr(int64_t{2}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{2}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{2}, int64_t{14}),
    add_rr(int64_t{0}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{0}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{0}, int64_t{14}),
    add_rr(int64_t{8}, int64_t{3}),
    shl_ri(int64_t{3}, int64_t{2}),
    add_rr(int64_t{8}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{8}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{8}, int64_t{14}),
    add_rr(int64_t{9}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{9}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{9}, int64_t{14}),
    add_rr(int64_t{10}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{10}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{10}, int64_t{14}),
    add_rr(int64_t{2}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{2}),
    shr_ri(int64_t{3}, int64_t{26}),
    and_rr(int64_t{2}, int64_t{14}),
    add_rr(int64_t{0}, int64_t{3}),
    mov_rr(int64_t{14}, int64_t{9}),
    shl_ri(int64_t{14}, int64_t{26}),
    or_rr(int64_t{14}, int64_t{8}),
    mov_rr(int64_t{3}, int64_t{10}),
    shl_ri(int64_t{3}, int64_t{52}),
    or_rr(int64_t{14}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{10}),
    shr_ri(int64_t{3}, int64_t{12}),
    shl_ri(int64_t{2}, int64_t{14}),
    or_rr(int64_t{3}, int64_t{2}),
    mov_rr(int64_t{5}, int64_t{0}),
    shl_ri(int64_t{5}, int64_t{40}),
    or_rr(int64_t{3}, int64_t{5}),
    mov_rr(int64_t{5}, int64_t{0}),
    shr_ri(int64_t{5}, int64_t{24})
  );
}

/// Open hash pass of the AVX2 leaf for in_len >= 1024 (.Lcc_vp; shorter inputs go straight to .Lcc_hrest): H_aad from
/// r14/rbx/rbp enters lane 0, every whole 64-byte chunk at rcx goes through the 4 lanes (H = H * r^4 + chunk), RC folds
/// the lanes, the sum is packed back into r14/rbx/rbp, the tables are wiped, and .Lcc_hrest hashes the tail.
// local
[[nodiscard]] AlVal xa_simd_cc8_vpoly(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label(".Lcc_vp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{952}),
    cmp_ri(int64_t{0}, int64_t{1024}),
    jcc("b", ".Lcc_hrest"),
    mov_ri(int64_t{0}, int64_t{67108863}),
    mov_mr(int64_t{4}, int64_t{1568}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{16777216}),
    mov_mr(int64_t{4}, int64_t{1600}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{2240}, int64_t{14}),
    mov_mr(int64_t{4}, int64_t{2248}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{2256}, int64_t{5}),
    mov_rr(int64_t{14}, int64_t{11}),
    mov_rm(int64_t{3}, int64_t{4}, int64_t{920}),
    xor_rr(int64_t{5}, int64_t{5})
  );
  const auto a1 = xa_simd_vy_bcastq(
    xa_simd_vy_bcastq(xa_simd_p4_split(a0), int64_t{15}, int64_t{4}, int64_t{1568}),
    int64_t{14},
    int64_t{4},
    int64_t{1600}
  );
  const auto a2 = xa_asm(
    xa_simd_vy_st(
      xa_simd_vy_st(a1, int64_t{4}, int64_t{1568}, int64_t{15}),
      int64_t{4},
      int64_t{1600},
      int64_t{14}
    ),
    mov_mr(int64_t{4}, int64_t{1632}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{1664}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{1696}, int64_t{9}),
    mov_mr(int64_t{4}, int64_t{1728}, int64_t{10}),
    mov_mr(int64_t{4}, int64_t{1760}, int64_t{2})
  );
  const auto a3 = xa_simd_vy_bcastq(
    xa_simd_vy_bcastq(
      xa_simd_vy_bcastq(
        xa_simd_vy_bcastq(
          xa_simd_vy_bcastq(a2, int64_t{0}, int64_t{4}, int64_t{1632}),
          int64_t{1},
          int64_t{4},
          int64_t{1664}
        ),
        int64_t{2},
        int64_t{4},
        int64_t{1696}
      ),
      int64_t{3},
      int64_t{4},
      int64_t{1728}
    ),
    int64_t{4},
    int64_t{4},
    int64_t{1760}
  );
  const auto a4 = xa_simd_p4_mul(
    xa_simd_p4_st(a3, int64_t{1632}, int64_t{1792}, true, int64_t{0}),
    int64_t{1632},
    int64_t{1792}
  );
  const auto a5 = xa_simd_p4_mul(
    xa_simd_p4_st(a4, int64_t{1920}, int64_t{0}, nullptr, int64_t{0}),
    int64_t{1632},
    int64_t{1792}
  );
  const auto a6 = xa_simd_p4_mul(
    xa_simd_p4_st(a5, int64_t{2080}, int64_t{0}, nullptr, int64_t{0}),
    int64_t{1632},
    int64_t{1792}
  );
  const auto a9 = xa_asm(
    xa_simd_p4_st(
      xa_simd_p4_rc(
        xa_simd_p4_st(a6, int64_t{992}, int64_t{1152}, true, int64_t{0}),
        int64_t{0}
      ),
      int64_t{1280},
      int64_t{1440},
      true,
      int64_t{0}
    ),
    mov_rm(int64_t{14}, int64_t{4}, int64_t{2240}),
    mov_rm(int64_t{3}, int64_t{4}, int64_t{2248}),
    mov_rm(int64_t{5}, int64_t{4}, int64_t{2256})
  );
  const auto a10 = xa_simd_vx_movq_xr(
    xa_simd_vx_movq_xr(
      xa_simd_vx_movq_xr(
        xa_simd_vx_movq_xr(
          xa_simd_vx_movq_xr(xa_simd_p4_split(a9), int64_t{0}, int64_t{0}),
          int64_t{1},
          int64_t{8}
        ),
        int64_t{2},
        int64_t{9}
      ),
      int64_t{3},
      int64_t{10}
    ),
    int64_t{4},
    int64_t{2}
  );
  const auto a11 = xa_asm(xa_simd_p4_add(a10), jmp(".Lcc_vpc"), label(".Lcc_vpl"));
  const auto a12 = xa_asm(
    xa_simd_addq_m(
      xa_asm(
        xa_simd_p4_add(xa_simd_p4_mul(a11, int64_t{992}, int64_t{1152})),
        label(".Lcc_vpc"),
        mov_rm(int64_t{0}, int64_t{4}, int64_t{952}),
        and_ri(int64_t{0}, int64_t{-64})
      ),
      int64_t{0},
      int64_t{4},
      int64_t{968}
    ),
    cmp_rr(int64_t{1}, int64_t{0}),
    jcc("b", ".Lcc_vpl")
  );
  const auto a13 = xa_simd_p4_hsum(
    xa_simd_p4_hsum(
      xa_simd_p4_hsum(
        xa_simd_p4_mul(a12, int64_t{1280}, int64_t{1440}),
        int64_t{0},
        int64_t{8}
      ),
      int64_t{1},
      int64_t{9}
    ),
    int64_t{2},
    int64_t{10}
  );
  const auto a14 = xa_simd_p4_pack(xa_simd_p4_hsum(xa_simd_p4_hsum(a13, int64_t{3}, int64_t{0}), int64_t{4}, int64_t{2}));
  return xa_asm(
    xa_simd_vy_wipe(
      xa_simd_vy_xor(a14, int64_t{0}, int64_t{0}, int64_t{0}),
      int64_t{992},
      int64_t{40}
    ),
    jmp(".Lcc_hrest")
  );
}

/// AVX2 payload after the key and AAD (.Lcc_tgo): seal XORs the keystream at [rsp + 384] (.Lcc_txor); open only
/// hashes the input ciphertext (.Lcc_vp, then .Lcc_hrest) and, after its tag verified (.Lcc_dec), XORs the first 512
/// bytes (or a whole input below 512 bytes) with that kept keystream and the rest with batches from counter 9. Returns
/// 1 through .Lcc_exit.
// local
[[nodiscard]] AlVal xa_simd_cc8_dec(auto acc) {
  const auto a0 = xa_asm(
    xa_simd_cc8_vpoly(
      xa_asm(
        acc,
        label(".Lcc_tgo"),
        mov_rm(int64_t{0}, int64_t{4}, int64_t{912}),
        mov_rm(int64_t{0}, int64_t{0}, int64_t{64}),
        test_rr(int64_t{0}, int64_t{0}),
        jcc("ne", ".Lcc_vp"),
        jmp(".Lcc_txor")
      )
    ),
    label(".Lcc_dec")
  );
  const auto a1 = xa_asm(
    xa_aead_ldq(xa_aead_cc8_io(a0), int64_t{0}, int64_t{4}, int64_t{952}),
    cmp_ri(int64_t{0}, int64_t{512}),
    jcc("b", ".Lcc_dt")
  );
  const auto a2 = xa_asm(
    xa_aead_ldq(
      xa_asm(xa_aead_cc8_advance(xa_simd_ks_yxor(a1, int64_t{0})), label(".Lcc_dl")),
      int64_t{0},
      int64_t{4},
      int64_t{952}
    ),
    cmp_ri(int64_t{0}, int64_t{512}),
    jcc("b", ".Lcc_dlt")
  );
  const auto a3 = xa_asm(
    xa_aead_cc8_advance(xa_aead_cc8_batch(a2, ".Lcc_db", nullptr, nullptr, nullptr)),
    jmp(".Lcc_dl"),
    label(".Lcc_dlt"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lcc_dok")
  );
  return xa_asm(
    xa_simd_ks_tail(
      xa_aead_cc8_batch(a3, ".Lcc_dk", nullptr, true, nullptr),
      ".Lcc_dt",
      int64_t{952},
      int64_t{384},
      ".Lcc_dok"
    ),
    mov_ri(int64_t{8}, int64_t{1}),
    jmp(".Lcc_exit")
  );
}

/// AVX2 leaf, seal of in_len >= 512 (an open goes to .Lcc_mb): batch 0 (8 blocks) stitched 1:1 with the GPR block-0
/// double rounds, XOR and advance, then the Poly1305 key from [rsp + 384], the AAD (rsi/rdi saved at [rsp + 384/392]),
/// and the hashing batch loop.
// local
[[nodiscard]] AlVal xa_simd_cc8_vg(auto acc) {
  const auto a0 = xa_asm(
    xa_simd_g1_init(
      xa_aead_cc8_ld(
        xa_aead_cc8_io(
          xa_asm(
            acc,
            label(".Lcc_vg"),
            mov_rm(int64_t{0}, int64_t{7}, int64_t{64}),
            test_rr(int64_t{0}, int64_t{0}),
            jcc("ne", ".Lcc_mb")
          )
        )
      ),
      int64_t{912},
      int64_t{384}
    ),
    label(".Lcc_vg_r")
  );
  const auto a1 = xa_simd_merge2(
    a0,
    al_reverse(xa_simd_g1_dround(nullptr, int64_t{384})),
    al_reverse(xa_aead_cc8_dround(nullptr, nullptr, nullptr))
  );
  const auto a2 = xa_simd_g1_fin(
    xa_asm(
      xa_simd_gm(
        a1,
        sexp(int64_t{131}),
        int64_t{5},
        int64_t{4},
        int64_t{432},
        sexp(int64_t{1})
      ),
      jcc("ne", ".Lcc_vg_r")
    ),
    int64_t{912},
    int64_t{384}
  );
  const auto a3 = xa_aead_cc8_advance(
    xa_aead_cc8_fin(
      xa_asm(
        a2,
        mov_rm(int64_t{6}, int64_t{7}, int64_t{32}),
        mov_rm(int64_t{7}, int64_t{7}, int64_t{48})
      ),
      nullptr
    )
  );
  const auto a4 = xa_asm(
    xa_aead_stq(
      xa_aead_stq(
        xa_aead_cc8_poly_key(a3, int64_t{384}),
        int64_t{4},
        int64_t{384},
        int64_t{6}
      ),
      int64_t{4},
      int64_t{392},
      int64_t{7}
    ),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{912}),
    mov_rm(int64_t{1}, int64_t{0}, int64_t{16}),
    mov_rm(int64_t{6}, int64_t{0}, int64_t{24})
  );
  return xa_asm(
    xa_aead_poly_buf(a4, ".Lcc_vaad"),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{384}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{392}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{968}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{912}),
    mov_rm(int64_t{0}, int64_t{0}, int64_t{80}),
    test_ri(int64_t{0}, int64_t{16}),
    jcc("e", ".Lcc_loop"),
    jmp(".Lcz_loop")
  );
}

/// Carry-reduce radix-2^44 6-reg accumulator (19..24) into canonical (16..18) using 25..26 and M44=27, M42=28.
// local
[[nodiscard]] AlVal xa_simd_ifma_carry(auto acc, auto ll) {
  const auto a0 = xa_simd_p5_andq(
    xa_simd_p5_sllq(
      xa_simd_p5_srlq(acc, ll, int64_t{25}, int64_t{19}, int64_t{44}),
      ll,
      int64_t{20},
      int64_t{20},
      int64_t{8}
    ),
    ll,
    int64_t{16},
    int64_t{19},
    int64_t{27}
  );
  const auto a1 = xa_simd_p5_addq(
    xa_simd_p5_addq(a0, ll, int64_t{21}, int64_t{21}, int64_t{25}),
    ll,
    int64_t{21},
    int64_t{21},
    int64_t{20}
  );
  const auto a2 = xa_simd_p5_andq(
    xa_simd_p5_sllq(
      xa_simd_p5_srlq(a1, ll, int64_t{25}, int64_t{21}, int64_t{44}),
      ll,
      int64_t{22},
      int64_t{22},
      int64_t{8}
    ),
    ll,
    int64_t{17},
    int64_t{21},
    int64_t{27}
  );
  const auto a3 = xa_simd_p5_addq(
    xa_simd_p5_addq(a2, ll, int64_t{23}, int64_t{23}, int64_t{25}),
    ll,
    int64_t{23},
    int64_t{23},
    int64_t{22}
  );
  const auto a4 = xa_simd_p5_andq(
    xa_simd_p5_sllq(
      xa_simd_p5_srlq(a3, ll, int64_t{25}, int64_t{23}, int64_t{42}),
      ll,
      int64_t{24},
      int64_t{24},
      int64_t{10}
    ),
    ll,
    int64_t{18},
    int64_t{23},
    int64_t{28}
  );
  const auto a5 = xa_simd_p5_sllq(
    xa_simd_p5_addq(a4, ll, int64_t{25}, int64_t{25}, int64_t{24}),
    ll,
    int64_t{26},
    int64_t{25},
    int64_t{2}
  );
  const auto a6 = xa_simd_p5_addq(
    xa_simd_p5_addq(a5, ll, int64_t{16}, int64_t{16}, int64_t{25}),
    ll,
    int64_t{16},
    int64_t{16},
    int64_t{26}
  );
  return xa_simd_p5_addq(
    xa_simd_p5_andq(
      xa_simd_p5_srlq(a6, ll, int64_t{25}, int64_t{16}, int64_t{44}),
      ll,
      int64_t{16},
      int64_t{16},
      int64_t{27}
    ),
    ll,
    int64_t{17},
    int64_t{17},
    int64_t{25}
  );
}

/// Multiply scalar XMM radix-2^44 H (xmm16..18) by P (xmm3..5) and 20*P[1..2] (xmm6..7) into xmm16..18.
// local
[[nodiscard]] AlVal xa_simd_ifma_xmul(auto acc) {
  const auto a0 = xa_simd_vpxorq(
    xa_simd_vpxorq(
      xa_simd_vpxorq(
        xa_simd_vpxorq(
          xa_simd_vpxorq(
            xa_simd_vpxorq(acc, int64_t{0}, int64_t{19}, int64_t{19}, int64_t{19}),
            int64_t{0},
            int64_t{20},
            int64_t{20},
            int64_t{20}
          ),
          int64_t{0},
          int64_t{21},
          int64_t{21},
          int64_t{21}
        ),
        int64_t{0},
        int64_t{22},
        int64_t{22},
        int64_t{22}
      ),
      int64_t{0},
      int64_t{23},
      int64_t{23},
      int64_t{23}
    ),
    int64_t{0},
    int64_t{24},
    int64_t{24},
    int64_t{24}
  );
  const auto a1 = xa_simd_pmadd52h(
    xa_simd_pmadd52l(
      xa_simd_pmadd52h(
        xa_simd_pmadd52l(
          xa_simd_pmadd52h(
            xa_simd_pmadd52l(a0, int64_t{0}, int64_t{19}, int64_t{16}, int64_t{3}),
            int64_t{0},
            int64_t{20},
            int64_t{16},
            int64_t{3}
          ),
          int64_t{0},
          int64_t{21},
          int64_t{16},
          int64_t{4}
        ),
        int64_t{0},
        int64_t{22},
        int64_t{16},
        int64_t{4}
      ),
      int64_t{0},
      int64_t{23},
      int64_t{16},
      int64_t{5}
    ),
    int64_t{0},
    int64_t{24},
    int64_t{16},
    int64_t{5}
  );
  const auto a2 = xa_simd_pmadd52h(
    xa_simd_pmadd52l(
      xa_simd_pmadd52h(
        xa_simd_pmadd52l(
          xa_simd_pmadd52h(
            xa_simd_pmadd52l(a1, int64_t{0}, int64_t{19}, int64_t{17}, int64_t{7}),
            int64_t{0},
            int64_t{20},
            int64_t{17},
            int64_t{7}
          ),
          int64_t{0},
          int64_t{21},
          int64_t{17},
          int64_t{3}
        ),
        int64_t{0},
        int64_t{22},
        int64_t{17},
        int64_t{3}
      ),
      int64_t{0},
      int64_t{23},
      int64_t{17},
      int64_t{4}
    ),
    int64_t{0},
    int64_t{24},
    int64_t{17},
    int64_t{4}
  );
  const auto a3 = xa_simd_pmadd52h(
    xa_simd_pmadd52l(
      xa_simd_pmadd52h(
        xa_simd_pmadd52l(
          xa_simd_pmadd52h(
            xa_simd_pmadd52l(a2, int64_t{0}, int64_t{19}, int64_t{18}, int64_t{6}),
            int64_t{0},
            int64_t{20},
            int64_t{18},
            int64_t{6}
          ),
          int64_t{0},
          int64_t{21},
          int64_t{18},
          int64_t{7}
        ),
        int64_t{0},
        int64_t{22},
        int64_t{18},
        int64_t{7}
      ),
      int64_t{0},
      int64_t{23},
      int64_t{18},
      int64_t{3}
    ),
    int64_t{0},
    int64_t{24},
    int64_t{18},
    int64_t{3}
  );
  return xa_simd_ifma_carry(a3, int64_t{0});
}

/// Accumulate 8-way ZMM H (zmm16..18) * [rsp + roff + {0,64,128,192,256}] into d0..d2 lo/hi (zmm19..24).
/// Preloads p0 (used 6x) into zmm25 and s2 (used 4x) into zmm26, keeping zmm30/31 free for counter/step16.
// local
[[nodiscard]] AlVal xa_simd_ifma_macc(auto acc, auto roff) {
  const auto a0 = xa_simd_zld(
    xa_simd_zld(acc, int64_t{25}, int64_t{4}, roff),
    int64_t{26},
    int64_t{4},
    (roff + int64_t{256})
  );
  const auto a1 = xa_simd_zpmadd52hm(
    xa_simd_zpmadd52lm(
      xa_simd_zpmadd52hm(
        xa_simd_zpmadd52lm(
          xa_simd_pmadd52h(
            xa_simd_pmadd52l(a0, int64_t{2}, int64_t{19}, int64_t{16}, int64_t{25}),
            int64_t{2},
            int64_t{20},
            int64_t{16},
            int64_t{25}
          ),
          int64_t{21},
          int64_t{16},
          int64_t{4},
          (roff + int64_t{64})
        ),
        int64_t{22},
        int64_t{16},
        int64_t{4},
        (roff + int64_t{64})
      ),
      int64_t{23},
      int64_t{16},
      int64_t{4},
      (roff + int64_t{128})
    ),
    int64_t{24},
    int64_t{16},
    int64_t{4},
    (roff + int64_t{128})
  );
  const auto a2 = xa_simd_zpmadd52hm(
    xa_simd_zpmadd52lm(
      xa_simd_pmadd52h(
        xa_simd_pmadd52l(
          xa_simd_pmadd52h(
            xa_simd_pmadd52l(a1, int64_t{2}, int64_t{19}, int64_t{17}, int64_t{26}),
            int64_t{2},
            int64_t{20},
            int64_t{17},
            int64_t{26}
          ),
          int64_t{2},
          int64_t{21},
          int64_t{17},
          int64_t{25}
        ),
        int64_t{2},
        int64_t{22},
        int64_t{17},
        int64_t{25}
      ),
      int64_t{23},
      int64_t{17},
      int64_t{4},
      (roff + int64_t{64})
    ),
    int64_t{24},
    int64_t{17},
    int64_t{4},
    (roff + int64_t{64})
  );
  return xa_simd_pmadd52h(
    xa_simd_pmadd52l(
      xa_simd_pmadd52h(
        xa_simd_pmadd52l(
          xa_simd_zpmadd52hm(
            xa_simd_zpmadd52lm(a2, int64_t{19}, int64_t{18}, int64_t{4}, (roff + int64_t{192})),
            int64_t{20},
            int64_t{18},
            int64_t{4},
            (roff + int64_t{192})
          ),
          int64_t{2},
          int64_t{21},
          int64_t{18},
          int64_t{26}
        ),
        int64_t{2},
        int64_t{22},
        int64_t{18},
        int64_t{26}
      ),
      int64_t{2},
      int64_t{23},
      int64_t{18},
      int64_t{25}
    ),
    int64_t{2},
    int64_t{24},
    int64_t{18},
    int64_t{25}
  );
}

/// Unpack 8 x 16-byte ciphertext blocks at [rcx + off] into radix-2^44 (o0, o1, o2) with +2^128 pad bit.
// local
[[nodiscard]] AlVal xa_simd_ifma_unpack(auto acc, auto o0, auto o1, auto o2, auto off) {
  const auto a0 = xa_simd_p5_unpckh(
    xa_simd_p5_unpckl(
      xa_simd_zld(
        xa_simd_zld(acc, int64_t{25}, int64_t{1}, off),
        int64_t{26},
        int64_t{1},
        (off + int64_t{64})
      ),
      o0,
      int64_t{25},
      int64_t{26}
    ),
    o2,
    int64_t{25},
    int64_t{26}
  );
  const auto a1 = xa_simd_ztern(
    xa_simd_p5_sllq(
      xa_simd_p5_srlq(a0, int64_t{2}, o1, o0, int64_t{44}),
      int64_t{2},
      int64_t{25},
      o2,
      int64_t{20}
    ),
    o1,
    int64_t{25},
    int64_t{27},
    int64_t{168}
  );
  const auto a2 = xa_simd_p5_andq(a1, int64_t{2}, o0, o0, int64_t{27});
  return xa_simd_p5_orq(
    xa_simd_p5_srlq(a2, int64_t{2}, o2, o2, int64_t{24}),
    int64_t{2},
    o2,
    o2,
    int64_t{29}
  );
}

/// Compute XMM `dst = 20 * src` via `((src << 2) + src) << 2` using xmm25 as scratch.
// local
[[nodiscard]] AlVal xa_simd_ifma_mul20(auto acc, auto dst, auto src) {
  return xa_simd_p5_sllq(
    xa_simd_p5_addq(
      xa_simd_p5_sllq(acc, int64_t{0}, int64_t{25}, src, int64_t{2}),
      int64_t{0},
      int64_t{25},
      int64_t{25},
      src
    ),
    int64_t{0},
    dst,
    int64_t{25},
    int64_t{2}
  );
}

/// Store xmm(16+li) lane 0 into R_comb lane `ln` and 20x into S_comb (li=1,2) via register vmovq (zero STLF).
// local
[[nodiscard]] AlVal xa_simd_ifma_stlane(auto acc, auto li, auto ln) {
  if (li > int64_t{2}) {
    return acc;
  } else {
    const auto a0 = xa_asm(
      xa_simd_vmovq_rx(acc, int64_t{0}, (int64_t{16} + li)),
      mov_mr(int64_t{4}, (int64_t{2176} + (int64_t{64} * li) + (int64_t{8} * ln)), int64_t{0})
    );
    const auto a1 = [&]() -> AlVal {
      if (li > int64_t{0}) {
        return xa_asm(
          a0,
          mov_rr(int64_t{8}, int64_t{0}),
          shl_ri(int64_t{8}, int64_t{2}),
          add_rr(int64_t{8}, int64_t{0}),
          shl_ri(int64_t{8}, int64_t{2}),
          mov_mr(
            int64_t{4},
            (int64_t{2368} + (int64_t{64} * (li - int64_t{1})) + (int64_t{8} * ln)),
            int64_t{8}
          )
        );
      } else {
        return a0;
      }
    }();
    return xa_simd_ifma_stlane(a1, (li + int64_t{1}), ln);
  }
}

/// Broadcast xmm16..18 into [rsp + base + {0,64,128}] and 20*xmm17..18 into [rsp + base + {192,256}].
// local
[[nodiscard]] AlVal xa_simd_ifma_bcast_pow(auto acc, auto base) {
  return xa_simd_ifma_bcast_lp(acc, base, int64_t{0});
}

/// Recursive limb helper for `xa-simd-ifma-bcast-pow` (reg-to-reg vpbroadcastq, zero STLF).
// local
[[nodiscard]] AlVal xa_simd_ifma_bcast_lp(auto acc, auto base, auto li) {
  if (li > int64_t{2}) {
    return acc;
  } else {
    const auto a0 = xa_simd_zst(
      xa_simd_zbcastqr(acc, int64_t{25}, (int64_t{16} + li)),
      int64_t{4},
      (base + (int64_t{64} * li)),
      int64_t{25}
    );
    const auto a1 = [&]() -> AlVal {
      if (li > int64_t{0}) {
        return xa_simd_zst(
          xa_simd_zbcastqr(
            xa_simd_ifma_mul20(a0, int64_t{26}, (int64_t{16} + li)),
            int64_t{25},
            int64_t{26}
          ),
          int64_t{4},
          (base + int64_t{192} + (int64_t{64} * (li - int64_t{1}))),
          int64_t{25}
        );
      } else {
        return a0;
      }
    }();
    return xa_simd_ifma_bcast_lp(a1, base, (li + int64_t{1}));
  }
}

/// Populate R_comb/S_comb with r^1..r^8 in lane order (7,5,3,1,6,4,2,0), leaving r^8 in xmm16..18.
// local
[[nodiscard]] AlVal xa_simd_ifma_pows(auto acc, auto lanes) {
  const auto a0 = xa_simd_ifma_stlane(acc, int64_t{0}, al_head(lanes));
  if (al_is_null(al_tail(lanes))) {
    return a0;
  } else {
    return xa_simd_ifma_pows(xa_simd_ifma_xmul(a0), al_tail(lanes));
  }
}

/// Copy xmm16..18 into multiplier xmm3..5 and set xmm6..7 = 20 * xmm4..5.
// local
[[nodiscard]] AlVal xa_simd_ifma_set_mul(auto acc) {
  return xa_simd_ifma_mul20(
    xa_simd_ifma_mul20(
      xa_simd_vmovq64(
        xa_simd_vmovq64(
          xa_simd_vmovq64(acc, int64_t{0}, int64_t{3}, int64_t{16}),
          int64_t{0},
          int64_t{4},
          int64_t{17}
        ),
        int64_t{0},
        int64_t{5},
        int64_t{18}
      ),
      int64_t{6},
      int64_t{4}
    ),
    int64_t{7},
    int64_t{5}
  );
}

/// Initialize IFMA constants (zmm27..29), R_comb/S_comb, R8/S8, R16/S16, R24/S24, R32/S32, and zero H (zmm16..18).
// local
[[nodiscard]] AlVal xa_simd_ifma_poly_init(auto acc) {
  const auto a0 = xa_asm(
    acc,
    mov_ri(int64_t{10}, int64_t{17592186044415LL}),
    mov_ri(int64_t{8}, int64_t{4398046511103LL}),
    mov_ri(int64_t{9}, int64_t{1099511627776LL})
  );
  const auto a1 = xa_simd_zbcastqr(
    xa_simd_zbcastqr(
      xa_simd_zbcastqr(
        xa_simd_vmovq_xr(
          xa_simd_vmovq_xr(
            xa_simd_vmovq_xr(a0, int64_t{27}, int64_t{10}),
            int64_t{28},
            int64_t{8}
          ),
          int64_t{29},
          int64_t{9}
        ),
        int64_t{27},
        int64_t{27}
      ),
      int64_t{28},
      int64_t{28}
    ),
    int64_t{29},
    int64_t{29}
  );
  const auto a2 = xa_simd_vmovq_xr(
    xa_asm(a1, mov_rr(int64_t{0}, int64_t{11}), and_rr(int64_t{0}, int64_t{10})),
    int64_t{16},
    int64_t{0}
  );
  const auto a3 = xa_simd_vmovq_xr(
    xa_asm(
      a2,
      mov_rm(int64_t{8}, int64_t{4}, int64_t{1064}),
      mov_rr(int64_t{0}, int64_t{11}),
      shr_ri(int64_t{0}, int64_t{44}),
      mov_rr(int64_t{9}, int64_t{8}),
      shl_ri(int64_t{9}, int64_t{20}),
      or_rr(int64_t{0}, int64_t{9}),
      and_rr(int64_t{0}, int64_t{10})
    ),
    int64_t{17},
    int64_t{0}
  );
  const auto a4 = xa_simd_vmovq_xr(
    xa_asm(a3, mov_rr(int64_t{0}, int64_t{8}), shr_ri(int64_t{0}, int64_t{24})),
    int64_t{18},
    int64_t{0}
  );
  const auto a5 = xa_simd_ifma_set_mul(
    xa_simd_ifma_bcast_pow(
      xa_simd_ifma_pows(
        xa_simd_ifma_set_mul(a4),
        sexp(
          int64_t{7},
          int64_t{5},
          int64_t{3},
          int64_t{1},
          int64_t{6},
          int64_t{4},
          int64_t{2},
          int64_t{0}
        )
      ),
      int64_t{2496}
    )
  );
  const auto a6 = xa_simd_ifma_bcast_pow(xa_simd_ifma_xmul(a5), int64_t{2816});
  const auto a7 = xa_simd_ifma_bcast_pow(xa_simd_ifma_xmul(a6), int64_t{3136});
  const auto a8 = xa_simd_ifma_bcast_pow(xa_simd_ifma_xmul(a7), int64_t{3456});
  return xa_simd_vpxorq(
    xa_simd_vpxorq(
      xa_simd_vpxorq(a8, int64_t{2}, int64_t{16}, int64_t{16}, int64_t{16}),
      int64_t{2},
      int64_t{17},
      int64_t{17},
      int64_t{17}
    ),
    int64_t{2},
    int64_t{18},
    int64_t{18},
    int64_t{18}
  );
}

/// Broadcast `n` sequential dwords from `[base + srcoff]` into `[rsp + dstoff + 64*i]` using zmm0.
// local
[[nodiscard]] AlVal xa_simd_vcc_bcast_dws(auto acc, auto base, auto srcoff, auto dstoff, auto n) {
  if (n == int64_t{0}) {
    return acc;
  } else {
    return xa_simd_vcc_bcast_dws(
      xa_simd_zst(
        xa_simd_zbcastd(acc, int64_t{0}, base, srcoff),
        int64_t{4},
        dstoff,
        int64_t{0}
      ),
      base,
      (srcoff + int64_t{4}),
      (dstoff + int64_t{64}),
      (n - int64_t{1})
    );
  }
}

/// Initialize vertical ChaCha20 S_INIT[0..11, 13..15] at [rsp+1216..2175], counter zmm30, and step-16 zmm31.
// local
[[nodiscard]] AlVal xa_simd_vcc_init(auto acc) {
  const auto a0 = xa_simd_vcc_bcast_dws(
    xa_simd_store_u32s(
      acc,
      int64_t{0},
      int64_t{3800},
      sexp(int64_t{1634760805}, int64_t{857760878}, int64_t{2036477234}, int64_t{1797285236})
    ),
    int64_t{4},
    int64_t{3800},
    int64_t{1216},
    int64_t{4}
  );
  const auto a1 = xa_simd_vcc_bcast_dws(
    xa_simd_ldq(
      xa_simd_ldq(a0, int64_t{9}, int64_t{4}, int64_t{1056}),
      int64_t{0},
      int64_t{9},
      int64_t{0}
    ),
    int64_t{0},
    int64_t{0},
    int64_t{1472},
    int64_t{8}
  );
  const auto a2 = xa_simd_vcc_bcast_dws(
    xa_simd_ldq(a1, int64_t{0}, int64_t{9}, int64_t{8}),
    int64_t{0},
    int64_t{0},
    int64_t{1984},
    int64_t{3}
  );
  const auto a3 = xa_simd_zld(
    xa_simd_store_u32s(
      a2,
      int64_t{0},
      int64_t{3840},
      sexp(
        int64_t{1},
        int64_t{5},
        int64_t{9},
        int64_t{13},
        int64_t{2},
        int64_t{6},
        int64_t{10},
        int64_t{14},
        int64_t{3},
        int64_t{7},
        int64_t{11},
        int64_t{15},
        int64_t{4},
        int64_t{8},
        int64_t{12},
        int64_t{16}
      )
    ),
    int64_t{30},
    int64_t{4},
    int64_t{3840}
  );
  return xa_simd_zbcastd(
    xa_simd_store_u32s(a3, int64_t{0}, int64_t{3800}, sexp(int64_t{16})),
    int64_t{31},
    int64_t{4},
    int64_t{3800}
  );
}

/// Emit 2-lane staggered quarter-round half: x += y, z ^= x, z = rol(z, rot) with optional Poly ops after ALU.
// local
[[nodiscard]] AlVal xa_simd_vcc_qr2(auto acc, auto x0, auto x1, auto y0, auto y1, auto z0, auto z1, auto rot) {
  return xa_simd_zprold(
    xa_simd_zprold(
      xa_simd_zxor(
        xa_simd_zxor(xa_simd_zaddd(xa_simd_zaddd(acc, x0, x0, y0), x1, x1, y1), z0, z0, x0),
        z1,
        z1,
        x1
      ),
      z0,
      z0,
      rot
    ),
    z1,
    z1,
    rot
  );
}

// local
[[nodiscard]] AlVal xa_simd_vcc_qr2_st(auto acc, auto x0, auto x1, auto y0, auto y1, auto z0, auto z1, auto rot, auto pv) {
  const auto p1 = xa_simd_push_n(
    xa_simd_zaddd(xa_simd_zaddd(acc, x0, x0, y0), x1, x1, y1),
    pv,
    int64_t{1}
  );
  const auto p2 = xa_simd_push_n(
    xa_simd_zxor(xa_simd_zxor(al_head(p1), z0, z0, x0), z1, z1, x1),
    al_tail(p1),
    int64_t{1}
  );
  return al_cons(xa_simd_zprold(xa_simd_zprold(al_head(p2), z0, z0, rot), z1, z1, rot), al_tail(p2));
}

/// Emit one full staggered 16-block vertical ChaCha20 double round (96 ZMM ops, hides vprold latency).
// local
[[nodiscard]] AlVal xa_simd_vcc_dround(auto acc) {
  const auto a0 = xa_simd_vcc_qr2(
    xa_simd_vcc_qr2(
      acc,
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{5},
      int64_t{12},
      int64_t{13},
      int64_t{16}
    ),
    int64_t{8},
    int64_t{9},
    int64_t{12},
    int64_t{13},
    int64_t{4},
    int64_t{5},
    int64_t{12}
  );
  const auto a1 = xa_simd_vcc_qr2(
    xa_simd_vcc_qr2(
      a0,
      int64_t{2},
      int64_t{3},
      int64_t{6},
      int64_t{7},
      int64_t{14},
      int64_t{15},
      int64_t{16}
    ),
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{5},
    int64_t{12},
    int64_t{13},
    int64_t{8}
  );
  const auto a2 = xa_simd_vcc_qr2(
    xa_simd_vcc_qr2(
      a1,
      int64_t{10},
      int64_t{11},
      int64_t{14},
      int64_t{15},
      int64_t{6},
      int64_t{7},
      int64_t{12}
    ),
    int64_t{8},
    int64_t{9},
    int64_t{12},
    int64_t{13},
    int64_t{4},
    int64_t{5},
    int64_t{7}
  );
  const auto a3 = xa_simd_vcc_qr2(
    xa_simd_vcc_qr2(
      a2,
      int64_t{2},
      int64_t{3},
      int64_t{6},
      int64_t{7},
      int64_t{14},
      int64_t{15},
      int64_t{8}
    ),
    int64_t{10},
    int64_t{11},
    int64_t{14},
    int64_t{15},
    int64_t{6},
    int64_t{7},
    int64_t{7}
  );
  const auto a4 = xa_simd_vcc_qr2(
    xa_simd_vcc_qr2(
      a3,
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{6},
      int64_t{15},
      int64_t{12},
      int64_t{16}
    ),
    int64_t{10},
    int64_t{11},
    int64_t{15},
    int64_t{12},
    int64_t{5},
    int64_t{6},
    int64_t{12}
  );
  const auto a5 = xa_simd_vcc_qr2(
    xa_simd_vcc_qr2(
      a4,
      int64_t{2},
      int64_t{3},
      int64_t{7},
      int64_t{4},
      int64_t{13},
      int64_t{14},
      int64_t{16}
    ),
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{6},
    int64_t{15},
    int64_t{12},
    int64_t{8}
  );
  const auto a6 = xa_simd_vcc_qr2(
    xa_simd_vcc_qr2(
      a5,
      int64_t{8},
      int64_t{9},
      int64_t{13},
      int64_t{14},
      int64_t{7},
      int64_t{4},
      int64_t{12}
    ),
    int64_t{10},
    int64_t{11},
    int64_t{15},
    int64_t{12},
    int64_t{5},
    int64_t{6},
    int64_t{7}
  );
  return xa_simd_vcc_qr2(
    xa_simd_vcc_qr2(
      a6,
      int64_t{2},
      int64_t{3},
      int64_t{7},
      int64_t{4},
      int64_t{13},
      int64_t{14},
      int64_t{8}
    ),
    int64_t{8},
    int64_t{9},
    int64_t{13},
    int64_t{14},
    int64_t{7},
    int64_t{4},
    int64_t{7}
  );
}

/// Emit one staggered vertical ChaCha20 double round smart-stitched with Poly1305 list `pv`.
// local
[[nodiscard]] AlVal xa_simd_vcc_dround_st(auto acc, auto pv) {
  const auto p0 = xa_simd_vcc_qr2_st(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{5},
    int64_t{12},
    int64_t{13},
    int64_t{16},
    pv
  );
  const auto p1 = xa_simd_vcc_qr2_st(
    al_head(p0),
    int64_t{8},
    int64_t{9},
    int64_t{12},
    int64_t{13},
    int64_t{4},
    int64_t{5},
    int64_t{12},
    al_tail(p0)
  );
  const auto p2 = xa_simd_vcc_qr2_st(
    al_head(p1),
    int64_t{2},
    int64_t{3},
    int64_t{6},
    int64_t{7},
    int64_t{14},
    int64_t{15},
    int64_t{16},
    al_tail(p1)
  );
  const auto p3 = xa_simd_vcc_qr2_st(
    al_head(p2),
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{5},
    int64_t{12},
    int64_t{13},
    int64_t{8},
    al_tail(p2)
  );
  const auto p4 = xa_simd_vcc_qr2_st(
    al_head(p3),
    int64_t{10},
    int64_t{11},
    int64_t{14},
    int64_t{15},
    int64_t{6},
    int64_t{7},
    int64_t{12},
    al_tail(p3)
  );
  const auto p5 = xa_simd_vcc_qr2_st(
    al_head(p4),
    int64_t{8},
    int64_t{9},
    int64_t{12},
    int64_t{13},
    int64_t{4},
    int64_t{5},
    int64_t{7},
    al_tail(p4)
  );
  const auto p6 = xa_simd_vcc_qr2_st(
    al_head(p5),
    int64_t{2},
    int64_t{3},
    int64_t{6},
    int64_t{7},
    int64_t{14},
    int64_t{15},
    int64_t{8},
    al_tail(p5)
  );
  const auto p7 = xa_simd_vcc_qr2_st(
    al_head(p6),
    int64_t{10},
    int64_t{11},
    int64_t{14},
    int64_t{15},
    int64_t{6},
    int64_t{7},
    int64_t{7},
    al_tail(p6)
  );
  const auto p8 = xa_simd_vcc_qr2_st(
    al_head(p7),
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{6},
    int64_t{15},
    int64_t{12},
    int64_t{16},
    al_tail(p7)
  );
  const auto p9 = xa_simd_vcc_qr2_st(
    al_head(p8),
    int64_t{10},
    int64_t{11},
    int64_t{15},
    int64_t{12},
    int64_t{5},
    int64_t{6},
    int64_t{12},
    al_tail(p8)
  );
  const auto p10 = xa_simd_vcc_qr2_st(
    al_head(p9),
    int64_t{2},
    int64_t{3},
    int64_t{7},
    int64_t{4},
    int64_t{13},
    int64_t{14},
    int64_t{16},
    al_tail(p9)
  );
  const auto p11 = xa_simd_vcc_qr2_st(
    al_head(p10),
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{6},
    int64_t{15},
    int64_t{12},
    int64_t{8},
    al_tail(p10)
  );
  const auto p12 = xa_simd_vcc_qr2_st(
    al_head(p11),
    int64_t{8},
    int64_t{9},
    int64_t{13},
    int64_t{14},
    int64_t{7},
    int64_t{4},
    int64_t{12},
    al_tail(p11)
  );
  const auto p13 = xa_simd_vcc_qr2_st(
    al_head(p12),
    int64_t{10},
    int64_t{11},
    int64_t{15},
    int64_t{12},
    int64_t{5},
    int64_t{6},
    int64_t{7},
    al_tail(p12)
  );
  const auto p14 = xa_simd_vcc_qr2_st(
    al_head(p13),
    int64_t{2},
    int64_t{3},
    int64_t{7},
    int64_t{4},
    int64_t{13},
    int64_t{14},
    int64_t{8},
    al_tail(p13)
  );
  const auto p15 = xa_simd_vcc_qr2_st(
    al_head(p14),
    int64_t{8},
    int64_t{9},
    int64_t{13},
    int64_t{14},
    int64_t{7},
    int64_t{4},
    int64_t{7},
    al_tail(p14)
  );
  return al_head(xa_simd_push_n(al_head(p15), al_tail(p15), int64_t{64}));
}

/// Load initial vertical ChaCha20 state zmm0..15 from S_INIT + counter zmm30.
// local
[[nodiscard]] AlVal xa_simd_vcc_load_lp(auto acc, auto w) {
  if (w > int64_t{15}) {
    return acc;
  } else if (w == int64_t{12}) {
    return xa_simd_vcc_load_lp(
      xa_simd_vmovq64(acc, int64_t{2}, int64_t{12}, int64_t{30}),
      int64_t{13}
    );
  } else {
    return xa_simd_vcc_load_lp(
      xa_simd_zld(
        acc,
        w,
        int64_t{4},
        (int64_t{1216} + (int64_t{64} * al_if((w > int64_t{12}), [&]() { return (w - int64_t{1}); }, [&]() { return w; })))
      ),
      (w + int64_t{1})
    );
  }
}

/// Feed-forward zmm0..15 += S_INIT + zmm30 and advance zmm30 += zmm31.
// local
[[nodiscard]] AlVal xa_simd_vcc_ff_lp(auto acc, auto w) {
  if (w > int64_t{15}) {
    return xa_simd_zaddd(acc, int64_t{30}, int64_t{30}, int64_t{31});
  } else if (w == int64_t{12}) {
    return xa_simd_vcc_ff_lp(
      xa_simd_zaddd(acc, int64_t{12}, int64_t{12}, int64_t{30}),
      int64_t{13}
    );
  } else {
    return xa_simd_vcc_ff_lp(
      xa_simd_zadddm(
        acc,
        w,
        w,
        int64_t{4},
        (int64_t{1216} + (int64_t{64} * al_if((w > int64_t{12}), [&]() { return (w - int64_t{1}); }, [&]() { return w; })))
      ),
      (w + int64_t{1})
    );
  }
}

/// Stage 1+2 of 16x16 vertical ChaCha20 dword transpose for word group g=0..3 (uses zmm19..22).
// local
[[nodiscard]] AlVal xa_simd_vcc_tr12(auto acc, auto g) {
  if (g > int64_t{3}) {
    return acc;
  } else {
    const auto a = (int64_t{4} * g);
    const auto b = (a + int64_t{1});
    const auto c = (a + int64_t{2});
    const auto d = (a + int64_t{3});
    const auto a0 = xa_simd_zpunpckhdq(
      xa_simd_zpunpckldq(
        xa_simd_zpunpckhdq(xa_simd_zpunpckldq(acc, int64_t{19}, a, b), int64_t{20}, a, b),
        int64_t{21},
        c,
        d
      ),
      int64_t{22},
      c,
      d
    );
    const auto a1 = xa_simd_p5_unpckh(
      xa_simd_p5_unpckl(
        xa_simd_p5_unpckh(
          xa_simd_p5_unpckl(a0, a, int64_t{19}, int64_t{21}),
          b,
          int64_t{19},
          int64_t{21}
        ),
        c,
        int64_t{20},
        int64_t{22}
      ),
      d,
      int64_t{20},
      int64_t{22}
    );
    return xa_simd_vcc_tr12(a1, (g + int64_t{1}));
  }
}

/// Stage 3+4 of 16x16 transpose + XOR/store for residue r=0..3 (uses zmm19..22).
// local
[[nodiscard]] AlVal xa_simd_vcc_tr34(auto acc, auto r, auto ks) {
  if (r > int64_t{3}) {
    return acc;
  } else {
    const auto a = r;
    const auto b = (r + int64_t{4});
    const auto c = (r + int64_t{8});
    const auto d = (r + int64_t{12});
    const auto off = (int64_t{256} * r);
    const auto a0 = xa_simd_zshuf64(
      xa_simd_zshuf64(
        xa_simd_zshuf64(
          xa_simd_zshuf64(acc, int64_t{19}, a, b, int64_t{68}),
          int64_t{20},
          a,
          b,
          int64_t{238}
        ),
        int64_t{21},
        c,
        d,
        int64_t{68}
      ),
      int64_t{22},
      c,
      d,
      int64_t{238}
    );
    const auto a1 = xa_simd_zshuf64(
      xa_simd_zshuf64(
        xa_simd_zshuf64(
          xa_simd_zshuf64(a0, a, int64_t{19}, int64_t{21}, int64_t{136}),
          b,
          int64_t{19},
          int64_t{21},
          int64_t{221}
        ),
        c,
        int64_t{20},
        int64_t{22},
        int64_t{136}
      ),
      d,
      int64_t{20},
      int64_t{22},
      int64_t{221}
    );
    const auto a2 = [&]() -> AlVal {
      if (al_truthy(ks)) {
        return xa_simd_zst(
          xa_simd_zst(
            xa_simd_zst(xa_simd_zst(a1, int64_t{4}, off, a), int64_t{4}, (off + int64_t{64}), b),
            int64_t{4},
            (off + int64_t{128}),
            c
          ),
          int64_t{4},
          (off + int64_t{192}),
          d
        );
      } else {
        const auto x0 = xa_simd_zst(xa_simd_zxorm(a1, a, a, int64_t{6}, off), int64_t{7}, off, a);
        const auto x1 = xa_simd_zst(
          xa_simd_zxorm(x0, b, b, int64_t{6}, (off + int64_t{64})),
          int64_t{7},
          (off + int64_t{64}),
          b
        );
        const auto x2 = xa_simd_zst(
          xa_simd_zxorm(x1, c, c, int64_t{6}, (off + int64_t{128})),
          int64_t{7},
          (off + int64_t{128}),
          c
        );
        return xa_simd_zst(
          xa_simd_zxorm(x2, d, d, int64_t{6}, (off + int64_t{192})),
          int64_t{7},
          (off + int64_t{192}),
          d
        );
      }
    }();
    return xa_simd_vcc_tr34(a2, (r + int64_t{1}), ks);
  }
}

/// Feed-forward, transpose 16 blocks, and XOR to [rdi] (or store keystream to [rsp+0..1023] when ks=t).
// local
[[nodiscard]] AlVal xa_simd_vcc_out(auto acc, auto ks) {
  return xa_simd_vcc_tr34(
    xa_simd_vcc_tr12(xa_simd_vcc_ff_lp(acc, int64_t{0}), int64_t{0}),
    int64_t{0},
    ks
  );
}

/// Unstitched 16-block vertical ChaCha20 batch using r8 as the 10-round counter.
// local
[[nodiscard]] AlVal xa_simd_vcc_batch(auto acc, auto p, auto ks) {
  const auto a0 = xa_asm(
    xa_simd_vcc_load_lp(acc, int64_t{0}),
    mov_ri(int64_t{8}, int64_t{10}),
    label(al_cat(p, "_r"))
  );
  const auto a1 = xa_asm(
    xa_simd_vcc_dround(a0),
    sub_ri(int64_t{8}, int64_t{1}),
    jcc("ne", al_cat(p, "_r"))
  );
  return xa_simd_vcc_out(a1, ks);
}

/// Emit IFMA Poly1305 slice `s` (0..9) of one 1,024 B (2 x 512 B) 4-chunk delayed-carry step.
// local
[[nodiscard]] AlVal xa_simd_ifma_slice(auto acc, auto s) {
  const auto k = al_mod(s, int64_t{5});
  if (k == int64_t{0}) {
    return xa_simd_ifma_macc(
      xa_simd_vpxorq(
        xa_simd_vpxorq(
          xa_simd_vpxorq(
            xa_simd_ifma_unpack(acc, int64_t{19}, int64_t{21}, int64_t{23}, int64_t{384}),
            int64_t{2},
            int64_t{20},
            int64_t{20},
            int64_t{20}
          ),
          int64_t{2},
          int64_t{22},
          int64_t{22},
          int64_t{22}
        ),
        int64_t{2},
        int64_t{24},
        int64_t{24},
        int64_t{24}
      ),
      int64_t{3456}
    );
  } else if (k == int64_t{1}) {
    return xa_simd_ifma_macc(
      xa_simd_ifma_unpack(acc, int64_t{16}, int64_t{17}, int64_t{18}, int64_t{0}),
      int64_t{3136}
    );
  } else if (k == int64_t{2}) {
    return xa_simd_ifma_macc(
      xa_simd_ifma_unpack(acc, int64_t{16}, int64_t{17}, int64_t{18}, int64_t{128}),
      int64_t{2816}
    );
  } else if (k == int64_t{3}) {
    return xa_simd_ifma_macc(
      xa_simd_ifma_unpack(acc, int64_t{16}, int64_t{17}, int64_t{18}, int64_t{256}),
      int64_t{2496}
    );
  } else {
    return xa_asm(xa_simd_ifma_carry(acc, int64_t{2}), add_ri(int64_t{1}, int64_t{512}));
  }
}

/// Emit 10 vertical ChaCha20 double rounds smart-stitched with the 10 slices of 1,024 B IFMA Poly1305.
// local
[[nodiscard]] AlVal xa_simd_ifma_stitched_rnds(auto acc, auto r) {
  if (r == int64_t{10}) {
    return acc;
  } else {
    return xa_simd_ifma_stitched_rnds(
      xa_simd_vcc_dround_st(acc, al_reverse(xa_simd_ifma_slice(nullptr, r))),
      (r + int64_t{1})
    );
  }
}

/// Emit unstitched 1,024 B IFMA Poly1305 (slices 0..9, used for the final pending SEAL batch).
// local
[[nodiscard]] AlVal xa_simd_ifma_poly1024_lp(auto acc, auto s) {
  if (s == int64_t{10}) {
    return acc;
  } else {
    return xa_simd_ifma_poly1024_lp(xa_simd_ifma_slice(acc, s), (s + int64_t{1}));
  }
}

/// Horizontally sum all 8 qwords of zmm(16+li) (li=0..2) into [rsp + 1168 + 8*li] via vmovq (zero STLF).
// local
[[nodiscard]] AlVal xa_simd_ifma_hsum(auto acc, auto li) {
  if (li > int64_t{2}) {
    return acc;
  } else {
    const auto z = (int64_t{16} + li);
    const auto a0 = xa_simd_p5_addq(
      xa_simd_zshuf64(acc, int64_t{25}, z, z, int64_t{238}),
      int64_t{2},
      z,
      z,
      int64_t{25}
    );
    const auto a1 = xa_simd_p5_addq(
      xa_simd_zshuf64(a0, int64_t{25}, z, z, int64_t{85}),
      int64_t{2},
      z,
      z,
      int64_t{25}
    );
    const auto a2 = xa_simd_p5_addq(
      xa_simd_zpshufd(a1, int64_t{25}, z, int64_t{78}),
      int64_t{2},
      z,
      z,
      int64_t{25}
    );
    const auto a3 = xa_asm(
      xa_simd_vmovq_rx(a2, int64_t{0}, z),
      mov_mr(int64_t{4}, (int64_t{1168} + (int64_t{8} * li)), int64_t{0})
    );
    return xa_simd_ifma_hsum(a3, (li + int64_t{1}));
  }
}

/// Scale scalar H_aad (r14, rbx=3, rbp=5) by (r^64)^M (M = [ctx+40]>>10, public) and add into [rsp+1168..1184].
/// Uses xmm0..2 to save/restore acc_aad across base squarings (zero stack spills, zero STLF).
// local
[[nodiscard]] AlVal xa_simd_ifma_fold_aad(auto acc) {
  const auto a0 = xa_asm(
    acc,
    mov_rm(int64_t{0}, int64_t{4}, int64_t{1056}),
    mov_rm(int64_t{8}, int64_t{0}, int64_t{24}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", ".Lifma_fin_pack")
  );
  const auto a1 = xa_simd_ifma_set_mul(
    xa_simd_ifma_xmul(
      xa_simd_xld64(
        xa_simd_xld64(
          xa_simd_xld64(
            xa_simd_xld64(
              xa_simd_xld64(
                xa_simd_xld64(
                  xa_simd_xld64(
                    xa_simd_xld64(a0, int64_t{16}, int64_t{4}, int64_t{3456}),
                    int64_t{17},
                    int64_t{4},
                    int64_t{3520}
                  ),
                  int64_t{18},
                  int64_t{4},
                  int64_t{3584}
                ),
                int64_t{3},
                int64_t{4},
                int64_t{3456}
              ),
              int64_t{4},
              int64_t{4},
              int64_t{3520}
            ),
            int64_t{5},
            int64_t{4},
            int64_t{3584}
          ),
          int64_t{6},
          int64_t{4},
          int64_t{3648}
        ),
        int64_t{7},
        int64_t{4},
        int64_t{3712}
      )
    )
  );
  const auto a2 = xa_simd_vmovq_xr(
    xa_asm(
      a1,
      mov_ri(int64_t{10}, int64_t{17592186044415LL}),
      mov_rr(int64_t{0}, int64_t{14}),
      and_rr(int64_t{0}, int64_t{10})
    ),
    int64_t{16},
    int64_t{0}
  );
  const auto a3 = xa_simd_vmovq_xr(
    xa_asm(
      a2,
      mov_rr(int64_t{0}, int64_t{14}),
      shr_ri(int64_t{0}, int64_t{44}),
      mov_rr(int64_t{9}, int64_t{3}),
      shl_ri(int64_t{9}, int64_t{20}),
      or_rr(int64_t{0}, int64_t{9}),
      and_rr(int64_t{0}, int64_t{10})
    ),
    int64_t{17},
    int64_t{0}
  );
  const auto a4 = xa_simd_vmovq_xr(
    xa_asm(
      a3,
      mov_rr(int64_t{0}, int64_t{3}),
      shr_ri(int64_t{0}, int64_t{24}),
      mov_rr(int64_t{9}, int64_t{5}),
      shl_ri(int64_t{9}, int64_t{40}),
      or_rr(int64_t{0}, int64_t{9})
    ),
    int64_t{18},
    int64_t{0}
  );
  const auto a5 = xa_asm(
    a4,
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{1056}),
    mov_rm(int64_t{9}, int64_t{8}, int64_t{40}),
    shr_ri(int64_t{9}, int64_t{10}),
    label(".Lifma_aad_lp"),
    test_ri(int64_t{9}, int64_t{1}),
    jcc("e", ".Lifma_aad_sq")
  );
  const auto a6 = xa_asm(
    xa_simd_ifma_xmul(a5),
    label(".Lifma_aad_sq"),
    xor_rr(int64_t{0}, int64_t{0}),
    shr_ri(int64_t{9}, int64_t{1}),
    jcc("e", ".Lifma_aad_dn")
  );
  const auto a7 = xa_simd_ifma_set_mul(
    xa_simd_ifma_xmul(
      xa_simd_vmovq64(
        xa_simd_vmovq64(
          xa_simd_vmovq64(
            xa_simd_vmovq64(
              xa_simd_vmovq64(
                xa_simd_vmovq64(a6, int64_t{0}, int64_t{0}, int64_t{16}),
                int64_t{0},
                int64_t{1},
                int64_t{17}
              ),
              int64_t{0},
              int64_t{2},
              int64_t{18}
            ),
            int64_t{0},
            int64_t{16},
            int64_t{3}
          ),
          int64_t{0},
          int64_t{17},
          int64_t{4}
        ),
        int64_t{0},
        int64_t{18},
        int64_t{5}
      )
    )
  );
  const auto a8 = xa_asm(
    xa_simd_vmovq64(
      xa_simd_vmovq64(
        xa_simd_vmovq64(a7, int64_t{0}, int64_t{16}, int64_t{0}),
        int64_t{0},
        int64_t{17},
        int64_t{1}
      ),
      int64_t{0},
      int64_t{18},
      int64_t{2}
    ),
    jmp(".Lifma_aad_lp"),
    label(".Lifma_aad_dn")
  );
  const auto a9 = xa_asm(
    xa_simd_vmovq_rx(a8, int64_t{0}, int64_t{16}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{1168}),
    add_rr(int64_t{8}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{1168}, int64_t{8})
  );
  const auto a10 = xa_asm(
    xa_simd_vmovq_rx(a9, int64_t{0}, int64_t{17}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{1176}),
    add_rr(int64_t{8}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{1176}, int64_t{8})
  );
  return xa_asm(
    xa_simd_vmovq_rx(a10, int64_t{0}, int64_t{18}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{1184}),
    add_rr(int64_t{8}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{1184}, int64_t{8})
  );
}

/// Finalize 8-way ZMM IFMA Poly1305: multiply by R_comb, hsum, fold H_aad, carry-propagate -> scalar (r14, rbx=3, rbp=5).
// local
[[nodiscard]] AlVal xa_simd_ifma_finish(auto acc) {
  const auto a0 = xa_simd_vpxorq(
    xa_simd_vpxorq(
      xa_simd_vpxorq(
        xa_simd_vpxorq(
          xa_simd_vpxorq(
            xa_simd_vpxorq(acc, int64_t{2}, int64_t{19}, int64_t{19}, int64_t{19}),
            int64_t{2},
            int64_t{20},
            int64_t{20},
            int64_t{20}
          ),
          int64_t{2},
          int64_t{21},
          int64_t{21},
          int64_t{21}
        ),
        int64_t{2},
        int64_t{22},
        int64_t{22},
        int64_t{22}
      ),
      int64_t{2},
      int64_t{23},
      int64_t{23},
      int64_t{23}
    ),
    int64_t{2},
    int64_t{24},
    int64_t{24},
    int64_t{24}
  );
  const auto a1 = xa_simd_ifma_fold_aad(
    xa_simd_ifma_hsum(
      xa_simd_ifma_carry(xa_simd_ifma_macc(a0, int64_t{2176}), int64_t{2}),
      int64_t{0}
    )
  );
  return xa_asm(
    a1,
    label(".Lifma_fin_pack"),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{1168}),
    mov_rm(int64_t{9}, int64_t{4}, int64_t{1176}),
    mov_rm(int64_t{10}, int64_t{4}, int64_t{1184}),
    mov_ri(int64_t{2}, int64_t{17592186044415LL}),
    mov_ri(int64_t{0}, int64_t{4398046511103LL}),
    mov_rr(int64_t{3}, int64_t{8}),
    shr_ri(int64_t{3}, int64_t{44}),
    and_rr(int64_t{8}, int64_t{2}),
    add_rr(int64_t{9}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{9}),
    shr_ri(int64_t{3}, int64_t{44}),
    and_rr(int64_t{9}, int64_t{2}),
    add_rr(int64_t{10}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{10}),
    shr_ri(int64_t{3}, int64_t{42}),
    and_rr(int64_t{10}, int64_t{0}),
    add_rr(int64_t{8}, int64_t{3}),
    shl_ri(int64_t{3}, int64_t{2}),
    add_rr(int64_t{8}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{8}),
    shr_ri(int64_t{3}, int64_t{44}),
    and_rr(int64_t{8}, int64_t{2}),
    add_rr(int64_t{9}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{9}),
    shr_ri(int64_t{3}, int64_t{44}),
    and_rr(int64_t{9}, int64_t{2}),
    add_rr(int64_t{10}, int64_t{3}),
    mov_rr(int64_t{14}, int64_t{9}),
    shl_ri(int64_t{14}, int64_t{44}),
    or_rr(int64_t{14}, int64_t{8}),
    mov_rr(int64_t{3}, int64_t{9}),
    shr_ri(int64_t{3}, int64_t{20}),
    mov_rr(int64_t{5}, int64_t{10}),
    shl_ri(int64_t{5}, int64_t{24}),
    or_rr(int64_t{3}, int64_t{5}),
    mov_rr(int64_t{5}, int64_t{10}),
    shr_ri(int64_t{5}, int64_t{40})
  );
}

/// Initialize horizontal 16-block ChaCha20 ZMM state (zmm16..23, zmm27=0) for the non-IFMA path (preserves r1,r6,r7,r11).
// local
[[nodiscard]] AlVal xa_simd_cc16_hsetup(auto acc) {
  const auto a0 = xa_simd_ldq(acc, int64_t{9}, int64_t{4}, int64_t{1056});
  const auto a1 = xa_simd_zbcast(
    xa_simd_store_u32s(
      a0,
      int64_t{0},
      int64_t{1104},
      sexp(int64_t{1634760805}, int64_t{857760878}, int64_t{2036477234}, int64_t{1797285236})
    ),
    int64_t{16},
    int64_t{4},
    int64_t{1104}
  );
  const auto a2 = xa_simd_zbcast(
    xa_simd_zbcast(
      xa_simd_ldq(a1, int64_t{0}, int64_t{9}, int64_t{0}),
      int64_t{17},
      int64_t{0},
      int64_t{0}
    ),
    int64_t{18},
    int64_t{0},
    int64_t{16}
  );
  const auto a3 = xa_asm(
    xa_simd_ldq(a2, int64_t{8}, int64_t{9}, int64_t{8}),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr32(int64_t{4}, int64_t{1024}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{8}, int64_t{0}),
    mov_mr32(int64_t{4}, int64_t{1028}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{8}, int64_t{4}),
    mov_mr32(int64_t{4}, int64_t{1032}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{8}, int64_t{8}),
    mov_mr32(int64_t{4}, int64_t{1036}, int64_t{0})
  );
  const auto a4 = xa_simd_zld(
    xa_simd_store_u32s(
      xa_simd_zbcast(a3, int64_t{19}, int64_t{4}, int64_t{1024}),
      int64_t{0},
      int64_t{1104},
      sexp(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    int64_t{24},
    int64_t{4},
    int64_t{1104}
  );
  const auto a5 = xa_simd_zbcast(
    xa_simd_store_u32s(
      xa_simd_zaddd(a4, int64_t{19}, int64_t{19}, int64_t{24}),
      int64_t{0},
      int64_t{1104},
      sexp(int64_t{4}, int64_t{0}, int64_t{0}, int64_t{0})
    ),
    int64_t{24},
    int64_t{4},
    int64_t{1104}
  );
  const auto a6 = xa_simd_zaddd(
    xa_simd_zaddd(
      xa_simd_zaddd(a5, int64_t{20}, int64_t{19}, int64_t{24}),
      int64_t{21},
      int64_t{20},
      int64_t{24}
    ),
    int64_t{22},
    int64_t{21},
    int64_t{24}
  );
  return xa_simd_zxor(
    xa_simd_zbcast(
      xa_simd_store_u32s(
        a6,
        int64_t{0},
        int64_t{1104},
        sexp(int64_t{16}, int64_t{0}, int64_t{0}, int64_t{0})
      ),
      int64_t{23},
      int64_t{4},
      int64_t{1104}
    ),
    int64_t{27},
    int64_t{27},
    int64_t{27}
  );
}

/// Prologue + in-leaf block-0 Poly1305 OTK for rt_aead_chacha20_avx512 (3904 B = 61 x 64 B frame, preserves r7 = ctx).
// local
[[nodiscard]] AlVal xa_simd_cc16_setup(auto acc) {
  const auto a0 = xa_simd_stq(
    xa_asm(
      acc,
      label("rt_aead_chacha20_avx512"),
      push(int64_t{3}),
      push(int64_t{5}),
      push(int64_t{14}),
      sub_ri(int64_t{4}, int64_t{3904})
    ),
    int64_t{4},
    int64_t{1056},
    int64_t{7}
  );
  return xa_simd_cc16_mid(
    xa_asm(
      xa_simd_ldq(a0, int64_t{8}, int64_t{7}, int64_t{40}),
      cmp_ri(int64_t{8}, int64_t{960}),
      jcc("be", ".Lcz16_small"),
      mov_rm(int64_t{2}, int64_t{7}, int64_t{64}),
      test_rr(int64_t{2}, int64_t{2}),
      jcc("e", ".Lcz16_se"),
      cmp_ri(int64_t{8}, int64_t{1024}),
      jcc("ae", ".Lcz16_open"),
      label(".Lcz16_se"),
      mov_rm(int64_t{2}, int64_t{7}, int64_t{80}),
      test_ri(int64_t{2}, int64_t{128}),
      jcc("e", ".Lcz16_g1"),
      cmp_ri(int64_t{8}, int64_t{1024}),
      jcc("ae", ".Lifma_go"),
      label(".Lcz16_g1"),
      cmp_ri(int64_t{8}, int64_t{1024}),
      jcc("ae", ".Lcz16_vg")
    )
  );
}

/// 961..1023 bytes: the keystream batch (blocks 1..16 at [rsp + 0..1023]) stitched with the GPR block 0, the key and AAD,
/// then the shared tail.
// local
[[nodiscard]] AlVal xa_simd_cc16_mid(auto acc) {
  const auto a0 = xa_simd_cc16_otk(
    xa_simd_cc16_batch_g1(xa_simd_cc16_hsetup(acc), ".Lcz16_mb", true),
    int64_t{4},
    int64_t{1104}
  );
  return xa_asm(xa_simd_cc16_aadio(a0, ".Lcz16_maad"), jmp(".Lcz16_t8_go"));
}

/// Load the Poly1305 one-time key r || s from [base + disp]: clamped r0 in r11, r1 and s1 at [rsp + 1064/1072], pad s
/// at [rsp + 1040..1055], and h = 0.
// local
[[nodiscard]] AlVal xa_simd_cc16_otk(auto acc, auto base, auto disp) {
  const auto a1 = xa_simd_ldq(acc, int64_t{11}, base, disp);
  const auto a2 = xa_simd_ldq(
    xa_asm(
      a1,
      mov_ri(int64_t{8}, int64_t{1152921487695413247LL}),
      and_rr(int64_t{11}, int64_t{8})
    ),
    int64_t{9},
    base,
    (disp + int64_t{8})
  );
  const auto a3 = xa_simd_stq(
    xa_asm(
      a2,
      mov_ri(int64_t{8}, int64_t{1152921487695413244LL}),
      and_rr(int64_t{9}, int64_t{8})
    ),
    int64_t{4},
    int64_t{1064},
    int64_t{9}
  );
  const auto a4 = xa_simd_stq(
    xa_asm(
      a3,
      mov_rr(int64_t{10}, int64_t{9}),
      shr_ri(int64_t{10}, int64_t{2}),
      add_rr(int64_t{10}, int64_t{9})
    ),
    int64_t{4},
    int64_t{1072},
    int64_t{10}
  );
  const auto a5 = xa_simd_stq(
    xa_simd_ldq(
      xa_simd_stq(
        xa_simd_ldq(a4, int64_t{8}, base, (disp + int64_t{16})),
        int64_t{4},
        int64_t{1040},
        int64_t{8}
      ),
      int64_t{8},
      base,
      (disp + int64_t{24})
    ),
    int64_t{4},
    int64_t{1048},
    int64_t{8}
  );
  return xa_asm(
    a5,
    xor_rr(int64_t{14}, int64_t{14}),
    xor_rr(int64_t{3}, int64_t{3}),
    xor_rr(int64_t{5}, int64_t{5})
  );
}

/// AAD pass (label prefix `p`) and payload state: rsi = in, rdi = out, rcx = ciphertext base (in for open, out for
/// seal), remaining length at [rsp + 1080], ciphertext base at [rsp + 1096]; leaves rax = ctx.
// local
[[nodiscard]] AlVal xa_simd_cc16_aadio(auto acc, auto p) {
  return xa_simd_cc16_io(
    xa_simd_poly_buf(
      xa_simd_ldq(
        xa_simd_ldq(
          xa_simd_ldq(acc, int64_t{0}, int64_t{4}, int64_t{1056}),
          int64_t{1},
          int64_t{0},
          int64_t{16}
        ),
        int64_t{6},
        int64_t{0},
        int64_t{24}
      ),
      p
    )
  );
}

/// Payload state only (rsi, rdi, rcx, [rsp + 1080], [rsp + 1096] as above); leaves rax = ctx.
// local
[[nodiscard]] AlVal xa_simd_cc16_io(auto acc) {
  const auto a2 = xa_simd_ldq(
    xa_simd_ldq(
      xa_simd_ldq(
        xa_simd_ldq(acc, int64_t{0}, int64_t{4}, int64_t{1056}),
        int64_t{6},
        int64_t{0},
        int64_t{32}
      ),
      int64_t{7},
      int64_t{0},
      int64_t{48}
    ),
    int64_t{8},
    int64_t{0},
    int64_t{40}
  );
  return xa_simd_stq(
    xa_asm(
      xa_simd_ldq(
        xa_asm(
          xa_simd_stq(a2, int64_t{4}, int64_t{1080}, int64_t{8}),
          mov_rr(int64_t{1}, int64_t{7})
        ),
        int64_t{8},
        int64_t{0},
        int64_t{64}
      ),
      test_rr(int64_t{8}, int64_t{8}),
      cmovcc("ne", int64_t{1}, int64_t{6})
    ),
    int64_t{4},
    int64_t{1096},
    int64_t{1}
  );
}

/// in_len <= 960: one keystream batch with lane 15 counter 16 -> 0, so blocks 1..15 land at [rsp + 0..959] and
/// block 0 (the OTK) at [rsp + 960..1023]; then the AAD pass and the shared tail (zero scalar block-0 call).
// local
[[nodiscard]] AlVal xa_simd_cc16_small(auto acc) {
  const auto a0 = xa_simd_zst(
    xa_simd_cc16_hsetup(xa_asm(acc, label(".Lcz16_small"))),
    int64_t{4},
    int64_t{1104},
    int64_t{27}
  );
  const auto a1 = xa_simd_zxor(
    xa_simd_zld(
      xa_asm(
        a0,
        mov_ri(int64_t{0}, int64_t{16}),
        mov_mr32(int64_t{4}, int64_t{1152}, int64_t{0})
      ),
      int64_t{24},
      int64_t{4},
      int64_t{1104}
    ),
    int64_t{22},
    int64_t{22},
    int64_t{24}
  );
  const auto a2 = xa_simd_cc16_aadio(
    xa_simd_cc16_otk(xa_simd_cc16_batch(a1, ".Lcz16_bs", true), int64_t{4}, int64_t{960}),
    ".Lcz16_saad"
  );
  return xa_asm(
    xa_simd_ldq(a2, int64_t{0}, int64_t{4}, int64_t{1080}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lcz16_hr"),
    jmp(".Lcz16_t8_go")
  );
}

// local
[[nodiscard]] AlVal xa_simd_cc16_adv(auto acc) {
  return xa_simd_stq(
    xa_asm(
      xa_simd_ldq(
        xa_asm(acc, add_ri(int64_t{6}, int64_t{1024}), add_ri(int64_t{7}, int64_t{1024})),
        int64_t{0},
        int64_t{4},
        int64_t{1080}
      ),
      sub_ri(int64_t{0}, int64_t{1024})
    ),
    int64_t{4},
    int64_t{1080},
    int64_t{0}
  );
}

/// Stitched IFMA bulk seal path (invoked when flags&128 and in_len >= 1024; the open hashing loop is shared).
// local
[[nodiscard]] AlVal xa_simd_cc16_ifma_path(auto acc) {
  const auto a0 = xa_simd_cc16_ifma_b0(
    xa_simd_vcc_init(xa_simd_cc16_io(xa_asm(acc, label(".Lifma_go")))),
    ".Lifma_k",
    nullptr
  );
  const auto a2 = xa_simd_ifma_poly_init(xa_simd_cc16_otk_aad(a0, ".Lifma_aad"));
  const auto a3 = xa_asm(
    xa_simd_ldq(
      xa_asm(
        xa_simd_zaddd(
          xa_simd_zld(a2, int64_t{30}, int64_t{4}, int64_t{3840}),
          int64_t{30},
          int64_t{30},
          int64_t{31}
        ),
        label(".Lifma_lp")
      ),
      int64_t{0},
      int64_t{4},
      int64_t{1080}
    ),
    cmp_ri(int64_t{0}, int64_t{1024}),
    jcc("b", ".Lifma_lpend")
  );
  const auto a4 = xa_asm(
    xa_simd_cc16_adv(
      xa_simd_vcc_out(
        xa_simd_ifma_stitched_rnds(xa_simd_vcc_load_lp(a3, int64_t{0}), int64_t{0}),
        nullptr
      )
    ),
    jmp(".Lifma_lp"),
    label(".Lifma_lpend")
  );
  const auto a5 = xa_simd_ifma_poly1024_lp(xa_asm(a4, label(".Lifma_ohash")), int64_t{0});
  const auto a6 = xa_simd_ifma_finish(xa_simd_cc16_more(a5, ".Lifma_ohash"));
  const auto a7 = xa_asm(
    xa_simd_ldq(a6, int64_t{0}, int64_t{4}, int64_t{1080}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lcz16_hr")
  );
  return xa_asm(xa_simd_vcc_batch(a7, ".Lifma_bt", true), jmp(".Lcz16_t8_go"));
}

/// IFMA batch 0 (in_len >= 1024, label prefix `p`): vertical 16-block ChaCha20 rounds stitched 1:1 with the GPR block-0
/// double rounds (independent integer and vector pipes), so the Poly1305 key costs no extra latency. Seal (`ks` nil)
/// XORs [rsi] -> [rdi] and advances (its ciphertext hashing lags one batch); open (`ks` t) keeps the keystream at
/// [rsp + 0..1023]. Block 0 lands at [rsp + 1104..1135].
// local
[[nodiscard]] AlVal xa_simd_cc16_ifma_b0(auto acc, auto p, auto ks) {
  const auto a0 = xa_asm(
    xa_simd_g1_init(xa_simd_vcc_load_lp(acc, int64_t{0}), int64_t{1056}, int64_t{1104}),
    label(al_cat(p, "_r"))
  );
  const auto a1 = xa_simd_merge2(
    a0,
    al_reverse(xa_simd_g1_dround(nullptr, int64_t{1104})),
    al_reverse(xa_simd_vcc_dround(nullptr))
  );
  const auto a2 = xa_simd_g1_fin(
    xa_asm(
      xa_simd_gm(
        a1,
        sexp(int64_t{131}),
        int64_t{5},
        int64_t{4},
        int64_t{1152},
        sexp(int64_t{1})
      ),
      jcc("ne", al_cat(p, "_r"))
    ),
    int64_t{1056},
    int64_t{1104}
  );
  if (al_truthy(ks)) {
    return xa_simd_vcc_out(a2, true);
  } else {
    return xa_simd_cc16_adv(
      xa_simd_vcc_out(
        xa_asm(
          a2,
          mov_rm(int64_t{6}, int64_t{7}, int64_t{32}),
          mov_rm(int64_t{7}, int64_t{7}, int64_t{48})
        ),
        nullptr
      )
    );
  }
}

/// rsi = in, rdi = out (rax = ctx).
// local
[[nodiscard]] AlVal xa_simd_cc16_inout(auto acc) {
  return xa_simd_ldq(
    xa_simd_ldq(
      xa_simd_ldq(acc, int64_t{0}, int64_t{4}, int64_t{1056}),
      int64_t{6},
      int64_t{0},
      int64_t{32}
    ),
    int64_t{7},
    int64_t{0},
    int64_t{48}
  );
}

/// Jump to `lbl` while rcx is below the ciphertext base + (in_len & -1024), the end of the whole 1024-byte batches.
// local
[[nodiscard]] AlVal xa_simd_cc16_more(auto acc, auto lbl) {
  return xa_asm(
    xa_simd_addq_m(
      xa_asm(
        xa_simd_ldq(
          xa_simd_ldq(acc, int64_t{0}, int64_t{4}, int64_t{1056}),
          int64_t{0},
          int64_t{0},
          int64_t{40}
        ),
        and_ri(int64_t{0}, int64_t{-1024})
      ),
      int64_t{0},
      int64_t{4},
      int64_t{1096}
    ),
    cmp_rr(int64_t{1}, int64_t{0}),
    jcc("b", lbl)
  );
}

/// Open, in_len >= 1024: block 0 stitched into a keystream batch kept at [rsp + 0..1023] (blocks 1..16), the key and the
/// AAD, then every whole ciphertext batch is hashed from the input (IFMA at .Lifma_ohash, else 8-way vpmuludq) and the
/// tail at .Lcz16_hr. [rsp + 1080] = 0 routes both finishes to .Lcz16_hr; nothing is written before .Lcz16_dec (rsi and
/// rdi are still reloaded with in and out, so even the statically reachable seal-tail XOR only names the output).
// local
[[nodiscard]] AlVal xa_simd_cc16_open(auto acc) {
  const auto a0 = xa_asm(
    xa_simd_cc16_io(xa_asm(acc, label(".Lcz16_open"))),
    mov_rm(int64_t{2}, int64_t{0}, int64_t{80}),
    test_ri(int64_t{2}, int64_t{128}),
    jcc("e", ".Lcz16_ovp")
  );
  const auto a1 = xa_simd_cc16_otk_aad(
    xa_simd_cc16_ifma_b0(xa_simd_vcc_init(a0), ".Lifma_ok", true),
    ".Lifma_oaad"
  );
  const auto a2 = xa_asm(
    xa_simd_stq(
      xa_asm(xa_simd_cc16_inout(xa_simd_ifma_poly_init(a1)), xor_rr(int64_t{0}, int64_t{0})),
      int64_t{4},
      int64_t{1080},
      int64_t{0}
    ),
    jmp(".Lifma_ohash"),
    label(".Lcz16_ovp")
  );
  const auto a3 = xa_simd_cc16_otk_aad(
    xa_simd_cc16_batch_g1(xa_simd_cc16_hsetup(a2), ".Lcz16_og", true),
    ".Lcz16_oaad"
  );
  const auto a4 = xa_simd_p5_steps(
    xa_simd_p5_addchunk(
      xa_simd_p5_load_state(
        xa_simd_p5_init(xa_simd_cc16_inout(a3)),
        int64_t{2112},
        int64_t{2432}
      )
    ),
    int64_t{7}
  );
  const auto a5 = xa_asm(
    xa_simd_stq(
      xa_asm(xa_simd_p5_store_h(a4), xor_rr(int64_t{0}, int64_t{0})),
      int64_t{4},
      int64_t{1080},
      int64_t{0}
    ),
    jmp(".Lcz16_ohc"),
    label(".Lcz16_ohb")
  );
  const auto a6 = xa_asm(
    xa_simd_p5_store_h(xa_simd_p5_steps(xa_simd_p5_load_state(a5, int64_t{2112}, int64_t{2432}), int64_t{8})),
    label(".Lcz16_ohc")
  );
  return xa_asm(xa_simd_cc16_more(a6, ".Lcz16_ohb"), jmp(".Lcz16_pfin"));
}

/// XOR n x 64 bytes at [rsi] with the keystream at [rsp + 0..] into [rdi] through zmm24 (each load precedes its store,
/// so in == out is safe).
// local
[[nodiscard]] AlVal xa_simd_ks_xor(auto acc, auto i, auto n) {
  if (i >= n) {
    return acc;
  } else {
    const auto o = (int64_t{64} * i);
    return xa_simd_ks_xor(
      xa_simd_zst(
        xa_simd_zxorm(
          xa_simd_zld(acc, int64_t{24}, int64_t{6}, o),
          int64_t{24},
          int64_t{24},
          int64_t{4},
          o
        ),
        int64_t{7},
        o,
        int64_t{24}
      ),
      (i + int64_t{1}),
      n
    );
  }
}

/// Entry label `p`: XOR the [rsp + rem] remaining bytes at [rsi] with the keystream at [rsp + ks] into [rdi], 8 then 1
/// bytes at a time, then fall through to label `done` (clobbers rax, rdx, r9, r10; in == out safe).
// local
[[nodiscard]] AlVal xa_simd_ks_tail(auto acc, auto p, auto rem, auto ks, auto done) {
  const auto a0 = xa_asm(
    xa_simd_ldq(xa_asm(acc, label(p)), int64_t{0}, int64_t{4}, rem),
    mov_rr(int64_t{9}, int64_t{4}),
    add_ri(int64_t{9}, ks),
    label(al_cat(p, "8")),
    cmp_ri(int64_t{0}, int64_t{8}),
    jcc("b", al_cat(p, "1")),
    mov_rm(int64_t{10}, int64_t{6}, int64_t{0})
  );
  return xa_asm(
    xa_simd_xorq_m(a0, int64_t{10}, int64_t{9}, int64_t{0}),
    mov_mr(int64_t{7}, int64_t{0}, int64_t{10}),
    add_ri(int64_t{6}, int64_t{8}),
    add_ri(int64_t{7}, int64_t{8}),
    add_ri(int64_t{9}, int64_t{8}),
    sub_ri(int64_t{0}, int64_t{8}),
    jmp(al_cat(p, "8")),
    label(al_cat(p, "1")),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", done),
    label(al_cat(p, "1l")),
    movzx_rm8(int64_t{10}, int64_t{6}, int64_t{0}),
    movzx_rm8(int64_t{2}, int64_t{9}, int64_t{0}),
    xor_rr(int64_t{10}, int64_t{2}),
    mov_mr8(int64_t{7}, int64_t{0}, int64_t{10}),
    add_ri(int64_t{6}, int64_t{1}),
    add_ri(int64_t{7}, int64_t{1}),
    add_ri(int64_t{9}, int64_t{1}),
    sub_ri(int64_t{0}, int64_t{1}),
    jcc("ne", al_cat(p, "1l")),
    label(done)
  );
}

/// Open after its tag verified: XOR the input into the output. The first 1024 bytes (or a whole input below 1024 bytes)
/// use the keystream kept at [rsp + 0..1023]; later batches continue at counter 17 (vertical when IFMA set up the open,
/// else horizontal) and the tail goes through [rsp + 0..1023] again. Returns 1 through .Lcz16_ex.
// local
[[nodiscard]] AlVal xa_simd_cc16_dec(auto acc) {
  const auto a0 = xa_asm(
    xa_simd_ldq(
      xa_simd_cc16_io(xa_asm(acc, label(".Lcz16_dec"))),
      int64_t{8},
      int64_t{4},
      int64_t{1080}
    ),
    cmp_ri(int64_t{8}, int64_t{1024}),
    jcc("b", ".Lcz16_dt")
  );
  const auto a1 = xa_asm(
    xa_simd_cc16_adv(xa_simd_ks_xor(a0, int64_t{0}, int64_t{16})),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{1056}),
    mov_rm(int64_t{0}, int64_t{0}, int64_t{80}),
    test_ri(int64_t{0}, int64_t{128}),
    jcc("ne", ".Lcz16_dv")
  );
  const auto a2 = xa_simd_zaddd(
    xa_simd_zaddd(
      xa_simd_zaddd(
        xa_simd_zaddd(xa_simd_cc16_hsetup(a1), int64_t{19}, int64_t{19}, int64_t{23}),
        int64_t{20},
        int64_t{20},
        int64_t{23}
      ),
      int64_t{21},
      int64_t{21},
      int64_t{23}
    ),
    int64_t{22},
    int64_t{22},
    int64_t{23}
  );
  const auto a3 = xa_asm(
    xa_simd_ldq(xa_asm(a2, label(".Lcz16_dhl")), int64_t{0}, int64_t{4}, int64_t{1080}),
    cmp_ri(int64_t{0}, int64_t{1024}),
    jcc("b", ".Lcz16_dht")
  );
  const auto a4 = xa_asm(
    xa_simd_cc16_adv(xa_simd_cc16_batch(a3, ".Lcz16_dhb", nullptr)),
    jmp(".Lcz16_dhl"),
    label(".Lcz16_dht"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lcz16_dok")
  );
  const auto a5 = xa_asm(xa_simd_cc16_batch(a4, ".Lcz16_dhk", true), jmp(".Lcz16_dt"), label(".Lcz16_dv"));
  const auto a6 = xa_simd_zaddd(
    xa_simd_zld(
      xa_simd_zbcastd(
        xa_simd_store_u32s(a5, int64_t{0}, int64_t{3800}, sexp(int64_t{16})),
        int64_t{31},
        int64_t{4},
        int64_t{3800}
      ),
      int64_t{30},
      int64_t{4},
      int64_t{3840}
    ),
    int64_t{30},
    int64_t{30},
    int64_t{31}
  );
  const auto a7 = xa_asm(
    xa_simd_ldq(xa_asm(a6, label(".Lcz16_dvl")), int64_t{0}, int64_t{4}, int64_t{1080}),
    cmp_ri(int64_t{0}, int64_t{1024}),
    jcc("b", ".Lcz16_dvt")
  );
  const auto a8 = xa_asm(
    xa_simd_cc16_adv(xa_simd_vcc_batch(a7, ".Lcz16_dvb", nullptr)),
    jmp(".Lcz16_dvl"),
    label(".Lcz16_dvt"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lcz16_dok")
  );
  const auto a9 = xa_simd_ks_tail(
    xa_simd_vcc_batch(a8, ".Lcz16_dvk", true),
    ".Lcz16_dt",
    int64_t{1080},
    int64_t{0},
    ".Lcz16_dok"
  );
  return xa_asm(a9, mov_ri(int64_t{8}, int64_t{1}), jmp(".Lcz16_ex"));
}

// local
[[nodiscard]] AlVal xa_simd_cc16_body(auto acc) {
  const auto a4 = xa_asm(acc, label(".Lcz16_vg"));
  const auto a5 = xa_simd_p5_store_h(
    xa_simd_p5_steps(
      xa_simd_p5_addchunk(
        xa_simd_p5_load_state(
          xa_simd_p5_init(
            xa_simd_cc16_otk_aad(
              xa_simd_cc16_adv(xa_simd_cc16_batch_g1(xa_simd_cc16_hsetup(xa_simd_cc16_io(a4)), ".Lcz16_g1b", nullptr)),
              ".Lcz16_vaad"
            )
          ),
          int64_t{2112},
          int64_t{2432}
        )
      ),
      int64_t{7}
    )
  );
  const auto a6 = xa_asm(
    xa_simd_ldq(xa_asm(a5, label(".Lcz16_lp")), int64_t{0}, int64_t{4}, int64_t{1080}),
    cmp_ri(int64_t{0}, int64_t{1024}),
    jcc("b", ".Lcz16_pfin")
  );
  const auto a7 = xa_asm(
    xa_simd_p5_store_h(
      xa_simd_p5_steps(
        xa_simd_p5_load_state(
          xa_simd_cc16_adv(xa_simd_cc16_batch(a6, ".Lcz16_b1", nullptr)),
          int64_t{2112},
          int64_t{2432}
        ),
        int64_t{8}
      )
    ),
    jmp(".Lcz16_lp")
  );
  const auto a7b = xa_asm(xa_simd_p5_finish(xa_asm(a7, label(".Lcz16_pfin"))), jmp(".Lcz16_tail"));
  const auto a7c = xa_simd_cc16_small(xa_simd_cc16_ifma_path(a7b));
  const auto a8 = xa_asm(
    xa_simd_ldq(
      xa_asm(xa_simd_cc16_open(a7c), label(".Lcz16_tail")),
      int64_t{0},
      int64_t{4},
      int64_t{1080}
    ),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lcz16_hr")
  );
  const auto a8b = xa_asm(
    xa_simd_cc16_batch(a8, ".Lcz16_bt", true),
    label(".Lcz16_t8_go"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{1056}),
    mov_rm(int64_t{8}, int64_t{0}, int64_t{64}),
    test_rr(int64_t{8}, int64_t{8}),
    jcc("ne", ".Lcz16_hr")
  );
  const auto a10 = xa_simd_ks_tail(a8b, ".Lcz16_txor", int64_t{1080}, int64_t{0}, ".Lcz16_hr");
  const auto a11 = xa_simd_ldq(
    xa_simd_addq_m(
      xa_simd_ldq(
        xa_simd_ldq(a10, int64_t{0}, int64_t{4}, int64_t{1056}),
        int64_t{6},
        int64_t{0},
        int64_t{40}
      ),
      int64_t{6},
      int64_t{4},
      int64_t{1096}
    ),
    int64_t{0},
    int64_t{4},
    int64_t{1056}
  );
  const auto a12 = xa_simd_poly_buf(xa_asm(a11, sub_rr(int64_t{6}, int64_t{1})), ".Lcz16_ct");
  const auto a13 = xa_simd_ldq(
    xa_simd_stq(
      xa_simd_ldq(
        xa_simd_ldq(a12, int64_t{0}, int64_t{4}, int64_t{1056}),
        int64_t{8},
        int64_t{0},
        int64_t{24}
      ),
      int64_t{4},
      int64_t{1024},
      int64_t{8}
    ),
    int64_t{8},
    int64_t{0},
    int64_t{40}
  );
  return xa_simd_poly_blk(
    xa_simd_stq(a13, int64_t{4}, int64_t{1032}, int64_t{8}),
    int64_t{4},
    int64_t{1024}
  );
}

// local
[[nodiscard]] AlVal xa_rt_aead_chacha20_avx512_onto(auto acc) {
  const auto a0 = xa_simd_cc16_body(xa_simd_cc16_setup(acc));
  const auto a1 = xa_simd_adc_ri8(
    xa_asm(
      a0,
      mov_rr(int64_t{8}, int64_t{14}),
      add_ri(int64_t{8}, int64_t{5}),
      mov_rr(int64_t{9}, int64_t{3})
    ),
    int64_t{9},
    int64_t{0}
  );
  const auto a2 = xa_asm(
    xa_simd_adc_ri8(a1, int64_t{5}, int64_t{0}),
    shr_ri(int64_t{5}, int64_t{2}),
    cmovcc("ne", int64_t{14}, int64_t{8}),
    cmovcc("ne", int64_t{3}, int64_t{9})
  );
  const auto a3 = xa_simd_adcq_m(
    xa_simd_addq_m(a2, int64_t{14}, int64_t{4}, int64_t{1040}),
    int64_t{3},
    int64_t{4},
    int64_t{1048}
  );
  const auto a4 = xa_simd_ldq(
    xa_simd_ldq(
      xa_simd_ldq(a3, int64_t{0}, int64_t{4}, int64_t{1056}),
      int64_t{2},
      int64_t{0},
      int64_t{56}
    ),
    int64_t{8},
    int64_t{0},
    int64_t{64}
  );
  const auto a5 = xa_asm(
    xa_simd_stq(
      xa_simd_stq(
        xa_asm(a4, test_rr(int64_t{8}, int64_t{8}), jcc("ne", ".Lcz16_chk")),
        int64_t{2},
        int64_t{0},
        int64_t{14}
      ),
      int64_t{2},
      int64_t{8},
      int64_t{3}
    ),
    mov_ri(int64_t{8}, int64_t{1}),
    jmp(".Lcz16_ex"),
    label(".Lcz16_chk")
  );
  const auto a6 = xa_asm(
    xa_simd_xorq_m(
      xa_simd_xorq_m(a5, int64_t{14}, int64_t{2}, int64_t{0}),
      int64_t{3},
      int64_t{2},
      int64_t{8}
    ),
    xor_rr(int64_t{8}, int64_t{8}),
    or_rr(int64_t{14}, int64_t{3}),
    jcc("e", ".Lcz16_dec")
  );
  const auto a8 = xa_simd_wipe64(
    xa_simd_zxor(xa_asm(a6, label(".Lcz16_ex")), int64_t{0}, int64_t{0}, int64_t{0}),
    int64_t{0},
    int64_t{61}
  );
  const auto a9 = xa_simd_zero_hi_zmms(xa_simd_vzeroall(a8), int64_t{16}, int64_t{31});
  return xa_simd_cc16_dec(
    xa_asm(
      a9,
      mov_rr(int64_t{0}, int64_t{8}),
      xor_rr(int64_t{11}, int64_t{11}),
      xor_rr(int64_t{10}, int64_t{10}),
      xor_rr(int64_t{9}, int64_t{9}),
      xor_rr(int64_t{8}, int64_t{8}),
      xor_rr(int64_t{2}, int64_t{2}),
      xor_rr(int64_t{1}, int64_t{1}),
      xor_rr(int64_t{6}, int64_t{6}),
      xor_rr(int64_t{7}, int64_t{7}),
      add_ri(int64_t{4}, int64_t{3904}),
      pop(int64_t{14}),
      pop(int64_t{5}),
      pop(int64_t{3}),
      ret()
    )
  );
}

/// Load and bswap 4x4 message qwords from [r14] into ymm0..3 and store W[0..15]+K[0..15] to [rsp+0..127].
// local
[[nodiscard]] AlVal xa_simd_sha512_load(auto acc, auto i) {
  if (i > int64_t{3}) {
    return acc;
  } else {
    const auto off = (int64_t{32} * i);
    const auto a0 = xa_simd_ypshufb(xa_simd_yld64(acc, i, int64_t{14}, off), i, i, int64_t{15});
    const auto a1 = xa_simd_yst64(
      xa_simd_ypaddqm(a0, int64_t{4}, i, int64_t{15}, off),
      int64_t{4},
      off,
      int64_t{4}
    );
    return xa_simd_sha512_load(a1, (i + int64_t{1}));
  }
}

/// Compute 4-word schedule step `s` (0..3) into ring ymm(s) and W+K into ymm4 (caller stores ymm4 after round 4s+3).
// local
[[nodiscard]] AlVal xa_simd_sha512_sched4(auto acc, auto s) {
  const auto y0 = al_mod(s, int64_t{4});
  const auto y1 = al_mod((s + int64_t{1}), int64_t{4});
  const auto y2 = al_mod((s + int64_t{2}), int64_t{4});
  const auto y3 = al_mod((s + int64_t{3}), int64_t{4});
  const auto off = (int64_t{32} * s);
  const auto a0 = xa_simd_yalignq(
    xa_simd_yalignq(acc, int64_t{4}, y1, y0, int64_t{1}),
    int64_t{5},
    y3,
    y2,
    int64_t{1}
  );
  const auto a1 = xa_simd_ytern(
    xa_simd_ysrlq(
      xa_simd_yprorq(
        xa_simd_yprorq(a0, int64_t{1}, int64_t{6}, int64_t{4}, int64_t{1}),
        int64_t{1},
        int64_t{7},
        int64_t{4},
        int64_t{8}
      ),
      int64_t{1},
      int64_t{8},
      int64_t{4},
      int64_t{7}
    ),
    int64_t{1},
    int64_t{6},
    int64_t{7},
    int64_t{8},
    int64_t{150}
  );
  const auto a2 = xa_simd_ypaddq(xa_simd_ypaddq(a1, y0, y0, int64_t{5}), y0, y0, int64_t{6});
  const auto a3 = xa_simd_yext128(a2, int64_t{4}, y3, int64_t{1});
  const auto a4 = xa_simd_xpaddq(
    xa_simd_ytern(
      xa_simd_ysrlq(
        xa_simd_yprorq(
          xa_simd_yprorq(a3, int64_t{0}, int64_t{6}, int64_t{4}, int64_t{19}),
          int64_t{0},
          int64_t{7},
          int64_t{4},
          int64_t{61}
        ),
        int64_t{0},
        int64_t{8},
        int64_t{4},
        int64_t{6}
      ),
      int64_t{0},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{150}
    ),
    int64_t{6},
    int64_t{6},
    y0
  );
  const auto a5 = xa_simd_yext128(
    xa_simd_ytern(
      xa_simd_ysrlq(
        xa_simd_yprorq(
          xa_simd_yprorq(a4, int64_t{0}, int64_t{7}, int64_t{6}, int64_t{19}),
          int64_t{0},
          int64_t{8},
          int64_t{6},
          int64_t{61}
        ),
        int64_t{0},
        int64_t{9},
        int64_t{6},
        int64_t{6}
      ),
      int64_t{0},
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{150}
    ),
    int64_t{5},
    y0,
    int64_t{1}
  );
  const auto a6 = xa_simd_yins128(
    xa_simd_xpaddq(a5, int64_t{7}, int64_t{7}, int64_t{5}),
    y0,
    int64_t{6},
    int64_t{7},
    int64_t{1}
  );
  return xa_simd_ypaddqm(a6, int64_t{4}, y0, int64_t{15}, off);
}

/// 22-ALU zero-interference SHA-512 round: Ch(e,f,g) in r12, Sigma1(e) in r10, Sigma0(a) in r13, and carried
/// Maj(a,b,c) = ((a^b)&(b^c))^b in (ab, bc) run in parallel with zero register reuse between the e and a paths.
// local
[[nodiscard]] AlVal xa_simd_sha512_rnd(auto acc, auto t, auto sv, auto bc, auto ab) {
  const auto a = al_nth(int64_t{0}, sv);
  const auto b = al_nth(int64_t{1}, sv);
  const auto c = al_nth(int64_t{2}, sv);
  const auto d = al_nth(int64_t{3}, sv);
  const auto e = al_nth(int64_t{4}, sv);
  const auto f = al_nth(int64_t{5}, sv);
  const auto g = al_nth(int64_t{6}, sv);
  const auto h = al_nth(int64_t{7}, sv);
  const auto a0 = xa_asm(
    xa_simd_addq_m(acc, h, int64_t{4}, (int64_t{8} * t)),
    mov_rr(int64_t{12}, f),
    xor_rr(int64_t{12}, g)
  );
  const auto a1 = xa_simd_rorx(xa_simd_rorx(a0, int64_t{10}, e, int64_t{14}), int64_t{11}, e, int64_t{18});
  const auto a2 = xa_asm(a1, and_rr(int64_t{12}, e), xor_rr(int64_t{10}, int64_t{11}));
  const auto a3 = xa_asm(
    xa_simd_rorx(a2, int64_t{11}, e, int64_t{41}),
    xor_rr(int64_t{12}, g),
    xor_rr(int64_t{10}, int64_t{11}),
    add_rr(h, int64_t{12}),
    add_rr(h, int64_t{10}),
    add_rr(d, h)
  );
  const auto a4 = xa_simd_rorx(xa_simd_rorx(a3, int64_t{13}, a, int64_t{28}), int64_t{11}, a, int64_t{34});
  const auto a5 = xa_asm(a4, mov_rr(ab, a), xor_rr(ab, b), xor_rr(int64_t{13}, int64_t{11}));
  const auto a6 = xa_asm(
    xa_simd_rorx(a5, int64_t{11}, a, int64_t{39}),
    and_rr(bc, ab),
    xor_rr(int64_t{13}, int64_t{11}),
    xor_rr(bc, b),
    add_rr(int64_t{13}, bc),
    add_rr(h, int64_t{13})
  );
  return a6;
}

// local
[[nodiscard]] AlVal xa_simd_sha512_rot(auto sv) {
  return al_list(
    al_nth(int64_t{7}, sv),
    al_nth(int64_t{0}, sv),
    al_nth(int64_t{1}, sv),
    al_nth(int64_t{2}, sv),
    al_nth(int64_t{3}, sv),
    al_nth(int64_t{4}, sv),
    al_nth(int64_t{5}, sv),
    al_nth(int64_t{6}, sv)
  );
}

// local
[[nodiscard]] AlVal xa_simd_push_n(auto acc, auto xs, auto n) {
  if ((n == int64_t{0}) || al_is_null(xs)) {
    return al_cons(acc, xs);
  } else {
    return xa_simd_push_n(al_cons(al_head(xs), acc), al_tail(xs), (n - int64_t{1}));
  }
}

// local
[[nodiscard]] AlVal xa_simd_interleave(auto acc, auto r, auto v) {
  if (al_is_null(r) && al_is_null(v)) {
    return acc;
  } else {
    const auto pr = xa_simd_push_n(acc, r, int64_t{4});
    const auto pv = xa_simd_push_n(al_head(pr), v, int64_t{1});
    return xa_simd_interleave(al_head(pv), al_tail(pr), al_tail(pv));
  }
}

/// Emit 16 SHA-512 rounds (4 groups of 4); when `sched` is true, interleave `sched4(s)` and store W+K to [rsp+32s].
// local
[[nodiscard]] AlVal xa_simd_sha512_16(auto acc, auto s, auto sv, auto bc, auto ab, auto sched) {
  if (s > int64_t{3}) {
    return acc;
  } else {
    const auto t0 = (int64_t{4} * s);
    const auto sv1 = xa_simd_sha512_rot(sv);
    const auto sv2 = xa_simd_sha512_rot(sv1);
    const auto sv3 = xa_simd_sha512_rot(sv2);
    const auto sv4 = xa_simd_sha512_rot(sv3);
    const auto r = al_reverse(xa_simd_sha512_rnd(
      xa_simd_sha512_rnd(
        xa_simd_sha512_rnd(
          xa_simd_sha512_rnd(nullptr, t0, sv, bc, ab),
          (t0 + int64_t{1}),
          sv1,
          ab,
          bc
        ),
        (t0 + int64_t{2}),
        sv2,
        bc,
        ab
      ),
      (t0 + int64_t{3}),
      sv3,
      ab,
      bc
    ));
    const auto v = al_if(al_truthy(sched), [&]() { return al_reverse(xa_simd_sha512_sched4(nullptr, s)); }, [&]() { return nullptr; });
    const auto a1 = xa_simd_interleave(acc, r, v);
    const auto a2 = al_if(al_truthy(sched), [&]() { return xa_simd_yst64(a1, int64_t{4}, (int64_t{32} * s), int64_t{4}); }, [&]() { return a1; });
    return xa_simd_sha512_16(a2, (s + int64_t{1}), sv4, bc, ab, sched);
  }
}

// local
[[nodiscard]] AlVal xa_simd_sha512_loadst(auto acc, auto regs, auto i) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    return xa_simd_sha512_loadst(
      xa_simd_ldq(acc, al_head(regs), int64_t{14}, (int64_t{8} * i)),
      al_tail(regs),
      (i + int64_t{1})
    );
  }
}

/// Davies-Meyer feed-forward keeping updated H[0..7] live in sv registers (zero reload / store-forwarding stall).
// local
[[nodiscard]] AlVal xa_simd_sha512_addkeep(auto acc, auto regs, auto i) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    const auto r = al_head(regs);
    const auto off = (int64_t{8} * i);
    return xa_simd_sha512_addkeep(
      xa_simd_stq(xa_simd_addq_m(acc, r, int64_t{14}, off), int64_t{14}, off, r),
      al_tail(regs),
      (i + int64_t{1})
    );
  }
}

// local
[[nodiscard]] AlVal xa_simd_wipe32(auto acc, auto off, auto n) {
  if (n == int64_t{0}) {
    return acc;
  } else {
    return xa_simd_wipe32(
      xa_simd_yst64(acc, int64_t{4}, off, int64_t{0}),
      (off + int64_t{32}),
      (n - int64_t{1})
    );
  }
}

/// Emit `rt_sha512_blocks_avx512(rdi = st, rsi = blk, rdx = nblocks, rcx = kp) -> rax = 1`.
// local
[[nodiscard]] AlVal xa_rt_sha512_avx512_onto(auto acc) {
  const auto sv = sexp(
    int64_t{0},
    int64_t{3},
    int64_t{1},
    int64_t{2},
    int64_t{6},
    int64_t{7},
    int64_t{8},
    int64_t{9}
  );
  const auto a0 = xa_asm(
    acc,
    label("rt_sha512_blocks_avx512"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{232}),
    mov_rr(int64_t{15}, int64_t{1})
  );
  const auto a1 = xa_asm(
    xa_simd_stq(
      xa_simd_stq(
        xa_simd_stq(a0, int64_t{4}, int64_t{160}, int64_t{7}),
        int64_t{4},
        int64_t{168},
        int64_t{6}
      ),
      int64_t{4},
      int64_t{176},
      int64_t{2}
    ),
    mov_rr(int64_t{10}, int64_t{15}),
    add_ri(int64_t{10}, int64_t{640}),
    mov_mr(int64_t{4}, int64_t{184}, int64_t{10})
  );
  const auto a2 = xa_simd_yld64(
    xa_simd_store_u32s(
      a1,
      int64_t{0},
      int64_t{128},
      sexp(
        int64_t{67438087},
        int64_t{66051},
        int64_t{202182159},
        int64_t{134810123},
        int64_t{67438087},
        int64_t{66051},
        int64_t{202182159},
        int64_t{134810123}
      )
    ),
    int64_t{15},
    int64_t{4},
    int64_t{128}
  );
  const auto a3 = xa_simd_sha512_loadst(
    xa_asm(a2, mov_rm(int64_t{14}, int64_t{4}, int64_t{160})),
    sv,
    int64_t{0}
  );
  const auto a4 = xa_asm(a3, label(".Lsha512z_blk"), mov_rm(int64_t{14}, int64_t{4}, int64_t{168}));
  const auto a5 = xa_asm(
    xa_simd_sha512_load(a4, int64_t{0}),
    add_ri(int64_t{14}, int64_t{128}),
    mov_mr(int64_t{4}, int64_t{168}, int64_t{14}),
    mov_rr(int64_t{5}, int64_t{3}),
    xor_rr(int64_t{5}, int64_t{1}),
    add_ri(int64_t{15}, int64_t{128}),
    label(".Lsha512z_r16")
  );
  const auto a6 = xa_asm(
    xa_simd_sha512_16(a5, int64_t{0}, sv, int64_t{5}, int64_t{14}, true),
    add_ri(int64_t{15}, int64_t{128}),
    mov_rm(int64_t{10}, int64_t{4}, int64_t{184}),
    cmp_rr(int64_t{15}, int64_t{10}),
    jcc("b", ".Lsha512z_r16")
  );
  const auto a7 = xa_simd_sha512_addkeep(
    xa_asm(
      xa_simd_sha512_16(a6, int64_t{0}, sv, int64_t{5}, int64_t{14}, nullptr),
      sub_ri(int64_t{15}, int64_t{640}),
      mov_rm(int64_t{14}, int64_t{4}, int64_t{160})
    ),
    sv,
    int64_t{0}
  );
  const auto a8 = xa_asm(
    a7,
    mov_rm(int64_t{10}, int64_t{4}, int64_t{176}),
    sub_ri(int64_t{10}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{176}, int64_t{10}),
    jcc("ne", ".Lsha512z_blk"),
    vpxor_yyy(int64_t{0}, int64_t{0}, int64_t{0})
  );
  return xa_asm(
    xa_simd_vzeroall(xa_simd_wipe32(a8, int64_t{0}, int64_t{7})),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{7}, int64_t{7}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{1}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{1}),
    add_ri(int64_t{4}, int64_t{232}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{5}),
    pop(int64_t{3}),
    ret()
  );
}

// local
[[nodiscard]] AlVal xa_simd_rk_step(auto acc, auto dst, auto src, auto rcon, auto shuf, auto off) {
  const auto a1 = xa_simd_aeskeygen(acc, int64_t{1}, src, rcon);
  const auto a2 = xa_asm(a1, pshufd_xxi(int64_t{1}, int64_t{1}, shuf), movdqa_xx(int64_t{2}, dst));
  const auto a3 = xa_asm(xa_simd_pslldq(a2, int64_t{2}, int64_t{4}), pxor_xx(dst, int64_t{2}));
  const auto a4 = xa_asm(xa_simd_pslldq(a3, int64_t{2}, int64_t{4}), pxor_xx(dst, int64_t{2}));
  return xa_asm(
    xa_simd_pslldq(a4, int64_t{2}, int64_t{4}),
    pxor_xx(dst, int64_t{2}),
    pxor_xx(dst, int64_t{1}),
    movdqu_mx(int64_t{4}, off, dst)
  );
}

// local
[[nodiscard]] AlVal xa_simd_aes256_exp_lp(auto acc, auto rcons, auto off) {
  const auto a1 = xa_simd_rk_step(acc, int64_t{0}, int64_t{3}, al_head(rcons), int64_t{255}, off);
  if (al_is_null(al_tail(rcons))) {
    return a1;
  } else {
    return xa_simd_aes256_exp_lp(
      xa_simd_rk_step(
        a1,
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{170},
        (off + int64_t{16})
      ),
      al_tail(rcons),
      (off + int64_t{32})
    );
  }
}

/// Expand AES-256 key at `[base + disp]` into `[rsp + 0..239]`.
// local
[[nodiscard]] AlVal xa_simd_aes256_expand(auto acc, auto base, auto disp) {
  return xa_simd_aes256_exp_lp(
    xa_asm(
      acc,
      movdqu_xm(int64_t{0}, base, disp),
      movdqu_xm(int64_t{3}, base, (disp + int64_t{16})),
      movdqu_mx(int64_t{4}, int64_t{0}, int64_t{0}),
      movdqu_mx(int64_t{4}, int64_t{16}, int64_t{3})
    ),
    sexp(
      int64_t{1},
      int64_t{2},
      int64_t{4},
      int64_t{8},
      int64_t{16},
      int64_t{32},
      int64_t{64}
    ),
    int64_t{32}
  );
}

// local
[[nodiscard]] AlVal xa_simd_enc1_lp(auto acc, auto blk, auto off) {
  if (off == int64_t{224}) {
    return xa_simd_aesenclast(
      xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, int64_t{224})),
      blk,
      int64_t{15}
    );
  } else {
    return xa_simd_enc1_lp(
      xa_simd_aesenc(xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, off)), blk, int64_t{15}),
      blk,
      (off + int64_t{16})
    );
  }
}

// local
[[nodiscard]] AlVal xa_simd_enc1(auto acc, auto blk) {
  return xa_simd_enc1_lp(
    xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, int64_t{0}), pxor_xx(blk, int64_t{15})),
    blk,
    int64_t{16}
  );
}

// local
[[nodiscard]] AlVal xa_simd_enc4_lp(auto acc, auto off) {
  if (off == int64_t{224}) {
    const auto a0 = xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, int64_t{224}));
    const auto a1 = xa_simd_aesenclast(
      xa_simd_aesenclast(a0, int64_t{0}, int64_t{15}),
      int64_t{1},
      int64_t{15}
    );
    return xa_simd_aesenclast(
      xa_simd_aesenclast(a1, int64_t{2}, int64_t{15}),
      int64_t{3},
      int64_t{15}
    );
  } else {
    const auto a0 = xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, off));
    const auto a1 = xa_simd_aesenc(xa_simd_aesenc(a0, int64_t{0}, int64_t{15}), int64_t{1}, int64_t{15});
    return xa_simd_enc4_lp(
      xa_simd_aesenc(xa_simd_aesenc(a1, int64_t{2}, int64_t{15}), int64_t{3}, int64_t{15}),
      (off + int64_t{16})
    );
  }
}

// local
[[nodiscard]] AlVal xa_simd_enc4(auto acc) {
  return xa_simd_enc4_lp(
    xa_asm(
      acc,
      movdqu_xm(int64_t{15}, int64_t{4}, int64_t{0}),
      pxor_xx(int64_t{0}, int64_t{15}),
      pxor_xx(int64_t{1}, int64_t{15}),
      pxor_xx(int64_t{2}, int64_t{15}),
      pxor_xx(int64_t{3}, int64_t{15})
    ),
    int64_t{16}
  );
}

/// Two-step Montgomery POLYVAL reduction: dst = mont_red(lo, hi) with POLY at xmm7 (`low64 = 0xC200000000000000`).
/// Clobbers lo, hi, t.
// local
[[nodiscard]] AlVal xa_simd_pv_red(auto acc, auto dst, auto lo, auto hi, auto t) {
  const auto a0 = xa_simd_pclmul(xa_asm(acc, movdqa_xx(t, lo)), t, int64_t{7}, int64_t{0});
  const auto a1 = xa_asm(a0, pshufd_xxi(lo, lo, int64_t{78}), pxor_xx(lo, t));
  const auto a2 = xa_simd_pclmul(xa_asm(a1, movdqa_xx(t, lo)), t, int64_t{7}, int64_t{0});
  return xa_asm(
    a2,
    pshufd_xxi(lo, lo, int64_t{78}),
    pxor_xx(hi, lo),
    pxor_xx(hi, t),
    movdqa_xx(dst, hi)
  );
}

/// Single-block POLYVAL multiply: dst = polyval_mul(a, b) (xmm7 = POLY, clobbers xmm0..xmm4).
// local
[[nodiscard]] AlVal xa_simd_pv_mul(auto acc, auto dst, auto a, auto b) {
  const auto a0 = xa_simd_pclmul(xa_asm(acc, movdqa_xx(int64_t{0}, a)), int64_t{0}, b, int64_t{0});
  const auto a1 = xa_simd_pclmul(xa_asm(a0, movdqa_xx(int64_t{1}, a)), int64_t{1}, b, int64_t{17});
  const auto a2 = xa_simd_pclmul(
    xa_asm(
      a1,
      pshufd_xxi(int64_t{2}, a, int64_t{78}),
      pxor_xx(int64_t{2}, a),
      pshufd_xxi(int64_t{3}, b, int64_t{78}),
      pxor_xx(int64_t{3}, b)
    ),
    int64_t{2},
    int64_t{3},
    int64_t{0}
  );
  const auto a3 = xa_asm(
    a2,
    pxor_xx(int64_t{2}, int64_t{0}),
    pxor_xx(int64_t{2}, int64_t{1}),
    movdqa_xx(int64_t{3}, int64_t{2})
  );
  const auto a4 = xa_asm(xa_simd_pslldq(a3, int64_t{3}, int64_t{8}), pxor_xx(int64_t{0}, int64_t{3}));
  const auto a5 = xa_asm(
    xa_simd_emit(
      a4,
      sexp(int64_t{102}, int64_t{15}, int64_t{115}, int64_t{218}, int64_t{8})
    ),
    pxor_xx(int64_t{1}, int64_t{2})
  );
  return xa_simd_pv_red(a5, dst, int64_t{0}, int64_t{1}, int64_t{4});
}

/// Accumulate one Karatsuba term `(blk * [rsp+hoff])` into lo=xmm12, hi=xmm13, mid=xmm14 (`first` initializes).
// local
[[nodiscard]] AlVal xa_simd_pv_acc(auto acc, auto blk, auto hoff, auto moff, auto first) {
  const auto a0 = xa_simd_pclmul(
    xa_asm(acc, movdqu_xm(int64_t{4}, int64_t{4}, hoff), movdqa_xx(int64_t{5}, blk)),
    int64_t{5},
    int64_t{4},
    int64_t{0}
  );
  const auto a1 = xa_simd_pclmul(
    xa_asm(a0, movdqa_xx(int64_t{6}, blk)),
    int64_t{6},
    int64_t{4},
    int64_t{17}
  );
  const auto a2 = xa_simd_pclmul(
    xa_asm(
      a1,
      movdqu_xm(int64_t{4}, int64_t{4}, moff),
      pshufd_xxi(int64_t{15}, blk, int64_t{78}),
      pxor_xx(int64_t{15}, blk)
    ),
    int64_t{15},
    int64_t{4},
    int64_t{0}
  );
  if (al_truthy(first)) {
    return xa_asm(
      a2,
      movdqa_xx(int64_t{12}, int64_t{5}),
      movdqa_xx(int64_t{13}, int64_t{6}),
      movdqa_xx(int64_t{14}, int64_t{15})
    );
  } else {
    return xa_asm(
      a2,
      pxor_xx(int64_t{12}, int64_t{5}),
      pxor_xx(int64_t{13}, int64_t{6}),
      pxor_xx(int64_t{14}, int64_t{15})
    );
  }
}

/// Finish Karatsuba fold of xmm12/13/14 and 2-step Montgomery reduction into xmm10.
// local
[[nodiscard]] AlVal xa_simd_pv_fold4(auto acc) {
  const auto a0 = xa_asm(
    acc,
    pxor_xx(int64_t{14}, int64_t{12}),
    pxor_xx(int64_t{14}, int64_t{13}),
    movdqa_xx(int64_t{4}, int64_t{14})
  );
  const auto a1 = xa_asm(xa_simd_pslldq(a0, int64_t{4}, int64_t{8}), pxor_xx(int64_t{12}, int64_t{4}));
  const auto a2 = xa_asm(
    xa_simd_emit(
      a1,
      sexp(int64_t{102}, int64_t{65}, int64_t{15}, int64_t{115}, int64_t{222}, int64_t{8})
    ),
    pxor_xx(int64_t{13}, int64_t{14})
  );
  return xa_simd_pv_red(a2, int64_t{10}, int64_t{12}, int64_t{13}, int64_t{4});
}

/// 4-lane ZMM POLYVAL multiply-accumulate of `src` by H-quad `qreg` into lo=zmm8, hi=zmm9, mid=zmm14 (`first` initializes).
// local
[[nodiscard]] AlVal xa_simd_zpv_acc(auto acc, auto src, auto qreg, auto first) {
  if (al_truthy(first)) {
    const auto a0 = xa_simd_zclmul(
      xa_simd_zclmul(acc, int64_t{8}, src, qreg, int64_t{0}),
      int64_t{9},
      src,
      qreg,
      int64_t{17}
    );
    const auto a1 = xa_simd_zclmul(
      xa_simd_zclmul(a0, int64_t{14}, src, qreg, int64_t{1}),
      int64_t{12},
      src,
      qreg,
      int64_t{16}
    );
    return xa_simd_zxor(a1, int64_t{14}, int64_t{14}, int64_t{12});
  } else {
    const auto a0 = xa_simd_zclmul(
      xa_simd_zclmul(acc, int64_t{11}, src, qreg, int64_t{0}),
      int64_t{12},
      src,
      qreg,
      int64_t{17}
    );
    const auto a1 = xa_simd_zxor(
      xa_simd_zxor(a0, int64_t{8}, int64_t{8}, int64_t{11}),
      int64_t{9},
      int64_t{9},
      int64_t{12}
    );
    const auto a2 = xa_simd_zclmul(
      xa_simd_zclmul(a1, int64_t{11}, src, qreg, int64_t{1}),
      int64_t{12},
      src,
      qreg,
      int64_t{16}
    );
    return xa_simd_ztern(a2, int64_t{14}, int64_t{11}, int64_t{12}, int64_t{150});
  }
}

/// Fold zmm14 into zmm8/zmm9, 2-step ZMM Montgomery reduce by zmm26 (POLY), horizontal XOR 4 lanes into xmm10.
// local
[[nodiscard]] AlVal xa_simd_zpv_fold(auto acc) {
  const auto a0 = xa_simd_zsrldq(
    xa_simd_zslldq(acc, int64_t{12}, int64_t{14}, int64_t{8}),
    int64_t{14},
    int64_t{14},
    int64_t{8}
  );
  const auto a1 = xa_simd_zxor(
    xa_simd_zxor(a0, int64_t{8}, int64_t{8}, int64_t{12}),
    int64_t{9},
    int64_t{9},
    int64_t{14}
  );
  const auto a2 = xa_simd_zxor(
    xa_simd_zpshufd(
      xa_simd_zclmul(a1, int64_t{12}, int64_t{8}, int64_t{26}, int64_t{0}),
      int64_t{8},
      int64_t{8},
      int64_t{78}
    ),
    int64_t{8},
    int64_t{8},
    int64_t{12}
  );
  const auto a3 = xa_simd_ztern(
    xa_simd_zpshufd(
      xa_simd_zclmul(a2, int64_t{12}, int64_t{8}, int64_t{26}, int64_t{0}),
      int64_t{8},
      int64_t{8},
      int64_t{78}
    ),
    int64_t{9},
    int64_t{8},
    int64_t{12},
    int64_t{150}
  );
  const auto a4 = xa_simd_zxor(
    xa_simd_zshuf64(a3, int64_t{12}, int64_t{9}, int64_t{9}, int64_t{238}),
    int64_t{9},
    int64_t{9},
    int64_t{12}
  );
  const auto a5 = xa_simd_zxor(
    xa_simd_zshuf64(a4, int64_t{12}, int64_t{9}, int64_t{9}, int64_t{85}),
    int64_t{9},
    int64_t{9},
    int64_t{12}
  );
  const auto a6 = xa_simd_zxor(a5, int64_t{14}, int64_t{14}, int64_t{14});
  return xa_simd_xxor(a6, int64_t{10}, int64_t{9}, int64_t{14});
}

/// ZMM lane-wise `dst = a * h` (dst != a, h; h in all lanes, POLY in zmm26; clobbers zmm11, zmm12, zmm14).
// local
[[nodiscard]] AlVal xa_simd_zpv_mul(auto acc, auto dst, auto a, auto h) {
  const auto a0 = xa_simd_zclmul(
    xa_simd_zclmul(acc, int64_t{11}, a, h, int64_t{0}),
    dst,
    a,
    h,
    int64_t{17}
  );
  const auto a1 = xa_simd_zxor(
    xa_simd_zclmul(
      xa_simd_zclmul(a0, int64_t{14}, a, h, int64_t{1}),
      int64_t{12},
      a,
      h,
      int64_t{16}
    ),
    int64_t{14},
    int64_t{14},
    int64_t{12}
  );
  const auto a2 = xa_simd_zxor(
    xa_simd_zxor(
      xa_simd_zsrldq(
        xa_simd_zslldq(a1, int64_t{12}, int64_t{14}, int64_t{8}),
        int64_t{14},
        int64_t{14},
        int64_t{8}
      ),
      int64_t{11},
      int64_t{11},
      int64_t{12}
    ),
    dst,
    dst,
    int64_t{14}
  );
  const auto a3 = xa_simd_zxor(
    xa_simd_zpshufd(
      xa_simd_zclmul(a2, int64_t{12}, int64_t{11}, int64_t{26}, int64_t{0}),
      int64_t{11},
      int64_t{11},
      int64_t{78}
    ),
    int64_t{11},
    int64_t{11},
    int64_t{12}
  );
  return xa_simd_ztern(
    xa_simd_zpshufd(
      xa_simd_zclmul(a3, int64_t{12}, int64_t{11}, int64_t{26}, int64_t{0}),
      int64_t{11},
      int64_t{11},
      int64_t{78}
    ),
    dst,
    int64_t{11},
    int64_t{12},
    int64_t{150}
  );
}

/// Emit POLYVAL pass over `rcx` bytes at `rsi` into `xmm10`: 16-block ZMM VPCLMULQDQ when flags&64 and len>=256,
/// then 4-block XMM PCLMULQDQ, 1-block XMM, and 1..15 zero-padded tail.
// local
[[nodiscard]] AlVal xa_simd_pv_buf(auto acc, auto p) {
  const auto z0 = xa_asm(
    xa_simd_ldq(
      xa_simd_ldq(acc, int64_t{0}, int64_t{4}, int64_t{464}),
      int64_t{0},
      int64_t{0},
      int64_t{72}
    ),
    test_ri(int64_t{0}, int64_t{64}),
    jcc("e", al_cat(p, "_64")),
    cmp_ri(int64_t{1}, int64_t{256}),
    jcc("b", al_cat(p, "_64")),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{368}),
    movdqu_mx(int64_t{4}, int64_t{736}, int64_t{0}),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{352}),
    movdqu_mx(int64_t{4}, int64_t{752}, int64_t{0}),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{336}),
    movdqu_mx(int64_t{4}, int64_t{768}, int64_t{0}),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{320}),
    movdqu_mx(int64_t{4}, int64_t{784}, int64_t{0})
  );
  const auto z1 = xa_simd_zld(
    xa_simd_zbcast(
      xa_simd_zbcast(z0, int64_t{26}, int64_t{4}, int64_t{304}),
      int64_t{25},
      int64_t{4},
      int64_t{368}
    ),
    int64_t{30},
    int64_t{4},
    int64_t{736}
  );
  const auto z2 = xa_simd_zpv_mul(
    xa_simd_zpv_mul(
      xa_simd_zpv_mul(z1, int64_t{29}, int64_t{30}, int64_t{25}),
      int64_t{28},
      int64_t{29},
      int64_t{25}
    ),
    int64_t{27},
    int64_t{28},
    int64_t{25}
  );
  const auto z3 = xa_simd_xxor(
    xa_simd_zxor(z2, int64_t{14}, int64_t{14}, int64_t{14}),
    int64_t{10},
    int64_t{10},
    int64_t{14}
  );
  const auto z4 = xa_asm(
    z3,
    label(al_cat(p, "_z256")),
    cmp_ri(int64_t{1}, int64_t{256}),
    jcc("b", al_cat(p, "_zdn"))
  );
  const auto z5 = xa_simd_zld(
    xa_simd_zld(
      xa_simd_zld(
        xa_simd_zxor(
          xa_simd_zld(z4, int64_t{0}, int64_t{6}, int64_t{0}),
          int64_t{0},
          int64_t{0},
          int64_t{10}
        ),
        int64_t{1},
        int64_t{6},
        int64_t{64}
      ),
      int64_t{2},
      int64_t{6},
      int64_t{128}
    ),
    int64_t{3},
    int64_t{6},
    int64_t{192}
  );
  const auto z6 = xa_simd_zpv_fold(
    xa_simd_zpv_acc(
      xa_simd_zpv_acc(
        xa_simd_zpv_acc(
          xa_simd_zpv_acc(z5, int64_t{0}, int64_t{27}, true),
          int64_t{1},
          int64_t{28},
          nullptr
        ),
        int64_t{2},
        int64_t{29},
        nullptr
      ),
      int64_t{3},
      int64_t{30},
      nullptr
    )
  );
  const auto z7 = xa_asm(
    xa_simd_vzeroupper(
      xa_simd_zero_hi_zmms(
        xa_asm(
          z6,
          add_ri(int64_t{6}, int64_t{256}),
          sub_ri(int64_t{1}, int64_t{256}),
          jmp(al_cat(p, "_z256")),
          label(al_cat(p, "_zdn"))
        ),
        int64_t{25},
        int64_t{30}
      )
    ),
    movdqu_xm(int64_t{7}, int64_t{4}, int64_t{304}),
    movdqu_xm(int64_t{8}, int64_t{4}, int64_t{240})
  );
  const auto a0 = xa_asm(
    z7,
    label(al_cat(p, "_64")),
    cmp_ri(int64_t{1}, int64_t{64}),
    jcc("b", al_cat(p, "_16")),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0}),
    pxor_xx(int64_t{0}, int64_t{10}),
    movdqu_xm(int64_t{1}, int64_t{6}, int64_t{16}),
    movdqu_xm(int64_t{2}, int64_t{6}, int64_t{32}),
    movdqu_xm(int64_t{3}, int64_t{6}, int64_t{48})
  );
  const auto a1 = xa_simd_pv_acc(
    xa_simd_pv_acc(
      xa_simd_pv_acc(
        xa_simd_pv_acc(a0, int64_t{0}, int64_t{368}, int64_t{432}, true),
        int64_t{1},
        int64_t{352},
        int64_t{416},
        nullptr
      ),
      int64_t{2},
      int64_t{336},
      int64_t{400},
      nullptr
    ),
    int64_t{3},
    int64_t{320},
    int64_t{384},
    nullptr
  );
  const auto a2 = xa_asm(
    xa_simd_pv_fold4(a1),
    add_ri(int64_t{6}, int64_t{64}),
    sub_ri(int64_t{1}, int64_t{64}),
    jmp(al_cat(p, "_64")),
    label(al_cat(p, "_16")),
    cmp_ri(int64_t{1}, int64_t{16}),
    jcc("b", al_cat(p, "_rem")),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0}),
    pxor_xx(int64_t{10}, int64_t{0})
  );
  const auto a3 = xa_asm(
    xa_simd_pv_mul(a2, int64_t{10}, int64_t{10}, int64_t{8}),
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{16}),
    jmp(al_cat(p, "_16")),
    label(al_cat(p, "_rem")),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", al_cat(p, "_done")),
    xor_rr(int64_t{0}, int64_t{0})
  );
  const auto a4 = xa_asm(
    xa_simd_stq(
      xa_simd_stq(a3, int64_t{4}, int64_t{288}, int64_t{0}),
      int64_t{4},
      int64_t{296},
      int64_t{0}
    ),
    xor_rr(int64_t{9}, int64_t{9}),
    label(al_cat(p, "_cp")),
    movzx_rm8(int64_t{0}, int64_t{6}, int64_t{0}),
    mov_rr(int64_t{10}, int64_t{4}),
    add_ri(int64_t{10}, int64_t{288}),
    add_rr(int64_t{10}, int64_t{9}),
    mov_mr8(int64_t{10}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{1}),
    add_ri(int64_t{9}, int64_t{1}),
    cmp_rr(int64_t{9}, int64_t{1}),
    jcc("b", al_cat(p, "_cp")),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{288}),
    pxor_xx(int64_t{10}, int64_t{0})
  );
  return xa_asm(
    xa_simd_pv_mul(a4, int64_t{10}, int64_t{10}, int64_t{8}),
    label(al_cat(p, "_done"))
  );
}

/// Broadcast AES-256 round keys [rsp + 0..239] into zmm16..zmm30 (15 round keys).
// local
[[nodiscard]] AlVal xa_simd_z_load_rks(auto acc, auto r) {
  if (r > int64_t{14}) {
    return acc;
  } else {
    return xa_simd_z_load_rks(
      xa_simd_zbcast(acc, (int64_t{16} + r), int64_t{4}, (int64_t{16} * r)),
      (r + int64_t{1})
    );
  }
}

/// Emit 14 AES-256 rounds on zmm0..zmm3 using zmm16..zmm30.
// local
[[nodiscard]] AlVal xa_simd_z_enc16_lp(auto acc, auto r) {
  if (r == int64_t{14}) {
    return xa_simd_zaesenc(
      xa_simd_zaesenc(
        xa_simd_zaesenc(
          xa_simd_zaesenc(acc, int64_t{0}, int64_t{0}, int64_t{30}, true),
          int64_t{1},
          int64_t{1},
          int64_t{30},
          true
        ),
        int64_t{2},
        int64_t{2},
        int64_t{30},
        true
      ),
      int64_t{3},
      int64_t{3},
      int64_t{30},
      true
    );
  } else {
    return xa_simd_z_enc16_lp(
      xa_simd_zaesenc(
        xa_simd_zaesenc(
          xa_simd_zaesenc(
            xa_simd_zaesenc(acc, int64_t{0}, int64_t{0}, (int64_t{16} + r), nullptr),
            int64_t{1},
            int64_t{1},
            (int64_t{16} + r),
            nullptr
          ),
          int64_t{2},
          int64_t{2},
          (int64_t{16} + r),
          nullptr
        ),
        int64_t{3},
        int64_t{3},
        (int64_t{16} + r),
        nullptr
      ),
      (r + int64_t{1})
    );
  }
}

// local
[[nodiscard]] AlVal xa_simd_z_enc16(auto acc) {
  return xa_simd_z_enc16_lp(
    xa_simd_zxor(
      xa_simd_zxor(
        xa_simd_zxor(
          xa_simd_zxor(acc, int64_t{0}, int64_t{0}, int64_t{16}),
          int64_t{1},
          int64_t{1},
          int64_t{16}
        ),
        int64_t{2},
        int64_t{2},
        int64_t{16}
      ),
      int64_t{3},
      int64_t{3},
      int64_t{16}
    ),
    int64_t{1}
  );
}

/// Emit CTR-LE pass over `rcx` bytes from `rsi` -> `rdi` using counter in `xmm11` (ZMM 16-block when flags&64, else 4-block AES-NI).
// local
[[nodiscard]] AlVal xa_simd_siv_ctr(auto acc, auto p) {
  const auto a0 = xa_asm(
    xa_simd_ldq(
      xa_simd_ldq(acc, int64_t{0}, int64_t{4}, int64_t{464}),
      int64_t{0},
      int64_t{0},
      int64_t{72}
    ),
    test_ri(int64_t{0}, int64_t{64}),
    jcc("e", al_cat(p, "_a4")),
    cmp_ri(int64_t{1}, int64_t{256}),
    jcc("b", al_cat(p, "_a4")),
    movdqu_mx(int64_t{4}, int64_t{288}, int64_t{11})
  );
  const auto a1 = xa_simd_z_load_rks(a0, int64_t{0});
  const auto a2 = xa_simd_zld(
    xa_simd_store_u32s(
      xa_simd_zbcast(a1, int64_t{13}, int64_t{4}, int64_t{288}),
      int64_t{0},
      int64_t{480},
      sexp(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    int64_t{14},
    int64_t{4},
    int64_t{480}
  );
  const auto a3 = xa_simd_zbcast(
    xa_simd_store_u32s(
      xa_simd_zaddd(a2, int64_t{13}, int64_t{13}, int64_t{14}),
      int64_t{0},
      int64_t{480},
      sexp(int64_t{4}, int64_t{0}, int64_t{0}, int64_t{0})
    ),
    int64_t{15},
    int64_t{4},
    int64_t{480}
  );
  const auto a4 = xa_asm(
    a3,
    label(al_cat(p, "_z16")),
    cmp_ri(int64_t{1}, int64_t{256}),
    jcc("b", al_cat(p, "_zdn"))
  );
  const auto a5 = xa_simd_zaddd(
    xa_simd_zaddd(
      xa_simd_zaddd(
        xa_simd_zaddd(
          xa_simd_zxor(
            xa_simd_zxor(a4, int64_t{14}, int64_t{14}, int64_t{14}),
            int64_t{0},
            int64_t{13},
            int64_t{14}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{15}
        ),
        int64_t{2},
        int64_t{1},
        int64_t{15}
      ),
      int64_t{3},
      int64_t{2},
      int64_t{15}
    ),
    int64_t{13},
    int64_t{3},
    int64_t{15}
  );
  const auto a6 = xa_simd_z_enc16(a5);
  const auto a7 = xa_simd_zst(
    xa_simd_zxorm(
      xa_simd_zst(
        xa_simd_zxorm(
          xa_simd_zst(
            xa_simd_zxorm(
              xa_simd_zst(
                xa_simd_zxorm(a6, int64_t{0}, int64_t{0}, int64_t{6}, int64_t{0}),
                int64_t{7},
                int64_t{0},
                int64_t{0}
              ),
              int64_t{1},
              int64_t{1},
              int64_t{6},
              int64_t{64}
            ),
            int64_t{7},
            int64_t{64},
            int64_t{1}
          ),
          int64_t{2},
          int64_t{2},
          int64_t{6},
          int64_t{128}
        ),
        int64_t{7},
        int64_t{128},
        int64_t{2}
      ),
      int64_t{3},
      int64_t{3},
      int64_t{6},
      int64_t{192}
    ),
    int64_t{7},
    int64_t{192},
    int64_t{3}
  );
  const auto a8 = xa_asm(
    xa_simd_vzeroupper(
      xa_simd_zero_hi_zmms(
        xa_asm(
          a7,
          add_ri(int64_t{6}, int64_t{256}),
          add_ri(int64_t{7}, int64_t{256}),
          sub_ri(int64_t{1}, int64_t{256}),
          jmp(al_cat(p, "_z16")),
          label(al_cat(p, "_zdn"))
        ),
        int64_t{16},
        int64_t{30}
      )
    ),
    movdqa_xx(int64_t{11}, int64_t{13})
  );
  const auto a9 = xa_asm(
    a8,
    label(al_cat(p, "_a4")),
    movdqu_xm(int64_t{5}, int64_t{4}, int64_t{448}),
    label(al_cat(p, "_64")),
    cmp_ri(int64_t{1}, int64_t{64}),
    jcc("b", al_cat(p, "_16")),
    movdqa_xx(int64_t{0}, int64_t{11})
  );
  const auto a10 = xa_simd_paddd(
    xa_asm(
      xa_simd_paddd(
        xa_asm(
          xa_simd_paddd(
            xa_asm(xa_simd_paddd(a9, int64_t{11}, int64_t{5}), movdqa_xx(int64_t{1}, int64_t{11})),
            int64_t{11},
            int64_t{5}
          ),
          movdqa_xx(int64_t{2}, int64_t{11})
        ),
        int64_t{11},
        int64_t{5}
      ),
      movdqa_xx(int64_t{3}, int64_t{11})
    ),
    int64_t{11},
    int64_t{5}
  );
  const auto a11 = xa_asm(
    xa_simd_enc4(a10),
    movdqu_xm(int64_t{4}, int64_t{6}, int64_t{0}),
    pxor_xx(int64_t{0}, int64_t{4}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    movdqu_xm(int64_t{4}, int64_t{6}, int64_t{16}),
    pxor_xx(int64_t{1}, int64_t{4}),
    movdqu_mx(int64_t{7}, int64_t{16}, int64_t{1}),
    movdqu_xm(int64_t{4}, int64_t{6}, int64_t{32}),
    pxor_xx(int64_t{2}, int64_t{4}),
    movdqu_mx(int64_t{7}, int64_t{32}, int64_t{2}),
    movdqu_xm(int64_t{4}, int64_t{6}, int64_t{48}),
    pxor_xx(int64_t{3}, int64_t{4}),
    movdqu_mx(int64_t{7}, int64_t{48}, int64_t{3}),
    add_ri(int64_t{6}, int64_t{64}),
    add_ri(int64_t{7}, int64_t{64}),
    sub_ri(int64_t{1}, int64_t{64}),
    jmp(al_cat(p, "_64")),
    label(al_cat(p, "_16")),
    cmp_ri(int64_t{1}, int64_t{16}),
    jcc("b", al_cat(p, "_rem")),
    movdqa_xx(int64_t{0}, int64_t{11})
  );
  const auto a12 = xa_asm(
    xa_simd_enc1(xa_simd_paddd(a11, int64_t{11}, int64_t{5}), int64_t{0}),
    movdqu_xm(int64_t{4}, int64_t{6}, int64_t{0}),
    pxor_xx(int64_t{0}, int64_t{4}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{7}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{16}),
    jmp(al_cat(p, "_16")),
    label(al_cat(p, "_rem")),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", al_cat(p, "_done")),
    movdqa_xx(int64_t{0}, int64_t{11})
  );
  const auto a13 = xa_asm(
    xa_simd_enc1(a12, int64_t{0}),
    movdqu_mx(int64_t{4}, int64_t{288}, int64_t{0}),
    xor_rr(int64_t{9}, int64_t{9}),
    label(al_cat(p, "_cp")),
    movzx_rm8(int64_t{0}, int64_t{6}, int64_t{0}),
    mov_rr(int64_t{10}, int64_t{4}),
    add_ri(int64_t{10}, int64_t{288}),
    add_rr(int64_t{10}, int64_t{9}),
    movzx_rm8(int64_t{2}, int64_t{10}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{2}),
    mov_mr8(int64_t{7}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{1}),
    add_ri(int64_t{7}, int64_t{1}),
    add_ri(int64_t{9}, int64_t{1}),
    cmp_rr(int64_t{9}, int64_t{1}),
    jcc("b", al_cat(p, "_cp")),
    label(al_cat(p, "_done"))
  );
  return a13;
}

/// Derive auth_key ([rsp+240], xmm8) and enc_key ([rsp+256..287]) from key_gen_key + nonce, then expand enc_key and H^1..H^4.
// local
[[nodiscard]] AlVal xa_simd_siv_setup(auto acc) {
  const auto a0 = xa_simd_stq(
    xa_asm(
      acc,
      label("rt_aead_aes256_gcm_siv_hw"),
      push(int64_t{3}),
      push(int64_t{5}),
      push(int64_t{14}),
      sub_ri(int64_t{4}, int64_t{1120})
    ),
    int64_t{4},
    int64_t{464},
    int64_t{7}
  );
  const auto a1 = xa_simd_aes256_expand(
    xa_simd_ldq(a0, int64_t{7}, int64_t{7}, int64_t{0}),
    int64_t{7},
    int64_t{0}
  );
  const auto a2 = xa_asm(
    xa_simd_ldq(
      xa_simd_ldq(a1, int64_t{0}, int64_t{4}, int64_t{464}),
      int64_t{6},
      int64_t{0},
      int64_t{8}
    ),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr32(int64_t{4}, int64_t{288}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{0}),
    mov_mr32(int64_t{4}, int64_t{292}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{4}),
    mov_mr32(int64_t{4}, int64_t{296}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{8}),
    mov_mr32(int64_t{4}, int64_t{300}, int64_t{0})
  );
  const auto a3 = xa_asm(
    xa_simd_store_u32s(
      a2,
      int64_t{0},
      int64_t{448},
      sexp(int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0})
    ),
    movdqu_xm(int64_t{5}, int64_t{4}, int64_t{448}),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{288}),
    movdqa_xx(int64_t{1}, int64_t{0})
  );
  const auto a4 = xa_simd_paddd(
    xa_asm(
      xa_simd_paddd(
        xa_asm(xa_simd_paddd(a3, int64_t{1}, int64_t{5}), movdqa_xx(int64_t{2}, int64_t{1})),
        int64_t{2},
        int64_t{5}
      ),
      movdqa_xx(int64_t{3}, int64_t{2})
    ),
    int64_t{3},
    int64_t{5}
  );
  const auto a5 = xa_simd_paddd(
    xa_asm(
      xa_simd_paddd(xa_asm(a4, movdqa_xx(int64_t{8}, int64_t{3})), int64_t{8}, int64_t{5}),
      movdqa_xx(int64_t{9}, int64_t{8})
    ),
    int64_t{9},
    int64_t{5}
  );
  const auto a6 = xa_simd_enc1(xa_simd_enc1(xa_simd_enc4(a5), int64_t{8}), int64_t{9});
  const auto a7 = xa_asm(
    xa_simd_punpcklqdq(
      xa_simd_punpcklqdq(
        xa_simd_punpcklqdq(a6, int64_t{0}, int64_t{1}),
        int64_t{2},
        int64_t{3}
      ),
      int64_t{8},
      int64_t{9}
    ),
    movdqu_mx(int64_t{4}, int64_t{240}, int64_t{0}),
    movdqu_mx(int64_t{4}, int64_t{256}, int64_t{2}),
    movdqu_mx(int64_t{4}, int64_t{272}, int64_t{8})
  );
  const auto a8 = xa_simd_aes256_expand(a7, int64_t{4}, int64_t{256});
  const auto a9 = xa_asm(
    xa_simd_store_u32s(
      a8,
      int64_t{0},
      int64_t{304},
      sexp(int64_t{0}, int64_t{-1040187392}, int64_t{0}, int64_t{0})
    ),
    movdqu_xm(int64_t{7}, int64_t{4}, int64_t{304}),
    movdqu_xm(int64_t{8}, int64_t{4}, int64_t{240}),
    movdqu_mx(int64_t{4}, int64_t{320}, int64_t{8}),
    pshufd_xxi(int64_t{0}, int64_t{8}, int64_t{78}),
    pxor_xx(int64_t{0}, int64_t{8}),
    movdqu_mx(int64_t{4}, int64_t{384}, int64_t{0})
  );
  const auto a10 = xa_asm(
    xa_simd_pv_mul(a9, int64_t{9}, int64_t{8}, int64_t{8}),
    movdqu_mx(int64_t{4}, int64_t{336}, int64_t{9}),
    pshufd_xxi(int64_t{0}, int64_t{9}, int64_t{78}),
    pxor_xx(int64_t{0}, int64_t{9}),
    movdqu_mx(int64_t{4}, int64_t{400}, int64_t{0})
  );
  const auto a11 = xa_asm(
    xa_simd_pv_mul(a10, int64_t{9}, int64_t{9}, int64_t{8}),
    movdqu_mx(int64_t{4}, int64_t{352}, int64_t{9}),
    pshufd_xxi(int64_t{0}, int64_t{9}, int64_t{78}),
    pxor_xx(int64_t{0}, int64_t{9}),
    movdqu_mx(int64_t{4}, int64_t{416}, int64_t{0})
  );
  const auto a12 = xa_asm(
    xa_simd_pv_mul(a11, int64_t{9}, int64_t{9}, int64_t{8}),
    movdqu_mx(int64_t{4}, int64_t{368}, int64_t{9}),
    pshufd_xxi(int64_t{0}, int64_t{9}, int64_t{78}),
    pxor_xx(int64_t{0}, int64_t{9}),
    movdqu_mx(int64_t{4}, int64_t{432}, int64_t{0})
  );
  return xa_asm(a12, pxor_xx(int64_t{10}, int64_t{10}));
}

/// Finalize POLYVAL length block, XOR nonce, mask bit 127, and encrypt under rk_enc into xmm10.
// local
[[nodiscard]] AlVal xa_simd_siv_tag(auto acc) {
  const auto a0 = xa_simd_ldq(
    xa_simd_ldq(
      xa_simd_ldq(acc, int64_t{0}, int64_t{4}, int64_t{464}),
      int64_t{8},
      int64_t{0},
      int64_t{24}
    ),
    int64_t{9},
    int64_t{0},
    int64_t{40}
  );
  const auto a1 = xa_asm(a0, shl_ri(int64_t{8}, int64_t{3}), shl_ri(int64_t{9}, int64_t{3}));
  const auto a2 = xa_asm(
    xa_simd_stq(
      xa_simd_stq(a1, int64_t{4}, int64_t{288}, int64_t{8}),
      int64_t{4},
      int64_t{296},
      int64_t{9}
    ),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{288}),
    pxor_xx(int64_t{10}, int64_t{0})
  );
  const auto a3 = xa_simd_pv_mul(a2, int64_t{10}, int64_t{10}, int64_t{8});
  const auto a4 = xa_asm(
    xa_simd_ldq(
      xa_simd_ldq(a3, int64_t{0}, int64_t{4}, int64_t{464}),
      int64_t{6},
      int64_t{0},
      int64_t{8}
    ),
    mov_rm(int64_t{8}, int64_t{6}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{288}, int64_t{8}),
    mov_rm32(int64_t{8}, int64_t{6}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{296}, int64_t{8}),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{288}),
    pxor_xx(int64_t{10}, int64_t{0})
  );
  const auto a5 = xa_simd_pand(
    xa_asm(
      xa_simd_store_u32s(
        a4,
        int64_t{0},
        int64_t{288},
        sexp(int64_t{-1}, int64_t{-1}, int64_t{-1}, int64_t{2147483647})
      ),
      movdqu_xm(int64_t{0}, int64_t{4}, int64_t{288})
    ),
    int64_t{10},
    int64_t{0}
  );
  return xa_simd_enc1(a5, int64_t{10});
}

/// Emit `rt_aead_aes256_gcm_siv_hw(rdi = ctx) -> rax = 1 ok / 0 tag mismatch`.
// local
[[nodiscard]] AlVal xa_rt_aead_siv_onto(auto acc) {
  const auto a0 = xa_simd_siv_setup(acc);
  const auto a1 = xa_asm(
    xa_simd_ldq(
      xa_simd_ldq(a0, int64_t{0}, int64_t{4}, int64_t{464}),
      int64_t{8},
      int64_t{0},
      int64_t{64}
    ),
    test_rr(int64_t{8}, int64_t{8}),
    jcc("ne", ".Lsiv_open")
  );
  const auto a2 = xa_simd_pv_buf(
    xa_simd_ldq(
      xa_simd_ldq(
        xa_simd_ldq(a1, int64_t{0}, int64_t{4}, int64_t{464}),
        int64_t{6},
        int64_t{0},
        int64_t{16}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{24}
    ),
    ".Lsiv_sa"
  );
  const auto a3 = xa_simd_pv_buf(
    xa_simd_ldq(
      xa_simd_ldq(
        xa_simd_ldq(a2, int64_t{0}, int64_t{4}, int64_t{464}),
        int64_t{6},
        int64_t{0},
        int64_t{32}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{40}
    ),
    ".Lsiv_sp"
  );
  const auto a4 = xa_asm(
    xa_simd_siv_tag(a3),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{464}),
    mov_rm(int64_t{2}, int64_t{0}, int64_t{56}),
    movdqu_mx(int64_t{2}, int64_t{0}, int64_t{10})
  );
  const auto a5 = xa_simd_por(
    xa_asm(
      xa_simd_store_u32s(
        a4,
        int64_t{0},
        int64_t{288},
        sexp(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{-2147483648})
      ),
      movdqa_xx(int64_t{11}, int64_t{10}),
      movdqu_xm(int64_t{0}, int64_t{4}, int64_t{288})
    ),
    int64_t{11},
    int64_t{0}
  );
  const auto a6 = xa_simd_siv_ctr(
    xa_simd_ldq(
      xa_simd_ldq(
        xa_simd_ldq(
          xa_simd_ldq(a5, int64_t{0}, int64_t{4}, int64_t{464}),
          int64_t{6},
          int64_t{0},
          int64_t{32}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{40}
      ),
      int64_t{7},
      int64_t{0},
      int64_t{48}
    ),
    ".Lsiv_sc"
  );
  const auto a7 = xa_asm(a6, mov_ri(int64_t{8}, int64_t{1}), jmp(".Lsiv_exit"));
  const auto a8 = xa_asm(
    xa_simd_ldq(
      xa_simd_ldq(xa_asm(a7, label(".Lsiv_open")), int64_t{0}, int64_t{4}, int64_t{464}),
      int64_t{2},
      int64_t{0},
      int64_t{56}
    ),
    movdqu_xm(int64_t{11}, int64_t{2}, int64_t{0})
  );
  const auto a9 = xa_simd_por(
    xa_asm(
      xa_simd_store_u32s(
        a8,
        int64_t{0},
        int64_t{288},
        sexp(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{-2147483648})
      ),
      movdqu_xm(int64_t{0}, int64_t{4}, int64_t{288})
    ),
    int64_t{11},
    int64_t{0}
  );
  const auto a10 = xa_simd_siv_ctr(
    xa_simd_ldq(
      xa_simd_ldq(
        xa_simd_ldq(
          xa_simd_ldq(a9, int64_t{0}, int64_t{4}, int64_t{464}),
          int64_t{6},
          int64_t{0},
          int64_t{32}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{40}
      ),
      int64_t{7},
      int64_t{0},
      int64_t{48}
    ),
    ".Lsiv_oc"
  );
  const auto a11 = xa_simd_pv_buf(
    xa_asm(
      xa_simd_ldq(
        xa_simd_ldq(
          xa_simd_ldq(a10, int64_t{0}, int64_t{4}, int64_t{464}),
          int64_t{6},
          int64_t{0},
          int64_t{16}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{24}
      ),
      pxor_xx(int64_t{10}, int64_t{10})
    ),
    ".Lsiv_oa"
  );
  const auto a12 = xa_simd_pv_buf(
    xa_simd_ldq(
      xa_simd_ldq(
        xa_simd_ldq(a11, int64_t{0}, int64_t{4}, int64_t{464}),
        int64_t{6},
        int64_t{0},
        int64_t{48}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{40}
    ),
    ".Lsiv_op"
  );
  const auto a13 = xa_asm(
    xa_simd_siv_tag(a12),
    movdqu_mx(int64_t{4}, int64_t{288}, int64_t{10}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{464}),
    mov_rm(int64_t{2}, int64_t{0}, int64_t{56}),
    mov_rm(int64_t{14}, int64_t{4}, int64_t{288}),
    mov_rm(int64_t{3}, int64_t{4}, int64_t{296})
  );
  const auto a14 = xa_asm(
    xa_simd_xorq_m(
      xa_simd_xorq_m(a13, int64_t{14}, int64_t{2}, int64_t{0}),
      int64_t{3},
      int64_t{2},
      int64_t{8}
    ),
    mov_ri(int64_t{8}, int64_t{1}),
    or_rr(int64_t{14}, int64_t{3}),
    jcc("e", ".Lsiv_exit")
  );
  const auto a15 = xa_asm(
    xa_simd_ldq(
      xa_simd_ldq(a14, int64_t{1}, int64_t{0}, int64_t{40}),
      int64_t{7},
      int64_t{0},
      int64_t{48}
    ),
    xor_rr(int64_t{0}, int64_t{0})
  );
  const auto a16 = xa_asm(
    xa_simd_emit(a15, sexp(int64_t{243}, int64_t{170})),
    xor_rr(int64_t{8}, int64_t{8}),
    label(".Lsiv_exit")
  );
  const auto a17 = xa_simd_zero_xmms(
    xa_simd_wipe16(xa_asm(a16, pxor_xx(int64_t{1}, int64_t{1})), int64_t{0}, int64_t{70}),
    int64_t{0}
  );
  return xa_asm(
    a17,
    mov_rr(int64_t{0}, int64_t{8}),
    xor_rr(int64_t{11}, int64_t{11}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{7}, int64_t{7}),
    add_ri(int64_t{4}, int64_t{1120}),
    pop(int64_t{14}),
    pop(int64_t{5}),
    pop(int64_t{3}),
    ret()
  );
}

/// Copy `n` 16-byte blocks from `[src-base + src-off]` to `[dst-base + dst-off]` via xmm15 (legacy SSE only).
[[nodiscard]] AlVal xa_aead_gcm_copy16(auto acc, auto dst_base, auto dst_off, auto src_base, auto src_off, auto n) {
  if (n == int64_t{0}) {
    return acc;
  } else {
    return xa_aead_gcm_copy16(
      xa_asm(
        acc,
        movdqu_xm(int64_t{15}, src_base, src_off),
        movdqu_mx(dst_base, dst_off, int64_t{15})
      ),
      dst_base,
      (dst_off + int64_t{16}),
      src_base,
      (src_off + int64_t{16}),
      (n - int64_t{1})
    );
  }
}

/// Emit `vpclmulqdq zmm_dst, zmm_a, [base + disp], imm8` (512-bit EVEX, disp8*64 compressed).
// local
[[nodiscard]] AlVal xa_simd_zclmul_m(auto acc, auto dst, auto a, auto base, auto disp, auto imm) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    a,
    int64_t{68},
    dst,
    base,
    disp,
    int64_t{64},
    imm
  );
}

/// Emit `vinserti32x4 zmm_dst, zmm_src, [rsp + off], imm8`.
// local
[[nodiscard]] AlVal xa_simd_zins_m(auto acc, auto dst, auto src, auto off, auto imm) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    src,
    int64_t{56},
    dst,
    int64_t{4},
    off,
    int64_t{16},
    imm
  );
}

/// Store Q quad `reg` to `[base + qoff]` and its Karatsuba middle `vpshufd(reg, 0x4E) ^ reg` to `[base + qkoff]`
/// (temporary zmm12).
// local
[[nodiscard]] AlVal xa_simd_zst_q_qk(auto acc, auto base, auto qoff, auto qkoff, auto reg) {
  return xa_simd_zst(
    xa_simd_zxor(
      xa_simd_zpshufd(xa_simd_zst(acc, base, qoff, reg), int64_t{12}, reg, int64_t{78}),
      int64_t{12},
      int64_t{12},
      reg
    ),
    base,
    qkoff,
    int64_t{12}
  );
}

/// Reduce `[lo, hi, mid]` lane-wise with the reduction constant at `[rsp + 1472]` into `hi` (temporary `t`).
// local
[[nodiscard]] AlVal xa_simd_gcm_zreduce(auto acc, auto lo, auto hi, auto mid, auto t) {
  const auto a0 = xa_simd_zsrldq(xa_simd_zslldq(acc, t, mid, int64_t{8}), mid, mid, int64_t{8});
  const auto a1 = xa_simd_zclmul_m(
    xa_simd_zxor(xa_simd_zxor(a0, lo, lo, t), hi, hi, mid),
    t,
    lo,
    int64_t{4},
    int64_t{1472},
    int64_t{0}
  );
  const auto a2 = xa_simd_zclmul_m(
    xa_simd_zxor(xa_simd_zpshufd(a1, lo, lo, int64_t{78}), lo, lo, t),
    t,
    lo,
    int64_t{4},
    int64_t{1472},
    int64_t{0}
  );
  return xa_simd_ztern(xa_simd_zpshufd(a2, lo, lo, int64_t{78}), hi, lo, t, int64_t{150});
}

/// Lane-wise GF(2^128) product `dst = a * h` reduced mod GCM polynomial at `[rsp + 1472]` (`a`, `h` preserved).
// local
[[nodiscard]] AlVal xa_simd_gcm_zmulr(auto acc, auto dst, auto a, auto h, auto lo, auto mid, auto t) {
  const auto a0 = xa_simd_zclmul(
    xa_simd_zclmul(
      xa_simd_zclmul(xa_simd_zclmul(acc, lo, a, h, int64_t{0}), dst, a, h, int64_t{17}),
      mid,
      a,
      h,
      int64_t{1}
    ),
    t,
    a,
    h,
    int64_t{16}
  );
  return xa_simd_gcm_zreduce(xa_simd_zxor(a0, mid, mid, t), lo, dst, mid, t);
}

/// Compute H power quads Q0..Q7 (H^16'..H^1', H^32'..H^17') and their Karatsuba middles Qk0..Qk7 into `[base + 448..1471]`,
/// reading H^1'..H^4' from `[rsp + 320..383]` and the broadcast reduction poly from `[rsp + 1472]`. Leaves Q0..Q3 in
/// zmm8, zmm4, zmm2, zmm0.
[[nodiscard]] AlVal xa_aead_gcm_zhpow_to(auto acc, auto base) {
  const auto a0 = xa_simd_zins_m(
    xa_simd_zins_m(
      xa_simd_zins_m(
        xa_simd_zbcast(acc, int64_t{0}, int64_t{4}, int64_t{368}),
        int64_t{0},
        int64_t{0},
        int64_t{352},
        int64_t{1}
      ),
      int64_t{0},
      int64_t{0},
      int64_t{336},
      int64_t{2}
    ),
    int64_t{0},
    int64_t{0},
    int64_t{320},
    int64_t{3}
  );
  const auto a1 = xa_simd_gcm_zmulr(
    xa_simd_zbcast(a0, int64_t{1}, int64_t{4}, int64_t{368}),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{5},
    int64_t{6}
  );
  const auto a2 = xa_simd_gcm_zmulr(
    xa_simd_gcm_zmulr(
      xa_simd_zshuf64(a1, int64_t{3}, int64_t{2}, int64_t{2}, int64_t{0}),
      int64_t{4},
      int64_t{0},
      int64_t{3},
      int64_t{5},
      int64_t{6},
      int64_t{7}
    ),
    int64_t{8},
    int64_t{2},
    int64_t{3},
    int64_t{9},
    int64_t{12},
    int64_t{14}
  );
  const auto a3 = xa_simd_gcm_zmulr(
    xa_simd_gcm_zmulr(
      xa_simd_zshuf64(a2, int64_t{15}, int64_t{8}, int64_t{8}, int64_t{0}),
      int64_t{1},
      int64_t{8},
      int64_t{15},
      int64_t{3},
      int64_t{5},
      int64_t{6}
    ),
    int64_t{7},
    int64_t{4},
    int64_t{15},
    int64_t{9},
    int64_t{12},
    int64_t{14}
  );
  const auto a4 = xa_simd_gcm_zmulr(
    xa_simd_gcm_zmulr(
      a3,
      int64_t{3},
      int64_t{2},
      int64_t{15},
      int64_t{5},
      int64_t{6},
      int64_t{9}
    ),
    int64_t{5},
    int64_t{0},
    int64_t{15},
    int64_t{6},
    int64_t{12},
    int64_t{14}
  );
  const auto a5 = xa_simd_zst_q_qk(
    xa_simd_zst_q_qk(
      xa_simd_zst_q_qk(
        xa_simd_zst_q_qk(a4, base, int64_t{960}, int64_t{448}, int64_t{8}),
        base,
        int64_t{1024},
        int64_t{512},
        int64_t{4}
      ),
      base,
      int64_t{1088},
      int64_t{576},
      int64_t{2}
    ),
    base,
    int64_t{1152},
    int64_t{640},
    int64_t{0}
  );
  return xa_simd_zst_q_qk(
    xa_simd_zst_q_qk(
      xa_simd_zst_q_qk(
        xa_simd_zst_q_qk(a5, base, int64_t{1216}, int64_t{704}, int64_t{1}),
        base,
        int64_t{1280},
        int64_t{768},
        int64_t{7}
      ),
      base,
      int64_t{1344},
      int64_t{832},
      int64_t{3}
    ),
    base,
    int64_t{1408},
    int64_t{896},
    int64_t{5}
  );
}

/// Emit `vpclmulqdq zmm_dst, zmm_src, h, imm` where `h` is either a zmm register (`reg >= 0`) or `[r10 + off]` (`reg < 0`).
// local
[[nodiscard]] AlVal xa_simd_zclmul_q(auto acc, auto dst, auto src, auto hreg, auto qoff, auto imm) {
  if (hreg >= int64_t{0}) {
    return xa_simd_zclmul(acc, dst, src, hreg, imm);
  } else {
    return xa_simd_zclmul_m(acc, dst, src, int64_t{10}, qoff, imm);
  }
}

/// Paired 2-quad 3-vpclmulqdq Karatsuba ZMM GHASH accumulator for quads `(j, j + 1)`: folds both products into
/// lo zmm8, hi zmm9, and Karatsuba middle zmm14 using 3-input `vpternlogq` (0x96) and direct memory operands for
/// Q / Qk (AES-128 Q0..Q3 stay in zmm27..zmm30; `first` initializes zmm8/zmm9/zmm14; `cA`/`cB` consumed).
[[nodiscard]] AlVal xa_aead_gcm_zghash_k_pair(auto acc, auto j, auto first, auto nr, auto q, auto qk, auto xin) {
  const auto ca = (int64_t{4} + j);
  const auto cb = (int64_t{5} + j);
  const auto reg_p = ((nr == int64_t{10}) && (q == int64_t{960}));
  const auto ha = al_if(al_truthy(reg_p), [&]() { return (int64_t{27} + j); }, [&]() { return int64_t{-1}; });
  const auto hb = al_if(al_truthy(reg_p), [&]() { return (int64_t{28} + j); }, [&]() { return int64_t{-1}; });
  const auto qa = (q + (int64_t{64} * j));
  const auto qb = (qa + int64_t{64});
  const auto qka = (qk + (int64_t{64} * j));
  const auto qkb = (qka + int64_t{64});
  const auto a0 = xa_simd_z3(
    xa_simd_z3(acc, int64_t{2}, int64_t{0}, int64_t{0}, ca, ca, int64_t{31}, int64_t{-1}),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    cb,
    cb,
    int64_t{31},
    int64_t{-1}
  );
  const auto a1 = al_if((al_truthy(xin) && (j == int64_t{0})), [&]() { return xa_simd_zxor(a0, ca, ca, int64_t{10}); }, [&]() { return a0; });
  const auto a2 = [&]() -> AlVal {
    if (al_truthy(first)) {
      return xa_simd_zxor(
        xa_simd_zclmul_q(
          xa_simd_zclmul_q(a1, int64_t{8}, ca, ha, qa, int64_t{0}),
          int64_t{12},
          cb,
          hb,
          qb,
          int64_t{0}
        ),
        int64_t{8},
        int64_t{8},
        int64_t{12}
      );
    } else {
      return xa_simd_ztern(
        xa_simd_zclmul_q(
          xa_simd_zclmul_q(a1, int64_t{11}, ca, ha, qa, int64_t{0}),
          int64_t{12},
          cb,
          hb,
          qb,
          int64_t{0}
        ),
        int64_t{8},
        int64_t{11},
        int64_t{12},
        int64_t{150}
      );
    }
  }();
  const auto a3 = [&]() -> AlVal {
    if (al_truthy(first)) {
      return xa_simd_zxor(
        xa_simd_zclmul_q(
          xa_simd_zclmul_q(a2, int64_t{9}, ca, ha, qa, int64_t{17}),
          int64_t{12},
          cb,
          hb,
          qb,
          int64_t{17}
        ),
        int64_t{9},
        int64_t{9},
        int64_t{12}
      );
    } else {
      return xa_simd_ztern(
        xa_simd_zclmul_q(
          xa_simd_zclmul_q(a2, int64_t{11}, ca, ha, qa, int64_t{17}),
          int64_t{12},
          cb,
          hb,
          qb,
          int64_t{17}
        ),
        int64_t{9},
        int64_t{11},
        int64_t{12},
        int64_t{150}
      );
    }
  }();
  const auto a4 = xa_simd_zxor(
    xa_simd_zxor(
      xa_simd_zpshufd(
        xa_simd_zpshufd(a3, int64_t{11}, ca, int64_t{78}),
        int64_t{12},
        cb,
        int64_t{78}
      ),
      ca,
      ca,
      int64_t{11}
    ),
    cb,
    cb,
    int64_t{12}
  );
  if (al_truthy(first)) {
    return xa_simd_zxor(
      xa_simd_zclmul_m(
        xa_simd_zclmul_m(a4, int64_t{14}, ca, int64_t{10}, qka, int64_t{0}),
        int64_t{12},
        cb,
        int64_t{10},
        qkb,
        int64_t{0}
      ),
      int64_t{14},
      int64_t{14},
      int64_t{12}
    );
  } else {
    return xa_simd_ztern(
      xa_simd_zclmul_m(
        xa_simd_zclmul_m(a4, int64_t{11}, ca, int64_t{10}, qka, int64_t{0}),
        int64_t{12},
        cb,
        int64_t{10},
        qkb,
        int64_t{0}
      ),
      int64_t{14},
      int64_t{11},
      int64_t{12},
      int64_t{150}
    );
  }
}

/// Emit AES rounds `r..nr` in parallel across `n` quads (`zmm0 .. zmm(n-1)`) using `zmm(16 + r)`.
// local
[[nodiscard]] AlVal xa_simd_zrnd_n(auto acc, auto n, auto r, auto nr) {
  const auto k = (int64_t{16} + r);
  const auto m = ((r == int64_t{0}) ? int64_t{1} : int64_t{2});
  const auto o = [&]() -> AlVal {
    if (r == int64_t{0}) {
      return int64_t{239};
    } else if (r == nr) {
      return int64_t{221};
    } else {
      return int64_t{220};
    }
  }();
  const auto a0 = xa_simd_z3(acc, m, int64_t{0}, o, int64_t{0}, int64_t{0}, k, int64_t{-1});
  const auto a1 = al_if((n >= int64_t{2}), [&]() { return xa_simd_z3(a0, m, int64_t{0}, o, int64_t{1}, int64_t{1}, k, int64_t{-1}); }, [&]() { return a0; });
  const auto a2 = al_if((n >= int64_t{3}), [&]() { return xa_simd_z3(a1, m, int64_t{0}, o, int64_t{2}, int64_t{2}, k, int64_t{-1}); }, [&]() { return a1; });
  if (r == nr) {
    return a2;
  } else {
    return xa_simd_zrnd_n(a2, n, (r + int64_t{1}), nr);
  }
}

/// Single-quad 3-vpclmulqdq Karatsuba ZMM GHASH accumulator for `reg` against Q(qidx) (qidx=1..3 -> Q1..Q3);
/// `xin`: 0=none, 1=fold xmm10 into lane 0, 2=fold xmm10 into lane 1. `first`: init or XOR-add into zmm8/9/14.
// local
[[nodiscard]] AlVal xa_simd_zghash_q(auto acc, auto reg, auto qidx, auto first, auto nr, auto xin) {
  const auto h = al_if((nr == int64_t{10}), [&]() { return (int64_t{27} + qidx); }, [&]() { return int64_t{-1}; });
  const auto qo = (int64_t{960} + (int64_t{64} * qidx));
  const auto qko = (int64_t{448} + (int64_t{64} * qidx));
  const auto a0 = xa_simd_z3(acc, int64_t{2}, int64_t{0}, int64_t{0}, reg, reg, int64_t{31}, int64_t{-1});
  const auto a1 = [&]() -> AlVal {
    if (xin == int64_t{1}) {
      return xa_simd_zxor(a0, reg, reg, int64_t{10});
    } else if (xin == int64_t{2}) {
      return xa_simd_zxor(
        xa_simd_ev(
          xa_simd_zxor(a0, int64_t{11}, int64_t{11}, int64_t{11}),
          int64_t{2},
          int64_t{1},
          int64_t{3},
          int64_t{0},
          int64_t{11},
          int64_t{56},
          int64_t{11},
          int64_t{10},
          int64_t{1}
        ),
        reg,
        reg,
        int64_t{11}
      );
    } else {
      return a0;
    }
  }();
  const auto a2 = [&]() -> AlVal {
    if (al_truthy(first)) {
      return xa_simd_zclmul_q(a1, int64_t{8}, reg, h, qo, int64_t{0});
    } else {
      return xa_simd_zxor(
        xa_simd_zclmul_q(a1, int64_t{11}, reg, h, qo, int64_t{0}),
        int64_t{8},
        int64_t{8},
        int64_t{11}
      );
    }
  }();
  const auto a3 = [&]() -> AlVal {
    if (al_truthy(first)) {
      return xa_simd_zclmul_q(a2, int64_t{9}, reg, h, qo, int64_t{17});
    } else {
      return xa_simd_zxor(
        xa_simd_zclmul_q(a2, int64_t{11}, reg, h, qo, int64_t{17}),
        int64_t{9},
        int64_t{9},
        int64_t{11}
      );
    }
  }();
  const auto a4 = xa_simd_zxor(xa_simd_zpshufd(a3, int64_t{11}, reg, int64_t{78}), reg, reg, int64_t{11});
  if (al_truthy(first)) {
    return xa_simd_zclmul_m(a4, int64_t{14}, reg, int64_t{10}, qko, int64_t{0});
  } else {
    return xa_simd_zxor(
      xa_simd_zclmul_m(a4, int64_t{11}, reg, int64_t{10}, qko, int64_t{0}),
      int64_t{14},
      int64_t{14},
      int64_t{11}
    );
  }
}

/// Finish Karatsuba `zmm14 ^= zmm8 ^ zmm9`, reduce 4 lanes with `[rsp + 1472]`, and fold into xmm10 (zeroing upper 384 bits).
// local
[[nodiscard]] AlVal xa_simd_zghash_fin(auto acc) {
  const auto a0 = xa_simd_ztern(acc, int64_t{14}, int64_t{8}, int64_t{9}, int64_t{150});
  const auto a1 = xa_simd_zxor(
    xa_simd_zxor(
      xa_simd_zsrldq(
        xa_simd_zslldq(a0, int64_t{12}, int64_t{14}, int64_t{8}),
        int64_t{14},
        int64_t{14},
        int64_t{8}
      ),
      int64_t{8},
      int64_t{8},
      int64_t{12}
    ),
    int64_t{9},
    int64_t{9},
    int64_t{14}
  );
  const auto a2 = xa_simd_zxor(
    xa_simd_zpshufd(
      xa_simd_evm(
        a1,
        int64_t{2},
        int64_t{1},
        int64_t{3},
        int64_t{0},
        int64_t{8},
        int64_t{68},
        int64_t{12},
        int64_t{4},
        int64_t{1472},
        int64_t{64},
        int64_t{0}
      ),
      int64_t{8},
      int64_t{8},
      int64_t{78}
    ),
    int64_t{8},
    int64_t{8},
    int64_t{12}
  );
  const auto a3 = xa_simd_ztern(
    xa_simd_zpshufd(
      xa_simd_evm(
        a2,
        int64_t{2},
        int64_t{1},
        int64_t{3},
        int64_t{0},
        int64_t{8},
        int64_t{68},
        int64_t{12},
        int64_t{4},
        int64_t{1472},
        int64_t{64},
        int64_t{0}
      ),
      int64_t{8},
      int64_t{8},
      int64_t{78}
    ),
    int64_t{9},
    int64_t{8},
    int64_t{12},
    int64_t{150}
  );
  const auto a4 = xa_simd_vpxorq(
    xa_simd_ev(
      a3,
      int64_t{2},
      int64_t{1},
      int64_t{3},
      int64_t{1},
      int64_t{0},
      int64_t{59},
      int64_t{9},
      int64_t{12},
      int64_t{1}
    ),
    int64_t{1},
    int64_t{9},
    int64_t{9},
    int64_t{12}
  );
  return xa_simd_vpxorq(
    xa_simd_yext32x4(a4, int64_t{12}, int64_t{9}, int64_t{1}),
    int64_t{0},
    int64_t{10},
    int64_t{9},
    int64_t{12}
  );
}

/// Emit AES rounds `r..nr` on `zmm0..zmm2` stitched with forward GHASH instruction list `g` (`k` insns/round).
// local
[[nodiscard]] AlVal xa_simd_zrnd3_stitch(auto acc, auto r, auto nr, auto g, auto k) {
  const auto m = ((r == int64_t{0}) ? int64_t{1} : int64_t{2});
  const auto o = [&]() -> AlVal {
    if (r == int64_t{0}) {
      return int64_t{239};
    } else if (r == nr) {
      return int64_t{221};
    } else {
      return int64_t{220};
    }
  }();
  const auto rk = (int64_t{16} + r);
  const auto a0 = xa_simd_z3(
    xa_simd_z3(
      xa_simd_z3(acc, m, int64_t{0}, o, int64_t{0}, int64_t{0}, rk, int64_t{-1}),
      m,
      int64_t{0},
      o,
      int64_t{1},
      int64_t{1},
      rk,
      int64_t{-1}
    ),
    m,
    int64_t{0},
    o,
    int64_t{2},
    int64_t{2},
    rk,
    int64_t{-1}
  );
  const auto pr = xa_simd_push_n(a0, g, k);
  if (r == nr) {
    return al_head(xa_simd_push_n(al_head(pr), al_tail(pr), int64_t{1000000}));
  } else {
    return xa_simd_zrnd3_stitch(al_head(pr), (r + int64_t{1}), nr, al_tail(pr), k);
  }
}

/// Drain 176 B (11 blocks = 48+64+64 B, e.g. 1,200 B QUIC/TLS MTU) in one 3-quad VAES pass + single GHASH reduction.
/// When `pre-g` is non-nil (stitched from `_zf2` seal flush), overlaps `pre-g` with the 3-quad VAES rounds!
// local
[[nodiscard]] AlVal xa_simd_ztail11_core(auto acc, auto nr, auto lp, auto jp, auto pre_g) {
  const auto a1 = xa_simd_z3(
    acc,
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{13},
    int64_t{31},
    int64_t{-1}
  );
  const auto a2 = xa_simd_zaddd(
    xa_simd_zbcast(
      xa_simd_store_u32s(
        a1,
        int64_t{0},
        int64_t{256},
        sexp(int64_t{3}, int64_t{0}, int64_t{0}, int64_t{0})
      ),
      int64_t{11},
      int64_t{4},
      int64_t{256}
    ),
    int64_t{13},
    int64_t{13},
    int64_t{11}
  );
  const auto a3 = xa_simd_zaddd(
    xa_simd_z3(
      xa_simd_zaddd(
        xa_simd_z3(
          a2,
          int64_t{2},
          int64_t{0},
          int64_t{0},
          int64_t{1},
          int64_t{13},
          int64_t{31},
          int64_t{-1}
        ),
        int64_t{13},
        int64_t{13},
        int64_t{15}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{13},
      int64_t{31},
      int64_t{-1}
    ),
    int64_t{13},
    int64_t{13},
    int64_t{15}
  );
  const auto a4 = [&]() -> AlVal {
    if (al_is_null(pre_g)) {
      return xa_simd_zrnd_n(a3, int64_t{3}, int64_t{0}, nr);
    } else {
      const auto gl = al_reverse(pre_g);
      return xa_simd_zrnd3_stitch(
        a3,
        int64_t{0},
        nr,
        gl,
        al_div((al_len(gl) + nr), (nr + int64_t{1}))
      );
    }
  }();
  const auto a5 = xa_simd_yst64(
    xa_simd_vpxorq(
      xa_simd_yld64(a4, int64_t{4}, int64_t{6}, int64_t{0}),
      int64_t{1},
      int64_t{12},
      int64_t{0},
      int64_t{4}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{12}
  );
  const auto a6 = xa_simd_xst64(
    xa_simd_vpxorq(
      xa_simd_xld64(
        xa_simd_ev(
          a5,
          int64_t{2},
          int64_t{1},
          int64_t{3},
          int64_t{0},
          int64_t{0},
          int64_t{57},
          int64_t{0},
          int64_t{11},
          int64_t{2}
        ),
        int64_t{5},
        int64_t{6},
        int64_t{32}
      ),
      int64_t{0},
      int64_t{14},
      int64_t{11},
      int64_t{5}
    ),
    int64_t{2},
    int64_t{32},
    int64_t{14}
  );
  const auto a7 = xa_simd_zst(
    xa_simd_zxor(
      xa_simd_zld(a6, int64_t{6}, int64_t{6}, int64_t{48}),
      int64_t{1},
      int64_t{1},
      int64_t{6}
    ),
    int64_t{2},
    int64_t{48},
    int64_t{1}
  );
  const auto a8 = xa_asm(
    xa_simd_zst(
      xa_simd_zxor(
        xa_simd_zld(a7, int64_t{7}, int64_t{6}, int64_t{112}),
        int64_t{2},
        int64_t{2},
        int64_t{7}
      ),
      int64_t{2},
      int64_t{112},
      int64_t{2}
    ),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("ne", al_cat(lp, "_zt11h"))
  );
  const auto a9 = xa_asm(
    xa_simd_vmovq64(
      xa_simd_vmovq64(
        xa_simd_vmovq64(
          xa_simd_vmovq64(a8, int64_t{1}, int64_t{4}, int64_t{12}),
          int64_t{0},
          int64_t{5},
          int64_t{14}
        ),
        int64_t{2},
        int64_t{6},
        int64_t{1}
      ),
      int64_t{2},
      int64_t{7},
      int64_t{2}
    ),
    label(al_cat(lp, "_zt11h"))
  );
  const auto a10 = xa_simd_ev(
    xa_simd_ev(
      xa_simd_yext32x4(
        xa_simd_ev(
          xa_simd_zxor(a9, int64_t{12}, int64_t{12}, int64_t{12}),
          int64_t{2},
          int64_t{1},
          int64_t{3},
          int64_t{0},
          int64_t{12},
          int64_t{56},
          int64_t{12},
          int64_t{4},
          int64_t{1}
        ),
        int64_t{11},
        int64_t{4},
        int64_t{1}
      ),
      int64_t{2},
      int64_t{1},
      int64_t{3},
      int64_t{0},
      int64_t{12},
      int64_t{56},
      int64_t{12},
      int64_t{11},
      int64_t{2}
    ),
    int64_t{2},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    int64_t{12},
    int64_t{56},
    int64_t{5},
    int64_t{5},
    int64_t{3}
  );
  const auto a11 = xa_simd_zghash_fin(
    xa_simd_zghash_q(
      xa_simd_zghash_q(
        xa_simd_zghash_q(a10, int64_t{5}, int64_t{1}, true, nr, int64_t{2}),
        int64_t{6},
        int64_t{2},
        nullptr,
        nr,
        int64_t{0}
      ),
      int64_t{7},
      int64_t{3},
      nullptr,
      nr,
      int64_t{0}
    )
  );
  return xa_asm(
    a11,
    add_ri(int64_t{6}, int64_t{176}),
    add_ri(int64_t{2}, int64_t{176}),
    sub_ri(int64_t{1}, int64_t{176}),
    jmp(al_cat(jp, "_zt4"))
  );
}

/// Exported stitched 11-block tail for `_zf2` seal flush (overlaps pending Q0..Q3 GHASH with the 176 B VAES rounds).
[[nodiscard]] AlVal xa_aead_gcm_ztail11_stitched(auto acc, auto nr, auto p, auto pre_g) {
  return xa_simd_ztail11_core(acc, nr, al_cat(p, "_sf"), p, pre_g);
}

/// Drain 176 B (11 blocks) when `rcx >= 176`, else branch to `_zt8`.
// local
[[nodiscard]] AlVal xa_simd_ztail11(auto acc, auto nr, auto p) {
  return xa_simd_ztail11_core(
    xa_asm(acc, cmp_ri(int64_t{1}, int64_t{176}), jcc("b", al_cat(p, "_zt8"))),
    nr,
    p,
    p,
    nullptr
  );
}

/// Drain 64..255 B remainders inside AVX-512 GCM (`176 B` 11-block, `128 B` 8-block, `64 B` 4-block) before `zexit`.
[[nodiscard]] AlVal xa_aead_gcm_ztail(auto acc, auto nr, auto p) {
  const auto a0 = xa_asm(
    xa_simd_ztail11(acc, nr, p),
    label(al_cat(p, "_zt8")),
    cmp_ri(int64_t{1}, int64_t{128}),
    jcc("b", al_cat(p, "_zt4"))
  );
  const auto a1 = xa_simd_zaddd(
    xa_simd_z3(
      xa_simd_zaddd(
        xa_simd_z3(
          a0,
          int64_t{2},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{13},
          int64_t{31},
          int64_t{-1}
        ),
        int64_t{13},
        int64_t{13},
        int64_t{15}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{13},
      int64_t{31},
      int64_t{-1}
    ),
    int64_t{13},
    int64_t{13},
    int64_t{15}
  );
  const auto a2 = xa_simd_zrnd_n(a1, int64_t{2}, int64_t{0}, nr);
  const auto a3 = xa_simd_zst(
    xa_simd_zxor(
      xa_simd_zld(a2, int64_t{6}, int64_t{6}, int64_t{0}),
      int64_t{0},
      int64_t{0},
      int64_t{6}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0}
  );
  const auto a4 = xa_asm(
    xa_simd_zst(
      xa_simd_zxor(
        xa_simd_zld(a3, int64_t{7}, int64_t{6}, int64_t{64}),
        int64_t{1},
        int64_t{1},
        int64_t{7}
      ),
      int64_t{2},
      int64_t{64},
      int64_t{1}
    ),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("ne", al_cat(p, "_zt8h"))
  );
  const auto a5 = xa_asm(
    xa_simd_vmovq64(
      xa_simd_vmovq64(a4, int64_t{2}, int64_t{6}, int64_t{0}),
      int64_t{2},
      int64_t{7},
      int64_t{1}
    ),
    label(al_cat(p, "_zt8h"))
  );
  const auto a6 = xa_asm(
    xa_simd_zghash_fin(
      xa_simd_zghash_q(
        xa_simd_zghash_q(a5, int64_t{6}, int64_t{2}, true, nr, int64_t{1}),
        int64_t{7},
        int64_t{3},
        nullptr,
        nr,
        int64_t{0}
      )
    ),
    add_ri(int64_t{6}, int64_t{128}),
    add_ri(int64_t{2}, int64_t{128}),
    sub_ri(int64_t{1}, int64_t{128}),
    label(al_cat(p, "_zt4")),
    cmp_ri(int64_t{1}, int64_t{64}),
    jcc("b", al_cat(p, "_zt_done"))
  );
  const auto a7 = xa_simd_zrnd_n(
    xa_simd_zaddd(
      xa_simd_z3(
        a6,
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{13},
        int64_t{31},
        int64_t{-1}
      ),
      int64_t{13},
      int64_t{13},
      int64_t{15}
    ),
    int64_t{1},
    int64_t{0},
    nr
  );
  const auto a8 = xa_asm(
    xa_simd_zst(
      xa_simd_zxor(
        xa_simd_zld(a7, int64_t{4}, int64_t{6}, int64_t{0}),
        int64_t{0},
        int64_t{0},
        int64_t{4}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{0}
    ),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("ne", al_cat(p, "_zt4h"))
  );
  const auto a9 = xa_asm(
    xa_simd_vmovq64(a8, int64_t{2}, int64_t{4}, int64_t{0}),
    label(al_cat(p, "_zt4h"))
  );
  return xa_asm(
    xa_simd_zghash_fin(xa_simd_zghash_q(a9, int64_t{4}, int64_t{3}, true, nr, int64_t{1})),
    add_ri(int64_t{6}, int64_t{64}),
    add_ri(int64_t{2}, int64_t{64}),
    sub_ri(int64_t{1}, int64_t{64}),
    label(al_cat(p, "_zt_done"))
  );
}

/// Keccak rho rotation count of lane i = x + 5y.
// local
[[nodiscard]] AlVal xa_simd_kk_rho(auto i) {
  return al_nth(i, sexp(
    int64_t{0},
    int64_t{1},
    int64_t{62},
    int64_t{28},
    int64_t{27},
    int64_t{36},
    int64_t{44},
    int64_t{6},
    int64_t{55},
    int64_t{20},
    int64_t{3},
    int64_t{10},
    int64_t{43},
    int64_t{25},
    int64_t{39},
    int64_t{41},
    int64_t{45},
    int64_t{15},
    int64_t{21},
    int64_t{8},
    int64_t{18},
    int64_t{2},
    int64_t{61},
    int64_t{56},
    int64_t{14}
  ));
}

/// Load lanes i..24 into xmm(i..24) from [base + 8*i] via EVEX vmovq.
// local
[[nodiscard]] AlVal xa_simd_kk_load(auto acc, auto base, auto i) {
  if (i > int64_t{24}) {
    return acc;
  } else {
    return xa_simd_kk_load(xa_simd_xldq(acc, i, base, (int64_t{8} * i)), base, (i + int64_t{1}));
  }
}

/// Store lanes i..24 from xmm(i..24) to [base + 8*i] via EVEX vmovq.
// local
[[nodiscard]] AlVal xa_simd_kk_store(auto acc, auto base, auto i) {
  if (i > int64_t{24}) {
    return acc;
  } else {
    return xa_simd_kk_store(xa_simd_xstq(acc, base, (int64_t{8} * i), i), base, (i + int64_t{1}));
  }
}

/// Zero xmm(i..31) via 128-bit EVEX vpxorq (zeroes full 512-bit zmm registers without 512-bit transitions).
// local
[[nodiscard]] AlVal xa_simd_kk_wipe(auto acc, auto i) {
  if (i > int64_t{31}) {
    return acc;
  } else {
    return xa_simd_kk_wipe(xa_simd_xxorq(acc, i, i, i), (i + int64_t{1}));
  }
}

/// Theta step 1: compute column parities C[x] in xmm(25+x) via 0-cycle vmovdqa64 + two vpternlogq(0x96).
// local
[[nodiscard]] AlVal xa_simd_kk_theta_c(auto acc, auto x) {
  if (x > int64_t{4}) {
    return acc;
  } else {
    const auto c = (int64_t{25} + x);
    const auto a0 = xa_simd_xmov64(acc, c, x);
    const auto a1 = xa_simd_ytern(a0, int64_t{0}, c, (x + int64_t{5}), (x + int64_t{10}), int64_t{150});
    const auto a2 = xa_simd_ytern(a1, int64_t{0}, c, (x + int64_t{15}), (x + int64_t{20}), int64_t{150});
    return xa_simd_kk_theta_c(a2, (x + int64_t{1}));
  }
}

/// Theta step 2: compute D[0..4] in place into xmm29(D0), xmm25(D1), xmm26(D2), xmm27(D3), xmm28(D4) from C[0..4]
/// in xmm25..xmm29 using xmm30/xmm31 (5 independent vprolq+vpxorq pairs, 1 0c move).
// local
[[nodiscard]] AlVal xa_simd_kk_theta_d(auto acc) {
  const auto a0 = xa_simd_xxorq(
    xa_simd_xprolq(acc, int64_t{30}, int64_t{26}, int64_t{1}),
    int64_t{30},
    int64_t{30},
    int64_t{29}
  );
  const auto a1 = xa_simd_xxorq(
    xa_simd_xprolq(a0, int64_t{31}, int64_t{28}, int64_t{1}),
    int64_t{26},
    int64_t{26},
    int64_t{31}
  );
  const auto a2 = xa_simd_xxorq(
    xa_simd_xprolq(a1, int64_t{31}, int64_t{25}, int64_t{1}),
    int64_t{28},
    int64_t{28},
    int64_t{31}
  );
  const auto a3 = xa_simd_xxorq(
    xa_simd_xprolq(a2, int64_t{31}, int64_t{27}, int64_t{1}),
    int64_t{25},
    int64_t{25},
    int64_t{31}
  );
  const auto a4 = xa_simd_xxorq(
    xa_simd_xprolq(a3, int64_t{31}, int64_t{29}, int64_t{1}),
    int64_t{27},
    int64_t{27},
    int64_t{31}
  );
  return xa_simd_xmov64(a4, int64_t{29}, int64_t{30});
}

/// Register holding D[col] after xa-simd-kk-theta-d: D[0]=29, D[1]=25, D[2]=26, D[3]=27, D[4]=28.
// local
[[nodiscard]] AlVal xa_simd_kk_dreg(auto lane) {
  return al_nth(al_mod(lane, int64_t{5}), sexp(int64_t{29}, int64_t{25}, int64_t{26}, int64_t{27}, int64_t{28}));
}

/// Fused Theta-XOR + Rho + Pi: walk the 24-cycle in reverse, interleaving vpxorq(FP0/3) and vprolq(FP1/2).
// local
[[nodiscard]] AlVal xa_simd_kk_rhopi_lp(auto acc, auto cyc) {
  if (al_is_null(al_tail(cyc))) {
    return xa_simd_xprolq(acc, al_head(cyc), int64_t{30}, int64_t{1});
  } else {
    const auto dst = al_head(cyc);
    const auto src = al_head(al_tail(cyc));
    const auto a0 = xa_simd_xxorq(acc, int64_t{31}, src, xa_simd_kk_dreg(src));
    return xa_simd_kk_rhopi_lp(
      xa_simd_xprolq(a0, dst, int64_t{31}, xa_simd_kk_rho(src)),
      al_tail(cyc)
    );
  }
}

/// Apply D[0] to lane 0, save A[1]^D[1] in xmm30, then run fused Theta-XOR + Rho + Pi across lanes 1..24.
// local
[[nodiscard]] AlVal xa_simd_kk_rhopi(auto acc) {
  return xa_simd_kk_rhopi_lp(
    xa_simd_xxorq(
      xa_simd_xxorq(acc, int64_t{0}, int64_t{0}, int64_t{29}),
      int64_t{30},
      int64_t{1},
      int64_t{25}
    ),
    sexp(
      int64_t{1},
      int64_t{6},
      int64_t{9},
      int64_t{22},
      int64_t{14},
      int64_t{20},
      int64_t{2},
      int64_t{12},
      int64_t{13},
      int64_t{19},
      int64_t{23},
      int64_t{15},
      int64_t{4},
      int64_t{24},
      int64_t{21},
      int64_t{8},
      int64_t{16},
      int64_t{5},
      int64_t{3},
      int64_t{18},
      int64_t{17},
      int64_t{11},
      int64_t{7},
      int64_t{10}
    )
  );
}

/// Chi across rows y..4 using xmm30/31 scratch while overlapping next-round Theta C[0..4] (xmm25..29) on the fly:
/// row 0 + Iota seeds C[0..4], row 2 folds rows 1+2 via vpternlogq(0x96), row 4 folds rows 3+4.
// local
[[nodiscard]] AlVal xa_simd_kk_chi_fold(auto acc, auto x, auto r1, auto r2) {
  if (x > int64_t{4}) {
    return acc;
  } else {
    return xa_simd_kk_chi_fold(
      xa_simd_ytern(acc, int64_t{0}, (int64_t{25} + x), (r1 + x), (r2 + x), int64_t{150}),
      (x + int64_t{1}),
      r1,
      r2
    );
  }
}

// local
[[nodiscard]] AlVal xa_simd_kk_chi_seed(auto acc, auto x) {
  if (x > int64_t{4}) {
    return acc;
  } else {
    return xa_simd_kk_chi_seed(xa_simd_xmov64(acc, (int64_t{25} + x), x), (x + int64_t{1}));
  }
}

// local
[[nodiscard]] AlVal xa_simd_kk_chi(auto acc, auto y, auto rc_reg) {
  if (y > int64_t{4}) {
    return acc;
  } else {
    const auto r0 = (int64_t{5} * y);
    const auto r1 = (r0 + int64_t{1});
    const auto r2 = (r0 + int64_t{2});
    const auto r3 = (r0 + int64_t{3});
    const auto r4 = (r0 + int64_t{4});
    const auto a0 = xa_simd_xmov64(xa_simd_xmov64(acc, int64_t{30}, r0), int64_t{31}, r1);
    const auto a1 = xa_simd_ytern(
      xa_simd_ytern(
        xa_simd_ytern(a0, int64_t{0}, r0, r1, r2, int64_t{210}),
        int64_t{0},
        r1,
        r2,
        r3,
        int64_t{210}
      ),
      int64_t{0},
      r2,
      r3,
      r4,
      int64_t{210}
    );
    const auto a2 = xa_simd_ytern(
      xa_simd_ytern(a1, int64_t{0}, r3, r4, int64_t{30}, int64_t{210}),
      int64_t{0},
      r4,
      int64_t{30},
      int64_t{31},
      int64_t{210}
    );
    const auto a3 = [&]() -> AlVal {
      if (y == int64_t{0}) {
        return xa_simd_kk_chi_seed(
          xa_asm(
            xa_simd_xxorq(
              xa_simd_xldq(a2, int64_t{30}, rc_reg, int64_t{0}),
              int64_t{0},
              int64_t{0},
              int64_t{30}
            ),
            add_ri(rc_reg, int64_t{8})
          ),
          int64_t{0}
        );
      } else if (y == int64_t{2}) {
        return xa_simd_kk_chi_fold(a2, int64_t{0}, int64_t{5}, int64_t{10});
      } else if (y == int64_t{4}) {
        return xa_simd_kk_chi_fold(a2, int64_t{0}, int64_t{15}, int64_t{20});
      } else {
        return a2;
      }
    }();
    return xa_simd_kk_chi(a3, (y + int64_t{1}), rc_reg);
  }
}

/// Emit one AVX-512VL Keccak-f[1600] round assuming C[0..4] are already in xmm25..29; leaves next C[0..4] in xmm25..29.
// local
[[nodiscard]] AlVal xa_simd_kk_round(auto acc, auto rc_reg) {
  return xa_simd_kk_chi(xa_simd_kk_rhopi(xa_simd_kk_theta_d(acc)), int64_t{0}, rc_reg);
}

/// Emit `rt_keccak1x_avx512(rdi = stp, rsi = rcp) -> rax = 1`: 24-round in-register AVX-512VL Keccak-f[1600].
// local
[[nodiscard]] AlVal xa_rt_keccak1x_avx512_onto(auto acc) {
  const auto a0 = xa_asm(
    xa_simd_kk_theta_c(
      xa_simd_kk_load(xa_asm(acc, label("rt_keccak1x_avx512")), int64_t{7}, int64_t{0}),
      int64_t{0}
    ),
    mov_ri(int64_t{1}, int64_t{24}),
    label(".Lkk1z_rnd")
  );
  const auto a1 = xa_asm(
    xa_simd_kk_round(a0, int64_t{6}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", ".Lkk1z_rnd")
  );
  const auto a2 = xa_simd_kk_wipe(xa_simd_kk_store(a1, int64_t{7}, int64_t{0}), int64_t{0});
  return xa_asm(a2, mov_ri(int64_t{0}, int64_t{1}), ret());
}

/// XOR message lanes hi down to lo from [rsi + 8*k] into xmm(k) using scratch xmm30/xmm31 (strictly 8-byte loads).
// local
[[nodiscard]] AlVal xa_simd_kk_xor_lanes(auto acc, auto hi, auto lo) {
  if (hi < lo) {
    return acc;
  } else {
    const auto tmp = (((hi & int64_t{1}) == int64_t{0}) ? int64_t{30} : int64_t{31});
    return xa_simd_kk_xor_lanes(
      xa_simd_xxorq(xa_simd_xldq(acc, tmp, int64_t{6}, (int64_t{8} * hi)), hi, hi, tmp),
      (hi - int64_t{1}),
      lo
    );
  }
}

/// Emit `rt_keccak1x_absorb_avx512(rdi = stp, rsi = mp, rdx = nblocks, rcx = rate, r8 = rcp) -> rax = 1/0`:
/// absorbs all nblocks full blocks of rate bytes (72/104/136/144/168) keeping xmm0..xmm24 live across blocks.
// local
[[nodiscard]] AlVal xa_rt_keccak1x_absorb_avx512_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_keccak1x_absorb_avx512"),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", ".Lkkab_z"),
    cmp_ri(int64_t{1}, int64_t{136}),
    jcc("e", ".Lkkab_ok"),
    cmp_ri(int64_t{1}, int64_t{168}),
    jcc("e", ".Lkkab_ok"),
    cmp_ri(int64_t{1}, int64_t{144}),
    jcc("e", ".Lkkab_ok"),
    cmp_ri(int64_t{1}, int64_t{104}),
    jcc("e", ".Lkkab_ok"),
    cmp_ri(int64_t{1}, int64_t{72}),
    jcc("e", ".Lkkab_ok"),
    xor_rr(int64_t{0}, int64_t{0}),
    ret(),
    label(".Lkkab_ok")
  );
  const auto a1 = xa_asm(
    xa_simd_kk_load(a0, int64_t{7}, int64_t{0}),
    label(".Lkkab_blk"),
    cmp_ri(int64_t{1}, int64_t{136}),
    jcc("e", ".Lkkab_x17"),
    cmp_ri(int64_t{1}, int64_t{168}),
    jcc("e", ".Lkkab_x21"),
    cmp_ri(int64_t{1}, int64_t{144}),
    jcc("e", ".Lkkab_x18"),
    cmp_ri(int64_t{1}, int64_t{104}),
    jcc("e", ".Lkkab_x13"),
    jmp(".Lkkab_x9"),
    label(".Lkkab_x21")
  );
  const auto a2 = xa_asm(xa_simd_kk_xor_lanes(a1, int64_t{20}, int64_t{18}), label(".Lkkab_x18"));
  const auto a3 = xa_asm(xa_simd_kk_xor_lanes(a2, int64_t{17}, int64_t{17}), label(".Lkkab_x17"));
  const auto a4 = xa_asm(xa_simd_kk_xor_lanes(a3, int64_t{16}, int64_t{13}), label(".Lkkab_x13"));
  const auto a5 = xa_asm(xa_simd_kk_xor_lanes(a4, int64_t{12}, int64_t{9}), label(".Lkkab_x9"));
  const auto a6 = xa_asm(
    xa_simd_kk_theta_c(xa_simd_kk_xor_lanes(a5, int64_t{8}, int64_t{0}), int64_t{0}),
    add_rr(int64_t{6}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{8}),
    mov_ri(int64_t{10}, int64_t{12}),
    label(".Lkkab_rnd")
  );
  const auto a7 = xa_asm(
    xa_simd_kk_round(xa_simd_kk_round(a6, int64_t{9}), int64_t{9}),
    sub_ri(int64_t{10}, int64_t{1}),
    jcc("ne", ".Lkkab_rnd"),
    sub_ri(int64_t{2}, int64_t{1}),
    jcc("ne", ".Lkkab_blk")
  );
  const auto a8 = xa_simd_kk_wipe(xa_simd_kk_store(a7, int64_t{7}, int64_t{0}), int64_t{0});
  return xa_asm(
    a8,
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    label(".Lkkab_z"),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// EVEX.512 `vpermq zmm_dst, zmm_src, imm8` (per-256-bit-lane u64 permutation) and memory-folded `vpxorq`.
// local
[[nodiscard]] AlVal xa_simd_zpermq(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_ev(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{3},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    dst,
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_zxormq(auto acc, auto dst, auto a, auto base, auto disp) {
  return xa_simd_evm(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{239},
    dst,
    base,
    disp,
    int64_t{64},
    int64_t{-1}
  );
}

/// Half-step of interleaved 2-pair ZMM Argon2 GB: a += b + 2*lo32(a)*lo32(b); d = rotr(d ^ a, rot).
// local
[[nodiscard]] AlVal xa_simd_a2z_half(auto acc, auto a0, auto b0, auto d0, auto a1, auto b1, auto d1, auto rot) {
  const auto a = xa_simd_p5_mulq(
    xa_simd_p5_mulq(acc, int64_t{2}, int64_t{16}, a0, b0),
    int64_t{2},
    int64_t{17},
    a1,
    b1
  );
  const auto a_2 = xa_simd_p5_addq(xa_simd_p5_addq(a, int64_t{2}, a0, a0, b0), int64_t{2}, a1, a1, b1);
  const auto a_3 = xa_simd_p5_addq(
    xa_simd_p5_addq(a_2, int64_t{2}, int64_t{16}, int64_t{16}, int64_t{16}),
    int64_t{2},
    int64_t{17},
    int64_t{17},
    int64_t{17}
  );
  const auto a_4 = xa_simd_p5_addq(
    xa_simd_p5_addq(a_3, int64_t{2}, a0, a0, int64_t{16}),
    int64_t{2},
    a1,
    a1,
    int64_t{17}
  );
  const auto a_5 = xa_simd_vpxorq(xa_simd_vpxorq(a_4, int64_t{2}, d0, d0, a0), int64_t{2}, d1, d1, a1);
  return xa_simd_yprorq(xa_simd_yprorq(a_5, int64_t{2}, d0, d0, rot), int64_t{2}, d1, d1, rot);
}

/// One full interleaved 4-way ZMM GB over two 2-row/2-col pairs (a0..d0) and (a1..d1).
// local
[[nodiscard]] AlVal xa_simd_a2z_gb2(auto acc, auto a0, auto b0, auto c0, auto d0, auto a1, auto b1, auto c1, auto d1) {
  const auto a = xa_simd_a2z_half(acc, a0, b0, d0, a1, b1, d1, int64_t{32});
  const auto a_2 = xa_simd_a2z_half(a, c0, d0, b0, c1, d1, b1, int64_t{24});
  const auto a_3 = xa_simd_a2z_half(a_2, a0, b0, d0, a1, b1, d1, int64_t{16});
  return xa_simd_a2z_half(a_3, c0, d0, b0, c1, d1, b1, int64_t{63});
}

/// One full interleaved RFC 9106 P permutation over two 2-row/2-col ZMM quads (4 full rows or 4 full columns).
// local
[[nodiscard]] AlVal xa_simd_a2z_p2(auto acc, auto a0, auto b0, auto c0, auto d0, auto a1, auto b1, auto c1, auto d1) {
  const auto a = xa_simd_a2z_gb2(acc, a0, b0, c0, d0, a1, b1, c1, d1);
  const auto a_2 = xa_simd_zpermq(xa_simd_zpermq(a, b0, b0, int64_t{57}), b1, b1, int64_t{57});
  const auto a_3 = xa_simd_zpermq(xa_simd_zpermq(a_2, c0, c0, int64_t{78}), c1, c1, int64_t{78});
  const auto a_4 = xa_simd_zpermq(xa_simd_zpermq(a_3, d0, d0, int64_t{147}), d1, d1, int64_t{147});
  const auto a_5 = xa_simd_a2z_gb2(a_4, a0, b0, c0, d0, a1, b1, c1, d1);
  const auto a_6 = xa_simd_zpermq(xa_simd_zpermq(a_5, b0, b0, int64_t{147}), b1, b1, int64_t{147});
  const auto a_7 = xa_simd_zpermq(xa_simd_zpermq(a_6, c0, c0, int64_t{78}), c1, c1, int64_t{78});
  return xa_simd_zpermq(xa_simd_zpermq(a_7, d0, d0, int64_t{57}), d1, d1, int64_t{57});
}

/// Load R = prev ^ ref for row-pairs k..3 into [rsp + 256k] and pack into zmm(4k..4k+3).
// local
[[nodiscard]] AlVal xa_simd_a2z_load(auto acc, auto k) {
  if (k == int64_t{4}) {
    return acc;
  } else {
    const auto off = (k * int64_t{256});
    const auto z = (k * int64_t{4});
    const auto a = xa_simd_zst(
      xa_simd_zxormq(
        xa_simd_zld(acc, int64_t{16}, int64_t{6}, off),
        int64_t{16},
        int64_t{16},
        int64_t{2},
        off
      ),
      int64_t{4},
      off,
      int64_t{16}
    );
    const auto a_2 = xa_simd_zst(
      xa_simd_zxormq(
        xa_simd_zld(a, int64_t{17}, int64_t{6}, (off + int64_t{64})),
        int64_t{17},
        int64_t{17},
        int64_t{2},
        (off + int64_t{64})
      ),
      int64_t{4},
      (off + int64_t{64}),
      int64_t{17}
    );
    const auto a_3 = xa_simd_zst(
      xa_simd_zxormq(
        xa_simd_zld(a_2, int64_t{18}, int64_t{6}, (off + int64_t{128})),
        int64_t{18},
        int64_t{18},
        int64_t{2},
        (off + int64_t{128})
      ),
      int64_t{4},
      (off + int64_t{128}),
      int64_t{18}
    );
    const auto a_4 = xa_simd_zst(
      xa_simd_zxormq(
        xa_simd_zld(a_3, int64_t{19}, int64_t{6}, (off + int64_t{192})),
        int64_t{19},
        int64_t{19},
        int64_t{2},
        (off + int64_t{192})
      ),
      int64_t{4},
      (off + int64_t{192}),
      int64_t{19}
    );
    const auto a_5 = xa_simd_zshuf64(
      xa_simd_zshuf64(a_4, z, int64_t{16}, int64_t{18}, int64_t{68}),
      (z + int64_t{1}),
      int64_t{16},
      int64_t{18},
      int64_t{238}
    );
    const auto a_6 = xa_simd_zshuf64(
      xa_simd_zshuf64(a_5, (z + int64_t{2}), int64_t{17}, int64_t{19}, int64_t{68}),
      (z + int64_t{3}),
      int64_t{17},
      int64_t{19},
      int64_t{238}
    );
    return xa_simd_a2z_load(a_6, (k + int64_t{1}));
  }
}

/// In-register 128-bit lane transpose (0xD8 = 216, self-inverse) over zmm(i..15).
// local
[[nodiscard]] AlVal xa_simd_a2z_xpose(auto acc, auto i) {
  if (i == int64_t{16}) {
    return acc;
  } else {
    return xa_simd_a2z_xpose(xa_simd_zshuf64(acc, i, i, i, int64_t{216}), (i + int64_t{1}));
  }
}

/// Unpack zmm(4k..4k+3), XOR with saved R in [rsp + 256k] (and [rdi + 256k] when xorp), and store to [rdi + 256k].
// local
[[nodiscard]] AlVal xa_simd_a2z_store(auto acc, auto k, auto xorp) {
  if (k == int64_t{4}) {
    return acc;
  } else {
    const auto off = (k * int64_t{256});
    const auto z = (k * int64_t{4});
    const auto a = xa_simd_zxormq(
      xa_simd_zshuf64(acc, int64_t{16}, z, (z + int64_t{1}), int64_t{68}),
      int64_t{16},
      int64_t{16},
      int64_t{4},
      off
    );
    const auto a_2 = xa_simd_zxormq(
      xa_simd_zshuf64(a, int64_t{17}, (z + int64_t{2}), (z + int64_t{3}), int64_t{68}),
      int64_t{17},
      int64_t{17},
      int64_t{4},
      (off + int64_t{64})
    );
    const auto a_3 = xa_simd_zxormq(
      xa_simd_zshuf64(a_2, int64_t{18}, z, (z + int64_t{1}), int64_t{238}),
      int64_t{18},
      int64_t{18},
      int64_t{4},
      (off + int64_t{128})
    );
    const auto a_4 = xa_simd_zxormq(
      xa_simd_zshuf64(a_3, int64_t{19}, (z + int64_t{2}), (z + int64_t{3}), int64_t{238}),
      int64_t{19},
      int64_t{19},
      int64_t{4},
      (off + int64_t{192})
    );
    const auto a_5 = [&]() -> AlVal {
      if (al_truthy(xorp)) {
        return xa_simd_zxormq(
          xa_simd_zxormq(
            xa_simd_zxormq(
              xa_simd_zxormq(a_4, int64_t{16}, int64_t{16}, int64_t{7}, off),
              int64_t{17},
              int64_t{17},
              int64_t{7},
              (off + int64_t{64})
            ),
            int64_t{18},
            int64_t{18},
            int64_t{7},
            (off + int64_t{128})
          ),
          int64_t{19},
          int64_t{19},
          int64_t{7},
          (off + int64_t{192})
        );
      } else {
        return a_4;
      }
    }();
    const auto a_6 = xa_simd_zst(
      xa_simd_zst(
        xa_simd_zst(
          xa_simd_zst(a_5, int64_t{7}, off, int64_t{16}),
          int64_t{7},
          (off + int64_t{64}),
          int64_t{17}
        ),
        int64_t{7},
        (off + int64_t{128}),
        int64_t{18}
      ),
      int64_t{7},
      (off + int64_t{192}),
      int64_t{19}
    );
    return xa_simd_a2z_store(a_6, (k + int64_t{1}), xorp);
  }
}

/// Emit `rt_argon2_fill_block_avx512(rdi = dstp, rsi = prevp, rdx = refp, rcx = xorp) -> rax = 1/0`.
/// Keeps the entire 1024-byte Argon2 state resident in zmm0..zmm15 across both passes with zero stack spills.
// local
[[nodiscard]] AlVal xa_rt_argon2_avx512_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_argon2_fill_block_avx512"),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", ".La2z_zero"),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", ".La2z_zero"),
    sub_ri(int64_t{4}, int64_t{1032})
  );
  const auto a1 = xa_simd_a2z_load(a0, int64_t{0});
  const auto a2 = xa_simd_a2z_p2(
    xa_simd_a2z_p2(
      a1,
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{3},
      int64_t{4},
      int64_t{5},
      int64_t{6},
      int64_t{7}
    ),
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15}
  );
  const auto a3 = xa_simd_a2z_xpose(a2, int64_t{0});
  const auto a4 = xa_simd_a2z_p2(
    xa_simd_a2z_p2(
      a3,
      int64_t{0},
      int64_t{4},
      int64_t{8},
      int64_t{12},
      int64_t{1},
      int64_t{5},
      int64_t{9},
      int64_t{13}
    ),
    int64_t{2},
    int64_t{6},
    int64_t{10},
    int64_t{14},
    int64_t{3},
    int64_t{7},
    int64_t{11},
    int64_t{15}
  );
  const auto a5 = xa_asm(
    xa_simd_a2z_xpose(a4, int64_t{0}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", ".La2z_xor")
  );
  const auto a6 = xa_asm(
    xa_simd_a2z_store(a5, int64_t{0}, nullptr),
    jmp(".La2z_wipe"),
    label(".La2z_xor")
  );
  const auto a7 = xa_asm(xa_simd_a2z_store(a6, int64_t{0}, true), label(".La2z_wipe"));
  const auto a8 = xa_simd_zero_hi_zmms(
    xa_simd_vzeroall(
      xa_simd_wipe64(
        xa_simd_xxorq(a7, int64_t{0}, int64_t{0}, int64_t{0}),
        int64_t{0},
        int64_t{16}
      )
    ),
    int64_t{16},
    int64_t{19}
  );
  return xa_asm(
    a8,
    add_ri(int64_t{4}, int64_t{1032}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret(),
    label(".La2z_zero"),
    xor_rr(int64_t{0}, int64_t{0}),
    ret()
  );
}

/// Compact 3-byte VEX.128/256 helpers for the non-AVX-512 AVX2 Argon2 fallback leaf (zero EVEX bytes).
// local
[[nodiscard]] AlVal xa_simd_vxp(auto l, auto pp, auto mm, auto w, auto v, auto reg, auto rm) {
  return al_list(
    int64_t{196},
    (((reg < int64_t{8}) ? int64_t{128} : int64_t{0}) + int64_t{64} + ((rm < int64_t{8}) ? int64_t{32} : int64_t{0}) + mm),
    ((w * int64_t{128}) + ((int64_t{15} - v) * int64_t{8}) + (l * int64_t{4}) + pp)
  );
}

// local
[[nodiscard]] AlVal xa_simd_vx(auto acc, auto l, auto pp, auto mm, auto w, auto v, auto opc, auto reg, auto rm, auto imm) {
  return xa_simd_emit(
    acc,
    al_append(xa_simd_vxp(l, pp, mm, w, v, reg, rm), al_cons(opc, al_cons(xa_simd_modrm(reg, rm), al_if((imm < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(imm); }))))
  );
}

// local
[[nodiscard]] AlVal xa_simd_vxm(auto acc, auto l, auto pp, auto mm, auto w, auto v, auto opc, auto reg, auto base, auto disp, auto imm) {
  return xa_simd_emit(
    acc,
    al_append(xa_simd_vxp(l, pp, mm, w, v, reg, base), al_cons(opc, al_append(xa_simd_memop(reg, base, disp), al_if((imm < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(imm); }))))
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_ld(auto acc, auto y, auto base, auto disp) {
  return xa_simd_vxm(
    acc,
    int64_t{1},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{111},
    y,
    base,
    disp,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_st(auto acc, auto base, auto disp, auto y) {
  return xa_simd_vxm(
    acc,
    int64_t{1},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{127},
    y,
    base,
    disp,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_xor(auto acc, auto dst, auto a, auto b) {
  return xa_simd_vx(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{239},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_xorm(auto acc, auto dst, auto a, auto base, auto disp) {
  return xa_simd_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{239},
    dst,
    base,
    disp,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_mulq(auto acc, auto dst, auto a, auto b) {
  return xa_simd_vx(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{244},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_addq(auto acc, auto dst, auto a, auto b) {
  return xa_simd_vx(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    a,
    int64_t{212},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_shufd(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_vx(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{112},
    dst,
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_shufb(auto acc, auto dst, auto a, auto b) {
  return xa_simd_vx(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    a,
    int64_t{0},
    dst,
    b,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_srlq(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_vx(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    dst,
    int64_t{115},
    int64_t{2},
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_permq(auto acc, auto dst, auto src, auto imm) {
  return xa_simd_vx(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{3},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    dst,
    src,
    imm
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_xld(auto acc, auto x, auto base, auto disp) {
  return xa_simd_vxm(
    acc,
    int64_t{0},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{111},
    x,
    base,
    disp,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_xst(auto acc, auto base, auto disp, auto x) {
  return xa_simd_vxm(
    acc,
    int64_t{0},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{127},
    x,
    base,
    disp,
    int64_t{-1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_ins128m(auto acc, auto dst, auto a, auto base, auto disp) {
  return xa_simd_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    a,
    int64_t{56},
    dst,
    base,
    disp,
    int64_t{1}
  );
}

// local
[[nodiscard]] AlVal xa_simd_vy_ext128m(auto acc, auto base, auto disp, auto src) {
  return xa_simd_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    int64_t{0},
    int64_t{57},
    src,
    base,
    disp,
    int64_t{1}
  );
}

/// Interleaved 2-row/2-col AVX2 GB over (a0..d0) and (a1..d1), temps ymm8/ymm9, masks ymm14 (ROR24) & ymm15 (ROR16).
// local
[[nodiscard]] AlVal xa_simd_a2y_add2(auto acc, auto a0, auto b0, auto a1, auto b1) {
  const auto a = xa_simd_vy_mulq(xa_simd_vy_mulq(acc, int64_t{8}, a0, b0), int64_t{9}, a1, b1);
  const auto a_2 = xa_simd_vy_addq(xa_simd_vy_addq(a, a0, a0, b0), a1, a1, b1);
  const auto a_3 = xa_simd_vy_addq(
    xa_simd_vy_addq(a_2, int64_t{8}, int64_t{8}, int64_t{8}),
    int64_t{9},
    int64_t{9},
    int64_t{9}
  );
  return xa_simd_vy_addq(xa_simd_vy_addq(a_3, a0, a0, int64_t{8}), a1, a1, int64_t{9});
}

// local
[[nodiscard]] AlVal xa_simd_a2y_gb2(auto acc, auto a0, auto b0, auto c0, auto d0, auto a1, auto b1, auto c1, auto d1) {
  const auto a = xa_simd_vy_xor(
    xa_simd_vy_xor(xa_simd_a2y_add2(acc, a0, b0, a1, b1), d0, d0, a0),
    d1,
    d1,
    a1
  );
  const auto a_2 = xa_simd_vy_shufd(xa_simd_vy_shufd(a, d0, d0, int64_t{177}), d1, d1, int64_t{177});
  const auto a_3 = xa_simd_vy_xor(
    xa_simd_vy_xor(xa_simd_a2y_add2(a_2, c0, d0, c1, d1), b0, b0, c0),
    b1,
    b1,
    c1
  );
  const auto a_4 = xa_simd_vy_shufb(xa_simd_vy_shufb(a_3, b0, b0, int64_t{14}), b1, b1, int64_t{14});
  const auto a_5 = xa_simd_vy_xor(
    xa_simd_vy_xor(xa_simd_a2y_add2(a_4, a0, b0, a1, b1), d0, d0, a0),
    d1,
    d1,
    a1
  );
  const auto a_6 = xa_simd_vy_shufb(xa_simd_vy_shufb(a_5, d0, d0, int64_t{15}), d1, d1, int64_t{15});
  const auto a_7 = xa_simd_vy_xor(
    xa_simd_vy_xor(xa_simd_a2y_add2(a_6, c0, d0, c1, d1), b0, b0, c0),
    b1,
    b1,
    c1
  );
  const auto a_8 = xa_simd_vy_srlq(
    xa_simd_vy_srlq(a_7, int64_t{8}, b0, int64_t{63}),
    int64_t{9},
    b1,
    int64_t{63}
  );
  const auto a_9 = xa_simd_vy_addq(xa_simd_vy_addq(a_8, b0, b0, b0), b1, b1, b1);
  return xa_simd_vy_xor(xa_simd_vy_xor(a_9, b0, b0, int64_t{8}), b1, b1, int64_t{9});
}

// local
[[nodiscard]] AlVal xa_simd_a2y_p2(auto acc) {
  const auto a = xa_simd_a2y_gb2(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{3},
    int64_t{4},
    int64_t{5},
    int64_t{6},
    int64_t{7}
  );
  const auto a_2 = xa_simd_vy_permq(
    xa_simd_vy_permq(a, int64_t{1}, int64_t{1}, int64_t{57}),
    int64_t{5},
    int64_t{5},
    int64_t{57}
  );
  const auto a_3 = xa_simd_vy_permq(
    xa_simd_vy_permq(a_2, int64_t{2}, int64_t{2}, int64_t{78}),
    int64_t{6},
    int64_t{6},
    int64_t{78}
  );
  const auto a_4 = xa_simd_vy_permq(
    xa_simd_vy_permq(a_3, int64_t{3}, int64_t{3}, int64_t{147}),
    int64_t{7},
    int64_t{7},
    int64_t{147}
  );
  const auto a_5 = xa_simd_a2y_gb2(
    a_4,
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{3},
    int64_t{4},
    int64_t{5},
    int64_t{6},
    int64_t{7}
  );
  const auto a_6 = xa_simd_vy_permq(
    xa_simd_vy_permq(a_5, int64_t{1}, int64_t{1}, int64_t{147}),
    int64_t{5},
    int64_t{5},
    int64_t{147}
  );
  const auto a_7 = xa_simd_vy_permq(
    xa_simd_vy_permq(a_6, int64_t{2}, int64_t{2}, int64_t{78}),
    int64_t{6},
    int64_t{6},
    int64_t{78}
  );
  return xa_simd_vy_permq(
    xa_simd_vy_permq(a_7, int64_t{3}, int64_t{3}, int64_t{57}),
    int64_t{7},
    int64_t{7},
    int64_t{57}
  );
}

/// Constant-rsp unrolled helpers for rt_argon2_fill_block_avx2 (statically verified by alien-ir-verify --ct-leaf).
// local
[[nodiscard]] AlVal xa_simd_a2y_load_lp(auto acc, auto k) {
  if (k == int64_t{8}) {
    return acc;
  } else {
    const auto off = (k * int64_t{128});
    const auto a = xa_simd_vy_xorm(
      xa_simd_vy_ld(acc, int64_t{0}, int64_t{6}, off),
      int64_t{0},
      int64_t{0},
      int64_t{2},
      off
    );
    const auto a_2 = xa_simd_vy_xorm(
      xa_simd_vy_ld(a, int64_t{1}, int64_t{6}, (off + int64_t{32})),
      int64_t{1},
      int64_t{1},
      int64_t{2},
      (off + int64_t{32})
    );
    const auto a_3 = xa_simd_vy_xorm(
      xa_simd_vy_ld(a_2, int64_t{2}, int64_t{6}, (off + int64_t{64})),
      int64_t{2},
      int64_t{2},
      int64_t{2},
      (off + int64_t{64})
    );
    const auto a_4 = xa_simd_vy_xorm(
      xa_simd_vy_ld(a_3, int64_t{3}, int64_t{6}, (off + int64_t{96})),
      int64_t{3},
      int64_t{3},
      int64_t{2},
      (off + int64_t{96})
    );
    const auto a_5 = xa_simd_vy_st(
      xa_simd_vy_st(
        xa_simd_vy_st(
          xa_simd_vy_st(a_4, int64_t{4}, off, int64_t{0}),
          int64_t{4},
          (off + int64_t{32}),
          int64_t{1}
        ),
        int64_t{4},
        (off + int64_t{64}),
        int64_t{2}
      ),
      int64_t{4},
      (off + int64_t{96}),
      int64_t{3}
    );
    const auto a_6 = xa_simd_vy_st(
      xa_simd_vy_st(
        xa_simd_vy_st(
          xa_simd_vy_st(a_5, int64_t{4}, (off + int64_t{1024}), int64_t{0}),
          int64_t{4},
          (off + int64_t{1056}),
          int64_t{1}
        ),
        int64_t{4},
        (off + int64_t{1088}),
        int64_t{2}
      ),
      int64_t{4},
      (off + int64_t{1120}),
      int64_t{3}
    );
    return xa_simd_a2y_load_lp(a_6, (k + int64_t{1}));
  }
}

// local
[[nodiscard]] AlVal xa_simd_a2y_rows_lp(auto acc, auto k) {
  if (k == int64_t{4}) {
    return acc;
  } else {
    const auto b = (int64_t{1024} + (k * int64_t{256}));
    const auto a = xa_simd_a2y_p2(
      xa_simd_vy_ld(
        xa_simd_vy_ld(
          xa_simd_vy_ld(
            xa_simd_vy_ld(
              xa_simd_vy_ld(
                xa_simd_vy_ld(
                  xa_simd_vy_ld(
                    xa_simd_vy_ld(acc, int64_t{0}, int64_t{4}, b),
                    int64_t{1},
                    int64_t{4},
                    (b + int64_t{32})
                  ),
                  int64_t{2},
                  int64_t{4},
                  (b + int64_t{64})
                ),
                int64_t{3},
                int64_t{4},
                (b + int64_t{96})
              ),
              int64_t{4},
              int64_t{4},
              (b + int64_t{128})
            ),
            int64_t{5},
            int64_t{4},
            (b + int64_t{160})
          ),
          int64_t{6},
          int64_t{4},
          (b + int64_t{192})
        ),
        int64_t{7},
        int64_t{4},
        (b + int64_t{224})
      )
    );
    const auto a_2 = xa_simd_vy_st(
      xa_simd_vy_st(
        xa_simd_vy_st(
          xa_simd_vy_st(
            xa_simd_vy_st(
              xa_simd_vy_st(
                xa_simd_vy_st(
                  xa_simd_vy_st(a, int64_t{4}, b, int64_t{0}),
                  int64_t{4},
                  (b + int64_t{32}),
                  int64_t{1}
                ),
                int64_t{4},
                (b + int64_t{64}),
                int64_t{2}
              ),
              int64_t{4},
              (b + int64_t{96}),
              int64_t{3}
            ),
            int64_t{4},
            (b + int64_t{128}),
            int64_t{4}
          ),
          int64_t{4},
          (b + int64_t{160}),
          int64_t{5}
        ),
        int64_t{4},
        (b + int64_t{192}),
        int64_t{6}
      ),
      int64_t{4},
      (b + int64_t{224}),
      int64_t{7}
    );
    return xa_simd_a2y_rows_lp(a_2, (k + int64_t{1}));
  }
}

// local
[[nodiscard]] AlVal xa_simd_a2y_cols_lp(auto acc, auto k) {
  if (k == int64_t{4}) {
    return acc;
  } else {
    const auto b = (int64_t{1024} + (k * int64_t{32}));
    const auto a = xa_simd_a2y_p2(
      xa_simd_vy_ins128m(
        xa_simd_vy_xld(
          xa_simd_vy_ins128m(
            xa_simd_vy_xld(
              xa_simd_vy_ins128m(
                xa_simd_vy_xld(
                  xa_simd_vy_ins128m(
                    xa_simd_vy_xld(
                      xa_simd_vy_ins128m(
                        xa_simd_vy_xld(
                          xa_simd_vy_ins128m(
                            xa_simd_vy_xld(
                              xa_simd_vy_ins128m(
                                xa_simd_vy_xld(
                                  xa_simd_vy_ins128m(
                                    xa_simd_vy_xld(acc, int64_t{0}, int64_t{4}, b),
                                    int64_t{0},
                                    int64_t{0},
                                    int64_t{4},
                                    (b + int64_t{128})
                                  ),
                                  int64_t{1},
                                  int64_t{4},
                                  (b + int64_t{256})
                                ),
                                int64_t{1},
                                int64_t{1},
                                int64_t{4},
                                (b + int64_t{384})
                              ),
                              int64_t{2},
                              int64_t{4},
                              (b + int64_t{512})
                            ),
                            int64_t{2},
                            int64_t{2},
                            int64_t{4},
                            (b + int64_t{640})
                          ),
                          int64_t{3},
                          int64_t{4},
                          (b + int64_t{768})
                        ),
                        int64_t{3},
                        int64_t{3},
                        int64_t{4},
                        (b + int64_t{896})
                      ),
                      int64_t{4},
                      int64_t{4},
                      (b + int64_t{16})
                    ),
                    int64_t{4},
                    int64_t{4},
                    int64_t{4},
                    (b + int64_t{144})
                  ),
                  int64_t{5},
                  int64_t{4},
                  (b + int64_t{272})
                ),
                int64_t{5},
                int64_t{5},
                int64_t{4},
                (b + int64_t{400})
              ),
              int64_t{6},
              int64_t{4},
              (b + int64_t{528})
            ),
            int64_t{6},
            int64_t{6},
            int64_t{4},
            (b + int64_t{656})
          ),
          int64_t{7},
          int64_t{4},
          (b + int64_t{784})
        ),
        int64_t{7},
        int64_t{7},
        int64_t{4},
        (b + int64_t{912})
      )
    );
    const auto a_2 = xa_simd_vy_ext128m(
      xa_simd_vy_xst(
        xa_simd_vy_ext128m(
          xa_simd_vy_xst(
            xa_simd_vy_ext128m(
              xa_simd_vy_xst(
                xa_simd_vy_ext128m(
                  xa_simd_vy_xst(
                    xa_simd_vy_ext128m(
                      xa_simd_vy_xst(
                        xa_simd_vy_ext128m(
                          xa_simd_vy_xst(
                            xa_simd_vy_ext128m(
                              xa_simd_vy_xst(
                                xa_simd_vy_ext128m(
                                  xa_simd_vy_xst(a, int64_t{4}, b, int64_t{0}),
                                  int64_t{4},
                                  (b + int64_t{128}),
                                  int64_t{0}
                                ),
                                int64_t{4},
                                (b + int64_t{256}),
                                int64_t{1}
                              ),
                              int64_t{4},
                              (b + int64_t{384}),
                              int64_t{1}
                            ),
                            int64_t{4},
                            (b + int64_t{512}),
                            int64_t{2}
                          ),
                          int64_t{4},
                          (b + int64_t{640}),
                          int64_t{2}
                        ),
                        int64_t{4},
                        (b + int64_t{768}),
                        int64_t{3}
                      ),
                      int64_t{4},
                      (b + int64_t{896}),
                      int64_t{3}
                    ),
                    int64_t{4},
                    (b + int64_t{16}),
                    int64_t{4}
                  ),
                  int64_t{4},
                  (b + int64_t{144}),
                  int64_t{4}
                ),
                int64_t{4},
                (b + int64_t{272}),
                int64_t{5}
              ),
              int64_t{4},
              (b + int64_t{400}),
              int64_t{5}
            ),
            int64_t{4},
            (b + int64_t{528}),
            int64_t{6}
          ),
          int64_t{4},
          (b + int64_t{656}),
          int64_t{6}
        ),
        int64_t{4},
        (b + int64_t{784}),
        int64_t{7}
      ),
      int64_t{4},
      (b + int64_t{912}),
      int64_t{7}
    );
    return xa_simd_a2y_cols_lp(a_2, (k + int64_t{1}));
  }
}

// local
[[nodiscard]] AlVal xa_simd_a2y_store_lp(auto acc, auto k, auto xorp) {
  if (k == int64_t{8}) {
    return acc;
  } else {
    const auto off = (k * int64_t{128});
    const auto a = xa_simd_vy_xorm(
      xa_simd_vy_ld(acc, int64_t{0}, int64_t{4}, off),
      int64_t{0},
      int64_t{0},
      int64_t{4},
      (off + int64_t{1024})
    );
    const auto a_2 = xa_simd_vy_xorm(
      xa_simd_vy_ld(a, int64_t{1}, int64_t{4}, (off + int64_t{32})),
      int64_t{1},
      int64_t{1},
      int64_t{4},
      (off + int64_t{1056})
    );
    const auto a_3 = xa_simd_vy_xorm(
      xa_simd_vy_ld(a_2, int64_t{2}, int64_t{4}, (off + int64_t{64})),
      int64_t{2},
      int64_t{2},
      int64_t{4},
      (off + int64_t{1088})
    );
    const auto a_4 = xa_simd_vy_xorm(
      xa_simd_vy_ld(a_3, int64_t{3}, int64_t{4}, (off + int64_t{96})),
      int64_t{3},
      int64_t{3},
      int64_t{4},
      (off + int64_t{1120})
    );
    const auto a_5 = [&]() -> AlVal {
      if (al_truthy(xorp)) {
        return xa_simd_vy_xorm(
          xa_simd_vy_xorm(
            xa_simd_vy_xorm(
              xa_simd_vy_xorm(a_4, int64_t{0}, int64_t{0}, int64_t{7}, off),
              int64_t{1},
              int64_t{1},
              int64_t{7},
              (off + int64_t{32})
            ),
            int64_t{2},
            int64_t{2},
            int64_t{7},
            (off + int64_t{64})
          ),
          int64_t{3},
          int64_t{3},
          int64_t{7},
          (off + int64_t{96})
        );
      } else {
        return a_4;
      }
    }();
    const auto a_6 = xa_simd_vy_st(
      xa_simd_vy_st(
        xa_simd_vy_st(
          xa_simd_vy_st(a_5, int64_t{7}, off, int64_t{0}),
          int64_t{7},
          (off + int64_t{32}),
          int64_t{1}
        ),
        int64_t{7},
        (off + int64_t{64}),
        int64_t{2}
      ),
      int64_t{7},
      (off + int64_t{96}),
      int64_t{3}
    );
    return xa_simd_a2y_store_lp(a_6, (k + int64_t{1}), xorp);
  }
}

// local
[[nodiscard]] AlVal xa_simd_vy_wipe(auto acc, auto off, auto n) {
  if (n == int64_t{0}) {
    return acc;
  } else {
    return xa_simd_vy_wipe(
      xa_simd_vy_st(acc, int64_t{4}, off, int64_t{0}),
      (off + int64_t{32}),
      (n - int64_t{1})
    );
  }
}

/// Emit `rt_argon2_fill_block_avx2(rdi = dstp, rsi = prevp, rdx = refp, rcx = xorp) -> rax = 1/0`.
/// Frame 2120 B: [0..1023] R, [1024..2047] Z, [2048..2079] ROR24 mask, [2080..2111] ROR16 mask (wiped on exit).
// local
[[nodiscard]] AlVal xa_rt_argon2_avx2_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_argon2_fill_block_avx2"),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", ".La2y_zero"),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", ".La2y_zero"),
    sub_ri(int64_t{4}, int64_t{2120})
  );
  const auto a1 = xa_simd_vy_ld(
    xa_simd_vy_ld(
      xa_simd_store_u32s(
        xa_simd_store_u32s(
          a0,
          int64_t{0},
          int64_t{2048},
          sexp(
            int64_t{100992003},
            int64_t{33619975},
            int64_t{235736075},
            int64_t{168364047},
            int64_t{100992003},
            int64_t{33619975},
            int64_t{235736075},
            int64_t{168364047}
          )
        ),
        int64_t{0},
        int64_t{2080},
        sexp(
          int64_t{84148994},
          int64_t{16779014},
          int64_t{218893066},
          int64_t{151523086},
          int64_t{84148994},
          int64_t{16779014},
          int64_t{218893066},
          int64_t{151523086}
        )
      ),
      int64_t{14},
      int64_t{4},
      int64_t{2048}
    ),
    int64_t{15},
    int64_t{4},
    int64_t{2080}
  );
  const auto a2 = xa_simd_a2y_cols_lp(
    xa_simd_a2y_rows_lp(xa_simd_a2y_load_lp(a1, int64_t{0}), int64_t{0}),
    int64_t{0}
  );
  const auto a3 = xa_asm(a2, cmp_ri(int64_t{1}, int64_t{0}), jcc("ne", ".La2y_stx"));
  const auto a4 = xa_asm(
    xa_simd_a2y_store_lp(a3, int64_t{0}, nullptr),
    jmp(".La2y_wipe"),
    label(".La2y_stx")
  );
  const auto a5 = xa_asm(
    xa_simd_a2y_store_lp(a4, int64_t{0}, true),
    label(".La2y_wipe"),
    vpxor_yyy(int64_t{0}, int64_t{0}, int64_t{0})
  );
  return xa_asm(
    xa_simd_vzeroall(xa_simd_vy_wipe(a5, int64_t{0}, int64_t{66})),
    add_ri(int64_t{4}, int64_t{2120}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret(),
    label(".La2y_zero"),
    xor_rr(int64_t{0}, int64_t{0}),
    ret()
  );
}

/// Emit one two-slot entry's compare, masked loads and optional merge into the accumulators.
// local
[[nodiscard]] AlVal xa_ecc_lkp_e2(auto acc, auto idx, auto m, auto tmp, auto a0, auto a1, auto off, auto init) {
  const auto l0 = xa_aead_vxm(
    xa_aead_vx(
      acc,
      int64_t{1},
      int64_t{1},
      int64_t{1},
      idx,
      int64_t{118},
      m,
      int64_t{7},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{1},
    m,
    int64_t{219},
    al_if(al_truthy(init), [&]() { return a0; }, [&]() { return tmp; }),
    int64_t{6},
    off,
    int64_t{-1}
  );
  const auto l1 = xa_aead_vxm(
    al_if(al_truthy(init), [&]() { return l0; }, [&]() { return xa_aead_vpor(l0, a0, a0, tmp); }),
    int64_t{1},
    int64_t{1},
    int64_t{1},
    m,
    int64_t{219},
    al_if(al_truthy(init), [&]() { return a1; }, [&]() { return tmp; }),
    int64_t{6},
    (off + int64_t{32}),
    int64_t{-1}
  );
  if (al_truthy(init)) {
    return l1;
  } else {
    return xa_aead_vpor(l1, a1, a1, tmp);
  }
}

/// Unroll the full eight-entry scan with independent even and odd accumulators, then merge and store.
// local
[[nodiscard]] AlVal xa_ecc_lkp_c2e8(auto acc, auto j) {
  if (j == int64_t{4}) {
    return xa_aead_yst(
      xa_aead_yst(
        xa_aead_vpor(
          xa_aead_vpor(acc, int64_t{0}, int64_t{0}, int64_t{10}),
          int64_t{1},
          int64_t{1},
          int64_t{11}
        ),
        int64_t{7},
        int64_t{0},
        int64_t{0}
      ),
      int64_t{7},
      int64_t{32},
      int64_t{1}
    );
  } else {
    const auto a0 = [&]() -> AlVal {
      if (j == int64_t{0}) {
        return acc;
      } else {
        return xa_aead_vx(
          xa_aead_vx(
            acc,
            int64_t{1},
            int64_t{1},
            int64_t{1},
            int64_t{8},
            int64_t{254},
            int64_t{8},
            int64_t{6},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{1},
          int64_t{1},
          int64_t{9},
          int64_t{254},
          int64_t{9},
          int64_t{6},
          int64_t{-1}
        );
      }
    }();
    return xa_ecc_lkp_c2e8(
      xa_ecc_lkp_e2(
        xa_ecc_lkp_e2(
          a0,
          int64_t{8},
          int64_t{3},
          int64_t{5},
          int64_t{0},
          int64_t{1},
          (j * int64_t{128}),
          (j == int64_t{0})
        ),
        int64_t{9},
        int64_t{4},
        int64_t{2},
        int64_t{10},
        int64_t{11},
        ((j * int64_t{128}) + int64_t{64}),
        (j == int64_t{0})
      ),
      (j + int64_t{1})
    );
  }
}

/// Expand AES-128 round keys 1..10 from xmm0 into `[rsp + 16..175]`.
// local
[[nodiscard]] AlVal xa_simd_aes128_exp_lp(auto acc, auto rcons, auto off) {
  if (al_is_null(rcons)) {
    return acc;
  } else {
    return xa_simd_aes128_exp_lp(
      xa_simd_rk_step(acc, int64_t{0}, int64_t{0}, al_head(rcons), int64_t{255}, off),
      al_tail(rcons),
      (off + int64_t{16})
    );
  }
}

/// Expand 16-byte AES-128 key at `[base + disp]` into `[rsp + 0..175]`.
// local
[[nodiscard]] AlVal xa_simd_aes128_expand(auto acc, auto base, auto disp) {
  return xa_simd_aes128_exp_lp(
    xa_asm(
      acc,
      movdqu_xm(int64_t{0}, base, disp),
      movdqu_mx(int64_t{4}, int64_t{0}, int64_t{0})
    ),
    sexp(
      int64_t{1},
      int64_t{2},
      int64_t{4},
      int64_t{8},
      int64_t{16},
      int64_t{32},
      int64_t{64},
      int64_t{128},
      int64_t{27},
      int64_t{54}
    ),
    int64_t{16}
  );
}

/// Apply `nr` AES encryption rounds to `blk` with round keys at `[rsp + 0..16*nr]`.
// local
[[nodiscard]] AlVal xa_simd_enc1_nr_lp(auto acc, auto blk, auto off, auto last) {
  if (off == last) {
    return xa_simd_aesenclast(
      xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, last)),
      blk,
      int64_t{15}
    );
  } else {
    return xa_simd_enc1_nr_lp(
      xa_simd_aesenc(xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, off)), blk, int64_t{15}),
      blk,
      (off + int64_t{16}),
      last
    );
  }
}

/// Encrypt 1 block in `blk` with `nr` rounds (10 or 14) using round keys at `[rsp + 0..]`.
// local
[[nodiscard]] AlVal xa_simd_enc1_nr(auto acc, auto blk, auto nr) {
  return xa_simd_enc1_nr_lp(
    xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, int64_t{0}), pxor_xx(blk, int64_t{15})),
    blk,
    int64_t{16},
    (nr * int64_t{16})
  );
}

/// Apply `nr` AES decryption rounds to `blk` using forward round keys at `[rsp + 0..16*nr]` via on-the-fly `aesimc`.
// local
[[nodiscard]] AlVal xa_simd_dec1_nr_lp(auto acc, auto blk, auto off) {
  if (off == int64_t{0}) {
    return xa_simd_aesdeclast(
      xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, int64_t{0})),
      blk,
      int64_t{15}
    );
  } else {
    return xa_simd_dec1_nr_lp(
      xa_simd_aesdec(
        xa_simd_aesimc(
          xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, off)),
          int64_t{15},
          int64_t{15}
        ),
        blk,
        int64_t{15}
      ),
      blk,
      (off - int64_t{16})
    );
  }
}

/// Decrypt 1 block in `blk` with `nr` rounds (10 or 14) using forward round keys at `[rsp + 0..]`.
// local
[[nodiscard]] AlVal xa_simd_dec1_nr(auto acc, auto blk, auto nr) {
  const auto top = (nr * int64_t{16});
  return xa_simd_dec1_nr_lp(
    xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, top), pxor_xx(blk, int64_t{15})),
    blk,
    (top - int64_t{16})
  );
}

/// Apply `nr` AES encryption rounds to 4 blocks in `xmm0..xmm3` with round keys at `[rsp + 0..16*nr]`.
// local
[[nodiscard]] AlVal xa_simd_enc4_nr_lp(auto acc, auto off, auto last) {
  if (off == last) {
    const auto a0 = xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, last));
    const auto a1 = xa_simd_aesenclast(
      xa_simd_aesenclast(a0, int64_t{0}, int64_t{15}),
      int64_t{1},
      int64_t{15}
    );
    return xa_simd_aesenclast(
      xa_simd_aesenclast(a1, int64_t{2}, int64_t{15}),
      int64_t{3},
      int64_t{15}
    );
  } else {
    const auto a0 = xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, off));
    const auto a1 = xa_simd_aesenc(xa_simd_aesenc(a0, int64_t{0}, int64_t{15}), int64_t{1}, int64_t{15});
    return xa_simd_enc4_nr_lp(
      xa_simd_aesenc(xa_simd_aesenc(a1, int64_t{2}, int64_t{15}), int64_t{3}, int64_t{15}),
      (off + int64_t{16}),
      last
    );
  }
}

/// Encrypt 4 blocks in `xmm0..xmm3` with `nr` rounds using round keys at `[rsp + 0..]`.
// local
[[nodiscard]] AlVal xa_simd_enc4_nr(auto acc, auto nr) {
  return xa_simd_enc4_nr_lp(
    xa_asm(
      acc,
      movdqu_xm(int64_t{15}, int64_t{4}, int64_t{0}),
      pxor_xx(int64_t{0}, int64_t{15}),
      pxor_xx(int64_t{1}, int64_t{15}),
      pxor_xx(int64_t{2}, int64_t{15}),
      pxor_xx(int64_t{3}, int64_t{15})
    ),
    int64_t{16},
    (nr * int64_t{16})
  );
}

/// Emit `rt_aead_aes_ecb_hw(rdi = ctx {key, in, out, nr, is_dec}) -> 0` (AES-128/256 ECB enc/dec, full wipe).
// local
[[nodiscard]] AlVal xa_rt_aead_aes_ecb_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_aead_aes_ecb_hw"),
    sub_ri(int64_t{4}, int64_t{248}),
    mov_rr(int64_t{8}, int64_t{7}),
    mov_rm(int64_t{6}, int64_t{8}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{24}),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{32}),
    cmp_ri(int64_t{0}, int64_t{14}),
    jcc("e", ".Laecb_256")
  );
  const auto a1 = xa_asm(
    xa_simd_aes128_expand(a0, int64_t{6}, int64_t{0}),
    mov_rm(int64_t{2}, int64_t{8}, int64_t{8}),
    movdqu_xm(int64_t{3}, int64_t{2}, int64_t{0}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", ".Laecb_128d")
  );
  const auto a2 = xa_asm(
    xa_simd_enc1_nr(a1, int64_t{3}, int64_t{10}),
    jmp(".Laecb_st"),
    label(".Laecb_128d")
  );
  const auto a3 = xa_asm(
    xa_simd_dec1_nr(a2, int64_t{3}, int64_t{10}),
    jmp(".Laecb_st"),
    label(".Laecb_256")
  );
  const auto a4 = xa_asm(
    xa_simd_aes256_expand(a3, int64_t{6}, int64_t{0}),
    mov_rm(int64_t{2}, int64_t{8}, int64_t{8}),
    movdqu_xm(int64_t{3}, int64_t{2}, int64_t{0}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", ".Laecb_256d")
  );
  const auto a5 = xa_asm(
    xa_simd_enc1_nr(a4, int64_t{3}, int64_t{14}),
    jmp(".Laecb_st"),
    label(".Laecb_256d")
  );
  const auto a6 = xa_asm(
    xa_simd_dec1_nr(a5, int64_t{3}, int64_t{14}),
    label(".Laecb_st"),
    mov_rm(int64_t{2}, int64_t{8}, int64_t{16}),
    movdqu_mx(int64_t{2}, int64_t{0}, int64_t{3}),
    pxor_xx(int64_t{1}, int64_t{1})
  );
  return xa_asm(
    xa_simd_zero_xmms(xa_simd_wipe16(a6, int64_t{0}, int64_t{15}), int64_t{0}),
    add_ri(int64_t{4}, int64_t{248}),
    xor_rr(int64_t{0}, int64_t{0}),
    ret()
  );
}

/// Emit `rt_aead_aes128_cbcmac_hw(rdi = ctx {key, iv, in, nblocks, out}) -> 0` (1 key expansion, full wipe).
// local
[[nodiscard]] AlVal xa_rt_aead_aes128_cbcmac_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_aead_aes128_cbcmac_hw"),
    sub_ri(int64_t{4}, int64_t{184}),
    mov_rr(int64_t{8}, int64_t{7}),
    mov_rm(int64_t{6}, int64_t{8}, int64_t{0})
  );
  const auto a1 = xa_asm(
    xa_simd_aes128_expand(a0, int64_t{6}, int64_t{0}),
    mov_rm(int64_t{2}, int64_t{8}, int64_t{8}),
    movdqu_xm(int64_t{3}, int64_t{2}, int64_t{0}),
    mov_rm(int64_t{6}, int64_t{8}, int64_t{16}),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{24}),
    label(".Lacm_lp"),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", ".Lacm_dn"),
    movdqu_xm(int64_t{4}, int64_t{6}, int64_t{0}),
    pxor_xx(int64_t{3}, int64_t{4})
  );
  const auto a2 = xa_asm(
    xa_simd_enc1_nr(a1, int64_t{3}, int64_t{10}),
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{1}),
    jmp(".Lacm_lp"),
    label(".Lacm_dn"),
    mov_rm(int64_t{2}, int64_t{8}, int64_t{32}),
    movdqu_mx(int64_t{2}, int64_t{0}, int64_t{3}),
    pxor_xx(int64_t{1}, int64_t{1})
  );
  return xa_asm(
    xa_simd_zero_xmms(xa_simd_wipe16(a2, int64_t{0}, int64_t{11}), int64_t{0}),
    add_ri(int64_t{4}, int64_t{184}),
    xor_rr(int64_t{0}, int64_t{0}),
    ret()
  );
}

/// Emit `rt_aead_aes128_ctr_hw(rdi = ctx {key, iv, in, in_len, out}) -> 0` (4-block pipelined CTR32BE, full wipe).
// local
[[nodiscard]] AlVal xa_rt_aead_aes128_ctr_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_aead_aes128_ctr_hw"),
    sub_ri(int64_t{4}, int64_t{248}),
    mov_rr(int64_t{8}, int64_t{7}),
    mov_rm(int64_t{6}, int64_t{8}, int64_t{0})
  );
  const auto a1 = xa_simd_store_u32s(
    xa_simd_store_u32s(
      xa_simd_aes128_expand(a0, int64_t{6}, int64_t{0}),
      int64_t{0},
      int64_t{192},
      sexp(int64_t{202182159}, int64_t{134810123}, int64_t{67438087}, int64_t{66051})
    ),
    int64_t{0},
    int64_t{208},
    sexp(int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0})
  );
  const auto a2 = xa_asm(
    a1,
    movdqu_xm(int64_t{6}, int64_t{4}, int64_t{192}),
    movdqu_xm(int64_t{7}, int64_t{4}, int64_t{208}),
    mov_rm(int64_t{2}, int64_t{8}, int64_t{8}),
    movdqu_xm(int64_t{11}, int64_t{2}, int64_t{0}),
    pshufb_xx(int64_t{11}, int64_t{6}),
    mov_rm(int64_t{6}, int64_t{8}, int64_t{16}),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{24}),
    mov_rm(int64_t{2}, int64_t{8}, int64_t{32}),
    label(".Lactr_b4"),
    cmp_ri(int64_t{1}, int64_t{64}),
    jcc("b", ".Lactr_b1"),
    movdqa_xx(int64_t{0}, int64_t{11}),
    movdqa_xx(int64_t{1}, int64_t{11})
  );
  const auto a3 = xa_simd_paddd(a2, int64_t{1}, int64_t{7});
  const auto a4 = xa_simd_paddd(xa_asm(a3, movdqa_xx(int64_t{2}, int64_t{1})), int64_t{2}, int64_t{7});
  const auto a5 = xa_simd_paddd(xa_asm(a4, movdqa_xx(int64_t{3}, int64_t{2})), int64_t{3}, int64_t{7});
  const auto a6 = xa_simd_paddd(xa_asm(a5, movdqa_xx(int64_t{11}, int64_t{3})), int64_t{11}, int64_t{7});
  const auto a7 = xa_asm(
    xa_simd_enc4_nr(
      xa_asm(
        a6,
        pshufb_xx(int64_t{0}, int64_t{6}),
        pshufb_xx(int64_t{1}, int64_t{6}),
        pshufb_xx(int64_t{2}, int64_t{6}),
        pshufb_xx(int64_t{3}, int64_t{6})
      ),
      int64_t{10}
    ),
    movdqu_xm(int64_t{4}, int64_t{6}, int64_t{0}),
    movdqu_xm(int64_t{5}, int64_t{6}, int64_t{16}),
    movdqu_xm(int64_t{12}, int64_t{6}, int64_t{32}),
    movdqu_xm(int64_t{13}, int64_t{6}, int64_t{48}),
    pxor_xx(int64_t{0}, int64_t{4}),
    pxor_xx(int64_t{1}, int64_t{5}),
    pxor_xx(int64_t{2}, int64_t{12}),
    pxor_xx(int64_t{3}, int64_t{13}),
    movdqu_mx(int64_t{2}, int64_t{0}, int64_t{0}),
    movdqu_mx(int64_t{2}, int64_t{16}, int64_t{1}),
    movdqu_mx(int64_t{2}, int64_t{32}, int64_t{2}),
    movdqu_mx(int64_t{2}, int64_t{48}, int64_t{3}),
    add_ri(int64_t{6}, int64_t{64}),
    add_ri(int64_t{2}, int64_t{64}),
    sub_ri(int64_t{1}, int64_t{64}),
    jmp(".Lactr_b4"),
    label(".Lactr_b1"),
    cmp_ri(int64_t{1}, int64_t{16}),
    jcc("b", ".Lactr_rem"),
    movdqa_xx(int64_t{0}, int64_t{11})
  );
  const auto a8 = xa_asm(
    xa_simd_enc1_nr(
      xa_asm(xa_simd_paddd(a7, int64_t{11}, int64_t{7}), pshufb_xx(int64_t{0}, int64_t{6})),
      int64_t{0},
      int64_t{10}
    ),
    movdqu_xm(int64_t{4}, int64_t{6}, int64_t{0}),
    pxor_xx(int64_t{0}, int64_t{4}),
    movdqu_mx(int64_t{2}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{2}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{16}),
    jmp(".Lactr_b1"),
    label(".Lactr_rem"),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", ".Lactr_dn"),
    movdqa_xx(int64_t{0}, int64_t{11}),
    pshufb_xx(int64_t{0}, int64_t{6})
  );
  const auto a9 = xa_asm(
    xa_simd_enc1_nr(a8, int64_t{0}, int64_t{10}),
    movdqu_mx(int64_t{4}, int64_t{176}, int64_t{0}),
    xor_rr(int64_t{10}, int64_t{10}),
    label(".Lactr_rlp"),
    movzx_rm8(int64_t{0}, int64_t{6}, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{4}),
    add_ri(int64_t{11}, int64_t{176}),
    add_rr(int64_t{11}, int64_t{10}),
    movzx_rm8(int64_t{9}, int64_t{11}, int64_t{0}),
    xor_rr(int64_t{9}, int64_t{0}),
    mov_mr8(int64_t{2}, int64_t{0}, int64_t{9}),
    add_ri(int64_t{6}, int64_t{1}),
    add_ri(int64_t{2}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    cmp_rr(int64_t{10}, int64_t{1}),
    jcc("b", ".Lactr_rlp"),
    label(".Lactr_dn"),
    xor_rr(int64_t{9}, int64_t{9}),
    pxor_xx(int64_t{1}, int64_t{1})
  );
  return xa_asm(
    xa_simd_zero_xmms(xa_simd_wipe16(a9, int64_t{0}, int64_t{15}), int64_t{0}),
    add_ri(int64_t{4}, int64_t{248}),
    xor_rr(int64_t{0}, int64_t{0}),
    ret()
  );
}

/// True when any AES block-mode builtin in `xa_air_rt_w1_data_sha1.aln` is present in `rt-names`.
[[nodiscard]] AlVal xa_rt_aead_simd_needed_p(auto rt_names) {
  return ((!(al_is_null(xa_sb_has_p("rt_b_bytes_aes256_ecb_block", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes128_ecb_decrypt_block", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes256_ecb_decrypt_block", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes128_cbc_mac", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes128_ctr32be", rt_names)))));
}

/// Collect the SIMD entrypoints so the linker can retain each leaf only when reachable.
[[nodiscard]] AlVal xa_rt_aead_simd_x64_ir() {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_rt_aead_chacha20_avx512_onto(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_rt_sha512_avx512_onto(_x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_rt_aead_siv_onto(_x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_rt_keccak1x_avx512_onto(_x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_rt_keccak1x_absorb_avx512_onto(_x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_rt_argon2_avx512_onto(_x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_rt_argon2_avx2_onto(_x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_rt_aead_aes_ecb_onto(_x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_rt_aead_aes128_cbcmac_onto(_x_th_9);
    return xa_rt_aead_aes128_ctr_onto(_x_th_10);
  }());
}

/// Emit `adcx` (`pfx` = 102) or `adox` (`pfx` = 243) `r64 dst, r64 src`.
// local
[[nodiscard]] AlVal xa_p384_adx(auto acc, auto pfx, auto dst, auto src) {
  return xa_simd_emit(
    acc,
    al_list(
      pfx,
      (int64_t{72} + ((dst >= int64_t{8}) ? int64_t{4} : int64_t{0}) + ((src >= int64_t{8}) ? int64_t{1} : int64_t{0})),
      int64_t{15},
      int64_t{56},
      int64_t{246},
      xa_simd_modrm(dst, src)
    )
  );
}

/// Emit REX.W group-1 `op r64, imm8` (`ext`: 0 add, 2 adc, 3 sbb, 5 sub; sign-extended imm8).
// local
[[nodiscard]] AlVal xa_p384_grp1_i8(auto acc, auto ext, auto r, auto imm) {
  return xa_simd_emit(
    acc,
    al_list(
      (int64_t{72} + ((r >= int64_t{8}) ? int64_t{1} : int64_t{0})),
      int64_t{131},
      (int64_t{192} + (ext * int64_t{8}) + al_mod(r, int64_t{8})),
      (imm & int64_t{255})
    )
  );
}

/// Emit BMI2 `mulx hi, lo, src` (`hi:lo = rdx * src`, flags untouched).
// local
[[nodiscard]] AlVal xa_p384_mulx(auto acc, auto hi, auto lo, auto src) {
  return xa_simd_vx(
    acc,
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    lo,
    int64_t{246},
    hi,
    src,
    int64_t{-1}
  );
}

/// Emit BMI2 `mulx hi, lo, [base + disp]` (`hi:lo = rdx * m64`, flags untouched).
// local
[[nodiscard]] AlVal xa_p384_mulx_m(auto acc, auto hi, auto lo, auto base, auto disp) {
  return xa_simd_vxm(
    acc,
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    lo,
    int64_t{246},
    hi,
    base,
    disp,
    int64_t{-1}
  );
}

/// Emit `sub r64, [base + disp]` or `sbb r64, [base + disp]`.
// local
[[nodiscard]] AlVal xa_p384_subq_m(auto acc, auto r, auto base, auto disp) {
  return xa_simd_gm(acc, sexp(int64_t{43}), r, base, disp, nullptr);
}

// local
[[nodiscard]] AlVal xa_p384_sbbq_m(auto acc, auto r, auto base, auto disp) {
  return xa_simd_gm(acc, sexp(int64_t{27}), r, base, disp, nullptr);
}

/// Store six 64-bit registers `r0..r5` into `[base + 0..40]`.
// local
[[nodiscard]] AlVal xa_p384_store6(auto acc, auto base, auto r0, auto r1, auto r2, auto r3, auto r4, auto r5) {
  return xa_simd_stq(
    xa_simd_stq(
      xa_simd_stq(
        xa_simd_stq(
          xa_simd_stq(xa_simd_stq(acc, base, int64_t{0}, r0), base, int64_t{8}, r1),
          base,
          int64_t{16},
          r2
        ),
        base,
        int64_t{24},
        r3
      ),
      base,
      int64_t{32},
      r4
    ),
    base,
    int64_t{40},
    r5
  );
}

/// Zero all caller-saved GPRs and flags, restore `r15..r12, rbp, rbx`, and return `rax = 1`.
// local
[[nodiscard]] AlVal xa_p384_leaf_exit(auto acc) {
  return xa_asm(
    acc,
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{7}, int64_t{7}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{5}),
    pop(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// Emit one multiply-free sparse P-384 Montgomery reduction step on `(t7:t6:t5:t4:t3:t2:t1:t0)`.
/// Eliminates `t0` using `-p384^-1 = 2^32 + 1 mod 2^64` and `p384 = 2^384 - 2^128 - 2^96 + 2^32 - 1`.
/// When `next-off >= 0`, folds `[rsp + next-off]` into `t7` with carry into freshly zeroed `t0`.
// local
[[nodiscard]] AlVal xa_p384_red_step(auto acc, auto t0, auto t1, auto t2, auto t3, auto t4, auto t5, auto t6, auto t7, auto next_off) {
  const auto a0 = xa_asm(
    acc,
    mov_rr(int64_t{0}, t0),
    shl_ri(int64_t{0}, int64_t{32}),
    mov_rr(int64_t{3}, t0),
    xor_rr(int64_t{5}, int64_t{5}),
    add_rr(int64_t{3}, int64_t{0})
  );
  const auto a1 = xa_asm(
    xa_p384_grp1_i8(a0, int64_t{2}, int64_t{5}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{3}),
    shr_ri(int64_t{1}, int64_t{32}),
    add_rr(int64_t{5}, int64_t{1}),
    add_rr(t1, int64_t{5})
  );
  const auto a2 = xa_p384_grp1_i8(
    xa_p384_grp1_i8(
      xa_p384_grp1_i8(
        xa_p384_grp1_i8(a1, int64_t{2}, t2, int64_t{0}),
        int64_t{2},
        t3,
        int64_t{0}
      ),
      int64_t{2},
      t4,
      int64_t{0}
    ),
    int64_t{2},
    t5,
    int64_t{0}
  );
  const auto a3 = xa_asm(
    xa_p384_grp1_i8(xa_asm(a2, adc_rr(t6, int64_t{3})), int64_t{2}, t7, int64_t{0}),
    xor_rr(int64_t{5}, int64_t{5}),
    add_rr(int64_t{1}, int64_t{3})
  );
  const auto a4 = xa_asm(
    xa_p384_grp1_i8(a3, int64_t{2}, int64_t{5}, int64_t{0}),
    sub_rr(t1, int64_t{0}),
    sbb_rr(t2, int64_t{1}),
    sbb_rr(t3, int64_t{5})
  );
  const auto a5 = xa_p384_grp1_i8(
    xa_p384_grp1_i8(
      xa_p384_grp1_i8(
        xa_p384_grp1_i8(a4, int64_t{3}, t4, int64_t{0}),
        int64_t{3},
        t5,
        int64_t{0}
      ),
      int64_t{3},
      t6,
      int64_t{0}
    ),
    int64_t{3},
    t7,
    int64_t{0}
  );
  if (next_off < int64_t{0}) {
    return a5;
  } else {
    return xa_p384_grp1_i8(
      xa_simd_addq_m(xa_asm(a5, xor_rr(t0, t0)), t7, int64_t{4}, next_off),
      int64_t{2},
      t0,
      int64_t{0}
    );
  }
}

/// Branch-free canonical conditional subtraction of `P384` from `(rtop : r5 : r4 : r3 : r2 : r1 : r0) < 2*P384`.
/// Clobbers `rax, rcx, rdx, rbx, rbp, rsi` and `rtop`; preserves `rdi` and `rsp`.
// local
[[nodiscard]] AlVal xa_p384_csub(auto acc, auto r0, auto r1, auto r2, auto r3, auto r4, auto r5, auto rtop) {
  const auto a0 = xa_asm(
    acc,
    mov_ri(int64_t{0}, int64_t{4294967295LL}),
    mov_ri(int64_t{1}, int64_t{-4294967296LL}),
    mov_rr(int64_t{3}, r0),
    sub_rr(int64_t{3}, int64_t{0}),
    mov_rr(int64_t{5}, r1),
    sbb_rr(int64_t{5}, int64_t{1}),
    mov_rr(int64_t{2}, r2)
  );
  const auto a1 = xa_p384_grp1_i8(
    xa_asm(xa_p384_grp1_i8(a0, int64_t{3}, int64_t{2}, int64_t{-2}), mov_rr(int64_t{6}, r3)),
    int64_t{3},
    int64_t{6},
    int64_t{-1}
  );
  const auto a2 = xa_p384_grp1_i8(xa_asm(a1, mov_rr(int64_t{0}, r4)), int64_t{3}, int64_t{0}, int64_t{-1});
  const auto a3 = xa_p384_grp1_i8(xa_asm(a2, mov_rr(int64_t{1}, r5)), int64_t{3}, int64_t{1}, int64_t{-1});
  const auto a4 = xa_p384_grp1_i8(a3, int64_t{3}, rtop, int64_t{0});
  return xa_asm(
    a4,
    cmovcc("ae", r0, int64_t{3}),
    cmovcc("ae", r1, int64_t{5}),
    cmovcc("ae", r2, int64_t{2}),
    cmovcc("ae", r3, int64_t{6}),
    cmovcc("ae", r4, int64_t{0}),
    cmovcc("ae", r5, int64_t{1})
  );
}

/// Emit one CIOS multiply-accumulate row `t0..t7 += [rsi+0..40] * [[rsp+0]+off]` (`t7` zeroed on entry).
// local
[[nodiscard]] AlVal xa_p384_mul_row(auto acc, auto off, auto t0, auto t1, auto t2, auto t3, auto t4, auto t5, auto t6, auto t7) {
  const auto a0 = xa_asm(
    xa_simd_ldq(
      xa_simd_ldq(acc, int64_t{2}, int64_t{4}, int64_t{0}),
      int64_t{2},
      int64_t{2},
      off
    ),
    xor_rr(t7, t7)
  );
  const auto a1 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx_m(a0, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{0}),
      int64_t{102},
      t0,
      int64_t{0}
    ),
    int64_t{243},
    t1,
    int64_t{1}
  );
  const auto a2 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx_m(a1, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{8}),
      int64_t{102},
      t1,
      int64_t{0}
    ),
    int64_t{243},
    t2,
    int64_t{1}
  );
  const auto a3 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx_m(a2, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{16}),
      int64_t{102},
      t2,
      int64_t{0}
    ),
    int64_t{243},
    t3,
    int64_t{1}
  );
  const auto a4 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx_m(a3, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{24}),
      int64_t{102},
      t3,
      int64_t{0}
    ),
    int64_t{243},
    t4,
    int64_t{1}
  );
  const auto a5 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx_m(a4, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{32}),
      int64_t{102},
      t4,
      int64_t{0}
    ),
    int64_t{243},
    t5,
    int64_t{1}
  );
  const auto a6 = xa_asm(
    xa_p384_adx(
      xa_p384_adx(
        xa_p384_mulx_m(a5, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{40}),
        int64_t{102},
        t5,
        int64_t{0}
      ),
      int64_t{243},
      t6,
      int64_t{1}
    ),
    mov_ri(int64_t{0}, int64_t{0})
  );
  return xa_p384_adx(
    xa_p384_adx(xa_p384_adx(a6, int64_t{102}, t6, int64_t{0}), int64_t{243}, t7, int64_t{0}),
    int64_t{102},
    t7,
    int64_t{0}
  );
}

/// Emit `rt_p384_mont_mul_hw(rdi = d, rsi = a, rdx = b) -> 1`: register-only CIOS 6x64 P-384 Montgomery product.
/// Zero stack secrets (only public pointers `d` and `b` are saved); full caller-saved GPR and flag scrub on exit.
// local
[[nodiscard]] AlVal xa_rt_p384_mul_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_p384_mont_mul_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    push(int64_t{7}),
    push(int64_t{2})
  );
  const auto a1 = xa_p384_mulx_m(
    xa_simd_ldq(a0, int64_t{2}, int64_t{2}, int64_t{0}),
    int64_t{9},
    int64_t{8},
    int64_t{6},
    int64_t{0}
  );
  const auto a2 = xa_asm(
    xa_p384_mulx_m(a1, int64_t{10}, int64_t{0}, int64_t{6}, int64_t{8}),
    add_rr(int64_t{9}, int64_t{0})
  );
  const auto a3 = xa_asm(
    xa_p384_mulx_m(a2, int64_t{11}, int64_t{0}, int64_t{6}, int64_t{16}),
    adc_rr(int64_t{10}, int64_t{0})
  );
  const auto a4 = xa_asm(
    xa_p384_mulx_m(a3, int64_t{12}, int64_t{0}, int64_t{6}, int64_t{24}),
    adc_rr(int64_t{11}, int64_t{0})
  );
  const auto a5 = xa_asm(
    xa_p384_mulx_m(a4, int64_t{13}, int64_t{0}, int64_t{6}, int64_t{32}),
    adc_rr(int64_t{12}, int64_t{0})
  );
  const auto a6 = xa_asm(
    xa_p384_grp1_i8(
      xa_asm(
        xa_p384_mulx_m(a5, int64_t{14}, int64_t{0}, int64_t{6}, int64_t{40}),
        adc_rr(int64_t{13}, int64_t{0})
      ),
      int64_t{2},
      int64_t{14},
      int64_t{0}
    ),
    xor_rr(int64_t{15}, int64_t{15})
  );
  const auto a7 = xa_p384_red_step(
    xa_p384_mul_row(
      xa_p384_red_step(
        a6,
        int64_t{8},
        int64_t{9},
        int64_t{10},
        int64_t{11},
        int64_t{12},
        int64_t{13},
        int64_t{14},
        int64_t{15},
        int64_t{-1}
      ),
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{15},
      int64_t{8}
    ),
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15},
    int64_t{8},
    int64_t{-1}
  );
  const auto a8 = xa_p384_red_step(
    xa_p384_mul_row(
      a7,
      int64_t{16},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{15},
      int64_t{8},
      int64_t{9}
    ),
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15},
    int64_t{8},
    int64_t{9},
    int64_t{-1}
  );
  const auto a9 = xa_p384_red_step(
    xa_p384_mul_row(
      a8,
      int64_t{24},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{15},
      int64_t{8},
      int64_t{9},
      int64_t{10}
    ),
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15},
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{-1}
  );
  const auto a10 = xa_p384_red_step(
    xa_p384_mul_row(
      a9,
      int64_t{32},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{15},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11}
    ),
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15},
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{-1}
  );
  const auto a11 = xa_p384_red_step(
    xa_p384_mul_row(
      a10,
      int64_t{40},
      int64_t{13},
      int64_t{14},
      int64_t{15},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12}
    ),
    int64_t{13},
    int64_t{14},
    int64_t{15},
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{-1}
  );
  const auto a12 = xa_asm(
    xa_p384_csub(
      a11,
      int64_t{14},
      int64_t{15},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12}
    ),
    pop(int64_t{2}),
    pop(int64_t{7})
  );
  return xa_p384_leaf_exit(
    xa_p384_store6(
      a12,
      int64_t{7},
      int64_t{14},
      int64_t{15},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11}
    )
  );
}

/// Emit the 15 triangular cross products of `[rsi]^2` into `[rsp+8..80]` (words `t[1..10]`).
// local
[[nodiscard]] AlVal xa_p384_sq_cross(auto acc) {
  const auto a0 = xa_simd_stq(
    xa_p384_mulx_m(
      xa_simd_ldq(acc, int64_t{2}, int64_t{6}, int64_t{0}),
      int64_t{9},
      int64_t{8},
      int64_t{6},
      int64_t{8}
    ),
    int64_t{4},
    int64_t{8},
    int64_t{8}
  );
  const auto a1 = xa_asm(
    xa_p384_mulx_m(a0, int64_t{10}, int64_t{0}, int64_t{6}, int64_t{16}),
    add_rr(int64_t{9}, int64_t{0})
  );
  const auto a2 = xa_asm(
    xa_p384_mulx_m(a1, int64_t{11}, int64_t{0}, int64_t{6}, int64_t{24}),
    adc_rr(int64_t{10}, int64_t{0})
  );
  const auto a3 = xa_asm(
    xa_p384_mulx_m(a2, int64_t{12}, int64_t{0}, int64_t{6}, int64_t{32}),
    adc_rr(int64_t{11}, int64_t{0})
  );
  const auto a4 = xa_p384_grp1_i8(
    xa_asm(
      xa_p384_mulx_m(a3, int64_t{13}, int64_t{0}, int64_t{6}, int64_t{40}),
      adc_rr(int64_t{12}, int64_t{0})
    ),
    int64_t{2},
    int64_t{13},
    int64_t{0}
  );
  const auto a5 = xa_asm(
    xa_simd_ldq(a4, int64_t{2}, int64_t{6}, int64_t{8}),
    xor_rr(int64_t{14}, int64_t{14})
  );
  const auto a6 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx_m(a5, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{16}),
      int64_t{102},
      int64_t{10},
      int64_t{0}
    ),
    int64_t{243},
    int64_t{11},
    int64_t{1}
  );
  const auto a7 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx_m(a6, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{24}),
      int64_t{102},
      int64_t{11},
      int64_t{0}
    ),
    int64_t{243},
    int64_t{12},
    int64_t{1}
  );
  const auto a8 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx_m(a7, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{32}),
      int64_t{102},
      int64_t{12},
      int64_t{0}
    ),
    int64_t{243},
    int64_t{13},
    int64_t{1}
  );
  const auto a9 = xa_p384_adx(
    xa_asm(
      xa_p384_adx(
        xa_p384_adx(
          xa_p384_mulx_m(a8, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{40}),
          int64_t{102},
          int64_t{13},
          int64_t{0}
        ),
        int64_t{243},
        int64_t{14},
        int64_t{1}
      ),
      mov_ri(int64_t{0}, int64_t{0})
    ),
    int64_t{102},
    int64_t{14},
    int64_t{0}
  );
  const auto a10 = xa_asm(
    xa_simd_ldq(
      xa_simd_stq(
        xa_simd_stq(a9, int64_t{4}, int64_t{16}, int64_t{9}),
        int64_t{4},
        int64_t{24},
        int64_t{10}
      ),
      int64_t{2},
      int64_t{6},
      int64_t{16}
    ),
    xor_rr(int64_t{15}, int64_t{15})
  );
  const auto a11 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx_m(a10, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{24}),
      int64_t{102},
      int64_t{12},
      int64_t{0}
    ),
    int64_t{243},
    int64_t{13},
    int64_t{1}
  );
  const auto a12 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx_m(a11, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{32}),
      int64_t{102},
      int64_t{13},
      int64_t{0}
    ),
    int64_t{243},
    int64_t{14},
    int64_t{1}
  );
  const auto a13 = xa_p384_adx(
    xa_asm(
      xa_p384_adx(
        xa_p384_adx(
          xa_p384_mulx_m(a12, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{40}),
          int64_t{102},
          int64_t{14},
          int64_t{0}
        ),
        int64_t{243},
        int64_t{15},
        int64_t{1}
      ),
      mov_ri(int64_t{0}, int64_t{0})
    ),
    int64_t{102},
    int64_t{15},
    int64_t{0}
  );
  const auto a14 = xa_asm(
    xa_simd_ldq(
      xa_simd_stq(
        xa_simd_stq(a13, int64_t{4}, int64_t{32}, int64_t{11}),
        int64_t{4},
        int64_t{40},
        int64_t{12}
      ),
      int64_t{2},
      int64_t{6},
      int64_t{24}
    ),
    xor_rr(int64_t{8}, int64_t{8})
  );
  const auto a15 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx_m(a14, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{32}),
      int64_t{102},
      int64_t{14},
      int64_t{0}
    ),
    int64_t{243},
    int64_t{15},
    int64_t{1}
  );
  const auto a16 = xa_p384_adx(
    xa_asm(
      xa_p384_adx(
        xa_p384_adx(
          xa_p384_mulx_m(a15, int64_t{1}, int64_t{0}, int64_t{6}, int64_t{40}),
          int64_t{102},
          int64_t{15},
          int64_t{0}
        ),
        int64_t{243},
        int64_t{8},
        int64_t{1}
      ),
      mov_ri(int64_t{0}, int64_t{0})
    ),
    int64_t{102},
    int64_t{8},
    int64_t{0}
  );
  const auto a17 = xa_p384_grp1_i8(
    xa_asm(
      xa_p384_mulx_m(
        xa_simd_ldq(a16, int64_t{2}, int64_t{6}, int64_t{32}),
        int64_t{9},
        int64_t{0},
        int64_t{6},
        int64_t{40}
      ),
      add_rr(int64_t{8}, int64_t{0})
    ),
    int64_t{2},
    int64_t{9},
    int64_t{0}
  );
  return xa_simd_stq(
    xa_simd_stq(
      xa_simd_stq(
        xa_simd_stq(
          xa_simd_stq(a17, int64_t{4}, int64_t{48}, int64_t{13}),
          int64_t{4},
          int64_t{56},
          int64_t{14}
        ),
        int64_t{4},
        int64_t{64},
        int64_t{15}
      ),
      int64_t{4},
      int64_t{72},
      int64_t{8}
    ),
    int64_t{4},
    int64_t{80},
    int64_t{9}
  );
}

/// Double the 10 cross-product words `[rsp+8..80]` and add the 6 diagonal squares `a[0..5]^2` into `[rsp+0..88]`.
// local
[[nodiscard]] AlVal xa_p384_sq_diag(auto acc) {
  const auto a0 = xa_asm(
    xa_simd_ldq(
      xa_simd_ldq(
        xa_simd_ldq(
          xa_simd_ldq(
            xa_simd_ldq(acc, int64_t{9}, int64_t{4}, int64_t{8}),
            int64_t{10},
            int64_t{4},
            int64_t{16}
          ),
          int64_t{11},
          int64_t{4},
          int64_t{24}
        ),
        int64_t{12},
        int64_t{4},
        int64_t{32}
      ),
      int64_t{13},
      int64_t{4},
      int64_t{40}
    ),
    xor_rr(int64_t{5}, int64_t{5})
  );
  const auto a1 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_mulx(
        xa_simd_ldq(a0, int64_t{2}, int64_t{6}, int64_t{0}),
        int64_t{1},
        int64_t{8},
        int64_t{2}
      ),
      int64_t{102},
      int64_t{9},
      int64_t{9}
    ),
    int64_t{243},
    int64_t{9},
    int64_t{1}
  );
  const auto a2 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_adx(
        xa_p384_adx(
          xa_p384_mulx(
            xa_simd_ldq(a1, int64_t{2}, int64_t{6}, int64_t{8}),
            int64_t{1},
            int64_t{0},
            int64_t{2}
          ),
          int64_t{102},
          int64_t{10},
          int64_t{10}
        ),
        int64_t{243},
        int64_t{10},
        int64_t{0}
      ),
      int64_t{102},
      int64_t{11},
      int64_t{11}
    ),
    int64_t{243},
    int64_t{11},
    int64_t{1}
  );
  const auto a3 = xa_p384_adx(
    xa_p384_adx(
      xa_p384_adx(
        xa_p384_adx(
          xa_p384_mulx(
            xa_simd_ldq(a2, int64_t{2}, int64_t{6}, int64_t{16}),
            int64_t{1},
            int64_t{0},
            int64_t{2}
          ),
          int64_t{102},
          int64_t{12},
          int64_t{12}
        ),
        int64_t{243},
        int64_t{12},
        int64_t{0}
      ),
      int64_t{102},
      int64_t{13},
      int64_t{13}
    ),
    int64_t{243},
    int64_t{13},
    int64_t{1}
  );
  const auto a4 = xa_p384_adx(
    xa_p384_adx(
      xa_asm(a3, mov_ri(int64_t{3}, int64_t{0})),
      int64_t{102},
      int64_t{3},
      int64_t{3}
    ),
    int64_t{243},
    int64_t{5},
    int64_t{5}
  );
  const auto a5 = xa_p384_store6(
    a4,
    int64_t{4},
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13}
  );
  const auto a6 = xa_asm(
    xa_simd_ldq(
      xa_simd_ldq(
        xa_simd_ldq(
          xa_simd_ldq(
            xa_simd_ldq(a5, int64_t{8}, int64_t{4}, int64_t{48}),
            int64_t{9},
            int64_t{4},
            int64_t{56}
          ),
          int64_t{10},
          int64_t{4},
          int64_t{64}
        ),
        int64_t{11},
        int64_t{4},
        int64_t{72}
      ),
      int64_t{12},
      int64_t{4},
      int64_t{80}
    ),
    xor_rr(int64_t{13}, int64_t{13})
  );
  const auto a7 = xa_asm(
    xa_p384_mulx(
      xa_simd_ldq(a6, int64_t{2}, int64_t{6}, int64_t{24}),
      int64_t{1},
      int64_t{0},
      int64_t{2}
    ),
    add_rr(int64_t{8}, int64_t{8}),
    adc_rr(int64_t{9}, int64_t{9}),
    adc_rr(int64_t{10}, int64_t{10}),
    adc_rr(int64_t{11}, int64_t{11}),
    adc_rr(int64_t{12}, int64_t{12})
  );
  const auto a8 = xa_asm(
    xa_p384_grp1_i8(a7, int64_t{2}, int64_t{13}, int64_t{0}),
    or_rr(int64_t{8}, int64_t{3})
  );
  const auto a9 = xa_asm(
    xa_p384_grp1_i8(a8, int64_t{0}, int64_t{5}, int64_t{-1}),
    adc_rr(int64_t{8}, int64_t{0}),
    adc_rr(int64_t{9}, int64_t{1})
  );
  const auto a10 = xa_asm(
    xa_p384_mulx(
      xa_simd_ldq(a9, int64_t{2}, int64_t{6}, int64_t{32}),
      int64_t{1},
      int64_t{0},
      int64_t{2}
    ),
    adc_rr(int64_t{10}, int64_t{0}),
    adc_rr(int64_t{11}, int64_t{1})
  );
  const auto a11 = xa_asm(
    xa_p384_mulx(
      xa_simd_ldq(a10, int64_t{2}, int64_t{6}, int64_t{40}),
      int64_t{1},
      int64_t{0},
      int64_t{2}
    ),
    adc_rr(int64_t{12}, int64_t{0}),
    adc_rr(int64_t{13}, int64_t{1})
  );
  return xa_simd_stq(
    xa_simd_stq(
      xa_simd_stq(
        xa_simd_stq(
          xa_simd_stq(
            xa_simd_stq(a11, int64_t{4}, int64_t{48}, int64_t{8}),
            int64_t{4},
            int64_t{56},
            int64_t{9}
          ),
          int64_t{4},
          int64_t{64},
          int64_t{10}
        ),
        int64_t{4},
        int64_t{72},
        int64_t{11}
      ),
      int64_t{4},
      int64_t{80},
      int64_t{12}
    ),
    int64_t{4},
    int64_t{88},
    int64_t{13}
  );
}

/// Emit `rt_p384_mont_sq_hw(rdi = d, rsi = a, rdx = n) -> 1`: `n >= 1` chained 21-mulx P-384 Montgomery squarings.
/// Wipes all 128 stack bytes via SSE2 `movdqu`, scrubs all caller-saved GPRs and flags, and returns `rax = 1`.
// local
[[nodiscard]] AlVal xa_rt_p384_sq_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_p384_mont_sq_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{128}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{7}),
    mov_mr(int64_t{4}, int64_t{104}, int64_t{2}),
    label(".Lp384sq_lp")
  );
  const auto a1 = xa_p384_sq_diag(xa_p384_sq_cross(a0));
  const auto a2 = xa_asm(
    xa_simd_ldq(
      xa_simd_ldq(
        xa_simd_ldq(
          xa_simd_ldq(
            xa_simd_ldq(
              xa_simd_ldq(
                xa_simd_ldq(a1, int64_t{8}, int64_t{4}, int64_t{0}),
                int64_t{9},
                int64_t{4},
                int64_t{8}
              ),
              int64_t{10},
              int64_t{4},
              int64_t{16}
            ),
            int64_t{11},
            int64_t{4},
            int64_t{24}
          ),
          int64_t{12},
          int64_t{4},
          int64_t{32}
        ),
        int64_t{13},
        int64_t{4},
        int64_t{40}
      ),
      int64_t{14},
      int64_t{4},
      int64_t{48}
    ),
    xor_rr(int64_t{15}, int64_t{15})
  );
  const auto a3 = xa_p384_red_step(
    xa_p384_red_step(
      xa_p384_red_step(
        xa_p384_red_step(
          xa_p384_red_step(
            xa_p384_red_step(
              a2,
              int64_t{8},
              int64_t{9},
              int64_t{10},
              int64_t{11},
              int64_t{12},
              int64_t{13},
              int64_t{14},
              int64_t{15},
              int64_t{56}
            ),
            int64_t{9},
            int64_t{10},
            int64_t{11},
            int64_t{12},
            int64_t{13},
            int64_t{14},
            int64_t{15},
            int64_t{8},
            int64_t{64}
          ),
          int64_t{10},
          int64_t{11},
          int64_t{12},
          int64_t{13},
          int64_t{14},
          int64_t{15},
          int64_t{8},
          int64_t{9},
          int64_t{72}
        ),
        int64_t{11},
        int64_t{12},
        int64_t{13},
        int64_t{14},
        int64_t{15},
        int64_t{8},
        int64_t{9},
        int64_t{10},
        int64_t{80}
      ),
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{15},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{88}
    ),
    int64_t{13},
    int64_t{14},
    int64_t{15},
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{-1}
  );
  const auto a4 = xa_asm(
    xa_p384_csub(
      a3,
      int64_t{14},
      int64_t{15},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12}
    ),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{96})
  );
  const auto a5 = xa_asm(
    xa_p384_store6(
      a4,
      int64_t{7},
      int64_t{14},
      int64_t{15},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11}
    ),
    mov_rr(int64_t{6}, int64_t{7}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{104}),
    sub_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{104}, int64_t{0}),
    jcc("ne", ".Lp384sq_lp"),
    pxor_xx(int64_t{1}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{0}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{16}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{32}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{48}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{64}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{80}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{96}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{112}, int64_t{1}),
    add_ri(int64_t{4}, int64_t{128})
  );
  return xa_p384_leaf_exit(a5);
}

/// Emit `rt_p384_add_hw(rdi = d, rsi = a, rdx = b) -> 1`: canonical 6x64 P-384 modular addition.
// local
[[nodiscard]] AlVal xa_rt_p384_add_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_p384_add_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15})
  );
  const auto a1 = xa_simd_ldq(
    xa_simd_ldq(
      xa_simd_ldq(
        xa_simd_ldq(
          xa_simd_ldq(
            xa_simd_ldq(a0, int64_t{8}, int64_t{6}, int64_t{0}),
            int64_t{9},
            int64_t{6},
            int64_t{8}
          ),
          int64_t{10},
          int64_t{6},
          int64_t{16}
        ),
        int64_t{11},
        int64_t{6},
        int64_t{24}
      ),
      int64_t{12},
      int64_t{6},
      int64_t{32}
    ),
    int64_t{13},
    int64_t{6},
    int64_t{40}
  );
  const auto a2 = xa_p384_grp1_i8(
    xa_simd_adcq_m(
      xa_simd_adcq_m(
        xa_simd_adcq_m(
          xa_simd_adcq_m(
            xa_simd_adcq_m(
              xa_simd_addq_m(
                xa_asm(a1, xor_rr(int64_t{14}, int64_t{14})),
                int64_t{8},
                int64_t{2},
                int64_t{0}
              ),
              int64_t{9},
              int64_t{2},
              int64_t{8}
            ),
            int64_t{10},
            int64_t{2},
            int64_t{16}
          ),
          int64_t{11},
          int64_t{2},
          int64_t{24}
        ),
        int64_t{12},
        int64_t{2},
        int64_t{32}
      ),
      int64_t{13},
      int64_t{2},
      int64_t{40}
    ),
    int64_t{2},
    int64_t{14},
    int64_t{0}
  );
  const auto a3 = xa_p384_csub(
    a2,
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{14}
  );
  return xa_p384_leaf_exit(
    xa_p384_store6(
      a3,
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13}
    )
  );
}

/// Emit `rt_p384_sub_hw(rdi = d, rsi = a, rdx = b) -> 1`: canonical 6x64 P-384 modular subtraction.
// local
[[nodiscard]] AlVal xa_rt_p384_sub_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_p384_sub_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15})
  );
  const auto a1 = xa_simd_ldq(
    xa_simd_ldq(
      xa_simd_ldq(
        xa_simd_ldq(
          xa_simd_ldq(
            xa_simd_ldq(a0, int64_t{8}, int64_t{6}, int64_t{0}),
            int64_t{9},
            int64_t{6},
            int64_t{8}
          ),
          int64_t{10},
          int64_t{6},
          int64_t{16}
        ),
        int64_t{11},
        int64_t{6},
        int64_t{24}
      ),
      int64_t{12},
      int64_t{6},
      int64_t{32}
    ),
    int64_t{13},
    int64_t{6},
    int64_t{40}
  );
  const auto a2 = xa_asm(
    xa_p384_sbbq_m(
      xa_p384_sbbq_m(
        xa_p384_sbbq_m(
          xa_p384_sbbq_m(
            xa_p384_sbbq_m(
              xa_p384_subq_m(a1, int64_t{8}, int64_t{2}, int64_t{0}),
              int64_t{9},
              int64_t{2},
              int64_t{8}
            ),
            int64_t{10},
            int64_t{2},
            int64_t{16}
          ),
          int64_t{11},
          int64_t{2},
          int64_t{24}
        ),
        int64_t{12},
        int64_t{2},
        int64_t{32}
      ),
      int64_t{13},
      int64_t{2},
      int64_t{40}
    ),
    sbb_rr(int64_t{0}, int64_t{0}),
    mov_ri(int64_t{3}, int64_t{4294967295LL}),
    and_rr(int64_t{3}, int64_t{0}),
    mov_ri(int64_t{5}, int64_t{-4294967296LL}),
    and_rr(int64_t{5}, int64_t{0}),
    mov_ri(int64_t{1}, int64_t{-2}),
    and_rr(int64_t{1}, int64_t{0}),
    add_rr(int64_t{8}, int64_t{3}),
    adc_rr(int64_t{9}, int64_t{5}),
    adc_rr(int64_t{10}, int64_t{1}),
    adc_rr(int64_t{11}, int64_t{0}),
    adc_rr(int64_t{12}, int64_t{0}),
    adc_rr(int64_t{13}, int64_t{0})
  );
  return xa_p384_leaf_exit(
    xa_p384_store6(
      a2,
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13}
    )
  );
}

/// Emit `rt_p384_lookup_hw(rdi = dp, rsi = tp, rdx = k, rcx = e) -> 1`: constant-time AVX2 masked table scan
/// selecting a 144-byte Jacobian P-384 point (`k` secret, `-1` selects all zeros); caller-saved regs only.
// local
[[nodiscard]] AlVal xa_rt_p384_lookup_onto(auto acc) {
  const auto a0 = xa_asm(
    xa_simd_vzeroall(xa_asm(acc, label("rt_p384_lookup_hw"))),
    xor_rr(int64_t{9}, int64_t{9}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", ".Lp384lkp_st"),
    label(".Lp384lkp_lp"),
    mov_rr(int64_t{10}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{2}),
    mov_rr(int64_t{11}, int64_t{10}),
    neg_r(int64_t{11}),
    or_rr(int64_t{10}, int64_t{11}),
    sar_ri(int64_t{10}, int64_t{63}),
    not_r(int64_t{10})
  );
  const auto a1 = xa_simd_vx(
    xa_simd_vx(
      a0,
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{110},
      int64_t{5},
      int64_t{10},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{89},
    int64_t{5},
    int64_t{5},
    int64_t{-1}
  );
  const auto a2 = xa_simd_vx(
    xa_simd_vxm(
      a1,
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{5},
      int64_t{219},
      int64_t{6},
      int64_t{6},
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{235},
    int64_t{0},
    int64_t{6},
    int64_t{-1}
  );
  const auto a3 = xa_simd_vx(
    xa_simd_vxm(
      a2,
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{5},
      int64_t{219},
      int64_t{6},
      int64_t{6},
      int64_t{32},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{235},
    int64_t{1},
    int64_t{6},
    int64_t{-1}
  );
  const auto a4 = xa_simd_vx(
    xa_simd_vxm(
      a3,
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{5},
      int64_t{219},
      int64_t{6},
      int64_t{6},
      int64_t{64},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{235},
    int64_t{2},
    int64_t{6},
    int64_t{-1}
  );
  const auto a5 = xa_simd_vx(
    xa_simd_vxm(
      a4,
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{5},
      int64_t{219},
      int64_t{6},
      int64_t{6},
      int64_t{96},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{3},
    int64_t{235},
    int64_t{3},
    int64_t{6},
    int64_t{-1}
  );
  const auto a6 = xa_asm(
    xa_simd_vx(
      xa_simd_vxm(
        a5,
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{5},
        int64_t{219},
        int64_t{6},
        int64_t{6},
        int64_t{128},
        int64_t{-1}
      ),
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{4},
      int64_t{235},
      int64_t{4},
      int64_t{6},
      int64_t{-1}
    ),
    add_ri(int64_t{6}, int64_t{144}),
    add_ri(int64_t{9}, int64_t{1}),
    cmp_rr(int64_t{9}, int64_t{1}),
    jcc("b", ".Lp384lkp_lp"),
    label(".Lp384lkp_st")
  );
  const auto a7 = xa_simd_vxm(
    xa_simd_vy_st(
      xa_simd_vy_st(
        xa_simd_vy_st(
          xa_simd_vy_st(a6, int64_t{7}, int64_t{0}, int64_t{0}),
          int64_t{7},
          int64_t{32},
          int64_t{1}
        ),
        int64_t{7},
        int64_t{64},
        int64_t{2}
      ),
      int64_t{7},
      int64_t{96},
      int64_t{3}
    ),
    int64_t{0},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{127},
    int64_t{4},
    int64_t{7},
    int64_t{128},
    int64_t{-1}
  );
  return xa_asm(
    xa_simd_vzeroall(a7),
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{7}, int64_t{7}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// Emit the five P-384 BMI2+ADX+AVX2 leaves appended to `xa-rt-ecc-x64-ir`.
[[nodiscard]] AlVal xa_rt_p384_x64_ir() {
  return al_reverse(xa_rt_p384_lookup_onto(xa_rt_p384_sub_onto(xa_rt_p384_add_onto(xa_rt_p384_sq_onto(xa_rt_p384_mul_onto(nullptr))))));
}

