// [Alien pure view (cpp) | 52 fns, 0 structs | 2 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
  } else { (void)a; (void)b; return AlVal{}; }
}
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }

namespace acr_ws_wire {

// export: u16-be-at, u32-be-at, acr-ws-sha1, acr-ws-base64-encode, acr-ws-accept-key, ws-valid-client-key-p, bytes-ct-eq, acr-ws-rand-bytes, trim-ows, wire-atom-p, header-has-token-ci, head-framing-ok-p, parse-headers-loop, ws-xor-mask-chunks, ws-unmask, encode-ws-frame, ws-valid-utf8-p, encode-close-payload, ws-valid-opcode-p, ws-valid-close-code-p, ws-fast-plen

/// Encode an unsigned 32-bit word as 4 big-endian bytes.
// local
[[nodiscard]] std::string bytes_u32_be(int64_t v) {
  return al_cat(al_bytes_byte((al_shr(v, int64_t{24}) & int64_t{255})), al_bytes_byte((al_shr(v, int64_t{16}) & int64_t{255})), al_bytes_byte((al_shr(v, int64_t{8}) & int64_t{255})), al_bytes_byte((v & int64_t{255})));
}

/// Encode an unsigned 16-bit word as 2 big-endian bytes.
// local
[[nodiscard]] std::string bytes_u16_be(int64_t v) {
  return al_cat(al_bytes_byte((al_shr(v, int64_t{8}) & int64_t{255})), al_bytes_byte((v & int64_t{255})));
}

/// Read an unsigned 16-bit big-endian integer from s at byte offset i.
[[nodiscard]] int64_t u16_be_at(std::string s, int64_t i) {
  return (al_shl(al_at(s, i), int64_t{8}) | al_at(s, al_fx_add(i, int64_t{1})));
}

/// Read an unsigned 32-bit big-endian integer from s at byte offset i.
[[nodiscard]] int64_t u32_be_at(std::string s, int64_t i) {
  return (al_shl(u16_be_at(s, i), int64_t{16}) | u16_be_at(s, al_fx_add(i, int64_t{2})));
}

/// Compute the raw 20-byte SHA-1 digest of msg for RFC 6455 Sec-WebSocket-Accept.
[[nodiscard]] std::string acr_ws_sha1(std::string msg) {
  return bytes_sha1(msg);
}

/// Map a 6-bit index 0..63 to its RFC 4648 standard Base64 character byte.
// local
[[nodiscard]] std::string b64_char_byte(int64_t idx) {
  return al_bytes_byte([&]() -> AlVal {
    if (idx < int64_t{26}) {
      return al_fx_add(int64_t{65}, idx);
    } else if (idx < int64_t{52}) {
      return al_fx_add(int64_t{71}, idx);
    } else if (idx < int64_t{62}) {
      return al_fx_sub(idx, int64_t{4});
    } else if (idx == int64_t{62}) {
      return int64_t{43};
    } else {
      return int64_t{47};
    }
  }());
}

/// Encode 3-byte triplets from data[i..n) into reversed 4-char chunks.
// local
[[nodiscard]] std::string b64_enc_loop(std::string data, int64_t i, int64_t n, std::vector<std::string> acc) {
  const auto rem = al_fx_sub(n, i);
  if (rem <= int64_t{0}) {
    return al_bytes_concat(al_reverse(acc));
  } else if (rem >= int64_t{3}) {
    const auto b0 = al_at(data, i);
    const auto b1 = al_at(data, al_fx_add(i, int64_t{1}));
    const auto b2 = al_at(data, al_fx_add(i, int64_t{2}));
    const auto c0 = b64_char_byte(al_shr(b0, int64_t{2}));
    const auto c1 = b64_char_byte((al_shl((b0 & int64_t{3}), int64_t{4}) | al_shr(b1, int64_t{4})));
    const auto c2 = b64_char_byte((al_shl((b1 & int64_t{15}), int64_t{2}) | al_shr(b2, int64_t{6})));
    const auto c3 = b64_char_byte((b2 & int64_t{63}));
    return b64_enc_loop(data, al_fx_add(i, int64_t{3}), n, al_cons(al_cat(c0, c1, c2, c3), acc));
  } else if (rem == int64_t{2}) {
    const auto b0 = al_at(data, i);
    const auto b1 = al_at(data, al_fx_add(i, int64_t{1}));
    const auto c0 = b64_char_byte(al_shr(b0, int64_t{2}));
    const auto c1 = b64_char_byte((al_shl((b0 & int64_t{3}), int64_t{4}) | al_shr(b1, int64_t{4})));
    const auto c2 = b64_char_byte(al_shl((b1 & int64_t{15}), int64_t{2}));
    return al_bytes_concat(al_reverse(al_cons(al_cat(c0, c1, c2, "="), acc)));
  } else {
    const auto b0 = al_at(data, i);
    const auto c0 = b64_char_byte(al_shr(b0, int64_t{2}));
    const auto c1 = b64_char_byte(al_shl((b0 & int64_t{3}), int64_t{4}));
    return al_bytes_concat(al_reverse(al_cons(al_cat(c0, c1, "=="), acc)));
  }
}

/// Encode raw byte string data using standard RFC 4648 Base64 with '=' padding.
[[nodiscard]] std::string acr_ws_base64_encode(std::string data) {
  return b64_enc_loop(data, int64_t{0}, al_len(data), {});
}

/// Compute RFC 6455 Sec-WebSocket-Accept = Base64(SHA-1(key + GUID)).
[[nodiscard]] std::string acr_ws_accept_key(std::string client_key) {
  return acr_ws_base64_encode(acr_ws_sha1(al_cat(client_key, "258EAFA5-E914-47DA-95CA-C5AB0DC85B11")));
}

/// Return t if c is a valid RFC 4648 Base64 data character (A-Z, a-z, 0-9, +, /).
// local
[[nodiscard]] bool b64_data_char_p(int64_t c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{48}) && (c <= int64_t{57})) ||
    (c == int64_t{43}) ||
    (c == int64_t{47}));
}

