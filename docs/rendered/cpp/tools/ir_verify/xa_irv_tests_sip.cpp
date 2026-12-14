// [Alien pure view (cpp) | 50 fns, 0 structs | 4 effectful]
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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }

[[nodiscard]] std::vector<AlVal> xav_sip_test_dead_dump();
[[nodiscard]] std::vector<AlVal> xav_a64_r159_recv(std::vector<AlVal> pre, std::vector<AlVal> lanes);
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r536_cases(std::vector<AlVal> ltm_sink);
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r672_sip_cases();

/// Two verified user functions with distinct tables, including a two-slot table with distinct local targets.
// local
[[nodiscard]] std::vector<AlVal> xav_sip_test_dump() {
  return sexp(
    al_sym("xa-air-mir-dump"),
    "binding-test",
    nullptr,
    nullptr,
    sexp(
      sexp(
        "xfn_sip_entry",
        int64_t{0},
        int64_t{0},
        true,
        sexp(
          sexp(int64_t{0}, "xfn_sip_entry"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{9}, "xfn_sip_leaf"),
          sexp(int64_t{4}, int64_t{1}, int64_t{0}),
          sexp(int64_t{15}, int64_t{10}, "xjtbl_sip"),
          sexp(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
          sexp(int64_t{60}, int64_t{11}),
          sexp(int64_t{0}, "xjta_sip"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{7}, int64_t{50}),
          sexp(int64_t{0}, "xjtd_sip"),
          sexp(int64_t{4}, int64_t{0}, int64_t{15}),
          sexp(int64_t{0}, int64_t{50}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        ),
        sexp(sexp("xjtbl_sip", "xjta_sip", "xjtd_sip"))
      ),
      sexp(
        "xfn_sip_leaf",
        int64_t{0},
        int64_t{0},
        true,
        sexp(
          sexp(int64_t{0}, "xfn_sip_leaf"),
          sexp(int64_t{4}, int64_t{1}, int64_t{0}),
          sexp(int64_t{15}, int64_t{10}, "xjtbl_sip_leaf"),
          sexp(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
          sexp(int64_t{60}, int64_t{11}),
          sexp(int64_t{0}, "xjta_sip_leaf"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        ),
        sexp(sexp("xjtbl_sip_leaf", "xjta_sip_leaf"))
      )
    )
  );
}

/// Change one byte without changing layout, to distinguish content failures from parse failures.
// local
[[nodiscard]] std::string xav_sip_test_flip(std::string s, int64_t i) {
  return al_cat(al_sub(s, int64_t{0}, i), al_bytes_byte((al_at(s, i) ^ int64_t{1})), al_sub(s, al_fx_add(i, int64_t{1}), al_len(s)));
}

/// Exercise exact binding even when all files still have valid PT_LOAD headers.
// local
// effects: (!fs !exec)
[[nodiscard]] std::string xav_sip_test_binding(std::string elf, auto dump, std::string comp, std::string td) {
  const auto text = xav_elf_bind_form(xav_sip_test_flip(elf, int64_t{192}), dump, comp, td);
  const auto data = xav_elf_bind_form(
    xav_sip_test_flip(elf, al_fx_sub(al_len(elf), int64_t{8})),
    dump,
    comp,
    td
  );
  const auto dead = xav_elf_bind_form(elf, xav_sip_test_dead_dump(), comp, td);
  const auto first_table = xav_elf_bind_form(
    xav_sip_test_flip(elf, al_fx_sub(al_len(elf), int64_t{24})),
    dump,
    comp,
    td
  );
  if (!(al_equal(text, "ELF text differs from re-encoded MIR"))) {
    return al_cat("text mutation: ", text);
  } else if (!(al_equal(data, "ELF jump-table data differs from the MIR manifest"))) {
    return al_cat("second table mutation: ", data);
  } else if (!(al_equal(first_table, "ELF jump-table data differs from the MIR manifest"))) {
    return al_cat("first table mutation: ", first_table);
  } else if (al_string_find(dead, "unreachable instruction", int64_t{0}) < int64_t{0}) {
    return al_cat("unreachable gadget block: ", dead);
  } else if (al_equal(xav_elf_bind_bytes(xav_sip_test_flip(elf, int64_t{128}), elf), "")) {
    return "accepted a modified PT_LOAD offset";
  } else if (al_equal(xav_elf_bind_bytes(al_cat(elf, "extra"), elf), "")) {
    return "accepted trailing file bytes";
  } else if (al_equal(xav_elf_bind_bytes(xav_sip_test_flip(elf, int64_t{176}), elf), "")) {
    return "accepted modified padding";
  } else {
    return xav_elf_bind_form(elf, dump, comp, td);
  }
}

/// The caller relies on the callee's checked return ABI. A local frame address must not reach its rax.
// local
[[nodiscard]] std::vector<AlVal> xav_sip_test_return_dump() {
  return sexp(
    al_sym("xa-air-mir-dump"),
    "return-test",
    nullptr,
    nullptr,
    sexp(
      sexp(
        "xfn_sip_caller",
        int64_t{0},
        int64_t{0},
        true,
        sexp(
          sexp(int64_t{0}, "xfn_sip_caller"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{9}, "xfn_sip_bad_result"),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        ),
        nullptr
      ),
      sexp(
        "xfn_sip_bad_result",
        int64_t{0},
        int64_t{0},
        true,
        sexp(
          sexp(int64_t{0}, "xfn_sip_bad_result"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{14}, int64_t{0}, int64_t{5}, int64_t{-8}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        ),
        nullptr
      )
    )
  );
}

/// An unrestricted user argument cannot serve as the count of a staged runtime frame window.
// local
[[nodiscard]] std::vector<AlVal> xav_sip_test_count_dump(bool bounded) {
  const auto body = al_append(al_append(sexp(
    sexp(int64_t{0}, "xfn_sip_count"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{1}),
    sexp(int64_t{12}, int64_t{4}, int64_t{8}),
    sexp(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7})
  ), al_if(bounded, [&]() { return sexp(sexp(int64_t{31}, int64_t{7}, int64_t{1})); }, [&]() { return nullptr; })), sexp(
    sexp(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{9}, "rt_b_vec"),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  ));
  return std::vector<AlVal>{
    al_sym("xa-air-mir-dump"),
    "count-test",
    nullptr,
    nullptr,
    al_list(
      sexp(
        "xfn_sip_forward_count",
        int64_t{0},
        int64_t{0},
        true,
        sexp(
          sexp(int64_t{0}, "xfn_sip_forward_count"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{9}, "xfn_sip_count"),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        ),
        nullptr
      ),
      al_list("xfn_sip_count", int64_t{1}, int64_t{0}, true, body, nullptr)
    ),
  };
}

/// A block no control path reaches is checked for opcode and label bounds only, so its bytes must never be bound.
// local
[[nodiscard]] std::vector<AlVal> xav_sip_test_dead_dump() {
  return sexp(
    al_sym("xa-air-mir-dump"),
    "dead-test",
    nullptr,
    nullptr,
    sexp(
      sexp(
        "xfn_sip_dead",
        int64_t{0},
        int64_t{0},
        true,
        sexp(
          sexp(int64_t{0}, "xfn_sip_dead"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, ".Lsip_dead"),
          sexp(int64_t{4}, int64_t{0}, int64_t{4198408}),
          sexp(int64_t{3}, int64_t{0}, int64_t{0}, int64_t{1}),
          sexp(int64_t{4}, int64_t{11}, int64_t{4194496}),
          sexp(int64_t{60}, int64_t{11}),
          sexp(int64_t{71}, int64_t{208}, int64_t{0}),
          sexp(int64_t{21})
        ),
        nullptr
      )
    )
  );
}

/// Require a negative to fail at the intended verifier check, not an unrelated shape or encoder error.
// local
[[nodiscard]] std::string xav_sip_test_mir_err(auto dump, std::string diagnostic) {
  const auto [ok, msg, _af, _mf, _mi] = xav_verify_air_form_rt(dump, xav_make_rt_tables_opts(true));
  if ((!al_truthy(ok)) && (al_string_find(msg, diagnostic, int64_t{0}) >= int64_t{0})) {
    return "";
  } else {
    return al_cat("expected ", diagnostic, ": ", msg);
  }
}

/// A checked build must compile the stock code: `-O2 --verify-ir` takes the stock `-O2` inline plan, so a module whose
/// private helpers that plan inlines yields the stock ELF byte for byte.
// local
// effects: (!fs !exec)
[[nodiscard]] std::string xav_sip_verify_ir_parity(std::string comp, std::string td) {
  const auto src = xav_path_join(td, "vir-parity.aln");
  const auto stock = xav_path_join(td, "vir-parity-o2");
  const auto checked = xav_path_join(td, "vir-parity-checked");
  [[maybe_unused]] const auto _w = al_write_file(src, al_cat("(def- sq ((x i64)) -> i64 (* x x))\n", "(def- add3 ((a i64) (b i64) (c i64)) -> i64 (+ a (+ b c)))\n", "(def main () -> i64 (add3 (sq 3) (sq 4) 5))\n"));
  const auto r1 = al_sys_exec(al_list(
    comp,
    "--call",
    "xa-compile-air-m4b-elf-o2",
    "--aln-file-arg",
    src,
    "--out-elf",
    stock
  ), "");
  const auto r2 = al_sys_exec(al_list(
    comp,
    "--call",
    "xa-compile-air-elf-verified",
    "--aln-file-arg",
    src,
    "--args",
    "(\"all\" t nil t t nil nil nil nil)",
    "--out-elf",
    checked,
    "--",
    "--verify-ir"
  ), "");
  if (!(al_head(r1) == int64_t{0})) {
    return al_cat("stock -O2 build: ", al_nth(int64_t{2}, r1));
  } else if (!(al_head(r2) == int64_t{0})) {
    return al_cat("--verify-ir -O2 build: ", al_nth(int64_t{2}, r2));
  } else if (!(al_equal(al_read_file(stock), al_read_file(checked)))) {
    return "the --verify-ir -O2 ELF differs from the stock -O2 ELF";
  } else {
    return "";
  }
}

/// Each final x86-64 IR case is `(args-tail expected-output-prefix)`: a guarded function passes, while a lost entry
/// stack guard, a dangling local label and a compile result without frame facts are rejected.
// local
[[nodiscard]] std::vector<AlVal> xav_sip_final_ir_cases() {
  const auto g = "(70 11 504) (22 4 11) (5 \"be\" \"rt_sb_stack_err\")";
  const auto facts = " (0 0 0 full (nil 0 nil 0))";
  const auto fail = "\"Post-peephole IR check failed in f: ";
  return std::vector<AlVal>{
    al_list(al_cat("((0 \"xfn_f\") ", g, " (4 0 7) (21))", facts), "nil"),
    al_list(
      al_cat("((0 \"xfn_f\") (4 0 7) (21))", facts),
      al_cat(fail, "missing entry stack guard")
    ),
    al_list(
      al_cat("((0 \"xfn_f\") ", g, " (7 77) (21))", facts),
      al_cat(fail, "undefined local numeric label: 77")
    ),
    al_list(
      al_cat("((0 \"xfn_f\") ", g, " (4 0 7) (21)) (0 0 0 full)"),
      al_cat(fail, "no post-emission frame facts")
    ),
  };
}

/// Run the final (post-peephole) x86-64 IR check that checked builds apply to every user function; "" when each case
/// prints its expected result.
// local
// effects: !exec
[[nodiscard]] std::string xav_sip_final_ir_loop(std::string comp, std::vector<AlVal> cases) {
  if (al_list_empty(cases)) {
    return "";
  } else {
    const auto c = al_head(cases);
    const auto r = al_sys_exec(al_list(
      comp,
      "--call",
      "xa-be-x64-final-ir-err",
      "--args",
      al_cat("(\"f\" ", al_head(c), ")")
    ), "");
    const auto out = al_nth(int64_t{1}, r);
    if ((al_head(r) == int64_t{0}) && al_string_eq_at(out, int64_t{0}, al_nth(int64_t{1}, c))) {
      return xav_sip_final_ir_loop(comp, al_tail(cases));
    } else {
      return al_cat("final x86-64 IR check, expected ", al_nth(int64_t{1}, c), ": ", out, al_nth(int64_t{2}, r));
    }
  }
}

/// Generate the candidate with independent ordered relocations, then test strict MIR and full-image binding.
// effects: (!fs !exec)
[[nodiscard]] std::string xav_sip_selftest(std::string comp, std::string td) {
  const auto dump = xav_sip_test_dump();
  const auto fns = al_nth(int64_t{4}, dump);
  const auto code = al_cons(sexp(int64_t{0}, "_start"), al_append(al_nth(int64_t{4}, al_head(fns)), al_nth(int64_t{4}, al_head(al_tail(fns)))));
  const auto data = sexp(
    sexp(int64_t{0}, "xjtbl_sip"),
    sexp(int64_t{47}, "xjta_sip"),
    sexp(int64_t{47}, "xjtd_sip"),
    sexp(int64_t{0}, "xjtbl_sip_leaf"),
    sexp(int64_t{47}, "xjta_sip_leaf")
  );
  const auto out = xav_path_join(td, "elf-bind-fixture");
  const auto err_ret = xav_sip_test_mir_err(
    xav_sip_test_return_dump(),
    "frame pointer passed in rax to <return>"
  );
  const auto err_count = xav_sip_test_mir_err(xav_sip_test_count_dump(false), "staged-array count in rdi");
  const auto err_final = xav_sip_final_ir_loop(comp, xav_sip_final_ir_cases());
  const auto err_parity = xav_sip_verify_ir_parity(comp, td);
  if (!(al_equal(err_ret, ""))) {
    return err_ret;
  } else if (!(al_equal(err_count, ""))) {
    return err_count;
  } else if (!(al_equal(err_final, ""))) {
    return err_final;
  } else if (!(al_equal(err_parity, ""))) {
    return err_parity;
  } else {
    const auto [ok_count, msg_count, _af, _mf, _mi] = xav_verify_air_form_rt(xav_sip_test_count_dump(true), xav_make_rt_tables_opts(true));
    if (!al_truthy(ok_count)) {
      return al_cat("bounded dynamic staged count: ", msg_count);
    } else {
      const auto [ok, msg] = xav_elf_encode(comp, td, code, data, out);
      if (al_truthy(ok)) {
        return xav_sip_test_binding(al_read_file(out), dump, comp, td);
      } else {
        return msg;
      }
    }
  }
}

/// Additional positive vector-scratch cases: compiled Wave 311 `rax` buffer reload shape and `ubnd <= 2` half proof.
[[nodiscard]] std::vector<AlVal> xav_pol_pos_vscr_ext_cases() {
  return std::vector<AlVal>{
    al_list(
      "vscr-pos-fma-ret-reload",
      true,
      xav_pol_dump(
        "xfn_vscrep1",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_vscrep1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{32}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{1}, int64_t{6}, int64_t{0}),
          al_list(int64_t{97}, int64_t{0}, int64_t{6}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      )
    ),
    al_list(
      "vscr-pos-f16w-ubnd2",
      true,
      xav_pol_dump(
        "xfn_vscrep2",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_vscrep2"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{32}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{10}, int64_t{6}, int64_t{2}),
          al_list(int64_t{5}, "ae", int64_t{1}),
          al_list(int64_t{9}, "rt_f16_widen_v"),
          al_list(int64_t{0}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      )
    ),
    al_list(
      "ext-bytes-pos-strict-unpriv-builtins",
      true,
      xav_pol_dump(
        "xfn_ebpos1",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_ebpos1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_ext_bytes_len"),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{0}),
          al_list(int64_t{9}, "rt_ext_bytes_u8_at"),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_mut_bytes_len"),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{0}),
          al_list(int64_t{4}, int64_t{2}, int64_t{0}),
          al_list(int64_t{9}, "rt_mut_bytes_set_u8"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      )
    ),
    al_list(
      "ext-bytes-pos-ffi-wrap-and-handle-tier-a",
      nullptr,
      xav_pol_dump(
        "xfn_ebpos2",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_ebpos2"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_ffi_ext_bytes_wrap"),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_ffi_handle_new"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      )
    ),
    al_list(
      "ubnd-pos-cmp-jne-fallthrough-staged-err",
      true,
      xav_pol_dump(
        "xfn_jne_ub1",
        int64_t{1},
        al_list(
          al_list(int64_t{0}, "xfn_jne_ub1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{10}, int64_t{7}, int64_t{1}),
          al_list(int64_t{5}, "ne", int64_t{1}),
          al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{9}, "rt_b_error"),
          al_list(int64_t{0}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      )
    ),
  };
}

/// Additional negative vector-scratch cases: returned `rax` frame provenance (retaddr/saved-rbp/escape), full 48/32B
/// input-lane raw & R2-03 `'adr` checks, `'clob` spill overlap, `ubnd <= 3` half bound, and TC `rsi` under `ubnd <= 2`.
[[nodiscard]] std::vector<AlVal> xav_pol_neg_vscr_ext_cases() {
  return std::vector<AlVal>{
    al_list(
      "vscr-neg-fma-ret-rax-retaddr",
      true,
      xav_pol_dump(
        "xfn_vscren1",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_vscren1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{32}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{1}, int64_t{4702111234474983745LL}),
          al_list(int64_t{3}, int64_t{0}, int64_t{72}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "overlaps protected frame header/retaddr"
    ),
    al_list(
      "vscr-neg-fma-ret-rax-savedrbp",
      true,
      xav_pol_dump(
        "xfn_vscren2",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_vscren2"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{32}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{1}, int64_t{4702111234474983745LL}),
          al_list(int64_t{3}, int64_t{0}, int64_t{64}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "overlaps protected frame header/retaddr"
    ),
    al_list(
      "vscr-neg-fma-ret-rax-escape",
      true,
      xav_pol_dump(
        "xfn_vscren3",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_vscren3"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{32}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "frame-derived address"
    ),
    al_list(
      "vscr-neg-f16w-ret-rax-retaddr",
      true,
      xav_pol_dump(
        "xfn_vscren4",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_vscren4"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{163}, int64_t{6}, int64_t{6}),
          al_list(int64_t{9}, "rt_f16_widen_v"),
          al_list(int64_t{4}, int64_t{1}, int64_t{4702111234474983745LL}),
          al_list(int64_t{3}, int64_t{0}, int64_t{40}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "overlaps protected frame header/retaddr"
    ),
    al_list(
      "vscr-neg-fma-uninit-input",
      true,
      xav_pol_dump(
        "xfn_vscren5",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_vscren5"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "vector scratch footprint [rbp-64..-16) is not pre-initialized raw scratch for rt_fma_soft_v2f64"
    ),
    al_list(
      "vscr-neg-narrow-uninit-input",
      true,
      xav_pol_dump(
        "xfn_vscren6",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_vscren6"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{48}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-48}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{9}, "rt_f16_narrow_v"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "vector scratch footprint [rbp-48..-16) is not pre-initialized raw scratch for rt_f16_narrow_v"
    ),
    al_list(
      "vscr-neg-fma-heap-ptr-input",
      true,
      xav_pol_dump(
        "xfn_vscren7h",
        int64_t{1},
        al_list(
          al_list(int64_t{0}, "xfn_vscren7h"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{96}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-80}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{32}, int64_t{0}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "vector scratch footprint [rbp-80..-32) is not pre-initialized raw scratch for rt_fma_soft_v2f64"
    ),
    al_list(
      "vscr-neg-fma-adr-input",
      true,
      xav_pol_dump(
        "xfn_vscren7",
        int64_t{1},
        al_list(
          al_list(int64_t{0}, "xfn_vscren7"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{96}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-80}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{32}, int64_t{0}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "reads an address spill into unmarked raw output for rt_fma_soft_v2f64"
    ),
    al_list(
      "vscr-neg-f16w-adr-input",
      true,
      xav_pol_dump(
        "xfn_vscren8",
        int64_t{1},
        al_list(
          al_list(int64_t{0}, "xfn_vscren8"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-48}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
          al_list(int64_t{4}, int64_t{6}, int64_t{1}),
          al_list(int64_t{9}, "rt_f16_widen_v"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "reads an address spill into unmarked raw output for rt_f16_widen_v"
    ),
    al_list(
      "vscr-neg-fma-clob-overlap",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_vscren9a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_vscren9a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{64}),
              al_list(int64_t{9}, "xfn_vscren9b"),
              al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
              al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
              al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
              al_list(int64_t{98}, int64_t{7}, int64_t{32}, int64_t{0}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
              al_list(int64_t{9}, "rt_fma_soft_v2f64"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_vscren9b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_vscren9b"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      "overlaps call-clobbered spill slot for rt_fma_soft_v2f64"
    ),
    al_list(
      "vscr-neg-f16w-half-ubnd3",
      true,
      xav_pol_dump(
        "xfn_vscren10",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_vscren10"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{32}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{10}, int64_t{6}, int64_t{3}),
          al_list(int64_t{5}, "ae", int64_t{1}),
          al_list(int64_t{9}, "rt_f16_widen_v"),
          al_list(int64_t{0}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
    ),
    al_list(
      "vscr-neg-f16w-half-tc-ubnd2",
      true,
      xav_pol_dump(
        "xfn_vscren11",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_vscren11"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{32}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{70}, int64_t{6}, int64_t{0}),
          al_list(int64_t{10}, int64_t{6}, int64_t{2}),
          al_list(int64_t{5}, "ae", int64_t{1}),
          al_list(int64_t{9}, "rt_f16_widen_v"),
          al_list(int64_t{0}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "thread-context pointer passed in rsi to rt_f16_widen_v"
    ),
    al_list(
      "ext-bytes-neg-internal-resolve-denied",
      nullptr,
      xav_pol_dump(
        "xfn_ebneg1",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_ebneg1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_ext_bytes_resolve"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "non-user-callable runtime routine: rt_ext_bytes_resolve"
    ),
    al_list(
      "mut-bytes-neg-internal-resolve-denied",
      nullptr,
      xav_pol_dump(
        "xfn_ebneg2",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_ebneg2"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_mut_bytes_resolve"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "non-user-callable runtime routine: rt_mut_bytes_resolve"
    ),
    al_list(
      "ext-bytes-neg-ffi-wrap-strict-unpriv",
      true,
      xav_pol_dump(
        "xfn_ebneg3",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_ebneg3"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_ffi_ext_bytes_wrap"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_ext_bytes_wrap"
    ),
    al_list(
      "ext-bytes-neg-ffi-handle-strict-unpriv",
      true,
      xav_pol_dump(
        "xfn_ebneg4",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_ebneg4"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_ffi_handle_new"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_handle_new"
    ),
    al_list(
      "ext-bytes-neg-f32-dot-u-raw-rax-gc-slot",
      true,
      xav_pol_dump(
        "xfn_ebneg5",
        int64_t{1},
        al_list(
          al_list(int64_t{0}, "xfn_ebneg5"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{0}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{4}, int64_t{1}, int64_t{0}),
          al_list(int64_t{9}, "rt_ext_bytes_f32_dot_at_u"),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
  };
}

/// Direct unit checks for vector-scratch CFI memory taint (`cfm`), helper arity/use-mask, and unframed end overlap.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_run_vscr_unit_tests() {
  const auto st_cfi = xav_amir_st_cfi(
    xav_amir_mk_st(
      int64_t{-72},
      int64_t{0},
      int64_t{3},
      int64_t{4096},
      int64_t{0},
      int64_t{1515543125},
      int64_t{0},
      nullptr,
      int64_t{0},
      int64_t{0},
      al_put(AlMap{}, int64_t{7}, int64_t{-72}),
      AlMap{},
      int64_t{0},
      int64_t{0}
    ),
    int64_t{0},
    int64_t{0},
    nullptr
  );
  const auto st_unf = xav_amir_mk_st(
    int64_t{-64},
    int64_t{0},
    int64_t{0},
    int64_t{4096},
    int64_t{0},
    int64_t{1515543125},
    int64_t{0},
    nullptr,
    int64_t{0},
    int64_t{0},
    al_put(AlMap{}, int64_t{7}, int64_t{-16}),
    AlMap{},
    int64_t{0},
    int64_t{0}
  );
  const auto unf_err = xav_amir_vec_scratch_err(st_unf, int64_t{48}, "rt_fma_soft_v2f64", "u_vscr", int64_t{0});
  const auto [_a, _b, m1, _e] = xav_amir_cfi_words(
    al_list(int64_t{9}, "rt_fma_soft_v2f64"),
    nullptr,
    st_cfi,
    int64_t{0},
    int64_t{0},
    int64_t{1515543125},
    AlMap{},
    AlMap{}
  );
  if (((xav_cfm_get(m1, int64_t{-72}) & int64_t{1}) == int64_t{0}) ||
    ((xav_cfm_get(m1, int64_t{-64}) & int64_t{1}) == int64_t{0})) {
    return std::make_tuple(nullptr, "vscr unit failed: xav-amir-cfi-words did not taint [buf, buf+16) in cfm");
  } else if (!((xav_amir_rt_arity("rt_fma_soft_v2f64") == int64_t{1}) &&
    (xav_amir_rt_arity("rt_fma_soft_v4f32") == int64_t{1}) &&
    (xav_amir_rt_arity("rt_f16_narrow_v") == int64_t{1}) &&
    (xav_amir_rt_arity("rt_f16_widen_v") == int64_t{2}) &&
    (xav_amir_rt_use_mask("rt_fma_soft_v2f64") == int64_t{128}) &&
    (xav_amir_rt_use_mask("rt_f16_widen_v") == int64_t{192}))) {
    return std::make_tuple(nullptr, "vscr unit failed: vector scratch helper arity/use-mask mismatch");
  } else if (!(al_truthy(xav_str_contains_p(
    unf_err,
    "unframed vector scratch buffer overlaps saved rbp/caller frame"
  )))) {
    return std::make_tuple(nullptr, al_cat("vscr unit failed: unframed end overlap check missed: ", unf_err));
  } else {
    return std::make_tuple(true, nullptr);
  }
}

/// Negatives (R159) on catch-handler lanes: x1..x7 are dead at a handler (whatever this function, the thrower or the
/// unwinder left there) and x10 holds the live outer record after rt_unwind_return; only the verified multi-value
/// receive (entry marker == x29 and entry count > lane, the marker and count unchanged since entry, the lane untouched
/// and the other csel source plain) revives a lane.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r159_cases() {
  const auto un = "store through unknown-offset frame/TC pointer x";
  const auto es = "forbidden store escaping TC/frame/stack pointer to memory";
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r159-lane-x1-link",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15901",
        sexp(
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{29}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_car")
        ),
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{4096}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{1}, int64_t{8})
        )
      ),
      al_cat("xfn_r15901@38: ", un, "1")
    ),
    al_list(
      "a64-neg-r159-lane-x3-trap",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15902",
        sexp(
          sexp(al_sym("ldr-x"), int64_t{3}, int64_t{29}, int64_t{0}),
          sexp(al_sym("cbz"), int64_t{4}, "rt_prim_oob")
        ),
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{4096}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{3}, int64_t{8})
        )
      ),
      al_cat("xfn_r15902@38: ", un, "3")
    ),
    al_list(
      "a64-neg-r159-lane-x7-tc",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15903",
        sexp(sexp(al_sym("mov-rr"), int64_t{7}, int64_t{28}), sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{7}, int64_t{496})
        )
      ),
      al_cat("xfn_r15903@38: ", un, "7")
    ),
    al_list(
      "a64-neg-r159-lane-x1-outer-record",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15904",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{1}, int64_t{24})
        )
      ),
      al_cat("xfn_r15904@37: ", un, "1")
    ),
    al_list(
      "a64-neg-r159-lane-x2-popped-record",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15905",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{24})
        )
      ),
      al_cat("xfn_r15905@37: ", un, "2")
    ),
    al_list(
      "a64-neg-r159-x10-prev-link",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15906",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{10}, int64_t{24})
        )
      ),
      al_cat("xfn_r15906@37: ", un, "10")
    ),
    al_list(
      "a64-neg-r159-lane-clean-pre-throw",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15907",
        sexp(
          sexp(al_sym("movz"), int64_t{3}, int64_t{5}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_car")
        ),
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{3}, int64_t{0})
        )
      ),
      al_cat("xfn_r15907@38: ", un, "3")
    ),
    al_list(
      "a64-neg-r159-lane-stored",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15908",
        sexp(
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_car")
        ),
        sexp(sexp(al_sym("str-x"), int64_t{5}, int64_t{0}, int64_t{0}))
      ),
      al_cat("xfn_r15908@37: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-marker-stored",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15909",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        xav_a64_r159_recv(
          sexp(
            sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
            sexp(al_sym("movz"), int64_t{17}, int64_t{8}, int64_t{0}),
            sexp(al_sym("str-x"), int64_t{17}, int64_t{28}, int64_t{216})
          ),
          sexp(
            sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
            sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
            sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
            sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0})
          )
        )
      ),
      al_cat("xfn_r15909@45: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-nzcv0",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15910",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        xav_a64_r159_recv(
          {},
          sexp(
            sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{0}, "eq"),
            sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
            sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
            sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0})
          )
        )
      ),
      al_cat("xfn_r15910@42: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-lane-above-count",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15911",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        xav_a64_r159_recv(
          {},
          sexp(
            sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
            sexp(al_sym("csel"), int64_t{2}, int64_t{2}, int64_t{16}, "gt"),
            sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
            sexp(al_sym("str-x"), int64_t{2}, int64_t{0}, int64_t{0})
          )
        )
      ),
      al_cat("xfn_r15911@42: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-flags-clobbered",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15912",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        xav_a64_r159_recv(
          {},
          sexp(
            sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
            sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
            sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
            sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
            sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0})
          )
        )
      ),
      al_cat("xfn_r15912@43: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-flags-subs",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15932",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        xav_a64_r159_recv(
          {},
          sexp(
            sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
            sexp(al_sym("subs-i"), int64_t{12}, int64_t{12}, int64_t{0}),
            sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
            sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
            sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0})
          )
        )
      ),
      al_cat("xfn_r15932@43: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-count-forged",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15913",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          sexp(al_sym("movz"), int64_t{17}, int64_t{8}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
          sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0})
        )
      ),
      al_cat("xfn_r15913@43: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-marker-forged",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15914",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{216}),
          sexp(al_sym("ldr-x"), int64_t{17}, int64_t{28}, int64_t{216}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
          sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0})
        )
      ),
      al_cat("xfn_r15914@43: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-count-unchecked-marker",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15915",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("ldr-x"), int64_t{17}, int64_t{28}, int64_t{216}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{1}),
          sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0})
        )
      ),
      al_cat("xfn_r15915@41: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-marker-mismatch-edge",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15916",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
          sexp(al_sym("bcond"), "eq", ".Lk"),
          sexp(al_sym("ldr-x"), int64_t{17}, int64_t{28}, int64_t{216}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{1}),
          sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lk"),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224})
        )
      ),
      al_cat("xfn_r15916@43: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-mkok-other-flags",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15933",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
          sexp(al_sym("bcond"), "ne", ".Lk"),
          sexp(al_sym("ldr-x"), int64_t{17}, int64_t{28}, int64_t{216}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{1}),
          sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lk"),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224})
        )
      ),
      al_cat("xfn_r15933@42: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-lane-overwritten",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15917",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        xav_a64_r159_recv(
          sexp(sexp(al_sym("add-i"), int64_t{1}, int64_t{29}, int64_t{0})),
          sexp(
            sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
            sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
            sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
            sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0})
          )
        )
      ),
      al_cat("xfn_r15917@43: ", es)
    ),
    al_list(
      "a64-neg-r159-recv-else-pointer",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15918",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        xav_a64_r159_recv(
          {},
          sexp(
            sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
            sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{29}, "gt"),
            sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
            sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0})
          )
        )
      ),
      al_cat("xfn_r15918@42: ", es)
    ),
  };
}

