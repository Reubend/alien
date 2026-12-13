// [Alien pure view (cpp) | 67 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_pair(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.head; x.tail; } || requires { x.first; x.second; }) { (void)x; return true; }
  else if constexpr (requires { x.empty(); } && !std::is_same_v<D, std::string>) return !x.empty();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_pair(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }
  else if constexpr (requires { x.is_int(); }) return x.is_int();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);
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
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }

[[nodiscard]] AlVal xa_be_a64_rt_data_globals_base_core();
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_opts(auto cli_main_p);
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p1();
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p2();
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p3_opts(auto cli_main_p, auto dd_p);
[[nodiscard]] AlVal xa_be_a64_tramp_start_cli_scan_ir();
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p4();
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p5();
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p6();
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p7();
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p8();
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p9();
[[nodiscard]] AlVal xa_be_a64_tramp_start_result_ir();
[[nodiscard]] AlVal xa_be_a64_tramp_start_exit_ir();
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir_p1();
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir_p2();
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir_p3();
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir_p4();
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir_p5();
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_opts(auto ffi_p);
[[nodiscard]] AlVal xa_be_a64_tramp_try_ffi_unwind();
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_a();
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_b();
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_b_p1();
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_b_p2();
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_c();
[[nodiscard]] AlVal xa_be_a64_tramp_sb_ir_p1();
[[nodiscard]] AlVal xa_be_a64_tramp_sb_ir_p2();
[[nodiscard]] AlVal xa_be_a64_tramp_sb_ir_p3();
[[nodiscard]] AlVal xa_be_a64_tramp_sb_ir_p4();
[[nodiscard]] AlVal xa_be_a64_tramp_sha256_hw_ir();
[[nodiscard]] AlVal xa_be_a64_tramp_crc32c_hw_ir();
[[nodiscard]] AlVal xa_be_a64_tramp_cpu_detect_ir();

/// Update cmod :data slot (index 16) cleanly without forward macro xa-cmod-upd
[[nodiscard]] AlVal xa_be_a64_cmod_set_data(auto mod, auto dacc) {
  const auto v = al_tail(al_tail(al_tail(mod)));
  return xa_cmod_with_v(mod, al_put(v, int64_t{13}, dacc));
}

/// Clear hot/cold code accumulators on `cmod` while keeping interned symbols, strings, quotes, and data.
[[nodiscard]] AlVal xa_be_a64_cmod_reset_code(auto mod) {
  return al_cons(nullptr, al_cons(nullptr, al_tail(al_tail(mod))));
}

/// Convert x86 assembler data ops (0, 46..51) or AArch64 forms into AArch64 data forms
[[nodiscard]] AlVal xa_be_a64_x86data_to_a64_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(xs);
    const auto op = al_if(al_is_pair(f), [&]() { return al_head(f); }, [&]() { return nullptr; });
    const auto nf = [&]() -> AlVal {
      if (al_is_int(op)) {
        const auto xar_case_k = op;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{0}:
            {
              return al_list(al_sym("lbl"), al_nth(int64_t{1}, f));
            }
            case int64_t{46}:
            {
              return al_list(al_sym("u64"), al_nth(int64_t{1}, f));
            }
            case int64_t{47}:
            {
              return al_list(al_sym("addr"), al_nth(int64_t{1}, f));
            }
            case int64_t{48}:
            {
              return al_list(al_sym("bytes"), al_nth(int64_t{1}, f));
            }
            case int64_t{49}:
            {
              return al_list(al_sym("zeros"), al_nth(int64_t{1}, f));
            }
            case int64_t{50}:
            {
              return al_list(al_sym("align8"));
            }
            case int64_t{51}:
            {
              return al_list(al_sym("align16"));
            }
            default: break;
          }
        }
        throw std::runtime_error(al_str(al_cat("Unsupported x86 data opcode for A64: ", al_str(op))));
      } else {
        return f;
      }
    }();
    return xa_be_a64_x86data_to_a64_loop(al_tail(xs), al_cons(nf, acc));
  }
}

/// Concatenate a list of IR instruction lists in reverse accumulator order.
[[nodiscard]] AlVal xa_be_a64_flatten_irs(auto irs, auto acc) {
  if (al_is_null(irs)) {
    return acc;
  } else {
    return xa_be_a64_flatten_irs(al_tail(irs), xa_rev_prepend(al_head(irs), acc));
  }
}

/// Build static AArch64 data forms for an Alien heap-formatted string object (header + len + bytes + 8B pad).
[[nodiscard]] AlVal xa_be_a64_rt_str_data(auto lbl, auto s) {
  const auto n = al_len(s);
  const auto aligned = xa_be_a64_align_up((int64_t{17} + n), int64_t{8});
  const auto hdr = (int64_t{16} + (aligned * int64_t{256}));
  const auto pad = (aligned - (int64_t{16} + n));
  return al_list(
    al_list(al_sym("lbl"), lbl),
    al_list(al_sym("u64"), hdr),
    al_list(al_sym("u64"), n),
    al_list(al_sym("bytes"), s),
    al_list(al_sym("zeros"), pad)
  );
}

/// Build static AArch64 data forms for an 8B-aligned NUL-terminated C string.
[[nodiscard]] AlVal xa_be_a64_rt_cstr_data(auto lbl, auto s) {
  const auto n = al_len(s);
  const auto pad = al_fx_sub(xa_be_a64_align_up((n + int64_t{1}), int64_t{8}), n);
  return al_list(
    al_list(al_sym("lbl"), lbl),
    al_list(al_sym("bytes"), s),
    al_list(al_sym("zeros"), pad)
  );
}

/// Build static AArch64 data forms for a tightly packed NUL-terminated C string (1-byte aligned).
[[nodiscard]] AlVal xa_be_a64_rt_packed_cstr_data(auto lbl, auto s) {
  return al_list(
    al_list(al_sym("lbl"), lbl),
    al_list(al_sym("bytes"), s),
    al_list(al_sym("zeros"), int64_t{1})
  );
}

/// Emit static 40-byte builtin closure structs (header 10272, fn addr, arity, 0 env, nil) for referenced builtins.
[[nodiscard]] AlVal xa_be_a64_rt_bclo_data_loop(auto refs, auto bclo_tbl, auto seen, auto acc) {
  if (al_is_null(refs)) {
    return al_reverse(acc);
  } else {
    const auto clbl = al_head(refs);
    if (al_has(seen, clbl)) {
      return xa_be_a64_rt_bclo_data_loop(al_tail(refs), bclo_tbl, seen, acc);
    } else {
      const auto info = al_get(bclo_tbl, clbl);
      if (al_is_null(info)) {
        return xa_be_a64_rt_bclo_data_loop(al_tail(refs), bclo_tbl, al_put(seen, clbl, true), acc);
      } else {
        const auto flbl = al_nth(int64_t{0}, info);
        const auto arity = al_nth(int64_t{1}, info);
        const auto acc1 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("align8")), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("lbl"), clbl), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("u64"), int64_t{10272}), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("addr"), flbl), _x_th_4);
          [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("u64"), arity), _x_th_5);
          [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("u64"), int64_t{0}), _x_th_6);
          return al_cons(al_list(al_sym("u64"), int64_t{7}), _x_th_7);
        }();
        return xa_be_a64_rt_bclo_data_loop(al_tail(refs), bclo_tbl, al_put(seen, clbl, true), acc1);
      }
    }
  }
}