/// Validate that s[i..end) contains only Base64 data characters.
// local
[[nodiscard]] bool b64_chars_ok_loop(std::string s, int64_t i, int64_t end) {
  if (i >= end) {
    return true;
  } else if (b64_data_char_p(al_at(s, i))) {
    return b64_chars_ok_loop(s, al_fx_add(i, int64_t{1}), end);
  } else {
    return false;
  }
}

/// Return t if c is a valid final Base64 character for 16 bytes (zero low 4 pad bits: A, Q, g, w).
// local
[[nodiscard]] bool b64_pad4_char_p(int64_t c) {
  return ((c == int64_t{65}) || (c == int64_t{81}) || (c == int64_t{103}) || (c == int64_t{119}));
}

/// Validate an RFC 6455 Sec-WebSocket-Key: canonical Base64 of 16 bytes (24 chars ending in "[AQgw]==").
[[nodiscard]] bool ws_valid_client_key_p(std::string key) {
  return ((al_len(key) == int64_t{24}) &&
    (al_at_c<22>(key) == int64_t{61}) &&
    (al_at_c<23>(key) == int64_t{61}) &&
    b64_pad4_char_p(al_at_c<21>(key)) &&
    b64_chars_ok_loop(key, int64_t{0}, int64_t{21}));
}

/// Constant-time byte-string equality check for Sec-WebSocket-Accept verification.
[[nodiscard]] bool bytes_ct_eq_loop(std::string a, std::string b, int64_t i, int64_t n, int64_t diff) {
  if (i >= n) {
    return (diff == int64_t{0});
  } else {
    return bytes_ct_eq_loop(
      a,
      b,
      al_fx_add(i, int64_t{1}),
      n,
      (diff | (al_at(a, i) ^ al_at(b, i)))
    );
  }
}

/// Constant-time equality comparison for two byte strings.
[[nodiscard]] bool bytes_ct_eq(std::string a, std::string b) {
  const auto na = al_len(a);
  const auto nb = al_len(b);
  if (!(na == nb)) {
    return false;
  } else {
    return bytes_ct_eq_loop(a, b, int64_t{0}, na, int64_t{0});
  }
}

