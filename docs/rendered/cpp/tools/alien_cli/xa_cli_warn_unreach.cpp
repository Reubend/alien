// [Alien pure view (cpp) | 81 fns, 0 structs | 3 effectful]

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }

[[nodiscard]] std::pair<bool, int64_t> xac_wne_rows_exhaust_p(std::vector<std::vector<std::vector<AlVal>>> rows, std::vector<std::string> fts, AlMap adt_m, AlMap c2a, int64_t depth, int64_t fuel);

/// True when byte `c` is a Lisp delimiter matching `xa-std-is-delim` in `src/xa_stdlib.aln`.
// local
[[nodiscard]] bool xac_wu_delim_p(int64_t c) {
  return ((c == int64_t{9}) ||
    (c == int64_t{10}) ||
    (c == int64_t{13}) ||
    (c == int64_t{32}) ||
    (c == int64_t{34}) ||
    (c == int64_t{39}) ||
    (c == int64_t{40}) ||
    (c == int64_t{41}) ||
    (c == int64_t{44}) ||
    (c == int64_t{59}) ||
    (c == int64_t{96}));
}

/// Advance to the end of a bare atom starting at `i` in `s`, matching `xa-std-scan-atom`.
// local
[[nodiscard]] int64_t xac_wu_tok_end(std::string s, int64_t i, int64_t n) {
  if ((i < n) && (!(xac_wu_delim_p(al_at(s, i))))) {
    return xac_wu_tok_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Skip a double-quoted string literal starting right after `"`, returning `(vec next-i next-ln next-ls)` or nil on EOF.
// local
[[nodiscard]] AlVal xac_wu_skip_str(std::string s, int64_t i, int64_t n, int64_t ln, int64_t ls) {
  if (i >= n) {
    return nullptr;
  } else if (al_at(s, i) == int64_t{92}) {
    if (al_fx_add(i, int64_t{1}) >= n) {
      return nullptr;
    } else {
      const auto nc = al_at(s, al_fx_add(i, int64_t{1}));
      return xac_wu_skip_str(
        s,
        al_fx_add(i, int64_t{2}),
        n,
        al_if((nc == int64_t{10}), [&]() { return al_fx_add(ln, int64_t{1}); }, [&]() { return ln; }),
        al_if((nc == int64_t{10}), [&]() { return al_fx_add(i, int64_t{2}); }, [&]() { return ls; })
      );
    }
  } else if (al_at(s, i) == int64_t{34}) {
    return std::vector<AlVal>{al_fx_add(i, int64_t{1}), ln, ls};
  } else if (al_at(s, i) == int64_t{10}) {
    return xac_wu_skip_str(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(ln, int64_t{1}),
      al_fx_add(i, int64_t{1})
    );
  } else {
    return xac_wu_skip_str(s, al_fx_add(i, int64_t{1}), n, ln, ls);
  }
}

/// Decode a single backslash escape character inside a `|...|` bar-quoted symbol, matching `xa-std-unesc`.
// local
[[nodiscard]] std::string xac_wu_unesc(int64_t c) {
  if (c == int64_t{110}) {
    return "\n";
  } else if (c == int64_t{116}) {
    return "\t";
  } else if (c == int64_t{114}) {
    return "\r";
  } else if (c == int64_t{34}) {
    return "\"";
  } else if (c == int64_t{92}) {
    return "\\";
  } else {
    return al_bytes_byte(c);
  }
}

/// Scan a `|...|` bar-quoted symbol starting right after `|`, returning `(vec next-i next-ln next-ls text)` or nil on EOF.
// local
[[nodiscard]] AlVal xac_wu_read_bar(std::string s, int64_t i, int64_t n, int64_t ln, int64_t ls, XacStrlist acc) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{92}) {
      if (al_fx_add(i, int64_t{1}) >= n) {
        return nullptr;
      } else {
        const auto nc = al_at(s, al_fx_add(i, int64_t{1}));
        const auto nln = al_if((nc == int64_t{10}), [&]() { return al_fx_add(ln, int64_t{1}); }, [&]() { return ln; });
        const auto nls = al_if((nc == int64_t{10}), [&]() { return al_fx_add(i, int64_t{2}); }, [&]() { return ls; });
        return xac_wu_read_bar(
          s,
          al_fx_add(i, int64_t{2}),
          n,
          nln,
          nls,
          al_cons(xac_wu_unesc(nc), acc)
        );
      }
    } else if (c == int64_t{124}) {
      return std::vector<AlVal>{al_fx_add(i, int64_t{1}), ln, ls, al_bytes_concat(al_reverse(acc))};
    } else if (c == int64_t{10}) {
      return xac_wu_read_bar(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(ln, int64_t{1}),
        al_fx_add(i, int64_t{1}),
        al_cons("\n", acc)
      );
    } else {
      return xac_wu_read_bar(s, al_fx_add(i, int64_t{1}), n, ln, ls, al_cons(al_bytes_byte(c), acc));
    }
  }
}

/// Advance past contiguous ASCII decimal digits in `s` starting at `i`.
// local
[[nodiscard]] int64_t xac_wu_scan_digits(std::string s, int64_t i, int64_t n) {
  if ((i < n) && (al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    return xac_wu_scan_digits(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// True when bare token `tok` matches Alien's base-10 integer or f64 literal grammar (`xa-std-parse-atom`).
// local
[[nodiscard]] bool xac_wu_num_tok_p(std::string tok) {
  const auto n = al_len(tok);
  if (n == int64_t{0}) {
    return false;
  } else {
    const auto c0 = al_at_c<0>(tok);
    const auto signed_ = ((c0 == int64_t{45}) || (c0 == int64_t{43}));
    const auto i1 = (al_truthy(signed_) ? int64_t{1} : int64_t{0});
    const auto e1 = xac_wu_scan_digits(tok, i1, n);
    if (e1 == i1) {
      return false;
    } else if (e1 == n) {
      return (!(c0 == int64_t{43}));
    } else {
      const auto dot = ((e1 < n) && (al_at(tok, e1) == int64_t{46}));
      const auto e2 = al_if(al_truthy(dot), [&]() { return xac_wu_scan_digits(tok, al_fx_add(e1, int64_t{1}), n); }, [&]() { return e1; });
      if (al_truthy(dot) && (e2 == al_fx_add(e1, int64_t{1}))) {
        return false;
      } else {
        const auto e3 = [&]() -> AlVal {
          if ((e2 < n) && ((al_at(tok, e2) == int64_t{101}) || (al_at(tok, e2) == int64_t{69}))) {
            const auto j = [&]() -> AlVal {
              if ((al_fx_add(e2, int64_t{1}) < n) &&
                ((al_at(tok, al_fx_add(e2, int64_t{1})) == int64_t{45}) ||
                  (al_at(tok, al_fx_add(e2, int64_t{1})) == int64_t{43}))) {
                return al_fx_add(e2, int64_t{2});
              } else {
                return al_fx_add(e2, int64_t{1});
              }
            }();
            const auto k = xac_wu_scan_digits(tok, j, n);
            if (k == j) {
              return int64_t{-1};
            } else {
              return k;
            }
          } else {
            return e2;
          }
        }();
        return ((e3 == n) && (al_truthy(dot) || (e3 > e2)));
      }
    }
  }
}

/// Convert any stray `'dot` marker node back to an ordinary `'sym` `"."` node.
// local
[[nodiscard]] std::vector<AlVal> xac_wu_undot(std::vector<AlVal> nd) {
  if (al_eq(al_at_c<0>(nd), al_sym("dot"))) {
    return std::vector<AlVal>{
      al_sym("sym"),
      ".",
      al_at_c<2>(nd),
      al_at_c<3>(nd),
      al_at_c<4>(nd),
      al_at_c<5>(nd),
    };
  } else {
    return nd;
  }
}

/// Reverse accumulated frame elements while normalizing any stray `'dot` markers to `'sym` `"."`.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wu_fix_dots(std::vector<std::vector<AlVal>> rxs, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(rxs)) {
    return acc;
  } else {
    return xac_wu_fix_dots(al_tail(rxs), al_cons(xac_wu_undot(al_head(rxs)), acc));
  }
}

/// True when reversed frame elements `rxs` have a bare `'dot` marker in penultimate position.
// local
[[nodiscard]] bool xac_wu_dot_penult_p(std::vector<std::vector<AlVal>> rxs) {
  return (al_is_pair(rxs) &&
    al_is_pair(al_tail(rxs)) &&
    al_is_pair(al_tail(al_tail(rxs))) &&
    al_eq(al_at_c<0>(al_nth(int64_t{1}, rxs)), al_sym("dot")));
}

/// Attach finished spanned node `nd` onto pending prefix frames and the enclosing list/vector or top-level list.
// local
[[nodiscard]] std::pair<std::vector<std::vector<AlVal>>, std::vector<std::vector<AlVal>>> xac_wu_attach(std::vector<AlVal> nd, std::vector<std::vector<AlVal>> open, std::vector<std::vector<AlVal>> tops) {
  if (al_list_empty(open)) {
    return std::pair<std::vector<std::vector<AlVal>>, std::vector<std::vector<AlVal>>>{nullptr, al_cons(nd, tops)};
  } else if (al_eq(al_at_c<0>(al_head(open)), al_sym("pfx"))) {
    const auto pf = al_head(open);
    return xac_wu_attach(
      std::vector<AlVal>{
        al_at_c<1>(pf),
        nd,
        al_at_c<2>(pf),
        al_at_c<3>(pf),
        al_at_c<4>(pf),
        al_at_c<5>(nd),
      },
      al_tail(open),
      tops
    );
  } else {
    const auto fr = al_head(open);
    return std::pair<std::vector<std::vector<AlVal>>, std::vector<std::vector<AlVal>>>{al_cons(std::vector<AlVal>{
      al_at_c<0>(fr),
      al_cons(nd, al_at_c<1>(fr)),
      al_at_c<2>(fr),
      al_at_c<3>(fr),
      al_at_c<4>(fr),
    }, al_tail(open)), tops};
  }
}

/// Close the active `'list` or `'vec` frame on `)` at byte `i`, returning `(cons open tops)` or nil on syntax error.
// local
[[nodiscard]] AlVal xac_wu_close_paren(int64_t i, std::vector<std::vector<AlVal>> open, std::vector<std::vector<AlVal>> tops) {
  if (al_list_empty(open) || al_eq(al_at_c<0>(al_head(open)), al_sym("pfx"))) {
    return nullptr;
  } else {
    const auto fr = al_head(open);
    const auto fkind = al_at_c<0>(fr);
    const auto ritems = al_at_c<1>(fr);
    const auto ln = al_at_c<2>(fr);
    const auto col = al_at_c<3>(fr);
    const auto s0 = al_at_c<4>(fr);
    if (al_eq(fkind, al_sym("vec"))) {
      if (xac_wu_dot_penult_p(ritems)) {
        return nullptr;
      } else {
        return xac_wu_attach(
          std::vector<AlVal>{
            al_sym("vec"),
            xac_wu_fix_dots(ritems, {}),
            ln,
            col,
            s0,
            al_fx_add(i, int64_t{1}),
          },
          al_tail(open),
          tops
        );
      }
    } else if (xac_wu_dot_penult_p(ritems)) {
      const auto nd = std::vector<AlVal>{
        al_sym("dlist"),
        al_cons(xac_wu_fix_dots(al_tail(al_tail(ritems)), {}), xac_wu_undot(al_head(ritems))),
        ln,
        col,
        s0,
        al_fx_add(i, int64_t{1}),
      };
      return xac_wu_attach(nd, al_tail(open), tops);
    } else {
      return xac_wu_attach(
        std::vector<AlVal>{
          al_sym("list"),
          xac_wu_fix_dots(ritems, {}),
          ln,
          col,
          s0,
          al_fx_add(i, int64_t{1}),
        },
        al_tail(open),
        tops
      );
    }
  }
}

/// Explicit-stack spanned S-expression reader matching `xa-std-parse-lisp` (shebang, `#(...)`, `|...|`, dotted pairs).
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wu_parse_loop(std::string s, int64_t i, int64_t n, int64_t ln, int64_t ls, std::vector<std::vector<AlVal>> open, std::vector<std::vector<AlVal>> tops) {
  if (i >= n) {
    if (al_list_empty(open)) {
      return xac_wu_fix_dots(tops, {});
    } else {
      return {};
    }
  } else {
    const auto c = al_at(s, i);
    if ((i == int64_t{0}) &&
      (c == int64_t{35}) &&
      (int64_t{1} < n) &&
      (al_at_c<1>(s) == int64_t{33})) {
      const auto nl = al_string_find(s, "\n", int64_t{0});
      if (nl < int64_t{0}) {
        return {};
      } else {
        return xac_wu_parse_loop(
          s,
          al_fx_add(nl, int64_t{1}),
          n,
          int64_t{2},
          al_fx_add(nl, int64_t{1}),
          open,
          tops
        );
      }
    } else if (c == int64_t{10}) {
      return xac_wu_parse_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(ln, int64_t{1}),
        al_fx_add(i, int64_t{1}),
        open,
        tops
      );
    } else if ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xac_wu_parse_loop(s, al_fx_add(i, int64_t{1}), n, ln, ls, open, tops);
    } else if (c == int64_t{59}) {
      const auto nl = al_string_find(s, "\n", i);
      if (nl < int64_t{0}) {
        if (al_list_empty(open)) {
          return xac_wu_fix_dots(tops, {});
        } else {
          return {};
        }
      } else {
        return xac_wu_parse_loop(
          s,
          al_fx_add(nl, int64_t{1}),
          n,
          al_fx_add(ln, int64_t{1}),
          al_fx_add(nl, int64_t{1}),
          open,
          tops
        );
      }
    } else if (c == int64_t{40}) {
      return xac_wu_parse_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        ln,
        ls,
        al_cons(std::vector<AlVal>{
          al_sym("list"),
          nullptr,
          ln,
          al_fx_add(al_fx_sub(i, ls), int64_t{1}),
          i,
        }, open),
        tops
      );
    } else if ((c == int64_t{35}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{40})) {
      return xac_wu_parse_loop(
        s,
        al_fx_add(i, int64_t{2}),
        n,
        ln,
        ls,
        al_cons(std::vector<AlVal>{
          al_sym("vec"),
          nullptr,
          ln,
          al_fx_add(al_fx_sub(i, ls), int64_t{1}),
          i,
        }, open),
        tops
      );
    } else if (c == int64_t{41}) {
      const auto at_r = xac_wu_close_paren(i, open, tops);
      if (al_is_null(at_r)) {
        return {};
      } else {
        return xac_wu_parse_loop(s, al_fx_add(i, int64_t{1}), n, ln, ls, al_head(at_r), al_tail(at_r));
      }
    } else if (c == int64_t{39}) {
      return xac_wu_parse_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        ln,
        ls,
        al_cons(std::vector<AlVal>{
          al_sym("pfx"),
          al_sym("quote"),
          ln,
          al_fx_add(al_fx_sub(i, ls), int64_t{1}),
          i,
        }, open),
        tops
      );
    } else if (c == int64_t{96}) {
      return xac_wu_parse_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        ln,
        ls,
        al_cons(std::vector<AlVal>{
          al_sym("pfx"),
          al_sym("qq"),
          ln,
          al_fx_add(al_fx_sub(i, ls), int64_t{1}),
          i,
        }, open),
        tops
      );
    } else if (c == int64_t{44}) {
      const auto sp = ((al_fx_add(i, int64_t{1}) < n) && (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{64}));
      return xac_wu_parse_loop(
        s,
        al_fx_add(i, (al_truthy(sp) ? int64_t{2} : int64_t{1})),
        n,
        ln,
        ls,
        al_cons(std::vector<AlVal>{
          al_sym("pfx"),
          (al_truthy(sp) ? al_sym("unqs") : al_sym("unq")),
          ln,
          al_fx_add(al_fx_sub(i, ls), int64_t{1}),
          i,
        }, open),
        tops
      );
    } else if (c == int64_t{34}) {
      const auto r = xac_wu_skip_str(s, al_fx_add(i, int64_t{1}), n, ln, ls);
      if (al_is_null(r)) {
        return {};
      } else {
        const auto at_r = xac_wu_attach(
          std::vector<AlVal>{
            al_sym("str"),
            "",
            ln,
            al_fx_add(al_fx_sub(i, ls), int64_t{1}),
            i,
            al_at_c<0>(r),
          },
          open,
          tops
        );
        return xac_wu_parse_loop(
          s,
          al_at_c<0>(r),
          n,
          al_at_c<1>(r),
          al_at_c<2>(r),
          al_head(at_r),
          al_tail(at_r)
        );
      }
    } else if (c == int64_t{124}) {
      const auto r = xac_wu_read_bar(s, al_fx_add(i, int64_t{1}), n, ln, ls, nullptr);
      if (al_is_null(r)) {
        return {};
      } else {
        const auto at_r = xac_wu_attach(
          std::vector<AlVal>{
            al_sym("bsym"),
            al_at_c<3>(r),
            ln,
            al_fx_add(al_fx_sub(i, ls), int64_t{1}),
            i,
            al_at_c<0>(r),
          },
          open,
          tops
        );
        return xac_wu_parse_loop(
          s,
          al_at_c<0>(r),
          n,
          al_at_c<1>(r),
          al_at_c<2>(r),
          al_head(at_r),
          al_tail(at_r)
        );
      }
    } else {
      const auto e = xac_wu_tok_end(s, al_fx_add(i, int64_t{1}), n);
      const auto tok = al_sub(s, i, e);
      const auto pfx_p = (al_is_pair(open) && al_eq(al_at_c<0>(al_head(open)), al_sym("pfx")));
      const auto kind = [&]() -> AlVal {
        if ((!al_truthy(pfx_p)) && al_equal(tok, ".")) {
          return al_sym("dot");
        } else if (xac_wu_num_tok_p(tok)) {
          return al_sym("num");
        } else {
          return al_sym("sym");
        }
      }();
      const auto at_r = xac_wu_attach(
        std::vector<AlVal>{kind, tok, ln, al_fx_add(al_fx_sub(i, ls), int64_t{1}), i, e},
        open,
        tops
      );
      return xac_wu_parse_loop(s, e, n, ln, ls, al_head(at_r), al_tail(at_r));
    }
  }
}