/// Emit static runtime error messages, CLI flag strings, and benchmark/GC-stats formatting labels.
[[nodiscard]] AlVal xa_be_a64_rt_data_strs() {
  return al_reverse(xa_be_a64_flatten_irs(
    al_list(
      xa_be_a64_rt_str_data("a64_d_msg_bad_try", "xa-try expects a 0-arg function\n"),
      xa_be_a64_rt_str_data("a64_d_msg_sb_try", "xa-try is not available inside a sandbox"),
      xa_be_a64_rt_str_data("a64_d_msg_bad_ret", "return-val outside catch-return\n"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_sbworker", "--sandbox-worker"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_gcsize", "--gc-size"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_gcthresh", "--gc-thresh"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_call", "--call"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_arg", "--arg"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_intarg", "--int-arg"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_args", "--args"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_filearg", "--file-arg"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_filearg2", "--file-arg2"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_alnfilearg", "--aln-file-arg"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_alnmanifest", "--aln-manifest"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_out", "--out"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_outelf", "--out-elf"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_outelfhex", "--out-elf-hex"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_jitaln", "--jit-aln"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_bench", "--bench"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_gcstats", "--gc-stats"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_raw", "--raw"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_fmtprog", "--format-program"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_profile", "--profile"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_profjson", "--profile-json"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_compd", "--compile-daemon"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_rinit", "--repl-init"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_rstep", "--repl-step"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_rreply", "--repl-reply"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_tsep", "--turn-sep"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_sfile", "--script-file"),
      xa_be_a64_rt_packed_cstr_data("a64_fl_dashdash", "--"),
      xa_be_a64_rt_packed_cstr_data("a64_cstr_xa_cli_main", "xa-cli-main"),
      xa_be_a64_rt_packed_cstr_data("a64_msg_bench_pfx", "BENCH_MS="),
      xa_be_a64_rt_packed_cstr_data("a64_msg_gccoll_pfx", "GC_COLLECTIONS="),
      xa_be_a64_rt_packed_cstr_data("a64_msg_gc_minor", " MINOR="),
      xa_be_a64_rt_packed_cstr_data("a64_msg_gc_major", " MAJOR="),
      xa_be_a64_rt_packed_cstr_data("a64_msg_gc_alloc", " ALLOC_BYTES="),
      xa_be_a64_rt_packed_cstr_data("a64_msg_gc_live", " LIVE_BYTES="),
      xa_be_a64_rt_packed_cstr_data("a64_msg_gc_wswept", " WEAK_SWEPT="),
      xa_be_a64_rt_packed_cstr_data("a64_msg_dot", "."),
      xa_be_a64_rt_packed_cstr_data("a64_msg_nl", "\n"),
      xa_be_a64_rt_packed_cstr_data("a64_msg_bad_call", "Unknown --call function\n"),
      xa_be_a64_rt_packed_cstr_data(
        "a64_msg_init_oom",
        "Out of memory: cannot map the GC heap (try a smaller --gc-size)\n"
      ),
      xa_be_a64_rt_packed_cstr_data("a64_msg_bad_cli", "Invalid CLI option\n")
    ),
    nullptr
  ));
}

/// Pack a list of 32-bit unsigned words into little-endian raw bytes (tail-recursive helper).
// local
[[nodiscard]] AlVal xa_be_a64_u32_list_bytes_loop(auto ws, auto acc) {
  if (al_is_null(ws)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_be_a64_u32_list_bytes_loop(al_tail(ws), al_cons(al_bytes_u32(al_head(ws)), acc));
  }
}

/// Return the 256-byte packed SHA-256 K64 round constant table in little-endian u32 order for ARMv8 SHA2.
// local
[[nodiscard]] AlVal xa_be_a64_sha256_k64_bytes() {
  return xa_be_a64_u32_list_bytes_loop(
    al_list(
      int64_t{1116352408},
      int64_t{1899447441},
      int64_t{3049323471LL},
      int64_t{3921009573LL},
      int64_t{961987163},
      int64_t{1508970993},
      int64_t{2453635748LL},
      int64_t{2870763221LL},
      int64_t{3624381080LL},
      int64_t{310598401},
      int64_t{607225278},
      int64_t{1426881987},
      int64_t{1925078388},
      int64_t{2162078206LL},
      int64_t{2614888103LL},
      int64_t{3248222580LL},
      int64_t{3835390401LL},
      int64_t{4022224774LL},
      int64_t{264347078},
      int64_t{604807628},
      int64_t{770255983},
      int64_t{1249150122},
      int64_t{1555081692},
      int64_t{1996064986},
      int64_t{2554220882LL},
      int64_t{2821834349LL},
      int64_t{2952996808LL},
      int64_t{3210313671LL},
      int64_t{3336571891LL},
      int64_t{3584528711LL},
      int64_t{113926993},
      int64_t{338241895},
      int64_t{666307205},
      int64_t{773529912},
      int64_t{1294757372},
      int64_t{1396182291},
      int64_t{1695183700},
      int64_t{1986661051},
      int64_t{2177026350LL},
      int64_t{2456956037LL},
      int64_t{2730485921LL},
      int64_t{2820302411LL},
      int64_t{3259730800LL},
      int64_t{3345764771LL},
      int64_t{3516065817LL},
      int64_t{3600352804LL},
      int64_t{4094571909LL},
      int64_t{275423344},
      int64_t{430227734},
      int64_t{506948616},
      int64_t{659060556},
      int64_t{883997877},
      int64_t{958139571},
      int64_t{1322822218},
      int64_t{1537002063},
      int64_t{1747873779},
      int64_t{1955562222},
      int64_t{2024104815},
      int64_t{2227730452LL},
      int64_t{2361852424LL},
      int64_t{2428436474LL},
      int64_t{2756734187LL},
      int64_t{3204031479LL},
      int64_t{3329325298LL}
    ),
    nullptr
  );
}

/// Return true when `tgt-desc` and `minos` statically guarantee optional ARMv8.0 / mandatory ARMv8.1 CRC32
/// (macOS, iOS simulator, or iOS with `--minos >= 16`; iOS `< 16` includes A7/A8/A9 which lack CRC32).
// local
[[nodiscard]] AlVal xa_be_a64_static_crc32_p(auto tgt_desc, auto minos) {
  if (al_is_null(tgt_desc)) {
    return nullptr;
  } else {
    const auto os = xa_tgt_os(tgt_desc);
    if (al_equal(os, "darwin") || al_equal(os, "ios-sim")) {
      return true;
    } else if (al_equal(os, "ios")) {
      return (xa_be_a64_minos_major(minos) >= int64_t{16});
    } else {
      return nullptr;
    }
  }
}

/// Emit AArch64 hardware feature flags, optional SHA-256 K64 table, and CPU-override env prefixes.
// local
[[nodiscard]] AlVal xa_be_a64_rt_data_hw_tail_opts(auto tgt_desc, auto minos, auto shani_p) {
  const auto apple_p = al_and((!al_is_null(tgt_desc)), [&]() -> AlVal { return xa_tgt_apple_p(tgt_desc); });
  const auto crc32_p = xa_be_a64_static_crc32_p(tgt_desc, minos);
  return xa_append_fast(
    al_list(
      al_list(al_sym("lbl"), "rt_has_avx2_fma"),
      al_list(al_sym("u64"), int64_t{1}),
      al_list(al_sym("lbl"), "rt_has_sha_ni"),
      al_list(al_sym("u64"), (al_truthy(apple_p) ? int64_t{1} : int64_t{0})),
      al_list(al_sym("lbl"), "rt_has_sse42"),
      al_list(
        al_sym("u64"),
        [&]() -> AlVal {
          if (al_truthy(crc32_p)) {
            return int64_t{1};
          } else if ((!al_is_null(tgt_desc)) && al_truthy(xa_tgt_linux_kernel_p(tgt_desc))) {
            return int64_t{0};
          } else {
            return int64_t{2};
          }
        }()
      )
    ),
    xa_append_fast(
      [&]() -> AlVal {
        if (al_truthy(shani_p)) {
          return al_list(
            al_list(al_sym("align16")),
            al_list(al_sym("lbl"), "a64_sha256_k64"),
            al_list(al_sym("bytes"), xa_be_a64_sha256_k64_bytes())
          );
        } else {
          return nullptr;
        }
      }(),
      xa_append_fast(
        xa_be_a64_rt_packed_cstr_data("a64_env_crc32", "ALIEN_A64_CRC32="),
        xa_append_fast(
          xa_be_a64_rt_packed_cstr_data("a64_env_sha2", "ALIEN_A64_SHA2="),
          xa_be_a64_rt_packed_cstr_data("a64_env_noshani", "ALIEN_NO_SHA_NI=")
        )
      )
    )
  );
}

/// Emit AArch64 hardware feature flags, SHA-256 K64 table, and Linux/Android CPU-override env prefixes for
/// `tgt-desc` and `minos` (`rt_has_sha_ni=1` on Apple arm64; `rt_has_sse42=1` only when static CRC32 is guaranteed).
// local
[[nodiscard]] AlVal xa_be_a64_rt_data_hw_tail(auto tgt_desc, auto minos) {
  return xa_be_a64_rt_data_hw_tail_opts(tgt_desc, minos, true);
}

/// Emit core RW runtime data layout parameterized by `tgt-desc` and `minos` for static Apple HW feature baselines.
[[nodiscard]] AlVal xa_be_a64_rt_data_globals_base_tgt(auto tgt_desc, auto minos) {
  return xa_append_fast(
    xa_be_a64_rt_data_globals_base_core(),
    xa_be_a64_rt_data_hw_tail(tgt_desc, minos)
  );
}

/// Emit core RW runtime data layout with default Linux/Android conservative HW flags (probed at startup).
[[nodiscard]] AlVal xa_be_a64_rt_data_globals_base() {
  return xa_be_a64_rt_data_globals_base_tgt(nullptr, nullptr);
}

/// Emit the core RW runtime data layout: GC-scanned static root slots (`rt_static_roots_start..end`),
/// symbol/actor/peer/unix-fd tables, thread-pool state, and CLI option globals.
// local
[[nodiscard]] AlVal xa_be_a64_rt_data_globals_base_core() {
  return al_list(
    al_list(al_sym("align8")),
    al_list(al_sym("lbl"), "a64_static_roots_start"),
    al_list(al_sym("lbl"), "rt_static_roots_start"),
    al_list(al_sym("lbl"), "rt_val_t"),
    al_list(al_sym("u64"), int64_t{7}),
    al_list(al_sym("lbl"), "rt_user_cli_list"),
    al_list(al_sym("u64"), int64_t{7}),
    al_list(al_sym("lbl"), "rt_cli_call_args"),
    al_list(al_sym("u64"), int64_t{7}),
    al_list(al_sym("lbl"), "rt_ffi_state_root"),
    al_list(al_sym("u64"), int64_t{7}),
    al_list(al_sym("lbl"), "rt_static_roots_end"),
    al_list(al_sym("lbl"), "rt_cli_argc"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_cli_argv"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_cli_envp"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_main_stk_limit"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_nur_rsv_base"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_nur_rsv_end"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_arena_epoch_gen"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_const_frozen"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_perm_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_perm_ptr"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_perm_end"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_sym_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_sym_buckets"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_hash_seed"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_semi_size"),
    al_list(al_sym("u64"), int64_t{33554432}),
    al_list(al_sym("lbl"), "rt_multicore_active"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_weak_swept"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_node_id"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_next_local_id"),
    al_list(al_sym("u64"), int64_t{2}),
    al_list(al_sym("lbl"), "rt_ffi_handle_next_gen"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_actor_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_actor_buckets"),
    al_list(al_sym("zeros"), int64_t{8192}),
    al_list(al_sym("lbl"), "rt_mon_fl_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_mon_freelist"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_msg_slab_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_msg_slab_head"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_msg_slab_cnt"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_xf_blk_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_xf_blk_head"),
    al_list(al_sym("zeros"), int64_t{40}),
    al_list(al_sym("lbl"), "rt_xf_blk_cnt"),
    al_list(al_sym("zeros"), int64_t{40}),
    al_list(al_sym("lbl"), "rt_dead_thr_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_dead_thr_head"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_inited"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_nworkers"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_wake_seq"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_l0_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_l0_job"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_l0_gen"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_l0_done"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_l0_scratch"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_l0_inline_job"),
    al_list(al_sym("zeros"), int64_t{2112}),
    al_list(al_sym("lbl"), "rt_pool_l1_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_l1_job"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_l1_done"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_l1_helpers"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_l1_inline_job"),
    al_list(al_sym("zeros"), int64_t{320}),
    al_list(al_sym("lbl"), "rt_pool_fut_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_fut_ring"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_fut_head"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_pool_fut_tail"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_peer_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_peer_buckets"),
    al_list(al_sym("zeros"), int64_t{2048}),
    al_list(al_sym("lbl"), "rt_listen_fd"),
    al_list(al_sym("u64"), int64_t{-1}),
    al_list(al_sym("lbl"), "rt_ext_bytes_default_reg"),
    al_list(al_sym("bytes"), "TYBTXE2R"),
    al_list(al_sym("u64"), int64_t{549755813889LL}),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("u64"), int64_t{1}),
    al_list(al_sym("u64"), int64_t{1}),
    al_list(al_sym("u64"), int64_t{536870912}),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("zeros"), int64_t{24}),
    al_list(al_sym("u64"), int64_t{1}),
    al_list(al_sym("zeros"), int64_t{40}),
    al_list(al_sym("lbl"), "rt_ext_bytes_reg_ptr"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_ext_bytes_state"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_mut_bytes_gen"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_listen_port"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_tcp_conn_cnt"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_remote_pend"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_cpend_next"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_conn_pend"),
    al_list(al_sym("zeros"), int64_t{2048}),
    al_list(al_sym("lbl"), "rt_hs_next"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_hs_slots"),
    al_list(al_sym("zeros"), int64_t{256}),
    al_list(al_sym("lbl"), "rt_ux_fd_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_ux_fd_generation"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_unix_fd_tab"),
    al_list(al_sym("zeros"), int64_t{32768}),
    al_list(al_sym("lbl"), "rt_shm_generation"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_shm_tab"),
    al_list(al_sym("zeros"), int64_t{2048}),
    al_list(al_sym("lbl"), "rt_proc_lock"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_proc_generation"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_rl_stdin_poison"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_media_hw_flags"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_proc_tab"),
    al_list(al_sym("zeros"), int64_t{2048}),
    al_list(al_sym("lbl"), "rt_mmap_tab"),
    al_list(al_sym("zeros"), int64_t{8208}),
    al_list(al_sym("lbl"), "rt_uring_tab"),
    al_list(al_sym("zeros"), int64_t{8208}),
    al_list(al_sym("lbl"), "rt_slab_pool"),
    al_list(al_sym("zeros"), int64_t{536}),
    al_list(al_sym("lbl"), "rt_opt_sbworker"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_call_cstr"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_out_cstr"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_outelf_cstr"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_outelfhex_cstr"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_jit_cstr"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_bench"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_gcstats"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_raw"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_fmtprog"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_profile"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_profjson"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_compd"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_rinit"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_rstep"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_rreply"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_tsep"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_opt_sfile"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "a64_bench_t0"),
    al_list(al_sym("zeros"), int64_t{16}),
    al_list(al_sym("lbl"), "a64_bench_t1"),
    al_list(al_sym("zeros"), int64_t{16})
  );
}

/// Emit core runtime globals followed by an empty `rt_jit_symtab` terminator.
[[nodiscard]] AlVal xa_be_a64_rt_data_globals() {
  return xa_append_fast(
    xa_be_a64_rt_data_globals_base(),
    al_list(
      al_list(al_sym("lbl"), "rt_jit_symtab"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("u64"), int64_t{0})
    )
  );
}

/// Emit NUL-terminated C string names for every exported symbol in `rt_jit_symtab`.
[[nodiscard]] AlVal xa_be_a64_rt_jsym_strs_loop(auto syms, auto idx, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    const auto cstr = xa_be_a64_rt_cstr_data(al_cat(".La_jsym_", al_str(idx)), al_head(syms));
    return xa_be_a64_rt_jsym_strs_loop(
      al_tail(syms),
      al_fx_add(idx, int64_t{1}),
      xa_rev_prepend(cstr, acc)
    );
  }
}

/// Emit `(name-ptr, symbol-addr)` pairs terminated by `(0, 0)` for the in-process AArch64 JIT symbol table.
[[nodiscard]] AlVal xa_be_a64_rt_jsym_ents_loop(auto syms, auto idx, auto acc) {
  if (al_is_null(syms)) {
    return al_reverse(al_cons(al_list(al_sym("u64"), int64_t{0}), al_cons(al_list(al_sym("u64"), int64_t{0}), acc)));
  } else {
    const auto clbl = al_cat(".La_jsym_", al_str(idx));
    return xa_be_a64_rt_jsym_ents_loop(
      al_tail(syms),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_list(al_sym("addr"), al_head(syms)), al_cons(al_list(al_sym("addr"), clbl), acc))
    );
  }
}

/// Build the complete `rt_jit_symtab` data section prefixed with the `__xa_arch_a64` architecture sentinel.
[[nodiscard]] AlVal xa_be_a64_rt_jit_symtab_data(auto syms) {
  const auto s0 = xa_rev_prepend(xa_be_a64_rt_cstr_data(".La_jsym_arch", "__xa_arch_a64"), nullptr);
  const auto s1 = al_reverse(xa_be_a64_rt_jsym_strs_loop(syms, int64_t{0}, s0));
  const auto hdr = al_list(
    al_list(al_sym("align8")),
    al_list(al_sym("lbl"), "rt_jit_symtab"),
    al_list(al_sym("addr"), ".La_jsym_arch"),
    al_list(al_sym("u64"), int64_t{1})
  );
  const auto ents = xa_be_a64_rt_jsym_ents_loop(syms, int64_t{0}, nullptr);
  return xa_append_fast(s1, xa_append_fast(hdr, ents));
}

/// Assemble all static runtime `.data` forms (core strings, empty string, globals, builtin closures, and JIT symtab)
/// with `tgt-desc` and `minos` selecting static Apple HW feature baselines.
[[nodiscard]] AlVal xa_be_a64_rt_data_for_opts_tgt(auto bclo_refs, auto jit_syms, auto tgt_desc, auto minos) {
  const auto bclo_data = al_if(al_is_null(bclo_refs), [&]() { return nullptr; }, [&]() { return xa_be_a64_rt_bclo_data_loop(bclo_refs, xa_air_rt_bclo_table(), AlMap{}, nullptr); });
  const auto symtab_data = [&]() -> AlVal {
    if (al_is_null(jit_syms)) {
      return al_list(
        al_list(al_sym("align8")),
        al_list(al_sym("lbl"), "rt_jit_symtab"),
        al_list(al_sym("u64"), int64_t{0}),
        al_list(al_sym("u64"), int64_t{0})
      );
    } else {
      return xa_be_a64_rt_jit_symtab_data(jit_syms);
    }
  }();
  return xa_append_fast(
    al_list(
      al_list(al_sym("align8")),
      al_list(al_sym("lbl"), "a64_str_t_raw"),
      al_list(al_sym("bytes"), "t"),
      al_list(al_sym("zeros"), int64_t{7}),
      al_list(al_sym("lbl"), "a64_str_ok_raw"),
      al_list(al_sym("bytes"), "ok"),
      al_list(al_sym("zeros"), int64_t{6}),
      al_list(al_sym("lbl"), "a64_str_err_raw"),
      al_list(al_sym("bytes"), "err"),
      al_list(al_sym("zeros"), int64_t{5}),
      al_list(al_sym("lbl"), "rt_str_empty"),
      al_list(al_sym("u64"), int64_t{6160}),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_val_empty_str"),
      al_list(al_sym("u64"), int64_t{7})
    ),
    xa_append_fast(
      xa_be_a64_rt_data_strs(),
      xa_append_fast(
        xa_be_a64_rt_data_globals_base_tgt(tgt_desc, minos),
        xa_append_fast(bclo_data, symtab_data)
      )
    )
  );
}

/// Assemble all static runtime `.data` forms with default Linux/Android conservative HW flags.
[[nodiscard]] AlVal xa_be_a64_rt_data_for_opts(auto bclo_refs, auto jit_syms) {
  return xa_be_a64_rt_data_for_opts_tgt(bclo_refs, jit_syms, nullptr, nullptr);
}

/// Emit the PAL-only `.data` globals (tracked perm slabs, --lib lifecycle and library-thread state, pool worker
/// handle table, init error buffer) for relocatable AArch64 objects; the 8 KiB futex parking table only on Apple
/// targets. Static zero-libc ELF binaries never reference any of them.
[[nodiscard]] AlVal xa_be_a64_rt_data_pal(auto apple_p) {
  return xa_append_fast(
    al_list(
      al_list(al_sym("align8")),
      al_list(al_sym("lbl"), "rt_perm_chunk_head"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_lib_lifecycle_lock"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_lib_init_state"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_lib_err_active"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_lib_init_owner"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_lib_tc_count"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_lib_tc_key"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_lib_thr_live"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_lib_stopping"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_pool_stop"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_lib_orphan_msgs"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_has_fsgsbase"),
      al_list(al_sym("u64"), int64_t{0}),
      al_list(al_sym("lbl"), "rt_lib_pool_thr"),
      al_list(al_sym("zeros"), int64_t{128}),
      al_list(al_sym("lbl"), "rt_lib_init_errbuf"),
      al_list(al_sym("zeros"), int64_t{256})
    ),
    [&]() -> AlVal {
      if (al_truthy(apple_p)) {
        return al_list(
          al_list(al_sym("align16")),
          al_list(al_sym("lbl"), "rt_pal_futex_table"),
          al_list(al_sym("zeros"), int64_t{8192})
        );
      } else {
        return nullptr;
      }
    }()
  );
}

/// Assemble static runtime `.data` forms for a given builtin closure set without JIT symbols.
[[nodiscard]] AlVal xa_be_a64_rt_data_for(auto bclo_refs) {
  return xa_be_a64_rt_data_for_opts(bclo_refs, nullptr);
}

/// Assemble minimal static runtime `.data` forms with no extra builtin closures or JIT symbols.
[[nodiscard]] AlVal xa_be_a64_rt_data() {
  return xa_be_a64_rt_data_for(nullptr);
}

/// Emit the Linux AArch64 `_start` entrypoint and raw CLI helpers: parses `--gc-size`/`--sandbox-worker`,
/// mmaps TC (`x28`/TPIDR_EL0) and 4 MiB nursery, runs `xa_init_program`, and dispatches `xa-cli-main` or `--call`/`--jit-aln`/`--bench`/`--gc-stats`.
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir() {
  return xa_be_a64_tramp_start_ir_opts(nullptr);
}

/// Emit `_start` and the CLI dispatcher for AArch64 Linux ELFs (`cli-main-p` drops generic CLI, `dd-p` keeps `--` scan).
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_opts_dd(auto cli_main_p, auto dd_p) {
  return xa_append_fast(
    xa_be_a64_tramp_start_ir_p1(),
    xa_append_fast(
      xa_be_a64_tramp_start_ir_p2(),
      xa_append_fast(
        xa_be_a64_tramp_start_ir_p3_opts(cli_main_p, dd_p),
        [&]() -> AlVal {
          if (al_truthy(cli_main_p)) {
            return xa_be_a64_tramp_start_exit_ir();
          } else {
            return xa_append_fast(
              xa_be_a64_tramp_start_cli_scan_ir(),
              xa_append_fast(
                xa_be_a64_tramp_start_ir_p4(),
                xa_append_fast(
                  xa_be_a64_tramp_start_ir_p5(),
                  xa_append_fast(
                    xa_be_a64_tramp_start_ir_p6(),
                    xa_append_fast(
                      xa_be_a64_tramp_start_ir_p7(),
                      xa_append_fast(xa_be_a64_tramp_start_ir_p8(), xa_be_a64_tramp_start_ir_p9())
                    )
                  )
                )
              )
            );
          }
        }()
      )
    )
  );
}

/// Omit generic dispatch when the export table is known to contain the custom CLI entry.
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_opts(auto cli_main_p) {
  return xa_be_a64_tramp_start_ir_opts_dd(cli_main_p, true);
}

/// Part 1 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: Helper: a64_cstr_eq(x0=s1, x1=s2) -> x0=1|0.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p1() {
  return al_list(
    al_list(al_sym("lbl"), "a64_cstr_eq"),
    al_list(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_ceq_lp"),
    al_list(al_sym("ldr-rb"), int64_t{3}, int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("ldr-rb"), int64_t{4}, int64_t{1}, int64_t{2}, int64_t{0}),
    al_list(al_sym("cmp-r"), int64_t{3}, int64_t{4}),
    al_list(al_sym("bcond"), "ne", ".La_ceq_no"),
    al_list(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{1}),
    al_list(al_sym("cbnz"), int64_t{3}, ".La_ceq_lp"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), ".La_ceq_no"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "a64_write_cstr_raw"),
    al_list(al_sym("movn"), int64_t{2}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_wcr_lp"),
    al_list(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{1}),
    al_list(al_sym("ldr-rb"), int64_t{3}, int64_t{1}, int64_t{2}, int64_t{0}),
    al_list(al_sym("cbnz"), int64_t{3}, ".La_wcr_lp"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{64}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "a64_write_u64"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{3}, int64_t{29}),
    al_list(al_sym("movz"), int64_t{4}, int64_t{10}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{5}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_wu_lp"),
    al_list(al_sym("udiv"), int64_t{6}, int64_t{1}, int64_t{4}),
    al_list(al_sym("msub"), int64_t{7}, int64_t{6}, int64_t{4}, int64_t{1}),
    al_list(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{48}),
    al_list(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{1}),
    al_list(al_sym("str-b"), int64_t{7}, int64_t{3}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{5}, int64_t{5}, int64_t{1}),
    al_list(al_sym("mov-rr"), int64_t{1}, int64_t{6}),
    al_list(al_sym("cbnz"), int64_t{1}, ".La_wu_lp"),
    al_list(al_sym("lbl"), ".La_wu_pad"),
    al_list(al_sym("cmp-r"), int64_t{5}, int64_t{2}),
    al_list(al_sym("bcond"), "ge", ".La_wu_wr"),
    al_list(al_sym("movz"), int64_t{7}, int64_t{48}, int64_t{0}),
    al_list(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{1}),
    al_list(al_sym("str-b"), int64_t{7}, int64_t{3}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{5}, int64_t{5}, int64_t{1}),
    al_list(al_sym("b"), ".La_wu_pad"),
    al_list(al_sym("lbl"), ".La_wu_wr"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{1}, int64_t{3}),
    al_list(al_sym("mov-rr"), int64_t{2}, int64_t{5}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{64}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "_start"),
    al_list(al_sym("ldr-x"), int64_t{19}, int64_t{31}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{20}, int64_t{31}, int64_t{8}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_argc"),
    al_list(al_sym("str-x"), int64_t{19}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_argv"),
    al_list(al_sym("str-x"), int64_t{20}, int64_t{16}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{0}, int64_t{19}, int64_t{1}),
    al_list(al_sym("add-r-lsl"), int64_t{0}, int64_t{20}, int64_t{0}, int64_t{3}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_envp"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "a64_detect_cpu_features"),
    al_list(al_sym("movz"), int64_t{21}, int64_t{64}, int64_t{1}),
    al_list(al_sym("movz"), int64_t{23}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{22}, int64_t{1}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_m4a_arg_lp"),
    al_list(al_sym("cmp-r"), int64_t{22}, int64_t{19}),
    al_list(al_sym("bcond"), "ge", ".La_m4a_arg_dn"),
    al_list(al_sym("add-r-lsl"), int64_t{9}, int64_t{20}, int64_t{22}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{9}, int64_t{9}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{9}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_m4a_arg_dn"),
    al_list(al_sym("ldr-b"), int64_t{0}, int64_t{9}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{45}),
    al_list(al_sym("bcond"), "ne", ".La_m4a_arg_nx"),
    al_list(al_sym("ldr-b"), int64_t{0}, int64_t{9}, int64_t{1}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{45}),
    al_list(al_sym("bcond"), "eq", ".La_m4a_arg_dd"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{115}),
    al_list(al_sym("bcond"), "ne", ".La_m4a_arg_nx"),
    al_list(al_sym("ldr-b"), int64_t{0}, int64_t{9}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_m4a_arg_sz"),
    al_list(al_sym("b"), ".La_m4a_arg_nx"),
    al_list(al_sym("lbl"), ".La_m4a_arg_dd"),
    al_list(al_sym("ldr-b"), int64_t{0}, int64_t{9}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_m4a_arg_dn"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_sbworker"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_m4a_chk_gcsz"),
    al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{17}, "rt_opt_sbworker"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}),
    al_list(al_sym("b"), ".La_m4a_arg_nx"),
    al_list(al_sym("lbl"), ".La_m4a_chk_gcsz"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_gcsize"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "ne", ".La_m4a_arg_sz"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_gcthresh"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "ne", ".La_m4a_arg_sz"),
    al_list(al_sym("b"), ".La_m4a_arg_nx"),
    al_list(al_sym("lbl"), ".La_m4a_arg_sz"),
    al_list(al_sym("add-i"), int64_t{22}, int64_t{22}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{22}, int64_t{19}),
    al_list(al_sym("bcond"), "ge", ".La_m4a_arg_dn"),
    al_list(al_sym("add-r-lsl"), int64_t{9}, int64_t{20}, int64_t{22}, int64_t{3})
  );
}

/// Part 2 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), continuing into: Allocate 131072B TC via mmap (syscall 222 on Linux AArch64).
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p2() {
  return al_list(
    al_list(al_sym("ldr-x"), int64_t{9}, int64_t{9}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{9}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_m4a_arg_dn"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{3}, int64_t{10}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{4}, int64_t{16384}, int64_t{1}),
    al_list(al_sym("lbl"), ".La_m4a_num_lp"),
    al_list(al_sym("add-r"), int64_t{16}, int64_t{9}, int64_t{1}),
    al_list(al_sym("ldr-b"), int64_t{2}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{2}, int64_t{48}),
    al_list(al_sym("bcond"), "lt", ".La_m4a_num_dn"),
    al_list(al_sym("cmp-i"), int64_t{2}, int64_t{57}),
    al_list(al_sym("bcond"), "gt", ".La_m4a_num_dn"),
    al_list(al_sym("cmp-i"), int64_t{1}, int64_t{18}),
    al_list(al_sym("bcond"), "lt", ".La_m4a_num_dig"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{4}),
    al_list(al_sym("b"), ".La_m4a_num_nx"),
    al_list(al_sym("lbl"), ".La_m4a_num_dig"),
    al_list(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{48}),
    al_list(al_sym("mul"), int64_t{0}, int64_t{0}, int64_t{3}),
    al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cmp-r"), int64_t{0}, int64_t{4}),
    al_list(al_sym("bcond"), "le", ".La_m4a_num_nx"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{4}),
    al_list(al_sym("lbl"), ".La_m4a_num_nx"),
    al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}),
    al_list(al_sym("b"), ".La_m4a_num_lp"),
    al_list(al_sym("lbl"), ".La_m4a_num_dn"),
    al_list(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_m4a_arg_nx"),
    al_list(al_sym("movz"), int64_t{3}, int64_t{1}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{0}, int64_t{3}),
    al_list(al_sym("bcond"), "cs", ".La_m4a_num_ok"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
    al_list(al_sym("lbl"), ".La_m4a_num_ok"),
    al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{4095}),
    al_list(al_sym("and-bm"), int64_t{21}, int64_t{0}, int64_t{52}, int64_t{51}),
    al_list(al_sym("movz"), int64_t{23}, int64_t{1}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_m4a_arg_nx"),
    al_list(al_sym("add-i"), int64_t{22}, int64_t{22}, int64_t{1}),
    al_list(al_sym("b"), ".La_m4a_arg_lp"),
    al_list(al_sym("lbl"), ".La_m4a_arg_dn"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{1}, int64_t{2}, int64_t{1}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{3}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{3}, int64_t{34}, int64_t{0}),
    al_list(al_sym("movn"), int64_t{4}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{5}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{222}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "le", ".La_m4a_oom"),
    al_list(al_sym("mov-rr"), int64_t{28}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{28}, int64_t{28}, int64_t{0}),
    al_list(al_sym("msr-tpidr"), int64_t{28}),
    al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{15}),
    al_list(al_sym("movz"), int64_t{17}, int64_t{7}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{4040}),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{21}),
    al_list(al_sym("bl"), "rt_w1s_init_heap"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "le", ".La_m4a_oom"),
    al_list(al_sym("add-r"), int64_t{1}, int64_t{0}, int64_t{21}),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{28}, int64_t{16}),
    al_list(al_sym("str-x"), int64_t{1}, int64_t{28}, int64_t{24}),
    al_list(al_sym("str-x"), int64_t{21}, int64_t{28}, int64_t{32}),
    al_list(al_sym("mov-rr"), int64_t{27}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{26}, int64_t{1}),
    al_list(al_sym("cmp-i"), int64_t{23}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_m4a_semi_ok"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_semi_size"),
    al_list(al_sym("str-x"), int64_t{21}, int64_t{16}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_m4a_semi_ok"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
    al_list(al_sym("sub-i12"), int64_t{0}, int64_t{0}, int64_t{1536}),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{28}, int64_t{504}),
    al_list(al_sym("adr-lbl"), int64_t{0}, "rt_str_empty"),
    al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_val_empty_str"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{29}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{30}, int64_t{0}, int64_t{0}),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{4}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-32}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-40}),
    al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0})
  );
}

/// Initialize telemetry, the top-level program and argv, then look up the custom CLI entry.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p3_opts(auto cli_main_p, auto dd_p) {
  return xa_append_fast(
    al_list(
      al_list(al_sym("bl"), "rt_sigaction_ign_pipe"),
      al_list(al_sym("bl"), "rt_init_main_stk"),
      al_list(al_sym("bl"), "rt_cli_env_telemetry"),
      al_list(al_sym("tbz"), int64_t{0}, int64_t{0}, ".La_env_nogc"),
      al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
      al_list(al_sym("adr-lbl"), int64_t{17}, "a64_opt_gcstats"),
      al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}),
      al_list(al_sym("lbl"), ".La_env_nogc"),
      al_list(al_sym("tbz"), int64_t{0}, int64_t{1}, ".La_env_noprof"),
      al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
      al_list(al_sym("adr-lbl"), int64_t{17}, "a64_opt_profile"),
      al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}),
      al_list(al_sym("adr-lbl"), int64_t{17}, "a64_opt_profjson"),
      al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}),
      al_list(al_sym("lbl"), ".La_env_noprof"),
      al_list(al_sym("adr-lbl"), int64_t{0}, "a64_str_t_raw"),
      al_list(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(al_sym("bl"), "rt_intern_buf"),
      al_list(al_sym("adr-lbl"), int64_t{16}, "rt_val_t"),
      al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0})
    ),
    xa_append_fast(
      [&]() -> AlVal {
        if (al_truthy(dd_p)) {
          return al_list(
            al_list(al_sym("movz"), int64_t{23}, int64_t{1}, int64_t{0}),
            al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_argc"),
            al_list(al_sym("ldr-x"), int64_t{24}, int64_t{16}, int64_t{0}),
            al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_argv"),
            al_list(al_sym("ldr-x"), int64_t{25}, int64_t{16}, int64_t{0}),
            al_list(al_sym("lbl"), ".La_cli_dd_find"),
            al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
            al_list(al_sym("bcond"), "ge", ".La_cli_dd_done"),
            al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
            al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
            al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
            al_list(al_sym("bcond"), "eq", ".La_cli_dd_done"),
            al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_dashdash"),
            al_list(al_sym("bl"), "a64_cstr_eq"),
            al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
            al_list(al_sym("bcond"), "ne", ".La_cli_dd_found"),
            al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
            al_list(al_sym("b"), ".La_cli_dd_find"),
            al_list(al_sym("lbl"), ".La_cli_dd_found"),
            al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
            al_list(al_sym("sub-i"), int64_t{24}, int64_t{24}, int64_t{1}),
            al_list(al_sym("lbl"), ".La_cli_dd_build"),
            al_list(al_sym("cmp-r"), int64_t{24}, int64_t{23}),
            al_list(al_sym("bcond"), "lt", ".La_cli_dd_done"),
            al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{24}, int64_t{3}),
            al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
            al_list(al_sym("bl"), "rt_w1s_str_from_cstr"),
            al_list(al_sym("adr-lbl"), int64_t{16}, "rt_user_cli_list"),
            al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
            al_list(al_sym("bl"), "rt_b_cons"),
            al_list(al_sym("adr-lbl"), int64_t{16}, "rt_user_cli_list"),
            al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
            al_list(al_sym("sub-i"), int64_t{24}, int64_t{24}, int64_t{1}),
            al_list(al_sym("b"), ".La_cli_dd_build"),
            al_list(al_sym("lbl"), ".La_cli_dd_done")
          );
        } else {
          return nullptr;
        }
      }(),
      al_list(
        al_list(al_sym("bl"), "xa_init_program"),
        al_list(al_sym("bl"), "rt_freeze_const_globals"),
        al_list(al_sym("adr-lbl"), int64_t{16}, "rt_opt_sbworker"),
        al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{0}),
        al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}),
        al_list(al_sym("bcond"), "eq", ".La_cli_sbw_done"),
        al_list(al_sym("bl"), "rt_sandbox_worker_main"),
        al_list(al_sym("b"), ".La_cli_exit0"),
        al_list(al_sym("lbl"), ".La_cli_sbw_done"),
        al_list(al_sym("adr-lbl"), int64_t{0}, "xa_exports_table"),
        al_list(al_sym("adr-lbl"), int64_t{1}, "a64_cstr_xa_cli_main"),
        al_list(al_sym("bl"), "rt_find_export"),
        al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
        al_list(
          al_sym("bcond"),
          "eq",
          (al_truthy(cli_main_p) ? ".La_cli_exit0" : ".La_cli_nocli")
        ),
        al_list(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
        al_list(al_sym("mov-rr"), int64_t{2}, int64_t{31}),
        al_list(al_sym("bl"), "rt_call_clo"),
        al_list(al_sym("mov-rr"), int64_t{25}, int64_t{0}),
        al_list(al_sym("b"), ".La_cli_after_call")
      )
    )
  );
}