/// Negatives (R159) on deliveries and trap edges: x0 handed to rt_unwind_return (branch, call or conditional branch) and
/// x0..x7 at an inline catch unwind tail may not be frame, stack, TC or catch pointers, a trap edge carries this
/// function's own x0 (an address, the handler label the catch-enter sequence leaves there, or a forged closure word),
/// static addresses in x8..x27 and the FP/SIMD registers stay tainted across the unwind, and a dead lane is no closure.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r159_cases_b() {
  const auto un = "store through unknown-offset frame/TC pointer x";
  const auto sa = "forbidden store through static code/data label address x";
  const auto dv = "catch-return value x0 is a frame/stack/TC pointer";
  const auto cc = "closure dispatcher rt_call_clo called with an unverified closure value in x0";
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r159-deliver-b",
      true,
      xav_a64_dump(
        "xfn_r15919",
        sexp(
          sexp(al_sym("lbl"), "xfn_r15919"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("b"), "rt_unwind_return")
        )
      ),
      al_cat("xfn_r15919@4: ", dv)
    ),
    al_list(
      "a64-neg-r159-deliver-bl",
      true,
      xav_a64_dump(
        "xfn_r15920",
        sexp(
          sexp(al_sym("lbl"), "xfn_r15920"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{28}),
          sexp(al_sym("bl"), "rt_unwind_return"),
          sexp(al_sym("brk"), int64_t{0})
        )
      ),
      al_cat("xfn_r15920@4: ", dv)
    ),
    al_list(
      "a64-neg-r159-deliver-cbz",
      true,
      xav_a64_dump(
        "xfn_r15921",
        sexp(
          sexp(al_sym("lbl"), "xfn_r15921"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{29}, int64_t{0}),
          sexp(al_sym("cbz"), int64_t{4}, "rt_unwind_return"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      al_cat("xfn_r15921@4: ", dv)
    ),
    al_list(
      "a64-neg-r159-deliver-tail-lane",
      true,
      xav_a64_dump(
        "xfn_r15922",
        sexp(
          sexp(al_sym("lbl"), "xfn_r15922"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{3}, int64_t{29}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{9}, "rt_unwind_return"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{8}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldp-off"), int64_t{29}, int64_t{16}, int64_t{9}, int64_t{1}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
          sexp(al_sym("br"), int64_t{16})
        )
      ),
      "xfn_r15922@13: catch unwind tail delivers a frame/stack/TC pointer in x3"
    ),
    al_list(
      "a64-neg-r159-trap-call-x0-label",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15934",
        sexp(sexp(al_sym("adr-lbl"), int64_t{0}, ".Lj"), sexp(al_sym("bl"), "rt_unwind_return")),
        sexp(
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0})
        )
      ),
      al_cat("xfn_r15934@38: ", sa, "0")
    ),
    al_list(
      "a64-neg-r159-trap-x0-frame",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15923",
        sexp(
          sexp(al_sym("add-i"), int64_t{0}, int64_t{29}, int64_t{0}),
          sexp(al_sym("cbz"), int64_t{4}, "rt_prim_oob"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0})
        ),
        sexp(
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{8})
        )
      ),
      al_cat("xfn_r15923@39: ", un, "0")
    ),
    al_list(
      "a64-neg-r159-trap-x0-handler-label",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15924",
        sexp(sexp(al_sym("cbz"), int64_t{4}, "rt_prim_oob")),
        sexp(
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0})
        )
      ),
      al_cat("xfn_r15924@37: ", sa, "0")
    ),
    al_list(
      "a64-neg-r159-sa-x11-call",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15925",
        sexp(sexp(al_sym("adr-lbl"), int64_t{11}, ".Lj"), sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{11}, int64_t{0})
        )
      ),
      al_cat("xfn_r15925@38: ", sa, "11")
    ),
    al_list(
      "a64-neg-r159-sa-x17-trap",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15926",
        sexp(
          sexp(al_sym("adr-lbl"), int64_t{17}, ".Lj"),
          sexp(al_sym("cbz"), int64_t{4}, "rt_prim_oob")
        ),
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{0})
        )
      ),
      al_cat("xfn_r15926@38: ", sa, "17")
    ),
    al_list(
      "a64-neg-r159-sa-x10-trap",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15927",
        sexp(sexp(al_sym("adr-lbl"), int64_t{10}, ".Lj"), sexp(al_sym("b"), "rt_prim_oob")),
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{10}, int64_t{0})
        )
      ),
      al_cat("xfn_r15927@38: ", sa, "10")
    ),
    al_list(
      "a64-neg-r159-sa-x8-call",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15928",
        sexp(sexp(al_sym("adr-lbl"), int64_t{8}, ".Lj"), sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{8}, int64_t{0})
        )
      ),
      al_cat("xfn_r15928@38: ", sa, "8")
    ),
    al_list(
      "a64-neg-r159-sa-d0-call",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15929",
        sexp(
          sexp(al_sym("adr-lbl"), int64_t{11}, ".Lj"),
          sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{11}),
          sexp(al_sym("bl"), "rt_b_car")
        ),
        sexp(
          sexp(al_sym("fmov-xd"), int64_t{12}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{12}, int64_t{0})
        )
      ),
      al_cat("xfn_r15929@40: ", sa, "12")
    ),
    al_list(
      "a64-neg-r159-lane-forged-closure",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15930",
        sexp(
          sexp(al_sym("movz"), int64_t{3}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{3}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("bl"), "rt_b_car")
        ),
        sexp(
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("bl"), "rt_call_clo")
        )
      ),
      al_cat("xfn_r15930@40: ", cc)
    ),
    al_list(
      "a64-neg-r159-trap-x0-forged-closure",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r15931",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("cbz"), int64_t{4}, "rt_prim_oob"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0})
        ),
        sexp(
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("bl"), "rt_call_clo")
        )
      ),
      al_cat("xfn_r15931@40: ", cc)
    ),
  };
}

/// The compiled multi-value receive head (load the count and the marker, compare the marker with x29, load the tagged nil)
/// after `pre`, followed by the lane selects `lanes`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r159_recv(std::vector<AlVal> pre, std::vector<AlVal> lanes) {
  return al_append(pre, al_append(sexp(
    sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
    sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0})
  ), lanes));
}

/// Positives (R159): compiled multi-value receives revive the lanes they check (the cascade with skipped lanes and a
/// csel into another register, the branching form for nine or more values) as plain values a handler may also dispatch
/// as closures, pre-throw pointers in lanes and x10 stay harmless when the receive replaces them, and checked deliveries
/// (nil to rt_unwind_return, clean mv tail lanes) pass.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r159_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-pos-r159-recv-skipped-lanes",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159p1",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{2}, int64_t{4}, "gt"),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{3}, int64_t{4}, "gt"),
          sexp(al_sym("csel"), int64_t{3}, int64_t{3}, int64_t{16}, "gt"),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{4}, int64_t{4}, "gt"),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{5}, int64_t{4}, "gt"),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{6}, int64_t{4}, "gt"),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{7}, int64_t{4}, "gt"),
          sexp(al_sym("csel"), int64_t{20}, int64_t{7}, int64_t{16}, "gt"),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
          sexp(al_sym("stp-off"), int64_t{3}, int64_t{20}, int64_t{0}, int64_t{0})
        )
      )
    ),
    al_list(
      "a64-pos-r159-recv-branching",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159p2",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
          sexp(al_sym("bcond"), "ne", ".Lsng"),
          sexp(al_sym("ldr-x"), int64_t{17}, int64_t{28}, int64_t{216}),
          sexp(al_sym("stur-x"), int64_t{17}, int64_t{29}, int64_t{-64}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{1}),
          sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{2}),
          sexp(al_sym("csel"), int64_t{2}, int64_t{2}, int64_t{16}, "gt"),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{2}, int64_t{0}, int64_t{0}),
          sexp(al_sym("b"), ".Ldn"),
          sexp(al_sym("lbl"), ".Lsng"),
          sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{3}, int64_t{3}, int64_t{0}, int64_t{0}),
          sexp(al_sym("lbl"), ".Ldn"),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224})
        )
      )
    ),
    al_list(
      "a64-pos-r159-recv-replaces-ptrs",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159p3",
        sexp(
          sexp(al_sym("ldr-x"), int64_t{3}, int64_t{29}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{10}, int64_t{29}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_car")
        ),
        sexp(
          sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
          sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{2}, int64_t{4}, "gt"),
          sexp(al_sym("csel"), int64_t{2}, int64_t{2}, int64_t{16}, "gt"),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
          sexp(al_sym("mov-rr"), int64_t{3}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{2}, int64_t{3}, int64_t{0})
        )
      )
    ),
    al_list(
      "a64-pos-r159-deliver-nil",
      true,
      xav_a64_dump(
        "xfn_r159p4",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159p4"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
          sexp(al_sym("b"), "rt_unwind_return")
        )
      )
    ),
    al_list(
      "a64-pos-r159-deliver-tail",
      true,
      xav_a64_dump(
        "xfn_r159p5",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159p5"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{2}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{9}, "rt_unwind_return"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{8}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldp-off"), int64_t{29}, int64_t{16}, int64_t{9}, int64_t{1}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
          sexp(al_sym("br"), int64_t{16})
        )
      )
    ),
    al_list(
      "a64-pos-r159-recv-closure",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159p7",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        xav_a64_r159_recv(
          {},
          sexp(
            sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
            sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
            sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
            sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
            sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
            sexp(al_sym("bl"), "rt_call_clo")
          )
        )
      )
    ),
    al_list(
      "a64-pos-r159-sa-overwritten",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159p6",
        sexp(sexp(al_sym("adr-lbl"), int64_t{11}, ".Lj"), sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{0})
        )
      )
    ),
  };
}

