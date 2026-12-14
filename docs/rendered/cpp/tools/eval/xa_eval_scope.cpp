// [Alien pure view (cpp) | 38 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] AlVal xae_bind_name(auto b);
[[nodiscard]] XaeStrSet xae_bind_one(auto nm, XaeStrSet bnd);
[[nodiscard]] AlVal xae_pat_vars(auto p);
[[nodiscard]] std::vector<AlVal> xae_uses_let(auto x, std::string hn, XaeStrSet bnd, std::vector<AlVal> rem);
[[nodiscard]] std::vector<AlVal> xae_uses_let_inits(auto bs, bool seq, XaeStrSet bnd, std::vector<AlVal> stk);
[[nodiscard]] std::vector<AlVal> xae_uses_unquotes(std::vector<AlVal> stk, XaeStrSet bnd, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xae_uses_steps(auto xs, XaeStrSet bnd, std::vector<AlVal> stk);
[[nodiscard]] std::vector<AlVal> xae_uses_cond_clauses(auto cs, XaeStrSet bnd, std::vector<AlVal> stk);
[[nodiscard]] bool xae_eff_form_p(auto x);
[[nodiscard]] bool xae_bang_name_p(std::string s);
[[nodiscard]] std::vector<AlVal> xae_uses_specs(auto ps, XaeStrSet bnd, std::vector<AlVal> stk);
[[nodiscard]] std::vector<AlVal> xae_uses_variant_specs(auto vs, std::vector<AlVal> stk);
[[nodiscard]] XaeStrSet xae_trait_uses(auto ms, XaeStrSet acc);
[[nodiscard]] XaeStrSet xae_mod_impl_uses(auto ms, XaeStrSet acc);
[[nodiscard]] XaeStrSet xae_mod_spec_head_set(auto ms, bool skip, XaeStrSet acc);
[[nodiscard]] AlVal xae_trait_elem_name(auto x);
[[nodiscard]] bool xae_kw_name_p(std::string s);
[[nodiscard]] AlVal xae_mod_priv_of_fn(std::string fnm);

/// Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
[[nodiscard]] AlVal xae_list_tail(auto x, int64_t n) {
  if (!al_is_pair(x)) {
    return nullptr;
  } else if (n <= int64_t{0}) {
    return x;
  } else {
    return xae_list_tail(al_tail(x), al_fx_sub(n, int64_t{1}));
  }
}

/// Element `n` of `x`, or nil when `x` is shorter or improper.
[[nodiscard]] AlVal xae_list_nth(auto x, int64_t n) {
  const auto tl = xae_list_tail(x, n);
  if (al_is_pair(tl)) {
    return al_head(tl);
  } else {
    return nullptr;
  }
}

/// Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
[[nodiscard]] XaeStrSet xae_bind_names(auto bs, XaeStrSet bnd) {
  if (!al_is_pair(bs)) {
    return bnd;
  } else {
    return xae_bind_names(al_tail(bs), xae_bind_one(xae_bind_name(al_head(bs)), bnd));
  }
}

/// The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
[[nodiscard]] AlVal xae_bind_name(auto b) {
  if (!al_is_pair(b)) {
    return nullptr;
  } else {
    const auto h = al_head(b);
    if (al_is_sym(h) && (!al_is_null(h))) {
      return h;
    } else if (al_is_pair(h) && al_is_sym(al_head(h)) && (!al_is_null(al_head(h)))) {
      return al_head(h);
    } else {
      return nullptr;
    }
  }
}

/// Adds one binder name to `bnd`.
[[nodiscard]] XaeStrSet xae_bind_one(auto nm, XaeStrSet bnd) {
  if (al_is_null(nm)) {
    return bnd;
  } else {
    return al_put(bnd, al_string_downcase(al_str(nm)), true);
  }
}

/// Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
[[nodiscard]] std::vector<AlVal> xae_uses_push(auto xs, XaeStrSet bnd, std::vector<AlVal> stk) {
  if (!al_is_pair(xs)) {
    return stk;
  } else {
    return xae_uses_push(al_tail(xs), bnd, al_cons(al_cons(al_head(xs), bnd), stk));
  }
}

/// Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
/// `case` (its keys are data, and bind nothing).
[[nodiscard]] std::vector<AlVal> xae_uses_clauses(auto cs, XaeStrSet bnd, bool patp, std::vector<AlVal> stk) {
  if (!al_is_pair(cs)) {
    return stk;
  } else {
    return xae_uses_clauses(
      al_tail(cs),
      bnd,
      patp,
      [&]() -> AlVal {
        const auto c = al_head(cs);
        if (!al_is_pair(c)) {
          return stk;
        } else {
          return xae_uses_push(
            xae_list_tail(c, int64_t{1}),
            al_if(patp, [&]() { return xae_sym_set_loop(xae_pat_vars(al_head(c)), bnd); }, [&]() { return bnd; }),
            stk
          );
        }
      }()
    );
  }
}

/// The variable positions of a match pattern: every element but a constructor head, which names a data variant.
[[nodiscard]] AlVal xae_pat_vars(auto p) {
  if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
    return xae_list_tail(p, int64_t{1});
  } else {
    return al_list(p);
  }
}

/// Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
/// (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
/// the unquoted parts of a quasiquote template do.
[[nodiscard]] XaeStrSet xae_uses_loop(std::vector<AlVal> stk, XaeStrSet acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto bnd = al_tail(it);
    const auto rem = al_tail(stk);
    const auto hn = al_if(al_is_pair(x), [&]() { return xae_top_head(x); }, [&]() { return ""; });
    if (!al_is_pair(x)) {
      return xae_uses_loop(rem, acc);
    } else if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return xae_uses_loop(rem, acc);
    } else if (al_equal(hn, "quasiquote")) {
      return xae_uses_loop(
        xae_uses_unquotes(
          std::vector<AlVal>{al_cons(xae_list_nth(x, int64_t{1}), int64_t{0})},
          bnd,
          rem
        ),
        acc
      );
    } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
      return xae_uses_loop(xae_uses_let(x, hn, bnd, rem), acc);
    } else if (al_equal(hn, "lambda") || al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
      return xae_uses_loop(
        xae_uses_push(
          xae_list_tail(x, (al_equal(hn, "lambda") ? int64_t{2} : int64_t{3})),
          xae_sym_set_loop(al_list(xae_list_nth(x, int64_t{1})), bnd),
          al_if(al_equal(hn, "lambda"), [&]() { return rem; }, [&]() { return xae_uses_push(al_list(xae_list_nth(x, int64_t{2})), bnd, rem); })
        ),
        acc
      );
    } else if (al_equal(hn, "match") || al_equal(hn, "recv-match")) {
      return xae_uses_loop(
        xae_uses_clauses(
          xae_list_tail(x, int64_t{2}),
          bnd,
          true,
          xae_uses_push(al_list(xae_list_nth(x, int64_t{1})), bnd, rem)
        ),
        acc
      );
    } else if (al_equal(hn, "case")) {
      return xae_uses_loop(
        xae_uses_clauses(
          xae_list_tail(x, int64_t{2}),
          bnd,
          false,
          xae_uses_push(al_list(xae_list_nth(x, int64_t{1})), bnd, rem)
        ),
        acc
      );
    } else if (al_equal(hn, "cond")) {
      return xae_uses_loop(xae_uses_cond_clauses(xae_list_tail(x, int64_t{1}), bnd, rem), acc);
    } else if (al_equal(hn, "->>") || al_equal(hn, "->")) {
      return xae_uses_loop(xae_uses_steps(xae_list_tail(x, int64_t{1}), bnd, rem), acc);
    } else {
      const auto h = al_head(x);
      const auto nm = al_if((al_is_sym(h) && (!al_is_null(h))), [&]() { return al_string_downcase(al_str(h)); }, [&]() { return nullptr; });
      const auto acc2 = al_if((al_is_null(nm) || al_has(bnd, nm)), [&]() { return acc; }, [&]() { return al_put(acc, nm, true); });
      return xae_uses_loop(
        xae_uses_push(
          al_if(al_is_pair(h), [&]() { return x; }, [&]() { return xae_list_tail(x, int64_t{1}); }),
          bnd,
          rem
        ),
        acc2
      );
    }
  }
}

/// Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
/// it and a `let` or `par-let` initializer only the outer ones.
[[nodiscard]] std::vector<AlVal> xae_uses_let(auto x, std::string hn, XaeStrSet bnd, std::vector<AlVal> rem) {
  const auto bs = xae_list_nth(x, int64_t{1});
  const auto nb = xae_bind_names(bs, bnd);
  return xae_uses_let_inits(
    bs,
    al_equal(hn, "let*"),
    bnd,
    xae_uses_push(xae_list_tail(x, int64_t{2}), nb, rem)
  );
}

/// Pushes each initializer of a binding list under the binders in scope for it.
[[nodiscard]] std::vector<AlVal> xae_uses_let_inits(auto bs, bool seq, XaeStrSet bnd, std::vector<AlVal> stk) {
  if (!al_is_pair(bs)) {
    return stk;
  } else {
    return xae_uses_let_inits(
      al_tail(bs),
      seq,
      al_if(seq, [&]() { return xae_bind_one(xae_bind_name(al_head(bs)), bnd); }, [&]() { return bnd; }),
      xae_uses_push(xae_list_tail(al_head(bs), int64_t{1}), bnd, stk)
    );
  }
}

/// Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax.
[[nodiscard]] std::vector<AlVal> xae_uses_qq_elems(auto xs, int64_t depth, std::vector<AlVal> stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xae_uses_qq_elems(al_tail(xs), depth, al_cons(al_cons(al_head(xs), depth), stk));
  } else {
    return al_cons(al_cons(xs, depth), stk);
  }
}

/// Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings.
[[nodiscard]] std::vector<AlVal> xae_uses_unquotes(std::vector<AlVal> stk, XaeStrSet bnd, std::vector<AlVal> acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto depth = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_vec(x)) {
      return xae_uses_unquotes(
        xae_mfl_push_vec(x, al_fx_sub(al_len(x), int64_t{1}), depth, rem),
        bnd,
        acc
      );
    } else if (!al_is_pair(x)) {
      return xae_uses_unquotes(rem, bnd, acc);
    } else {
      const auto hn = xae_top_head(x);
      const auto args = al_tail(x);
      const auto unary = (al_is_pair(args) && al_is_null(al_tail(args)));
      if (al_equal(hn, "__xa_vec_lit")) {
        return xae_uses_unquotes(xae_uses_qq_elems(args, depth, rem), bnd, acc);
      } else if (al_truthy(unary) && al_equal(hn, "quasiquote")) {
        return xae_uses_unquotes(
          al_cons(al_cons(al_head(args), al_fx_add(depth, int64_t{1})), rem),
          bnd,
          acc
        );
      } else if (al_truthy(unary) && (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"))) {
        if (depth == int64_t{0}) {
          return xae_uses_unquotes(rem, bnd, al_cons(al_cons(al_head(args), bnd), acc));
        } else {
          return xae_uses_unquotes(
            al_cons(al_cons(al_head(args), al_fx_sub(depth, int64_t{1})), rem),
            bnd,
            acc
          );
        }
      } else {
        return xae_uses_unquotes(
          al_cons(al_cons(al_head(x), depth), al_cons(al_cons(args, depth), rem)),
          bnd,
          acc
        );
      }
    }
  }
}

/// Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
[[nodiscard]] std::vector<AlVal> xae_uses_steps(auto xs, XaeStrSet bnd, std::vector<AlVal> stk) {
  if (!al_is_pair(xs)) {
    return stk;
  } else {
    return xae_uses_steps(
      al_tail(xs),
      bnd,
      al_if((al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))), [&]() { return al_cons(al_cons(al_list(al_head(xs)), bnd), stk); }, [&]() { return al_cons(al_cons(al_head(xs), bnd), stk); })
    );
  }
}

/// Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
[[nodiscard]] std::vector<AlVal> xae_uses_cond_clauses(auto cs, XaeStrSet bnd, std::vector<AlVal> stk) {
  if (!al_is_pair(cs)) {
    return stk;
  } else {
    return xae_uses_cond_clauses(
      al_tail(cs),
      bnd,
      al_if(al_is_pair(al_head(cs)), [&]() { return xae_uses_push(al_head(cs), bnd, stk); }, [&]() { return stk; })
    );
  }
}

/// Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
/// not calls, so the scanner starts after them.
[[nodiscard]] AlVal xae_def_body(auto rest) {
  if (!al_is_pair(rest)) {
    return nullptr;
  } else if (al_is_sym(al_head(rest)) && al_equal(al_str(al_head(rest)), "->")) {
    return xae_def_body(xae_list_tail(rest, int64_t{2}));
  } else if (xae_eff_form_p(al_head(rest))) {
    return xae_def_body(al_tail(rest));
  } else {
    return rest;
  }
}

/// Whether a form is an effect tag (`!io`) or a list of them.
[[nodiscard]] bool xae_eff_form_p(auto x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return xae_bang_name_p(al_str(x));
  } else if (al_is_pair(x) && al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))) {
    return xae_bang_name_p(al_str(al_head(x)));
  } else {
    return false;
  }
}

/// Whether a symbol name starts with `!`.
[[nodiscard]] bool xae_bang_name_p(std::string s) {
  return ((al_len(s) > int64_t{1}) && al_equal(al_sub(s, int64_t{0}, int64_t{1}), "!"));
}

/// Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
[[nodiscard]] XaeStrSet xae_param_names(auto ps, XaeStrSet bnd) {
  if (!al_is_pair(ps)) {
    return bnd;
  } else {
    return xae_param_names(
      al_tail(ps),
      [&]() -> AlVal {
        const auto p = al_head(ps);
        if (al_is_sym(p) && (!al_is_null(p))) {
          return al_put(bnd, al_string_downcase(al_str(p)), true);
        } else if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
          return al_put(bnd, al_string_downcase(al_str(al_head(p))), true);
        } else {
          return bnd;
        }
      }()
    );
  }
}

/// Call heads of one module-body form (the compiler's `xa-mod-form-uses`): a definition's body under its parameter
/// names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
[[nodiscard]] XaeStrSet xae_form_uses(auto f, XaeStrSet acc) {
  const auto hn = xae_top_head(f);
  if (al_equal(hn, "import") || al_equal(hn, "export") || al_equal(hn, "type")) {
    return acc;
  } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
    return xae_uses_loop(xae_uses_specs(xae_list_tail(f, int64_t{2}), AlMap{}, {}), acc);
  } else if (al_equal(hn, "data")) {
    return xae_uses_loop(xae_uses_variant_specs(xae_list_tail(f, int64_t{2}), {}), acc);
  } else if (al_equal(hn, "trait")) {
    return xae_trait_uses(xae_list_tail(f, int64_t{2}), acc);
  } else if (al_equal(hn, "defmacro") && al_is_pair(al_tail(f))) {
    return xae_sym_set_loop(al_list(xae_list_tail(f, int64_t{2})), acc);
  } else if ((al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local")) &&
    al_is_pair(al_tail(f))) {
    const auto bnd = xae_param_names(xae_list_nth(f, int64_t{2}), AlMap{});
    return xae_uses_loop(
      xae_uses_push(
        xae_def_body(xae_list_tail(f, int64_t{3})),
        bnd,
        xae_uses_specs(xae_list_nth(f, int64_t{2}), bnd, {})
      ),
      acc
    );
  } else if (al_equal(hn, "impl") && al_is_pair(al_tail(f))) {
    return xae_mod_impl_uses(xae_list_tail(f, int64_t{2}), acc);
  } else {
    return xae_uses_loop(std::vector<AlVal>{al_cons(f, AlMap{})}, acc);
  }
}

/// Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
[[nodiscard]] std::vector<AlVal> xae_uses_specs(auto ps, XaeStrSet bnd, std::vector<AlVal> stk) {
  if (!al_is_pair(ps)) {
    return stk;
  } else {
    return xae_uses_specs(
      al_tail(ps),
      bnd,
      al_if(al_is_pair(al_head(ps)), [&]() { return xae_uses_push(xae_list_tail(al_head(ps), int64_t{2}), bnd, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes the refinement predicates of every variant's fields in a `data` declaration.
[[nodiscard]] std::vector<AlVal> xae_uses_variant_specs(auto vs, std::vector<AlVal> stk) {
  if (!al_is_pair(vs)) {
    return stk;
  } else {
    return xae_uses_variant_specs(
      al_tail(vs),
      al_if(al_is_pair(al_head(vs)), [&]() { return xae_uses_specs(xae_list_tail(al_head(vs), int64_t{1}), AlMap{}, stk); }, [&]() { return stk; })
    );
  }
}

/// Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
[[nodiscard]] XaeStrSet xae_trait_uses(auto ms, XaeStrSet acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else {
    return xae_trait_uses(
      al_tail(ms),
      [&]() -> AlVal {
        if (al_is_pair(al_head(ms)) &&
          al_is_sym(al_head(al_head(ms))) &&
          al_truthy([&]() -> AlVal {
            const auto h = al_string_downcase(al_str(al_head(al_head(ms))));
            return (al_equal(h, "def") ||
              al_equal(h, "def-") ||
              al_equal(h, "defun") ||
              al_equal(h, "defun-local"));
          }())) {
          return xae_form_uses(al_head(ms), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Call heads of an impl block's method definitions.
[[nodiscard]] XaeStrSet xae_mod_impl_uses(auto ms, XaeStrSet acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else {
    return xae_mod_impl_uses(
      al_tail(ms),
      al_if(al_is_pair(al_head(ms)), [&]() { return xae_form_uses(al_head(ms), acc); }, [&]() { return acc; })
    );
  }
}

/// Call heads of a whole module body.
[[nodiscard]] XaeStrSet xae_mod_body_uses(auto body, XaeStrSet acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else {
    return xae_mod_body_uses(al_tail(body), xae_form_uses(al_head(body), acc));
  }
}

/// Lowercase method names of the `(trait ...)` forms in a module body, as a set.
[[nodiscard]] XaeStrSet xae_mod_own_trait_methods(auto body, XaeStrSet acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else {
    return xae_mod_own_trait_methods(
      al_tail(body),
      al_if(al_equal(xae_top_head(al_head(body)), "trait"), [&]() { return xae_mod_spec_head_set(xae_list_tail(al_head(body), int64_t{2}), false, acc); }, [&]() { return acc; })
    );
  }
}

/// Method names a trait body declares: a signature names itself by its head, a default method by the name after
/// `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
[[nodiscard]] XaeStrSet xae_mod_spec_head_set(auto ms, bool skip, XaeStrSet acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else {
    const auto x = al_head(ms);
    const auto kw = (al_is_sym(x) && (!al_is_null(x)) && xae_kw_name_p(al_str(x)));
    const auto nm = al_if((skip || al_truthy(kw)), [&]() { return nullptr; }, [&]() { return xae_trait_elem_name(x); });
    return xae_mod_spec_head_set(
      al_tail(ms),
      al_truthy(kw),
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_put(acc, al_string_downcase(al_str(nm)), true); })
    );
  }
}

/// Method name of one trait body element, or nil when it declares none.
[[nodiscard]] AlVal xae_trait_elem_name(auto x) {
  if (!al_is_pair(x)) {
    return nullptr;
  } else if (!al_is_sym(al_head(x))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto h = al_string_downcase(al_str(al_head(x)));
    return (al_equal(h, "def") ||
      al_equal(h, "def-") ||
      al_equal(h, "defun") ||
      al_equal(h, "defun-local"));
  }())) {
    const auto hdr = xae_list_nth(x, int64_t{1});
    if (al_is_pair(hdr)) {
      return al_head(hdr);
    } else {
      return hdr;
    }
  } else if (al_string_find(al_str(al_head(x)), "/", int64_t{0}) >= int64_t{0}) {
    return nullptr;
  } else {
    return al_head(x);
  }
}

/// Whether a symbol name is a keyword (`:super`).
[[nodiscard]] bool xae_kw_name_p(std::string s) {
  return ((al_len(s) > int64_t{1}) && al_equal(al_sub(s, int64_t{0}, int64_t{1}), ":"));
}

/// Adds each name of `ks` the body calls to `acc` as `name -> "<what> in module <mname>"`, skipping its own trait
/// methods (`own`); `pfx` is nil for the body's own definitions and macros or the module an import binds `ks` from.
[[nodiscard]] XaeStrMap xae_mod_scope_binds(XaeStrList ks, XaeStrSet own, XaeStrSet uses, auto pfx, std::string mname, XaeStrMap acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xae_mod_scope_binds(
      al_tail(ks),
      own,
      uses,
      pfx,
      mname,
      al_if((al_has(own, al_head(ks)) || (!(al_has(uses, al_head(ks))))), [&]() { return acc; }, [&]() { return al_put(acc, al_head(ks), al_cat(al_if(al_is_null(pfx), [&]() { return al_cat("the definition of ", al_head(ks)); }, [&]() { return al_cat("imported ", pfx, "/", al_head(ks)); }), " in module ", mname)); })
    );
  }
}

/// Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
/// export when there is neither `:as` nor `:only`) to `acc` through `xae-mod-scope-binds`.
[[nodiscard]] XaeStrMap xae_mod_import_binds(auto body, std::unordered_map<std::string, std::vector<AlVal>> modmap, XaeStrSet uses, std::string mname, XaeStrMap acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    const auto tname = [&]() -> AlVal {
      if (al_equal(xae_top_head(f), "import") &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(al_tail(f))) &&
        (!al_is_null(al_head(al_tail(f))))) {
        return al_string_downcase(al_str(al_head(al_tail(f))));
      } else {
        return nullptr;
      }
    }();
    const auto mrec = al_if(al_is_null(tname), [&]() { return nullptr; }, [&]() { return al_get(modmap, tname); });
    const auto opts = [&]() -> AlVal {
      if (al_is_null(mrec)) {
        return nullptr;
      } else {
        return xae_mod_parse_imp_opts(
          al_tail(al_tail(f)),
          tname,
          al_at_c<0>(mrec),
          nullptr,
          AlMap{},
          nullptr
        );
      }
    }();
    const auto ks = al_if((al_is_null(opts) || (!al_is_null(al_at_c<0>(opts)))), [&]() { return nullptr; }, [&]() { return al_map_keys(al_if(al_truthy(al_at_c<2>(opts)), [&]() { return al_at_c<1>(opts); }, [&]() { return al_at_c<0>(mrec); })); });
    return xae_mod_import_binds(
      al_tail(body),
      modmap,
      uses,
      mname,
      xae_mod_scope_binds(ks, AlMap{}, uses, tname, mname, acc)
    );
  }
}

/// Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
/// `name -> "<what> in module <m>"` for the trait-method capture checks.
[[nodiscard]] XaeStrMap xae_mod_scope_binds_all(auto forms, std::unordered_map<std::string, std::vector<AlVal>> modmap, XaeStrMap acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto mname = [&]() -> AlVal {
      if (al_equal(xae_top_head(f), "module") &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(al_tail(f))) &&
        (!al_is_null(al_head(al_tail(f))))) {
        return al_string_downcase(al_str(al_head(al_tail(f))));
      } else {
        return nullptr;
      }
    }();
    const auto mrec = al_if(al_is_null(mname), [&]() { return nullptr; }, [&]() { return al_get(modmap, mname); });
    const auto body = al_if(al_is_null(mrec), [&]() { return nullptr; }, [&]() { return al_tail(al_tail(f)); });
    const auto uses = al_if(al_is_null(mrec), [&]() { return AlMap{}; }, [&]() { return xae_mod_body_uses(body, AlMap{}); });
    return xae_mod_scope_binds_all(
      al_tail(forms),
      modmap,
      [&]() -> AlVal {
        if (al_is_null(mrec)) {
          return acc;
        } else {
          return xae_mod_import_binds(
            body,
            modmap,
            uses,
            mname,
            xae_mod_scope_binds(
              al_map_keys(al_at_c<1>(mrec)),
              xae_mod_own_trait_methods(body, AlMap{}),
              uses,
              nullptr,
              mname,
              acc
            )
          );
        }
      }()
    );
  }
}

/// First `(method . trait)` of the top-level traits of `forms` whose method name is a key of `binds`, or nil.
[[nodiscard]] AlVal xae_mod_trait_bind_hit(auto forms, XaeStrMap binds) {
  if (!al_is_pair(forms)) {
    return nullptr;
  } else {
    const auto f = xae_unwrap_mod_top(al_head(forms));
    const auto hit = [&]() -> AlVal {
      if (al_equal(xae_top_head(f), "trait") &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_head(al_tail(f))) &&
        al_is_sym(al_head(al_head(al_tail(f))))) {
        return xae_trait_macro_hit_ms(
          al_tail(al_tail(f)),
          al_string_downcase(al_str(al_head(al_head(al_tail(f))))),
          binds
        );
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(hit)) {
      return xae_mod_trait_bind_hit(al_tail(forms), binds);
    } else {
      return hit;
    }
  }
}

/// Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
/// binding of `binds` takes and calls.
[[nodiscard]] bool xae_mod_chk_scope_binds(auto forms, XaeStrMap binds) {
  if (al_len(binds) == int64_t{0}) {
    return true;
  } else {
    const auto hit = xae_mod_trait_bind_hit(forms, binds);
    if (al_is_null(hit)) {
      return true;
    } else {
      return al_truthy(xae_raise(al_cat("Trait error: method ", al_head(hit), " of trait ", al_tail(hit), " collides with ", al_get(binds, al_head(hit)))));
    }
  }
}

/// The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil: an impl helper is as private
/// as the trait it implements and a `<mod>/<fn>__xat_<suffix>` specialization as `<mod>/<fn>` (`xa-mod-priv-hit`).
[[nodiscard]] AlVal xae_mod_priv_hit(std::string low, XaeStrMap privmap) {
  const auto pmod = al_get(privmap, low);
  if (!al_is_null(pmod)) {
    return al_cons(low, pmod);
  } else {
    const auto tr = xae_xat_helper_trait(low);
    const auto cut = al_if(al_is_null(tr), [&]() { return xae_xat_rfind(low, "__xat_"); }, [&]() { return int64_t{-1}; });
    if (!al_is_null(tr)) {
      if (al_string_find(tr, "/", int64_t{0}) >= int64_t{0}) {
        return xae_mod_priv_hit(tr, privmap);
      } else {
        return nullptr;
      }
    } else if ((cut > int64_t{0}) && (al_string_find(low, "/", int64_t{0}) >= int64_t{0})) {
      return xae_mod_priv_hit(al_sub(low, int64_t{0}, cut), privmap);
    } else {
      return nullptr;
    }
  }
}

/// Pre-macro privacy audit checking that no form (including defmacro bodies) references another module's private symbols.
[[nodiscard]] AlVal xae_mod_chk_all_privs_pre(auto forms, auto privmap) {
  if ((al_len(privmap) == int64_t{0}) || al_is_null(forms)) {
    return true;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "__xa_mod_top") &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_is_null(al_tail(al_tail(al_tail(f))))) {
        (void)(xae_mod_chk_priv_stk(al_list(al_nth(int64_t{2}, f)), privmap, al_head(al_tail(f))));
        return xae_mod_chk_all_privs_pre(al_tail(forms), privmap);
      } else if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "defmacro")) &&
        al_is_pair(al_tail(f)) &&
        (!al_is_null(xae_def_hdr_name(al_head(al_tail(f)))))) {
        const auto chk = al_if(al_is_pair(al_head(al_tail(f))), [&]() { return al_cons(al_tail(al_head(al_tail(f))), al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); });
        (void)(xae_mod_chk_priv_stk(
          al_list(chk),
          privmap,
          xae_mod_priv_of_fn(al_str(xae_def_hdr_name(al_head(al_tail(f)))))
        ));
        return xae_mod_chk_all_privs_pre(al_tail(forms), privmap);
      } else if ((al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "type")) &&
        al_is_pair(al_tail(f)) &&
        (!al_is_null(xae_def_hdr_name(al_head(al_tail(f)))))) {
        (void)(xae_mod_chk_priv_stk(
          al_list(al_tail(al_tail(f))),
          privmap,
          xae_mod_priv_of_fn(al_str(xae_def_hdr_name(al_head(al_tail(f)))))
        ));
        return xae_mod_chk_all_privs_pre(al_tail(forms), privmap);
      } else if (al_equal(hn, "export")) {
        (void)(xae_mod_chk_export_priv(al_tail(f), privmap));
        return xae_mod_chk_all_privs_pre(al_tail(forms), privmap);
      } else {
        (void)(xae_mod_chk_priv_stk(al_list(f), privmap, nullptr));
        return xae_mod_chk_all_privs_pre(al_tail(forms), privmap);
      }
    } else {
      (void)(xae_mod_chk_priv_stk(al_list(f), privmap, nullptr));
      return xae_mod_chk_all_privs_pre(al_tail(forms), privmap);
    }
  }
}