/// Without a custom CLI, validate and scan the native runtime options.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_cli_scan_ir() {
  return al_list(
    al_list(al_sym("lbl"), ".La_cli_nocli"),
    al_list(al_sym("bl"), "rt_cli_validate_flags"),
    al_list(al_sym("movz"), int64_t{23}, int64_t{1}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_argc"),
    al_list(al_sym("ldr-x"), int64_t{24}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_argv"),
    al_list(al_sym("ldr-x"), int64_t{25}, int64_t{16}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_cli_fl_lp"),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_fl_dn"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_fl_dn"),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_dashdash"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "ne", ".La_cli_fl_dn"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_gcstats"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_gcsz"),
    al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{17}, "a64_opt_gcstats"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx")
  );
}

/// Part 4 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --gc-size / --gc-thresh / -s (skip value).
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p4() {
  return al_list(
    al_list(al_sym("lbl"), ".La_cli_chk_gcsz"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{9}, int64_t{16}, int64_t{0}),
    al_list(al_sym("ldr-b"), int64_t{0}, int64_t{9}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{45}),
    al_list(al_sym("bcond"), "ne", ".La_cli_chk_raw"),
    al_list(al_sym("ldr-b"), int64_t{0}, int64_t{9}, int64_t{1}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{115}),
    al_list(al_sym("bcond"), "ne", ".La_cli_chk_gcsz2"),
    al_list(al_sym("ldr-b"), int64_t{0}, int64_t{9}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_skip_val"),
    al_list(al_sym("b"), ".La_cli_chk_raw"),
    al_list(al_sym("lbl"), ".La_cli_chk_gcsz2"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_gcsize"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "ne", ".La_cli_skip_val"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_gcthresh"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_raw"),
    al_list(al_sym("lbl"), ".La_cli_skip_val"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_raw"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_raw"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_call"),
    al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{17}, "a64_opt_raw"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_call"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_call"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_arg"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_call_cstr"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_arg"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_arg"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_iarg"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_w1s_str_from_cstr"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_b_cons"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_iarg"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_intarg"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_args"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_w1s_str_from_cstr"),
    al_list(al_sym("bl"), "rt_b_string_to_number"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_b_cons"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx")
  );
}

/// Part 5 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --args.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p5() {
  return al_list(
    al_list(al_sym("lbl"), ".La_cli_chk_args"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_args"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_bench"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_w1s_str_from_cstr"),
    al_list(al_sym("bl"), "rt_b_parse_lisp"),
    al_list(al_sym("bl"), "rt_cli_args_list"),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-32}),
    al_list(al_sym("lbl"), ".La_cli_args_lp"),
    al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-32}),
    al_list(al_sym("and-bm"), int64_t{16}, int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{1}),
    al_list(al_sym("bcond"), "ne", ".La_cli_fl_nx"),
    al_list(al_sym("bl"), "rt_b_car"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_b_cons"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-32}),
    al_list(al_sym("bl"), "rt_b_cdr"),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-32}),
    al_list(al_sym("b"), ".La_cli_args_lp"),
    al_list(al_sym("lbl"), ".La_cli_chk_bench"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_bench"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_filearg"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{9}, int64_t{16}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{3}, int64_t{10}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_cli_bn_lp"),
    al_list(al_sym("add-r"), int64_t{16}, int64_t{9}, int64_t{1}),
    al_list(al_sym("ldr-b"), int64_t{2}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{2}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_bn_dn"),
    al_list(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{48}),
    al_list(al_sym("cmp-i"), int64_t{2}, int64_t{9}),
    al_list(al_sym("bcond"), "hi", ".La_cli_bad"),
    al_list(al_sym("mul"), int64_t{0}, int64_t{0}, int64_t{3}),
    al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}),
    al_list(al_sym("cmp-i"), int64_t{1}, int64_t{18}),
    al_list(al_sym("bcond"), "hi", ".La_cli_bad"),
    al_list(al_sym("b"), ".La_cli_bn_lp"),
    al_list(al_sym("lbl"), ".La_cli_bn_dn"),
    al_list(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_bad"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_bench"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_filearg"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_filearg"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "ne", ".La_cli_do_filearg"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_filearg2"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_alnfilearg"),
    al_list(al_sym("lbl"), ".La_cli_do_filearg"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_cli_file_arg"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_b_cons"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_alnfilearg"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_alnfilearg"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_alnmanifest"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_cli_aln_file_arg"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_b_cons"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx")
  );
}

