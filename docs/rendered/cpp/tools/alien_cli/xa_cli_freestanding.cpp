// [Alien pure view (cpp) | 41 fns, 0 structs | 18 effectful]
// effects: sys-exec=3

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

using AlMap = std::unordered_map<AlVal, AlVal>;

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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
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
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }

/// Consume a repeatable non-empty string flag (--quoted-def, --source), rejecting control chars.
[[nodiscard]] XacResult<AlVal> xac_take_rep_str(std::string flag, XacStrlist rest, XacOpts opts, std::string key) {
  if (al_is_null(rest)) {
    return al_cons(nullptr, al_cat("missing value for ", flag));
  } else {
    const auto val = al_head(rest);
    if ((al_len(val) == int64_t{0}) || al_truthy(xac_has_bad_path_ctrl_p(val))) {
      return al_cons(nullptr, al_cat("invalid ", flag, " value (empty or contains control characters)"));
    } else {
      return xac_parse_args_loop(
        al_tail(rest),
        al_put(opts, key, al_cons(val, al_map_get_or(opts, key, nullptr)))
      );
    }
  }
}

/// Print freestanding Typed Alien-S compilation and --lean --alien-s passthrough CLI flags.
// effects: !io
[[nodiscard]] int64_t xac_print_help_freestanding() {
  (void)(al_print(""));
  (void)(al_print("Freestanding Typed Alien-S (--target x86-64-none / aarch64-none) & --lean --alien-s:"));
  (void)(al_print("  --alien-s                 Explicit Typed Alien-S mode (implied on *-none; selects Alien-S in --lean)"));
  (void)(al_print("  --quoted-def <d1,d2,...>  Extract Typed Alien-S forms from 0-arg quoted defs in --file (repeatable)"));
  (void)(al_print("  --out-bin <path>          Emit flat position-independent machine code bytes"));
  (void)(al_print("  --emit-symmap <path>      Emit deterministic symbol/layout/reloc/SHA-256 manifest (.json for JSON)"));
  (void)(al_print("  --emit-mir <path>         Emit canonical post-RA MIR dump"));
  (void)(al_print("  --base-addr <addr>        Page-aligned virtual load address for --out-elf (decimal or 0x-hex)"));
  (void)(al_print("  --phys-addr <addr>        Page-aligned physical load address for --out-elf (required for high-half VA)"));
  (void)(al_print("  --entry <leaf>            Entry leaf name for --out-elf e_entry (default: first leaf)"));
  (void)(al_print("  --section <name>          Executable section name for --out-obj (default: .text)"));
  (void)(al_print("  --sym-prefix <pfx>        Optional symbol prefix for emitted ELF/C/symmap leaf names"));
  (void)(al_print("  --leaf-align <1|4|16|32|64> Per-leaf alignment in bytes (default: 32; 1 rejected on aarch64-none)"));
  (void)(al_print("  --trap-mode <inline|extern|sym:NAME> Bounds-trap lowering (default: inline; extern/sym: --out-obj only)"));
  (void)(al_print("  --allow-priv-isa          Permit target-matching privileged ISA intrinsics (off by default)"));
  (void)(al_print("  --allow-fp-simd           Permit hardware popcnt in non-ISR leaves (off by default)"));
  (void)(al_print("  --ir-verify-bin <path>    Path to native alien-ir-verify binary for --verify-ir"));
  (void)(al_print("  --source <file[:d1,...]>  Repeatable multi-source input for --lean --alien-s (excludes --file)"));
  (void)(al_print("  --standalone-leaves       Allow standalone runtime-leaf quoted defs in --lean --alien-s"));
  (void)(al_print("  --roots <a,b,...>         Extract only listed roots and transitive callees in --lean --alien-s"));
  (void)(al_print("  --emit-prelude            Emit versioned Init-only AlienSModel.lean prelude in --lean --alien-s"));
  (void)(al_print("  --import-prelude          Import shared prelude module in --lean --alien-s"));
  (void)(al_print("  --prelude-module <Mod>    Override imported prelude module name (requires --import-prelude)"));
  (void)(al_print("  --mmio-model <trace|ram>  MMIO semantics for --lean --alien-s (default: trace)"));
  (void)(al_print("  --isa-oracle <x86-64|aarch64> Target-gated privileged ISA oracle for --lean --alien-s"));
  (void)(al_print("  --model-unchecked-as-checked Model at-unchecked as checked loads in --lean --alien-s"));
  (void)(al_print("  --check                   Drift-check extracted Lean output against --out in --lean --alien-s"));
  (void)(al_print("  --verify-lean             Run Lean elaboration check on extracted output in --lean --alien-s"));
  (void)(al_print("  --lean-exe <path>         Path to lean executable forwarded as alien-lean --lean <path>"));
  return int64_t{0};
}

/// Map any internal CLI options key back to its user-facing flag spelling for fail-closed diagnostics.
[[nodiscard]] std::string xac_fs_flag_name(XacOpts opts, std::string k) {
  if (al_equal(k, "bin")) {
    return "--out-elf";
  } else if (al_equal(k, "manifest")) {
    return "--aln-manifest";
  } else if (al_equal(k, "o2")) {
    return "-O2";
  } else if (al_equal(k, "o1-set")) {
    return "-O1";
  } else if (al_equal(k, "debug-info")) {
    return "-g";
  } else if (al_equal(k, "warn-mask")) {
    return "--warn";
  } else if (al_equal(k, "warn-error")) {
    return "-Werror";
  } else if (al_equal(k, "runtime-set")) {
    return "--runtime";
  } else if (al_equal(k, "quoted-defs-rev")) {
    return "--quoted-def";
  } else if (al_equal(k, "sources-rev")) {
    return "--source";
  } else if (al_equal(k, "debug-prefix-map-rev")) {
    return "--debug-prefix-map";
  } else if (al_equal(k, "target-set")) {
    return "--target";
  } else if (al_equal(k, "freestanding")) {
    return "--freestanding";
  } else {
    return xac_flag_for_key(opts, k);
  }
}