/// Push paired `(cons span-elem real-elem)` entries for a proper list, returning updated worklist or nil on mismatch.
// local
[[nodiscard]] AlVal xac_wu_pair_list(std::vector<std::vector<AlVal>> ses, AlVal r, std::vector<AlVal> stk) {
  if (al_list_empty(ses)) {
    if (al_is_null(r)) {
      return al_cons(true, stk);
    } else {
      return nullptr;
    }
  } else if (!al_is_pair(r)) {
    return nullptr;
  } else {
    return xac_wu_pair_list(
      al_tail(ses),
      al_tail(r),
      al_cons(al_cons(al_head(ses), al_head(r)), stk)
    );
  }
}

/// Push paired `(cons span-elem real-elem)` entries for a dotted list, returning `(cons t stk)` or nil on mismatch.
// local
[[nodiscard]] AlVal xac_wu_pair_dlist(std::vector<std::vector<AlVal>> ses, std::vector<AlVal> tl, AlVal r, std::vector<AlVal> stk) {
  if (al_list_empty(ses)) {
    return al_cons(true, al_cons(al_cons(tl, r), stk));
  } else if (!al_is_pair(r)) {
    return nullptr;
  } else {
    return xac_wu_pair_dlist(
      al_tail(ses),
      tl,
      al_tail(r),
      al_cons(al_cons(al_head(ses), al_head(r)), stk)
    );
  }
}

/// Push paired `(cons span-elem real-elem)` entries for a vector literal, returning `(cons t stk)` or nil on mismatch.
// local
[[nodiscard]] AlVal xac_wu_pair_vec(std::vector<std::vector<AlVal>> ses, AlVal rv, int64_t idx, std::vector<AlVal> stk) {
  if (al_list_empty(ses)) {
    return al_cons(true, stk);
  } else {
    return xac_wu_pair_vec(
      al_tail(ses),
      rv,
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(al_head(ses), al_vec_ref(rv, idx)), stk)
    );
  }
}

/// Iterative fail-closed structural parity check verifying a spanned AST matches `xa-std-parse-lisp` output exactly.
// local
[[nodiscard]] bool xac_wu_parity_stk(std::vector<AlVal> stk) {
  if (al_list_empty(stk)) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto nd = al_head(it);
    const auto r = al_tail(it);
    const auto rest = al_tail(stk);
    const auto k = al_at_c<0>(nd);
    if (al_eq(k, al_sym("sym"))) {
      const auto low = al_string_downcase(al_at_c<1>(nd));
      if (al_equal(low, "nil")) {
        return (al_is_null(r) && xac_wu_parity_stk(rest));
      } else {
        return (al_is_sym(r) && (!al_is_null(r)) && al_equal(al_str(r), low) && xac_wu_parity_stk(rest));
      }
    } else if (al_eq(k, al_sym("bsym"))) {
      const auto low = al_string_downcase(al_at_c<1>(nd));
      return (al_is_sym(r) && (!al_is_null(r)) && al_equal(al_str(r), low) && xac_wu_parity_stk(rest));
    } else if (al_eq(k, al_sym("str"))) {
      return (al_is_str(r) && xac_wu_parity_stk(rest));
    } else if (al_eq(k, al_sym("num"))) {
      return ((al_is_int(r) || al_is_f64(r)) && xac_wu_parity_stk(rest));
    } else if (al_eq(k, al_sym("quote")) ||
      al_eq(k, al_sym("qq")) ||
      al_eq(k, al_sym("unq")) ||
      al_eq(k, al_sym("unqs"))) {
      const auto qsym = [&]() -> AlVal {
        if (al_eq(k, al_sym("quote"))) {
          return al_sym("quote");
        } else if (al_eq(k, al_sym("qq"))) {
          return al_sym("quasiquote");
        } else if (al_eq(k, al_sym("unq"))) {
          return al_sym("unquote");
        } else {
          return al_sym("unquote-splicing");
        }
      }();
      return (al_is_pair(r) &&
        al_eq(al_head(r), qsym) &&
        al_is_pair(al_tail(r)) &&
        al_is_null(al_tail(al_tail(r))) &&
        xac_wu_parity_stk(al_cons(al_cons(al_at_c<1>(nd), al_nth(int64_t{1}, r)), rest)));
    } else if (al_eq(k, al_sym("vec"))) {
      return (al_is_vec(r) &&
        (al_len(al_at_c<1>(nd)) == al_len(r)) &&
        al_truthy([&]() -> AlVal {
          const auto pr = xac_wu_pair_vec(al_at_c<1>(nd), r, int64_t{0}, rest);
          return ((!al_is_null(pr)) && xac_wu_parity_stk(al_tail(pr)));
        }()));
    } else if (al_eq(k, al_sym("list"))) {
      const auto pr = xac_wu_pair_list(al_at_c<1>(nd), r, rest);
      return ((!al_is_null(pr)) && xac_wu_parity_stk(al_tail(pr)));
    } else if (al_eq(k, al_sym("dlist"))) {
      const auto pr = xac_wu_pair_dlist(al_head(al_at_c<1>(nd)), al_tail(al_at_c<1>(nd)), r, rest);
      return ((!al_is_null(pr)) && xac_wu_parity_stk(al_tail(pr)));
    } else {
      return false;
    }
  }
}

/// Keep only top-level spanned forms whose structure agrees 100% with the corresponding `xa-std-parse-lisp` form.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wu_filter_parity(std::vector<std::vector<AlVal>> sfs, std::vector<AlVal> rfs, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(sfs) && al_list_empty(rfs)) {
    return al_reverse(acc);
  } else if (al_list_empty(sfs) || al_list_empty(rfs)) {
    return {};
  } else if (xac_wu_parity_stk(std::vector<AlVal>{al_cons(al_head(sfs), al_head(rfs))})) {
    return xac_wu_filter_parity(al_tail(sfs), al_tail(rfs), al_cons(al_head(sfs), acc));
  } else {
    return xac_wu_filter_parity(al_tail(sfs), al_tail(rfs), acc);
  }
}

/// Back up byte index `e` past any UTF-8 continuation bytes (`0x80..0xBF`) so truncation never splits a character.
// local
[[nodiscard]] int64_t xac_wu_trim_utf8(std::string src, int64_t s0, int64_t e) {
  if ((e > s0) && (al_at(src, e) >= int64_t{128}) && (al_at(src, e) < int64_t{192})) {
    return xac_wu_trim_utf8(src, s0, al_fx_sub(e, int64_t{1}));
  } else {
    return e;
  }
}

/// Extract a UTF-8-safe single-line source snippet (at most 64 bytes) for spanned node `nd`.
// local
[[nodiscard]] std::string xac_wu_snippet(std::string src, std::vector<AlVal> nd) {
  const auto s0 = al_at_c<4>(nd);
  const auto e0 = al_at_c<5>(nd);
  const auto nl = al_string_find(src, "\n", s0);
  const auto e1 = al_if(((nl >= int64_t{0}) && (nl < e0)), [&]() { return nl; }, [&]() { return e0; });
  const auto e2 = al_if(((e1 > s0) && (al_at(src, al_fx_sub(e1, int64_t{1})) == int64_t{13})), [&]() { return al_fx_sub(e1, int64_t{1}); }, [&]() { return e1; });
  const auto e3 = al_if((al_fx_sub(e2, s0) > int64_t{64}), [&]() { return xac_wu_trim_utf8(src, s0, al_fx_add(s0, int64_t{64})); }, [&]() { return e2; });
  if (e3 > s0) {
    return al_sub(src, s0, e3);
  } else {
    return "";
  }
}

/// Lowercased symbol name of spanned node `nd`, or "" if not a `'sym` or `'bsym` node.
// local
[[nodiscard]] std::string xac_wu_sym_low(std::vector<AlVal> nd) {
  if (al_eq(al_at_c<0>(nd), al_sym("sym")) || al_eq(al_at_c<0>(nd), al_sym("bsym"))) {
    return al_string_downcase(al_at_c<1>(nd));
  } else {
    return "";
  }
}

/// Lowercased head symbol of spanned `'list` node `nd`, or "".
// local
[[nodiscard]] std::string xac_wu_head(std::vector<AlVal> nd) {
  if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
    return xac_wu_sym_low(al_head(al_at_c<1>(nd)));
  } else {
    return "";
  }
}

/// Extract lowercased binder name from a spanned parameter or let-binding LHS node.
// local
[[nodiscard]] std::string xac_wu_binder_name(std::vector<AlVal> nd) {
  if (al_eq(al_at_c<0>(nd), al_sym("sym")) || al_eq(al_at_c<0>(nd), al_sym("bsym"))) {
    return al_string_downcase(al_at_c<1>(nd));
  } else if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
    return xac_wu_sym_low(al_head(al_at_c<1>(nd)));
  } else {
    return "";
  }
}

/// Bind all parameter names of a spanned parameter list node into `env`.
// local
[[nodiscard]] XacStrset xac_wu_bind_params(AlVal ps, XacStrset env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto nm = xac_wu_binder_name(al_head(ps));
    return xac_wu_bind_params(
      al_tail(ps),
      al_if((al_equal(nm, "") || al_equal(nm, "_")), [&]() { return env; }, [&]() { return al_put(env, nm, true); })
    );
  }
}

/// Skip optional `-> Type` and effect tag clauses at the start of a spanned body list.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wu_skip_ret_eff(std::vector<std::vector<AlVal>> body) {
  const auto b1 = [&]() -> AlVal {
    if (al_is_pair(body) &&
      al_equal(xac_wu_sym_low(al_head(body)), "->") &&
      al_is_pair(al_tail(body))) {
      return al_tail(al_tail(body));
    } else {
      return body;
    }
  }();
  const auto h = al_if(al_is_pair(b1), [&]() { return al_head(b1); }, [&]() { return nullptr; });
  const auto hs = al_if(al_truthy(h), [&]() { return xac_wu_sym_low(h); }, [&]() { return ""; });
  const auto hcs = al_if(al_truthy(h), [&]() { return xac_wu_head(h); }, [&]() { return ""; });
  if (al_is_pair(b1) &&
    al_is_pair(al_tail(b1)) &&
    (al_truthy(xac_starts_with_p(hs, "!")) || al_truthy(xac_starts_with_p(hcs, "!")))) {
    return al_tail(b1);
  } else {
    return b1;
  }
}