/// Part 6 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --aln-manifest.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p6() {
  return al_list(
    al_list(al_sym("lbl"), ".La_cli_chk_alnmanifest"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_alnmanifest"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_out"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_cli_aln_manifest"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_b_cons"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_out"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_out"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_outelf"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_out_cstr"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_outelf"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_outelf"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_outelfhex"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_outelf_cstr"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_outelfhex"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_outelfhex"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_jitaln"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_outelfhex_cstr"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_jitaln"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_jitaln"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_prof"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_jit_cstr"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_prof"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_profile"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_profj"),
    al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{17}, "a64_opt_profile"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_profj"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_profjson"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_fmtprog"),
    al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{17}, "a64_opt_profile"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{17}, "a64_opt_profjson"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_fmtprog"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_fmtprog"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_compd"),
    al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{17}, "a64_opt_fmtprog"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx")
  );
}

/// Part 7 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --compile-daemon.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p7() {
  return al_list(
    al_list(al_sym("lbl"), ".La_cli_chk_compd"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_compd"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_rinit"),
    al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{17}, "a64_opt_compd"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_rinit"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_rinit"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_rstep"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_rinit"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_rstep"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_rstep"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_rreply"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_rstep"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_rreply"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_rreply"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_tsep"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_rreply"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_tsep"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_tsep"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_sfile"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_tsep"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_fl_nx"),
    al_list(al_sym("lbl"), ".La_cli_chk_sfile"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_fl_sfile"),
    al_list(al_sym("bl"), "a64_cstr_eq"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_fl_nx"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{23}, int64_t{24}),
    al_list(al_sym("bcond"), "ge", ".La_cli_bad"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{25}, int64_t{23}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_sfile"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_cli_fl_nx"),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("b"), ".La_cli_fl_lp"),
    al_list(al_sym("lbl"), ".La_cli_fl_dn"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_b_reverse"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{25}, int64_t{7}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_compd"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_dorepl"),
    al_list(al_sym("bl"), "rt_cli_run_comp_daemon"),
    al_list(al_sym("b"), ".La_cli_after_call")
  );
}

/// Part 8 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: Dispatch --repl-init if specified.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p8() {
  return al_list(
    al_list(al_sym("lbl"), ".La_cli_chk_dorepl"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_rinit"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_dojit"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_rstep"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_rreply"),
    al_list(al_sym("ldr-x"), int64_t{2}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_tsep"),
    al_list(al_sym("ldr-x"), int64_t{3}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_sfile"),
    al_list(al_sym("ldr-x"), int64_t{4}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_raw"),
    al_list(al_sym("ldr-x"), int64_t{5}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_cli_run_repl"),
    al_list(al_sym("b"), ".La_cli_after_call"),
    al_list(al_sym("lbl"), ".La_cli_chk_dojit"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_jit_cstr"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_docall"),
    al_list(al_sym("bl"), "rt_cli_aln_file_arg"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_call_cstr"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("ldr-x"), int64_t{2}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_w2s_jit_cli_exec"),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_call_cstr"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_after_call"),
    al_list(al_sym("b"), ".La_cli_print_res"),
    al_list(al_sym("lbl"), ".La_cli_chk_docall"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_call_cstr"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_after_call"),
    al_list(al_sym("adr-lbl"), int64_t{0}, "xa_exports_table"),
    al_list(al_sym("bl"), "rt_find_export"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_bad_call"),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_bench"),
    al_list(al_sym("ldr-x"), int64_t{23}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{23}, int64_t{0}),
    al_list(al_sym("bcond"), "gt", ".La_cli_have_it"),
    al_list(al_sym("movz"), int64_t{23}, int64_t{1}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_cli_have_it"),
    al_list(al_sym("mov-rr"), int64_t{24}, int64_t{23}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_bench"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "le", ".La_cli_blp"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_bench_t0"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{113}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("lbl"), ".La_cli_blp"),
    al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_cli_call_args"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_apply_list"),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
    al_list(al_sym("sub-i"), int64_t{23}, int64_t{23}, int64_t{1}),
    al_list(al_sym("cmp-i"), int64_t{23}, int64_t{0}),
    al_list(al_sym("bcond"), "gt", ".La_cli_blp"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_bench"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "le", ".La_cli_print_res"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_bench_t1"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{113}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_bench_t0"),
    al_list(al_sym("adr-lbl"), int64_t{17}, "a64_bench_t1"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{17}, int64_t{0}),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("sub-r"), int64_t{0}, int64_t{0}, int64_t{1}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{51712}, int64_t{0}),
    al_list(al_sym("movk"), int64_t{2}, int64_t{15258}, int64_t{1}),
    al_list(al_sym("mul"), int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{17}, int64_t{8}),
    al_list(al_sym("ldr-x"), int64_t{2}, int64_t{16}, int64_t{8}),
    al_list(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{2}),
    al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{1000}, int64_t{0}),
    al_list(al_sym("mul"), int64_t{1}, int64_t{24}, int64_t{2}),
    al_list(al_sym("udiv"), int64_t{0}, int64_t{0}, int64_t{1}),
    al_list(al_sym("udiv"), int64_t{23}, int64_t{0}, int64_t{2}),
    al_list(al_sym("msub"), int64_t{24}, int64_t{23}, int64_t{2}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_bench_pfx"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{1}, int64_t{23}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
    al_list(al_sym("bl"), "a64_write_u64"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_dot"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{1}, int64_t{24}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{3}, int64_t{0}),
    al_list(al_sym("bl"), "a64_write_u64"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_nl"),
    al_list(al_sym("bl"), "a64_write_cstr_raw")
  );
}

/// Emit/print the generic call result, clean up any JIT buffer, then emit the common epilogue.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_ir_p9() {
  return xa_append_fast(xa_be_a64_tramp_start_result_ir(), xa_be_a64_tramp_start_exit_ir());
}

/// Emit the generic dispatcher's result and release any CLI-owned JIT buffer.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_result_ir() {
  return al_list(
    al_list(al_sym("lbl"), ".La_cli_print_res"),
    al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_fmtprog"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_use_raw"),
    al_list(al_sym("movz"), int64_t{1}, int64_t{2}, int64_t{0}),
    al_list(al_sym("b"), ".La_cli_raw_ok"),
    al_list(al_sym("lbl"), ".La_cli_use_raw"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_raw"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_cli_raw_ok"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_out_cstr"),
    al_list(al_sym("ldr-x"), int64_t{2}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_outelf_cstr"),
    al_list(al_sym("ldr-x"), int64_t{3}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_outelfhex_cstr"),
    al_list(al_sym("ldr-x"), int64_t{4}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bl"), "rt_cli_emit_result"),
    al_list(al_sym("bl"), "rt_w2s_jit_cli_cleanup")
  );
}

/// Share profile/GC reports, process exit, and startup failure handling across CLI layouts.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_start_exit_ir() {
  return al_list(
    al_list(al_sym("lbl"), ".La_cli_after_call"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_profile"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_profjson"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("orr-r"), int64_t{16}, int64_t{0}, int64_t{1}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_chk_gcst"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
    al_list(al_sym("bl"), "rt_print_profile"),
    al_list(al_sym("lbl"), ".La_cli_chk_gcst"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "a64_opt_gcstats"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_cli_exit_ret"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_gccoll_pfx"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{144}),
    al_list(al_sym("ldr-x"), int64_t{2}, int64_t{28}, int64_t{152}),
    al_list(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
    al_list(al_sym("bl"), "a64_write_u64"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_gc_minor"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{144}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
    al_list(al_sym("bl"), "a64_write_u64"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_gc_major"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{152}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
    al_list(al_sym("bl"), "a64_write_u64"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_gc_alloc"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{160}),
    al_list(al_sym("ldr-x"), int64_t{2}, int64_t{28}, int64_t{16}),
    al_list(al_sym("sub-r"), int64_t{3}, int64_t{27}, int64_t{2}),
    al_list(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{3}),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
    al_list(al_sym("bl"), "a64_write_u64"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_gc_live"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{168}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
    al_list(al_sym("bl"), "a64_write_u64"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_gc_wswept"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_weak_swept"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{16}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
    al_list(al_sym("bl"), "a64_write_u64"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_nl"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("lbl"), ".La_cli_exit_ret"),
    al_list(al_sym("and-bm"), int64_t{16}, int64_t{25}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}),
    al_list(al_sym("bcond"), "ne", ".La_cli_exit0"),
    al_list(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
    al_list(al_sym("asrv"), int64_t{0}, int64_t{25}, int64_t{16}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("lbl"), ".La_cli_exit0"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("lbl"), ".La_cli_bad_call"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_bad_call"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("lbl"), ".La_cli_bad"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_bad_cli"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("lbl"), ".La_m4a_oom"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_msg_init_oom"),
    al_list(al_sym("bl"), "a64_write_cstr_raw"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0})
  );
}

/// Emit hand-written AArch64 low-level runtime trampolines: `rt_gc_entry`, `rt_call_clo`,
/// `rt_call_clo_vec` (fixed tail-jump + variadic counted frame), and `rt_clone_thread` (Linux clone syscall 220).
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir() {
  return xa_append_fast(
    xa_be_a64_tramp_core_ir_p1(),
    xa_append_fast(
      xa_be_a64_tramp_core_ir_p2(),
      xa_append_fast(
        xa_be_a64_tramp_core_ir_p3(),
        xa_append_fast(xa_be_a64_tramp_core_ir_p4(), xa_be_a64_tramp_core_ir_p5())
      )
    )
  );
}

/// Part 1 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: GC entrypoint (counted N=4 frame saving x19..x22).
// local
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir_p1() {
  return al_list(
    al_list(al_sym("lbl"), "rt_gc_entry"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{4}, int64_t{0}),
    al_list(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
    al_list(al_sym("stp-off"), int64_t{21}, int64_t{20}, int64_t{29}, int64_t{-4}),
    al_list(al_sym("stur-x"), int64_t{22}, int64_t{29}, int64_t{-40}),
    al_list(al_sym("bl"), "rt_gc_run"),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("ldp-off"), int64_t{22}, int64_t{21}, int64_t{29}, int64_t{-5}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_call_clo"),
    al_list(al_sym("and-bm"), int64_t{16}, int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{4}),
    al_list(al_sym("bcond"), "ne", "rt_err_notfn"),
    al_list(al_sym("ldur-x"), int64_t{10}, int64_t{0}, int64_t{4}),
    al_list(al_sym("ldur-x"), int64_t{11}, int64_t{0}, int64_t{12}),
    al_list(al_sym("cmn-i"), int64_t{11}, int64_t{1}),
    al_list(al_sym("bcond"), "ne", ".La_cclo_fixed"),
    al_list(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
    al_list(al_sym("mov-rr"), int64_t{1}, int64_t{2}),
    al_list(al_sym("br"), int64_t{10}),
    al_list(al_sym("lbl"), ".La_cclo_fixed"),
    al_list(al_sym("cmp-r"), int64_t{1}, int64_t{11}),
    al_list(al_sym("bcond"), "ne", "rt_err_arity_clo"),
    al_list(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{1}, int64_t{8}),
    al_list(al_sym("bcond"), "le", ".La_cclo_regs"),
    al_list(al_sym("sub-i"), int64_t{12}, int64_t{1}, int64_t{8}),
    al_list(al_sym("cmp-i"), int64_t{12}, int64_t{1024}),
    al_list(al_sym("bcond"), "hi", "rt_err_arity"),
    al_list(al_sym("str-x"), int64_t{12}, int64_t{28}, int64_t{200}),
    al_list(al_sym("add-i"), int64_t{13}, int64_t{28}, int64_t{512}),
    al_list(al_sym("add-i"), int64_t{14}, int64_t{2}, int64_t{64}),
    al_list(al_sym("movz"), int64_t{15}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_cclo_xloop"),
    al_list(al_sym("cmp-r"), int64_t{15}, int64_t{12}),
    al_list(al_sym("bcond"), "cs", ".La_cclo_regs"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{14}, int64_t{15}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{17}, int64_t{16}, int64_t{0}),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{13}, int64_t{15}, int64_t{3}),
    al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{15}, int64_t{15}, int64_t{1}),
    al_list(al_sym("b"), ".La_cclo_xloop"),
    al_list(al_sym("lbl"), ".La_cclo_regs"),
    al_list(al_sym("mov-rr"), int64_t{12}, int64_t{2}),
    al_list(al_sym("mov-rr"), int64_t{13}, int64_t{1}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{1}),
    al_list(al_sym("bcond"), "lt", ".La_cclo_go"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{12}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{2}),
    al_list(al_sym("bcond"), "lt", ".La_cclo_go"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{12}, int64_t{8}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{3}),
    al_list(al_sym("bcond"), "lt", ".La_cclo_go"),
    al_list(al_sym("ldr-x"), int64_t{2}, int64_t{12}, int64_t{16}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{4}),
    al_list(al_sym("bcond"), "lt", ".La_cclo_go"),
    al_list(al_sym("ldr-x"), int64_t{3}, int64_t{12}, int64_t{24}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{5}),
    al_list(al_sym("bcond"), "lt", ".La_cclo_go"),
    al_list(al_sym("ldr-x"), int64_t{4}, int64_t{12}, int64_t{32}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{6}),
    al_list(al_sym("bcond"), "lt", ".La_cclo_go"),
    al_list(al_sym("ldr-x"), int64_t{5}, int64_t{12}, int64_t{40}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{7}),
    al_list(al_sym("bcond"), "lt", ".La_cclo_go"),
    al_list(al_sym("ldr-x"), int64_t{6}, int64_t{12}, int64_t{48}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{8}),
    al_list(al_sym("bcond"), "lt", ".La_cclo_go"),
    al_list(al_sym("ldr-x"), int64_t{7}, int64_t{12}, int64_t{56}),
    al_list(al_sym("lbl"), ".La_cclo_go"),
    al_list(al_sym("br"), int64_t{10}),
    al_list(al_sym("lbl"), "rt_tail_guard"),
    al_list(al_sym("adr-lbl"), int64_t{12}, "rt_tail_guard_ret"),
    al_list(al_sym("cmp-r"), int64_t{30}, int64_t{12}),
    al_list(al_sym("bcond"), "ne", ".La_tg_push_new"),
    al_list(al_sym("cbz"), int64_t{11}, ".La_tg_go"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{1}),
    al_list(al_sym("bcond"), "ne", ".La_tg_upd_b"),
    al_list(al_sym("ldur-x"), int64_t{14}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("movz"), int64_t{15}, int64_t{65532}, int64_t{0}),
    al_list(al_sym("movk"), int64_t{15}, int64_t{255}, int64_t{1}),
    al_list(al_sym("and-r"), int64_t{13}, int64_t{14}, int64_t{15}),
    al_list(al_sym("ubfm"), int64_t{13}, int64_t{13}, int64_t{39}, int64_t{38}),
    al_list(al_sym("ubfm"), int64_t{14}, int64_t{14}, int64_t{24}, int64_t{63}),
    al_list(al_sym("ubfm"), int64_t{14}, int64_t{14}, int64_t{40}, int64_t{39}),
    al_list(al_sym("orr-r"), int64_t{14}, int64_t{14}, int64_t{13}),
    al_list(al_sym("movz"), int64_t{15}, int64_t{256}, int64_t{1}),
    al_list(al_sym("orr-r"), int64_t{14}, int64_t{14}, int64_t{15}),
    al_list(al_sym("stur-x"), int64_t{14}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("b"), ".La_tg_go"),
    al_list(al_sym("lbl"), ".La_tg_upd_b")
  );
}

/// Part 2 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: code in 2..23: set bit `code` in mask_B.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir_p2() {
  return al_list(
    al_list(al_sym("movz"), int64_t{13}, int64_t{1}, int64_t{0}),
    al_list(al_sym("lslv"), int64_t{13}, int64_t{13}, int64_t{11}),
    al_list(al_sym("ldur-x"), int64_t{14}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("orr-r"), int64_t{14}, int64_t{14}, int64_t{13}),
    al_list(al_sym("stur-x"), int64_t{14}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("lbl"), ".La_tg_go"),
    al_list(al_sym("br"), int64_t{10}),
    al_list(al_sym("lbl"), ".La_tg_push_new"),
    al_list(al_sym("cbz"), int64_t{11}, ".La_tg_push"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{1}),
    al_list(al_sym("bcond"), "ne", ".La_tg_init_b"),
    al_list(al_sym("movz"), int64_t{11}, int64_t{256}, int64_t{1}),
    al_list(al_sym("b"), ".La_tg_push"),
    al_list(al_sym("lbl"), ".La_tg_init_b"),
    al_list(al_sym("movz"), int64_t{13}, int64_t{1}, int64_t{0}),
    al_list(al_sym("lslv"), int64_t{11}, int64_t{13}, int64_t{11}),
    al_list(al_sym("lbl"), ".La_tg_push"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("stur-x"), int64_t{11}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("blr"), int64_t{10}),
    al_list(al_sym("lbl"), "rt_tail_guard_ret"),
    al_list(al_sym("ldur-x"), int64_t{14}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("movz"), int64_t{15}, int64_t{65532}, int64_t{0}),
    al_list(al_sym("movk"), int64_t{15}, int64_t{255}, int64_t{1}),
    al_list(al_sym("and-r"), int64_t{12}, int64_t{14}, int64_t{15}),
    al_list(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_tg_p1_lp"),
    al_list(al_sym("cbz"), int64_t{12}, ".La_tg_p2"),
    al_list(al_sym("tbz"), int64_t{12}, int64_t{0}, ".La_tg_p1_sk"),
    al_list(al_sym("bl"), "rt_tail_guard_chk"),
    al_list(al_sym("lbl"), ".La_tg_p1_sk"),
    al_list(al_sym("ubfm"), int64_t{12}, int64_t{12}, int64_t{1}, int64_t{63}),
    al_list(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{1}),
    al_list(al_sym("b"), ".La_tg_p1_lp"),
    al_list(al_sym("lbl"), ".La_tg_p2"),
    al_list(al_sym("tbz"), int64_t{14}, int64_t{24}, ".La_tg_p3"),
    al_list(al_sym("movz"), int64_t{11}, int64_t{1}, int64_t{0}),
    al_list(al_sym("bl"), "rt_tail_guard_chk"),
    al_list(al_sym("lbl"), ".La_tg_p3"),
    al_list(al_sym("ubfm"), int64_t{12}, int64_t{14}, int64_t{25}, int64_t{63}),
    al_list(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_tg_p3_lp"),
    al_list(al_sym("cbz"), int64_t{12}, ".La_tg_done"),
    al_list(al_sym("tbz"), int64_t{12}, int64_t{0}, ".La_tg_p3_sk"),
    al_list(al_sym("bl"), "rt_tail_guard_chk"),
    al_list(al_sym("lbl"), ".La_tg_p3_sk"),
    al_list(al_sym("ubfm"), int64_t{12}, int64_t{12}, int64_t{1}, int64_t{63}),
    al_list(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{1}),
    al_list(al_sym("b"), ".La_tg_p3_lp"),
    al_list(al_sym("lbl"), ".La_tg_done"),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_tail_guard_chk"),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("cbz"), int64_t{11}, ".La_tg_ok"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{1}),
    al_list(al_sym("bcond"), "ne", ".La_tg_c6"),
    al_list(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cbz"), int64_t{17}, ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_i64_val"),
    al_list(al_sym("lbl"), ".La_tg_c6"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{6}),
    al_list(al_sym("bcond"), "ne", ".La_tg_c17"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{7}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{1}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_c17"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{17}),
    al_list(al_sym("bcond"), "ne", ".La_tg_c7"),
    al_list(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cbz"), int64_t{17}, ".La_tg_ok"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{6}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{5}),
    al_list(al_sym("bcond"), "ne", "rt_err_type"),
    al_list(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{-5}),
    al_list(al_sym("and-bm"), int64_t{17}, int64_t{17}, int64_t{61}, int64_t{4}),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{216}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_c7"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{7}),
    al_list(al_sym("bcond"), "ne", ".La_tg_tags"),
    al_list(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{5}),
    al_list(al_sym("bcond"), "ne", "rt_err_type"),
    al_list(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{-5}),
    al_list(al_sym("and-bm"), int64_t{17}, int64_t{17}, int64_t{61}, int64_t{4}),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{104}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{120}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{152}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_tags"),
    al_list(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{3}),
    al_list(al_sym("bcond"), "ne", ".La_tg_t4"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{2}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_t4"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{4}),
    al_list(al_sym("bcond"), "ne", ".La_tg_t5"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{3}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_t5"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{5}),
    al_list(al_sym("bcond"), "ne", ".La_tg_t9")
  );
}

/// Part 3 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), continuing into: Vector closure trampoline: rt_call_clo_vec(x0=clo, x1=args_vec) -> x0...
// local
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir_p3() {
  return al_list(
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{1}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_t9"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{9}),
    al_list(al_sym("bcond"), "ne", ".La_tg_t18"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_t18"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{18}),
    al_list(al_sym("bcond"), "ne", ".La_tg_sub"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{6}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_sub"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{5}),
    al_list(al_sym("bcond"), "ne", "rt_err_type"),
    al_list(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{-5}),
    al_list(al_sym("and-bm"), int64_t{17}, int64_t{17}, int64_t{61}, int64_t{4}),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{2}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s8"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{216}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s8"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{8}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s10"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{168}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s10"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{10}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s11"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{200}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s11"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{11}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s12"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{72}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s12"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{12}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s13"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{136}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s13"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{13}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s14"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{56}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s14"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{14}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s15"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{88}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s15"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{15}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s16"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{184}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s16"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{16}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s19"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{248}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s19"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{19}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s20"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{176}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s20"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{20}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s21"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{120}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s21"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{21}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s22"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{152}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s22"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{22}),
    al_list(al_sym("bcond"), "ne", ".La_tg_s23"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{64}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_s23"),
    al_list(al_sym("cmp-i"), int64_t{11}, int64_t{23}),
    al_list(al_sym("bcond"), "ne", "rt_err_type"),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{96}),
    al_list(al_sym("bcond"), "eq", ".La_tg_ok"),
    al_list(al_sym("b"), "rt_err_type"),
    al_list(al_sym("lbl"), ".La_tg_ok"),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_call_clo_vec"),
    al_list(al_sym("and-bm"), int64_t{16}, int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{4}),
    al_list(al_sym("bcond"), "ne", "rt_err_notfn"),
    al_list(al_sym("and-bm"), int64_t{16}, int64_t{1}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{5}),
    al_list(al_sym("bcond"), "ne", "rt_err_not_vec"),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{1}, int64_t{-5}),
    al_list(al_sym("and-bm"), int64_t{16}, int64_t{16}, int64_t{61}, int64_t{4}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{104}),
    al_list(al_sym("bcond"), "ne", "rt_err_not_vec"),
    al_list(al_sym("ldur-x"), int64_t{10}, int64_t{0}, int64_t{4}),
    al_list(al_sym("ldur-x"), int64_t{11}, int64_t{0}, int64_t{12}),
    al_list(al_sym("ldur-x"), int64_t{12}, int64_t{1}, int64_t{3}),
    al_list(al_sym("add-i"), int64_t{13}, int64_t{1}, int64_t{11}),
    al_list(al_sym("cmp-i"), int64_t{12}, int64_t{1032}),
    al_list(al_sym("bcond"), "hi", "rt_err_arity"),
    al_list(al_sym("cmn-i"), int64_t{11}, int64_t{1}),
    al_list(al_sym("bcond"), "eq", ".La_ccv_var")
  );
}

/// Part 4 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: Fixed-arity tail-jump path.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir_p4() {
  return al_list(
    al_list(al_sym("cmp-r"), int64_t{12}, int64_t{11}),
    al_list(al_sym("bcond"), "ne", ".La_ccv_arerr"),
    al_list(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{12}, int64_t{8}),
    al_list(al_sym("bcond"), "le", ".La_ccv_regs"),
    al_list(al_sym("sub-i"), int64_t{14}, int64_t{12}, int64_t{8}),
    al_list(al_sym("str-x"), int64_t{14}, int64_t{28}, int64_t{200}),
    al_list(al_sym("add-i"), int64_t{15}, int64_t{28}, int64_t{512}),
    al_list(al_sym("add-i"), int64_t{16}, int64_t{13}, int64_t{64}),
    al_list(al_sym("movz"), int64_t{17}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_ccv_xlp"),
    al_list(al_sym("cmp-r"), int64_t{17}, int64_t{14}),
    al_list(al_sym("bcond"), "cs", ".La_ccv_regs"),
    al_list(al_sym("add-r-lsl"), int64_t{0}, int64_t{16}, int64_t{17}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("add-r-lsl"), int64_t{0}, int64_t{15}, int64_t{17}, int64_t{3}),
    al_list(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{17}, int64_t{17}, int64_t{1}),
    al_list(al_sym("b"), ".La_ccv_xlp"),
    al_list(al_sym("lbl"), ".La_ccv_regs"),
    al_list(al_sym("cmp-i"), int64_t{12}, int64_t{1}),
    al_list(al_sym("bcond"), "lt", ".La_ccv_go"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{13}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{12}, int64_t{2}),
    al_list(al_sym("bcond"), "lt", ".La_ccv_go"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{13}, int64_t{8}),
    al_list(al_sym("cmp-i"), int64_t{12}, int64_t{3}),
    al_list(al_sym("bcond"), "lt", ".La_ccv_go"),
    al_list(al_sym("ldr-x"), int64_t{2}, int64_t{13}, int64_t{16}),
    al_list(al_sym("cmp-i"), int64_t{12}, int64_t{4}),
    al_list(al_sym("bcond"), "lt", ".La_ccv_go"),
    al_list(al_sym("ldr-x"), int64_t{3}, int64_t{13}, int64_t{24}),
    al_list(al_sym("cmp-i"), int64_t{12}, int64_t{5}),
    al_list(al_sym("bcond"), "lt", ".La_ccv_go"),
    al_list(al_sym("ldr-x"), int64_t{4}, int64_t{13}, int64_t{32}),
    al_list(al_sym("cmp-i"), int64_t{12}, int64_t{6}),
    al_list(al_sym("bcond"), "lt", ".La_ccv_go"),
    al_list(al_sym("ldr-x"), int64_t{5}, int64_t{13}, int64_t{40}),
    al_list(al_sym("cmp-i"), int64_t{12}, int64_t{7}),
    al_list(al_sym("bcond"), "lt", ".La_ccv_go"),
    al_list(al_sym("ldr-x"), int64_t{6}, int64_t{13}, int64_t{48}),
    al_list(al_sym("cmp-i"), int64_t{12}, int64_t{8}),
    al_list(al_sym("bcond"), "lt", ".La_ccv_go"),
    al_list(al_sym("ldr-x"), int64_t{7}, int64_t{13}, int64_t{56}),
    al_list(al_sym("lbl"), ".La_ccv_go"),
    al_list(al_sym("br"), int64_t{10}),
    al_list(al_sym("lbl"), ".La_ccv_arerr"),
    al_list(al_sym("mov-rr"), int64_t{1}, int64_t{12}),
    al_list(al_sym("b"), "rt_err_arity_clo"),
    al_list(al_sym("lbl"), ".La_ccv_var"),
    al_list(al_sym("orr-bm"), int64_t{14}, int64_t{12}, int64_t{0}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{15}, int64_t{14}, int64_t{1}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
    al_list(al_sym("lslv"), int64_t{15}, int64_t{15}, int64_t{16}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_ccv_stk_ok"),
    al_list(al_sym("add-i"), int64_t{16}, int64_t{16}, int64_t{16}),
    al_list(al_sym("add-r"), int64_t{16}, int64_t{16}, int64_t{15}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    al_list(al_sym("lbl"), ".La_ccv_stk_ok"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-ext"), int64_t{31}, int64_t{31}, int64_t{15}),
    al_list(al_sym("stur-x"), int64_t{14}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("movz"), int64_t{15}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_ccv_vlp"),
    al_list(al_sym("cmp-r"), int64_t{15}, int64_t{12}),
    al_list(al_sym("bcond"), "cs", ".La_ccv_vcall"),
    al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{13}, int64_t{15}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{17}, int64_t{16}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
    al_list(al_sym("lslv"), int64_t{16}, int64_t{15}, int64_t{16}),
    al_list(al_sym("add-ext"), int64_t{16}, int64_t{31}, int64_t{16}),
    al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{15}, int64_t{15}, int64_t{1}),
    al_list(al_sym("b"), ".La_ccv_vlp"),
    al_list(al_sym("lbl"), ".La_ccv_vcall"),
    al_list(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{12}),
    al_list(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
    al_list(al_sym("blr"), int64_t{10}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    al_list(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
    al_list(al_sym("bcond"), "ne", ".La_ccv_nomv"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    al_list(al_sym("lbl"), ".La_ccv_nomv"),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_clone_thread"),
    al_list(al_sym("and-bm"), int64_t{2}, int64_t{2}, int64_t{60}, int64_t{59}),
    al_list(al_sym("sub-i"), int64_t{9}, int64_t{2}, int64_t{32}),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{9}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{1}, int64_t{9}, int64_t{8}),
    al_list(al_sym("str-x"), int64_t{3}, int64_t{9}, int64_t{16}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{9}, int64_t{24})
  );
}

/// Part 5 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: clone(CLONE_VM|CLONE_FS|CLONE_FILES|CLONE_SIGHAND|CLONE_THREAD|CLONE_...
// local
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir_p5() {
  return al_list(
    al_list(al_sym("movz"), int64_t{0}, int64_t{3840}, int64_t{0}),
    al_list(al_sym("movk"), int64_t{0}, int64_t{5}, int64_t{1}),
    al_list(al_sym("mov-rr"), int64_t{1}, int64_t{9}),
    al_list(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{3}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{4}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{220}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_clone_child"),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), ".La_clone_child"),
    al_list(al_sym("ldr-x"), int64_t{9}, int64_t{31}, int64_t{0}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{8}),
    al_list(al_sym("ldr-x"), int64_t{28}, int64_t{31}, int64_t{16}),
    al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}),
    al_list(al_sym("msr-tpidr"), int64_t{28}),
    al_list(al_sym("str-x"), int64_t{28}, int64_t{28}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{29}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0}),
    al_list(al_sym("ldr-x"), int64_t{27}, int64_t{28}, int64_t{16}),
    al_list(al_sym("ldr-x"), int64_t{26}, int64_t{28}, int64_t{24}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}),
    al_list(al_sym("bcond"), "ne", ".La_clone_sg_ok"),
    al_list(al_sym("sub-i12"), int64_t{16}, int64_t{31}, int64_t{64}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("lbl"), ".La_clone_sg_ok"),
    al_list(al_sym("blr"), int64_t{9}),
    al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{93}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0})
  );
}

/// Emit AArch64 error-boundary and non-local return trampolines: `rt_b_xa_try`, `rt_try_catch`,
/// `rt_bad_ret`, and `rt_unwind_return` (saving/restoring callee regs, catch barrier, and arena depth).
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir() {
  return xa_be_a64_tramp_try_ir_opts(nullptr);
}

/// Emit the AArch64 try trampolines. ffi-p (relocatable objects with C FFI or --lib) also saves TC[70064]
/// (ffi-cleanup-top) at try entry in the free frame slot [x29-248] and, when the try catches a trap, unwinds the
/// c-str buffers marshaled inside the thunk back to that saved top (static builds keep the plain trampoline).
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_opts(auto ffi_p) {
  return xa_append_fast(
    xa_be_a64_tramp_try_ir_a(),
    xa_append_fast(
      [&]() -> AlVal {
        if (al_truthy(ffi_p)) {
          return al_list(
            al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{17}),
            al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{432}),
            al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-248})
          );
        } else {
          return nullptr;
        }
      }(),
      xa_append_fast(
        xa_be_a64_tramp_try_ir_b(),
        xa_append_fast(
          al_if(al_truthy(ffi_p), [&]() { return xa_be_a64_tramp_try_ffi_unwind(); }, [&]() { return nullptr; }),
          xa_be_a64_tramp_try_ir_c()
        )
      )
    )
  );
}

/// On a caught trap, unwind the c-str cleanup list (TC[70064]) back to the top saved at try entry.
[[nodiscard]] AlVal xa_be_a64_tramp_try_ffi_unwind() {
  return al_list(
    al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{17}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{432}),
    al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-248}),
    al_list(al_sym("cmp-r"), int64_t{16}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_try_noffi"),
    al_list(al_sym("bl"), "rt_ffi_cleanup_unwind"),
    al_list(al_sym("lbl"), ".La_try_noffi")
  );
}

/// Try trampoline segment A: rt_b_xa_try entry, frame setup, and the callee-saved register and TC state saves.
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_a() {
  return al_list(
    al_list(al_sym("lbl"), "rt_b_xa_try"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{320}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_try_mok"),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{3}),
    al_list(al_sym("bcond"), "ne", ".La_try_nested_err"),
    al_list(al_sym("lbl"), ".La_try_mok"),
    al_list(al_sym("and-bm"), int64_t{16}, int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{4}),
    al_list(al_sym("bcond"), "ne", ".La_try_notfn"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{320}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{6}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("stur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("stur-x"), int64_t{20}, int64_t{29}, int64_t{-24}),
    al_list(al_sym("stur-x"), int64_t{21}, int64_t{29}, int64_t{-32}),
    al_list(al_sym("stur-x"), int64_t{22}, int64_t{29}, int64_t{-40}),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-48}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-56}),
    al_list(al_sym("stur-x"), int64_t{23}, int64_t{29}, int64_t{-64}),
    al_list(al_sym("stur-x"), int64_t{24}, int64_t{29}, int64_t{-72}),
    al_list(al_sym("stur-x"), int64_t{25}, int64_t{29}, int64_t{-80}),
    al_list(al_sym("stur-d"), int64_t{8}, int64_t{29}, int64_t{-88}),
    al_list(al_sym("stur-d"), int64_t{9}, int64_t{29}, int64_t{-96}),
    al_list(al_sym("stur-d"), int64_t{10}, int64_t{29}, int64_t{-104}),
    al_list(al_sym("stur-d"), int64_t{11}, int64_t{29}, int64_t{-112}),
    al_list(al_sym("stur-d"), int64_t{12}, int64_t{29}, int64_t{-120}),
    al_list(al_sym("stur-d"), int64_t{13}, int64_t{29}, int64_t{-128}),
    al_list(al_sym("stur-d"), int64_t{14}, int64_t{29}, int64_t{-136}),
    al_list(al_sym("stur-d"), int64_t{15}, int64_t{29}, int64_t{-144}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{320}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-152}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{344}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-160}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{352}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-168}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{360}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-176}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{376}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-184}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{384}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-192}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{392}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-200}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{208}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-208}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-216}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-224}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{496}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-240}),
    al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{15}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{17}, int64_t{4056}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-232})
  );
}

/// Try trampoline segment B: catch barrier and handler install, thunk call, normal-return restore, and the
/// rt_try_catch TC restore.
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_b() {
  return xa_append_fast(xa_be_a64_tramp_try_ir_b_p1(), xa_be_a64_tramp_try_ir_b_p2());
}

/// Part 1 of 2 of the `xa-be-a64-tramp-try-ir-b` instruction list (concatenated in order), continuing into: Install catch barrier record on [x28+208] BEFORE publishing new unwin...
// local
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_b_p1() {
  return al_list(
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{17}, int64_t{1960}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{0}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{17}, int64_t{4088}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{8}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{17}, int64_t{1968}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{24}),
    al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{17}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{17}, int64_t{64}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{16}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{17}, int64_t{24}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{32}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{17}, int64_t{32}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{40}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{17}, int64_t{40}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{48}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{17}, int64_t{48}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{56}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{17}, int64_t{56}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{64}),
    al_list(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
    al_list(al_sym("cmp-i"), int64_t{9}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_try_cb_zero"),
    al_list(al_sym("add-i"), int64_t{10}, int64_t{9}, int64_t{32}),
    al_list(al_sym("add-i12"), int64_t{11}, int64_t{28}, int64_t{15}),
    al_list(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{1952}),
    al_list(al_sym("cmp-r"), int64_t{10}, int64_t{11}),
    al_list(al_sym("bcond"), "ne", ".La_try_cb_nj"),
    al_list(al_sym("add-i12"), int64_t{10}, int64_t{28}, int64_t{16}),
    al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{1088}),
    al_list(al_sym("b"), ".La_try_cb_push"),
    al_list(al_sym("lbl"), ".La_try_cb_nj"),
    al_list(al_sym("add-i12"), int64_t{11}, int64_t{28}, int64_t{17}),
    al_list(al_sym("cmp-r"), int64_t{10}, int64_t{11}),
    al_list(al_sym("bcond"), "cs", "rt_err_catch_depth"),
    al_list(al_sym("b"), ".La_try_cb_push"),
    al_list(al_sym("lbl"), ".La_try_cb_zero"),
    al_list(al_sym("add-i12"), int64_t{10}, int64_t{28}, int64_t{2}),
    al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{512}),
    al_list(al_sym("lbl"), ".La_try_cb_push"),
    al_list(al_sym("str-x"), int64_t{9}, int64_t{10}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{29}, int64_t{10}, int64_t{8}),
    al_list(al_sym("mov-rr"), int64_t{16}, int64_t{31}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{10}, int64_t{16}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_bad_ret"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{10}, int64_t{24}),
    al_list(al_sym("str-x"), int64_t{10}, int64_t{28}, int64_t{208}),
    al_list(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{344}),
    al_list(al_sym("mov-rr"), int64_t{16}, int64_t{31}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{352}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_try_catch"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{360}),
    al_list(al_sym("str-x"), int64_t{23}, int64_t{28}, int64_t{376}),
    al_list(al_sym("str-x"), int64_t{24}, int64_t{28}, int64_t{384}),
    al_list(al_sym("str-x"), int64_t{25}, int64_t{28}, int64_t{392}),
    al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{17}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{17}, int64_t{24}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{17}, int64_t{32}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{17}, int64_t{40}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{17}, int64_t{48}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{17}, int64_t{56}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{17}, int64_t{64}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{400}),
    al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{15}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{1968}),
    al_list(al_sym("sub-i12"), int64_t{16}, int64_t{31}, int64_t{256}),
    al_list(al_sym("mov-rr"), int64_t{17}, int64_t{31}),
    al_list(al_sym("cmp-r"), int64_t{16}, int64_t{17}),
    al_list(al_sym("bcond"), "cc", ".La_try_nw"),
    al_list(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_try_nw"),
    al_list(al_sym("ldr-x"), int64_t{17}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_try_fok"),
    al_list(al_sym("cmp-r"), int64_t{16}, int64_t{17}),
    al_list(al_sym("bcond"), "cs", ".La_try_fok"),
    al_list(al_sym("mov-rr"), int64_t{16}, int64_t{17}),
    al_list(al_sym("lbl"), ".La_try_fok"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{320}),
    al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-48}),
    al_list(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{2}, int64_t{31}),
    al_list(al_sym("bl"), "rt_call_clo")
  );
}