/// Accumulate rem OS CSPRNG bytes in chunks of at most 256 (the sys-random-bytes limit); fails closed on error.
// local
// effects: !fs-ro
[[nodiscard]] std::string rand_bytes_loop(int64_t rem, std::vector<std::string> acc) {
  if (rem <= int64_t{0}) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto k = ((rem > int64_t{256}) ? int64_t{256} : rem);
    return rand_bytes_loop(al_fx_sub(rem, k), al_cons(sys_random_bytes(k), acc));
  }
}

/// Generate n cryptographic random bytes from the OS CSPRNG (0 <= n <= 1048576).
// effects: !fs-ro
[[nodiscard]] std::string acr_ws_rand_bytes(int64_t n) {
  if (n <= int64_t{0}) {
    return "";
  } else if (n > int64_t{1048576}) {
    throw std::runtime_error(al_str("acr_ws: acr-ws-rand-bytes n exceeds maximum"));
  } else {
    return rand_bytes_loop(n, {});
  }
}

/// Return t if byte b is HTTP optional whitespace (SP or HTAB).
// local
[[nodiscard]] bool ows_byte_p(int64_t b) {
  return ((b == int64_t{32}) || (b == int64_t{9}));
}

/// Advance index past leading HTTP optional whitespace.
// local
[[nodiscard]] int64_t trim_left(std::string s, int64_t i, int64_t n) {
  if ((i >= n) || (!(ows_byte_p(al_at(s, i))))) {
    return i;
  } else {
    return trim_left(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Retreat index past trailing HTTP optional whitespace.
// local
[[nodiscard]] int64_t trim_right(std::string s, int64_t lo, int64_t hi) {
  if ((hi <= lo) || (!(ows_byte_p(al_at(s, al_fx_sub(hi, int64_t{1})))))) {
    return hi;
  } else {
    return trim_right(s, lo, al_fx_sub(hi, int64_t{1}));
  }
}

/// Trim leading and trailing HTTP optional whitespace from s.
[[nodiscard]] std::string trim_ows(std::string s) {
  const auto n = al_len(s);
  const auto lo = trim_left(s, int64_t{0}, n);
  const auto hi = trim_right(s, lo, n);
  if ((lo == int64_t{0}) && (hi == n)) {
    return s;
  } else {
    return al_sub(s, lo, hi);
  }
}

/// Return t if byte b is an uppercase ASCII letter.
// local
[[nodiscard]] bool ascii_upper_p(int64_t b) {
  return ((b >= int64_t{65}) && (b <= int64_t{90}));
}

/// Convert ASCII uppercase letters in s[i..n) to lowercase.
// local
[[nodiscard]] std::string ascii_lower_loop(std::string s, int64_t i, int64_t n, std::vector<std::string> acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto b = al_at(s, i);
    return ascii_lower_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_bytes_byte(al_if(ascii_upper_p(b), [&]() { return al_fx_add(b, int64_t{32}); }, [&]() { return b; })), acc)
    );
  }
}

/// Convert s to ASCII lowercase.
// local
[[nodiscard]] std::string ascii_lower(std::string s) {
  return ascii_lower_loop(s, int64_t{0}, al_len(s), {});
}