/// Negative AArch64 fixtures (R191): staged-array window bounds/provenance/unwritten/dead-spill checks for variadic
/// `rt_b_vec`/`rt_b_list`/`rt_b_funcall` and `rt_call_clo`, `rt_tail_guard` variadic rejection, and frame/stack/TC
/// pointer argument checks on `rt_*`, user calls and indirect closure calls (`blr`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191_staged_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191-vec-saved-fp",
      true,
      xav_a64_dump(
        "xfn_r191_01",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_01"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
          sexp(al_sym("bl"), "rt_b_vec"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "staged-array footprint [-16..0) overlaps saved x29/x30 or caller frame for rt_b_vec"
    ),
    al_list(
      "a64-neg-r191-vec-tc-base",
      true,
      xav_a64_dump(
        "xfn_r191_02",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_02"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{28}),
          sexp(al_sym("bl"), "rt_b_vec"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "staged-array base in x1 is not a tracked own-stack pointer for rt_b_vec"
    ),
    al_list(
      "a64-neg-r191-list-dead-spill",
      true,
      xav_a64_dump(
        "xfn_r191_03",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_03"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("bl"), "rt_b_null"),
          sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_list"),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "staged-array footprint [-32..-24) contains dead scratch spill for rt_b_list"
    ),
    al_list(
      "a64-neg-r191-vec-oob-cnt",
      true,
      xav_a64_dump(
        "xfn_r191_04",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_04"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{10}, int64_t{7}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{10}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{100}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_vec"),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "staged-array footprint [-32..768) overlaps saved x29/x30 or caller frame for rt_b_vec"
    ),
    al_list(
      "a64-neg-r191-vec-unbounded-cnt",
      true,
      xav_a64_dump(
        "xfn_r191_05",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_05"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{10}, int64_t{7}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{10}, int64_t{31}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_vec"),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "staged-array count in x0 has no proven upper bound for rt_b_vec"
    ),
    al_list(
      "a64-neg-r191-vec-unwritten-slot",
      true,
      xav_a64_dump(
        "xfn_r191_06",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_06"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{10}, int64_t{7}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{10}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_vec"),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "staged-array footprint [-32..-16) contains unwritten stack bytes for rt_b_vec"
    ),
    al_list(
      "a64-neg-r191-vec-forged-base",
      true,
      xav_a64_dump(
        "xfn_r191_07",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_07"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{64}, int64_t{1}),
          sexp(al_sym("bl"), "rt_b_vec"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "staged-array base in x1 is not a tracked own-stack pointer for rt_b_vec"
    ),
    al_list(
      "a64-neg-r191-vec-tail-guard",
      true,
      xav_a64_dump(
        "xfn_r191_08",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_08"),
          sexp(al_sym("adr-lbl"), int64_t{10}, "rt_b_vec"),
          sexp(al_sym("movz"), int64_t{11}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("b"), "rt_tail_guard")
        )
      ),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ),
    al_list(
      "a64-neg-r191-call-clo-bad-argv",
      true,
      xav_a64_dump(
        "xfn_r191_09",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_09"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{2}, int64_t{29}),
          sexp(al_sym("bl"), "rt_call_clo"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "staged-array footprint [-16..0) overlaps saved x29/x30 or caller frame for rt_call_clo"
    ),
    al_list(
      "a64-neg-r191-funcall-oob-argc",
      true,
      xav_a64_dump(
        "xfn_r191_10",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_10"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{10}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_funcall"),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "staged-array footprint [-32..48) overlaps saved x29/x30 or caller frame for rt_b_funcall"
    ),
    al_list(
      "a64-neg-r191-cons-x29-arg",
      true,
      xav_a64_dump(
        "xfn_r191_11",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_11"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{29}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "frame/stack/TC pointer passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191-user-call-x29",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191_12a",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191_12a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{29}),
              sexp(al_sym("bl"), "xfn_r191_12b"),
              sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{8}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r191_12b",
            int64_t{0},
            int64_t{0},
            nullptr,
            sexp(sexp(al_sym("lbl"), "xfn_r191_12b"), sexp(al_sym("ret")))
          )
        )
      ),
      "frame/stack/TC pointer passed in x0 to xfn_r191_12b"
    ),
    al_list(
      "a64-neg-r191-blr-x29-arg",
      true,
      xav_a64_dump(
        "xfn_r191_13",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_13"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{29}),
          sexp(al_sym("blr"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "frame/stack/TC pointer passed in x0 to closure call blr"
    ),
  };
}

/// Negative AArch64 fixtures (R191): unwritten stack byte reads (`sub-i`, stale re-lower, partial write over-read,
/// one-arm CFG join, FP/SIMD unwritten load, `tbz` oracle) and saved `x30` return-address leak.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191_unwritten_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191-unwritten-u01",
      true,
      xav_a64_dump(
        "xfn_r191_21",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_21"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "read of unwritten stack bytes [-32..-24)"
    ),
    al_list(
      "a64-neg-r191-unwritten-tbz",
      true,
      xav_a64_dump(
        "xfn_r191_22",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_22"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{10}, int64_t{31}, int64_t{0}),
          sexp(al_sym("tbz"), int64_t{10}, int64_t{12}, ".L0"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
          sexp(al_sym("b"), ".L1"),
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("lbl"), ".L1"),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "read of unwritten stack bytes [-32..-24)"
    ),
    al_list(
      "a64-neg-r191-stale-relower",
      true,
      xav_a64_dump(
        "xfn_r191_23",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_23"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("bl"), "rt_b_null"),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "read of unwritten stack bytes [-32..-24)"
    ),
    al_list(
      "a64-neg-r191-partial-overread",
      true,
      xav_a64_dump(
        "xfn_r191_24",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_24"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-b"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "read of unwritten stack bytes [-32..-24)"
    ),
    al_list(
      "a64-neg-r191-join-unwritten",
      true,
      xav_a64_dump(
        "xfn_r191_25",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_25"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("cbz"), int64_t{0}, ".Lm"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{8}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lm"),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "read of unwritten stack bytes [-32..-24)"
    ),
    al_list(
      "a64-neg-r191-saved-x30-return",
      true,
      xav_a64_dump(
        "xfn_r191_26",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_26"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{29}, int64_t{8}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "ret returns a frame/stack/TC pointer in x0"
    ),
    al_list(
      "a64-neg-r191-fp-unwritten-load",
      true,
      xav_a64_dump(
        "xfn_r191_27",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191_27"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-d"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "read of unwritten stack bytes [-32..-24)"
    ),
  };
}

/// Positive AArch64 fixtures (R191 / R191b): valid staged `rt_b_vec`, zero-arg `rt_b_list`, exact partial write+read,
/// 1-arg user call with dead `x1`, `return-val` arena-unwind save/restore bracket with dead `x2`, inter-procedural
/// 1-arg callee chain, catch-handler self-call, verified MV receive after SV call, and arity-1 guarded closure `blr`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r191_pos_cases() {
  const auto cbw = al_list(
    "xfn_r191b_cb1",
    int64_t{0},
    int64_t{0},
    nullptr,
    sexp(
      sexp(al_sym("lbl"), "xfn_r191b_cb1"),
      sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{8}),
      sexp(al_sym("ret"))
    )
  );
  return std::vector<AlVal>{
    al_list(
      "a64-pos-r191-vec-staged-valid",
      true,
      xav_a64_dump(
        "xfn_r191p1",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191p1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{10}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{10}, int64_t{10}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_vec"),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r191-list-zero-cnt",
      true,
      xav_a64_dump(
        "xfn_r191p2",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191p2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_list"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r191-partial-write-read",
      true,
      xav_a64_dump(
        "xfn_r191p3",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191p3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{10}, int64_t{42}, int64_t{0}),
          sexp(al_sym("str-b"), int64_t{10}, int64_t{31}, int64_t{0}),
          sexp(al_sym("ldr-b"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r191-user-call-dead-x1",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191p4a",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191p4a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("bl"), "xfn_r191p4b"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r191p4b",
            int64_t{0},
            int64_t{0},
            nullptr,
            sexp(sexp(al_sym("lbl"), "xfn_r191p4b"), sexp(al_sym("ret")))
          )
        )
      )
    ),
    al_list(
      "a64-pos-r191b-catch-ret-arena-unwind-x2",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191bp5a",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191bp5a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{2}, int64_t{29}),
              sexp(al_sym("bl"), "xfn_r191bp5b"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r191bp5b",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191bp5b"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("tbnz"), int64_t{0}, int64_t{63}, ".Luw"),
              sexp(al_sym("add-i"), int64_t{1}, int64_t{0}, int64_t{8}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Luw"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{16}, int64_t{0}),
              sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
              sexp(al_sym("cbz"), int64_t{9}, "rt_unwind_return"),
              sexp(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{15}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{4056}),
              sexp(al_sym("cbz"), int64_t{16}, ".Lgo"),
              sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("stp-pre"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("stp-pre"), int64_t{4}, int64_t{5}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("stp-pre"), int64_t{6}, int64_t{7}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("stp-pre"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("ldr-x"), int64_t{0}, int64_t{9}, int64_t{8}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{9}),
              sexp(al_sym("bl"), "rt_arena_unwind_to"),
              sexp(al_sym("ldp-post"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ldp-post"), int64_t{6}, int64_t{7}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ldp-post"), int64_t{4}, int64_t{5}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ldp-post"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ldp-post"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{2}),
              sexp(al_sym("lbl"), ".Lgo"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{8}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
              sexp(al_sym("ldp-off"), int64_t{29}, int64_t{16}, int64_t{9}, int64_t{1}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
              sexp(al_sym("br"), int64_t{16})
            )
          )
        )
      )
    ),
    al_list(
      "a64-pos-r191b-interproc-callee-chain",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191bp6a",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191bp6a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("bl"), "xfn_r191bp6b"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r191bp6b",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191bp6b"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_r191b_cb1"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          cbw
        )
      )
    ),
    al_list(
      "a64-pos-r191b-mv-revive-after-sv-call",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191bp7a",
            int64_t{0},
            int64_t{32},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191bp7a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("movz"), int64_t{10}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{10}, int64_t{31}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
              sexp(al_sym("bl"), "rt_b_string_append"),
              sexp(al_sym("bl"), "xfn_r191bp7m"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_r191b_cb1"),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r191bp7m",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191bp7m"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{16}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          cbw
        )
      )
    ),
    al_list(
      "a64-pos-r191b-blr-guarded-arity1",
      true,
      xav_a64_dump(
        "xfn_r191bp8",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191bp8"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{12}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{1}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
          sexp(al_sym("mov-rr"), int64_t{2}, int64_t{29}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("blr"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r191c-cd-own-spill-reload",
      true,
      xav_a64_dump(
        "xfn_r191cp1",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191cp1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("stur-x"), int64_t{11}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("movz"), int64_t{11}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{11}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r191c-mv-fwd-tail-call",
      true,
      xav_a64_dump(
        "xfn_r191cp2",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191cp2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
          sexp(al_sym("bl"), "rt_call_clo"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
          sexp(al_sym("bcond"), "ne", ".Ld"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          sexp(al_sym("lbl"), ".Ld"),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r191c-rmv-valid-pair",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-o2",
        nullptr,
        sexp(
          al_sym("air-module"),
          al_sym("module"),
          sexp(al_sym("attrs"), al_sym("target-independent")),
          sexp(
            al_sym("func"),
            al_sym("rmv_pair"),
            sexp(
              sexp(al_sym("a"), al_sym("val"), sexp(al_sym("fix"))),
              sexp(al_sym("b"), al_sym("val"), sexp(al_sym("fix")))
            ),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), al_sym("raw-mv"), al_sym("closed-world")),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              sexp(
                sexp(al_sym("a"), al_sym("val"), sexp(al_sym("fix"))),
                sexp(al_sym("b"), al_sym("val"), sexp(al_sym("fix")))
              ),
              sexp(al_sym("ret"), al_sym("a"), al_sym("b"))
            )
          ),
          sexp(
            al_sym("func"),
            al_sym("main"),
            nullptr,
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(al_sym("attrs"), al_sym("loop-opt")),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(
                al_sym("="),
                sexp(al_sym("v0"), al_sym("val")),
                sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("="),
                sexp(al_sym("v1"), al_sym("val")),
                sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{2}))
              ),
              sexp(
                al_sym("="),
                sexp(sexp(al_sym("r0"), al_sym("val")), sexp(al_sym("r1"), al_sym("val"))),
                sexp(
                  al_sym("call"),
                  sexp(al_sym("sym"), al_sym("rmv_pair")),
                  al_sym("v0"),
                  al_sym("v1")
                ),
                sexp(al_sym("attr"), al_sym("mv-exact"), true),
                sexp(
                  al_sym("attr"),
                  al_sym("abi"),
                  sexp(
                    sexp(al_sym("raw-mv")),
                    sexp(al_sym("params"), "val", "val"),
                    sexp(al_sym("rets"), "val", "val")
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("r1"))
            )
          )
        ),
        al_list(
          al_list(
            "xfn_r191cp3a",
            int64_t{0},
            int64_t{0},
            nullptr,
            sexp(sexp(al_sym("lbl"), "xfn_r191cp3a"), sexp(al_sym("ret"))),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "rmv_pair"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          al_list(
            "xfn_r191cp3b",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191cp3b"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{16}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191cp3a"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "main"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(al_sym("layout")),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      )
    ),
  };
}

/// Negative AArch64 fixtures (R191b / R287-1): call-clobbered-dead (`cd-m`, slot 33) laundering across `bl`/`blr`
/// for `x0..x15` (`e-caller-saved-x3-cons`, `e-x30-ret`, `e-store-heap`, `e-rt-launder-cons`, `bound-x1`/`x15`,
/// TC/FP store-base, load-base, `blr` roundtrip, closure-tail `br` forwarding, and stale MV `csel` revival).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191b_cd_cases() {
  const auto cbw = al_list(
    "xfn_r191b_w",
    int64_t{0},
    int64_t{0},
    nullptr,
    sexp(
      sexp(al_sym("lbl"), "xfn_r191b_w"),
      sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{1}, int64_t{16}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{2}, int64_t{24}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191b-cd-x3-cons",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191b_01",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_01"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191b_w"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_b_cons"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          cbw
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191b-cd-x30-ret",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191b_02",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_02"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("ldr-x"), int64_t{3}, int64_t{29}, int64_t{8}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191b_w"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          cbw
        )
      ),
      "ret returns a call-clobbered dead register in x0"
    ),
    al_list(
      "a64-neg-r191b-cd-store-heap",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191b_03",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_03"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{4}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191b_w"),
              sexp(al_sym("str-x"), int64_t{3}, int64_t{4}, int64_t{8}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          cbw
        )
      ),
      "forbidden store of call-clobbered dead register to memory"
    ),
    al_list(
      "a64-neg-r191b-cd-rt-launder",
      true,
      xav_a64_dump(
        "xfn_r191b_04",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191b_04"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191b-cd-bound-x1",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191b_05",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_05"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191b_w"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_b_cons"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          cbw
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191b-cd-bound-x15",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191b_06",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_06"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{15}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191b_w"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{15}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_b_cons"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          cbw
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191b-cd-store-base-tc",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191b_07",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_07"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{28}),
              sexp(al_sym("bl"), "xfn_r191b_w"),
              sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{2}, int64_t{1}, int64_t{504}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          cbw
        )
      ),
      "forbidden store through call-clobbered dead register x1"
    ),
    al_list(
      "a64-neg-r191b-cd-store-base-fp",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191b_08",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_08"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("bl"), "xfn_r191b_w"),
              sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{2}, int64_t{1}, int64_t{8}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          cbw
        )
      ),
      "forbidden store through call-clobbered dead register x1"
    ),
    al_list(
      "a64-neg-r191b-cd-load-base",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191b_09",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_09"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("bl"), "xfn_r191b_w"),
              sexp(al_sym("ldr-x"), int64_t{0}, int64_t{1}, int64_t{8}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          cbw
        )
      ),
      "memory load through call-clobbered dead register x1"
    ),
    al_list(
      "a64-neg-r191b-cd-blr-x10",
      true,
      xav_a64_dump(
        "xfn_r191b_10",
        sexp(
          sexp(al_sym("lbl"), "xfn_r191b_10"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
          sexp(al_sym("mov-rr"), int64_t{10}, int64_t{29}),
          sexp(al_sym("blr"), int64_t{16}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{10}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191b-clo-tail-br-x1",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191b_11a",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_11a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("bl"), "xfn_r191b_11b"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r191b_11b",
            int64_t{0},
            int64_t{0},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_11b"),
              sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lx"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
              sexp(al_sym("br"), int64_t{16}),
              sexp(al_sym("lbl"), ".Lx"),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "frame/stack/TC pointer passed in x1 to xfn_r191b_11b"
    ),
    al_list(
      "a64-neg-r191b-cd-stale-mv-revive",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r191b_12a",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_12a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_r191b_12m"),
              sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191b_w"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{3}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{3}, int64_t{3}, int64_t{16}, "gt"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_b_cons"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r191b_12m",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_r191b_12m"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{16}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{24}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{32}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{4}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          cbw
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
  };
}

/// Negative AArch64 fixtures (R191c part A): stale-marker MV revival, non-x28 TC-copy count publication, unverified MV
/// pub/dead-lane pub, `raw-mv` param/lane/tailcall bypasses, inline catch-unwind TC-copy count, `blr` DLV bypass, and
/// catch-handler sticky bit-31 reload leaks.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191c_cases_a() {
  const auto nop = al_list(
    "xfn_r191c_nop",
    int64_t{0},
    int64_t{0},
    nullptr,
    sexp(
      sexp(al_sym("lbl"), "xfn_r191c_nop"),
      sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  const auto mk_hdl = [=](std::string nm, std::vector<AlVal> hbody) -> std::vector<AlVal> {
    return std::vector<AlVal>{
      al_sym("xa-air-a64-mir-dump"),
      "a64-test",
      nullptr,
      nullptr,
      al_list(
        al_list(
          nm,
          int64_t{0},
          int64_t{32},
          true,
          al_append(sexp(
            sexp(al_sym("lbl"), "xfn_c"),
            sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
            sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
            sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{144}),
            sexp(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
            sexp(al_sym("stp-off"), int64_t{22}, int64_t{21}, int64_t{29}, int64_t{-5}),
            sexp(al_sym("stp-off"), int64_t{24}, int64_t{23}, int64_t{29}, int64_t{-7}),
            sexp(al_sym("stur-x"), int64_t{25}, int64_t{29}, int64_t{-72}),
            sexp(al_sym("stp-d-off"), int64_t{9}, int64_t{8}, int64_t{29}, int64_t{-11}),
            sexp(al_sym("stp-d-off"), int64_t{11}, int64_t{10}, int64_t{29}, int64_t{-13}),
            sexp(al_sym("stp-d-off"), int64_t{13}, int64_t{12}, int64_t{29}, int64_t{-15}),
            sexp(al_sym("stp-d-off"), int64_t{15}, int64_t{14}, int64_t{29}, int64_t{-17}),
            sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
            sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
            sexp(al_sym("bl"), "xfn_r191c_nop"),
            sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
            sexp(al_sym("stp-pre"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{-2}),
            sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
            sexp(al_sym("cbz"), int64_t{1}, ".Li"),
            sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{32}),
            sexp(al_sym("add-i12"), int64_t{0}, int64_t{28}, int64_t{15}),
            sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1952}),
            sexp(al_sym("cmp-r"), int64_t{2}, int64_t{0}),
            sexp(al_sym("bcond"), "cs", ".Lf"),
            sexp(al_sym("b"), ".Lg"),
            sexp(al_sym("lbl"), ".Li"),
            sexp(al_sym("add-i12"), int64_t{2}, int64_t{28}, int64_t{2}),
            sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{512}),
            sexp(al_sym("lbl"), ".Lg"),
            sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
            sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
            sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{16}),
            sexp(al_sym("adr-lbl"), int64_t{0}, ".Lh"),
            sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{24}),
            sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208}),
            sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
            sexp(al_sym("bl"), "rt_b_car"),
            sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{208}),
            sexp(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{0}),
            sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
            sexp(al_sym("b"), ".Lj"),
            sexp(al_sym("lbl"), ".Lh")
          ), al_append(hbody, sexp(
            sexp(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
            sexp(al_sym("ldp-off"), int64_t{22}, int64_t{21}, int64_t{29}, int64_t{-5}),
            sexp(al_sym("ldp-off"), int64_t{24}, int64_t{23}, int64_t{29}, int64_t{-7}),
            sexp(al_sym("ldur-x"), int64_t{25}, int64_t{29}, int64_t{-72}),
            sexp(al_sym("ldp-d-off"), int64_t{9}, int64_t{8}, int64_t{29}, int64_t{-11}),
            sexp(al_sym("ldp-d-off"), int64_t{11}, int64_t{10}, int64_t{29}, int64_t{-13}),
            sexp(al_sym("ldp-d-off"), int64_t{13}, int64_t{12}, int64_t{29}, int64_t{-15}),
            sexp(al_sym("ldp-d-off"), int64_t{15}, int64_t{14}, int64_t{29}, int64_t{-17}),
            sexp(al_sym("lbl"), ".Lj"),
            sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
            sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
            sexp(al_sym("ret")),
            sexp(al_sym("lbl"), ".Lf"),
            sexp(al_sym("bl"), "rt_err_catch_depth"),
            sexp(al_sym("brk"), int64_t{0})
          )))
        ),
        nop
      ),
    };
  };
  const auto mk_rmv = [=](std::vector<AlVal> p_tys, std::vector<AlVal> callee_ins, std::vector<AlVal> caller_ins) -> std::vector<AlVal> {
    return std::vector<AlVal>{
      al_sym("xa-air-a64-mir-dump"),
      "a64-o2",
      nullptr,
      al_list(
        al_sym("air-module"),
        al_sym("module"),
        sexp(al_sym("attrs"), al_sym("target-independent")),
        al_list(
          al_sym("func"),
          al_sym("rmv_fn"),
          p_tys,
          al_sym("->"),
          sexp(al_sym("val"), al_sym("val")),
          sexp(al_sym("attrs"), al_sym("raw-mv"), al_sym("closed-world")),
          al_list(
            al_sym("block"),
            al_sym("entry"),
            p_tys,
            sexp(
              al_sym("="),
              sexp(al_sym("v0"), al_sym("val")),
              sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("="),
              sexp(al_sym("v1"), al_sym("val")),
              sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{2}))
            ),
            sexp(al_sym("ret"), al_sym("v0"), al_sym("v1"))
          )
        ),
        sexp(
          al_sym("func"),
          al_sym("main"),
          nullptr,
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("loop-opt")),
          sexp(
            al_sym("block"),
            al_sym("entry"),
            nullptr,
            sexp(
              al_sym("="),
              sexp(al_sym("v0"), al_sym("val")),
              sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{0}))
            ),
            sexp(al_sym("ret"), al_sym("v0"))
          )
        )
      ),
      al_list(
        al_list(
          "xfn_rmv_c",
          int64_t{0},
          int64_t{16},
          nullptr,
          al_cons(sexp(al_sym("lbl"), "xfn_rmv_c"), callee_ins),
          nullptr,
          al_list(
            al_sym("ev"),
            int64_t{1},
            sexp(al_sym("air-fn"), "rmv_fn"),
            al_list(
              al_sym("tier2-v1"),
              al_list(
                al_sym("sig"),
                al_cons(al_sym("params"), al_if((xav_list_len(p_tys) == int64_t{1}), [&]() { return sexp(al_sym("val")); }, [&]() { return sexp(al_sym("val"), al_sym("val")); })),
                sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                sexp(al_sym("raw-mv"))
              ),
              [&]() -> AlVal {
                if (xav_list_len(p_tys) == int64_t{1}) {
                  return sexp(al_sym("layout"), sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}));
                } else {
                  return sexp(
                    al_sym("layout"),
                    sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                    sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                  );
                }
              }(),
              int64_t{0},
              int64_t{0},
              sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
              sexp(al_sym("calls"))
            )
          )
        ),
        al_list(
          "xfn_rmv_m",
          int64_t{0},
          int64_t{16},
          nullptr,
          al_cons(sexp(al_sym("lbl"), "xfn_rmv_m"), caller_ins),
          nullptr,
          sexp(
            al_sym("ev"),
            int64_t{1},
            sexp(al_sym("air-fn"), "main"),
            sexp(
              al_sym("tier2-v1"),
              sexp(
                al_sym("sig"),
                sexp(al_sym("params")),
                sexp(al_sym("rets"), al_sym("val")),
                al_sym("legacy")
              ),
              sexp(al_sym("layout")),
              int64_t{0},
              int64_t{0},
              sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
              sexp(al_sym("calls"))
            )
          )
        )
      ),
    };
  };
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191c-stale-marker-same-depth",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c01m",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c01m"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_c01f1"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_c01f2"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_c01f1",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c01f1"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_c01g"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_c01g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c01g"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_c01f2",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c01f2"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191c_nop"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{3}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{3}, int64_t{3}, int64_t{16}, "gt"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_b_cons"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          nop
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-root-entry-mv-revive",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c02",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c02"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191c_nop"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{3}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{3}, int64_t{3}, int64_t{16}, "gt"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_b_cons"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          nop
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-callee-count-tc-copy",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c03",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c03"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_c03p"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{3}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{3}, int64_t{3}, int64_t{16}, "gt"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_b_cons"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_c03p",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c03p"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{5}, int64_t{28}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{5}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
    ),
    al_list(
      "a64-neg-r191c-unverified-mv-pub-ret",
      true,
      xav_a64_dump(
        "xfn_c04",
        sexp(
          sexp(al_sym("lbl"), "xfn_c04"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "ret returns after unverified multi-value marker [x28 + 224] publication"
    ),
    al_list(
      "a64-neg-r191c-mv-pub-dead-lane",
      true,
      xav_a64_dump(
        "xfn_c05",
        sexp(
          sexp(al_sym("lbl"), "xfn_c05"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{4}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "ret returns a call-clobbered dead register in x1"
    ),
    al_list(
      "a64-neg-r191c-rmv-x29-param-exploit",
      true,
      mk_rmv(sexp(
        sexp(al_sym("a"), al_sym("val"), sexp(al_sym("fix"))),
        sexp(al_sym("b"), al_sym("val"), sexp(al_sym("fix")))
      ), sexp(sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}), sexp(al_sym("ret"))), sexp(
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
        sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
        sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
        sexp(al_sym("bl"), "xfn_rmv_c"),
        sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
        sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
        sexp(al_sym("bl"), "rt_b_cons"),
        sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        sexp(al_sym("ret"))
      )),
      "frame/stack/TC pointer passed in x1 to xfn_rmv_c"
    ),
    al_list(
      "a64-neg-r191c-rmv-cd-dead-param",
      true,
      mk_rmv(sexp(
        sexp(al_sym("a"), al_sym("val"), sexp(al_sym("fix"))),
        sexp(al_sym("b"), al_sym("val"), sexp(al_sym("fix")))
      ), sexp(sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}), sexp(al_sym("ret"))), sexp(
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
        sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
        sexp(al_sym("bl"), "rt_b_car"),
        sexp(al_sym("bl"), "xfn_rmv_c"),
        sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        sexp(al_sym("ret"))
      )),
      "call-clobbered dead register passed in x1 to xfn_rmv_c"
    ),
    al_list(
      "a64-neg-r191c-rmv-pointer-lane1",
      true,
      mk_rmv(sexp(sexp(al_sym("a"), al_sym("val"), sexp(al_sym("fix")))), sexp(
        sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
        sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
        sexp(al_sym("ret"))
      ), sexp(
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
        sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
        sexp(al_sym("bl"), "xfn_rmv_c"),
        sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        sexp(al_sym("ret"))
      )),
      "ret returns a frame/stack/TC pointer in x1"
    ),
    al_list(
      "a64-neg-r191c-rmv-tailcall-legacy",
      true,
      mk_rmv(sexp(sexp(al_sym("a"), al_sym("val"), sexp(al_sym("fix")))), sexp(sexp(al_sym("b"), "xfn_rmv_m")), sexp(sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}), sexp(al_sym("ret")))),
      "raw-mv function tail-transfers to target xfn_rmv_m that does not return all required GPR lanes"
    ),
    al_list(
      "a64-neg-r191c-catch-tail-tc-copy-cnt8",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c06",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c06"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191c_nop"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
              sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
              sexp(al_sym("cbz"), int64_t{9}, "rt_unwind_return"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("mov-rr"), int64_t{12}, int64_t{28}),
              sexp(al_sym("movz"), int64_t{13}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{13}, int64_t{12}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{8}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
              sexp(al_sym("ldp-off"), int64_t{29}, int64_t{16}, int64_t{9}, int64_t{1}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
              sexp(al_sym("br"), int64_t{16})
            )
          ),
          nop
        )
      ),
      "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
    ),
    al_list(
      "a64-neg-r191c-catch-tail-tcplus8-cnt8",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c07",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c07"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191c_nop"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
              sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
              sexp(al_sym("cbz"), int64_t{9}, "rt_unwind_return"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("add-i"), int64_t{12}, int64_t{28}, int64_t{8}),
              sexp(al_sym("movz"), int64_t{13}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{13}, int64_t{12}, int64_t{208}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{8}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
              sexp(al_sym("ldp-off"), int64_t{29}, int64_t{16}, int64_t{9}, int64_t{1}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
              sexp(al_sym("br"), int64_t{16})
            )
          ),
          nop
        )
      ),
      "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
    ),
    al_list(
      "a64-neg-r191c-blr-dlv-x1-arity2",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c08",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c08"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_r191c_nop"),
              sexp(al_sym("and-bm"), int64_t{17}, int64_t{19}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lx"),
              sexp(al_sym("ldur-x"), int64_t{17}, int64_t{19}, int64_t{12}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{2}),
              sexp(al_sym("bcond"), "ne", ".Lx"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{19}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("lbl"), ".Lx"),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          nop
        )
      ),
      "frame/stack/TC pointer passed in x1 to closure call blr"
    ),
    al_list(
      "a64-neg-r191c-blr-dlv-dead-mv-load",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c09",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c09"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_r191c_nop"),
              sexp(al_sym("and-bm"), int64_t{17}, int64_t{19}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lx"),
              sexp(al_sym("ldur-x"), int64_t{17}, int64_t{19}, int64_t{12}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{2}),
              sexp(al_sym("bcond"), "ne", ".Lx"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{19}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("lbl"), ".Lx"),
              sexp(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Ld"),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ret"))
            )
          ),
          nop
        )
      ),
      "frame/stack/TC pointer passed in x1 to closure call blr"
    ),
    al_list(
      "a64-neg-r191c-handler-reload-bit8-ldr",
      true,
      mk_hdl("xfn_c", sexp(
        sexp(al_sym("ldr-x"), int64_t{4}, int64_t{31}, int64_t{8}),
        sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}),
        sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
        sexp(al_sym("bl"), "rt_b_cons")
      )),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-handler-reload-bit8-ldp",
      true,
      mk_hdl("xfn_c", sexp(
        sexp(al_sym("ldp-off"), int64_t{5}, int64_t{4}, int64_t{31}, int64_t{0}),
        sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}),
        sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
        sexp(al_sym("bl"), "rt_b_cons")
      )),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-handler-reload-bit8-fp",
      true,
      mk_hdl("xfn_c", sexp(
        sexp(al_sym("ldr-d"), int64_t{0}, int64_t{31}, int64_t{8}),
        sexp(al_sym("fmov-xd"), int64_t{4}, int64_t{0}),
        sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}),
        sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
        sexp(al_sym("bl"), "rt_b_cons")
      )),
      "call-clobbered dead register escapes into an FP/SIMD register"
    ),
  };
}