/// Part 2 of 2 of the `xa-be-a64-tramp-try-ir-b` instruction list (concatenated in order), starting at: Normal return.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_b_p2() {
  return al_list(
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-48}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-152}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{320}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-160}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{344}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-168}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{352}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-176}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{360}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-184}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{376}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-192}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{384}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-200}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{392}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-208}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-216}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-224}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-240}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{496}),
    al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{15}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{1960}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{8}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{4088}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{24}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{1968}),
    al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{17}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{16}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{64}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{32}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{24}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{40}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{32}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{48}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{40}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{56}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{48}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{64}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{56}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{200}),
    al_list(al_sym("adr-lbl"), int64_t{0}, "a64_str_ok_raw"),
    al_list(al_sym("movz"), int64_t{1}, int64_t{2}, int64_t{0}),
    al_list(al_sym("bl"), "rt_intern_buf"),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-56}),
    al_list(al_sym("b"), ".La_try_mkvec"),
    al_list(al_sym("lbl"), "rt_try_catch"),
    al_list(al_sym("ldr-x"), int64_t{29}, int64_t{28}, int64_t{344}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{352}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
    al_list(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("ldur-x"), int64_t{20}, int64_t{29}, int64_t{-24}),
    al_list(al_sym("ldur-x"), int64_t{21}, int64_t{29}, int64_t{-32}),
    al_list(al_sym("ldur-x"), int64_t{22}, int64_t{29}, int64_t{-40}),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-48}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-152}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{320}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-160}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{344}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-168}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{352}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-176}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{360}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-184}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{376}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-192}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{384}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-200}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{392}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-208}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-216}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-224}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-240}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{496}),
    al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{15}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{1960}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{8}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{4088}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{24}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{1968}),
    al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{17}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{16}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{64}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{32}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{24}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{40}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{32}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{48}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{40}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{56}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{48}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{64}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{56}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{200})
  );
}