/// Strict positive allowlist of CLI option keys permitted on freestanding (*-none) compile targets.
[[nodiscard]] bool xac_fs_allowed_key_p(std::string k) {
  return (al_equal(k, "target") ||
    al_equal(k, "target-set") ||
    al_equal(k, "alien-s") ||
    al_equal(k, "file") ||
    al_equal(k, "orig-file") ||
    al_equal(k, "quoted-defs-rev") ||
    al_equal(k, "o1-set") ||
    al_equal(k, "o2") ||
    al_equal(k, "caps") ||
    al_equal(k, "compiler") ||
    al_equal(k, "ir-verify-bin") ||
    al_equal(k, "json") ||
    al_equal(k, "out-obj") ||
    al_equal(k, "bin") ||
    al_equal(k, "out-bin") ||
    al_equal(k, "emit-header") ||
    al_equal(k, "emit-symmap") ||
    al_equal(k, "emit-mir") ||
    al_equal(k, "base-addr") ||
    al_equal(k, "phys-addr") ||
    al_equal(k, "entry") ||
    al_equal(k, "section") ||
    al_equal(k, "sym-prefix") ||
    al_equal(k, "leaf-align") ||
    al_equal(k, "trap-mode") ||
    al_equal(k, "allow-priv-isa") ||
    al_equal(k, "allow-fp-simd") ||
    al_equal(k, "verify-ir"));
}

/// Find the first active option key from keys and return its user-facing flag spelling, or nil.
// local
[[nodiscard]] AlVal xac_first_active_key(XacOpts opts, XacStrlist keys) {
  if (al_is_null(keys)) {
    return nullptr;
  } else if (!(al_is_null(al_get(opts, al_head(keys))))) {
    return xac_fs_flag_name(opts, al_head(keys));
  } else {
    return xac_first_active_key(opts, al_tail(keys));
  }
}

/// Reject freestanding-only or --lean --alien-s-only flags when invoked on a hosted target/mode.
[[nodiscard]] AlVal xac_hosted_fs_flag_err(XacOpts opts) {
  const auto fs_f = xac_first_active_key(
    opts,
    al_list(
      "out-bin",
      "emit-symmap",
      "emit-mir",
      "base-addr",
      "phys-addr",
      "entry",
      "section",
      "sym-prefix",
      "leaf-align",
      "trap-mode",
      "allow-priv-isa",
      "allow-fp-simd",
      "ir-verify-bin"
    )
  );
  const auto ln_f = xac_first_active_key(
    opts,
    al_list(
      "sources-rev",
      "standalone-leaves",
      "roots",
      "emit-prelude",
      "import-prelude",
      "prelude-module",
      "mmio-model",
      "isa-oracle",
      "model-unchecked-as-checked",
      "check",
      "verify-lean",
      "lean-exe"
    )
  );
  if (!al_is_null(fs_f)) {
    return al_cons("cli", al_cat(fs_f, " is only valid with freestanding targets (--target x86-64-none or --target aarch64-none)"));
  } else if (al_truthy(al_get(opts, "alien-s"))) {
    return al_cons("cli", "--alien-s requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s");
  } else if (!(al_is_null(al_get(opts, "quoted-defs-rev")))) {
    return al_cons("cli", "--quoted-def requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s");
  } else if (!al_is_null(ln_f)) {
    return al_cons("cli", al_cat(ln_f, " requires --lean --alien-s"));
  } else {
    return nullptr;
  }
}

/// Validate --leaf-align (1|4|16|32|64; 1 forbidden on aarch64-none).
// local
[[nodiscard]] AlVal xac_fs_leaf_align_err(XacOpts opts) {
  const auto la = al_get(opts, "leaf-align");
  const auto tgt = xac_target_name(opts);
  if (al_is_null(la)) {
    return nullptr;
  } else if (al_equal(la, "1") && al_equal(tgt, "aarch64-none")) {
    return "--leaf-align 1 is not supported on aarch64-none (minimum alignment is 4)";
  } else if (al_equal(la, "1") ||
    al_equal(la, "4") ||
    al_equal(la, "16") ||
    al_equal(la, "32") ||
    al_equal(la, "64")) {
    return nullptr;
  } else {
    return al_cat("invalid --leaf-align value: ", la, " (expected 1, 4, 16, 32, or 64)");
  }
}

/// Validate --trap-mode (inline, extern, or sym:<NAME>; extern/sym: allowed only with --out-obj).
// local
[[nodiscard]] AlVal xac_fs_trap_mode_err(XacOpts opts) {
  const auto tm = al_get(opts, "trap-mode");
  if (al_is_null(tm) || al_equal(tm, "inline")) {
    return nullptr;
  } else if (al_equal(tm, "extern") ||
    (al_truthy(xac_starts_with_p(tm, "sym:")) &&
      (al_len(tm) > int64_t{4}) &&
      (!al_truthy(xac_has_bad_path_ctrl_p(tm))))) {
    if (al_is_null(al_get(opts, "out-obj"))) {
      return al_cat("--trap-mode ", tm, " requires --out-obj");
    } else if ((!(al_is_null(al_get(opts, "bin")))) || (!(al_is_null(al_get(opts, "out-bin"))))) {
      return al_cat("--trap-mode ", tm, " cannot be combined with --out-elf or --out-bin");
    } else {
      return nullptr;
    }
  } else {
    return al_cat("invalid --trap-mode value: ", tm, " (expected inline, extern, or sym:<NAME>)");
  }
}

/// Validate a list of non-empty control-char-free string option keys, returning the first error or nil.
// local
[[nodiscard]] AlVal xac_fs_check_str_opts(XacOpts opts, XacStrlist keys) {
  if (al_is_null(keys)) {
    return nullptr;
  } else {
    const auto k = al_head(keys);
    const auto v = al_get(opts, k);
    if ((!al_is_null(v)) && ((al_len(v) == int64_t{0}) || al_truthy(xac_has_bad_path_ctrl_p(v)))) {
      return al_cat("invalid ", xac_fs_flag_name(opts, k), " value (empty or contains control characters)");
    } else {
      return xac_fs_check_str_opts(opts, al_tail(keys));
    }
  }
}

