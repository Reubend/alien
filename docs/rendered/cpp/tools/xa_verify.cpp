// [Alien pure view (cpp) | 5 fns, 0 structs | 4 effectful]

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
template <typename T> inline bool al_is_vec(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);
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
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline std::vector<std::string> al_sys_argv() { return {}; }

/// Execute all 29 built-in self-test suites (kernel forgeries, contracts, ADTs, modules, gaps, hardening, equiv, reader, CG,
/// or-hygiene, W2 aliases/poly containers, types-audit soundness, else/or patterns, T7 types/effects, R6, typed lets, W8
/// fixes, T9A unions/pid/&rest, trap model, contract guards, R29 contract-mode exploits, R32 and R34 contract/trap-model gaps,
/// T9B effects & length vecs, T9C traits/impls/constrained generics, T11 exact int/num, module traits & traits v2,
/// T12 singleton symbol unions & exhaustive case, polymorphic length-indexed vectors, refinement aliases,
/// T15 multi-parameter traits, associated types and typed structural records,
/// T18D container-element refinements and open records, T18A record/type patterns), plus the Wave-T18 `&` borrow erasure suite
/// and the Wave-T21 closed-world dyn and inline-refinement suite.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xan_run_self_test() {
  const auto t0 = al_sys_time_ns();
  const auto p1 = xan_st_kernel_forgeries();
  const auto p2 = xan_st_contracts();
  const auto p3 = xan_st_rec_adt();
  const auto p4 = xan_st_modules_laws_parity();
  const auto p5 = xan_st_int_gaps();
  const auto p6 = xan_st_hardening();
  const auto p7 = xan_st_opt_equiv();
  const auto p8 = xan_st_reader();
  const auto p9 = xan_st_call_graph();
  const auto p10 = xan_st_r5_or_hygiene();
  const auto p11 = xan_st_w2_aliases_poly_containers();
  const auto p12 = xan_st_types_audit_soundness();
  const auto p13 = xan_st_else_or_patterns();
  const auto p14 = xan_st_t7_types();
  const auto p15 = xan_st_r6_soundness_and_regressions();
  const auto p16 = xan_st_typed_lets();
  const auto p17 = xan_st_w8_bug_fixes();
  const auto p18 = xan_st_t9a_unions_pid_rest();
  const auto p19 = xan_st_equiv_trap_model();
  const auto p20 = xan_st_contract_guards();
  const auto p21 = xan_st_r29_contract_mode();
  const auto p22 = xan_st_r32_contract_equiv();
  const auto p23 = xan_st_r34_contract_equiv();
  const auto p24 = xan_st_t9b_eff_data_and_len_vecs();
  const auto p25 = xan_st_t9c_traits_constrained_generics();
  const auto p26 = xan_st_t11_int_num_modtraits_v2();
  const auto p27 = xan_st_t12_sym_polyvec_refine();
  const auto p28 = xan_st_t15_traits_records();
  const auto p29 = xan_st_t18_container_ref_open_rec();
  const auto p30 = xan_st_t18a_patterns();
  const auto pt18c = xan_st_t18c_borrows();
  const auto pt21 = xan_st_t21_dyn_refines();
  const auto pt21a = xan_st_t21a_newtypes();
  const auto pdeep = xan_st_deep_vc_scaling();
  const auto pfs = ((!al_truthy(xan_regular_file_p("/dev/null"))) &&
    (!al_truthy(xan_regular_file_p("/nonexistent_xan_reg_probe"))));
  const auto ok = al_and(
    p1,
    [&]() -> AlVal {
      return al_and(
        p2,
        [&]() -> AlVal {
          return al_and(
            p3,
            [&]() -> AlVal {
              return al_and(
                p4,
                [&]() -> AlVal {
                  return al_and(
                    p5,
                    [&]() -> AlVal {
                      return al_and(
                        p6,
                        [&]() -> AlVal {
                          return al_and(
                            p7,
                            [&]() -> AlVal {
                              return al_and(
                                p8,
                                [&]() -> AlVal {
                                  return al_and(
                                    p9,
                                    [&]() -> AlVal {
                                      return al_and(
                                        p10,
                                        [&]() -> AlVal {
                                          return al_and(
                                            p11,
                                            [&]() -> AlVal {
                                              return al_and(
                                                p12,
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    p13,
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        p14,
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            p15,
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                p16,
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    p17,
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        p18,
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            p19,
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                p20,
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    p21,
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        p22,
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            p23,
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                p24,
                                                                                                [&]() -> AlVal {
                                                                                                  return al_and(
                                                                                                    p25,
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_and(
                                                                                                        p26,
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_and(
                                                                                                            p27,
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_and(
                                                                                                                p28,
                                                                                                                [&]() -> AlVal {
                                                                                                                  return al_and(
                                                                                                                    p29,
                                                                                                                    [&]() -> AlVal {
                                                                                                                      return al_and(
                                                                                                                        p30,
                                                                                                                        [&]() -> AlVal {
                                                                                                                          return al_and(
                                                                                                                            pt18c,
                                                                                                                            [&]() -> AlVal {
                                                                                                                              return al_and(
                                                                                                                                pt21,
                                                                                                                                [&]() -> AlVal {
                                                                                                                                  return al_and(pt21a, [&]() -> AlVal { return al_and(pdeep, [&]() -> AlVal { return pfs; }); });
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
              );
            }
          );
        }
      );
    }
  );
  const auto ms = xan_format_ms((al_sys_time_ns() - t0));
  (void)(al_print(al_cat((al_truthy(ok) ? "SELF-TEST ALL PASSED in " : "SELF-TEST FAILED in "), ms, " ms")));
  if (al_truthy(ok)) {
    return int64_t{0};
  } else {
    return int64_t{1};
  }
}

/// CLI Argument Parsing & Exported Entrypoint
/// Print CLI usage and summary for alien-verify.
// effects: !io
[[nodiscard]] AlVal xan_print_help() {
  (void)(al_print("Usage: alien-verify --file <path> [--equiv-orig <orig.aln>] [--json] [--stats] | --self-test | --help"));
  (void)(al_print("  Pure-Alien certifying formal verifier (0 Lean, 0 Python, 0 libc)."));
  (void)(al_print("  Checks purity, caps, types, match exhaustiveness, contracts, termination, laws &"));
  (void)(al_print("  optimizer equivalence via an untrusted LIA/CC/poly solver gated by an independent kernel."));
  return int64_t{0};
}

/// Parse CLI flags (--file, --equiv-orig, --json, --stats, --self-test, --help) into an options map.
[[nodiscard]] XanRespair xan_parse_args(XanStrlist args, std::unordered_map<std::string, AlVal> opts) {
  if (al_is_null(args)) {
    return al_cons(true, opts);
  } else {
    const auto a = al_head(args);
    const auto rest = al_tail(args);
    if (al_equal(a, "--help") || al_equal(a, "-h")) {
      return xan_parse_args(rest, al_put(opts, "help", true));
    } else if (al_equal(a, "--self-test")) {
      return xan_parse_args(rest, al_put(opts, "self-test", true));
    } else if (al_equal(a, "--json")) {
      return xan_parse_args(rest, al_put(opts, "json", true));
    } else if (al_equal(a, "--stats")) {
      return xan_parse_args(rest, al_put(opts, "stats", true));
    } else if (al_equal(a, "--file")) {
      if (al_is_null(rest)) {
        return al_cons(nullptr, "--file requires a path");
      } else if (!(al_is_null(al_map_get_or(opts, "file", nullptr)))) {
        return al_cons(nullptr, "duplicate --file option");
      } else {
        return xan_parse_args(al_tail(rest), al_put(opts, "file", al_head(rest)));
      }
    } else if (al_equal(a, "--equiv-orig")) {
      if (al_is_null(rest)) {
        return al_cons(nullptr, "--equiv-orig requires a path");
      } else if (!(al_is_null(al_map_get_or(opts, "equiv-orig", nullptr)))) {
        return al_cons(nullptr, "duplicate --equiv-orig option");
      } else {
        return xan_parse_args(al_tail(rest), al_put(opts, "equiv-orig", al_head(rest)));
      }
    } else {
      return xan_err_cat("unknown argument: ", a);
    }
  }
}

/// Read a regular file under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`.
// local
// effects: (!fs-ro !try)
[[nodiscard]] XanRespair xan_safe_read_file(std::string fp) {
  const auto rd = al_try([=]() -> AlVal {
    return al_read_file(fp);
  });
  if (al_is_vec(rd) && al_eq(al_at_c<0>(rd), al_sym("ok"))) {
    return al_cons(true, al_at_c<1>(rd));
  } else {
    return al_cons(nullptr, al_cat("cannot read input file: ", fp));
  }
}

/// Exported CLI entrypoint dispatching help, self-test, single-file verification, and --equiv-orig equivalence modes.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xa_cli_main() {
  const auto t0 = al_sys_time_ns();
  const auto argv = al_sys_argv();
  const auto args = al_if(al_is_null(argv), [&]() { return nullptr; }, [&]() { return al_tail(argv); });
  if (al_is_null(args)) {
    return xan_print_help();
  } else {
    const auto pr = xan_parse_args(args, {});
    if (al_is_null(al_head(pr))) {
      return xan_err(al_tail(pr));
    } else {
      const auto opts = al_tail(pr);
      if (al_truthy(al_map_get_or(opts, "help", nullptr))) {
        return xan_print_help();
      } else if (al_truthy(al_map_get_or(opts, "self-test", nullptr))) {
        if (al_truthy(al_map_get_or(opts, "file", nullptr)) ||
          al_truthy(al_map_get_or(opts, "equiv-orig", nullptr)) ||
          al_truthy(al_map_get_or(opts, "json", nullptr)) ||
          al_truthy(al_map_get_or(opts, "stats", nullptr))) {
          return xan_err("--self-test cannot be combined with --file, --equiv-orig, --json, or --stats");
        } else {
          return xan_run_self_test();
        }
      } else {
        const auto fp = al_map_get_or(opts, "file", nullptr);
        const auto orig_fp = al_map_get_or(opts, "equiv-orig", nullptr);
        if (al_is_null(fp)) {
          return xan_err("missing --file <path> (or --self-test)");
        } else if (!al_truthy(xan_regular_file_p(fp))) {
          return xan_err(al_cat("input file not found: ", fp));
        } else if ((!al_is_null(orig_fp)) && (!al_truthy(xan_regular_file_p(orig_fp)))) {
          return xan_err(al_cat("original file not found: ", orig_fp));
        } else if (!al_is_null(orig_fp)) {
          const auto rd_orig = xan_safe_read_file(orig_fp);
          const auto rd_opt = al_if(al_truthy(al_head(rd_orig)), [&]() { return xan_safe_read_file(fp); }, [&]() { return rd_orig; });
          const auto er = al_if(al_truthy(al_head(rd_opt)), [&]() { return xan_verify_opt_equiv(al_tail(rd_orig), al_tail(rd_opt)); }, [&]() { return rd_opt; });
          const auto ms = xan_format_ms((al_sys_time_ns() - t0));
          if (al_is_null(al_head(er))) {
            if (al_truthy(al_get(opts, "json"))) {
              (void)(al_print(al_cat("{\"ok\":false,\"stage\":\"verify-native-equiv\",\"orig\":", xan_json_str(orig_fp), ",\"file\":", xan_json_str(fp), ",\"error\":", xan_json_str(al_tail(er)), ",\"ms\":", ms, "}")));
              return int64_t{1};
            } else {
              return xan_err(al_tail(er));
            }
          } else {
            const auto v = al_tail(er);
            const auto dcnt = al_at_c<0>(v);
            const auto rwcnt = al_at_c<1>(v);
            const auto vcnt = al_at_c<2>(v);
            const auto ccnt = al_at_c<3>(v);
            if (al_truthy(al_get(opts, "json"))) {
              (void)(al_print(al_cat("{\"ok\":true,\"stage\":\"verify-native-equiv\",\"orig\":", xan_json_str(orig_fp), ",\"file\":", xan_json_str(fp), ",\"defuns\":", al_str(dcnt), ",\"rewritten\":", al_str(rwcnt), ",\"vcs\":", al_str(vcnt), ",\"kernel_certs\":", al_str(ccnt), ",\"ms\":", ms, "}")));
            } else {
              (void)(al_print(al_cat("VERIFY-NATIVE-EQUIV OK defuns=", al_str(dcnt), " rewritten=", al_str(rwcnt), " vcs=", al_str(vcnt), " kernel_certs=", al_str(ccnt), " ms=", ms)));
            }
            return int64_t{0};
          }
        } else {
          const auto rd = xan_safe_read_file(fp);
          const auto vr = al_if(al_truthy(al_head(rd)), [&]() { return xan_verify_source(al_tail(rd)); }, [&]() { return rd; });
          const auto ms = xan_format_ms((al_sys_time_ns() - t0));
          if (al_is_null(al_head(vr))) {
            if (al_truthy(al_get(opts, "json"))) {
              (void)(al_print(al_cat("{\"ok\":false,\"stage\":\"verify-native\",\"file\":", xan_json_str(fp), ",\"error\":", xan_json_str(al_tail(vr)), ",\"ms\":", ms, "}")));
              return int64_t{1};
            } else {
              return xan_err(al_tail(vr));
            }
          } else {
            const auto v = al_tail(vr);
            const auto dcnt = al_at_c<0>(v);
            const auto scnt = al_at_c<1>(v);
            const auto lcnt = al_at_c<2>(v);
            const auto vcnt = al_at_c<3>(v);
            const auto ccnt = al_at_c<4>(v);
            if (al_truthy(al_get(opts, "json"))) {
              (void)(al_print(al_cat("{\"ok\":true,\"stage\":\"verify-native\",\"file\":", xan_json_str(fp), ",\"backend\":\"native\",\"defuns\":", al_str(dcnt), ",\"specs\":", al_str(scnt), ",\"laws\":", al_str(lcnt), ",\"vcs\":", al_str(vcnt), ",\"kernel_certs\":", al_str(ccnt), ",\"ms\":", ms, "}")));
            } else {
              (void)(al_print(al_cat("VERIFY-NATIVE OK defuns=", al_str(dcnt), " specs=", al_str(scnt), " laws=", al_str(lcnt), " vcs=", al_str(vcnt), " kernel_certs=", al_str(ccnt), " ms=", ms)));
            }
            return int64_t{0};
          }
        }
      }
    }
  }
}