/// Try trampoline segment C: arena unwind, result vector build, epilogue, rt_bad_ret, and rt_unwind_return.
[[nodiscard]] AlVal xa_be_a64_tramp_try_ir_c() {
  return al_list(
    al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{15}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{4056}),
    al_list(al_sym("ldur-x"), int64_t{17}, int64_t{29}, int64_t{-232}),
    al_list(al_sym("cmp-r"), int64_t{16}, int64_t{17}),
    al_list(al_sym("bcond"), "ls", ".La_try_noar"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{29}),
    al_list(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("bl"), "rt_arena_unwind_to"),
    al_list(al_sym("lbl"), ".La_try_noar"),
    al_list(al_sym("adr-lbl"), int64_t{0}, "a64_str_err_raw"),
    al_list(al_sym("movz"), int64_t{1}, int64_t{3}, int64_t{0}),
    al_list(al_sym("bl"), "rt_intern_buf"),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-56}),
    al_list(al_sym("lbl"), ".La_try_mkvec"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("sub-i"), int64_t{1}, int64_t{29}, int64_t{56}),
    al_list(al_sym("bl"), "rt_b_vec"),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("ldp-off"), int64_t{22}, int64_t{21}, int64_t{29}, int64_t{-5}),
    al_list(al_sym("ldur-x"), int64_t{23}, int64_t{29}, int64_t{-64}),
    al_list(al_sym("ldp-off"), int64_t{25}, int64_t{24}, int64_t{29}, int64_t{-10}),
    al_list(al_sym("ldp-d-off"), int64_t{9}, int64_t{8}, int64_t{29}, int64_t{-12}),
    al_list(al_sym("ldp-d-off"), int64_t{11}, int64_t{10}, int64_t{29}, int64_t{-14}),
    al_list(al_sym("ldp-d-off"), int64_t{13}, int64_t{12}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("ldp-d-off"), int64_t{15}, int64_t{14}, int64_t{29}, int64_t{-18}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), ".La_try_notfn"),
    al_list(al_sym("adr-lbl"), int64_t{0}, "a64_d_msg_bad_try"),
    al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("b"), "rt_fatal_str"),
    al_list(al_sym("lbl"), ".La_try_nested_err"),
    al_list(al_sym("adr-lbl"), int64_t{0}, "a64_d_msg_sb_try"),
    al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("b"), "rt_fatal_str"),
    al_list(al_sym("lbl"), "rt_bad_ret"),
    al_list(al_sym("adr-lbl"), int64_t{0}, "a64_d_msg_bad_ret"),
    al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("b"), "rt_fatal_str"),
    al_list(al_sym("lbl"), "rt_unwind_return"),
    al_list(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
    al_list(al_sym("cmp-i"), int64_t{9}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", "rt_bad_ret"),
    al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{15}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{4056}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_ur_noarena"),
    al_list(al_sym("stp-pre"), int64_t{0}, int64_t{9}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{9}, int64_t{8}),
    al_list(al_sym("mov-rr"), int64_t{1}, int64_t{9}),
    al_list(al_sym("bl"), "rt_arena_unwind_to"),
    al_list(al_sym("ldp-post"), int64_t{0}, int64_t{9}, int64_t{31}, int64_t{2}),
    al_list(al_sym("lbl"), ".La_ur_noarena"),
    al_list(al_sym("ldr-x"), int64_t{10}, int64_t{9}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{10}, int64_t{28}, int64_t{208}),
    al_list(al_sym("ldr-x"), int64_t{29}, int64_t{9}, int64_t{8}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{16}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
    al_list(al_sym("br"), int64_t{16})
  );
}

/// Compact non-JIT AArch64 `rt_sb_longjmp` + raw-mode `rt_jit_invoke_tramp` (omits 1.6 KB sandbox JIT handler).
[[nodiscard]] AlVal xa_be_a64_tramp_sb_raw_ir(auto sblj_p, auto shani_p, auto crc32c_p, auto cpu_det_p) {
  return xa_append_fast(
    [&]() -> AlVal {
      if (al_truthy(sblj_p)) {
        return al_list(
          al_list(al_sym("lbl"), "rt_jit_invoke_tramp"),
          al_list(al_sym("cbnz"), int64_t{3}, ".La_jit_raw_deny"),
          al_list(al_sym("mov-rr"), int64_t{10}, int64_t{0}),
          al_list(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}),
          al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{200}),
          al_list(al_sym("cmp-i"), int64_t{1}, int64_t{8}),
          al_list(al_sym("bcond"), "gt", "rt_err_arity"),
          al_list(al_sym("b"), ".La_cclo_regs"),
          al_list(al_sym("lbl"), ".La_jit_raw_deny"),
          al_list(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          al_list(al_sym("ret")),
          al_list(al_sym("lbl"), "rt_sb_longjmp"),
          al_list(al_sym("ldr-x"), int64_t{29}, int64_t{28}, int64_t{344}),
          al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{352}),
          al_list(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
          al_list(al_sym("ldr-x"), int64_t{23}, int64_t{28}, int64_t{376}),
          al_list(al_sym("ldr-x"), int64_t{24}, int64_t{28}, int64_t{384}),
          al_list(al_sym("ldr-x"), int64_t{25}, int64_t{28}, int64_t{392}),
          al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{360}),
          al_list(al_sym("br"), int64_t{16})
        );
      } else {
        return nullptr;
      }
    }(),
    xa_append_fast(
      al_if(al_truthy(shani_p), [&]() { return xa_be_a64_tramp_sha256_hw_ir(); }, [&]() { return nullptr; }),
      xa_append_fast(
        al_if(al_truthy(crc32c_p), [&]() { return xa_be_a64_tramp_crc32c_hw_ir(); }, [&]() { return nullptr; }),
        al_if(al_truthy(cpu_det_p), [&]() { return xa_be_a64_tramp_cpu_detect_ir(); }, [&]() { return nullptr; })
      )
    )
  );
}

/// Emit AArch64 JIT/sandbox invocation and unwind trampolines plus optional hardware SHA-256, CRC32C, and CPU detect.
[[nodiscard]] AlVal xa_be_a64_tramp_sb_ir_opts_cpu(auto shani_p, auto crc32c_p, auto cpu_det_p) {
  return xa_append_fast(
    xa_be_a64_tramp_sb_ir_p1(),
    xa_append_fast(
      xa_be_a64_tramp_sb_ir_p2(),
      xa_append_fast(
        xa_be_a64_tramp_sb_ir_p3(),
        xa_append_fast(
          xa_be_a64_tramp_sb_ir_p4(),
          xa_append_fast(
            al_if(al_truthy(shani_p), [&]() { return xa_be_a64_tramp_sha256_hw_ir(); }, [&]() { return nullptr; }),
            xa_append_fast(
              al_if(al_truthy(crc32c_p), [&]() { return xa_be_a64_tramp_crc32c_hw_ir(); }, [&]() { return nullptr; }),
              al_if(al_truthy(cpu_det_p), [&]() { return xa_be_a64_tramp_cpu_detect_ir(); }, [&]() { return nullptr; })
            )
          )
        )
      )
    )
  );
}