/// Negative AArch64 fixtures (R191c part B): callee-planted pointers in x1..x15, non-argument entry registers x8..x18,
/// `rt_tail_guard` argument forwarding (`x0..x7`), and `x30` (LR) leaks.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191c_cases_b() {
  const auto nop = al_list(
    "xfn_r191c_n2",
    int64_t{0},
    int64_t{0},
    nullptr,
    sexp(
      sexp(al_sym("lbl"), "xfn_r191c_n2"),
      sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  const auto rd = al_list(
    "xfn_r191c_rd",
    int64_t{0},
    int64_t{32},
    true,
    sexp(
      sexp(al_sym("lbl"), "xfn_r191c_rd"),
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
      sexp(al_sym("bl"), "rt_b_cons"),
      sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      sexp(al_sym("ret"))
    )
  );
  const auto mk_f1 = [=](std::string nm, int64_t reg, std::vector<AlVal> src_ins) -> std::vector<AlVal> {
    return std::vector<AlVal>{
      al_sym("xa-air-a64-mir-dump"),
      "a64-test",
      nullptr,
      nullptr,
      al_list(
        al_list(
          nm,
          int64_t{0},
          int64_t{32},
          true,
          al_list(
            al_list(al_sym("lbl"), nm),
            sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
            sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
            al_list(al_sym("movz"), reg, int64_t{0}, int64_t{0}),
            sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
            sexp(al_sym("bl"), "xfn_c_lk"),
            al_list(al_sym("mov-rr"), int64_t{0}, reg),
            sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
            sexp(al_sym("bl"), "rt_b_cons"),
            sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
            sexp(al_sym("ret"))
          )
        ),
        al_list(
          "xfn_c_lk",
          int64_t{0},
          int64_t{32},
          true,
          al_list(
            sexp(al_sym("lbl"), "xfn_c_lk"),
            src_ins,
            sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
            sexp(al_sym("ret"))
          )
        )
      ),
    };
  };
  const auto mk_f2 = [=](std::string nm, int64_t reg) -> std::vector<AlVal> {
    return std::vector<AlVal>{
      al_sym("xa-air-a64-mir-dump"),
      "a64-test",
      nullptr,
      nullptr,
      al_list(
        al_list(
          nm,
          int64_t{0},
          int64_t{32},
          true,
          al_list(
            al_list(al_sym("lbl"), nm),
            sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
            sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
            al_list(al_sym("mov-rr"), reg, int64_t{29}),
            sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
            sexp(al_sym("bl"), "xfn_c_r2"),
            sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
            sexp(al_sym("ret"))
          )
        ),
        al_list(
          "xfn_c_r2",
          int64_t{0},
          int64_t{32},
          true,
          al_list(
            sexp(al_sym("lbl"), "xfn_c_r2"),
            sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
            sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
            al_list(al_sym("mov-rr"), int64_t{0}, reg),
            sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
            sexp(al_sym("bl"), "rt_b_cons"),
            sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
            sexp(al_sym("ret"))
          )
        )
      ),
    };
  };
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191c-callee-x29-in-x3",
      true,
      mk_f1("xfn_c10", int64_t{3}, sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29})),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-callee-sp-in-x3",
      true,
      mk_f1("xfn_c11", int64_t{3}, sexp(al_sym("mov-rr"), int64_t{3}, int64_t{31})),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-callee-tc-in-x3",
      true,
      mk_f1("xfn_c12", int64_t{3}, sexp(al_sym("add-i"), int64_t{3}, int64_t{28}, int64_t{0})),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-callee-x29-in-x8",
      true,
      mk_f1("xfn_c13", int64_t{8}, sexp(al_sym("mov-rr"), int64_t{8}, int64_t{29})),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-callee-x29-in-x15",
      true,
      mk_f1("xfn_c14", int64_t{15}, sexp(al_sym("mov-rr"), int64_t{15}, int64_t{29})),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-callee-x29-in-x1-ret",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c15",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c15"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_c15l"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_c15l",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c15l"),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "ret returns a call-clobbered dead register in x0"
    ),
    al_list(
      "a64-neg-r191c-callee-x29-in-x3-store",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c16",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c16"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_c16l"),
              sexp(al_sym("str-x"), int64_t{3}, int64_t{19}, int64_t{8}),
              sexp(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_c16l",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c16l"),
              sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store of call-clobbered dead register to memory"
    ),
    al_list(
      "a64-neg-r191c-entry-x8-cons",
      true,
      mk_f2("xfn_c17", int64_t{8}),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-entry-x10-cons",
      true,
      mk_f2("xfn_c18", int64_t{10}),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-entry-x15-cons",
      true,
      mk_f2("xfn_c19", int64_t{15}),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-root-entry-x18-cons",
      true,
      xav_a64_dump(
        "xfn_c20",
        sexp(
          sexp(al_sym("lbl"), "xfn_c20"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{18}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-tailguard-x29",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c21",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c21"),
              sexp(al_sym("adr-lbl"), int64_t{10}, "xfn_r191c_rd"),
              sexp(al_sym("movz"), int64_t{11}, int64_t{1}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{29}),
              sexp(al_sym("b"), "rt_tail_guard")
            )
          ),
          rd
        )
      ),
      "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
    ),
    al_list(
      "a64-neg-r191c-tailguard-sp",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c22",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c22"),
              sexp(al_sym("adr-lbl"), int64_t{10}, "xfn_r191c_rd"),
              sexp(al_sym("movz"), int64_t{11}, int64_t{1}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
              sexp(al_sym("b"), "rt_tail_guard")
            )
          ),
          rd
        )
      ),
      "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
    ),
    al_list(
      "a64-neg-r191c-tailguard-tc",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c23",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c23"),
              sexp(al_sym("adr-lbl"), int64_t{10}, "xfn_r191c_rd"),
              sexp(al_sym("movz"), int64_t{11}, int64_t{1}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{28}),
              sexp(al_sym("b"), "rt_tail_guard")
            )
          ),
          rd
        )
      ),
      "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
    ),
    al_list(
      "a64-neg-r191c-tailguard-bl-x29",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c24",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c24"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl"), int64_t{10}, "xfn_r191c_rd"),
              sexp(al_sym("movz"), int64_t{11}, int64_t{1}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{29}),
              sexp(al_sym("bl"), "rt_tail_guard"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          rd
        )
      ),
      "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
    ),
    al_list(
      "a64-neg-r191c-tailguard-cd-dead-x0",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c25",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c25"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191c_n2"),
              sexp(al_sym("adr-lbl"), int64_t{10}, "xfn_r191c_rd"),
              sexp(al_sym("movz"), int64_t{11}, int64_t{1}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
              sexp(al_sym("bl"), "rt_tail_guard"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          rd,
          nop
        )
      ),
      "call-clobbered dead register passed in x0 to xfn_r191c_rd"
    ),
    al_list(
      "a64-neg-r191c-tailguard-clo-x1-x29",
      true,
      xav_a64_dump(
        "xfn_c26",
        sexp(
          sexp(al_sym("lbl"), "xfn_c26"),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{12}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{10}, int64_t{9}, int64_t{4}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
          sexp(al_sym("movz"), int64_t{11}, int64_t{2}, int64_t{0}),
          sexp(al_sym("b"), "rt_tail_guard"),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ret"))
        )
      ),
      "frame/stack/TC pointer passed in x1 to rt_tail_guard"
    ),
    al_list(
      "a64-neg-r191c-tailguard-clo-x1-sp",
      true,
      xav_a64_dump(
        "xfn_c27",
        sexp(
          sexp(al_sym("lbl"), "xfn_c27"),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{12}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{10}, int64_t{9}, int64_t{4}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{11}, int64_t{2}, int64_t{0}),
          sexp(al_sym("b"), "rt_tail_guard"),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ret"))
        )
      ),
      "frame/stack/TC pointer passed in x1 to rt_tail_guard"
    ),
    al_list(
      "a64-neg-r191c-x30-leaf-ret",
      true,
      xav_a64_dump(
        "xfn_c28",
        sexp(
          sexp(al_sym("lbl"), "xfn_c28"),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{30}),
          sexp(al_sym("ret"))
        )
      ),
      "ret returns a frame/stack/TC pointer in x0"
    ),
    al_list(
      "a64-neg-r191c-x30-direct-cons",
      true,
      xav_a64_dump(
        "xfn_c29",
        sexp(
          sexp(al_sym("lbl"), "xfn_c29"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{30}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "frame/stack/TC pointer passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-x30-across-call-cons",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c30",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c30"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{3}, int64_t{30}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191c_n2"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_b_cons"),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          nop
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191c-x30-after-bl-ret",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_c31",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_c31"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_r191c_n2"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{30}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          nop
        )
      ),
      "ret returns a frame/stack/TC pointer in x0"
    ),
  };
}