/// Insert variant constructor names from one `(data ...)` variant list into `acc`.
// local
[[nodiscard]] XacStrset xac_wu_add_data_variants(std::vector<std::vector<AlVal>> vs, XacStrset acc) {
  if (al_list_empty(vs)) {
    return acc;
  } else {
    const auto v = al_head(vs);
    const auto nm = [&]() -> AlVal {
      if (al_eq(al_at_c<0>(v), al_sym("sym")) || al_eq(al_at_c<0>(v), al_sym("bsym"))) {
        return al_string_downcase(al_at_c<1>(v));
      } else if (al_eq(al_at_c<0>(v), al_sym("list")) && al_is_pair(al_at_c<1>(v))) {
        return xac_wu_sym_low(al_head(al_at_c<1>(v)));
      } else {
        return "";
      }
    }();
    return xac_wu_add_data_variants(
      al_tail(vs),
      al_if(al_equal(nm, ""), [&]() { return acc; }, [&]() { return al_put(acc, nm, true); })
    );
  }
}

/// Insert symbol names from an `(import mod :only (...))` list into `acc`.
// local
[[nodiscard]] XacStrset xac_wu_add_only_syms(std::vector<std::vector<AlVal>> xs, XacStrset acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    const auto nm = xac_wu_sym_low(al_head(xs));
    return xac_wu_add_only_syms(
      al_tail(xs),
      al_if(al_equal(nm, ""), [&]() { return acc; }, [&]() { return al_put(acc, nm, true); })
    );
  }
}

/// Scan `(import mod opts...)` clauses, adding `:only` names to `dvars` and flagging unqualified imports.
// local
[[nodiscard]] std::pair<XacStrset, bool> xac_wu_scan_import_opts(std::vector<std::vector<AlVal>> opts, XacStrset dvars, bool has_as, bool has_only) {
  if (al_list_empty(opts)) {
    return std::pair<XacStrset, bool>{dvars, (!(has_as || has_only))};
  } else {
    const auto kw = xac_wu_sym_low(al_head(opts));
    if (al_equal(kw, ":as") && al_is_pair(al_tail(opts))) {
      return xac_wu_scan_import_opts(al_tail(al_tail(opts)), dvars, true, has_only);
    } else if (al_equal(kw, ":only") &&
      al_is_pair(al_tail(opts)) &&
      al_eq(al_at_c<0>(al_nth(int64_t{1}, opts)), al_sym("list"))) {
      return xac_wu_scan_import_opts(
        al_tail(al_tail(opts)),
        xac_wu_add_only_syms(al_at_c<1>(al_nth(int64_t{1}, opts)), dvars),
        has_as,
        true
      );
    } else {
      return std::pair<XacStrset, bool>{dvars, true};
    }
  }
}

/// Collect `(vec dvars has-unqual-imp macs)` across top-level and `(module ...)` forms.
// local
[[nodiscard]] std::vector<AlVal> xac_wu_collect_top_info(std::vector<std::vector<AlVal>> forms, XacStrset dvars, bool unqual, XacStrset macs) {
  if (al_list_empty(forms)) {
    return std::vector<AlVal>{dvars, unqual, macs};
  } else {
    const auto f = al_head(forms);
    const auto h = xac_wu_head(f);
    if (al_equal(h, "module") && al_is_pair(al_at_c<1>(f)) && al_is_pair(al_tail(al_at_c<1>(f)))) {
      return xac_wu_collect_top_info(
        al_append(al_tail(al_tail(al_at_c<1>(f))), al_tail(forms)),
        dvars,
        unqual,
        macs
      );
    } else if (al_equal(h, "data") && al_is_pair(al_at_c<1>(f)) && al_is_pair(al_tail(al_at_c<1>(f)))) {
      return xac_wu_collect_top_info(
        al_tail(forms),
        xac_wu_add_data_variants(al_tail(al_tail(al_at_c<1>(f))), dvars),
        unqual,
        macs
      );
    } else if (al_equal(h, "import") && al_is_pair(al_at_c<1>(f)) && al_is_pair(al_tail(al_at_c<1>(f)))) {
      const auto ir = xac_wu_scan_import_opts(al_tail(al_tail(al_at_c<1>(f))), dvars, false, false);
      return xac_wu_collect_top_info(
        al_tail(forms),
        al_head(ir),
        (unqual || al_truthy(al_tail(ir))),
        macs
      );
    } else if (al_equal(h, "defmacro") && al_is_pair(al_at_c<1>(f)) && al_is_pair(al_tail(al_at_c<1>(f)))) {
      const auto mn = xac_wu_sym_low(al_nth(int64_t{1}, al_at_c<1>(f)));
      return xac_wu_collect_top_info(
        al_tail(forms),
        dvars,
        unqual,
        al_if(al_equal(mn, ""), [&]() { return macs; }, [&]() { return al_put(macs, mn, true); })
      );
    } else {
      return xac_wu_collect_top_info(al_tail(forms), dvars, unqual, macs);
    }
  }
}

/// Bind pattern variables from a spanned `match` pattern (list, dotted pair, or vector) into `env`.
// local
[[nodiscard]] XacStrset xac_wu_bind_pat_stk(std::vector<std::vector<AlVal>> stk, XacStrset env) {
  if (al_list_empty(stk)) {
    return env;
  } else {
    const auto p = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_eq(al_at_c<0>(p), al_sym("sym")) || al_eq(al_at_c<0>(p), al_sym("bsym"))) {
      const auto nm = al_string_downcase(al_at_c<1>(p));
      return xac_wu_bind_pat_stk(
        rest,
        [&]() -> AlVal {
          if (al_equal(nm, "_") ||
            al_equal(nm, "nil") ||
            al_equal(nm, "t") ||
            al_equal(nm, ".") ||
            al_truthy(xac_starts_with_p(nm, ":"))) {
            return env;
          } else {
            return al_put(env, nm, true);
          }
        }()
      );
    } else if (al_eq(al_at_c<0>(p), al_sym("list"))) {
      const auto h = xac_wu_head(p);
      if (al_equal(h, "quote") || al_equal(h, "quasiquote")) {
        return xac_wu_bind_pat_stk(rest, env);
      } else {
        return xac_wu_bind_pat_stk(
          al_if(al_is_pair(al_at_c<1>(p)), [&]() { return al_append(al_tail(al_at_c<1>(p)), rest); }, [&]() { return rest; }),
          env
        );
      }
    } else if (al_eq(al_at_c<0>(p), al_sym("dlist"))) {
      return xac_wu_bind_pat_stk(
        al_append(al_head(al_at_c<1>(p)), al_cons(al_tail(al_at_c<1>(p)), rest)),
        env
      );
    } else if (al_eq(al_at_c<0>(p), al_sym("vec"))) {
      return xac_wu_bind_pat_stk(al_append(al_at_c<1>(p), rest), env);
    } else {
      return xac_wu_bind_pat_stk(rest, env);
    }
  }
}

/// True when spanned `cond` test node `tst` is an unshadowed unconditional catch-all (`t`, `else`, or `otherwise`).
// local
[[nodiscard]] bool xac_wu_cond_catchall_p(std::vector<AlVal> tst, XacStrset env) {
  if (!(al_eq(al_at_c<0>(tst), al_sym("sym")) || al_eq(al_at_c<0>(tst), al_sym("bsym")))) {
    return false;
  } else {
    const auto nm = al_string_downcase(al_at_c<1>(tst));
    return ((al_equal(nm, "t") || al_equal(nm, "else") || al_equal(nm, "otherwise")) &&
      (!(al_has(env, nm))));
  }
}

/// True when any pattern in worklist `ps` (expanding `(or ...)` iteratively) is an unconditional catch-all.
// local
[[nodiscard]] bool xac_wu_any_catchall_p(std::vector<std::vector<AlVal>> ps, XacStrset dvars, bool unqual) {
  if (al_list_empty(ps)) {
    return false;
  } else {
    const auto pat = al_head(ps);
    const auto rest = al_tail(ps);
    const auto pk = al_at_c<0>(pat);
    if (al_eq(pk, al_sym("sym")) || al_eq(pk, al_sym("bsym"))) {
      const auto raw = al_at_c<1>(pat);
      const auto low = al_string_downcase(raw);
      const auto c0 = al_if((al_len(raw) > int64_t{0}), [&]() { return al_at_c<0>(raw); }, [&]() { return int64_t{0}; });
      if (al_equal(low, "_") || al_equal(low, "else")) {
        return true;
      } else if (al_equal(low, "nil") || al_equal(low, "t") || al_equal(low, ".")) {
        return xac_wu_any_catchall_p(rest, dvars, unqual);
      } else if (al_truthy(xac_starts_with_p(low, ":")) ||
        (al_string_find(raw, "/", int64_t{0}) >= int64_t{0})) {
        return xac_wu_any_catchall_p(rest, dvars, unqual);
      } else if (al_has(dvars, low)) {
        return xac_wu_any_catchall_p(rest, dvars, unqual);
      } else if ((c0 >= int64_t{65}) && (c0 <= int64_t{90})) {
        return xac_wu_any_catchall_p(rest, dvars, unqual);
      } else if (unqual) {
        return xac_wu_any_catchall_p(rest, dvars, unqual);
      } else {
        return true;
      }
    } else if (al_eq(pk, al_sym("list")) && al_equal(xac_wu_head(pat), "or")) {
      return xac_wu_any_catchall_p(al_append(al_tail(al_at_c<1>(pat)), rest), dvars, unqual);
    } else {
      return xac_wu_any_catchall_p(rest, dvars, unqual);
    }
  }
}

/// True when a spanned `match` pattern is an unconditional catch-all (`_`, `else`, safe bare variable, or `or` with one).
// local
[[nodiscard]] bool xac_wu_match_catchall_p(std::vector<AlVal> pat, XacStrset dvars, bool unqual) {
  return xac_wu_any_catchall_p(std::vector<std::vector<AlVal>>{pat}, dvars, unqual);
}

/// Push `(vec node env qq)` frames for reversed spanned nodes `rxs` onto `stk`.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wu_push_nodes_rev(std::vector<std::vector<AlVal>> rxs, XacStrset env, int64_t qq, std::vector<std::vector<AlVal>> stk) {
  if (al_list_empty(rxs)) {
    return stk;
  } else {
    return xac_wu_push_nodes_rev(
      al_tail(rxs),
      env,
      qq,
      al_cons(std::vector<AlVal>{al_head(rxs), env, qq}, stk)
    );
  }
}

/// Push `(vec node env qq)` frames for spanned nodes `xs` onto `stk` preserving source order.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wu_push_nodes(std::vector<std::vector<AlVal>> xs, XacStrset env, int64_t qq, std::vector<std::vector<AlVal>> stk) {
  return xac_wu_push_nodes_rev(al_reverse(xs), env, qq, stk);
}

/// Check `cond` clauses for arms after an unconditional catch-all, pushing reachable arms onto `stk`.
// local
[[nodiscard]] std::vector<AlVal> xac_wu_check_cond(std::vector<std::vector<AlVal>> cls, bool seen, std::string src, XacStrset env, std::vector<std::vector<AlVal>> stk, std::vector<std::vector<AlVal>> ws) {
  if (al_list_empty(cls)) {
    return std::vector<AlVal>{stk, ws};
  } else {
    const auto cl = al_head(cls);
    if (seen) {
      const auto w = std::vector<AlVal>{
        "unreachable",
        xac_wu_snippet(src, cl),
        "unreachable cond arm after unconditional catch-all",
        al_at_c<2>(cl),
        al_at_c<3>(cl),
      };
      return xac_wu_check_cond(al_tail(cls), true, src, env, stk, al_cons(w, ws));
    } else if (al_eq(al_at_c<0>(cl), al_sym("list")) && al_is_pair(al_at_c<1>(cl))) {
      const auto elems = al_at_c<1>(cl);
      const auto tst = al_head(elems);
      const auto ca = xac_wu_cond_catchall_p(tst, env);
      const auto stk2 = xac_wu_push_nodes(elems, env, int64_t{0}, stk);
      return xac_wu_check_cond(al_tail(cls), al_truthy(ca), src, env, stk2, ws);
    } else {
      return xac_wu_check_cond(al_tail(cls), false, src, env, stk, ws);
    }
  }
}

/// Check `match` clauses for arms after an unguarded catch-all, pushing reachable guards/bodies onto `stk`.
// local
[[nodiscard]] std::vector<AlVal> xac_wu_check_match(std::vector<std::vector<AlVal>> cls, bool seen, std::string src, XacStrset env, XacStrset dvars, bool unqual, std::vector<std::vector<AlVal>> stk, std::vector<std::vector<AlVal>> ws) {
  if (al_list_empty(cls)) {
    return std::vector<AlVal>{stk, ws};
  } else {
    const auto cl = al_head(cls);
    if (seen) {
      const auto w = std::vector<AlVal>{
        "unreachable",
        xac_wu_snippet(src, cl),
        "unreachable match arm after unguarded catch-all pattern",
        al_at_c<2>(cl),
        al_at_c<3>(cl),
      };
      return xac_wu_check_match(al_tail(cls), true, src, env, dvars, unqual, stk, al_cons(w, ws));
    } else if (al_eq(al_at_c<0>(cl), al_sym("list")) && al_is_pair(al_at_c<1>(cl))) {
      const auto elems = al_at_c<1>(cl);
      const auto pat = al_head(elems);
      const auto crest = al_tail(elems);
      const auto guarded = (al_is_pair(crest) && al_equal(xac_wu_sym_low(al_head(crest)), ":when"));
      const auto env2 = al_if(al_equal(xac_wu_sym_low(pat), "else"), [&]() { return env; }, [&]() { return xac_wu_bind_pat_stk(std::vector<std::vector<AlVal>>{pat}, env); });
      const auto body_nodes = al_if(al_truthy(guarded), [&]() { return al_tail(crest); }, [&]() { return crest; });
      const auto stk2 = xac_wu_push_nodes(body_nodes, env2, int64_t{0}, stk);
      const auto ca = ((!al_truthy(guarded)) && xac_wu_match_catchall_p(pat, dvars, unqual));
      return xac_wu_check_match(al_tail(cls), al_truthy(ca), src, env, dvars, unqual, stk2, ws);
    } else {
      return xac_wu_check_match(al_tail(cls), false, src, env, dvars, unqual, stk, ws);
    }
  }
}