/// Emit AArch64 JIT/sandbox invocation and unwind trampolines plus optional hardware SHA-256 and CRC32C leaves.
[[nodiscard]] AlVal xa_be_a64_tramp_sb_ir_opts(auto shani_p, auto crc32c_p) {
  return xa_be_a64_tramp_sb_ir_opts_cpu(shani_p, crc32c_p, true);
}

/// Emit AArch64 JIT/sandbox invocation and unwind trampolines (`rt_jit_invoke_tramp`, `rt_sb_catch_a64`,
/// `rt_sb_longjmp`) plus hardware SHA-256, CRC32C, and CPU feature detection.
[[nodiscard]] AlVal xa_be_a64_tramp_sb_ir() {
  return xa_be_a64_tramp_sb_ir_opts(true, true);
}

/// Part 1 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: rt_jit_invoke_tramp(x0=entry, x1=argc, x2=argv_i, x3=sb_mode, x4=fuel...
// local
[[nodiscard]] AlVal xa_be_a64_tramp_sb_ir_p1() {
  return al_list(
    al_list(al_sym("lbl"), "rt_jit_invoke_tramp"),
    al_list(al_sym("cmp-i"), int64_t{3}, int64_t{0}),
    al_list(al_sym("bcond"), "ne", ".La_jit_sb"),
    al_list(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{13}, int64_t{1}),
    al_list(al_sym("mov-rr"), int64_t{12}, int64_t{2}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{8}),
    al_list(al_sym("bcond"), "le", ".La_jit0_regs"),
    al_list(al_sym("sub-i"), int64_t{14}, int64_t{13}, int64_t{8}),
    al_list(al_sym("cmp-i"), int64_t{14}, int64_t{1024}),
    al_list(al_sym("bcond"), "hi", "rt_err_arity"),
    al_list(al_sym("str-x"), int64_t{14}, int64_t{28}, int64_t{200}),
    al_list(al_sym("add-i"), int64_t{15}, int64_t{28}, int64_t{512}),
    al_list(al_sym("add-i"), int64_t{16}, int64_t{12}, int64_t{64}),
    al_list(al_sym("movz"), int64_t{17}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_jit0_xlp"),
    al_list(al_sym("cmp-r"), int64_t{17}, int64_t{14}),
    al_list(al_sym("bcond"), "cs", ".La_jit0_regs"),
    al_list(al_sym("add-r-lsl"), int64_t{0}, int64_t{16}, int64_t{17}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("add-r-lsl"), int64_t{0}, int64_t{15}, int64_t{17}, int64_t{3}),
    al_list(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{17}, int64_t{17}, int64_t{1}),
    al_list(al_sym("b"), ".La_jit0_xlp"),
    al_list(al_sym("lbl"), ".La_jit0_regs"),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{1}),
    al_list(al_sym("bcond"), "lt", ".La_jit0_go"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{12}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{2}),
    al_list(al_sym("bcond"), "lt", ".La_jit0_go"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{12}, int64_t{8}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{3}),
    al_list(al_sym("bcond"), "lt", ".La_jit0_go"),
    al_list(al_sym("ldr-x"), int64_t{2}, int64_t{12}, int64_t{16}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{4}),
    al_list(al_sym("bcond"), "lt", ".La_jit0_go"),
    al_list(al_sym("ldr-x"), int64_t{3}, int64_t{12}, int64_t{24}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{5}),
    al_list(al_sym("bcond"), "lt", ".La_jit0_go"),
    al_list(al_sym("ldr-x"), int64_t{4}, int64_t{12}, int64_t{32}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{6}),
    al_list(al_sym("bcond"), "lt", ".La_jit0_go"),
    al_list(al_sym("ldr-x"), int64_t{5}, int64_t{12}, int64_t{40}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{7}),
    al_list(al_sym("bcond"), "lt", ".La_jit0_go"),
    al_list(al_sym("ldr-x"), int64_t{6}, int64_t{12}, int64_t{48}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{8}),
    al_list(al_sym("bcond"), "lt", ".La_jit0_go"),
    al_list(al_sym("ldr-x"), int64_t{7}, int64_t{12}, int64_t{56}),
    al_list(al_sym("lbl"), ".La_jit0_go"),
    al_list(al_sym("br"), int64_t{9}),
    al_list(al_sym("lbl"), ".La_jit_sb"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{336}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{6}, int64_t{0}),
    al_list(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
    al_list(al_sym("stp-off"), int64_t{21}, int64_t{20}, int64_t{29}, int64_t{-4}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    al_list(al_sym("stp-off"), int64_t{16}, int64_t{22}, int64_t{29}, int64_t{-6}),
    al_list(al_sym("stp-off"), int64_t{23}, int64_t{16}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("stp-off"), int64_t{25}, int64_t{24}, int64_t{29}, int64_t{-10}),
    al_list(al_sym("stp-d-off"), int64_t{9}, int64_t{8}, int64_t{29}, int64_t{-12}),
    al_list(al_sym("stp-d-off"), int64_t{11}, int64_t{10}, int64_t{29}, int64_t{-14}),
    al_list(al_sym("stp-d-off"), int64_t{13}, int64_t{12}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("stp-d-off"), int64_t{15}, int64_t{14}, int64_t{29}, int64_t{-18}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{320}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-152}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{344}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-160}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{352}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-168}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{360}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-176}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{376}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-184}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{384}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-192}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{392}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-200}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{208}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-208}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-216}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{496}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-224}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-232}),
    al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{15}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{4056}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-240}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{368}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-248}),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{8}),
    al_list(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{16}),
    al_list(al_sym("str-x"), int64_t{3}, int64_t{31}, int64_t{24}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{408}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{32}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{416}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{40}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{424}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{48}),
    al_list(al_sym("str-x"), int64_t{4}, int64_t{31}, int64_t{56}),
    al_list(al_sym("str-x"), int64_t{5}, int64_t{31}, int64_t{64}),
    al_list(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{72})
  );
}

/// Part 2 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: Push catch barrier on [x28+208] (continues into overflow segment TC+6...
// local
[[nodiscard]] AlVal xa_be_a64_tramp_sb_ir_p2() {
  return al_list(
    al_list(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
    al_list(al_sym("cmp-i"), int64_t{9}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_jit_cb_zero"),
    al_list(al_sym("add-i"), int64_t{10}, int64_t{9}, int64_t{32}),
    al_list(al_sym("add-i12"), int64_t{11}, int64_t{28}, int64_t{15}),
    al_list(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{1952}),
    al_list(al_sym("cmp-r"), int64_t{10}, int64_t{11}),
    al_list(al_sym("bcond"), "ne", ".La_jit_cb_nj"),
    al_list(al_sym("add-i12"), int64_t{10}, int64_t{28}, int64_t{16}),
    al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{1088}),
    al_list(al_sym("b"), ".La_jit_cb_push"),
    al_list(al_sym("lbl"), ".La_jit_cb_nj"),
    al_list(al_sym("add-i12"), int64_t{11}, int64_t{28}, int64_t{17}),
    al_list(al_sym("cmp-r"), int64_t{10}, int64_t{11}),
    al_list(al_sym("bcond"), "cs", "rt_err_catch_depth"),
    al_list(al_sym("b"), ".La_jit_cb_push"),
    al_list(al_sym("lbl"), ".La_jit_cb_zero"),
    al_list(al_sym("add-i12"), int64_t{10}, int64_t{28}, int64_t{2}),
    al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{512}),
    al_list(al_sym("lbl"), ".La_jit_cb_push"),
    al_list(al_sym("str-x"), int64_t{9}, int64_t{10}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{29}, int64_t{10}, int64_t{8}),
    al_list(al_sym("mov-rr"), int64_t{16}, int64_t{31}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{10}, int64_t{16}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_bad_ret"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{10}, int64_t{24}),
    al_list(al_sym("str-x"), int64_t{10}, int64_t{28}, int64_t{208}),
    al_list(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{344}),
    al_list(al_sym("mov-rr"), int64_t{16}, int64_t{31}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{352}),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_sb_catch_a64"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{360}),
    al_list(al_sym("str-x"), int64_t{23}, int64_t{28}, int64_t{376}),
    al_list(al_sym("str-x"), int64_t{24}, int64_t{28}, int64_t{384}),
    al_list(al_sym("str-x"), int64_t{25}, int64_t{28}, int64_t{392}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{56}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{328}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{64}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{336}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{72}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{496}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{24}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{320}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{2}),
    al_list(al_sym("bcond"), "ne", ".La_jit_no_m2"),
    al_list(al_sym("str-x"), int64_t{27}, int64_t{28}, int64_t{408}),
    al_list(al_sym("str-x"), int64_t{26}, int64_t{28}, int64_t{368}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{416}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{424}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{64}),
    al_list(al_sym("add-r"), int64_t{17}, int64_t{27}, int64_t{16}),
    al_list(al_sym("cmp-r"), int64_t{17}, int64_t{27}),
    al_list(al_sym("bcond"), "cc", ".La_jit_no_m2"),
    al_list(al_sym("cmp-r"), int64_t{17}, int64_t{26}),
    al_list(al_sym("bcond"), "cs", ".La_jit_no_m2"),
    al_list(al_sym("mov-rr"), int64_t{26}, int64_t{17}),
    al_list(al_sym("lbl"), ".La_jit_no_m2"),
    al_list(al_sym("ldr-x"), int64_t{9}, int64_t{31}, int64_t{0}),
    al_list(al_sym("ldr-x"), int64_t{13}, int64_t{31}, int64_t{8}),
    al_list(al_sym("ldr-x"), int64_t{12}, int64_t{31}, int64_t{16}),
    al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{15}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{4032}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_jit_nosbstk"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("movz"), int64_t{17}, int64_t{65520}, int64_t{0}),
    al_list(al_sym("movk"), int64_t{17}, int64_t{253}, int64_t{1}),
    al_list(al_sym("add-r"), int64_t{16}, int64_t{16}, int64_t{17}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
    al_list(al_sym("b"), ".La_jit_stk_ok"),
    al_list(al_sym("lbl"), ".La_jit_nosbstk"),
    al_list(al_sym("mov-rr"), int64_t{16}, int64_t{31}),
    al_list(al_sym("sub-i12"), int64_t{16}, int64_t{16}, int64_t{256}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "hi", ".La_jit_nw"),
    al_list(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_jit_nw"),
    al_list(al_sym("ldr-x"), int64_t{17}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-i"), int64_t{17}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_jit_set_sg"),
    al_list(al_sym("cmp-r"), int64_t{16}, int64_t{17}),
    al_list(al_sym("bcond"), "ls", ".La_jit_stk_ok"),
    al_list(al_sym("lbl"), ".La_jit_set_sg"),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("lbl"), ".La_jit_stk_ok")
  );
}

/// Part 3 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: Unpack args from x12/x13 and invoke x9.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_sb_ir_p3() {
  return al_list(
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{8}),
    al_list(al_sym("bcond"), "le", ".La_jit_regs"),
    al_list(al_sym("sub-i"), int64_t{14}, int64_t{13}, int64_t{8}),
    al_list(al_sym("cmp-i"), int64_t{14}, int64_t{1024}),
    al_list(al_sym("bcond"), "hi", "rt_err_arity"),
    al_list(al_sym("str-x"), int64_t{14}, int64_t{28}, int64_t{200}),
    al_list(al_sym("add-i"), int64_t{15}, int64_t{28}, int64_t{512}),
    al_list(al_sym("add-i"), int64_t{16}, int64_t{12}, int64_t{64}),
    al_list(al_sym("movz"), int64_t{17}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_jit_xlp"),
    al_list(al_sym("cmp-r"), int64_t{17}, int64_t{14}),
    al_list(al_sym("bcond"), "cs", ".La_jit_regs"),
    al_list(al_sym("add-r-lsl"), int64_t{0}, int64_t{16}, int64_t{17}, int64_t{3}),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("add-r-lsl"), int64_t{0}, int64_t{15}, int64_t{17}, int64_t{3}),
    al_list(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{17}, int64_t{17}, int64_t{1}),
    al_list(al_sym("b"), ".La_jit_xlp"),
    al_list(al_sym("lbl"), ".La_jit_regs"),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{1}),
    al_list(al_sym("bcond"), "lt", ".La_jit_go"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{12}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{2}),
    al_list(al_sym("bcond"), "lt", ".La_jit_go"),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{12}, int64_t{8}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{3}),
    al_list(al_sym("bcond"), "lt", ".La_jit_go"),
    al_list(al_sym("ldr-x"), int64_t{2}, int64_t{12}, int64_t{16}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{4}),
    al_list(al_sym("bcond"), "lt", ".La_jit_go"),
    al_list(al_sym("ldr-x"), int64_t{3}, int64_t{12}, int64_t{24}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{5}),
    al_list(al_sym("bcond"), "lt", ".La_jit_go"),
    al_list(al_sym("ldr-x"), int64_t{4}, int64_t{12}, int64_t{32}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{6}),
    al_list(al_sym("bcond"), "lt", ".La_jit_go"),
    al_list(al_sym("ldr-x"), int64_t{5}, int64_t{12}, int64_t{40}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{7}),
    al_list(al_sym("bcond"), "lt", ".La_jit_go"),
    al_list(al_sym("ldr-x"), int64_t{6}, int64_t{12}, int64_t{48}),
    al_list(al_sym("cmp-i"), int64_t{13}, int64_t{8}),
    al_list(al_sym("bcond"), "lt", ".La_jit_go"),
    al_list(al_sym("ldr-x"), int64_t{7}, int64_t{12}, int64_t{56}),
    al_list(al_sym("lbl"), ".La_jit_go"),
    al_list(al_sym("blr"), int64_t{9}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{352}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-48}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{24}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{2}),
    al_list(al_sym("bcond"), "ne", ".La_jit_n2"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{368}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_jit_n2"),
    al_list(al_sym("mov-rr"), int64_t{26}, int64_t{16}),
    al_list(al_sym("lbl"), ".La_jit_n2"),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-152}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{320}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-160}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{344}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-168}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{352}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-176}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{360}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-184}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{376}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-192}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{384}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-200}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{392}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-208}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-216}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-224}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{496}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-232}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-248}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{368}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{200}),
    al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{15}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{4056}),
    al_list(al_sym("ldur-x"), int64_t{17}, int64_t{29}, int64_t{-240}),
    al_list(al_sym("cmp-r"), int64_t{16}, int64_t{17}),
    al_list(al_sym("bcond"), "ls", ".La_jit_noar1"),
    al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-240}),
    al_list(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("bl"), "rt_arena_unwind_to_depth"),
    al_list(al_sym("lbl"), ".La_jit_noar1"),
    al_list(al_sym("adr-lbl"), int64_t{0}, "a64_str_ok_raw"),
    al_list(al_sym("movz"), int64_t{1}, int64_t{2}, int64_t{0}),
    al_list(al_sym("bl"), "rt_intern_buf"),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-56}),
    al_list(al_sym("b"), ".La_jit_mkvec"),
    al_list(al_sym("lbl"), "rt_sb_catch_a64")
  );
}