/// Validate all freestanding compile options against the Section 2.2 positive allowlist and flag dependencies.
[[nodiscard]] AlVal xac_fs_validate_opts(XacOpts opts) {
  const auto tgt = xac_target_name(opts);
  const auto badk = xac_find_bad_opt_key(al_map_keys(opts), opts, xac_fs_allowed_key_p);
  const auto caps = al_get(opts, "caps");
  const auto has_primary = ((!(al_is_null(al_get(opts, "out-obj")))) ||
    (!(al_is_null(al_get(opts, "bin")))) ||
    (!(al_is_null(al_get(opts, "out-bin")))));
  const auto serr = xac_fs_check_str_opts(opts, al_list("base-addr", "phys-addr", "entry", "section"));
  if (!al_is_null(badk)) {
    return al_cat("freestanding target ", tgt, " does not support ", xac_fs_flag_name(opts, badk));
  } else if ((!al_is_null(caps)) && (!(al_equal(caps, "none")))) {
    return al_cat("freestanding target ", tgt, " only supports --caps none (got --caps ", caps, ")");
  } else if (al_is_null(al_get(opts, "file"))) {
    return "freestanding compilation requires --file <path>";
  } else if ((al_len(al_get(opts, "file")) == int64_t{0}) ||
    al_truthy(xac_has_bad_path_ctrl_p(al_get(opts, "file")))) {
    return "invalid --file path";
  } else if (!al_truthy(has_primary)) {
    return "freestanding compilation requires at least one primary output (--out-obj, --out-elf, or --out-bin)";
  } else if ((!(al_is_null(al_get(opts, "base-addr")))) && al_is_null(al_get(opts, "bin"))) {
    return "--base-addr requires --out-elf";
  } else if ((!(al_is_null(al_get(opts, "phys-addr")))) && al_is_null(al_get(opts, "bin"))) {
    return "--phys-addr requires --out-elf";
  } else if ((!(al_is_null(al_get(opts, "entry")))) && al_is_null(al_get(opts, "bin"))) {
    return "--entry requires --out-elf";
  } else if ((!(al_is_null(al_get(opts, "section")))) && al_is_null(al_get(opts, "out-obj"))) {
    return "--section requires --out-obj";
  } else if ((!(al_is_null(al_get(opts, "ir-verify-bin")))) &&
    (!(al_truthy(al_get(opts, "verify-ir"))))) {
    return "--ir-verify-bin requires --verify-ir";
  } else if (!al_is_null(xac_fs_leaf_align_err(opts))) {
    return xac_fs_leaf_align_err(opts);
  } else if (!al_is_null(xac_fs_trap_mode_err(opts))) {
    return xac_fs_trap_mode_err(opts);
  } else if (!al_is_null(serr)) {
    return serr;
  } else if ((!(al_is_null(al_get(opts, "sym-prefix")))) &&
    al_truthy(xac_has_bad_path_ctrl_p(al_get(opts, "sym-prefix")))) {
    return "invalid --sym-prefix value (contains control characters)";
  } else {
    return nullptr;
  }
}

/// Extract the final filename component of a POSIX path.
// local
[[nodiscard]] std::string xac_fs_basename(std::string path) {
  const auto n = al_len(path);
  const auto idx = al_if((n > int64_t{0}), [&]() { return xac_last_slash(path, al_fx_sub(n, int64_t{1})); }, [&]() { return int64_t{-1}; });
  if (idx < int64_t{0}) {
    return path;
  } else {
    return al_sub(path, al_fx_add(idx, int64_t{1}), n);
  }
}

/// Collect active freestanding outputs as #(key flag dest) entries in deterministic order.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_fs_collect_specs(XacOpts opts, std::vector<XacStrpair> pairs, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(pairs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(pairs);
    const auto v = al_get(opts, al_head(p));
    return xac_fs_collect_specs(
      opts,
      al_tail(pairs),
      al_if(al_is_null(v), [&]() { return acc; }, [&]() { return al_cons(std::vector<AlVal>{al_head(p), al_tail(p), v}, acc); })
    );
  }
}

/// Return active freestanding output specs across all 6 output flags.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_fs_output_specs(XacOpts opts) {
  return xac_fs_collect_specs(
    opts,
    std::vector<XacStrpair>{
      al_cons("out-obj", "--out-obj"),
      al_cons("bin", "--out-elf"),
      al_cons("out-bin", "--out-bin"),
      al_cons("emit-header", "--emit-header"),
      al_cons("emit-symmap", "--emit-symmap"),
      al_cons("emit-mir", "--emit-mir"),
    },
    {}
  );
}

/// Check whether two paths refer to the same file via raw equality, canonicalized path, or hard link.
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_fs_paths_alias_p(std::string p1, std::string p2) {
  if (al_equal(p1, p2)) {
    return true;
  } else {
    const auto r1 = xac_realpath_missing(p1);
    const auto r2 = xac_realpath_missing(p2);
    if (al_is_str(r1) && al_is_str(r2) && al_equal(r1, r2)) {
      return true;
    } else {
      return al_truthy(xac_output_alias_p(p1, p2));
    }
  }
}

/// Validate each output path against empty/control bytes, trailing slashes, symlinks, and directories.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_fs_check_out_paths(std::vector<std::vector<AlVal>> specs) {
  if (al_list_empty(specs)) {
    return nullptr;
  } else {
    const auto sp = al_head(specs);
    const auto flag = al_at_c<1>(sp);
    const auto out_p = al_at_c<2>(sp);
    const auto n = al_len(out_p);
    if ((n == int64_t{0}) || al_truthy(xac_has_bad_path_ctrl_p(out_p))) {
      return al_cat("invalid ", flag, " path: ", out_p);
    } else if (al_at(out_p, al_fx_sub(n, int64_t{1})) == int64_t{47}) {
      return al_cat(flag, " path is a directory: ", out_p);
    } else if (al_truthy([&]() -> AlVal {
      const auto bn = xac_fs_basename(out_p);
      return ((al_len(bn) == int64_t{0}) || al_equal(bn, ".") || al_equal(bn, ".."));
    }())) {
      return al_cat("invalid ", flag, " path: ", out_p);
    } else {
      const auto shit = xac_path_symlink_hit(out_p);
      if (!al_is_null(shit)) {
        return al_cat("Security error: refusing symlinked ", flag, " path: ", shit);
      } else if (al_truthy([&]() -> AlVal {
        const auto st = xac_try_stat(out_p);
        return al_and(st, [&]() -> AlVal { return al_nth(int64_t{3}, st); });
      }())) {
        return al_cat(flag, " path is a directory: ", out_p);
      } else if (al_truthy([&]() -> AlVal {
        const auto lst = xac_try_lstat(out_p);
        return al_and(
          lst,
          [&]() -> AlVal {
            return (!((al_nth(int64_t{2}, lst) & int64_t{61440}) == int64_t{32768}));
          }
        );
      }())) {
        return al_cat("Security error: refusing non-regular ", flag, " path: ", out_p);
      } else {
        return xac_fs_check_out_paths(al_tail(specs));
      }
    }
  }
}