/// Check `(if test then [else])` for constant `nil`/`t` conditions with dead branches.
// local
[[nodiscard]] std::vector<AlVal> xac_wu_check_if(std::vector<std::vector<AlVal>> args, std::string src, XacStrset env, std::vector<std::vector<AlVal>> stk, std::vector<std::vector<AlVal>> ws) {
  if (al_list_empty(args) || al_list_empty(al_tail(args))) {
    return std::vector<AlVal>{xac_wu_push_nodes(args, env, int64_t{0}, stk), ws};
  } else {
    const auto tst = al_head(args);
    const auto thn = al_nth(int64_t{1}, args);
    const auto has_els = al_is_pair(al_tail(al_tail(args)));
    const auto els = al_if(al_truthy(has_els), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
    const auto tlow = xac_wu_sym_low(tst);
    if (al_eq(al_at_c<0>(tst), al_sym("sym")) && al_equal(tlow, "nil") && (!(al_has(env, "nil")))) {
      const auto w = std::vector<AlVal>{
        "unreachable",
        xac_wu_snippet(src, thn),
        "dead then-branch in constant (if nil ...)",
        al_at_c<2>(thn),
        al_at_c<3>(thn),
      };
      return std::vector<AlVal>{
        al_if(al_truthy(has_els), [&]() { return al_cons(std::vector<AlVal>{els, env, int64_t{0}}, stk); }, [&]() { return stk; }),
        al_cons(w, ws),
      };
    } else if ((al_eq(al_at_c<0>(tst), al_sym("sym")) || al_eq(al_at_c<0>(tst), al_sym("bsym"))) &&
      al_equal(tlow, "t") &&
      (!(al_has(env, "t")))) {
      const auto stk2 = al_cons(std::vector<AlVal>{thn, env, int64_t{0}}, stk);
      if (al_truthy(has_els)) {
        return std::vector<AlVal>{
          stk2,
          al_cons(std::vector<AlVal>{
            "unreachable",
            xac_wu_snippet(src, els),
            "dead else-branch in constant (if t ...)",
            al_at_c<2>(els),
            al_at_c<3>(els),
          }, ws),
        };
      } else {
        return std::vector<AlVal>{stk2, ws};
      }
    } else {
      return std::vector<AlVal>{xac_wu_push_nodes(args, env, int64_t{0}, stk), ws};
    }
  }
}

/// Push `let` binding init expressions and body onto `stk` with bound names added to `benv`.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wu_push_let(std::vector<std::vector<AlVal>> bnds, std::vector<std::vector<AlVal>> body, XacStrset env, XacStrset benv, std::vector<std::vector<AlVal>> stk) {
  if (al_list_empty(bnds)) {
    return xac_wu_push_nodes(body, benv, int64_t{0}, stk);
  } else {
    const auto b = al_head(bnds);
    if (al_eq(al_at_c<0>(b), al_sym("list")) &&
      al_is_pair(al_at_c<1>(b)) &&
      al_is_pair(al_tail(al_at_c<1>(b)))) {
      const auto nm = xac_wu_binder_name(al_head(al_at_c<1>(b)));
      const auto benv2 = al_if((al_equal(nm, "") || al_equal(nm, "_")), [&]() { return benv; }, [&]() { return al_put(benv, nm, true); });
      return xac_wu_push_let(
        al_tail(bnds),
        body,
        env,
        benv2,
        al_cons(std::vector<AlVal>{al_nth(int64_t{1}, al_at_c<1>(b)), env, int64_t{0}}, stk)
      );
    } else {
      return xac_wu_push_let(al_tail(bnds), body, env, benv, stk);
    }
  }
}

/// Push `let*` (or `let-some`/`let-result`) binding init expressions sequentially and body onto `stk`.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wu_push_letstar(std::vector<std::vector<AlVal>> bnds, std::vector<std::vector<AlVal>> body, XacStrset env, std::vector<std::vector<AlVal>> stk) {
  if (al_list_empty(bnds)) {
    return xac_wu_push_nodes(body, env, int64_t{0}, stk);
  } else {
    const auto b = al_head(bnds);
    if (al_eq(al_at_c<0>(b), al_sym("list")) &&
      al_is_pair(al_at_c<1>(b)) &&
      al_is_pair(al_tail(al_at_c<1>(b)))) {
      const auto nm = xac_wu_binder_name(al_head(al_at_c<1>(b)));
      const auto env2 = al_if((al_equal(nm, "") || al_equal(nm, "_")), [&]() { return env; }, [&]() { return al_put(env, nm, true); });
      return xac_wu_push_letstar(
        al_tail(bnds),
        body,
        env2,
        al_cons(std::vector<AlVal>{al_nth(int64_t{1}, al_at_c<1>(b)), env, int64_t{0}}, stk)
      );
    } else {
      return xac_wu_push_letstar(al_tail(bnds), body, env, stk);
    }
  }
}

/// Push executable bodies of `(case scrut ((d1 ...) body...) (else body...))` without walking datum lists.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wu_push_case(std::vector<std::vector<AlVal>> cls, XacStrset env, std::vector<std::vector<AlVal>> stk) {
  if (al_list_empty(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_eq(al_at_c<0>(cl), al_sym("list")) && al_is_pair(al_at_c<1>(cl))) {
      return xac_wu_push_case(
        al_tail(cls),
        env,
        xac_wu_push_nodes(al_tail(al_at_c<1>(cl)), env, int64_t{0}, stk)
      );
    } else {
      return xac_wu_push_case(al_tail(cls), env, stk);
    }
  }
}