/// Return t if s contains no SP, HTAB, CTL, or DEL bytes (safe in request-target / Host).
// local
[[nodiscard]] bool wire_atom_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto b = al_at(s, i);
    return ((b <= int64_t{32}) || (b == int64_t{127}));
  }())) {
    return false;
  } else {
    return wire_atom_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Validate that s is non-empty and contains no whitespace or control bytes.
[[nodiscard]] bool wire_atom_p(std::string s) {
  return ((al_len(s) > int64_t{0}) && wire_atom_loop(s, int64_t{0}, al_len(s)));
}

/// Check whether comma-separated token list val contains token needle-lc (case-insensitive).
// local
[[nodiscard]] bool has_token_ci_loop(std::string s, int64_t pos, int64_t n, std::string needle_lc) {
  if (pos >= n) {
    return false;
  } else {
    const auto comma = al_bytes_find_byte(s, pos, int64_t{44});
    const auto end = al_if((comma < int64_t{0}), [&]() { return n; }, [&]() { return comma; });
    const auto tok = ascii_lower(trim_ows(al_sub(s, pos, end)));
    if (al_equal(tok, needle_lc)) {
      return true;
    } else if (comma < int64_t{0}) {
      return false;
    } else {
      return has_token_ci_loop(s, al_fx_add(comma, int64_t{1}), n, needle_lc);
    }
  }
}

/// Return t if comma-separated header value val contains token needle-lc.
[[nodiscard]] bool header_has_token_ci(std::string val, std::string needle_lc) {
  return has_token_ci_loop(val, int64_t{0}, al_len(val), needle_lc);
}

/// Return t if byte b is a control byte other than HTAB.
// local
[[nodiscard]] bool ctl_byte_p(int64_t b) {
  return (((b < int64_t{32}) && (!(b == int64_t{9}))) || (b == int64_t{127}));
}

/// Return t if s[i..n) contains no control bytes other than HTAB.
// local
[[nodiscard]] bool no_ctl_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (ctl_byte_p(al_at(s, i))) {
    return false;
  } else {
    return no_ctl_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Return t if every LF in s from pos onward is preceded by CR.
// local
[[nodiscard]] bool lf_paired_loop(std::string s, int64_t pos) {
  const auto i = al_bytes_find_byte(s, pos, int64_t{10});
  if (i < int64_t{0}) {
    return true;
  } else if ((i == int64_t{0}) || (!(al_at(s, al_fx_sub(i, int64_t{1})) == int64_t{13}))) {
    return false;
  } else {
    return lf_paired_loop(s, al_fx_add(i, int64_t{1}));
  }
}

/// Return t if every CR in s[pos..n) is followed by LF.
// local
[[nodiscard]] bool cr_paired_loop(std::string s, int64_t pos, int64_t n) {
  const auto i = al_bytes_find_byte(s, pos, int64_t{13});
  if (i < int64_t{0}) {
    return true;
  } else if ((al_fx_add(i, int64_t{1}) >= n) || (!(al_at(s, al_fx_add(i, int64_t{1})) == int64_t{10}))) {
    return false;
  } else {
    return cr_paired_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Return t if an HTTP Upgrade header block has no NUL byte and no bare CR or bare LF.
[[nodiscard]] bool head_framing_ok_p(std::string blk) {
  return ((al_bytes_find_byte(blk, int64_t{0}, int64_t{0}) < int64_t{0}) &&
    cr_paired_loop(blk, int64_t{0}, al_len(blk)) &&
    lf_paired_loop(blk, int64_t{0}));
}

/// Validate the field-name token directly in the source. No whitespace is allowed before the colon.
// local
[[nodiscard]] bool header_name_loop(std::string s, int64_t i, int64_t end) {
  if (i == end) {
    return true;
  } else {
    const auto b = al_at(s, i);
    return ((((b >= int64_t{48}) && (b <= int64_t{57})) ||
        ascii_upper_p(b) ||
        ((b >= int64_t{97}) && (b <= int64_t{122})) ||
        (b == int64_t{33}) ||
        ((b >= int64_t{35}) && (b <= int64_t{39})) ||
        (b == int64_t{42}) ||
        (b == int64_t{43}) ||
        (b == int64_t{45}) ||
        (b == int64_t{46}) ||
        (b == int64_t{94}) ||
        (b == int64_t{95}) ||
        (b == int64_t{96}) ||
        (b == int64_t{124}) ||
        (b == int64_t{126})) &&
      header_name_loop(s, al_fx_add(i, int64_t{1}), end));
  }
}

/// Join collected per-header value fragments in wire order into acc in O(N) total time.
// local
[[nodiscard]] std::unordered_map<std::string, std::string> join_header_frags(std::unordered_map<std::string, std::vector<std::string>> frags, std::vector<std::string> ks, std::unordered_map<std::string, std::string> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto vals = al_get(frags, k);
    const auto joined = al_if(al_is_null(al_tail(vals)), [&]() { return al_head(vals); }, [&]() { return al_string_join(al_reverse(vals), ", "); });
    const auto v1 = al_if(al_has(acc, k), [&]() { return al_cat(al_get(acc, k), ", ", joined); }, [&]() { return joined; });
    return join_header_frags(frags, al_tail(ks), al_put(acc, k, v1));
  }
}

/// Scan header lines within raw[pos..n) into reversed per-key value lists without crossing bound n.
// local
[[nodiscard]] std::optional<std::unordered_map<std::string, std::vector<std::string>>> parse_headers_frags(std::string raw, int64_t pos, int64_t n, std::unordered_map<std::string, std::vector<std::string>> frags) {
  if (pos >= n) {
    return frags;
  } else {
    const auto crlf0 = al_string_find(raw, "\r\n", pos);
    const auto has_crlf = ((crlf0 >= int64_t{0}) && (crlf0 < n));
    const auto eol = al_if(al_truthy(has_crlf), [&]() { return crlf0; }, [&]() { return n; });
    const auto next_pos = al_if(al_truthy(has_crlf), [&]() { return al_fx_add(crlf0, int64_t{2}); }, [&]() { return n; });
    const auto colon = bytes_find_byte_in(raw, pos, eol, int64_t{58});
    if ((colon <= pos) ||
      (colon >= eol) ||
      (!(header_name_loop(raw, pos, colon))) ||
      (!(no_ctl_loop(raw, al_fx_add(colon, int64_t{1}), eol)))) {
      return std::nullopt;
    } else {
      const auto k = ascii_lower(al_sub(raw, pos, colon));
      const auto v = trim_ows(al_sub(raw, al_fx_add(colon, int64_t{1}), eol));
      const auto prev = al_if(al_has(frags, k), [&]() { return al_get(frags, k); }, [&]() { return nullptr; });
      return parse_headers_frags(raw, next_pos, n, al_put(frags, k, al_cons(v, prev)));
    }
  }
}

/// Parse HTTP header lines from raw[pos..n) into a lowercase-keyed map (joining duplicates with ", ").
/// Reject obs-fold, invalid field names, and control bytes in values without reading past n.
[[nodiscard]] std::optional<std::unordered_map<std::string, std::string>> parse_headers_loop(std::string raw, int64_t pos, int64_t n, std::unordered_map<std::string, std::string> acc) {
  const auto lim = [&]() -> AlVal {
    const auto rlen = al_len(raw);
    if (n < rlen) {
      return n;
    } else {
      return rlen;
    }
  }();
  const auto frags = parse_headers_frags(raw, pos, lim, {});
  if (al_is_null(frags)) {
    return std::nullopt;
  } else {
    return join_header_frags((*frags), al_map_keys(frags), acc);
  }
}

/// Prepend the last few non-word-aligned payload bytes (payload byte i at data[base + i]) in wire order.
// local
[[nodiscard]] std::vector<std::string> xor_mask_tail(std::string data, int64_t base, int64_t end, int64_t stop, int64_t mask_u32, std::vector<std::string> acc) {
  if (end == stop) {
    return acc;
  } else {
    const auto i = al_fx_sub(end, int64_t{1});
    const auto k = (al_shr(mask_u32, al_shl((i & int64_t{3}), int64_t{3})) & int64_t{255});
    return xor_mask_tail(
      data,
      base,
      i,
      stop,
      mask_u32,
      al_cons(al_bytes_byte((al_at(data, al_fx_add(base, i)) ^ k)), acc)
    );
  }
}

/// XOR eight payload bytes per iteration using two fixnum-safe words, prepending the chunks in wire order
/// without a reversal; returns the chunk list.
// local
[[nodiscard]] std::vector<std::string> xor_mask_words(std::string data, int64_t base, int64_t end, int64_t mask_u32, std::vector<std::string> acc) {
  if (end == int64_t{0}) {
    return acc;
  } else {
    const auto i = al_fx_sub(end, int64_t{8});
    const auto lo = al_bytes_u32((al_bytes_u32_at(data, al_fx_add(base, i)) ^ mask_u32));
    const auto hi = al_bytes_u32((al_bytes_u32_at(data, al_fx_add(base, al_fx_add(i, int64_t{4}))) ^ mask_u32));
    return xor_mask_words(data, base, i, mask_u32, al_cons(lo, al_cons(hi, acc)));
  }
}

/// RFC 6455 XOR masking/unmasking of the n bytes data[base..base+n) with a 4-byte key, as a wire-order chunk
/// list (masking is relative to the payload start, so base only selects where the payload lies).
[[nodiscard]] std::vector<std::string> ws_xor_mask_chunks(std::string data, int64_t base, int64_t n, int64_t mask_u32) {
  const auto dlen = al_len(data);
  if ((n <= int64_t{0}) || (base < int64_t{0}) || (base > dlen) || (n > al_fx_sub(dlen, base))) {
    return {};
  } else {
    const auto aligned = (n & int64_t{-8});
    return xor_mask_words(
      data,
      base,
      aligned,
      mask_u32,
      xor_mask_tail(data, base, n, aligned, mask_u32, {})
    );
  }
}

/// Unmask the payload directly from its enclosing buffer, with the key at mask-off.
[[nodiscard]] std::string ws_unmask(std::string buf, int64_t base, int64_t n, int64_t mask_off) {
  const auto blen = al_len(buf);
  if ((n <= int64_t{0}) ||
    (base < int64_t{0}) ||
    (base > blen) ||
    (n > al_fx_sub(blen, base)) ||
    (mask_off < int64_t{0}) ||
    (mask_off > al_fx_sub(blen, int64_t{4}))) {
    return "";
  } else {
    return al_bytes_concat(ws_xor_mask_chunks(buf, base, n, al_bytes_u32_at(buf, mask_off)));
  }
}

/// Encode the RFC 6455 payload-length field (7-bit, 16-bit or 64-bit form) with the mask bit mbit.
// local
[[nodiscard]] std::string ws_len_hdr(int64_t plen, int64_t mbit) {
  if (plen <= int64_t{125}) {
    return al_bytes_byte((mbit | plen));
  } else if (plen <= int64_t{65535}) {
    return al_cat(al_bytes_byte((mbit | int64_t{126})), bytes_u16_be(plen));
  } else {
    return al_cat(al_bytes_byte((mbit | int64_t{127})), bytes_u32_be(al_shr(plen, int64_t{32})), bytes_u32_be((plen & int64_t{4294967295LL})));
  }
}

/// Encode one complete RFC 6455 frame (masked with 4-byte mask4 iff masked-p is true); a masked frame is
/// assembled in one concatenation of the header and the masked payload chunks.
[[nodiscard]] std::string encode_ws_frame(int64_t opcode, bool fin, bool masked_p, std::string mask4, std::string payload) {
  const auto b0 = ((fin ? int64_t{128} : int64_t{0}) | (opcode & int64_t{15}));
  const auto plen = al_len(payload);
  if (masked_p) {
    const auto m4 = [&]() -> AlVal {
      if (al_len(mask4) == int64_t{4}) {
        return mask4;
      } else if (al_len(mask4) > int64_t{4}) {
        return al_sub(mask4, int64_t{0}, int64_t{4});
      } else {
        return al_bytes_u32(int64_t{0});
      }
    }();
    return al_bytes_concat(al_cons(al_bytes_byte(b0), al_cons(ws_len_hdr(plen, int64_t{128}), al_cons(m4, ws_xor_mask_chunks(payload, int64_t{0}, plen, al_bytes_u32_at(m4, int64_t{0}))))));
  } else {
    return al_cat(al_bytes_byte(b0), ws_len_hdr(plen, int64_t{0}), payload);
  }
}

/// Return t if byte b is a valid RFC 3629 UTF-8 continuation byte (0x80..0xBF).
// local
[[nodiscard]] bool utf8_cont_p(int64_t b) {
  return ((b >= int64_t{128}) && (b <= int64_t{191}));
}

/// Strictly validate s[i..n) as RFC 3629 UTF-8 (rejects invalid leads, truncations, overlongs, surrogates, >U+10FFFF).
// local
[[nodiscard]] bool ws_valid_utf8_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if ((al_fx_sub(n, i) >= int64_t{4}) &&
    ((al_bytes_u32_at(s, i) & int64_t{2155905152LL}) == int64_t{0})) {
    return ws_valid_utf8_loop(s, al_fx_add(i, int64_t{4}), n);
  } else {
    const auto b0 = al_at(s, i);
    if (b0 <= int64_t{127}) {
      return ws_valid_utf8_loop(s, al_fx_add(i, int64_t{1}), n);
    } else if ((b0 >= int64_t{194}) && (b0 <= int64_t{223})) {
      if ((al_fx_add(i, int64_t{1}) < n) && utf8_cont_p(al_at(s, al_fx_add(i, int64_t{1})))) {
        return ws_valid_utf8_loop(s, al_fx_add(i, int64_t{2}), n);
      } else {
        return false;
      }
    } else if (b0 == int64_t{224}) {
      if ((al_fx_add(i, int64_t{2}) < n) &&
        al_truthy([&]() -> AlVal {
          const auto b1 = al_at(s, al_fx_add(i, int64_t{1}));
          return ((b1 >= int64_t{160}) && (b1 <= int64_t{191}));
        }()) &&
        utf8_cont_p(al_at(s, al_fx_add(i, int64_t{2})))) {
        return ws_valid_utf8_loop(s, al_fx_add(i, int64_t{3}), n);
      } else {
        return false;
      }
    } else if (((b0 >= int64_t{225}) && (b0 <= int64_t{236})) ||
      ((b0 >= int64_t{238}) && (b0 <= int64_t{239}))) {
      if ((al_fx_add(i, int64_t{2}) < n) &&
        utf8_cont_p(al_at(s, al_fx_add(i, int64_t{1}))) &&
        utf8_cont_p(al_at(s, al_fx_add(i, int64_t{2})))) {
        return ws_valid_utf8_loop(s, al_fx_add(i, int64_t{3}), n);
      } else {
        return false;
      }
    } else if (b0 == int64_t{237}) {
      if ((al_fx_add(i, int64_t{2}) < n) &&
        al_truthy([&]() -> AlVal {
          const auto b1 = al_at(s, al_fx_add(i, int64_t{1}));
          return ((b1 >= int64_t{128}) && (b1 <= int64_t{159}));
        }()) &&
        utf8_cont_p(al_at(s, al_fx_add(i, int64_t{2})))) {
        return ws_valid_utf8_loop(s, al_fx_add(i, int64_t{3}), n);
      } else {
        return false;
      }
    } else if (b0 == int64_t{240}) {
      if ((al_fx_add(i, int64_t{3}) < n) &&
        al_truthy([&]() -> AlVal {
          const auto b1 = al_at(s, al_fx_add(i, int64_t{1}));
          return ((b1 >= int64_t{144}) && (b1 <= int64_t{191}));
        }()) &&
        utf8_cont_p(al_at(s, al_fx_add(i, int64_t{2}))) &&
        utf8_cont_p(al_at(s, al_fx_add(i, int64_t{3})))) {
        return ws_valid_utf8_loop(s, al_fx_add(i, int64_t{4}), n);
      } else {
        return false;
      }
    } else if ((b0 >= int64_t{241}) && (b0 <= int64_t{243})) {
      if ((al_fx_add(i, int64_t{3}) < n) &&
        utf8_cont_p(al_at(s, al_fx_add(i, int64_t{1}))) &&
        utf8_cont_p(al_at(s, al_fx_add(i, int64_t{2}))) &&
        utf8_cont_p(al_at(s, al_fx_add(i, int64_t{3})))) {
        return ws_valid_utf8_loop(s, al_fx_add(i, int64_t{4}), n);
      } else {
        return false;
      }
    } else if (b0 == int64_t{244}) {
      if ((al_fx_add(i, int64_t{3}) < n) &&
        al_truthy([&]() -> AlVal {
          const auto b1 = al_at(s, al_fx_add(i, int64_t{1}));
          return ((b1 >= int64_t{128}) && (b1 <= int64_t{143}));
        }()) &&
        utf8_cont_p(al_at(s, al_fx_add(i, int64_t{2}))) &&
        utf8_cont_p(al_at(s, al_fx_add(i, int64_t{3})))) {
        return ws_valid_utf8_loop(s, al_fx_add(i, int64_t{4}), n);
      } else {
        return false;
      }
    } else {
      return false;
    }
  }
}

/// Return t iff byte string s is valid RFC 3629 UTF-8.
[[nodiscard]] bool ws_valid_utf8_p(std::string s) {
  return ws_valid_utf8_loop(s, int64_t{0}, al_len(s));
}

/// Retreat cut index past any trailing UTF-8 continuation bytes so s[0..cut) stays valid UTF-8.
// local
[[nodiscard]] int64_t utf8_truncate_loop(std::string s, int64_t cut) {
  if (cut <= int64_t{0}) {
    return int64_t{0};
  } else if (utf8_cont_p(al_at(s, cut))) {
    return utf8_truncate_loop(s, al_fx_sub(cut, int64_t{1}));
  } else {
    return cut;
  }
}

/// Truncate valid UTF-8 string s to at most max-bytes on a UTF-8 code-point boundary.
// local
[[nodiscard]] std::string utf8_truncate(std::string s, int64_t max_bytes) {
  if (al_len(s) <= max_bytes) {
    return s;
  } else {
    return al_sub(s, int64_t{0}, utf8_truncate_loop(s, max_bytes));
  }
}

/// Encode a Close frame payload (2-byte big-endian code + UTF-8 reason truncated safely to <= 123 bytes).
[[nodiscard]] std::string encode_close_payload(int64_t code, std::string reason) {
  if (code <= int64_t{0}) {
    return "";
  } else {
    return al_cat(bytes_u16_be(code), utf8_truncate(reason, int64_t{123}));
  }
}

/// Return t iff opcode is a valid RFC 6455 opcode (0, 1, 2, 8, 9, 10).
[[nodiscard]] bool ws_valid_opcode_p(int64_t op) {
  return ((op == int64_t{0}) ||
    (op == int64_t{1}) ||
    (op == int64_t{2}) ||
    (op == int64_t{8}) ||
    (op == int64_t{9}) ||
    (op == int64_t{10}));
}

/// Return t iff code is a legal RFC 6455 Section 7.4.1/7.4.2 on-the-wire close status code under the IANA
/// WebSocket Close Code registry: 1000-1003, 1007-1014 (assigned), and 3000-4999 (registered/private use).
/// Rejects 0-999, 1004-1006 and 1015 (reserved, MUST NOT appear on the wire), unassigned 1016-2999, and 5000+.
[[nodiscard]] bool ws_valid_close_code_p(int64_t code) {
  return (((code >= int64_t{1000}) && (code <= int64_t{1003})) ||
    ((code >= int64_t{1007}) && (code <= int64_t{1014})) ||
    ((code >= int64_t{3000}) && (code <= int64_t{4999})));
}

/// Payload length of a frame whose header starts buf when it passes every check read-one-frame applies (the
/// 7/16/64-bit forms, minimal encoding, 64-bit MSB clear, max-frame-bytes), else -1; ext is the extended-length
/// byte count (0, 2 or 8) and buf holds at least 2 + ext bytes.
[[nodiscard]] int64_t ws_fast_plen(std::string buf, int64_t len7, int64_t ext, int64_t max_frame_bytes) {
  if (max_frame_bytes < int64_t{0}) {
    return int64_t{-1};
  } else if (ext == int64_t{0}) {
    if ((len7 < int64_t{0}) || (len7 > max_frame_bytes)) {
      return int64_t{-1};
    } else {
      return len7;
    }
  } else if (ext == int64_t{2}) {
    if (al_len(buf) < int64_t{4}) {
      return int64_t{-1};
    } else {
      const auto plen = u16_be_at(buf, int64_t{2});
      if ((plen < int64_t{126}) || (plen > max_frame_bytes)) {
        return int64_t{-1};
      } else {
        return plen;
      }
    }
  } else if (ext == int64_t{8}) {
    if (al_len(buf) < int64_t{10}) {
      return int64_t{-1};
    } else {
      const auto hi = u32_be_at(buf, int64_t{2});
      const auto lo = u32_be_at(buf, int64_t{6});
      const auto max_hi = al_shr(max_frame_bytes, int64_t{32});
      const auto max_lo = (max_frame_bytes & int64_t{4294967295LL});
      if ((!((hi & int64_t{2147483648LL}) == int64_t{0})) ||
        ((hi == int64_t{0}) && (lo < int64_t{65536})) ||
        (hi > max_hi) ||
        ((hi == max_hi) && (lo > max_lo))) {
        return int64_t{-1};
      } else {
        return (al_shl(hi, int64_t{32}) | lo);
      }
    }
  } else {
    return int64_t{-1};
  }
}

}  // namespace acr_ws_wire