/// Part 4 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: Reload GC-updated callee-saved roots from our counted frame BEFORE an...
// local
[[nodiscard]] AlVal xa_be_a64_tramp_sb_ir_p4() {
  return al_list(
    al_list(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("ldur-x"), int64_t{20}, int64_t{29}, int64_t{-24}),
    al_list(al_sym("ldur-x"), int64_t{21}, int64_t{29}, int64_t{-32}),
    al_list(al_sym("ldur-x"), int64_t{22}, int64_t{29}, int64_t{-40}),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-48}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{24}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{2}),
    al_list(al_sym("bcond"), "ne", ".La_jit_c2"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{368}),
    al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}),
    al_list(al_sym("bcond"), "eq", ".La_jit_c2"),
    al_list(al_sym("mov-rr"), int64_t{26}, int64_t{16}),
    al_list(al_sym("lbl"), ".La_jit_c2"),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-152}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{320}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-160}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{344}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-168}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{352}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-176}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{360}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-184}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{376}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-192}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{384}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-200}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{392}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-208}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-216}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-224}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{496}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-232}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-248}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{368}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{200}),
    al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{15}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{4056}),
    al_list(al_sym("ldur-x"), int64_t{17}, int64_t{29}, int64_t{-240}),
    al_list(al_sym("cmp-r"), int64_t{16}, int64_t{17}),
    al_list(al_sym("bcond"), "ls", ".La_jit_noar2"),
    al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-240}),
    al_list(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
    al_list(al_sym("bl"), "rt_arena_unwind_to_depth"),
    al_list(al_sym("lbl"), ".La_jit_noar2"),
    al_list(al_sym("adr-lbl"), int64_t{0}, "a64_str_err_raw"),
    al_list(al_sym("movz"), int64_t{1}, int64_t{3}, int64_t{0}),
    al_list(al_sym("bl"), "rt_intern_buf"),
    al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-56}),
    al_list(al_sym("lbl"), ".La_jit_mkvec"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("sub-i"), int64_t{1}, int64_t{29}, int64_t{56}),
    al_list(al_sym("bl"), "rt_b_vec"),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("ldp-off"), int64_t{22}, int64_t{21}, int64_t{29}, int64_t{-5}),
    al_list(al_sym("ldur-x"), int64_t{23}, int64_t{29}, int64_t{-64}),
    al_list(al_sym("ldp-off"), int64_t{25}, int64_t{24}, int64_t{29}, int64_t{-10}),
    al_list(al_sym("ldp-d-off"), int64_t{9}, int64_t{8}, int64_t{29}, int64_t{-12}),
    al_list(al_sym("ldp-d-off"), int64_t{11}, int64_t{10}, int64_t{29}, int64_t{-14}),
    al_list(al_sym("ldp-d-off"), int64_t{13}, int64_t{12}, int64_t{29}, int64_t{-16}),
    al_list(al_sym("ldp-d-off"), int64_t{15}, int64_t{14}, int64_t{29}, int64_t{-18}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_sb_longjmp"),
    al_list(al_sym("ldr-x"), int64_t{29}, int64_t{28}, int64_t{344}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{352}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
    al_list(al_sym("ldr-x"), int64_t{23}, int64_t{28}, int64_t{376}),
    al_list(al_sym("ldr-x"), int64_t{24}, int64_t{28}, int64_t{384}),
    al_list(al_sym("ldr-x"), int64_t{25}, int64_t{28}, int64_t{392}),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{360}),
    al_list(al_sym("br"), int64_t{16})
  );
}

/// Emit the 16 unrolled 4-round groups (64 rounds) of ARMv8 hardware SHA-256 compression.
// local
[[nodiscard]] AlVal xa_be_a64_sha256_rounds_ir(auto g, auto acc) {
  if (g >= int64_t{16}) {
    return al_reverse(acc);
  } else {
    const auto vm = al_fx_add(int64_t{4}, (g & int64_t{3}));
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-q"), int64_t{18}, int64_t{3}, al_fx_mul(g, int64_t{16})), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-add"), al_sym("s4"), int64_t{16}, vm, int64_t{18}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("v-mov"), int64_t{17}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-sha256h"), int64_t{0}, int64_t{1}, int64_t{16}), _x_th_4);
      return al_cons(al_list(al_sym("v-sha256h2"), int64_t{1}, int64_t{17}, int64_t{16}), _x_th_5);
    }();
    const auto a2 = [&]() -> AlVal {
      if (g < int64_t{12}) {
        const auto vm1 = al_fx_add(int64_t{4}, (al_fx_add(g, int64_t{1}) & int64_t{3}));
        const auto vm2 = al_fx_add(int64_t{4}, (al_fx_add(g, int64_t{2}) & int64_t{3}));
        const auto vm3 = al_fx_add(int64_t{4}, (al_fx_add(g, int64_t{3}) & int64_t{3}));
        return al_cons(al_list(al_sym("v-sha256su1"), vm, vm2, vm3), al_cons(al_list(al_sym("v-sha256su0"), vm, vm1), a1));
      } else {
        return a1;
      }
    }();
    return xa_be_a64_sha256_rounds_ir(al_fx_add(g, int64_t{1}), a2);
  }
}

/// Emit the frameless ARMv8 hardware SHA-256 multi-block compressor `rt_sha256_blocks_shani(x0=st, x1=blk, x2=nblocks)`;
/// the state, message and scratch vector registers are zeroed before return.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_sha256_hw_ir() {
  return xa_append_fast(
    al_list(
      al_list(al_sym("lbl"), "rt_sha256_blocks_shani"),
      al_list(al_sym("cmp-i"), int64_t{2}, int64_t{0}),
      al_list(al_sym("bcond"), "le", ".La_sha256_done"),
      al_list(al_sym("adr-lbl"), int64_t{3}, "a64_sha256_k64"),
      al_list(al_sym("ldr-q"), int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(al_sym("ldr-q"), int64_t{1}, int64_t{0}, int64_t{16}),
      al_list(al_sym("lbl"), ".La_sha256_blk"),
      al_list(al_sym("v-mov"), int64_t{2}, int64_t{0}),
      al_list(al_sym("v-mov"), int64_t{3}, int64_t{1}),
      al_list(al_sym("ldr-q"), int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(al_sym("v-rev32"), int64_t{4}, int64_t{4}),
      al_list(al_sym("ldr-q"), int64_t{5}, int64_t{1}, int64_t{16}),
      al_list(al_sym("v-rev32"), int64_t{5}, int64_t{5}),
      al_list(al_sym("ldr-q"), int64_t{6}, int64_t{1}, int64_t{32}),
      al_list(al_sym("v-rev32"), int64_t{6}, int64_t{6}),
      al_list(al_sym("ldr-q"), int64_t{7}, int64_t{1}, int64_t{48}),
      al_list(al_sym("v-rev32"), int64_t{7}, int64_t{7}),
      al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{64})
    ),
    xa_append_fast(
      xa_be_a64_sha256_rounds_ir(int64_t{0}, nullptr),
      al_list(
        al_list(al_sym("v-add"), al_sym("s4"), int64_t{0}, int64_t{0}, int64_t{2}),
        al_list(al_sym("v-add"), al_sym("s4"), int64_t{1}, int64_t{1}, int64_t{3}),
        al_list(al_sym("subs-i"), int64_t{2}, int64_t{2}, int64_t{1}),
        al_list(al_sym("bcond"), "ne", ".La_sha256_blk"),
        al_list(al_sym("str-q"), int64_t{0}, int64_t{0}, int64_t{0}),
        al_list(al_sym("str-q"), int64_t{1}, int64_t{0}, int64_t{16}),
        al_list(al_sym("v-movi0"), int64_t{0}),
        al_list(al_sym("v-movi0"), int64_t{1}),
        al_list(al_sym("v-movi0"), int64_t{2}),
        al_list(al_sym("v-movi0"), int64_t{3}),
        al_list(al_sym("v-movi0"), int64_t{4}),
        al_list(al_sym("v-movi0"), int64_t{5}),
        al_list(al_sym("v-movi0"), int64_t{6}),
        al_list(al_sym("v-movi0"), int64_t{7}),
        al_list(al_sym("v-movi0"), int64_t{16}),
        al_list(al_sym("v-movi0"), int64_t{17}),
        al_list(al_sym("v-movi0"), int64_t{18}),
        al_list(al_sym("lbl"), ".La_sha256_done"),
        al_list(al_sym("ret"))
      )
    )
  );
}

/// Emit the frameless ARMv8.0 optional / ARMv8.1 mandatory CRC32C leaf `rt_crc32c_hw(x0=seed_u32, x1=ptr, x2=len) -> x0=crc_u32`.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_crc32c_hw_ir() {
  return al_list(
    al_list(al_sym("lbl"), "rt_crc32c_hw"),
    al_list(al_sym("tbnz"), int64_t{2}, int64_t{63}, ".La_crc32c_probe"),
    al_list(al_sym("mvn-r"), int64_t{0}, int64_t{0}),
    al_list(al_sym("cmp-i"), int64_t{2}, int64_t{8}),
    al_list(al_sym("bcond"), "lo", ".La_crc32c_t4"),
    al_list(al_sym("lbl"), ".La_crc32c_q"),
    al_list(al_sym("ldr-x"), int64_t{3}, int64_t{1}, int64_t{0}),
    al_list(al_sym("crc32cx"), int64_t{0}, int64_t{0}, int64_t{3}),
    al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{8}),
    al_list(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{8}),
    al_list(al_sym("cmp-i"), int64_t{2}, int64_t{8}),
    al_list(al_sym("bcond"), "hs", ".La_crc32c_q"),
    al_list(al_sym("lbl"), ".La_crc32c_t4"),
    al_list(al_sym("tbz"), int64_t{2}, int64_t{2}, ".La_crc32c_t2"),
    al_list(al_sym("ldr-w"), int64_t{3}, int64_t{1}, int64_t{0}),
    al_list(al_sym("crc32cw"), int64_t{0}, int64_t{0}, int64_t{3}),
    al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}),
    al_list(al_sym("lbl"), ".La_crc32c_t2"),
    al_list(al_sym("tbz"), int64_t{2}, int64_t{1}, ".La_crc32c_t1"),
    al_list(al_sym("ldr-h"), int64_t{3}, int64_t{1}, int64_t{0}),
    al_list(al_sym("crc32ch"), int64_t{0}, int64_t{0}, int64_t{3}),
    al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{2}),
    al_list(al_sym("lbl"), ".La_crc32c_t1"),
    al_list(al_sym("tbz"), int64_t{2}, int64_t{0}, ".La_crc32c_done"),
    al_list(al_sym("ldr-b"), int64_t{3}, int64_t{1}, int64_t{0}),
    al_list(al_sym("crc32cb"), int64_t{0}, int64_t{0}, int64_t{3}),
    al_list(al_sym("lbl"), ".La_crc32c_done"),
    al_list(al_sym("mvn-r"), int64_t{0}, int64_t{0}),
    al_list(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{31}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), ".La_crc32c_probe"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_has_sse42"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cbnz"), int64_t{0}, ".La_crc32c_pret"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_crc32c_pret"),
    al_list(al_sym("ret"))
  );
}

/// Emit `a64_env_prefix_val(x0=entry, x1=prefix) -> x0` (0 for '0', 1 for '1', -1 otherwise) and
/// `a64_detect_cpu_features(x0=envp)` for Linux/Android executables: probes `AT_HWCAP` CRC32/SHA2 bits and
/// honors `ALIEN_A64_CRC32=0/1`, `ALIEN_A64_SHA2=0/1` (gated by `AT_HWCAP`), and `ALIEN_NO_SHA_NI=1` (always wins).
// local
[[nodiscard]] AlVal xa_be_a64_tramp_cpu_detect_ir() {
  return al_list(
    al_list(al_sym("lbl"), "a64_env_prefix_val"),
    al_list(al_sym("lbl"), ".La_epv_lp"),
    al_list(al_sym("ldr-b"), int64_t{2}, int64_t{1}, int64_t{0}),
    al_list(al_sym("cbz"), int64_t{2}, ".La_epv_val"),
    al_list(al_sym("ldr-b"), int64_t{3}, int64_t{0}, int64_t{0}),
    al_list(al_sym("cmp-r"), int64_t{3}, int64_t{2}),
    al_list(al_sym("bcond"), "ne", ".La_epv_no"),
    al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}),
    al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}),
    al_list(al_sym("b"), ".La_epv_lp"),
    al_list(al_sym("lbl"), ".La_epv_val"),
    al_list(al_sym("ldr-b"), int64_t{2}, int64_t{0}, int64_t{0}),
    al_list(al_sym("cbz"), int64_t{2}, ".La_epv_no"),
    al_list(al_sym("ldr-b"), int64_t{3}, int64_t{0}, int64_t{1}),
    al_list(al_sym("cbnz"), int64_t{3}, ".La_epv_no"),
    al_list(al_sym("cmp-i"), int64_t{2}, int64_t{48}),
    al_list(al_sym("bcond"), "eq", ".La_epv_z"),
    al_list(al_sym("cmp-i"), int64_t{2}, int64_t{49}),
    al_list(al_sym("bcond"), "eq", ".La_epv_o"),
    al_list(al_sym("lbl"), ".La_epv_no"),
    al_list(al_sym("movn"), int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), ".La_epv_z"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), ".La_epv_o"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "a64_detect_cpu_features"),
    al_list(al_sym("cbz"), int64_t{0}, ".La_cpu_ret_imm"),
    al_list(al_sym("mov-rr"), int64_t{4}, int64_t{0}),
    al_list(al_sym("movn"), int64_t{5}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movn"), int64_t{6}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{9}, int64_t{0}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{7}, int64_t{30}),
    al_list(al_sym("lbl"), ".La_cpu_env_lp"),
    al_list(al_sym("ldr-x"), int64_t{8}, int64_t{4}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{4}, int64_t{4}, int64_t{8}),
    al_list(al_sym("cbz"), int64_t{8}, ".La_cpu_auxv"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{8}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_env_crc32"),
    al_list(al_sym("bl"), "a64_env_prefix_val"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "lt", ".La_cpu_chk_sha"),
    al_list(al_sym("movz"), int64_t{5}, int64_t{1}, int64_t{0}),
    al_list(al_sym("cbnz"), int64_t{0}, ".La_cpu_env_lp"),
    al_list(al_sym("movz"), int64_t{5}, int64_t{2}, int64_t{0}),
    al_list(al_sym("b"), ".La_cpu_env_lp"),
    al_list(al_sym("lbl"), ".La_cpu_chk_sha"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{8}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_env_sha2"),
    al_list(al_sym("bl"), "a64_env_prefix_val"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("bcond"), "lt", ".La_cpu_chk_noshani"),
    al_list(al_sym("mov-rr"), int64_t{6}, int64_t{0}),
    al_list(al_sym("b"), ".La_cpu_env_lp"),
    al_list(al_sym("lbl"), ".La_cpu_chk_noshani"),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{8}),
    al_list(al_sym("adr-lbl"), int64_t{1}, "a64_env_noshani"),
    al_list(al_sym("bl"), "a64_env_prefix_val"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{1}),
    al_list(al_sym("bcond"), "ne", ".La_cpu_env_lp"),
    al_list(al_sym("movz"), int64_t{9}, int64_t{1}, int64_t{0}),
    al_list(al_sym("b"), ".La_cpu_env_lp"),
    al_list(al_sym("lbl"), ".La_cpu_auxv"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_cpu_aux_lp"),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{4}, int64_t{0}),
    al_list(al_sym("ldr-x"), int64_t{1}, int64_t{4}, int64_t{8}),
    al_list(al_sym("add-i"), int64_t{4}, int64_t{4}, int64_t{16}),
    al_list(al_sym("cbz"), int64_t{0}, ".La_cpu_apply"),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{16}),
    al_list(al_sym("bcond"), "ne", ".La_cpu_aux_lp"),
    al_list(al_sym("mov-rr"), int64_t{8}, int64_t{1}),
    al_list(al_sym("b"), ".La_cpu_aux_lp"),
    al_list(al_sym("lbl"), ".La_cpu_apply"),
    al_list(al_sym("cmp-i"), int64_t{5}, int64_t{2}),
    al_list(al_sym("bcond"), "eq", ".La_cpu_crc_st"),
    al_list(al_sym("movz"), int64_t{5}, int64_t{2}, int64_t{0}),
    al_list(al_sym("tbz"), int64_t{8}, int64_t{7}, ".La_cpu_crc_st"),
    al_list(al_sym("movz"), int64_t{5}, int64_t{1}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_cpu_crc_st"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_has_sse42"),
    al_list(al_sym("str-x"), int64_t{5}, int64_t{16}, int64_t{0}),
    al_list(al_sym("cbnz"), int64_t{9}, ".La_cpu_sha_off"),
    al_list(al_sym("cbz"), int64_t{6}, ".La_cpu_sha_st"),
    al_list(al_sym("tbz"), int64_t{8}, int64_t{6}, ".La_cpu_sha_off"),
    al_list(al_sym("movz"), int64_t{6}, int64_t{2}, int64_t{0}),
    al_list(al_sym("tbz"), int64_t{8}, int64_t{5}, ".La_cpu_sha_st"),
    al_list(al_sym("movz"), int64_t{6}, int64_t{1}, int64_t{0}),
    al_list(al_sym("b"), ".La_cpu_sha_st"),
    al_list(al_sym("lbl"), ".La_cpu_sha_off"),
    al_list(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}),
    al_list(al_sym("lbl"), ".La_cpu_sha_st"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "rt_has_sha_ni"),
    al_list(al_sym("str-x"), int64_t{6}, int64_t{16}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{30}, int64_t{7}),
    al_list(al_sym("lbl"), ".La_cpu_ret_imm"),
    al_list(al_sym("ret"))
  );
}