/// Compare one (flag . path) entry against every later entry for path aliasing.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_fs_check_alias_one(XacStrpair entry, std::vector<XacStrpair> rest) {
  if (al_list_empty(rest)) {
    return nullptr;
  } else {
    const auto other = al_head(rest);
    if (xac_fs_paths_alias_p(al_tail(entry), al_tail(other))) {
      return al_cat("path alias: ", al_head(entry), " and ", al_head(other), " refer to the same path (", al_tail(entry), ")");
    } else {
      return xac_fs_check_alias_one(entry, al_tail(rest));
    }
  }
}

/// Pairwise path-alias scan across all active input and output paths.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_fs_check_alias_loop(std::vector<XacStrpair> entries) {
  if (al_list_empty(entries)) {
    return nullptr;
  } else {
    const auto e = xac_fs_check_alias_one(al_head(entries), al_tail(entries));
    if (!al_is_null(e)) {
      return e;
    } else {
      return xac_fs_check_alias_loop(al_tail(entries));
    }
  }
}

/// Convert #(key flag dest) output specs into (flag . dest) pairs for pairwise alias checking.
// local
[[nodiscard]] std::vector<XacStrpair> xac_fs_specs_to_pairs(std::vector<std::vector<AlVal>> specs, std::vector<XacStrpair> acc) {
  if (al_list_empty(specs)) {
    return al_reverse(acc);
  } else {
    const auto sp = al_head(specs);
    return xac_fs_specs_to_pairs(
      al_tail(specs),
      al_cons(al_cons(al_at_c<1>(sp), al_at_c<2>(sp)), acc)
    );
  }
}

/// Check all freestanding output paths and pairwise aliases across --file and every requested output.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_fs_check_paths_and_aliases(XacOpts opts, std::vector<std::vector<AlVal>> specs) {
  const auto oerr = xac_fs_check_out_paths(specs);
  if (!al_is_null(oerr)) {
    return oerr;
  } else {
    const auto out_pairs = xac_fs_specs_to_pairs(specs, {});
    const auto file_p = al_get(opts, "file");
    const auto orig_f = al_get(opts, "orig-file");
    const auto e1 = xac_fs_check_alias_loop(al_cons(al_cons("--file", file_p), out_pairs));
    if ((!al_is_null(e1)) || al_is_null(orig_f) || al_equal(orig_f, file_p)) {
      return e1;
    } else {
      return xac_fs_check_alias_one(al_cons("--file", orig_f), out_pairs);
    }
  }
}

/// Check that no freestanding output path aliases a resolved tool binary (compiler or alien-ir-verify).
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_fs_check_tool_alias(std::vector<std::vector<AlVal>> specs, std::string tool_path, std::string label) {
  if (al_list_empty(specs)) {
    return nullptr;
  } else if (xac_fs_paths_alias_p(al_at_c<2>(al_head(specs)), tool_path)) {
    return al_cat(al_at_c<1>(al_head(specs)), " aliases the ", label, " binary (", tool_path, ")");
  } else {
    return xac_fs_check_tool_alias(al_tail(specs), tool_path, label);
  }
}

/// Pre-dispatch freestanding validation hook called from xa-cli-main before hosted conflict checks.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_fs_pre_err(XacOpts opts) {
  const auto verr = xac_fs_validate_opts(opts);
  if (!al_is_null(verr)) {
    return al_cons("cli", verr);
  } else {
    const auto perr = xac_fs_check_paths_and_aliases(opts, xac_fs_output_specs(opts));
    if (!al_is_null(perr)) {
      return al_cons("cli", perr);
    } else {
      return nullptr;
    }
  }
}

/// Clean up every temporary staging directory in dirs.
// local
// effects: !exec
[[nodiscard]] AlVal xac_fs_rm_dirs(XacStrlist dirs) {
  if (al_is_null(dirs)) {
    return nullptr;
  } else {
    (void)(xac_rm_temp_dir(al_head(dirs)));
    return xac_fs_rm_dirs(al_tail(dirs));
  }
}

/// Allocate private sibling staging dirs and paths (#(key flag dest staged)) for every requested output.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<AlVal> xac_fs_stage_alloc(std::vector<std::vector<AlVal>> specs, XacStrmap dmap, XacStrlist dirs, XacStrset used, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(specs)) {
    return al_cons(true, al_cons(dirs, al_reverse(acc)));
  } else {
    const auto sp = al_head(specs);
    const auto dest = al_at_c<2>(sp);
    const auto dkey = xac_dirname(dest);
    const auto bn = xac_fs_basename(dest);
    const auto existing_sd = al_get(dmap, dkey);
    const auto reuse_ok = (al_is_str(existing_sd) && (!(al_has(used, xac_path_join(existing_sd, bn)))));
    if (al_truthy(reuse_ok)) {
      const auto spath = xac_path_join(existing_sd, bn);
      return xac_fs_stage_alloc(
        al_tail(specs),
        dmap,
        dirs,
        al_put(used, spath, true),
        al_cons(std::vector<AlVal>{al_at_c<0>(sp), al_at_c<1>(sp), dest, spath}, acc)
      );
    } else {
      const auto dr = xac_build_staging_dir(dest);
      if (al_is_null(al_head(dr))) {
        (void)(xac_fs_rm_dirs(dirs));
        return dr;
      } else {
        const auto sd = al_tail(dr);
        const auto spath = xac_path_join(sd, bn);
        const auto dmap2 = al_if(al_is_null(existing_sd), [&]() { return al_put(dmap, dkey, sd); }, [&]() { return dmap; });
        return xac_fs_stage_alloc(
          al_tail(specs),
          dmap2,
          al_cons(sd, dirs),
          al_put(used, spath, true),
          al_cons(std::vector<AlVal>{al_at_c<0>(sp), al_at_c<1>(sp), dest, spath}, acc)
        );
      }
    }
  }
}

/// Find the staged path for an output key in staged specs, or nil if absent.
// local
[[nodiscard]] AlVal xac_fs_find_staged(std::vector<std::vector<AlVal>> staged, std::string key) {
  if (al_list_empty(staged)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(staged)), key)) {
    return al_at_c<3>(al_head(staged));
  } else {
    return xac_fs_find_staged(al_tail(staged), key);
  }
}