/// Negative x86-64 policy fixtures (R191 LOW-4): forged raw immediates to `rt_fatal_str`, `rt_b_format_sexp`, `rt_b_car`,
/// `rt_err_expects`, `rt_err_arity_clo` and `rt_err_i64_val` (both `call` and tail `jmp`).
[[nodiscard]] std::vector<AlVal> xav_pol_neg_r191_low4_cases() {
  return std::vector<AlVal>{
    al_list(
      "v2-neg-r191-tail-fatal-str",
      true,
      xav_pol_dump(
        "xfn_r191_31",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_r191_31"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4194306}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{7}, "rt_fatal_str")
        )
      ),
      "non-user-callable runtime routine: rt_fatal_str"
    ),
    al_list(
      "v2-neg-r191-tail-format-sexp",
      true,
      xav_pol_dump(
        "xfn_r191_32",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_r191_32"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4194306}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{7}, "rt_b_format_sexp")
        )
      ),
      "raw/unboxed value passed in rdi to rt_b_format_sexp"
    ),
    al_list(
      "v2-neg-r191-tail-car-raw",
      true,
      xav_pol_dump(
        "xfn_r191_33",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_r191_33"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4194306}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{7}, "rt_b_car")
        )
      ),
      "raw/unboxed value passed in rdi to rt_b_car"
    ),
    al_list(
      "v2-neg-r191-call-car-raw",
      true,
      xav_pol_dump(
        "xfn_r191_34",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_r191_34"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4194306}),
          al_list(int64_t{9}, "rt_b_car"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "raw/unboxed value passed in rdi to rt_b_car"
    ),
    al_list(
      "v2-neg-r191-err-expects-forged",
      true,
      xav_pol_dump(
        "xfn_r191_35",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_r191_35"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4194306}),
          al_list(int64_t{4}, int64_t{6}, int64_t{4194306}),
          al_list(int64_t{9}, "rt_err_expects")
        )
      ),
      "non-user-callable runtime routine: rt_err_expects"
    ),
    al_list(
      "v2-neg-r191-err-arity-clo-rsp",
      true,
      xav_pol_dump(
        "xfn_r191_36",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_r191_36"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{1}, int64_t{7}, int64_t{4}),
          al_list(int64_t{4}, int64_t{6}, int64_t{0}),
          al_list(int64_t{9}, "rt_err_arity_clo")
        )
      ),
      "non-user-callable runtime routine: rt_err_arity_clo"
    ),
    al_list(
      "v2-neg-r191-err-i64-val-raw",
      true,
      xav_pol_dump(
        "xfn_r191_37",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_r191_37"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4194309}),
          al_list(int64_t{9}, "rt_err_i64_val")
        )
      ),
      "raw/unboxed value passed in rdi to rt_err_i64_val"
    ),
  };
}

/// Negative AArch64 fixtures (R191d HIGH-1 & HIGH-2 & LOW-2/3): MV publication obligation stickiness across calls,
/// count re-stores, tail transfers, fps-without-fr relay, post-forward lane overwrites, unaligned `ldp-off` reloads of
/// own-stack `cd`-dead spills, FP stores to `[x28 + 224]`, and Tier A cross-unit dead-lane calls.
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191d_cases_a() {
  const auto pub = al_list(
    "xfn_d_pub",
    int64_t{0},
    int64_t{32},
    true,
    sexp(
      sexp(al_sym("lbl"), "xfn_d_pub"),
      sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{6}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
      sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
      sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
      sexp(al_sym("ret"))
    )
  );
  const auto pl = al_list(
    "xfn_d_pl",
    int64_t{0},
    int64_t{32},
    true,
    sexp(
      sexp(al_sym("lbl"), "xfn_d_pl"),
      sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
      sexp(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191d-mv-fps-nofr-relay",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d01",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d01"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("bl"), "xfn_d_pub"),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          pub
        )
      ),
      "call before frame pointer x29 is set up"
    ),
    al_list(
      "a64-neg-r191d-mv-count-restore",
      true,
      xav_a64_dump(
        "xfn_d02",
        sexp(
          sexp(al_sym("lbl"), "xfn_d02"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
          sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "ret returns a frame/stack/TC pointer in x1"
    ),
    al_list(
      "a64-neg-r191d-mv-pub-then-bl",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d03",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d03"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{9}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{9}, int64_t{28}, int64_t{224}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_d_pl"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          pl
        )
      ),
      "ret returns a call-clobbered dead register in x1"
    ),
    al_list(
      "a64-neg-r191d-mv-badpub-then-bl",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d04",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d04"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("mov-rr"), int64_t{6}, int64_t{29}),
              sexp(al_sym("ldr-x"), int64_t{5}, int64_t{6}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{28}, int64_t{224}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_d_pl"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          pl
        )
      ),
      "ret returns after unverified multi-value marker [x28 + 224] publication"
    ),
    al_list(
      "a64-neg-r191d-mv-pub-then-tail",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d05",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d05"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
              sexp(al_sym("b"), "xfn_d_pl")
            )
          ),
          pl
        )
      ),
      "tail branch to xfn_d_pl after unchecked multi-value marker [x28 + 224] publication"
    ),
    al_list(
      "a64-neg-r191d-mv-fwd-then-overwrite",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d06",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d06"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_d_pub"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("bcond"), "ne", ".Lnf"),
              sexp(al_sym("ldr-x"), int64_t{9}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{9}, int64_t{28}, int64_t{224}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lnf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          pub
        )
      ),
      "ret returns a frame/stack/TC pointer in x1"
    ),
    al_list(
      "a64-neg-r191d-unaligned-ldp-cd",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d07",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d07"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{7}, int64_t{29}, int64_t{-24}),
              sexp(al_sym("stur-x"), int64_t{7}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("stur-x"), int64_t{7}, int64_t{29}, int64_t{-32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_d_pl"),
              sexp(al_sym("stur-x"), int64_t{3}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("sub-i"), int64_t{5}, int64_t{29}, int64_t{20}),
              sexp(al_sym("ldp-off"), int64_t{1}, int64_t{2}, int64_t{5}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_b_cons"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          pl
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191d-strd-mv-marker",
      true,
      xav_a64_dump(
        "xfn_d08",
        sexp(
          sexp(al_sym("lbl"), "xfn_d08"),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{5}),
          sexp(al_sym("str-d"), int64_t{0}, int64_t{28}, int64_t{224}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden non-qword-GPR store to MV count/marker [x28 + 224]"
    ),
    al_list(
      "a64-neg-r191d-tier-a-cross-unit-dlv",
      nullptr,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d09",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d09"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_d_pub"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn:ext_other"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          pub
        )
      ),
      "call-clobbered dead register passed in x1 to xfn:ext_other"
    ),
  };
}

/// Negative AArch64 fixtures (R191d MED-2 & LOW-1 mutant killers): cross-call static-label taint (`xstr`, code label,
/// FP `d1` round trip, identity-function laundering) plus pins killing Mg (`x30` in `all-ptr-mask`), Ml (own-stack
/// `cd` spill marking), and Mq (publisher call clearing `mv-clean`).
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191d_cases_b() {
  const auto pub = al_list(
    "xfn_d_pub2",
    int64_t{0},
    int64_t{32},
    true,
    sexp(
      sexp(al_sym("lbl"), "xfn_d_pub2"),
      sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{6}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
      sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
      sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
      sexp(al_sym("ret"))
    )
  );
  const auto pl = al_list(
    "xfn_d_pl2",
    int64_t{0},
    int64_t{32},
    true,
    sexp(
      sexp(al_sym("lbl"), "xfn_d_pl2"),
      sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191d-sa-callee-literal-store",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d10",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d10"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_d10a"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_d10a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d10a"),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191d-sa-callee-code-store",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d11",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d11"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_d11a"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_d11a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d11a"),
              sexp(al_sym("adr-lbl"), int64_t{0}, "xfn_d11"),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191d-sa-callee-fp-d1-store",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d12",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d12"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_d12a"),
              sexp(al_sym("fmov-xd"), int64_t{4}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{4}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_d12a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d12a"),
              sexp(al_sym("adr-lbl"), int64_t{2}, "xfn_d12"),
              sexp(al_sym("fmov-dx"), int64_t{1}, int64_t{2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x4"
    ),
    al_list(
      "a64-neg-r191d-sa-id-launder-store",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d13",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d13"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_d13_id"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_d13_id",
            int64_t{0},
            int64_t{32},
            true,
            sexp(sexp(al_sym("lbl"), "xfn_d13_id"), sexp(al_sym("ret")))
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191d-x30-fmov-mg",
      true,
      xav_a64_dump(
        "xfn_d14",
        sexp(
          sexp(al_sym("lbl"), "xfn_d14"),
          sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{30}),
          sexp(al_sym("fmov-xd"), int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden move of TC/frame/stack pointer into FP/SIMD register"
    ),
    al_list(
      "a64-neg-r191d-cd-own-spill-reload-ml",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d15",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d15"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_d_pl2"),
              sexp(al_sym("stur-x"), int64_t{3}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_b_cons"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          pl
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
    al_list(
      "a64-neg-r191d-pub-clears-mvclean-mq",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_d16",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_d16"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_d_pub2"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_d_pl2"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_b_cons"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          pub,
          pl
        )
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ),
  };
}

/// Positive AArch64 fixtures (R191d): clean verified MV forward (writing clean x0 only) and clean static-literal read
/// across a call return.
[[nodiscard]] std::vector<AlVal> xav_a64_r191d_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-pos-r191d-mv-fwd-clean",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_dp01",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_dp01"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_dp01g"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("bcond"), "ne", ".Lnf"),
              sexp(al_sym("ldr-x"), int64_t{9}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{9}, int64_t{28}, int64_t{224}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lnf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_dp01g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_dp01g"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{6}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    al_list(
      "a64-pos-r191d-sa-callee-literal-read",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_dp02",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_dp02"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_dp02a"),
              sexp(al_sym("ldur-x"), int64_t{0}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_dp02a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_dp02a"),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
  };
}

/// Negative AArch64 fixtures (R191e LOW-2 mutant killers & MED-1): MV forward tail/count/join/blr pins (killing N03,
/// N04, N06, N23), `ubnd` range-check split-rebuild pins (MED-1 / N18), `gp` deref (N20), and `csa` spill reload (N22).
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191e_cases_a() {
  const auto pub = al_list(
    "xfn_e_pub",
    int64_t{0},
    int64_t{32},
    true,
    sexp(
      sexp(al_sym("lbl"), "xfn_e_pub"),
      sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{6}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
      sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
      sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
      sexp(al_sym("ret"))
    )
  );
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191e-mv-fwd-tail-n03",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e01",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e01"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_e_pub"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("bcond"), "ne", ".Lnf"),
              sexp(al_sym("ldr-x"), int64_t{9}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{9}, int64_t{28}, int64_t{224}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("b"), "xfn_e01t"),
              sexp(al_sym("lbl"), ".Lnf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          pub,
          al_list(
            "xfn_e01t",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e01t"),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "tail branch to xfn_e01t after unchecked multi-value marker [x28 + 224] publication"
    ),
    al_list(
      "a64-neg-r191e-mv-fwd-cnt-restore-n04",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e02",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e02"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_e_pub"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("bcond"), "ne", ".Lnf"),
              sexp(al_sym("ldr-x"), int64_t{9}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{9}, int64_t{28}, int64_t{224}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("add-i"), int64_t{1}, int64_t{31}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lnf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          pub
        )
      ),
      "ret returns a frame/stack/TC pointer in x1"
    ),
    al_list(
      "a64-neg-r191e-mv-pub-then-blr-n06",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e03",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e03"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("ldr-x"), int64_t{9}, int64_t{29}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{9}, int64_t{28}, int64_t{224}),
              sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lx"),
              sexp(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{12}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{1}),
              sexp(al_sym("bcond"), "ne", ".Lx"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lx"),
              sexp(al_sym("bl"), "rt_err_not_num"),
              sexp(al_sym("brk"), int64_t{0})
            )
          )
        )
      ),
      "ret returns a call-clobbered dead register in x1"
    ),
    al_list(
      "a64-neg-r191e-mv-fwd-onearm-join-n23",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e04",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e04"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_e_pub"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("bcond"), "ne", ".Lj"),
              sexp(al_sym("ldr-x"), int64_t{9}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{9}, int64_t{28}, int64_t{224}),
              sexp(al_sym("lbl"), ".Lj"),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          pub
        )
      ),
      "ret returns a frame/stack/TC pointer in x1"
    ),
    al_list(
      "a64-neg-r191e-ubnd-split-rebuild-n18",
      true,
      xav_a64_dump(
        "xfn_e05",
        sexp(
          sexp(al_sym("lbl"), "xfn_e05"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("ubfm"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{11}),
          sexp(al_sym("ubfm"), int64_t{2}, int64_t{0}, int64_t{12}, int64_t{23}),
          sexp(al_sym("ubfm"), int64_t{3}, int64_t{0}, int64_t{24}, int64_t{35}),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{4095}),
          sexp(al_sym("bcond"), "hi", ".Lo"),
          sexp(al_sym("cmp-i"), int64_t{2}, int64_t{4095}),
          sexp(al_sym("bcond"), "hi", ".Lo"),
          sexp(al_sym("cmp-i"), int64_t{3}, int64_t{4095}),
          sexp(al_sym("bcond"), "hi", ".Lo"),
          sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{1}, int64_t{2}, int64_t{12}),
          sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{3}, int64_t{24}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{4}, int64_t{-2}),
          sexp(al_sym("lbl"), ".Lo"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x4"
    ),
    al_list(
      "a64-neg-r191e-ubnd-split-csa-n18b",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e06",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e06"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_e06a"),
              sexp(al_sym("ubfm"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{11}),
              sexp(al_sym("ubfm"), int64_t{2}, int64_t{0}, int64_t{12}, int64_t{23}),
              sexp(al_sym("ubfm"), int64_t{3}, int64_t{0}, int64_t{24}, int64_t{35}),
              sexp(al_sym("cmp-i"), int64_t{1}, int64_t{4095}),
              sexp(al_sym("bcond"), "hi", ".Lo"),
              sexp(al_sym("cmp-i"), int64_t{2}, int64_t{4095}),
              sexp(al_sym("bcond"), "hi", ".Lo"),
              sexp(al_sym("cmp-i"), int64_t{3}, int64_t{4095}),
              sexp(al_sym("bcond"), "hi", ".Lo"),
              sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{1}, int64_t{2}, int64_t{12}),
              sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{3}, int64_t{24}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{4}, int64_t{-2}),
              sexp(al_sym("lbl"), ".Lo"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_e06a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e06a"),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x4"
    ),
    al_list(
      "a64-neg-r191e-gp-code-deref-n20",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e07",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e07"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_e07a"),
              sexp(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{1}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_e07a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e07a"),
              sexp(al_sym("adr-lbl"), int64_t{0}, "xfn_e07"),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191e-csa-spill-reload-n22",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e08",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e08"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_e08a"),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_e08a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e08a"),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
  };
}