/// Dispatch one live (`qq == 0`) spanned `'list` node for unreachable-branch analysis.
// local
[[nodiscard]] std::vector<AlVal> xac_wu_step_list(std::vector<AlVal> nd, std::string src, XacStrset env, std::vector<AlVal> info, std::vector<std::vector<AlVal>> rest, std::vector<std::vector<AlVal>> ws) {
  const auto elems = al_at_c<1>(nd);
  const auto h = al_if(al_is_pair(elems), [&]() { return xac_wu_sym_low(al_head(elems)); }, [&]() { return ""; });
  const auto args = al_if(al_is_pair(elems), [&]() { return al_tail(elems); }, [&]() { return nullptr; });
  const auto dvars = al_at_c<0>(info);
  const auto unqual = al_at_c<1>(info);
  const auto macs = al_at_c<2>(info);
  if (al_equal(h, "quote") ||
    al_equal(h, "type") ||
    al_equal(h, "struct") ||
    al_equal(h, "defstruct") ||
    al_equal(h, "data") ||
    al_equal(h, "newtype") ||
    al_equal(h, "import") ||
    al_equal(h, "export") ||
    al_equal(h, "trait") ||
    al_equal(h, "extern-c") ||
    al_equal(h, "export-c") ||
    al_has(macs, h)) {
    return std::vector<AlVal>{rest, ws};
  } else if (al_equal(h, "quasiquote")) {
    return std::vector<AlVal>{xac_wu_push_nodes(args, env, int64_t{1}, rest), ws};
  } else if (al_equal(h, "case") && al_is_pair(args)) {
    return std::vector<AlVal>{
      xac_wu_push_case(
        al_tail(args),
        env,
        al_cons(std::vector<AlVal>{al_head(args), env, int64_t{0}}, rest)
      ),
      ws,
    };
  } else if (al_equal(h, "cond")) {
    return xac_wu_check_cond(args, false, src, env, rest, ws);
  } else if (al_equal(h, "match") && al_is_pair(args)) {
    return xac_wu_check_match(
      al_tail(args),
      false,
      src,
      env,
      dvars,
      al_truthy(unqual),
      al_cons(std::vector<AlVal>{al_head(args), env, int64_t{0}}, rest),
      ws
    );
  } else if (al_equal(h, "if")) {
    return xac_wu_check_if(args, src, env, rest, ws);
  } else if (al_equal(h, "module") && al_is_pair(args)) {
    return std::vector<AlVal>{xac_wu_push_nodes(al_tail(args), env, int64_t{0}, rest), ws};
  } else if (al_equal(h, "impl") && al_is_pair(args)) {
    return std::vector<AlVal>{xac_wu_push_nodes(al_tail(args), env, int64_t{0}, rest), ws};
  } else if ((al_equal(h, "def") ||
      al_equal(h, "def-") ||
      al_equal(h, "defun") ||
      al_equal(h, "defun-local") ||
      al_equal(h, "defmacro")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(al_at_c<0>(al_nth(int64_t{1}, args)), al_sym("list"))) {
    const auto env2 = xac_wu_bind_params(al_at_c<1>(al_nth(int64_t{1}, args)), AlMap{});
    const auto body = xac_wu_skip_ret_eff(al_tail(al_tail(args)));
    return std::vector<AlVal>{xac_wu_push_nodes(body, env2, int64_t{0}, rest), ws};
  } else if (al_equal(h, "lambda") &&
    al_is_pair(args) &&
    al_eq(al_at_c<0>(al_head(args)), al_sym("list"))) {
    const auto env2 = xac_wu_bind_params(al_at_c<1>(al_head(args)), env);
    const auto body = xac_wu_skip_ret_eff(al_tail(args));
    return std::vector<AlVal>{xac_wu_push_nodes(body, env2, int64_t{0}, rest), ws};
  } else if (al_equal(h, "let") && al_is_pair(args)) {
    const auto named = ((al_eq(al_at_c<0>(al_head(args)), al_sym("sym")) ||
        al_eq(al_at_c<0>(al_head(args)), al_sym("bsym"))) &&
      al_is_pair(al_tail(args)) &&
      al_eq(al_at_c<0>(al_nth(int64_t{1}, args)), al_sym("list")));
    const auto bnds_nd = al_if(al_truthy(named), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
    const auto body = al_if(al_truthy(named), [&]() { return al_tail(al_tail(args)); }, [&]() { return al_tail(args); });
    const auto benv0 = al_if(al_truthy(named), [&]() { return al_put(env, xac_wu_sym_low(al_head(args)), true); }, [&]() { return env; });
    if (al_eq(al_at_c<0>(bnds_nd), al_sym("list"))) {
      return std::vector<AlVal>{xac_wu_push_let(al_at_c<1>(bnds_nd), body, env, benv0, rest), ws};
    } else {
      return std::vector<AlVal>{xac_wu_push_nodes(args, env, int64_t{0}, rest), ws};
    }
  } else if ((al_equal(h, "let*") || al_equal(h, "and-let*")) &&
    al_is_pair(args) &&
    al_eq(al_at_c<0>(al_head(args)), al_sym("list"))) {
    return std::vector<AlVal>{
      xac_wu_push_letstar(al_at_c<1>(al_head(args)), al_tail(args), env, rest),
      ws,
    };
  } else if ((al_equal(h, "let-some") || al_equal(h, "let-result")) &&
    al_is_pair(args) &&
    al_eq(al_at_c<0>(al_head(args)), al_sym("list"))) {
    const auto a0 = al_at_c<1>(al_head(args));
    const auto has_ctors = (al_is_pair(a0) &&
      (!(al_eq(al_at_c<0>(al_head(a0)), al_sym("list")))) &&
      al_is_pair(al_tail(args)) &&
      al_eq(al_at_c<0>(al_nth(int64_t{1}, args)), al_sym("list")));
    const auto bnds = al_if(al_truthy(has_ctors), [&]() { return al_at_c<1>(al_nth(int64_t{1}, args)); }, [&]() { return a0; });
    const auto body = al_if(al_truthy(has_ctors), [&]() { return al_tail(al_tail(args)); }, [&]() { return al_tail(args); });
    return std::vector<AlVal>{xac_wu_push_letstar(bnds, body, env, rest), ws};
  } else if ((al_equal(h, "if-some") || al_equal(h, "if-let") || al_equal(h, "when-let")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(al_at_c<0>(al_head(args)), al_sym("list")) &&
    al_is_pair(al_at_c<1>(al_head(args))) &&
    al_is_pair(al_tail(al_at_c<1>(al_head(args))))) {
    const auto spec = al_at_c<1>(al_head(args));
    const auto nm = xac_wu_binder_name(al_head(spec));
    const auto env2 = al_if((al_equal(nm, "") || al_equal(nm, "_")), [&]() { return env; }, [&]() { return al_put(env, nm, true); });
    const auto s1 = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_cons(std::vector<AlVal>{al_nth(int64_t{2}, args), env, int64_t{0}}, rest); }, [&]() { return rest; });
    return std::vector<AlVal>{
      al_cons(std::vector<AlVal>{al_nth(int64_t{1}, spec), env, int64_t{0}}, al_cons(std::vector<AlVal>{al_nth(int64_t{1}, args), env2, int64_t{0}}, s1)),
      ws,
    };
  } else if ((al_equal(h, "dolist") || al_equal(h, "dotimes")) &&
    al_is_pair(args) &&
    al_eq(al_at_c<0>(al_head(args)), al_sym("list")) &&
    al_is_pair(al_at_c<1>(al_head(args))) &&
    al_is_pair(al_tail(al_at_c<1>(al_head(args))))) {
    const auto spec = al_at_c<1>(al_head(args));
    const auto nm = xac_wu_binder_name(al_head(spec));
    const auto env2 = al_if((al_equal(nm, "") || al_equal(nm, "_")), [&]() { return env; }, [&]() { return al_put(env, nm, true); });
    return std::vector<AlVal>{
      al_cons(std::vector<AlVal>{al_nth(int64_t{1}, spec), env, int64_t{0}}, xac_wu_push_nodes(al_tail(args), env2, int64_t{0}, rest)),
      ws,
    };
  } else if ((al_equal(h, "bind") || al_equal(h, "mv-let")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(al_at_c<0>(al_head(args)), al_sym("list"))) {
    const auto env2 = xac_wu_bind_params(al_at_c<1>(al_head(args)), env);
    return std::vector<AlVal>{
      al_cons(std::vector<AlVal>{al_nth(int64_t{1}, args), env, int64_t{0}}, xac_wu_push_nodes(al_tail(al_tail(args)), env2, int64_t{0}, rest)),
      ws,
    };
  } else {
    return std::vector<AlVal>{xac_wu_push_nodes(elems, env, int64_t{0}, rest), ws};
  }
}

/// Explicit-stack walker collecting located unreachable warnings across spanned AST nodes.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wu_walk(std::vector<std::vector<AlVal>> stk, std::string src, std::vector<AlVal> info, std::vector<std::vector<AlVal>> ws) {
  if (al_list_empty(stk)) {
    return al_reverse(ws);
  } else {
    const auto fr = al_head(stk);
    const auto nd = al_at_c<0>(fr);
    const auto env = al_at_c<1>(fr);
    const auto qq = al_at_c<2>(fr);
    const auto rest = al_tail(stk);
    const auto k = al_at_c<0>(nd);
    if (al_eq(k, al_sym("sym")) ||
      al_eq(k, al_sym("bsym")) ||
      al_eq(k, al_sym("str")) ||
      al_eq(k, al_sym("num")) ||
      al_eq(k, al_sym("quote"))) {
      return xac_wu_walk(rest, src, info, ws);
    } else if (al_eq(k, al_sym("vec"))) {
      if (qq > int64_t{0}) {
        return xac_wu_walk(xac_wu_push_nodes(al_at_c<1>(nd), env, qq, rest), src, info, ws);
      } else {
        return xac_wu_walk(rest, src, info, ws);
      }
    } else if (al_eq(k, al_sym("dlist"))) {
      if (qq > int64_t{0}) {
        return xac_wu_walk(
          xac_wu_push_nodes(
            al_head(al_at_c<1>(nd)),
            env,
            qq,
            al_cons(std::vector<AlVal>{al_tail(al_at_c<1>(nd)), env, qq}, rest)
          ),
          src,
          info,
          ws
        );
      } else {
        return xac_wu_walk(rest, src, info, ws);
      }
    } else if (al_eq(k, al_sym("qq"))) {
      return xac_wu_walk(
        al_cons(std::vector<AlVal>{al_at_c<1>(nd), env, al_fx_add(qq, int64_t{1})}, rest),
        src,
        info,
        ws
      );
    } else if (al_eq(k, al_sym("unq")) || al_eq(k, al_sym("unqs"))) {
      if (qq > int64_t{0}) {
        return xac_wu_walk(
          al_cons(std::vector<AlVal>{al_at_c<1>(nd), env, al_fx_sub(qq, int64_t{1})}, rest),
          src,
          info,
          ws
        );
      } else {
        return xac_wu_walk(rest, src, info, ws);
      }
    } else if (qq > int64_t{0}) {
      const auto h = xac_wu_head(nd);
      if (al_equal(h, "quasiquote")) {
        return xac_wu_walk(
          xac_wu_push_nodes(al_tail(al_at_c<1>(nd)), env, al_fx_add(qq, int64_t{1}), rest),
          src,
          info,
          ws
        );
      } else if (al_equal(h, "unquote") || al_equal(h, "unquote-splicing")) {
        return xac_wu_walk(
          xac_wu_push_nodes(al_tail(al_at_c<1>(nd)), env, al_fx_sub(qq, int64_t{1}), rest),
          src,
          info,
          ws
        );
      } else {
        return xac_wu_walk(xac_wu_push_nodes(al_at_c<1>(nd), env, qq, rest), src, info, ws);
      }
    } else {
      const auto r = xac_wu_step_list(nd, src, env, info, rest, ws);
      return xac_wu_walk(al_at_c<0>(r), src, info, al_at_c<1>(r));
    }
  }
}

/// Run `--warn=unreachable` analysis directly on user source `src` with fail-closed `xa-std-parse-lisp` parity checking.
// effects: !try
[[nodiscard]] std::vector<std::vector<AlVal>> xac_warn_analyze_unreachable(std::string src) {
  const auto pr = al_try([=]() -> AlVal {
    return xa_std_parse_lisp(src);
  });
  if (!(al_eq(al_at_c<0>(pr), al_sym("ok")))) {
    return {};
  } else {
    const auto rtops = al_at_c<1>(pr);
    const auto stops = xac_wu_parse_loop(src, int64_t{0}, al_len(src), int64_t{1}, int64_t{0}, {}, {});
    const auto verified = al_if((al_list_empty(stops) || (!(al_len(stops) == al_len(rtops)))), [&]() { return nullptr; }, [&]() { return xac_wu_filter_parity(stops, rtops, {}); });
    if (al_list_empty(verified)) {
      return {};
    } else {
      const auto info = xac_wu_collect_top_info(stops, AlMap{}, false, AlMap{});
      return xac_wu_walk(xac_wu_push_nodes(verified, AlMap{}, int64_t{0}, {}), src, info, {});
    }
  }
}

/// Extract declared lowercased field type names (`""` when untyped or non-atomic) from variant field specs `fs`.
// local
[[nodiscard]] std::vector<std::string> xac_wne_field_types(std::vector<std::vector<AlVal>> fs, std::vector<std::string> acc) {
  if (al_list_empty(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    const auto ft = [&]() -> AlVal {
      if (al_eq(al_at_c<0>(f), al_sym("list")) &&
        al_is_pair(al_at_c<1>(f)) &&
        al_is_pair(al_tail(al_at_c<1>(f)))) {
        return xac_wu_sym_low(al_nth(int64_t{1}, al_at_c<1>(f)));
      } else {
        return "";
      }
    }();
    return xac_wne_field_types(al_tail(fs), al_cons(ft, acc));
  }
}

/// Extract constructor descriptors `(vec low-name orig-name arity ftypes)` from `(data TypeName (Ctor ...) ...)`,
/// skipping `:keyword` option pairs (e.g. `:derive (...)`).
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wne_data_ctors(std::vector<std::vector<AlVal>> vs, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(vs)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vs);
    const auto k = al_at_c<0>(v);
    if ((al_eq(k, al_sym("sym")) || al_eq(k, al_sym("bsym"))) &&
      (al_len(al_at_c<1>(v)) > int64_t{0}) &&
      (al_at_c<0>(al_at_c<1>(v)) == int64_t{58})) {
      return xac_wne_data_ctors(
        al_if(al_is_pair(al_tail(vs)), [&]() { return al_tail(al_tail(vs)); }, [&]() { return nullptr; }),
        acc
      );
    } else if (al_eq(k, al_sym("list")) &&
      al_is_pair(al_at_c<1>(v)) &&
      (al_eq(al_at_c<0>(al_head(al_at_c<1>(v))), al_sym("sym")) ||
        al_eq(al_at_c<0>(al_head(al_at_c<1>(v))), al_sym("bsym"))) &&
      (al_len(al_at_c<1>(al_head(al_at_c<1>(v)))) > int64_t{0}) &&
      (al_at_c<0>(al_at_c<1>(al_head(al_at_c<1>(v)))) == int64_t{58})) {
      return xac_wne_data_ctors(al_tail(vs), acc);
    } else if (al_eq(k, al_sym("sym")) || al_eq(k, al_sym("bsym"))) {
      const auto orig = al_at_c<1>(v);
      return xac_wne_data_ctors(
        al_tail(vs),
        al_if((al_len(orig) > int64_t{0}), [&]() { return al_cons(std::vector<AlVal>{al_string_downcase(orig), orig, int64_t{0}, nullptr}, acc); }, [&]() { return acc; })
      );
    } else if (al_eq(k, al_sym("list")) &&
      al_is_pair(al_at_c<1>(v)) &&
      (al_eq(al_at_c<0>(al_head(al_at_c<1>(v))), al_sym("sym")) ||
        al_eq(al_at_c<0>(al_head(al_at_c<1>(v))), al_sym("bsym")))) {
      const auto elems = al_at_c<1>(v);
      const auto orig = al_at_c<1>(al_head(elems));
      const auto ar = al_len(al_tail(elems));
      const auto fts = xac_wne_field_types(al_tail(elems), {});
      return xac_wne_data_ctors(
        al_tail(vs),
        al_if((al_len(orig) > int64_t{0}), [&]() { return al_cons(std::vector<AlVal>{al_string_downcase(orig), orig, ar, fts}, acc); }, [&]() { return acc; })
      );
    } else {
      return xac_wne_data_ctors(al_tail(vs), acc);
    }
  }
}

/// Register lowercased constructor names from `ctors` for `tlow` into `ctor-adt` (marking collisions as `""`).
// local
[[nodiscard]] AlMap xac_wne_reg_ctors(std::vector<std::vector<AlVal>> ctors, std::string tlow, AlMap m) {
  if (al_list_empty(ctors)) {
    return m;
  } else {
    const auto c = al_at_c<0>(al_head(ctors));
    const auto prev = al_get(m, c);
    const auto val = [&]() -> AlVal {
      if (al_is_null(prev)) {
        return tlow;
      } else if (al_equal(prev, tlow)) {
        return tlow;
      } else {
        return "";
      }
    }();
    return xac_wne_reg_ctors(al_tail(ctors), tlow, al_put(m, c, val));
  }
}

/// Explicit-stack collector over top-level and `(module ...)` forms building `(cons adt-m c2a)` in O(1) call stack.
// local
[[nodiscard]] std::pair<AlMap, AlMap> xac_wne_collect_adts_stk(std::vector<std::vector<AlVal>> forms, std::vector<std::vector<std::vector<AlVal>>> stk, AlMap adt_m, AlMap c2a) {
  if (al_list_empty(forms)) {
    if (al_list_empty(stk)) {
      return std::pair<AlMap, AlMap>{adt_m, c2a};
    } else {
      return xac_wne_collect_adts_stk(al_head(stk), al_tail(stk), adt_m, c2a);
    }
  } else {
    const auto nd = al_head(forms);
    const auto rem = al_tail(forms);
    const auto h = xac_wu_head(nd);
    if (al_equal(h, "module") &&
      al_eq(al_at_c<0>(nd), al_sym("list")) &&
      al_is_pair(al_tail(al_at_c<1>(nd)))) {
      return xac_wne_collect_adts_stk(
        al_tail(al_tail(al_at_c<1>(nd))),
        al_if(al_list_empty(rem), [&]() { return stk; }, [&]() { return al_cons(rem, stk); }),
        adt_m,
        c2a
      );
    } else if (al_equal(h, "data") &&
      al_eq(al_at_c<0>(nd), al_sym("list")) &&
      al_is_pair(al_tail(al_at_c<1>(nd))) &&
      al_is_pair(al_tail(al_tail(al_at_c<1>(nd))))) {
      const auto tn_nd = al_nth(int64_t{1}, al_at_c<1>(nd));
      const auto orig = [&]() -> AlVal {
        if (al_eq(al_at_c<0>(tn_nd), al_sym("sym")) || al_eq(al_at_c<0>(tn_nd), al_sym("bsym"))) {
          return al_at_c<1>(tn_nd);
        } else if (al_eq(al_at_c<0>(tn_nd), al_sym("list")) &&
          al_is_pair(al_at_c<1>(tn_nd)) &&
          (al_eq(al_at_c<0>(al_head(al_at_c<1>(tn_nd))), al_sym("sym")) ||
            al_eq(al_at_c<0>(al_head(al_at_c<1>(tn_nd))), al_sym("bsym")))) {
          return al_at_c<1>(al_head(al_at_c<1>(tn_nd)));
        } else {
          return "";
        }
      }();
      const auto tlow = al_string_downcase(orig);
      const auto ctors = xac_wne_data_ctors(al_tail(al_tail(al_at_c<1>(nd))), {});
      if ((al_len(tlow) > int64_t{0}) && al_is_pair(ctors)) {
        const auto dup = al_has(adt_m, tlow);
        return xac_wne_collect_adts_stk(
          rem,
          stk,
          al_put(adt_m, tlow, al_if(al_truthy(dup), [&]() { return nullptr; }, [&]() { return std::vector<AlVal>{orig, ctors}; })),
          xac_wne_reg_ctors(ctors, (al_truthy(dup) ? al_str("") : al_str(tlow)), c2a)
        );
      } else {
        return xac_wne_collect_adts_stk(rem, stk, adt_m, c2a);
      }
    } else {
      return xac_wne_collect_adts_stk(rem, stk, adt_m, c2a);
    }
  }
}

/// Collect `(cons adt-m c2a)` from top-level `(data ...)` forms (descending into `(module ...)` bodies);
/// `adt-m` maps lowercased type name -> `(vec orig-tname ctors)` (or `nil` on cross-module duplicate).
// local
[[nodiscard]] std::pair<AlMap, AlMap> xac_wne_collect_adts(std::vector<std::vector<AlVal>> forms, AlMap adt_m, AlMap c2a) {
  return xac_wne_collect_adts_stk(forms, {}, adt_m, c2a);
}

/// True when match arm `elems` carries a `:when` guard keyword (case-insensitive) at position 1.
// local
[[nodiscard]] bool xac_wne_guarded_p(std::vector<std::vector<AlVal>> elems) {
  return (al_is_pair(al_tail(elems)) && al_equal(xac_wu_sym_low(al_nth(int64_t{1}, elems)), ":when"));
}