/// Append repeated flag/value pairs onto a reversed argv accumulator in original CLI order.
// local
[[nodiscard]] XacStrlist xac_fs_push_rep(XacStrlist rev, std::string flag, XacStrlist items) {
  if (al_is_null(items)) {
    return rev;
  } else {
    return xac_fs_push_rep(al_cons(al_head(items), al_cons(flag, rev)), flag, al_tail(items));
  }
}

/// Append staged output flag/path pairs onto a reversed argv accumulator.
// local
[[nodiscard]] XacStrlist xac_fs_push_staged(XacStrlist rev, std::vector<std::vector<AlVal>> staged) {
  if (al_list_empty(staged)) {
    return rev;
  } else {
    const auto sp = al_head(staged);
    return xac_fs_push_staged(
      al_cons(al_at_c<3>(sp), al_cons(al_at_c<1>(sp), rev)),
      al_tail(staged)
    );
  }
}

/// Append a list of optional (key . flag) string options onto a reversed argv accumulator.
// local
[[nodiscard]] XacStrlist xac_fs_push_kvs(XacOpts opts, std::vector<XacStrpair> pairs, XacStrlist rev) {
  if (al_list_empty(pairs)) {
    return rev;
  } else {
    const auto p = al_head(pairs);
    return xac_fs_push_kvs(
      opts,
      al_tail(pairs),
      xac_push_opt_kv(rev, al_tail(p), al_get(opts, al_head(p)))
    );
  }
}

/// Append a list of optional (key . flag) boolean options onto a reversed argv accumulator.
// local
[[nodiscard]] XacStrlist xac_fs_push_flags(XacOpts opts, std::vector<XacStrpair> pairs, XacStrlist rev) {
  if (al_list_empty(pairs)) {
    return rev;
  } else {
    const auto p = al_head(pairs);
    return xac_fs_push_flags(
      opts,
      al_tail(pairs),
      xac_push_opt_flag(rev, al_tail(p), al_get(opts, al_head(p)))
    );
  }
}

/// Build the compiler argv for freestanding xa-compile-air-obj-cli using staged output paths.
// local
[[nodiscard]] XacStrlist xac_fs_compile_argv(XacOpts opts, std::string compiler, std::vector<std::vector<AlVal>> staged, AlVal tmp_mir) {
  const auto r0 = al_reverse(al_list(
    compiler,
    "--call",
    "xa-compile-air-obj-cli",
    "--",
    "--target",
    xac_target_name(opts),
    "--file",
    al_get(opts, "file")
  ));
  const auto r1 = xac_push_opt_flag(r0, "--alien-s", al_get(opts, "alien-s"));
  const auto r2 = xac_fs_push_rep(
    r1,
    "--quoted-def",
    al_reverse(al_map_get_or(opts, "quoted-defs-rev", nullptr))
  );
  const auto r3 = xac_push_opt_kv(
    al_cons((al_truthy(al_get(opts, "o2")) ? "-O2" : "-O1"), r2),
    "--caps",
    al_get(opts, "caps")
  );
  const auto r4 = xac_fs_push_staged(r3, staged);
  [[maybe_unused]] const auto _x_th_1 = al_if((!al_is_null(tmp_mir)), [&]() { return xac_push_opt_kv(r4, "--emit-mir", tmp_mir); }, [&]() { return r4; });
  [[maybe_unused]] const auto _x_th_2 = xac_fs_push_kvs(
    opts,
    std::vector<XacStrpair>{
      al_cons("base-addr", "--base-addr"),
      al_cons("phys-addr", "--phys-addr"),
      al_cons("entry", "--entry"),
      al_cons("section", "--section"),
      al_cons("sym-prefix", "--sym-prefix"),
      al_cons("leaf-align", "--leaf-align"),
      al_cons("trap-mode", "--trap-mode"),
    },
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xac_fs_push_flags(
    opts,
    std::vector<XacStrpair>{
      al_cons("allow-priv-isa", "--allow-priv-isa"),
      al_cons("allow-fp-simd", "--allow-fp-simd"),
      al_cons("verify-ir", "--verify-ir"),
    },
    _x_th_2
  );
  return al_reverse(_x_th_3);
}

/// Confirm every requested output was written as a regular staged file before publication.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_fs_check_staged_files(std::vector<std::vector<AlVal>> staged) {
  if (al_list_empty(staged)) {
    return nullptr;
  } else if (!al_truthy(xac_regular_file_p(al_at_c<3>(al_head(staged))))) {
    return al_cat("compiler produced no output for ", al_at_c<1>(al_head(staged)));
  } else {
    return xac_fs_check_staged_files(al_tail(staged));
  }
}

/// Publish every staged output to its destination via atomic sys-rename.
// local
// effects: (!fs !try)
[[nodiscard]] AlVal xac_fs_publish_staged(std::vector<std::vector<AlVal>> staged) {
  if (al_list_empty(staged)) {
    return nullptr;
  } else if (!(al_truthy(sys_rename(al_at_c<3>(al_head(staged)), al_at_c<2>(al_head(staged)))))) {
    return al_cat("could not publish output: ", al_at_c<2>(al_head(staged)));
  } else {
    return xac_fs_publish_staged(al_tail(staged));
  }
}

/// Run independent Tier-B alien-ir-verify over the staged MIR dump before publishing any output.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] XacResult<int64_t> xac_fs_run_ir_verify(XacOpts opts, std::string irv_bin, std::string mir_path, int64_t t0) {
  if (!al_truthy(xac_regular_file_p(mir_path))) {
    return al_cons(nullptr, xac_err_opts(
      opts,
      "verify-ir",
      "compiler produced no MIR dump for --verify-ir",
      int64_t{1},
      t0
    ));
  } else {
    const auto r0 = al_reverse(al_list(
      irv_bin,
      "--target",
      xac_target_name(opts),
      "--air-file",
      mir_path,
      "--strict-unpriv"
    ));
    const auto ex = al_sys_exec(al_reverse(xac_push_opt_flag(r0, "--allow-priv-isa", al_get(opts, "allow-priv-isa"))), "");
    const auto rc = al_nth(int64_t{0}, ex);
    const auto out = al_nth(int64_t{1}, ex);
    const auto err = al_nth(int64_t{2}, ex);
    const auto nrc = xac_norm_rc(rc);
    if (rc == int64_t{0}) {
      return al_cons(true, int64_t{0});
    } else {
      const auto frc = al_if((nrc == int64_t{0}), [&]() { return int64_t{1}; }, [&]() { return nrc; });
      return al_cons(nullptr, [&]() -> AlVal {
        if (al_truthy(al_get(opts, "json"))) {
          return xac_emit_json_err(
            "verify-ir",
            xac_pick_err_msg(out, err, "alien-ir-verify failed"),
            frc,
            t0
          );
        } else {
          (void)(xac_forward_io(out, err));
          return frc;
        }
      }());
    }
  }
}