/// Negative AArch64 fixtures (R191e MED-2): multi-level and tail-branch identity chains, deref and `rt_call_clo`
/// eligibility of callee-returned static addresses, TC extra-arg identity and roundtrip, `rt_b_car`/`rt_b_cdr`, and
/// downward parameter store.
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191e_cases_b() {
  const auto sa_a = al_list(
    "xfn_e_sa",
    int64_t{0},
    int64_t{32},
    true,
    sexp(
      sexp(al_sym("lbl"), "xfn_e_sa"),
      sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
      sexp(al_sym("ret"))
    )
  );
  const auto id_g = al_list(
    "xfn_e_idg",
    int64_t{0},
    int64_t{32},
    true,
    sexp(sexp(al_sym("lbl"), "xfn_e_idg"), sexp(al_sym("ret")))
  );
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191e-sa-nested-id-2",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e09",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e09"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_e09f"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_e09f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e09f"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_e_idg"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          id_g
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191e-sa-nested-id-3",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e10",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e10"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_e10f"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_e10f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e10f"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_e10f2"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_e10f2",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e10f2"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_e_idg"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          id_g
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191e-sa-tail-id",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e11",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e11"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_e11f"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_e11f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(sexp(al_sym("lbl"), "xfn_e11f"), sexp(al_sym("b"), "xfn_e_idg"))
          ),
          id_g
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191e-sa-csa-deref-store",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e12",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e12"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_e_sa"),
              sexp(al_sym("ldur-x"), int64_t{1}, int64_t{0}, int64_t{6}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          sa_a
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191e-sa-csa-load-clo",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e13",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e13"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_e_sa"),
              sexp(al_sym("ldur-x"), int64_t{0}, int64_t{0}, int64_t{6}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
              sexp(al_sym("bl"), "rt_call_clo"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          sa_a
        )
      ),
      "closure dispatcher rt_call_clo called with an unverified closure value in x0"
    ),
    al_list(
      "a64-neg-r191e-sa-tc-extra-id",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e14",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e14"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("str-x"), int64_t{0}, int64_t{28}, int64_t{512}),
              sexp(al_sym("bl"), "xfn_e14ld"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_e14ld",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e14ld"),
              sexp(al_sym("ldr-x"), int64_t{0}, int64_t{28}, int64_t{512}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191e-sa-tc-roundtrip",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e15",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e15"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_e15w"),
              sexp(al_sym("ldr-x"), int64_t{0}, int64_t{28}, int64_t{512}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_e15w",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e15w"),
              sexp(al_sym("adr-lbl-add"), int64_t{5}, "xstr_7", int64_t{2}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{28}, int64_t{512}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191e-sa-rt-car",
      true,
      xav_a64_dump(
        "xfn_e16",
        sexp(
          sexp(al_sym("lbl"), "xfn_e16"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191e-sa-rt-cdr",
      true,
      xav_a64_dump(
        "xfn_e17",
        sexp(
          sexp(al_sym("lbl"), "xfn_e17"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("bl"), "rt_b_cdr"),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191e-sa-downward-store",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e18",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e18"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_e18w"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_e18w",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e18w"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_e18w (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191e-blr-clo-sa-spill-store",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_e19",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_e19"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("and-bm"), int64_t{16}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{16}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{-2}),
              sexp(al_sym("lbl"), ".Lf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          sa_a
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
  };
}

/// Positive AArch64 fixtures (R191e MED-1 N19 & LOW-3): exact-constant `ne`/`eq`/`cbz` clearing of `sa-m` and paired
/// spill taint isolation (`stp-off`/`ldp-off`) in call summaries.
[[nodiscard]] std::vector<AlVal> xav_a64_r191e_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-pos-r191e-sa-ne-const-clear-n19",
      true,
      xav_a64_dump(
        "xfn_ep01",
        sexp(
          sexp(al_sym("lbl"), "xfn_ep01"),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
          sexp(al_sym("bcond"), "ne", ".Lo"),
          sexp(al_sym("add-r"), int64_t{4}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{5}, int64_t{4}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lo"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r191e-sa-eq-const-clear",
      true,
      xav_a64_dump(
        "xfn_ep02",
        sexp(
          sexp(al_sym("lbl"), "xfn_ep02"),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
          sexp(al_sym("bcond"), "eq", ".Leq"),
          sexp(al_sym("b"), ".Lo"),
          sexp(al_sym("lbl"), ".Leq"),
          sexp(al_sym("add-r"), int64_t{4}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{5}, int64_t{4}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lo"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r191e-sa-cbz-const-clear",
      true,
      xav_a64_dump(
        "xfn_ep03",
        sexp(
          sexp(al_sym("lbl"), "xfn_ep03"),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("cbz"), int64_t{0}, ".Lz"),
          sexp(al_sym("b"), ".Lo"),
          sexp(al_sym("lbl"), ".Lz"),
          sexp(al_sym("add-r"), int64_t{4}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{5}, int64_t{4}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lo"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r191e-sa-pair-spill-iso",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_ep04",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ep04"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_ep04f"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{8}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_ep04f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ep04f"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("ldur-x"), int64_t{2}, int64_t{0}, int64_t{8}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("stp-off"), int64_t{2}, int64_t{1}, int64_t{29}, int64_t{-2}),
              sexp(al_sym("ldp-off"), int64_t{2}, int64_t{1}, int64_t{29}, int64_t{-2}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{2}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
  };
}

/// Build a caller-first `n`-deep call chain whose leaf generates a static string address (`xstr_7`), pinning linear
/// worklist convergence and fail-closed deep-chain propagation (R191f MED-3 / LOW-2, kills M08).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r191f_chain_fns(int64_t i, int64_t n, std::vector<AlVal> acc) {
  if (i > n) {
    return acc;
  } else {
    const auto nm = al_cat("xfn_fc_", al_str(i));
    const auto nxt = al_cat("xfn_fc_", al_str(al_fx_add(i, int64_t{1})));
    const auto body = [&]() -> AlVal {
      if (i == n) {
        return al_list(
          al_list(al_sym("lbl"), nm),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("ret"))
        );
      } else {
        return al_list(
          al_list(al_sym("lbl"), nm),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          al_list(al_sym("bl"), nxt),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        );
      }
    }();
    return xav_a64_r191f_chain_fns(
      al_fx_add(i, int64_t{1}),
      n,
      al_append(acc, al_list(al_list(nm, int64_t{0}, int64_t{32}, true, body)))
    );
  }
}

/// Negative AArch64 fixtures (R191f MED-1, MED-2, MED-3 part A): FP loads through static addresses, unproven fake
/// vector element store, callee self-param deref, transitive FP filter, TC extra args, and high-half sinks/deref.
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191f_cases_a() {
  const auto sa_a = al_list(
    "xfn_f_sa",
    int64_t{0},
    int64_t{32},
    true,
    sexp(
      sexp(al_sym("lbl"), "xfn_f_sa"),
      sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
      sexp(al_sym("ret"))
    )
  );
  const auto st_w = al_list(
    "xfn_f_w",
    int64_t{0},
    int64_t{32},
    true,
    sexp(
      sexp(al_sym("lbl"), "xfn_f_w"),
      sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
      sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191f-fp-load-static-base",
      true,
      xav_a64_dump(
        "xfn_f01",
        sexp(
          sexp(al_sym("lbl"), "xfn_f01"),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("ldur-d"), int64_t{0}, int64_t{0}, int64_t{6}),
          sexp(al_sym("fmov-xd"), int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{5}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191f-fp-load-q-static",
      true,
      xav_a64_dump(
        "xfn_f02",
        sexp(
          sexp(al_sym("lbl"), "xfn_f02"),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("ldr-q"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("fmov-xd"), int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{5}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191f-callee-fp-load-static",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f03",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f03"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_f03a"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f03a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f03a"),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("ldur-d"), int64_t{0}, int64_t{1}, int64_t{6}),
              sexp(al_sym("fmov-xd"), int64_t{0}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-fake-vec-store-t32",
      true,
      xav_a64_dump(
        "xfn_f04",
        sexp(
          sexp(al_sym("lbl"), "xfn_f04"),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{16}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("cmp-r-lsl"), int64_t{1}, int64_t{2}, int64_t{3}),
          sexp(al_sym("bcond"), "cs", ".Lo"),
          sexp(al_sym("add-i"), int64_t{3}, int64_t{0}, int64_t{11}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("str-rx"), int64_t{5}, int64_t{3}, int64_t{1}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lo"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x3"
    ),
    al_list(
      "a64-neg-r191f-callee-param-deref-t1",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f05",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f05"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_f05a"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f05a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f05a"),
              sexp(al_sym("ldur-x"), int64_t{0}, int64_t{0}, int64_t{6}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-callee-param-store-field-t1c",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f06",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f06"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_f06a"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f06a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f06a"),
              sexp(al_sym("ldur-x"), int64_t{1}, int64_t{0}, int64_t{6}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{1}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_f06a (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191f-transitive-fp-t2",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f07",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f07"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_f07m"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f07m",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f07m"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_f07f"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f07f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f07f"),
              sexp(al_sym("fmov-xd"), int64_t{0}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-tc-exact-store-t3",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f08",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f08"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("str-x"), int64_t{0}, int64_t{28}, int64_t{512}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_f08a"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f08a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f08a"),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{1}, int64_t{28}, int64_t{520}),
              sexp(al_sym("ldr-x"), int64_t{0}, int64_t{28}, int64_t{512}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-tc-arg-storing-callee-t6",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f09",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f09"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("str-x"), int64_t{0}, int64_t{28}, int64_t{512}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_f09w"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f09w",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f09w"),
              sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{512}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in tc to xfn_f09w (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191f-hi-half-storing-callee-t4",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f10",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f10"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("and-bm"), int64_t{16}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{16}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("bl"), "xfn_f_w"),
              sexp(al_sym("lbl"), ".Lf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          sa_a,
          st_w
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_f_w (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191f-hi-half-direct-store-m16",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f11",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f11"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("and-bm"), int64_t{16}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{16}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("lbl"), ".Lf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          sa_a
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-hi-half-deref-store-t5",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f12",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f12"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("and-bm"), int64_t{16}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{16}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("ldur-x"), int64_t{1}, int64_t{0}, int64_t{6}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{1}, int64_t{0}),
              sexp(al_sym("lbl"), ".Lf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          sa_a
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191f-hi-half-load-clo-t5b",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f13",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f13"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("and-bm"), int64_t{16}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{16}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("ldur-x"), int64_t{0}, int64_t{0}, int64_t{6}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
              sexp(al_sym("bl"), "rt_call_clo"),
              sexp(al_sym("lbl"), ".Lf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          sa_a
        )
      ),
      "closure dispatcher rt_call_clo called with an unverified closure value in x0"
    ),
  };
}

/// Negative AArch64 fixtures (R191f MED-3 part B & LOW-1 mutant killers): `cs` bound-check laundering, MV-root TC
/// roundtrip, 2-level downward sink (M06), indirect closure sink (t26), callee own-literal deref (M01/M01b), FP
/// preservation across non-FP call (M17), FP arg downward sink (M19), `ldp` high-half preservation (M22), and 20-deep
/// caller-first chain (t8 / M08).
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191f_cases_b() {
  const auto sa_a = al_list(
    "xfn_fb_sa",
    int64_t{0},
    int64_t{32},
    true,
    sexp(
      sexp(al_sym("lbl"), "xfn_fb_sa"),
      sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
      sexp(al_sym("ret"))
    )
  );
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191f-cs-index-launder-t9",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f14",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f14"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_f14a"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f14a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f14a"),
              sexp(al_sym("cmp-r-lsl"), int64_t{0}, int64_t{1}, int64_t{3}),
              sexp(al_sym("bcond"), "cs", ".Lo"),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lo"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-mv-root-tc-roundtrip-t12",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f15",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f15"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_f15w"),
              sexp(al_sym("ldr-x"), int64_t{0}, int64_t{28}, int64_t{216}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f15w",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f15w"),
              sexp(al_sym("adr-lbl-add"), int64_t{5}, "xstr_7", int64_t{2}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{28}, int64_t{216}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-two-level-sink-m06",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f16",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f16"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_f16m"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f16m",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f16m"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_f16w"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f16w",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f16w"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_f16m (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191f-indirect-sink-t26",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f17",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f17"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl"), int64_t{0}, "xfn_f17w"),
              sexp(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "rt_alloc_clo"),
              sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{12}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{1}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("lbl"), ".Lf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f17w",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f17w"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x0 to closure call blr (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191f-callee-deref-own-lit-m01",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f18",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f18"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_f18a"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f18a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f18a"),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("ldur-x"), int64_t{0}, int64_t{1}, int64_t{6}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-callee-ldr-rx-lit-m01b",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f19",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f19"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_f19a"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{5}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f19a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f19a"),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
              sexp(al_sym("ldr-rx"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-fp-survives-nonfp-call-m17",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f20",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f20"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("fmov-dx"), int64_t{1}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_f20c"),
              sexp(al_sym("fmov-xd"), int64_t{1}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f20c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f20c"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191f-fp-arg-storing-callee-m19",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f21",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f21"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_f21w"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f21w",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f21w"),
              sexp(al_sym("fmov-xd"), int64_t{1}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in fp to xfn_f21w (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191f-ldp-keeps-hi-taint-m22",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f22",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f22"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stp-off"), int64_t{2}, int64_t{2}, int64_t{29}, int64_t{-2}),
              sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{12}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{0}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("ldp-off"), int64_t{2}, int64_t{3}, int64_t{29}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("lbl"), ".Lf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          sa_a
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-chain20-callerfirst-t8",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_cons(al_list(
          "xfn_f23",
          int64_t{0},
          int64_t{32},
          true,
          sexp(
            sexp(al_sym("lbl"), "xfn_f23"),
            sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
            sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
            sexp(al_sym("bl"), "xfn_fc_1"),
            sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
            sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
            sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
            sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
            sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
            sexp(al_sym("ret"))
          )
        ), xav_a64_r191f_chain_fns(int64_t{1}, int64_t{20}, {}))
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-cycle-wl-m08",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f24a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f24a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".La"),
              sexp(al_sym("bl"), "xfn_f24b"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".La"),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f24b",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f24b"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lb"),
              sexp(al_sym("bl"), "xfn_f24a"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lb"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_f24",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f24"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_f24b"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191f-hi-spill-reload-m16",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_f25",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_f25"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{12}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{0}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("stur-w"), int64_t{0}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{-2}),
              sexp(al_sym("lbl"), ".Lf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          sa_a
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
  };
}

/// Positive AArch64 fixtures (R191f LOW-1 M12/M13 killers & MED-2 precision): `rt_w1d_vec_writable` `cbz` taint
/// clearing in both main and summary passes, and `:ok`/`:err` MV-discriminant clearing.
[[nodiscard]] std::vector<AlVal> xav_a64_r191f_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-pos-r191f-wr-drop-m12",
      true,
      xav_a64_dump(
        "xfn_fp01",
        sexp(
          sexp(al_sym("lbl"), "xfn_fp01"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{19}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("adr-lbl-add"), int64_t{19}, "xstr_7", int64_t{2}),
          sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
          sexp(al_sym("bl"), "rt_w1d_vec_writable"),
          sexp(al_sym("cbz"), int64_t{0}, ".Lo"),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{19}, int64_t{8}),
          sexp(al_sym("lbl"), ".Lo"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r191f-sum-wr-cbz-m13",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_fp02",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_fp02"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_fp02a"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{8}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_fp02a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_fp02a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("stur-x"), int64_t{19}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("adr-lbl-add"), int64_t{19}, "xstr_7", int64_t{2}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbnz"), int64_t{0}, ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{19}),
              sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    al_list(
      "a64-pos-r191f-mv-ok-err-disc",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_fp03",
            int64_t{0},
            int64_t{32},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_fp03"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_fp03a"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{101}, int64_t{0}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Le"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{8}),
              sexp(al_sym("lbl"), ".Le"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_fp03a",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_fp03a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lerr"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{101}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{16}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lerr"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{100}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
  };
}

/// Build the 400-slot shift-loop body (descending `399->400 .. 0->1`) that exhausts per-function summary fuel (`x03`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r191g_shift_body(int64_t k, int64_t lim, std::vector<AlVal> acc) {
  if (k >= lim) {
    return acc;
  } else {
    return xav_a64_r191g_shift_body(
      al_fx_add(k, int64_t{1}),
      lim,
      al_cons(al_list(al_sym("ldr-x"), int64_t{3}, int64_t{31}, al_fx_mul(k, int64_t{8})), al_cons(al_list(
        al_sym("str-x"),
        int64_t{3},
        int64_t{31},
        al_fx_mul(al_fx_add(k, int64_t{1}), int64_t{8})
      ), acc))
    );
  }
}

/// Build the zero-init prefix of the 400-slot shift-loop function (`x03`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r191g_shift_init(int64_t k, std::vector<AlVal> acc) {
  if (k < int64_t{0}) {
    return acc;
  } else {
    return xav_a64_r191g_shift_init(
      al_fx_sub(k, int64_t{1}),
      al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{31}, al_fx_mul(k, int64_t{8})), acc)
    );
  }
}

/// Build a `-v2` AIR-backed dump whose AIR-L module holds `(data str_0 string "hello")` (5 B) and `(imap (fn fname) (0 0 main 0 N))`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r191g_v2_xstr_dump(std::string fname, std::vector<AlVal> insts, [[maybe_unused]] int64_t adr_idx) {
  const auto n = xav_list_len(insts);
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-test",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      sexp(al_sym("data"), al_sym("str_0"), al_sym("string"), "hello"),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("b0"),
          sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("v0"), al_sym("val")),
            sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_0")))
          ),
          sexp(al_sym("ret"), al_sym("v0"))
        )
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{0},
        int64_t{32},
        true,
        insts,
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{0},
            int64_t{-1},
            al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), al_sym(fname)),
              al_list(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{0}, al_fx_sub(n, int64_t{1})),
              al_list(int64_t{0}, int64_t{1}, al_sym("main"), al_fx_sub(n, int64_t{1}), n)
            ),
            sexp(al_sym("def")),
            sexp(al_sym("use")),
            sexp(al_sym("calls"))
          ),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("val")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      )
    ),
  };
}

/// Negative AArch64 fixtures (R191g MED-1..MED-3): bounded RO literal OOB/v1/launder, stale marker clobbers, self-recursion.
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191g_cases_a() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191g-med1-v2-oob-rb",
      true,
      xav_a64_r191g_v2_xstr_dump(
        "xfn_g1a",
        sexp(
          sexp(al_sym("lbl"), "xfn_g1a"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{6}),
          sexp(al_sym("bcond"), "cs", ".Le"),
          sexp(al_sym("ldr-rb"), int64_t{2}, int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{2}, int64_t{0}),
          sexp(al_sym("lbl"), ".Le"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        ),
        int64_t{3}
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-r191g-med1-v2-oob-ldrd",
      true,
      xav_a64_r191g_v2_xstr_dump(
        "xfn_g1b",
        sexp(
          sexp(al_sym("lbl"), "xfn_g1b"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("ldr-d"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("fmov-xd"), int64_t{2}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{2}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        ),
        int64_t{3}
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-r191g-med1-v2-oob-ldrrx",
      true,
      xav_a64_r191g_v2_xstr_dump(
        "xfn_g1c",
        sexp(
          sexp(al_sym("lbl"), "xfn_g1c"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{4000}, int64_t{0}),
          sexp(al_sym("ldr-rx"), int64_t{1}, int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        ),
        int64_t{3}
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191g-med1-v1-u1-ldrd",
      true,
      xav_a64_dump(
        "xfn_g1d",
        sexp(
          sexp(al_sym("lbl"), "xfn_g1d"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("ldr-d"), int64_t{0}, int64_t{0}, int64_t{4000}),
          sexp(al_sym("fmov-xd"), int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191g-med1-v1-u2-ldrrx",
      true,
      xav_a64_dump(
        "xfn_g1e",
        sexp(
          sexp(al_sym("lbl"), "xfn_g1e"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{4000}, int64_t{0}),
          sexp(al_sym("ldr-rx"), int64_t{1}, int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191g-med1-v1-u3-callee",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_g1f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_g1f"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_g1fc"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_g1fc",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_g1fc"),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{14}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{4000}, int64_t{0}),
              sexp(al_sym("ldr-rx"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191g-med2-sp-clobber",
      true,
      xav_a64_dump(
        "xfn_g2a",
        sexp(
          sexp(al_sym("lbl"), "xfn_g2a"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("adr-lbl"), int64_t{1}, "xba_dfk_3"),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("adr-lbl-add"), int64_t{2}, "xstr_9", int64_t{2}),
          sexp(al_sym("stur-x"), int64_t{2}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldr-d"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("fmov-xd"), int64_t{3}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{3}, int64_t{-2}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x3"
    ),
    al_list(
      "a64-neg-r191g-med2-stp-sp-clobber",
      true,
      xav_a64_dump(
        "xfn_g2b",
        sexp(
          sexp(al_sym("lbl"), "xfn_g2b"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("adr-lbl"), int64_t{1}, "xba_dfk_3"),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("adr-lbl-add"), int64_t{2}, "xstr_9", int64_t{2}),
          sexp(al_sym("stp-off"), int64_t{2}, int64_t{2}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldr-d"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("fmov-xd"), int64_t{3}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{3}, int64_t{-2}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x3"
    ),
    al_list(
      "a64-neg-r191g-med2-unaligned-clobber",
      true,
      xav_a64_dump(
        "xfn_g2c",
        sexp(
          sexp(al_sym("lbl"), "xfn_g2c"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("adr-lbl"), int64_t{1}, "xba_dfk_3"),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("adr-lbl-add"), int64_t{2}, "xstr_9", int64_t{2}),
          sexp(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-20}),
          sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldr-d"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("fmov-xd"), int64_t{3}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{3}, int64_t{-2}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x3"
    ),
    al_list(
      "a64-neg-r191g-med2-fp-store-clobber",
      true,
      xav_a64_dump(
        "xfn_g2d",
        sexp(
          sexp(al_sym("lbl"), "xfn_g2d"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("adr-lbl"), int64_t{1}, "xba_dfk_3"),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("adr-lbl-add"), int64_t{2}, "xstr_9", int64_t{2}),
          sexp(al_sym("fmov-dx"), int64_t{1}, int64_t{2}),
          sexp(al_sym("stur-d"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldr-d"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("fmov-xd"), int64_t{3}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{3}, int64_t{-2}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x3"
    ),
    al_list(
      "a64-neg-r191g-med3-selfrec-ret-w2",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_g3a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_g3a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{2}, "xstr_7", int64_t{2}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_g3af"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_g3af",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_g3af"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{2}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_g3af"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lb"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191g-med3-selfrec-sink-w4",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_g3b",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_g3b"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{2}, "xstr_7", int64_t{2}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{1}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_g3bf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_g3bf",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_g3bf"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{2}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_g3bf"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lb"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("cbz"), int64_t{3}, ".Lc"),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("lbl"), ".Lc"),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x2 to xfn_g3bf (stores through parameter)"
    ),
  };
}

/// Negative AArch64 fixtures (R191g MED-4 + LOW-1): rt_b_funcall writing closure, X02/X03/X05/X06/X08/X09/X10/X11/X13 pins.
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191g_cases_b() {
  const auto x03_fn = al_append(sexp(
    sexp(al_sym("lbl"), "xfn_gx03f"),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{3216})
  ), al_append(xav_a64_r191g_shift_init(
    int64_t{400},
    sexp(
      sexp(al_sym("movz"), int64_t{2}, int64_t{401}, int64_t{0}),
      sexp(al_sym("lbl"), ".Lloop")
    )
  ), xav_a64_r191g_shift_body(
    int64_t{0},
    int64_t{400},
    sexp(
      sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{0}),
      sexp(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{1}),
      sexp(al_sym("cbnz"), int64_t{2}, ".Lloop"),
      sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{3200}),
      sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{3216}),
      sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      sexp(al_sym("ret"))
    )
  )));
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191g-med4-funcall-wr",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_g4w",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_g4w"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_g4n",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_g4n"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("adr-lbl"), int64_t{0}, "xfn_g4w"),
              sexp(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{0}, int64_t{0}),
              sexp(al_sym("bl"), "rt_alloc_clo"),
              sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
              sexp(al_sym("sub-i"), int64_t{1}, int64_t{29}, int64_t{16}),
              sexp(al_sym("bl"), "rt_b_funcall"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address in staged arguments to rt_b_funcall (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191g-low1-x02b-icall",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_gx02h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx02h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl"), int64_t{0}, "xfn_gx02w"),
              sexp(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{0}, int64_t{0}),
              sexp(al_sym("bl"), "rt_alloc_clo"),
              sexp(al_sym("bl"), "xfn_gx02k"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_gx02k",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx02k"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lx"),
              sexp(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{12}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{1}),
              sexp(al_sym("bcond"), "ne", ".Lx"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lx"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_gx02w",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx02w"),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191g-low1-x03-fuel",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_gx03h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx03h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_gx03f"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_gx03f", int64_t{0}, int64_t{32}, true, x03_fn)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_gx03f (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191g-low1-x05-cmpr",
      true,
      xav_a64_dump(
        "xfn_gx05",
        sexp(
          sexp(al_sym("lbl"), "xfn_gx05"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{5}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{5}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{1}, int64_t{2}),
          sexp(al_sym("bcond"), "eq", ".La"),
          sexp(al_sym("b"), ".Le"),
          sexp(al_sym("lbl"), ".La"),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
          sexp(al_sym("lbl"), ".Le"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191g-low1-x06-disc",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_gx06",
            int64_t{0},
            int64_t{32},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx06"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_gx06a"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_9", int64_t{2}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{101}, int64_t{0}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Le"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{8}),
              sexp(al_sym("lbl"), ".Le"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_gx06a",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx06a"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lerr"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{101}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{16}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lerr"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{100}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191g-low1-x08b-andbm",
      true,
      xav_a64_dump(
        "xfn_gx08",
        sexp(
          sexp(al_sym("lbl"), "xfn_gx08"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("and-bm"), int64_t{1}, int64_t{0}, int64_t{48}, int64_t{7}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191g-low1-x09-sum-andbm",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_gx09",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx09"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_gx09c"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_gx09c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx09c"),
              sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{48}, int64_t{7}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191g-low1-x10-sclo-air",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump-v2"),
        "a64-test",
        nullptr,
        sexp(
          al_sym("air-module"),
          al_sym("m"),
          sexp(
            al_sym("func"),
            al_sym("xfn_gx10w"),
            sexp(sexp(al_sym("a"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(al_sym("attrs")),
            sexp(
              al_sym("block"),
              al_sym("b0"),
              sexp(sexp(al_sym("a"), al_sym("val"))),
              sexp(
                al_sym("="),
                sexp(al_sym("v0"), al_sym("val")),
                sexp(al_sym("h.const"), int64_t{7})
              ),
              sexp(al_sym("ret"), al_sym("v0"))
            )
          ),
          sexp(
            al_sym("func"),
            al_sym("xfn_gx10"),
            sexp(sexp(al_sym("a"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(al_sym("attrs")),
            sexp(
              al_sym("block"),
              al_sym("b0"),
              sexp(sexp(al_sym("a"), al_sym("val"))),
              sexp(
                al_sym("="),
                sexp(al_sym("v0"), al_sym("val")),
                sexp(al_sym("h.const"), int64_t{7})
              ),
              sexp(al_sym("ret"), al_sym("v0"))
            )
          )
        ),
        al_list(
          al_list(
            "xfn_gx10w",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx10w"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(
                al_sym("csp-v1"),
                int64_t{0},
                int64_t{-1},
                sexp(
                  al_sym("imap"),
                  sexp(al_sym("fn"), al_sym("xfn_gx10w")),
                  sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{0}, int64_t{4}),
                  sexp(int64_t{0}, int64_t{1}, al_sym("main"), int64_t{4}, int64_t{5})
                ),
                sexp(al_sym("def")),
                sexp(al_sym("use")),
                sexp(al_sym("calls"))
              ),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(al_sym("layout"), sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0})),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          al_list(
            "xfn_gx10",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx10"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xclo_gx10w", int64_t{4}),
              sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
              sexp(al_sym("sub-i"), int64_t{1}, int64_t{29}, int64_t{16}),
              sexp(al_sym("bl"), "rt_b_funcall"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(
                al_sym("csp-v1"),
                int64_t{0},
                int64_t{4},
                sexp(
                  al_sym("imap"),
                  sexp(al_sym("fn"), al_sym("xfn_gx10")),
                  sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{0}, int64_t{15}),
                  sexp(int64_t{0}, int64_t{1}, al_sym("main"), int64_t{15}, int64_t{16})
                ),
                sexp(al_sym("def")),
                sexp(al_sym("use")),
                sexp(
                  al_sym("calls"),
                  sexp(int64_t{10}, sexp(al_sym("call"), "rt_b_funcall"), int64_t{0})
                )
              ),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(al_sym("layout"), sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0})),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "forbidden static code/data label address in staged arguments to rt_b_funcall (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191g-low1-x11-xstr-idx",
      true,
      xav_a64_r191g_v2_xstr_dump(
        "xfn_gx11",
        sexp(
          sexp(al_sym("lbl"), "xfn_gx11"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("adr-lbl-add"), int64_t{3}, "xstr_9", int64_t{2}),
          sexp(al_sym("sub-r"), int64_t{2}, int64_t{3}, int64_t{0}),
          sexp(al_sym("cmp-i"), int64_t{2}, int64_t{5}),
          sexp(al_sym("bcond"), "cs", ".Le"),
          sexp(al_sym("ldr-rb"), int64_t{1}, int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{-2}),
          sexp(al_sym("lbl"), ".Le"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        ),
        int64_t{3}
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191g-low1-x13-non-t5trap",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_gx13",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx13"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{12}),
              sexp(al_sym("cmp-i"), int64_t{17}, int64_t{0}),
              sexp(al_sym("bcond"), "ne", ".Lf"),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
              sexp(al_sym("blr"), int64_t{16}),
              sexp(al_sym("bl"), "xfn_gx13p"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
              sexp(al_sym("lbl"), ".Lf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_gx13p",
            int64_t{0},
            int64_t{32},
            true,
            sexp(sexp(al_sym("lbl"), "xfn_gx13p"), sexp(al_sym("ret")))
          ),
          al_list(
            "xfn_gx13a",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_gx13a"),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
  };
}

/// Positive AArch64 fixtures (R191g MED-1 + MED-4): bounded `-v2` `xstr_*` read-only load and clean `rt_b_funcall` closure.
[[nodiscard]] std::vector<AlVal> xav_a64_r191g_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-pos-r191g-med1-v2-inbounds",
      true,
      xav_a64_r191g_v2_xstr_dump(
        "xfn_gp1",
        sexp(
          sexp(al_sym("lbl"), "xfn_gp1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{5}),
          sexp(al_sym("bcond"), "cs", ".Le"),
          sexp(al_sym("ldr-rb"), int64_t{2}, int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{2}, int64_t{0}),
          sexp(al_sym("lbl"), ".Le"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        ),
        int64_t{3}
      )
    ),
    al_list(
      "a64-pos-r191g-med4-funcall-clean",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_g4c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_g4c"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_g4p",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_g4p"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("adr-lbl"), int64_t{0}, "xfn_g4c"),
              sexp(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{0}, int64_t{0}),
              sexp(al_sym("bl"), "rt_alloc_clo"),
              sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-8}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
              sexp(al_sym("sub-i"), int64_t{1}, int64_t{29}, int64_t{16}),
              sexp(al_sym("bl"), "rt_b_funcall"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
  };
}

/// Build one CRIT-1 atomic/exclusive store-through-static-label negative fixture for `st-ins`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r191h_atomic_neg(std::string tag, std::string fname, std::vector<AlVal> st_ins) {
  return std::vector<AlVal>{
    tag,
    true,
    xav_a64_dump(
      fname,
      al_list(
        al_list(al_sym("lbl"), fname),
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
        sexp(al_sym("adr-lbl-add"), int64_t{3}, "xstr_7", int64_t{2}),
        sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
        sexp(al_sym("movz"), int64_t{2}, int64_t{5}, int64_t{0}),
        st_ins,
        sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
        sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
        sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        sexp(al_sym("ret"))
      )
    ),
    "forbidden store through static code/data label address x3",
  };
}

/// Build a `-v2` AIR-backed dump whose AIR-L module holds `(data str_0 string s)` for a single function.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r191h_v2_str_dump(std::string fname, std::string s, std::vector<AlVal> insts) {
  const auto n = xav_list_len(insts);
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-test",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(al_sym("data"), al_sym("str_0"), al_sym("string"), s),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("b0"),
          sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("v0"), al_sym("val")),
            sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_0")))
          ),
          sexp(al_sym("ret"), al_sym("v0"))
        )
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{0},
        int64_t{32},
        true,
        insts,
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{0},
            int64_t{-1},
            al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), al_sym(fname)),
              al_list(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{0}, al_fx_sub(n, int64_t{1})),
              al_list(int64_t{0}, int64_t{1}, al_sym("main"), al_fx_sub(n, int64_t{1}), n)
            ),
            sexp(al_sym("def")),
            sexp(al_sym("use")),
            sexp(al_sym("calls"))
          ),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("val")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      )
    ),
  };
}

/// Negative AArch64 fixtures (R191h CRIT-1): all 12 atomic and exclusive store opcodes through a static data label.
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191h_cases_a() {
  return std::vector<AlVal>{
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-casal-h",
      "xfn_h1c1",
      sexp(al_sym("casal-h"), int64_t{1}, int64_t{2}, int64_t{3})
    ),
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-casal-b",
      "xfn_h1c2",
      sexp(al_sym("casal-b"), int64_t{1}, int64_t{2}, int64_t{3})
    ),
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-ldaddal-w",
      "xfn_h1c3",
      sexp(al_sym("ldaddal-w"), int64_t{2}, int64_t{1}, int64_t{3})
    ),
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-ldaddal-h",
      "xfn_h1c4",
      sexp(al_sym("ldaddal-h"), int64_t{2}, int64_t{1}, int64_t{3})
    ),
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-ldaddal-b",
      "xfn_h1c5",
      sexp(al_sym("ldaddal-b"), int64_t{2}, int64_t{1}, int64_t{3})
    ),
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-swpal-w",
      "xfn_h1c6",
      sexp(al_sym("swpal-w"), int64_t{2}, int64_t{1}, int64_t{3})
    ),
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-swpal-h",
      "xfn_h1c7",
      sexp(al_sym("swpal-h"), int64_t{2}, int64_t{1}, int64_t{3})
    ),
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-swpal-b",
      "xfn_h1c8",
      sexp(al_sym("swpal-b"), int64_t{2}, int64_t{1}, int64_t{3})
    ),
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-ldsetal-w",
      "xfn_h1c9",
      sexp(al_sym("ldsetal-w"), int64_t{2}, int64_t{1}, int64_t{3})
    ),
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-ldclral-w",
      "xfn_h1c10",
      sexp(al_sym("ldclral-w"), int64_t{2}, int64_t{1}, int64_t{3})
    ),
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-stlxr-h",
      "xfn_h1c11",
      sexp(al_sym("stlxr-h"), int64_t{1}, int64_t{2}, int64_t{3})
    ),
    xav_a64_r191h_atomic_neg(
      "a64-neg-r191h-crit1-stlxr-b",
      "xfn_h1c12",
      sexp(al_sym("stlxr-b"), int64_t{1}, int64_t{2}, int64_t{3})
    ),
  };
}

/// Negative AArch64 fixtures (R191h MED-1, MED-2, LOW-1, LOW-2, LOW-3): self-add bounds, x1 tag5/nt5, wr-vec, 6 unpinned guards.
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191h_cases_b() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191h-med1-selfadd-e2",
      true,
      xav_a64_r191h_v2_str_dump(
        "xfn_he2",
        "hello world!",
        sexp(
          sexp(al_sym("lbl"), "xfn_he2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("and-bm"), int64_t{1}, int64_t{1}, int64_t{0}, int64_t{7}),
          sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4000}),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{4003}),
          sexp(al_sym("bcond"), "cs", ".Le"),
          sexp(al_sym("ldr-rx"), int64_t{2}, int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{2}, int64_t{0}),
          sexp(al_sym("lbl"), ".Le"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-r191h-med1-selfadd-sum-e3",
      true,
      sexp(
        al_sym("xa-air-a64-mir-dump-v2"),
        "a64-test",
        nullptr,
        sexp(
          al_sym("air-module"),
          al_sym("m"),
          sexp(al_sym("data"), al_sym("str_0"), al_sym("string"), "hello world!"),
          sexp(
            al_sym("func"),
            al_sym("xfn_he3h"),
            sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(al_sym("attrs")),
            sexp(
              al_sym("block"),
              al_sym("b0"),
              sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
              sexp(
                al_sym("="),
                sexp(al_sym("v0"), al_sym("val")),
                sexp(al_sym("h.const"), int64_t{9})
              ),
              sexp(
                al_sym("="),
                sexp(al_sym("v1"), al_sym("val")),
                sexp(
                  al_sym("call"),
                  sexp(al_sym("sym"), al_sym("xfn_he3g")),
                  al_sym("v0"),
                  al_sym("v0")
                )
              ),
              sexp(al_sym("ret"), al_sym("v1"))
            )
          ),
          sexp(
            al_sym("func"),
            al_sym("xfn_he3g"),
            sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(al_sym("attrs")),
            sexp(
              al_sym("block"),
              al_sym("b0"),
              sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
              sexp(
                al_sym("="),
                sexp(al_sym("v0"), al_sym("val")),
                sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_0")))
              ),
              sexp(al_sym("ret"), al_sym("v0"))
            )
          )
        ),
        sexp(
          sexp(
            "xfn_he3h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_he3h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{9}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_he3g"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(
                al_sym("csp-v1"),
                int64_t{0},
                int64_t{-1},
                sexp(
                  al_sym("imap"),
                  sexp(al_sym("fn"), al_sym("xfn_he3h")),
                  sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{0}, int64_t{4}),
                  sexp(int64_t{0}, int64_t{1}, al_sym("main"), int64_t{4}, int64_t{5}),
                  sexp(int64_t{0}, int64_t{2}, al_sym("main"), int64_t{5}, int64_t{11})
                ),
                sexp(al_sym("def")),
                sexp(al_sym("use")),
                sexp(
                  al_sym("calls"),
                  sexp(
                    int64_t{4},
                    sexp(al_sym("air"), int64_t{0}, int64_t{1}, al_sym("main")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          sexp(
            "xfn_he3g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_he3g"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
              sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
              sexp(al_sym("and-bm"), int64_t{1}, int64_t{1}, int64_t{0}, int64_t{7}),
              sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4000}),
              sexp(al_sym("cmp-i"), int64_t{1}, int64_t{4003}),
              sexp(al_sym("bcond"), "cs", ".Lz"),
              sexp(al_sym("ldr-rx"), int64_t{0}, int64_t{0}, int64_t{1}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lz"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(
                al_sym("csp-v1"),
                int64_t{0},
                int64_t{-1},
                sexp(
                  al_sym("imap"),
                  sexp(al_sym("fn"), al_sym("xfn_he3g")),
                  sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{0}, int64_t{17}),
                  sexp(int64_t{0}, int64_t{1}, al_sym("main"), int64_t{17}, int64_t{18})
                ),
                sexp(al_sym("def")),
                sexp(al_sym("use")),
                sexp(al_sym("calls"))
              ),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191h-med2-x1-tag5-t3",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_ht3h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ht3h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_ht3g"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("and-bm"), int64_t{9}, int64_t{1}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{9}, int64_t{5}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{3}),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_ht3g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ht3g"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{5}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{6}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191h-low1-x1-nt5-t1",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_ht1h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ht1h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_ht1g"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("and-bm"), int64_t{9}, int64_t{1}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{9}, int64_t{5}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{3}),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_ht1g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ht1g"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl"), int64_t{1}, "xfn_ht1g"),
              sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{5}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{6}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191h-low2-wr-lsl-scaled-d1",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_hd1h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hd1h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_hd1f"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_hd1f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hd1f"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("ldur-x"), int64_t{9}, int64_t{19}, int64_t{3}),
              sexp(al_sym("cmp-r-lsl"), int64_t{20}, int64_t{9}, int64_t{3}),
              sexp(al_sym("bcond"), "cs", ".Lno"),
              sexp(al_sym("add-i"), int64_t{10}, int64_t{19}, int64_t{11}),
              sexp(al_sym("movz"), int64_t{11}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-rx"), int64_t{11}, int64_t{10}, int64_t{20}, int64_t{1}),
              sexp(al_sym("lbl"), ".Lno"),
              sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x1 to xfn_hd1f (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191h-low2-wr-ubfm-scaled-d1c",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_hd1ch",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hd1ch"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_hd1cf"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_hd1cf",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hd1cf"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("ldur-x"), int64_t{9}, int64_t{19}, int64_t{3}),
              sexp(al_sym("ubfm"), int64_t{12}, int64_t{9}, int64_t{61}, int64_t{60}),
              sexp(al_sym("cmp-r"), int64_t{20}, int64_t{12}),
              sexp(al_sym("bcond"), "cs", ".Lno"),
              sexp(al_sym("add-i"), int64_t{10}, int64_t{19}, int64_t{11}),
              sexp(al_sym("movz"), int64_t{11}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-rx"), int64_t{11}, int64_t{10}, int64_t{20}, int64_t{1}),
              sexp(al_sym("lbl"), ".Lno"),
              sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x1 to xfn_hd1cf (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191h-low2-wr-stale-v-d2",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_hd2h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hd2h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{2}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_hd2f"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_hd2f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hd2f"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("stp-off"), int64_t{21}, int64_t{22}, int64_t{31}, int64_t{2}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
              sexp(al_sym("mov-rr"), int64_t{21}, int64_t{2}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("add-i"), int64_t{22}, int64_t{19}, int64_t{11}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{20}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{20}),
              sexp(al_sym("ldur-x"), int64_t{9}, int64_t{19}, int64_t{3}),
              sexp(al_sym("cmp-r"), int64_t{21}, int64_t{9}),
              sexp(al_sym("bcond"), "cs", ".Lno"),
              sexp(al_sym("movz"), int64_t{11}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-rx"), int64_t{11}, int64_t{22}, int64_t{21}, int64_t{1}),
              sexp(al_sym("lbl"), ".Lno"),
              sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("ldp-off"), int64_t{21}, int64_t{22}, int64_t{31}, int64_t{2}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x2 to xfn_hd2f (stores through parameter)"
    ),
    al_list(
      "a64-neg-r509-wr-fakelen-elem",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_hp2h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hp2h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_hp2f"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_hp2f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hp2f"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("ldur-x"), int64_t{9}, int64_t{19}, int64_t{3}),
              sexp(al_sym("cmp-r"), int64_t{20}, int64_t{9}),
              sexp(al_sym("bcond"), "cs", ".Lno"),
              sexp(al_sym("add-i"), int64_t{10}, int64_t{19}, int64_t{11}),
              sexp(al_sym("movz"), int64_t{11}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-rx"), int64_t{11}, int64_t{10}, int64_t{20}, int64_t{1}),
              sexp(al_sym("lbl"), ".Lno"),
              sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x1 to xfn_hp2f (stores through parameter)"
    ),
    al_list(
      "a64-neg-r509-wr-fakelen-byte",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_hp3h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hp3h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_hp3f"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_hp3f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hp3f"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("ldur-x"), int64_t{9}, int64_t{19}, int64_t{3}),
              sexp(al_sym("cmp-r-lsl"), int64_t{20}, int64_t{9}, int64_t{3}),
              sexp(al_sym("bcond"), "cs", ".Lno"),
              sexp(al_sym("add-i"), int64_t{10}, int64_t{19}, int64_t{11}),
              sexp(al_sym("movz"), int64_t{11}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-rx"), int64_t{11}, int64_t{10}, int64_t{20}, int64_t{0}),
              sexp(al_sym("lbl"), ".Lno"),
              sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x1 to xfn_hp3f (stores through parameter)"
    ),
  };
}

/// Negative AArch64 fixtures (R191h LOW-3): pin the 6 remaining guards (MED1a, MED1d, Y01, Y03, Y07, Y09).
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191h_cases_c() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r191h-low3-med1a-base-ldurd",
      true,
      xav_a64_r191h_v2_str_dump(
        "xfn_he4",
        "hello",
        sexp(
          sexp(al_sym("lbl"), "xfn_he4"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
          sexp(al_sym("ldur-d"), int64_t{0}, int64_t{0}, int64_t{200}),
          sexp(al_sym("fmov-xd"), int64_t{2}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{2}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-r191h-low3-med1d-unbnd-ldrrb",
      true,
      xav_a64_r191h_v2_str_dump(
        "xfn_he5",
        "hello",
        sexp(
          sexp(al_sym("lbl"), "xfn_he5"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("ldr-rb"), int64_t{2}, int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{2}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-r191h-low3-y01-cset-stale",
      true,
      xav_a64_r191h_v2_str_dump(
        "xfn_hy01",
        "hello",
        sexp(
          sexp(al_sym("lbl"), "xfn_hy01"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{5}),
          sexp(al_sym("cset"), int64_t{2}, "lo"),
          sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{64}),
          sexp(al_sym("cbz"), int64_t{2}, ".Le"),
          sexp(al_sym("ldr-rb"), int64_t{3}, int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{3}, int64_t{0}),
          sexp(al_sym("lbl"), ".Le"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x3"
    ),
    al_list(
      "a64-neg-r191h-low3-y03-wr-nobound",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_hy03h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hy03h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_hy03f"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_hy03f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hy03f"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("ldur-x"), int64_t{9}, int64_t{19}, int64_t{3}),
              sexp(al_sym("add-i"), int64_t{10}, int64_t{19}, int64_t{11}),
              sexp(al_sym("movz"), int64_t{11}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-rx"), int64_t{11}, int64_t{10}, int64_t{20}, int64_t{1}),
              sexp(al_sym("lbl"), ".Lno"),
              sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x1 to xfn_hy03f (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191h-low3-y07-wr-othervec",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_hy07h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hy07h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl-add"), int64_t{2}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_hy07f"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_hy07f",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_hy07f"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("stp-off"), int64_t{21}, int64_t{22}, int64_t{31}, int64_t{2}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
              sexp(al_sym("mov-rr"), int64_t{21}, int64_t{2}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("add-i"), int64_t{22}, int64_t{19}, int64_t{11}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{20}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("ldur-x"), int64_t{9}, int64_t{20}, int64_t{3}),
              sexp(al_sym("cmp-r"), int64_t{21}, int64_t{9}),
              sexp(al_sym("bcond"), "cs", ".Lno"),
              sexp(al_sym("movz"), int64_t{11}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-rx"), int64_t{11}, int64_t{22}, int64_t{21}, int64_t{1}),
              sexp(al_sym("lbl"), ".Lno"),
              sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("ldp-off"), int64_t{21}, int64_t{22}, int64_t{31}, int64_t{2}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x2 to xfn_hy07f (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191h-low3-y09-pay-step",
      true,
      xav_a64_r191h_v2_str_dump(
        "xfn_hy09",
        "hello",
        sexp(
          sexp(al_sym("lbl"), "xfn_hy09"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{100}),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{5}),
          sexp(al_sym("bcond"), "cs", ".Le"),
          sexp(al_sym("ldr-rb"), int64_t{3}, int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{3}, int64_t{0}),
          sexp(al_sym("lbl"), ".Le"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x3"
    ),
  };
}

/// Negative AArch64 fixtures (R191i/R191j/R191k): pin R509 MED-2 (`movk` hw=0 clearing `nt5`), 3 LOW-1 meta-step guards
/// (alu2 `t6`, `ldur-x` reload, `ldp-off` reload), 4 MED-1 store-through-param regressions, 2 `.Ltm` soundness pins, and
/// the R536 `393`-join / `.Ltm` soundness pins (appended via `xav-a64-neg-r536-cases`).
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r191i_cases() {
  const auto x1_caller = sexp(
    sexp(al_sym("lbl"), "xfn_ih"),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    sexp(al_sym("bl"), "xfn_ig"),
    sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
    sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
    sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
    sexp(al_sym("and-bm"), int64_t{9}, int64_t{1}, int64_t{0}, int64_t{2}),
    sexp(al_sym("cmp-i"), int64_t{9}, int64_t{5}),
    sexp(al_sym("bcond"), "ne", ".Lskip"),
    sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
    sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{3}),
    sexp(al_sym("lbl"), ".Lskip"),
    sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
    sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    sexp(al_sym("ret"))
  );
  const auto wr_caller = sexp(
    sexp(al_sym("lbl"), "xfn_iwh"),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
    sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
    sexp(al_sym("bl"), "xfn_iwf"),
    sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
    sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    sexp(al_sym("ret"))
  );
  const auto ltm_sink = sexp(
    sexp(al_sym("lbl"), "xfn_jws"),
    sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
    sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{3}),
    sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
    sexp(al_sym("ret"))
  );
  return al_append(al_list(
    al_list(
      "a64-neg-r191i-med2-x1-movk-tag5",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list("xfn_ih", int64_t{0}, int64_t{32}, true, x1_caller),
          al_list(
            "xfn_ig",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ig"),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("movk"), int64_t{1}, int64_t{5}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{6}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191i-med2-x0-movk-tag5",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_ih0",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ih0"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_ig0"),
              sexp(al_sym("and-bm"), int64_t{9}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{9}, int64_t{5}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{3}),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_ig0",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ig0"),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{5}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-r191i-low1-alu2-t6",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list("xfn_ih", int64_t{0}, int64_t{32}, true, x1_caller),
          al_list(
            "xfn_ig",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ig"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("adr-lbl"), int64_t{1}, "xfn_ig"),
              sexp(al_sym("adr-lbl-add"), int64_t{9}, "xstr_7", int64_t{5}),
              sexp(al_sym("orr-r"), int64_t{1}, int64_t{9}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{6}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191i-low1-ldx-reload",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list("xfn_ih", int64_t{0}, int64_t{32}, true, x1_caller),
          al_list(
            "xfn_ig",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ig"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("adr-lbl-add"), int64_t{9}, "xstr_7", int64_t{5}),
              sexp(al_sym("stur-x"), int64_t{9}, int64_t{31}, int64_t{0}),
              sexp(al_sym("adr-lbl"), int64_t{1}, "xfn_ig"),
              sexp(al_sym("ldur-x"), int64_t{1}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{6}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191i-low1-ldp-reload",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list("xfn_ih", int64_t{0}, int64_t{32}, true, x1_caller),
          al_list(
            "xfn_ig",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ig"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("adr-lbl-add"), int64_t{9}, "xstr_7", int64_t{5}),
              sexp(al_sym("stp-off"), int64_t{9}, int64_t{9}, int64_t{31}, int64_t{0}),
              sexp(al_sym("adr-lbl"), int64_t{1}, "xfn_ig"),
              sexp(al_sym("ldp-off"), int64_t{1}, int64_t{2}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{6}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-r191i-med1-wr-keyed-len",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list("xfn_iwh", int64_t{0}, int64_t{32}, true, wr_caller),
          al_list(
            "xfn_iwf",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_iwf"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("ldur-x"), int64_t{9}, int64_t{19}, int64_t{3}),
              sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{100}),
              sexp(al_sym("cmp-r"), int64_t{20}, int64_t{9}),
              sexp(al_sym("bcond"), "cs", ".Lno"),
              sexp(al_sym("add-i"), int64_t{10}, int64_t{19}, int64_t{11}),
              sexp(al_sym("movz"), int64_t{11}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-rx"), int64_t{11}, int64_t{10}, int64_t{20}, int64_t{1}),
              sexp(al_sym("lbl"), ".Lno"),
              sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191i-med1-wr-lsl-bytelen",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list("xfn_iwh", int64_t{0}, int64_t{32}, true, wr_caller),
          al_list(
            "xfn_iwf",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_iwf"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("ldur-x"), int64_t{9}, int64_t{19}, int64_t{3}),
              sexp(al_sym("ubfm"), int64_t{12}, int64_t{9}, int64_t{61}, int64_t{60}),
              sexp(al_sym("cmp-r-lsl"), int64_t{20}, int64_t{12}, int64_t{3}),
              sexp(al_sym("bcond"), "cs", ".Lno"),
              sexp(al_sym("add-i"), int64_t{10}, int64_t{19}, int64_t{11}),
              sexp(al_sym("movz"), int64_t{11}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-rx"), int64_t{11}, int64_t{10}, int64_t{20}, int64_t{0}),
              sexp(al_sym("lbl"), ".Lno"),
              sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191i-med1-wr-ubfm-twice",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list("xfn_iwh", int64_t{0}, int64_t{32}, true, wr_caller),
          al_list(
            "xfn_iwf",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_iwf"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("ldur-x"), int64_t{9}, int64_t{19}, int64_t{3}),
              sexp(al_sym("ubfm"), int64_t{12}, int64_t{9}, int64_t{61}, int64_t{60}),
              sexp(al_sym("ubfm"), int64_t{13}, int64_t{12}, int64_t{61}, int64_t{60}),
              sexp(al_sym("cmp-r"), int64_t{20}, int64_t{13}),
              sexp(al_sym("bcond"), "cs", ".Lno"),
              sexp(al_sym("add-i"), int64_t{10}, int64_t{19}, int64_t{11}),
              sexp(al_sym("movz"), int64_t{11}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-rx"), int64_t{11}, int64_t{10}, int64_t{20}, int64_t{0}),
              sexp(al_sym("lbl"), ".Lno"),
              sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191i-med1-wr-strq-elem",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list("xfn_iwh", int64_t{0}, int64_t{32}, true, wr_caller),
          al_list(
            "xfn_iwf",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_iwf"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
              sexp(al_sym("sub-i"), int64_t{0}, int64_t{19}, int64_t{5}),
              sexp(al_sym("bl"), "rt_w1d_vec_writable"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lno"),
              sexp(al_sym("ldur-x"), int64_t{9}, int64_t{19}, int64_t{3}),
              sexp(al_sym("cmp-r"), int64_t{20}, int64_t{9}),
              sexp(al_sym("bcond"), "cs", ".Lno"),
              sexp(al_sym("add-i"), int64_t{10}, int64_t{19}, int64_t{11}),
              sexp(al_sym("ldur-q"), int64_t{0}, int64_t{31}, int64_t{0}),
              sexp(al_sym("str-rq"), int64_t{0}, int64_t{10}, int64_t{20}, int64_t{1}),
              sexp(al_sym("lbl"), ".Lno"),
              sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191j-o2-ltm-two-errk",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_j1c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_j1c"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_j1g"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12112}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_jws"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_j1g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_j1g"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Le2"),
              sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}),
              sexp(al_sym("bcond"), "eq", ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Le2"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12112}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_jws", int64_t{0}, int64_t{32}, true, ltm_sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ),
    al_list(
      "a64-neg-r191j-o2-ltm-x1-reclobber",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_j2c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_j2c"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_j2g"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_jws"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_j2g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_j2g"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_jws", int64_t{0}, int64_t{32}, true, ltm_sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    )
  ), al_append(xav_a64_neg_r536_cases(ltm_sink), xav_a64_neg_r672_sip_cases()));
}

/// Negative AArch64 fixtures (R536): pin `393` join disagreement, `.Ltm` x0/x1 rewrites, Err1/Ok/Err2 order, and `390`.
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r536_cases(std::vector<AlVal> ltm_sink) {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r536-dr-mismatch-join",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_k6c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_k6c"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
              sexp(al_sym("bl"), "xfn_k6g"),
              sexp(al_sym("bl"), "xfn_jws"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_k6g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_k6g"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{2}, ".Lq"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lpb"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{9}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Lj0"),
              sexp(al_sym("lbl"), ".Lpb"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{9}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Lj0"),
              sexp(al_sym("movz"), int64_t{1}, int64_t{12112}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{1}, int64_t{341}, int64_t{1}),
              sexp(al_sym("b"), ".Lj2"),
              sexp(al_sym("lbl"), ".Lq"),
              sexp(al_sym("cbz"), int64_t{0}, ".Lqb"),
              sexp(al_sym("movz"), int64_t{1}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{1}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{9}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Lj1"),
              sexp(al_sym("lbl"), ".Lqb"),
              sexp(al_sym("movz"), int64_t{9}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Lj1"),
              sexp(al_sym("b"), ".Lj2"),
              sexp(al_sym("lbl"), ".Lj2"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12112}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{1}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lout"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret")),
              sexp(al_sym("lbl"), ".Lout"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_jws", int64_t{0}, int64_t{32}, true, ltm_sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ),
    al_list(
      "a64-neg-r536-ltm-x0-rewrite",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_k7c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_k7c"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_k7g"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12112}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_jws"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_k7g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_k7g"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stur-x"), int64_t{21}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("cbz"), int64_t{0}, ".Le2"),
              sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}),
              sexp(al_sym("bcond"), "eq", ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("mov-rr"), int64_t{21}, int64_t{1}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Le2"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{8}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldur-x"), int64_t{21}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_jws", int64_t{0}, int64_t{32}, true, ltm_sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ),
    al_list(
      "a64-neg-r536-ltm-x1-rewrite-x9-kept",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_k8c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_k8c"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_k8g"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_jws"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_k8g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_k8g"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stur-x"), int64_t{21}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("cbz"), int64_t{0}, ".Le2"),
              sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}),
              sexp(al_sym("bcond"), "eq", ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("mov-rr"), int64_t{9}, int64_t{1}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Le2"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("adr-lbl"), int64_t{1}, "xstr_7"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldur-x"), int64_t{21}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_jws", int64_t{0}, int64_t{32}, true, ltm_sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ),
    al_list(
      "a64-neg-r536-ltm-order-e1-ok-e2",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_k9c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_k9c"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_k9g"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12112}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_jws"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_k9g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_k9g"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lok"),
              sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}),
              sexp(al_sym("bcond"), "eq", ".Le2"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Le2"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12112}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_jws", int64_t{0}, int64_t{32}, true, ltm_sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ),
    al_list(
      "a64-neg-r536-movrr0-x9-with-390",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_kac",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_kac"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_kag"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12112}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_jws"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_kag",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_kag"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lok"),
              sexp(al_sym("movz"), int64_t{1}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{1}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{9}, int64_t{12112}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{9}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cbz"), int64_t{2}, ".Lsw"),
              sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Lsw"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_jws", int64_t{0}, int64_t{32}, true, ltm_sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ),
    al_list(
      "a64-neg-r581-disc-clobber-no-copy",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r581nc",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r581nc"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_r581ng"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{2}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("bl"), "xfn_jws"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r581ng",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r581ng"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_jws", int64_t{0}, int64_t{32}, true, ltm_sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ),
    al_list(
      "a64-neg-r581-paired-csel-diff-cc",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r581dc",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r581dc"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stur-x"), int64_t{21}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("adr-lbl-add"), int64_t{2}, "xstr_7", int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{3}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{4}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{4}, int64_t{341}, int64_t{1}),
              sexp(al_sym("csel"), int64_t{3}, int64_t{3}, int64_t{4}, "ne"),
              sexp(al_sym("csel"), int64_t{21}, int64_t{0}, int64_t{2}, "eq"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{3}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{21}),
              sexp(al_sym("bl"), "xfn_jws"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{21}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_jws", int64_t{0}, int64_t{32}, true, ltm_sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ),
    al_list(
      "a64-neg-r581-paired-csel-same-k",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r581sk",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r581sk"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stur-x"), int64_t{21}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("adr-lbl-add"), int64_t{2}, "xstr_7", int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{3}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{4}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{4}, int64_t{341}, int64_t{1}),
              sexp(al_sym("csel"), int64_t{3}, int64_t{3}, int64_t{4}, "ne"),
              sexp(al_sym("csel"), int64_t{21}, int64_t{0}, int64_t{2}, "ne"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{3}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{21}),
              sexp(al_sym("bl"), "xfn_jws"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ldur-x"), int64_t{21}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_jws", int64_t{0}, int64_t{32}, true, ltm_sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ),
  };
}

/// R672 negative SIP fixtures: high TC slot `TCB+768` (`k=32`) exact pass-through.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r672_sip_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r672-hi-tc-slot-exact",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r672tcnc",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r672tcnc"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("str-x"), int64_t{1}, int64_t{28}, int64_t{768}),
              sexp(al_sym("bl"), "xfn_r672tcng"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r672tcng",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r672tcng"),
              sexp(al_sym("ldr-x"), int64_t{2}, int64_t{28}, int64_t{768}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{2}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "xfn_r672tcnc@5: forbidden static code/data label address passed in tc to xfn_r672tcng"
    ),
    al_list(
      "a64-neg-rt-err-i64-msg-returns",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_imsg",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_imsg"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
              sexp(al_sym("bl"), "rt_err_i64_msg"),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "non-user-callable runtime routine: rt_err_i64_msg"
    ),
    al_list(
      "a64-neg-slice-off3-keeps-taint",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_slc3c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_slc3c"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_slc3g"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_slc3g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_slc3g"),
              sexp(al_sym("and-bm"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{1}, int64_t{5}),
              sexp(al_sym("bcond"), "ne", ".Le"),
              sexp(al_sym("ldur-x"), int64_t{1}, int64_t{0}, int64_t{-5}),
              sexp(al_sym("and-bm"), int64_t{1}, int64_t{1}, int64_t{61}, int64_t{4}),
              sexp(al_sym("cmp-i"), int64_t{1}, int64_t{200}),
              sexp(al_sym("bcond"), "ne", ".Le"),
              sexp(al_sym("ldur-x"), int64_t{2}, int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{2}, int64_t{3}),
              sexp(al_sym("lbl"), ".Le"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      "xfn_slc3c@4: forbidden static code/data label address passed in x0 to xfn_slc3g (stores through parameter)"
    ),
  };
}

/// Positive AArch64 fixtures (R191h/R191i/R191j): add-i bound tightening, `movk hw=1` controls, and `-O2` `.Ltm` MV epilogue.
[[nodiscard]] std::vector<AlVal> xav_a64_r191h_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-pos-f64v-off3-len",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_fv3c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_fv3c"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("bl"), "xfn_fv3g"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_fv3g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_fv3g"),
              sexp(al_sym("and-bm"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{1}, int64_t{5}),
              sexp(al_sym("bcond"), "ne", ".Le"),
              sexp(al_sym("ldur-x"), int64_t{1}, int64_t{0}, int64_t{-5}),
              sexp(al_sym("and-bm"), int64_t{1}, int64_t{1}, int64_t{61}, int64_t{4}),
              sexp(al_sym("cmp-i"), int64_t{1}, int64_t{56}),
              sexp(al_sym("bcond"), "ne", ".Le"),
              sexp(al_sym("ldur-x"), int64_t{2}, int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{2}, int64_t{3}),
              sexp(al_sym("lbl"), ".Le"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    al_list(
      "a64-pos-r191h-med1-distinct-src",
      true,
      xav_a64_r191h_v2_str_dump(
        "xfn_hp1",
        "hello",
        sexp(
          sexp(al_sym("lbl"), "xfn_hp1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{2}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{14}),
          sexp(al_sym("and-bm"), int64_t{1}, int64_t{1}, int64_t{0}, int64_t{7}),
          sexp(al_sym("add-i"), int64_t{3}, int64_t{1}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{3}, int64_t{5}),
          sexp(al_sym("bcond"), "cs", ".Le"),
          sexp(al_sym("ldr-rb"), int64_t{2}, int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{2}, int64_t{0}),
          sexp(al_sym("lbl"), ".Le"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r191i-med2-x1-movk-hi16",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_ip1h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ip1h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_ip1g"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("and-bm"), int64_t{9}, int64_t{1}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{9}, int64_t{5}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{1}, int64_t{3}),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_ip1g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ip1g"),
              sexp(al_sym("adr-lbl"), int64_t{1}, "xfn_ip1g"),
              sexp(al_sym("movk"), int64_t{1}, int64_t{5}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{6}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{7}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{8}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    al_list(
      "a64-pos-r191i-med2-x0-movk-hi16",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_ip0h",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ip0h"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("bl"), "xfn_ip0g"),
              sexp(al_sym("and-bm"), int64_t{9}, int64_t{0}, int64_t{0}, int64_t{2}),
              sexp(al_sym("cmp-i"), int64_t{9}, int64_t{5}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{3}),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_ip0g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_ip0g"),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{5}, int64_t{1}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    al_list(
      "a64-pos-r191j-o2-ltm-disc-clear",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_jp1c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_jp1c"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_jp1g"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_jp1s"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_jp1g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_jp1g"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stur-x"), int64_t{21}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("cbz"), int64_t{0}, ".Le2"),
              sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}),
              sexp(al_sym("bcond"), "eq", ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("mov-rr"), int64_t{21}, int64_t{1}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Le2"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldur-x"), int64_t{21}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_jp1s",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_jp1s"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    al_list(
      "a64-pos-r191j-o2-ltm-movrr01",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_jp2c",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_jp2c"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_jp2g"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_jp2s"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_jp2g",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_jp2g"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lok"),
              sexp(al_sym("movz"), int64_t{1}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{1}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}),
              sexp(al_sym("bcond"), "ne", ".Le2"),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Lsw"),
              sexp(al_sym("lbl"), ".Le2"),
              sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_8", int64_t{2}),
              sexp(al_sym("lbl"), ".Lsw"),
              sexp(al_sym("mov-rr"), int64_t{16}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{16}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_jp2s",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_jp2s"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    al_list(
      "a64-pos-r581-disc-movrr-dreg-diamond",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r581pc",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r581pc"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lalt"),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_r581pg"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("mov-rr"), int64_t{2}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("b"), ".Lj"),
              sexp(al_sym("lbl"), ".Lalt"),
              sexp(al_sym("movz"), int64_t{2}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{2}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Lj"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{2}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("bl"), "xfn_r581ps"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r581pg",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r581pg"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r581ps",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r581ps"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    al_list(
      "a64-pos-r581-paired-csel-disc",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r581qc",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r581qc"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_r581qg"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_r581qs"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r581qg",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r581qg"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
              sexp(al_sym("stur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("adr-lbl-add"), int64_t{3}, "xstr_7", int64_t{2}),
              sexp(al_sym("cbnz"), int64_t{2}, ".Lerr"),
              sexp(al_sym("movz"), int64_t{4}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{4}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{5}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}),
              sexp(al_sym("csel"), int64_t{4}, int64_t{4}, int64_t{5}, "ls"),
              sexp(al_sym("csel"), int64_t{19}, int64_t{1}, int64_t{3}, "ls"),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{4}),
              sexp(al_sym("b"), ".Lj"),
              sexp(al_sym("lbl"), ".Lerr"),
              sexp(al_sym("movz"), int64_t{1}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{1}, int64_t{341}, int64_t{1}),
              sexp(al_sym("mov-rr"), int64_t{19}, int64_t{3}),
              sexp(al_sym("lbl"), ".Lj"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{1}, int64_t{16}),
              sexp(al_sym("bcond"), "eq", ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{19}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{19}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r581qs",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r581qs"),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    al_list(
      "a64-pos-r672-hi-tc-slot-exact",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r672tcpc",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r672tcpc"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
              sexp(al_sym("str-x"), int64_t{1}, int64_t{28}, int64_t{512}),
              sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{768}),
              sexp(al_sym("bl"), "xfn_r672tcpg"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r672tcpg",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r672tcpg"),
              sexp(al_sym("ldr-x"), int64_t{2}, int64_t{28}, int64_t{768}),
              sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
              sexp(al_sym("stur-x"), int64_t{5}, int64_t{2}, int64_t{3}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
  };
}