/// True when spanned pattern `pat` is an irrefutable wildcard or variable binder (not a literal, keyword, bool, or ADT ctor).
// local
[[nodiscard]] bool xac_wne_irrefut_p(std::vector<AlVal> pat, AlMap c2a) {
  const auto pk = al_at_c<0>(pat);
  if (!(al_eq(pk, al_sym("sym")) || al_eq(pk, al_sym("bsym")))) {
    return false;
  } else {
    const auto nm = al_string_downcase(al_at_c<1>(pat));
    if (al_equal(nm, "_") || al_equal(nm, "else") || al_equal(nm, "otherwise")) {
      return true;
    } else if (!(al_is_null(al_get(c2a, nm)))) {
      return false;
    } else if (al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_equal(nm, "true") ||
      al_equal(nm, "false") ||
      ((al_len(nm) > int64_t{0}) && (al_at_c<0>(nm) == int64_t{58}))) {
      return false;
    } else {
      return true;
    }
  }
}

/// True when every subpattern in `ps` is irrefutable.
// local
[[nodiscard]] bool xac_wne_all_irrefut_p(std::vector<std::vector<AlVal>> ps, AlMap c2a) {
  if (al_list_empty(ps)) {
    return true;
  } else if (xac_wne_irrefut_p(al_head(ps), c2a)) {
    return xac_wne_all_irrefut_p(al_tail(ps), c2a);
  } else {
    return false;
  }
}

/// Prepend a field-pattern row `row` onto constructor `cn`'s row list in `rows-m`.
// local
[[nodiscard]] AlMap xac_wne_add_row(AlMap rows_m, std::string cn, std::vector<std::vector<AlVal>> row) {
  return al_put(rows_m, cn, al_cons(row, al_map_get_or(rows_m, cn, nullptr)));
}

/// Fold pattern worklist `pats` (expanding `(or ...)` case-insensitively) into `(vec wild refs seen rows-m)`.
/// When `guarded` is true, only `refs` is updated so guarded arms identify the ADT without claiming coverage.
// local
[[nodiscard]] std::vector<AlVal> xac_wne_scan_pats(std::vector<std::vector<AlVal>> pats, AlMap c2a, bool guarded, bool wild, AlMap refs, AlMap seen, AlMap rows_m) {
  if (al_list_empty(pats) || ((!guarded) && wild)) {
    return std::vector<AlVal>{wild, refs, seen, rows_m};
  } else {
    const auto pat = al_head(pats);
    const auto pk = al_at_c<0>(pat);
    if (al_eq(pk, al_sym("sym")) || al_eq(pk, al_sym("bsym"))) {
      const auto nm = al_string_downcase(al_at_c<1>(pat));
      if (al_equal(nm, "_") || al_equal(nm, "else") || al_equal(nm, "otherwise")) {
        return xac_wne_scan_pats(
          al_tail(pats),
          c2a,
          guarded,
          (guarded ? wild : true),
          refs,
          seen,
          rows_m
        );
      } else if (!(al_is_null(al_get(c2a, nm)))) {
        return xac_wne_scan_pats(
          al_tail(pats),
          c2a,
          guarded,
          wild,
          al_put(refs, nm, true),
          al_if(guarded, [&]() { return seen; }, [&]() { return al_put(seen, nm, true); }),
          rows_m
        );
      } else if (al_equal(nm, "nil") ||
        al_equal(nm, "t") ||
        al_equal(nm, "true") ||
        al_equal(nm, "false") ||
        ((al_len(nm) > int64_t{0}) && (al_at_c<0>(nm) == int64_t{58}))) {
        return xac_wne_scan_pats(al_tail(pats), c2a, guarded, wild, refs, seen, rows_m);
      } else {
        return xac_wne_scan_pats(
          al_tail(pats),
          c2a,
          guarded,
          (guarded ? wild : true),
          refs,
          seen,
          rows_m
        );
      }
    } else if (al_eq(pk, al_sym("list")) &&
      al_is_pair(al_at_c<1>(pat)) &&
      (al_eq(al_at_c<0>(al_head(al_at_c<1>(pat))), al_sym("sym")) ||
        al_eq(al_at_c<0>(al_head(al_at_c<1>(pat))), al_sym("bsym")))) {
      const auto elems = al_at_c<1>(pat);
      const auto cn = al_string_downcase(al_at_c<1>(al_head(elems)));
      const auto fargs = al_tail(elems);
      if (al_equal(cn, "or")) {
        return xac_wne_scan_pats(
          al_append(fargs, al_tail(pats)),
          c2a,
          guarded,
          wild,
          refs,
          seen,
          rows_m
        );
      } else if (!(al_is_null(al_get(c2a, cn)))) {
        const auto refs1 = al_put(refs, cn, true);
        const auto irref = ((!guarded) && xac_wne_all_irrefut_p(fargs, c2a));
        const auto seen1 = al_if(al_truthy(irref), [&]() { return al_put(seen, cn, true); }, [&]() { return seen; });
        const auto rows1 = al_if((guarded || al_truthy(irref)), [&]() { return rows_m; }, [&]() { return xac_wne_add_row(rows_m, cn, fargs); });
        return xac_wne_scan_pats(al_tail(pats), c2a, guarded, wild, refs1, seen1, rows1);
      } else {
        return xac_wne_scan_pats(al_tail(pats), c2a, guarded, wild, refs, seen, rows_m);
      }
    } else {
      return xac_wne_scan_pats(al_tail(pats), c2a, guarded, wild, refs, seen, rows_m);
    }
  }
}

/// True when spanned top-level arm pattern `pat` is bare `t` (an ADT match catch-all wildcard in Alien).
// local
[[nodiscard]] bool xac_wne_top_t_p(std::vector<AlVal> pat) {
  return ((al_eq(al_at_c<0>(pat), al_sym("sym")) || al_eq(al_at_c<0>(pat), al_sym("bsym"))) &&
    al_equal(al_string_downcase(al_at_c<1>(pat)), "t"));
}

/// Scan match arms `(pat [:when g] body...)` returning `(vec has-catchall refs seen rows-m)`.
// local
[[nodiscard]] std::vector<AlVal> xac_wne_scan_arms(std::vector<std::vector<AlVal>> arms, AlMap c2a, bool wild, AlMap refs, AlMap seen, AlMap rows_m) {
  if (al_list_empty(arms) || wild) {
    return std::vector<AlVal>{wild, refs, seen, rows_m};
  } else {
    const auto arm = al_head(arms);
    if ((!(al_eq(al_at_c<0>(arm), al_sym("list")))) || al_is_null(al_at_c<1>(arm))) {
      return xac_wne_scan_arms(al_tail(arms), c2a, wild, refs, seen, rows_m);
    } else {
      const auto elems = al_at_c<1>(arm);
      const auto guarded = xac_wne_guarded_p(elems);
      const auto pat0 = al_head(elems);
      if ((!al_truthy(guarded)) && xac_wne_top_t_p(pat0)) {
        return std::vector<AlVal>{true, refs, seen, rows_m};
      } else {
        const auto st = xac_wne_scan_pats(
          std::vector<std::vector<AlVal>>{pat0},
          c2a,
          al_truthy(guarded),
          wild,
          refs,
          seen,
          rows_m
        );
        return xac_wne_scan_arms(
          al_tail(arms),
          c2a,
          al_truthy(al_at_c<0>(st)),
          al_at_c<1>(st),
          al_at_c<2>(st),
          al_at_c<3>(st)
        );
      }
    }
  }
}

/// Return element at 0-based index `idx` of pattern row `row`, or nil.
// local
[[nodiscard]] AlVal xac_wne_row_at(std::vector<std::vector<AlVal>> row, int64_t idx) {
  if (al_list_empty(row)) {
    return nullptr;
  } else if (idx == int64_t{0}) {
    return al_head(row);
  } else {
    return xac_wne_row_at(al_tail(row), al_fx_sub(idx, int64_t{1}));
  }
}

/// Find the first column index in `row` holding a refutable pattern, or -1 if all irrefutable.
// local
[[nodiscard]] int64_t xac_wne_row_refut_col(std::vector<std::vector<AlVal>> row, AlMap c2a, int64_t idx) {
  if (al_list_empty(row)) {
    return int64_t{-1};
  } else if (!(xac_wne_irrefut_p(al_head(row), c2a))) {
    return idx;
  } else {
    return xac_wne_row_refut_col(al_tail(row), c2a, al_fx_add(idx, int64_t{1}));
  }
}

/// True when any row in `rows` has all irrefutable patterns.
// local
[[nodiscard]] bool xac_wne_any_wild_row_p(std::vector<std::vector<std::vector<AlVal>>> rows, AlMap c2a) {
  if (al_list_empty(rows)) {
    return false;
  } else if (xac_wne_all_irrefut_p(al_head(rows), c2a)) {
    return true;
  } else {
    return xac_wne_any_wild_row_p(al_tail(rows), c2a);
  }
}

/// Find the smallest column index across `rows` holding a refutable pattern, or -1.
// local
[[nodiscard]] int64_t xac_wne_first_refut_col(std::vector<std::vector<std::vector<AlVal>>> rows, AlMap c2a, int64_t best) {
  if (al_list_empty(rows)) {
    return best;
  } else {
    const auto c = xac_wne_row_refut_col(al_head(rows), c2a, int64_t{0});
    return xac_wne_first_refut_col(
      al_tail(rows),
      c2a,
      al_if(((c >= int64_t{0}) && ((best < int64_t{0}) || (c < best))), [&]() { return c; }, [&]() { return best; })
    );
  }
}

/// Inspect pattern `p` (expanding `(or ...)`) to update `(vec adt-name has-bool has-other)` for column classification.
// local
[[nodiscard]] std::vector<AlVal> xac_wne_pat_col_info(std::vector<std::vector<AlVal>> ps, AlMap c2a, std::string adt, bool hbool, bool hoth) {
  if (al_list_empty(ps) || hoth) {
    return std::vector<AlVal>{adt, hbool, hoth};
  } else {
    const auto p = al_head(ps);
    const auto pk = al_at_c<0>(p);
    if (xac_wne_irrefut_p(p, c2a)) {
      return xac_wne_pat_col_info(al_tail(ps), c2a, adt, hbool, hoth);
    } else if (al_eq(pk, al_sym("sym")) || al_eq(pk, al_sym("bsym"))) {
      const auto nm = al_string_downcase(al_at_c<1>(p));
      if (al_equal(nm, "t") || al_equal(nm, "true") || al_equal(nm, "nil") || al_equal(nm, "false")) {
        return xac_wne_pat_col_info(al_tail(ps), c2a, adt, true, hoth);
      } else if (!(al_is_null(al_get(c2a, nm)))) {
        const auto tn = al_map_get_or(c2a, nm, "");
        if (al_equal(tn, "") || ((!(al_equal(adt, ""))) && (!(al_equal(adt, tn))))) {
          return std::vector<AlVal>{"", hbool, true};
        } else {
          return xac_wne_pat_col_info(al_tail(ps), c2a, tn, hbool, hoth);
        }
      } else {
        return std::vector<AlVal>{"", hbool, true};
      }
    } else if (al_eq(pk, al_sym("list")) &&
      al_is_pair(al_at_c<1>(p)) &&
      (al_eq(al_at_c<0>(al_head(al_at_c<1>(p))), al_sym("sym")) ||
        al_eq(al_at_c<0>(al_head(al_at_c<1>(p))), al_sym("bsym")))) {
      const auto cn = al_string_downcase(al_at_c<1>(al_head(al_at_c<1>(p))));
      if (al_equal(cn, "or")) {
        return xac_wne_pat_col_info(
          al_append(al_tail(al_at_c<1>(p)), al_tail(ps)),
          c2a,
          adt,
          hbool,
          hoth
        );
      } else if (!(al_is_null(al_get(c2a, cn)))) {
        const auto tn = al_map_get_or(c2a, cn, "");
        if (al_equal(tn, "") || ((!(al_equal(adt, ""))) && (!(al_equal(adt, tn))))) {
          return std::vector<AlVal>{"", hbool, true};
        } else {
          return xac_wne_pat_col_info(al_tail(ps), c2a, tn, hbool, hoth);
        }
      } else {
        return std::vector<AlVal>{"", hbool, true};
      }
    } else {
      return std::vector<AlVal>{"", hbool, true};
    }
  }
}

/// Classify column `col` across all `rows` as `(vec adt-name has-bool has-other)`.
// local
[[nodiscard]] std::vector<AlVal> xac_wne_col_info(std::vector<std::vector<std::vector<AlVal>>> rows, int64_t col, AlMap c2a, std::string adt, bool hbool, bool hoth) {
  if (al_list_empty(rows) || hoth) {
    return std::vector<AlVal>{adt, hbool, hoth};
  } else {
    const auto p = xac_wne_row_at(al_head(rows), col);
    if (al_is_null(p)) {
      return xac_wne_col_info(al_tail(rows), col, c2a, adt, hbool, hoth);
    } else {
      const auto st = xac_wne_pat_col_info(std::vector<std::vector<AlVal>>{p}, c2a, adt, hbool, hoth);
      return xac_wne_col_info(
        al_tail(rows),
        col,
        c2a,
        al_at_c<0>(st),
        al_truthy(al_at_c<1>(st)),
        al_truthy(al_at_c<2>(st))
      );
    }
  }
}

/// Build `n` synthetic wildcard pattern nodes.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wne_wild_n(int64_t n, std::vector<std::vector<AlVal>> acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xac_wne_wild_n(
      al_fx_sub(n, int64_t{1}),
      al_cons(std::vector<AlVal>{al_sym("sym"), "_", int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}}, acc)
    );
  }
}

/// Replace column `col` in `row` with replacement pattern list `rep`.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wne_splice_col(std::vector<std::vector<AlVal>> row, int64_t col, std::vector<std::vector<AlVal>> rep, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(row)) {
    return al_reverse(acc);
  } else if (col == int64_t{0}) {
    return al_append(al_reverse(acc), al_append(rep, al_tail(row)));
  } else {
    return xac_wne_splice_col(
      al_tail(row),
      al_fx_sub(col, int64_t{1}),
      rep,
      al_cons(al_head(row), acc)
    );
  }
}