/// Execute staged freestanding compile, optional independent MIR verification, and atomic publication.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_fs_exec_staged(XacOpts opts, std::string compiler, AlVal irv_bin, std::vector<std::vector<AlVal>> staged, XacStrlist all_dirs, AlVal tmp_mir, int64_t t0) {
  const auto ex = al_sys_exec(xac_fs_compile_argv(opts, compiler, staged, tmp_mir), "");
  const auto rc = al_nth(int64_t{0}, ex);
  const auto out = al_nth(int64_t{1}, ex);
  const auto err = al_nth(int64_t{2}, ex);
  if (!(rc == int64_t{0})) {
    (void)(xac_fs_rm_dirs(all_dirs));
    return xac_emit_build_fail(opts, out, err, rc, "freestanding compilation failed", t0);
  } else {
    const auto miss_err = xac_fs_check_staged_files(staged);
    if (!al_is_null(miss_err)) {
      (void)(xac_fs_rm_dirs(all_dirs));
      if (al_truthy(al_get(opts, "json"))) {
        return xac_emit_json_err("compile", xac_pick_err_msg(out, err, miss_err), int64_t{1}, t0);
      } else {
        (void)(xac_forward_io(out, err));
        return xac_err(miss_err);
      }
    } else {
      const auto mir_path = al_or(tmp_mir, [&]() -> AlVal { return xac_fs_find_staged(staged, "emit-mir"); });
      const auto iv_res = al_if(al_truthy(al_get(opts, "verify-ir")), [&]() { return xac_fs_run_ir_verify(opts, irv_bin, mir_path, t0); }, [&]() { return al_cons(true, int64_t{0}); });
      if (al_is_null(al_head(iv_res))) {
        (void)(xac_fs_rm_dirs(all_dirs));
        return al_tail(iv_res);
      } else {
        const auto pub_err = xac_fs_publish_staged(staged);
        (void)(xac_fs_rm_dirs(all_dirs));
        if (!al_is_null(pub_err)) {
          return xac_err_opts(opts, "compile", pub_err, int64_t{1}, t0);
        } else {
          const auto primary = al_or(
            al_get(opts, "out-obj"),
            [&]() -> AlVal {
              return al_or(al_get(opts, "bin"), [&]() -> AlVal { return al_get(opts, "out-bin"); });
            }
          );
          (void)(xac_emit_build_ok(opts, primary, "freestanding", err, t0));
          return int64_t{0};
        }
      }
    }
  }
}

/// Top-level freestanding target dispatcher: validate allowlist/aliases, resolve tools, stage, verify, and publish.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_dispatch_freestanding(XacOpts opts, std::string self_dir, int64_t t0) {
  const auto pre = xac_fs_pre_err(opts);
  if (!al_is_null(pre)) {
    return xac_err_opts(opts, al_head(pre), al_tail(pre), int64_t{1}, t0);
  } else {
    const auto file_p = al_get(opts, "file");
    if (!al_truthy(xac_regular_file_p(file_p))) {
      return xac_err_opts(opts, "cli", al_cat("input file not found: ", file_p), int64_t{1}, t0);
    } else {
      const auto specs = xac_fs_output_specs(opts);
      return xac_let_ok_with(
        e(xac_err_opts(opts, "compile", e, int64_t{1}, t0)),
        (compiler(xac_resolve_compiler(opts, self_dir)))(),
        xac_let_ok_with(
          e(xac_err_opts(opts, "verify-ir", e, int64_t{1}, t0)),
          (irv_bin(al_if(al_truthy(al_get(opts, "verify-ir")), [&]() { return xac_resolve_ir_verify_bin(opts, self_dir); }, [&]() { return al_cons(true, nullptr); })))(),
          [&]() -> AlVal {
            const auto t_err = al_or(
              xac_fs_check_tool_alias(specs, compiler, "compiler"),
              [&]() -> AlVal {
                return al_if(al_is_str(irv_bin), [&]() { return xac_fs_check_tool_alias(specs, irv_bin, "ir verifier"); }, [&]() { return nullptr; });
              }
            );
            if (!al_is_null(t_err)) {
              return xac_err_opts(opts, "compile", t_err, int64_t{1}, t0);
            } else {
              return xac_let_ok_with(
                e(xac_err_opts(opts, "compile", e, int64_t{1}, t0)),
                (st_pair(xac_fs_stage_alloc(specs, AlMap{}, nullptr, AlMap{}, {})))(),
                [&]() -> AlVal {
                  const auto sdirs = al_head(st_pair);
                  const auto staged = al_tail(st_pair);
                  return xac_let_ok_with(
                    e(
                      [&]() -> AlVal {
                        (void)(xac_fs_rm_dirs(sdirs));
                        return xac_err_opts(opts, "compile", e, int64_t{1}, t0);
                      }()
                    ),
                    (tmir(
                      [&]() -> AlVal {
                        if (al_truthy(al_get(opts, "verify-ir")) && al_is_null(al_get(opts, "emit-mir"))) {
                          return xac_let_ok(
                            mdir(xac_mktemp_dir("xa_cli_fs_mir"))(),
                            al_cons(true, al_cons(mdir, xac_path_join(mdir, "verify.mir")))
                          );
                        } else {
                          return al_cons(true, nullptr);
                        }
                      }()
                    ))(),
                    [&]() -> AlVal {
                      const auto all_dirs = al_if(al_is_null(tmir), [&]() { return sdirs; }, [&]() { return al_cons(al_head(tmir), sdirs); });
                      const auto tmp_mir = al_if(al_is_null(tmir), [&]() { return nullptr; }, [&]() { return al_tail(tmir); });
                      return xac_fs_exec_staged(opts, compiler, irv_bin, staged, all_dirs, tmp_mir, t0);
                    }()
                  );
                }()
              );
            }
          }()
        )
      );
    }
  }
}