/// Rejects a top-level `trait` (a macro-generated one included) whose name an unqualified top-level import binds,
/// exactly as module flattening rejects a written one (the compiler's `xa-umac-chk-trait-names`).
[[nodiscard]] bool xae_trait_chk_unqual_names(auto forms, auto unqual) {
  if ((!al_is_pair(forms)) || (al_len(unqual) == int64_t{0})) {
    return true;
  } else {
    const auto f = xae_unwrap_mod_top(al_head(forms));
    const auto tn = [&]() -> AlVal {
      if (al_equal(xae_top_head(f), "trait") &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_head(al_tail(f))) &&
        al_is_sym(al_head(al_head(al_tail(f)))) &&
        (!al_is_null(al_head(al_head(al_tail(f)))))) {
        return al_string_downcase(al_str(al_head(al_head(al_tail(f)))));
      } else {
        return nullptr;
      }
    }();
    const auto hit = al_if(al_is_null(tn), [&]() { return nullptr; }, [&]() { return al_get(unqual, tn); });
    if (al_is_null(hit)) {
      return xae_trait_chk_unqual_names(al_tail(forms), unqual);
    } else {
      return al_truthy(xae_raise(al_cat("Module error: top-level definition of ", tn, " conflicts with imported ", al_tail(hit))));
    }
  }
}

/// Extracts the owning module prefix from a qualified function name, or nil for top-level definitions.
[[nodiscard]] AlVal xae_mod_priv_of_fn(std::string fnm) {
  const auto low = al_string_downcase(fnm);
  const auto sl = xae_mod_last_slash(low, int64_t{0}, int64_t{-1});
  if (sl < int64_t{0}) {
    return nullptr;
  } else {
    return al_sub(low, int64_t{0}, sl);
  }
}