/// Collect subpattern lists matching constructor `(clow, arity)` from pattern worklist `ps` (expanding `(or ...)`),
/// deduplicating 0-arity matches and returning `'overflow` if expansion exceeds `cap` to prevent exponential DoS.
// local
[[nodiscard]] AlVal xac_wne_match_ctor_pats(std::vector<std::vector<AlVal>> ps, std::string clow, int64_t arity, AlMap c2a, int64_t cap, int64_t cnt, std::vector<std::vector<std::vector<AlVal>>> acc) {
  if (cnt > cap) {
    return al_sym("overflow");
  } else if (al_list_empty(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto pk = al_at_c<0>(p);
    if (xac_wne_irrefut_p(p, c2a)) {
      if ((arity == int64_t{0}) && al_is_pair(acc)) {
        return xac_wne_match_ctor_pats(al_tail(ps), clow, arity, c2a, cap, cnt, acc);
      } else {
        return xac_wne_match_ctor_pats(
          al_tail(ps),
          clow,
          arity,
          c2a,
          cap,
          al_fx_add(cnt, int64_t{1}),
          al_cons(xac_wne_wild_n(arity, {}), acc)
        );
      }
    } else if (al_eq(pk, al_sym("sym")) || al_eq(pk, al_sym("bsym"))) {
      const auto nm = al_string_downcase(al_at_c<1>(p));
      if (al_equal(nm, clow) && (arity == int64_t{0})) {
        if (al_is_pair(acc)) {
          return xac_wne_match_ctor_pats(al_tail(ps), clow, arity, c2a, cap, cnt, acc);
        } else {
          return xac_wne_match_ctor_pats(
            al_tail(ps),
            clow,
            arity,
            c2a,
            cap,
            al_fx_add(cnt, int64_t{1}),
            al_cons(nullptr, acc)
          );
        }
      } else {
        return xac_wne_match_ctor_pats(al_tail(ps), clow, arity, c2a, cap, cnt, acc);
      }
    } else if (al_eq(pk, al_sym("list")) &&
      al_is_pair(al_at_c<1>(p)) &&
      (al_eq(al_at_c<0>(al_head(al_at_c<1>(p))), al_sym("sym")) ||
        al_eq(al_at_c<0>(al_head(al_at_c<1>(p))), al_sym("bsym")))) {
      const auto elems = al_at_c<1>(p);
      const auto cn = al_string_downcase(al_at_c<1>(al_head(elems)));
      const auto fargs = al_tail(elems);
      if (al_equal(cn, "or")) {
        return xac_wne_match_ctor_pats(al_append(fargs, al_tail(ps)), clow, arity, c2a, cap, cnt, acc);
      } else if (al_equal(cn, clow) && (al_len(fargs) == arity)) {
        if ((arity == int64_t{0}) && al_is_pair(acc)) {
          return xac_wne_match_ctor_pats(al_tail(ps), clow, arity, c2a, cap, cnt, acc);
        } else {
          return xac_wne_match_ctor_pats(
            al_tail(ps),
            clow,
            arity,
            c2a,
            cap,
            al_fx_add(cnt, int64_t{1}),
            al_cons(fargs, acc)
          );
        }
      } else {
        return xac_wne_match_ctor_pats(al_tail(ps), clow, arity, c2a, cap, cnt, acc);
      }
    } else {
      return xac_wne_match_ctor_pats(al_tail(ps), clow, arity, c2a, cap, cnt, acc);
    }
  }
}

/// Append spliced rows for each replacement subpattern list in `reps`, tracking row count against `cap`.
// local
[[nodiscard]] AlVal xac_wne_push_spliced(std::vector<std::vector<AlVal>> row, int64_t col, std::vector<std::vector<std::vector<AlVal>>> reps, int64_t cap, int64_t cnt, std::vector<std::vector<std::vector<AlVal>>> acc) {
  if (cnt > cap) {
    return al_sym("overflow");
  } else if (al_list_empty(reps)) {
    return al_cons(cnt, acc);
  } else {
    return xac_wne_push_spliced(
      row,
      col,
      al_tail(reps),
      cap,
      al_fx_add(cnt, int64_t{1}),
      al_cons(xac_wne_splice_col(row, col, al_head(reps), {}), acc)
    );
  }
}

/// Specialize pattern matrix `rows` on column `col` for ADT constructor `(clow, arity)`, returning `'overflow` past `cap` rows.
// local
[[nodiscard]] AlVal xac_wne_spec_ctor(std::vector<std::vector<std::vector<AlVal>>> rows, int64_t col, std::string clow, int64_t arity, AlMap c2a, int64_t cap, int64_t cnt, std::vector<std::vector<std::vector<AlVal>>> acc) {
  if (cnt > cap) {
    return al_sym("overflow");
  } else if (al_list_empty(rows)) {
    return al_reverse(acc);
  } else {
    const auto row = al_head(rows);
    const auto p = xac_wne_row_at(row, col);
    const auto reps = [&]() -> AlVal {
      if (al_is_null(p)) {
        return nullptr;
      } else {
        return xac_wne_match_ctor_pats(
          std::vector<std::vector<AlVal>>{p},
          clow,
          arity,
          c2a,
          cap,
          int64_t{0},
          {}
        );
      }
    }();
    if (al_eq(reps, al_sym("overflow"))) {
      return al_sym("overflow");
    } else {
      const auto pr = xac_wne_push_spliced(row, col, reps, cap, cnt, acc);
      if (al_eq(pr, al_sym("overflow"))) {
        return al_sym("overflow");
      } else {
        return xac_wne_spec_ctor(al_tail(rows), col, clow, arity, c2a, cap, al_head(pr), al_tail(pr));
      }
    }
  }
}

/// True when pattern worklist `ps` (expanding `(or ...)`) matches boolean value `want-t`.
// local
[[nodiscard]] bool xac_wne_match_bool_p(std::vector<std::vector<AlVal>> ps, bool want_t, AlMap c2a) {
  if (al_list_empty(ps)) {
    return false;
  } else {
    const auto p = al_head(ps);
    const auto pk = al_at_c<0>(p);
    if (xac_wne_irrefut_p(p, c2a)) {
      return true;
    } else if (al_eq(pk, al_sym("sym")) || al_eq(pk, al_sym("bsym"))) {
      const auto nm = al_string_downcase(al_at_c<1>(p));
      if (al_truthy((want_t ? (al_equal(nm, "t") || al_equal(nm, "true")) : (al_equal(nm, "nil") || al_equal(nm, "false"))))) {
        return true;
      } else {
        return xac_wne_match_bool_p(al_tail(ps), want_t, c2a);
      }
    } else if (al_eq(pk, al_sym("list")) &&
      al_is_pair(al_at_c<1>(p)) &&
      al_equal(xac_wu_sym_low(al_head(al_at_c<1>(p))), "or")) {
      return xac_wne_match_bool_p(al_append(al_tail(al_at_c<1>(p)), al_tail(ps)), want_t, c2a);
    } else {
      return xac_wne_match_bool_p(al_tail(ps), want_t, c2a);
    }
  }
}

/// Specialize pattern matrix `rows` on column `col` for boolean `want-t`, returning `'overflow` past `cap` rows.
// local
[[nodiscard]] AlVal xac_wne_spec_bool(std::vector<std::vector<std::vector<AlVal>>> rows, int64_t col, bool want_t, AlMap c2a, int64_t cap, int64_t cnt, std::vector<std::vector<std::vector<AlVal>>> acc) {
  if (cnt > cap) {
    return al_sym("overflow");
  } else if (al_list_empty(rows)) {
    return al_reverse(acc);
  } else {
    const auto row = al_head(rows);
    const auto p = xac_wne_row_at(row, col);
    if ((!al_is_null(p)) && xac_wne_match_bool_p(std::vector<std::vector<AlVal>>{p}, want_t, c2a)) {
      return xac_wne_spec_bool(
        al_tail(rows),
        col,
        want_t,
        c2a,
        cap,
        al_fx_add(cnt, int64_t{1}),
        al_cons(xac_wne_splice_col(row, col, {}, {}), acc)
      );
    } else {
      return xac_wne_spec_bool(al_tail(rows), col, want_t, c2a, cap, cnt, acc);
    }
  }
}

/// Return string element at 0-based index `idx` of `xs`, or "".
// local
[[nodiscard]] std::string xac_wne_str_at(std::vector<std::string> xs, int64_t idx) {
  if (al_list_empty(xs)) {
    return "";
  } else if (idx == int64_t{0}) {
    return al_head(xs);
  } else {
    return xac_wne_str_at(al_tail(xs), al_fx_sub(idx, int64_t{1}));
  }
}

/// Replace column `col` in field-type list `fts` with replacement type list `rep`.
// local
[[nodiscard]] std::vector<std::string> xac_wne_splice_fts(std::vector<std::string> fts, int64_t col, std::vector<std::string> rep, std::vector<std::string> acc) {
  if (al_list_empty(fts)) {
    return al_reverse(acc);
  } else if (col == int64_t{0}) {
    return al_append(al_reverse(acc), al_append(rep, al_tail(fts)));
  } else {
    return xac_wne_splice_fts(
      al_tail(fts),
      al_fx_sub(col, int64_t{1}),
      rep,
      al_cons(al_head(fts), acc)
    );
  }
}

/// Check whether all ADT constructors `ctors` are exhausted by `rows` at column `col`, threading work `fuel`.
// local
[[nodiscard]] std::pair<bool, int64_t> xac_wne_ctors_exhaust_p(std::vector<std::vector<AlVal>> ctors, std::vector<std::vector<std::vector<AlVal>>> rows, std::vector<std::string> fts, int64_t col, AlMap adt_m, AlMap c2a, int64_t depth, int64_t fuel) {
  if (al_list_empty(ctors)) {
    return std::pair<bool, int64_t>{true, fuel};
  } else if (fuel <= int64_t{0}) {
    return std::pair<bool, int64_t>{nullptr, int64_t{0}};
  } else {
    const auto cd = al_head(ctors);
    const auto spec = xac_wne_spec_ctor(
      rows,
      col,
      al_at_c<0>(cd),
      al_at_c<2>(cd),
      c2a,
      int64_t{256},
      int64_t{0},
      {}
    );
    if (al_eq(spec, al_sym("overflow")) || (!al_is_pair(spec))) {
      return std::pair<bool, int64_t>{nullptr, al_fx_sub(fuel, int64_t{1})};
    } else {
      const auto fts1 = xac_wne_splice_fts(fts, col, al_at_c<3>(cd), {});
      const auto r1 = xac_wne_rows_exhaust_p(
        spec,
        fts1,
        adt_m,
        c2a,
        al_fx_sub(depth, int64_t{1}),
        al_fx_sub(fuel, int64_t{1})
      );
      if (!al_truthy(al_head(r1))) {
        return r1;
      } else {
        return xac_wne_ctors_exhaust_p(al_tail(ctors), rows, fts, col, adt_m, c2a, depth, al_tail(r1));
      }
    }
  }
}

/// Bounded Maranget matrix exhaustiveness check over unguarded refutable field-pattern rows for one variant,
/// returning `(cons exhausted-p rem-fuel)` capped at 256 rows/step and bounded total work `fuel`.
// local
[[nodiscard]] std::pair<bool, int64_t> xac_wne_rows_exhaust_p(std::vector<std::vector<std::vector<AlVal>>> rows, std::vector<std::string> fts, AlMap adt_m, AlMap c2a, int64_t depth, int64_t fuel) {
  if (al_list_empty(rows)) {
    return std::pair<bool, int64_t>{nullptr, fuel};
  } else if (xac_wne_any_wild_row_p(rows, c2a)) {
    return std::pair<bool, int64_t>{true, fuel};
  } else if ((depth <= int64_t{0}) || (fuel <= int64_t{0})) {
    return std::pair<bool, int64_t>{nullptr, int64_t{0}};
  } else {
    const auto col = xac_wne_first_refut_col(rows, c2a, int64_t{-1});
    if (col < int64_t{0}) {
      return std::pair<bool, int64_t>{true, fuel};
    } else {
      const auto ci = xac_wne_col_info(rows, col, c2a, "", false, false);
      const auto adt = al_at_c<0>(ci);
      const auto hbool = al_at_c<1>(ci);
      const auto hoth = al_at_c<2>(ci);
      const auto ft = xac_wne_str_at(fts, col);
      if (al_truthy(hoth)) {
        return std::pair<bool, int64_t>{nullptr, al_fx_sub(fuel, int64_t{1})};
      } else if ((!(al_equal(adt, ""))) && (!al_truthy(hbool)) && al_equal(ft, adt)) {
        const auto rec = al_map_get_or(adt_m, adt, nullptr);
        if (al_is_null(rec)) {
          return std::pair<bool, int64_t>{nullptr, al_fx_sub(fuel, int64_t{1})};
        } else {
          return xac_wne_ctors_exhaust_p(
            al_at_c<1>(rec),
            rows,
            fts,
            col,
            adt_m,
            c2a,
            depth,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      } else if (al_truthy(hbool) && al_equal(adt, "") && al_equal(ft, "bool")) {
        const auto fts1 = xac_wne_splice_fts(fts, col, {}, {});
        const auto st = xac_wne_spec_bool(rows, col, true, c2a, int64_t{256}, int64_t{0}, {});
        if (al_eq(st, al_sym("overflow"))) {
          return std::pair<bool, int64_t>{nullptr, int64_t{0}};
        } else {
          const auto r1 = xac_wne_rows_exhaust_p(
            st,
            fts1,
            adt_m,
            c2a,
            al_fx_sub(depth, int64_t{1}),
            al_fx_sub(fuel, int64_t{1})
          );
          if (!al_truthy(al_head(r1))) {
            return r1;
          } else {
            const auto sf = xac_wne_spec_bool(rows, col, false, c2a, int64_t{256}, int64_t{0}, {});
            if (al_eq(sf, al_sym("overflow"))) {
              return std::pair<bool, int64_t>{nullptr, int64_t{0}};
            } else {
              return xac_wne_rows_exhaust_p(sf, fts1, adt_m, c2a, al_fx_sub(depth, int64_t{1}), al_tail(r1));
            }
          }
        }
      } else {
        return std::pair<bool, int64_t>{nullptr, al_fx_sub(fuel, int64_t{1})};
      }
    }
  }
}

/// Resolve referenced constructor keys to a single unambiguous lowercased ADT type name, or "".
// local
[[nodiscard]] std::string xac_wne_match_adt(std::vector<std::string> ks, AlMap c2a, std::string cur) {
  if (al_list_empty(ks)) {
    return cur;
  } else {
    const auto tn = al_map_get_or(c2a, al_head(ks), "");
    if (al_equal(tn, "")) {
      return "";
    } else if (al_equal(cur, "")) {
      return xac_wne_match_adt(al_tail(ks), c2a, tn);
    } else if (al_equal(cur, tn)) {
      return xac_wne_match_adt(al_tail(ks), c2a, cur);
    } else {
      return "";
    }
  }
}

/// Filter ADT constructor descriptors `ctors` keeping original names of variants not exhausted by `seen` or `rows-m`.
// local
[[nodiscard]] std::vector<std::string> xac_wne_missing(std::vector<std::vector<AlVal>> ctors, AlMap seen, AlMap rows_m, AlMap adt_m, AlMap c2a, std::vector<std::string> acc) {
  if (al_list_empty(ctors)) {
    return al_reverse(acc);
  } else {
    const auto cd = al_head(ctors);
    const auto clow = al_at_c<0>(cd);
    const auto orig = al_at_c<1>(cd);
    const auto cov = al_or(
      (!(al_is_null(al_get(seen, clow)))),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto rs = al_map_get_or(rows_m, clow, nullptr);
          return al_and(
            al_is_pair(rs),
            [&]() -> AlVal {
              return al_head(xac_wne_rows_exhaust_p(rs, al_at_c<3>(cd), adt_m, c2a, int64_t{8}, int64_t{1024}));
            }
          );
        }();
      }
    );
    return xac_wne_missing(
      al_tail(ctors),
      seen,
      rows_m,
      adt_m,
      c2a,
      al_if(al_truthy(cov), [&]() { return acc; }, [&]() { return al_cons(orig, acc); })
    );
  }
}

/// Push executable bodies of `(case scrut ((d1 ...) body...) ...)` onto the non-exhaustive walk stack without datum lists.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wne_push_case(std::vector<std::vector<AlVal>> cls, std::vector<std::vector<AlVal>> stk) {
  if (al_list_empty(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_eq(al_at_c<0>(cl), al_sym("list")) && al_is_pair(al_at_c<1>(cl))) {
      return xac_wne_push_case(al_tail(cls), al_append(al_tail(al_at_c<1>(cl)), stk));
    } else {
      return xac_wne_push_case(al_tail(cls), stk);
    }
  }
}