/// Positive allowlist of CLI option keys permitted for --lean --alien-s passthrough.
[[nodiscard]] bool xac_lean_alien_s_allowed_key_p(std::string k) {
  return (al_equal(k, "lean") ||
    al_equal(k, "alien-s") ||
    al_equal(k, "file") ||
    al_equal(k, "orig-file") ||
    al_equal(k, "sources-rev") ||
    al_equal(k, "quoted-defs-rev") ||
    al_equal(k, "standalone-leaves") ||
    al_equal(k, "roots") ||
    al_equal(k, "lean-out") ||
    al_equal(k, "lean-out-flag") ||
    al_equal(k, "lean-module") ||
    al_equal(k, "emit-prelude") ||
    al_equal(k, "import-prelude") ||
    al_equal(k, "prelude-module") ||
    al_equal(k, "mmio-model") ||
    al_equal(k, "isa-oracle") ||
    al_equal(k, "model-unchecked-as-checked") ||
    al_equal(k, "check") ||
    al_equal(k, "verify-lean") ||
    al_equal(k, "lean-exe") ||
    al_equal(k, "lean-bin") ||
    al_equal(k, "stats") ||
    al_equal(k, "target") ||
    al_equal(k, "target-set") ||
    al_equal(k, "json"));
}

/// Validate --target and --isa-oracle consistency for --lean --alien-s (accepting only *-none targets).
// local
[[nodiscard]] AlVal xac_lean_alien_s_target_err(XacOpts opts) {
  const auto tgt = al_get(opts, "target");
  const auto oracle = al_get(opts, "isa-oracle");
  if ((!al_is_null(oracle)) &&
    (!(al_equal(oracle, "x86-64"))) &&
    (!(al_equal(oracle, "aarch64")))) {
    return al_cat("invalid --isa-oracle value: ", oracle, " (expected x86-64 or aarch64)");
  } else if (al_is_null(tgt)) {
    return nullptr;
  } else if (!al_truthy(xac_freestanding_target_p(opts))) {
    return al_cat("--lean --alien-s does not support hosted --target ", tgt, " (use x86-64-none or aarch64-none)");
  } else if (al_equal(tgt, "x86-64-none") && al_equal(oracle, "aarch64")) {
    return "--target x86-64-none conflicts with --isa-oracle aarch64";
  } else if (al_equal(tgt, "aarch64-none") && al_equal(oracle, "x86-64")) {
    return "--target aarch64-none conflicts with --isa-oracle x86-64";
  } else {
    return nullptr;
  }
}

/// Find the last index `<= i` of byte `b` in string `s`, or `-1` when absent.
// local
[[nodiscard]] int64_t xac_rfind_byte(std::string s, int64_t i, int64_t b) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == b) {
    return i;
  } else {
    return xac_rfind_byte(s, al_fx_sub(i, int64_t{1}), b);
  }
}

/// Extract the file path prefix from a --source <path[:defs]> entry (splitting at the last `:`) and check if it aliases out-p.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_lean_sources_alias_err(XacStrlist srcs, std::string out_p) {
  if (al_is_null(srcs)) {
    return nullptr;
  } else {
    const auto s = al_head(srcs);
    const auto colon = xac_rfind_byte(s, al_fx_sub(al_len(s), int64_t{1}), int64_t{58});
    const auto p = al_if((colon > int64_t{0}), [&]() { return al_sub(s, int64_t{0}, colon); }, [&]() { return s; });
    if (xac_fs_paths_alias_p(s, out_p) || xac_fs_paths_alias_p(p, out_p)) {
      return al_cat("path alias: --source and --out refer to the same path (", p, ")");
    } else {
      return xac_lean_sources_alias_err(al_tail(srcs), out_p);
    }
  }
}

/// Validate all --lean --alien-s options fail-closed (rejecting --opt, --no-typecheck, --strict-types, hosted --target).
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_lean_alien_s_pre_err(XacOpts opts) {
  const auto terr = xac_lean_alien_s_target_err(opts);
  const auto badk = xac_find_bad_opt_key(al_map_keys(opts), opts, xac_lean_alien_s_allowed_key_p);
  const auto mmio = al_get(opts, "mmio-model");
  const auto file_p = al_get(opts, "file");
  const auto srcs = al_get(opts, "sources-rev");
  const auto out_p = al_get(opts, "lean-out");
  const auto serr = xac_fs_check_str_opts(opts, al_list("roots", "prelude-module", "lean-exe"));
  if (al_truthy(al_get(opts, "no-typecheck"))) {
    return al_cons("lean", "--lean --alien-s cannot be combined with --no-typecheck");
  } else if (al_truthy(al_get(opts, "strict-types"))) {
    return al_cons("lean", "--lean --alien-s cannot be combined with --strict-types");
  } else if (al_truthy(al_get(opts, "opt"))) {
    return al_cons("lean", "--lean --alien-s cannot be combined with --opt");
  } else if (!al_is_null(terr)) {
    return al_cons("lean", terr);
  } else if (!al_is_null(badk)) {
    return al_cons("lean", al_cat("--lean --alien-s cannot be combined with ", xac_fs_flag_name(opts, badk)));
  } else if (!al_is_null(serr)) {
    return al_cons("lean", serr);
  } else if ((!al_is_null(mmio)) && (!(al_equal(mmio, "trace"))) && (!(al_equal(mmio, "ram")))) {
    return al_cons("lean", al_cat("invalid --mmio-model value: ", mmio, " (expected trace or ram)"));
  } else if ((!(al_is_null(al_get(opts, "prelude-module")))) &&
    (!(al_truthy(al_get(opts, "import-prelude"))))) {
    return al_cons("lean", "--prelude-module requires --import-prelude");
  } else if ((!al_is_null(file_p)) && (!al_is_null(srcs))) {
    return al_cons("lean", "--file and --source are mutually exclusive");
  } else if ((!(al_truthy(al_get(opts, "emit-prelude")))) && al_is_null(file_p) && al_is_null(srcs)) {
    return al_cons("lean", "--lean --alien-s requires --file <path>, --source <spec>, or --emit-prelude");
  } else if (al_truthy(al_get(opts, "check")) && al_is_null(out_p)) {
    return al_cons("lean", "--check requires --out <path>");
  } else if ((!(al_is_null(al_get(opts, "lean-out-flag")))) &&
    (!(al_equal(al_get(opts, "lean-out-flag"), "--out")))) {
    return al_cons("lean", al_cat("--lean --alien-s accepts only --out (got ", al_get(opts, "lean-out-flag"), ")"));
  } else if ((!al_is_null(out_p)) &&
    ((al_len(out_p) == int64_t{0}) || al_truthy(xac_has_bad_path_ctrl_p(out_p)))) {
    return al_cons("lean", al_cat("invalid --out path: ", out_p));
  } else if ((!al_is_null(out_p)) &&
    (!(al_truthy(al_get(opts, "check")))) &&
    (!al_is_null(xac_path_symlink_hit(out_p)))) {
    return al_cons("lean", al_cat("Security error: refusing symlinked --out path: ", xac_path_symlink_hit(out_p)));
  } else if ((!al_is_null(out_p)) &&
    (!(al_truthy(al_get(opts, "check")))) &&
    al_truthy([&]() -> AlVal {
      const auto st = xac_try_stat(out_p);
      return al_and(st, [&]() -> AlVal { return al_nth(int64_t{3}, st); });
    }())) {
    return al_cons("lean", al_cat("--out path is a directory: ", out_p));
  } else if ((!al_is_null(file_p)) && (!al_is_null(out_p)) && xac_fs_paths_alias_p(file_p, out_p)) {
    return al_cons("lean", al_cat("path alias: --file and --out refer to the same path (", file_p, ")"));
  } else if ((!al_is_null(srcs)) &&
    (!al_is_null(out_p)) &&
    (!(al_is_null(xac_lean_sources_alias_err(srcs, out_p))))) {
    return al_cons("lean", xac_lean_sources_alias_err(srcs, out_p));
  } else {
    return nullptr;
  }
}