/// Walk spanned AST stack checking `(match ...)` forms for non-exhaustive ADT coverage (skipping quoted/decl/case datum bodies).
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wne_walk(std::vector<std::vector<AlVal>> stk, AlMap adt_m, AlMap c2a, std::vector<std::vector<AlVal>> ws) {
  if (al_list_empty(stk)) {
    return al_reverse(ws);
  } else {
    const auto nd = al_head(stk);
    const auto rest = al_tail(stk);
    const auto k = al_at_c<0>(nd);
    if (!(al_eq(k, al_sym("list")))) {
      return xac_wne_walk(rest, adt_m, c2a, ws);
    } else {
      const auto elems = al_at_c<1>(nd);
      const auto h = xac_wu_head(nd);
      if (al_equal(h, "quote") ||
        al_equal(h, "quasiquote") ||
        al_equal(h, "defmacro") ||
        al_equal(h, "type") ||
        al_equal(h, "struct") ||
        al_equal(h, "defstruct") ||
        al_equal(h, "data") ||
        al_equal(h, "newtype") ||
        al_equal(h, "trait") ||
        al_equal(h, "import") ||
        al_equal(h, "export") ||
        al_equal(h, "extern-c") ||
        al_equal(h, "export-c")) {
        return xac_wne_walk(rest, adt_m, c2a, ws);
      } else if (al_equal(h, "case") && al_is_pair(al_tail(elems))) {
        return xac_wne_walk(
          al_cons(al_head(al_tail(elems)), xac_wne_push_case(al_tail(al_tail(elems)), rest)),
          adt_m,
          c2a,
          ws
        );
      } else {
        const auto ws1 = [&]() -> AlVal {
          if (al_equal(h, "match") && al_is_pair(al_tail(elems)) && al_is_pair(al_tail(al_tail(elems)))) {
            const auto sr = xac_wne_scan_arms(al_tail(al_tail(elems)), c2a, false, {}, {}, {});
            const auto tlow = al_if(al_truthy(al_at_c<0>(sr)), [&]() { return ""; }, [&]() { return xac_wne_match_adt(al_map_keys(al_at_c<1>(sr)), c2a, ""); });
            const auto rec = al_if(al_equal(tlow, ""), [&]() { return nullptr; }, [&]() { return al_map_get_or(adt_m, tlow, nullptr); });
            const auto miss = al_if(al_is_null(rec), [&]() { return nullptr; }, [&]() { return xac_wne_missing(al_at_c<1>(rec), al_at_c<2>(sr), al_at_c<3>(sr), adt_m, c2a, {}); });
            if (al_is_pair(miss)) {
              return al_cons(std::vector<AlVal>{
                "non-exhaustive",
                al_at_c<0>(rec),
                al_cat("non-exhaustive match on ", al_at_c<0>(rec), ": missing ", al_string_join(miss, ", ")),
                al_at_c<2>(nd),
                al_at_c<3>(nd),
              }, ws);
            } else {
              return ws;
            }
          } else {
            return ws;
          }
        }();
        return xac_wne_walk(al_append(elems, rest), adt_m, c2a, ws1);
      }
    }
  }
}

/// Run `--warn=non-exhaustive` static ADT match exhaustiveness check on user source `src`.
// effects: !try
[[nodiscard]] std::vector<std::vector<AlVal>> xac_warn_analyze_non_exhaustive(std::string src) {
  const auto pr = al_try([=]() -> AlVal {
    return xa_std_parse_lisp(src);
  });
  if (!(al_eq(al_at_c<0>(pr), al_sym("ok")))) {
    return {};
  } else {
    const auto rtops = al_at_c<1>(pr);
    const auto stops = xac_wu_parse_loop(src, int64_t{0}, al_len(src), int64_t{1}, int64_t{0}, {}, {});
    const auto verified = al_if((al_list_empty(stops) || (!(al_len(stops) == al_len(rtops)))), [&]() { return nullptr; }, [&]() { return xac_wu_filter_parity(stops, rtops, {}); });
    if (al_list_empty(verified)) {
      return {};
    } else {
      const auto adts = xac_wne_collect_adts(verified, {}, {});
      if (al_len(al_head(adts)) == int64_t{0}) {
        return {};
      } else {
        return xac_wne_walk(verified, al_head(adts), al_tail(adts), {});
      }
    }
  }
}

/// Check parameter list `ps` of function `fname` for untyped or explicit `any` parameters (case-insensitive).
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wia_params(std::vector<std::vector<AlVal>> ps, std::string fname, std::vector<std::vector<AlVal>> ws) {
  if (al_list_empty(ps)) {
    return ws;
  } else {
    const auto p = al_head(ps);
    const auto pk = al_at_c<0>(p);
    if (al_eq(pk, al_sym("sym")) || al_eq(pk, al_sym("bsym"))) {
      const auto nm = al_at_c<1>(p);
      const auto low = al_string_downcase(nm);
      if (al_equal(low, "&rest") ||
        al_equal(low, "&optional") ||
        al_equal(low, "&key") ||
        al_equal(low, "&body") ||
        ((al_len(nm) > int64_t{0}) && (al_at_c<0>(nm) == int64_t{95}))) {
        return xac_wia_params(al_tail(ps), fname, ws);
      } else {
        return xac_wia_params(
          al_tail(ps),
          fname,
          al_cons(std::vector<AlVal>{
            "implicit-any",
            nm,
            al_cat("parameter '", nm, "' in '", fname, "' has implicit any type"),
            al_at_c<2>(p),
            al_at_c<3>(p),
          }, ws)
        );
      }
    } else if (al_eq(pk, al_sym("list")) &&
      al_is_pair(al_at_c<1>(p)) &&
      al_is_pair(al_tail(al_at_c<1>(p))) &&
      (al_eq(al_at_c<0>(al_head(al_at_c<1>(p))), al_sym("sym")) ||
        al_eq(al_at_c<0>(al_head(al_at_c<1>(p))), al_sym("bsym")))) {
      const auto nm = al_at_c<1>(al_head(al_at_c<1>(p)));
      const auto ty = al_nth(int64_t{1}, al_at_c<1>(p));
      const auto is_any = al_equal(xac_wu_sym_low(ty), "any");
      return xac_wia_params(
        al_tail(ps),
        fname,
        [&]() -> AlVal {
          if (al_truthy(is_any)) {
            return al_cons(std::vector<AlVal>{
              "implicit-any",
              nm,
              al_cat("parameter '", nm, "' in '", fname, "' has explicit any type"),
              al_at_c<2>(ty),
              al_at_c<3>(ty),
            }, ws);
          } else {
            return ws;
          }
        }()
      );
    } else {
      return xac_wia_params(al_tail(ps), fname, ws);
    }
  }
}

/// Check top-level `def`/`def-` forms (descending into `(module ...)` bodies) for implicit/explicit `any` signatures.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_wia_walk(std::vector<std::vector<AlVal>> forms, std::vector<std::vector<AlVal>> ws) {
  if (al_list_empty(forms)) {
    return al_reverse(ws);
  } else {
    const auto nd = al_head(forms);
    const auto h = xac_wu_head(nd);
    if (al_equal(h, "module") &&
      al_eq(al_at_c<0>(nd), al_sym("list")) &&
      al_is_pair(al_tail(al_at_c<1>(nd)))) {
      return xac_wia_walk(al_append(al_tail(al_tail(al_at_c<1>(nd))), al_tail(forms)), ws);
    } else if ((al_equal(h, "def") || al_equal(h, "def-")) &&
      al_eq(al_at_c<0>(nd), al_sym("list")) &&
      al_is_pair(al_tail(al_at_c<1>(nd))) &&
      al_is_pair(al_tail(al_tail(al_at_c<1>(nd)))) &&
      al_is_pair(al_tail(al_tail(al_tail(al_at_c<1>(nd)))))) {
      const auto elems = al_at_c<1>(nd);
      const auto nm_nd = al_nth(int64_t{1}, elems);
      const auto fname = [&]() -> AlVal {
        if (al_eq(al_at_c<0>(nm_nd), al_sym("sym")) || al_eq(al_at_c<0>(nm_nd), al_sym("bsym"))) {
          return al_at_c<1>(nm_nd);
        } else if (al_eq(al_at_c<0>(nm_nd), al_sym("list")) &&
          al_is_pair(al_at_c<1>(nm_nd)) &&
          (al_eq(al_at_c<0>(al_head(al_at_c<1>(nm_nd))), al_sym("sym")) ||
            al_eq(al_at_c<0>(al_head(al_at_c<1>(nm_nd))), al_sym("bsym")))) {
          return al_at_c<1>(al_head(al_at_c<1>(nm_nd)));
        } else {
          return "";
        }
      }();
      const auto p_nd = al_nth(int64_t{2}, elems);
      const auto after = al_tail(al_tail(al_tail(elems)));
      if (al_equal(fname, "") ||
        (al_at_c<0>(fname) == int64_t{95}) ||
        (!(al_eq(al_at_c<0>(p_nd), al_sym("list"))))) {
        return xac_wia_walk(al_tail(forms), ws);
      } else {
        const auto ws1 = xac_wia_params(al_at_c<1>(p_nd), fname, ws);
        const auto has_arrow = (al_is_pair(after) &&
          al_is_pair(al_tail(after)) &&
          al_equal(xac_wu_sym_low(al_head(after)), "->"));
        const auto ret_any = al_and(
          has_arrow,
          [&]() -> AlVal {
            return al_equal(xac_wu_sym_low(al_nth(int64_t{1}, after)), "any");
          }
        );
        const auto ws2 = [&]() -> AlVal {
          if (!al_truthy(has_arrow)) {
            return al_cons(std::vector<AlVal>{
              "implicit-any",
              fname,
              al_cat("function '", fname, "' omits return type annotation (implicit any)"),
              al_at_c<2>(nd),
              al_at_c<3>(nd),
            }, ws1);
          } else if (al_truthy(ret_any)) {
            return al_cons(std::vector<AlVal>{
              "implicit-any",
              fname,
              al_cat("function '", fname, "' returns explicit any"),
              al_at_c<2>(al_nth(int64_t{1}, after)),
              al_at_c<3>(al_nth(int64_t{1}, after)),
            }, ws1);
          } else {
            return ws1;
          }
        }();
        return xac_wia_walk(al_tail(forms), ws2);
      }
    } else {
      return xac_wia_walk(al_tail(forms), ws);
    }
  }
}

/// Run `--warn=implicit-any` static check on user source `src` with fail-closed `xa-std-parse-lisp` parity checking.
// effects: !try
[[nodiscard]] std::vector<std::vector<AlVal>> xac_warn_analyze_implicit_any(std::string src) {
  const auto pr = al_try([=]() -> AlVal {
    return xa_std_parse_lisp(src);
  });
  if (!(al_eq(al_at_c<0>(pr), al_sym("ok")))) {
    return {};
  } else {
    const auto rtops = al_at_c<1>(pr);
    const auto stops = xac_wu_parse_loop(src, int64_t{0}, al_len(src), int64_t{1}, int64_t{0}, {}, {});
    const auto verified = al_if((al_list_empty(stops) || (!(al_len(stops) == al_len(rtops)))), [&]() { return nullptr; }, [&]() { return xac_wu_filter_parity(stops, rtops, {}); });
    if (al_list_empty(verified)) {
      return {};
    } else {
      return xac_wia_walk(verified, {});
    }
  }
}