/// Build direct alien-lean argv for --lean --alien-s (mapping --lean-exe to alien-lean --lean and forwarding --target as --isa-oracle).
// local
[[nodiscard]] XacStrlist xac_lean_alien_s_argv(XacOpts opts, std::string lean_bin) {
  const auto r0 = al_reverse(al_list(lean_bin, "--alien-s"));
  const auto r1 = xac_push_opt_kv(r0, "--file", al_get(opts, "file"));
  const auto r2 = xac_fs_push_rep(r1, "--source", al_reverse(al_map_get_or(opts, "sources-rev", nullptr)));
  const auto tgt = al_get(opts, "target");
  const auto oracle = al_or(
    al_get(opts, "isa-oracle"),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (al_equal(tgt, "x86-64-none")) {
          return "x86-64";
        } else if (al_equal(tgt, "aarch64-none")) {
          return "aarch64";
        } else {
          return nullptr;
        }
      }();
    }
  );
  const auto opts2 = al_if(al_is_null(oracle), [&]() { return opts; }, [&]() { return al_put(opts, "isa-oracle", oracle); });
  [[maybe_unused]] const auto _x_th_1 = nullptr;
  [[maybe_unused]] const auto _x_th_2 = al_map_get_or(opts, "quoted-defs-rev", _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_reverse(_x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xac_fs_push_rep(r2, "--quoted-def", _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xac_fs_push_kvs(
    opts2,
    std::vector<XacStrpair>{
      al_cons("roots", "--roots"),
      al_cons("lean-out", "--out"),
      al_cons("lean-module", "--module"),
      al_cons("prelude-module", "--prelude-module"),
      al_cons("mmio-model", "--mmio-model"),
      al_cons("isa-oracle", "--isa-oracle"),
      al_cons("lean-exe", "--lean"),
    },
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xac_fs_push_flags(
    opts,
    std::vector<XacStrpair>{
      al_cons("standalone-leaves", "--standalone-leaves"),
      al_cons("emit-prelude", "--emit-prelude"),
      al_cons("import-prelude", "--import-prelude"),
      al_cons("model-unchecked-as-checked", "--model-unchecked-as-checked"),
      al_cons("check", "--check"),
      al_cons("verify-lean", "--verify-lean"),
      al_cons("stats", "--stats"),
    },
    _x_th_5
  );
  return al_reverse(_x_th_6);
}

/// Handle --lean --alien-s directly by forwarding all Typed Alien-S flags to build/alien-lean.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_lean_alien_s(XacOpts opts, std::string self_dir, int64_t t0) {
  const auto pre = xac_lean_alien_s_pre_err(opts);
  if (!al_is_null(pre)) {
    return xac_err_opts(opts, al_head(pre), al_tail(pre), int64_t{1}, t0);
  } else {
    const auto file_p = al_get(opts, "file");
    if ((!al_is_null(file_p)) && (!al_truthy(xac_regular_file_p(file_p)))) {
      return xac_err_opts(opts, "lean", al_cat("input file not found: ", file_p), int64_t{1}, t0);
    } else {
      return xac_let_ok_with(
        e(xac_err_opts(opts, "lean", e, int64_t{1}, t0)),
        (lean_bin(xac_resolve_lean_bin(opts, self_dir)))(),
        [&]() -> AlVal {
          const auto ex = al_sys_exec(xac_lean_alien_s_argv(opts, lean_bin), "");
          const auto rc = al_nth(int64_t{0}, ex);
          const auto out = al_nth(int64_t{1}, ex);
          const auto err = al_nth(int64_t{2}, ex);
          const auto nrc = xac_norm_rc(rc);
          const auto label = al_or(xac_orig_label(opts, "file"), [&]() -> AlVal { return ""; });
          if (al_truthy(al_get(opts, "json"))) {
            if (rc == int64_t{0}) {
              (void)(al_print(al_bytes_concat(al_list(
                "{\"ok\":true,\"stage\":\"lean\",\"file\":",
                xac_json_str(label),
                ",\"stdout\":",
                xac_json_str(out),
                ",\"stderr\":",
                xac_json_str(err),
                ",\"rc\":0,\"ms\":",
                xac_format_ms((al_sys_time_ns() - t0)),
                "}"
              ))));
              return int64_t{0};
            } else {
              return xac_emit_json_err("lean", xac_pick_err_msg(out, err, "alien-lean failed"), nrc, t0);
            }
          } else {
            (void)(xac_forward_io(out, err));
            return nrc;
          }
        }()
      );
    }
  }
}

