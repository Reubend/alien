// [Alien pure view (cpp) | 80 fns, 10 structs | 11 effectful]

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

template <typename M = void>
struct AlPid {
  int64_t id{};
  AlPid() = default;
  AlPid(int64_t v) : id(v) {}
  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>
  AlPid(const AlPid<U>& o) : id(o.id) {}
  operator int64_t() const { return id; }
  bool operator==(const AlPid&) const = default;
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
template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) * AlVal(b); }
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
template <typename T> inline bool al_is_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }
  else if constexpr (requires { x.is_int(); }) return x.is_int();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }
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
template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    for (const auto& e : xs) { if (al_equal(x, e)) return true; }
    return false;
  } else { (void)x; (void)xs; return false; }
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
template <typename M, typename K> inline bool al_has(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {
    return m.find(static_cast<typename DM::key_type>(k)) != m.end();
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);
    return false;
  } else { (void)m; (void)k; return false; }
}
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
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
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlPid<> al_self() { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }

namespace acr_quic_tx {

// export: qgso, make-qgso, qgso-ok, qgso-gro, qgso-bursts, qgso-pkts, qgso-with-ok, qgso-with-gro, tx-gso-send, gro-drain, qkeyup, make-qkeyup, qkeyup-tx-sec, qkeyup-rx-sec, qkeyup-tx-phase, qkeyup-rx-phase, qkeyup-updates, qkeyup-first-tx-pn, qkeyup-first-rx-pn, qkeyup-prev-rx-key, qkeyup-prev-rx-iv, qkeyup-tx-pkts, qkeyup-rx-fails, qkeyup-integ-limit, qkeyup-conf-limit, qkeyup-with-tx-pkts, qkeyup-with-integ-limit, qkeyup-with-conf-limit, kuopenres, kuopenres-status, kuopenres-pn, kuopenres-payload, kuopenres-b0, kuopenres-ku, kuopenres-rx-key, kuopenres-rx-iv, kuopenres-rotate-tx, ku-empty, ku-init, ku-can-initiate, ku-derive-key-iv, ku-rotate-tx, ku-inc-tx-pkts, ku-clear-prev, ku-precompute-next-rx, ku-unprotect-1rtt, ku-unprotect-1rtt-cached, qslotku, qslotku-tx-phase, qslotku-rx-phase, qslotku-updates, qslotku-first-tx-pn, qslotku-first-rx-pn, qslotku-tx-pkts, qslotku-rx-fails, qslotku-integ-limit, qslotku-conf-limit, qslotku-with-tx-pkts, qslotku-with-integ-limit, qslotku-with-conf-limit, skuopenres, skuopenres-status, skuopenres-pn, skuopenres-payload, skuopenres-b0, skuopenres-ku, skuopenres-rotate-tx, sku-empty, sku-init, sku-live-p, sku-can-initiate, sku-clear-prev!, sku-rotate-tx!, sku-inc-tx-pkts, sku-unprotect-1rtt, sku-commit-rx!, sku-protect-1rtt, sku-mig-finish-probe, sku-wipe!, hsstepres, hsstepres-err, hsstepres-reason, hsstepres-hs, hsstepres-flow, hsstepres-c0, hsstepres-c1, hsstepres-hs-tx, hsstepres-hs-rx, hsstepres-ap-tx, hsstepres-ap-rx, hsstepres-est, hsstepres-discard, hs-step-msg, streampartres, streampartres-err, streampartres-msg, streampartres-streams, streampartres-new, streampartres-flow, stream-part-check, mig-build-probe, ack-fold, stream-gc-ready, rxpull, rxpull-data, rxpull-rest, rxpull-rest-len, rxpull-fin, pull-rx-chunks, stream-append-tx, stream-reset-tx, fillstep, fillstep-ok, fillstep-st, fillstep-fl, fillstep-off, fillstep-data, fillstep-fin, fillstep-used, fillstep-more, fill-one-stream, split-send-chunks, pto-deadline-val, chunk-dgrams, recv-dgram-batch, stop-reader-generic, close-after-reader-generic, kill-all-generic, close-all-generic, app-frame-room, ku-next-deadline, close-space-idx, mig-finish-probe, protect-space-pkt, bind-any-udp, initial-secrets-raw, conn-idle-expired, pid-alive-p

// namespace net = acr_net  (import acr_net)
// namespace tls = acr_tls  (import acr_tls)
// namespace sup = acr_supervisor  (import acr_supervisor)
// namespace w = acr_quic_wire  (import acr_quic_wire)
// namespace qc = acr_quic_crypto  (import acr_quic_crypto)
// namespace qcc = acr_quic_cc  (import acr_quic_cc)
// namespace tc = acr_tls_crypto  (import acr_tls_crypto)

/// Per-connection UDP GSO/GRO runtime state and transmit telemetry.
struct QGso {
  bool ok;
  bool gro;
  int64_t bursts;
  int64_t pkts;
};

[[nodiscard]] inline QGso make_qgso(bool ok, bool gro, int64_t bursts, int64_t pkts) {
  return QGso{std::move(ok), std::move(gro), std::move(bursts), std::move(pkts)};
}

/// Per-connection 1-RTT Key Update secrets, phase bits, previous read keys, and AEAD limit counters.
struct QKeyUp {
  std::string tx_sec;
  std::string rx_sec;
  int64_t tx_phase;
  int64_t rx_phase;
  int64_t updates;
  int64_t first_tx_pn;
  int64_t first_rx_pn;
  std::string prev_rx_key;
  std::string prev_rx_iv;
  int64_t tx_pkts;
  int64_t rx_fails;
  int64_t integ_limit;
  int64_t conf_limit;
};

[[nodiscard]] inline QKeyUp make_qkeyup(std::string tx_sec, std::string rx_sec, int64_t tx_phase, int64_t rx_phase, int64_t updates, int64_t first_tx_pn, int64_t first_rx_pn, std::string prev_rx_key, std::string prev_rx_iv, int64_t tx_pkts, int64_t rx_fails, int64_t integ_limit, int64_t conf_limit) {
  return QKeyUp{std::move(tx_sec), std::move(rx_sec), std::move(tx_phase), std::move(rx_phase), std::move(updates), std::move(first_tx_pn), std::move(first_rx_pn), std::move(prev_rx_key), std::move(prev_rx_iv), std::move(tx_pkts), std::move(rx_fails), std::move(integ_limit), std::move(conf_limit)};
}

/// Outcome of 1-RTT short-header unprotect: status 0 auth failure, 1 current/prev phase ok, 2 key update committed.
struct KuOpenRes {
  int64_t status;
  int64_t pn;
  std::string payload;
  int64_t b0;
  QKeyUp ku;
  std::string rx_key;
  std::string rx_iv;
  bool rotate_tx;
};

[[nodiscard]] inline KuOpenRes make_kuopenres(int64_t status, int64_t pn, std::string payload, int64_t b0, QKeyUp ku, std::string rx_key, std::string rx_iv, bool rotate_tx) {
  return KuOpenRes{std::move(status), std::move(pn), std::move(payload), std::move(b0), std::move(ku), std::move(rx_key), std::move(rx_iv), std::move(rotate_tx)};
}

/// Live 1-RTT connection key state backed by non-moving wipeable SecretSlots (zero GC traffic secrets/keys).
struct QSlotKu {
  int64_t cipher;
  int64_t tx_sec_sl;
  int64_t rx_sec_sl;
  int64_t tx_phase;
  int64_t rx_phase;
  int64_t updates;
  int64_t first_tx_pn;
  int64_t first_rx_pn;
  int64_t tx_key_sl;
  std::string tx_iv;
  int64_t tx_hp_sl;
  std::string tx_hp;
  int64_t rx_key_sl;
  std::string rx_iv;
  int64_t rx_hp_sl;
  std::string rx_hp;
  int64_t prev_rx_key_sl;
  std::string prev_rx_iv;
  int64_t next_rx_sec_sl;
  int64_t next_rx_key_sl;
  std::string next_rx_iv;
  int64_t tx_pkts;
  int64_t rx_fails;
  int64_t integ_limit;
  int64_t conf_limit;
};

[[nodiscard]] inline QSlotKu make_qslotku(int64_t cipher, int64_t tx_sec_sl, int64_t rx_sec_sl, int64_t tx_phase, int64_t rx_phase, int64_t updates, int64_t first_tx_pn, int64_t first_rx_pn, int64_t tx_key_sl, std::string tx_iv, int64_t tx_hp_sl, std::string tx_hp, int64_t rx_key_sl, std::string rx_iv, int64_t rx_hp_sl, std::string rx_hp, int64_t prev_rx_key_sl, std::string prev_rx_iv, int64_t next_rx_sec_sl, int64_t next_rx_key_sl, std::string next_rx_iv, int64_t tx_pkts, int64_t rx_fails, int64_t integ_limit, int64_t conf_limit) {
  return QSlotKu{std::move(cipher), std::move(tx_sec_sl), std::move(rx_sec_sl), std::move(tx_phase), std::move(rx_phase), std::move(updates), std::move(first_tx_pn), std::move(first_rx_pn), std::move(tx_key_sl), std::move(tx_iv), std::move(tx_hp_sl), std::move(tx_hp), std::move(rx_key_sl), std::move(rx_iv), std::move(rx_hp_sl), std::move(rx_hp), std::move(prev_rx_key_sl), std::move(prev_rx_iv), std::move(next_rx_sec_sl), std::move(next_rx_key_sl), std::move(next_rx_iv), std::move(tx_pkts), std::move(rx_fails), std::move(integ_limit), std::move(conf_limit)};
}

/// Outcome of 1-RTT SecretSlot unprotect: status 0 auth fail, 1 cur/prev ok, 2 candidate KU authenticated.
struct SkuOpenRes {
  int64_t status;
  int64_t pn;
  std::string payload;
  int64_t b0;
  QSlotKu ku;
  bool rotate_tx;
};

[[nodiscard]] inline SkuOpenRes make_skuopenres(int64_t status, int64_t pn, std::string payload, int64_t b0, QSlotKu ku, bool rotate_tx) {
  return SkuOpenRes{std::move(status), std::move(pn), std::move(payload), std::move(b0), std::move(ku), std::move(rotate_tx)};
}

/// Outcome of processing one TLS 1.3 handshake message inside QUIC CRYPTO frames.
struct HsStepRes {
  int64_t err;
  std::string reason;
  w::Qhs hs;
  w::Qflow flow;
  std::string c0;
  std::string c1;
  std::string hs_tx;
  std::string hs_rx;
  std::string ap_tx;
  std::string ap_rx;
  bool est;
  int64_t discard;
};

[[nodiscard]] inline HsStepRes make_hsstepres(int64_t err, std::string reason, w::Qhs hs, w::Qflow flow, std::string c0, std::string c1, std::string hs_tx, std::string hs_rx, std::string ap_tx, std::string ap_rx, bool est, int64_t discard) {
  return HsStepRes{std::move(err), std::move(reason), std::move(hs), std::move(flow), std::move(c0), std::move(c1), std::move(hs_tx), std::move(hs_rx), std::move(ap_tx), std::move(ap_rx), std::move(est), std::move(discard)};
}

/// Result of validating a receive- or send-side stream frame and opening implicit peer streams.
struct StreamPartRes {
  int64_t err;
  std::string msg;
  std::unordered_map<int64_t, w::Qstream> streams;
  std::vector<int64_t> new_;
  w::Qflow flow;
};

[[nodiscard]] inline StreamPartRes make_streampartres(int64_t err, std::string msg, std::unordered_map<int64_t, w::Qstream> streams, std::vector<int64_t> new_, w::Qflow flow) {
  return StreamPartRes{std::move(err), std::move(msg), std::move(streams), std::move(new_), std::move(flow)};
}

/// Result of pulling up to max-bytes of ready stream chunks (fitting within the 4 KiB actor message slab).
struct RxPull {
  std::string data;
  std::vector<std::string> rest;
  int64_t rest_len;
  bool fin;
};

[[nodiscard]] inline RxPull make_rxpull(std::string data, std::vector<std::string> rest, int64_t rest_len, bool fin) {
  return RxPull{std::move(data), std::move(rest), std::move(rest_len), std::move(fin)};
}

/// Bytes taken off the front of a send queue and the queue (head, pos, q, rq) left behind.
struct TxTake {
  std::string data;
  std::string head;
  int64_t pos;
  std::vector<std::string> q;
  std::vector<std::string> rq;
};

[[nodiscard]] inline TxTake make_txtake(std::string data, std::string head, int64_t pos, std::vector<std::string> q, std::vector<std::string> rq) {
  return TxTake{std::move(data), std::move(head), std::move(pos), std::move(q), std::move(rq)};
}

/// Result of carving one STREAM frame payload out of a stream within room and flow credit.
struct FillStep {
  bool ok;
  w::Qstream st;
  w::Qflow fl;
  int64_t off;
  std::string data;
  bool fin;
  int64_t used;
  bool more;
};

[[nodiscard]] inline FillStep make_fillstep(bool ok, w::Qstream st, w::Qflow fl, int64_t off, std::string data, bool fin, int64_t used, bool more) {
  return FillStep{std::move(ok), std::move(st), std::move(fl), std::move(off), std::move(data), std::move(fin), std::move(used), std::move(more)};
}

/// True when a negative sendmsg(UDP_SEGMENT) errno indicates unsupported GSO on this host/kernel/QEMU.
// local
[[nodiscard]] bool gso_unsupported_errno(int64_t rc) {
  return ((rc == int64_t{-92}) ||
    (rc == int64_t{-5}) ||
    (rc == int64_t{-22}) ||
    (rc == int64_t{-38}) ||
    (rc == int64_t{-95}));
}

/// Take a maximal prefix of pkts suitable for one UDP_SEGMENT GSO sendmsg: up to 48 packets and
/// 60 KiB where all leading packets have length seg and an optional trailing packet has length <= seg.
// local
[[nodiscard]] std::pair<std::vector<std::string>, std::vector<std::string>> take_gso_run(std::vector<std::string> pkts, int64_t seg, int64_t tot, int64_t cnt, std::vector<std::string> acc) {
  if (al_list_empty(pkts) || (cnt >= int64_t{48})) {
    return std::pair<std::vector<std::string>, std::vector<std::string>>{al_reverse(acc), pkts};
  } else {
    const auto p = al_head(pkts);
    const auto n = al_len(p);
    if ((n <= int64_t{0}) || (al_fx_add(tot, n) > int64_t{60000})) {
      return std::pair<std::vector<std::string>, std::vector<std::string>>{al_reverse(acc), pkts};
    } else if (n == seg) {
      return take_gso_run(
        al_tail(pkts),
        seg,
        al_fx_add(tot, n),
        al_fx_add(cnt, int64_t{1}),
        al_cons(p, acc)
      );
    } else if (n < seg) {
      return std::pair<std::vector<std::string>, std::vector<std::string>>{al_reverse(al_cons(p, acc)), al_tail(pkts)};
    } else {
      return std::pair<std::vector<std::string>, std::vector<std::string>>{al_reverse(acc), pkts};
    }
  }
}

/// Transmit forward-ordered pkts via UDP_SEGMENT GSO bursts where eligible, falling back transparently
/// to sendmmsg on unsupported kernels or non-GSO runs; returns updated QGso telemetry.
// local
// effects: !io
[[nodiscard]] QGso tx_gso_loop(int64_t fd, std::string ip, int64_t port, std::vector<std::string> pkts, QGso g) {
  if (al_list_empty(pkts)) {
    return g;
  } else if (al_list_empty(al_tail(pkts))) {
    (void)(net::acr_udp_send_to_opt(fd, ip, port, al_head(pkts), int64_t{0}));
    return g;
  } else if (!al_truthy(g.ok)) {
    (void)(net::udp_send_batch(fd, ip, port, pkts, int64_t{0}));
    return g;
  } else {
    const auto seg = al_len(al_head(pkts));
    const auto run = al_if((seg > int64_t{0}), [&]() { return take_gso_run(pkts, seg, int64_t{0}, int64_t{0}, {}); }, [&]() { return al_cons(nullptr, pkts); });
    const auto grp = al_head(run);
    const auto rest = al_tail(run);
    const auto cnt = al_len(grp);
    if (cnt < int64_t{2}) {
      (void)(net::acr_udp_send_to_opt(fd, ip, port, al_head(pkts), int64_t{0}));
      return tx_gso_loop(fd, ip, port, al_tail(pkts), g);
    } else {
      const auto rc = net::acr_udp_send_gso(fd, ip, port, al_bytes_concat(grp), seg, int64_t{0});
      if (rc >= int64_t{0}) {
        return tx_gso_loop(
          fd,
          ip,
          port,
          rest,
          make_qgso(true, g.gro, al_fx_add(g.bursts, int64_t{1}), al_fx_add(g.pkts, cnt))
        );
      } else if (gso_unsupported_errno(rc)) {
        (void)(net::udp_send_batch(fd, ip, port, pkts, int64_t{0}));
        return qgso_with_ok(g, nullptr);
      } else {
        (void)(net::udp_send_batch(fd, ip, port, pkts, int64_t{0}));
        return g;
      }
    }
  }
}

/// Transmit a reversed packet list acc to ip:port using GSO coalescing with sendmmsg/sendto fallback.
// effects: !io
[[nodiscard]] QGso tx_gso_send(int64_t fd, std::string ip, int64_t port, std::vector<std::string> acc, QGso g) {
  if (al_list_empty(acc)) {
    return g;
  } else if (al_list_empty(al_tail(acc))) {
    (void)(net::acr_udp_send_to_opt(fd, ip, port, al_head(acc), int64_t{0}));
    return g;
  } else {
    return tx_gso_loop(fd, ip, port, al_reverse(acc), g);
  }
}

/// Non-blocking drain of up to n additional ready UDP datagrams on a GRO socket.
// effects: !io
[[nodiscard]] std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>> gro_drain(int64_t fd, int64_t n, std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>> acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    const auto more = net::acr_udp_recv_gro(fd, int64_t{65535}, int64_t{0});
    if (al_is_null(more)) {
      return acc;
    } else {
      return gro_drain(fd, al_fx_sub(n, int64_t{1}), al_append(acc, more));
    }
  }
}

/// Empty Key Update state before 1-RTT keys are installed.
[[nodiscard]] QKeyUp ku_empty() {
  return make_qkeyup(
    "",
    "",
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{-1},
    int64_t{0},
    "",
    "",
    int64_t{0},
    int64_t{0},
    int64_t{4503599627370496LL},
    int64_t{8388608}
  );
}

/// Initialize 1-RTT Key Update state from the initial application traffic secrets and negotiated cipher.
[[nodiscard]] QKeyUp ku_init(int64_t cipher, std::string tx_sec, std::string rx_sec) {
  return make_qkeyup(
    tx_sec,
    rx_sec,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    "",
    "",
    int64_t{0},
    int64_t{0},
    qc::quic_aead_integ_limit(cipher),
    qc::quic_aead_conf_limit(cipher)
  );
}

/// True when this endpoint is permitted to initiate a Key Update (RFC 9001 Section 6.2): no local update
/// is still awaiting peer confirmation and at least one packet from the current phase was acknowledged.
[[nodiscard]] bool ku_can_initiate(QKeyUp ku, int64_t largest_acked) {
  return (al_truthy(qc::quic_secret_len_ok(ku.tx_sec)) &&
    (ku.tx_phase == ku.rx_phase) &&
    (ku.first_tx_pn >= int64_t{0}) &&
    (largest_acked >= ku.first_tx_pn));
}

/// Discard previous-phase 1-RTT receive keys once the 3-PTO reordering window expires (RFC 9001 Section 6.5).
[[nodiscard]] QKeyUp ku_clear_prev(QKeyUp ku) {
  if (al_len(ku.prev_rx_key) == int64_t{0}) {
    return ku;
  } else {
    return qkeyup_with_prev_rx_iv(qkeyup_with_prev_rx_key(ku, ""), "");
  }
}

/// Derive (key . iv) for a rotated 1-RTT application secret under its hash (HKDF-SHA384 for a 48-byte
/// TLS_AES_256_GCM_SHA384 secret, else HKDF-SHA256); the header protection key never changes.
[[nodiscard]] std::pair<std::string, std::string> ku_derive_key_iv(int64_t cipher, std::string sec) {
  return std::pair<std::string, std::string>{qc::quic_hkdf_label(sec, "quic key", qc::quic_key_len(cipher)), qc::quic_hkdf_label(sec, "quic iv", int64_t{12})};
}

/// Advance local 1-RTT write keys to the next key phase, returning (updated-ku . (new-key . new-iv)).
[[nodiscard]] std::pair<QKeyUp, std::pair<std::string, std::string>> ku_rotate_tx(QKeyUp ku, int64_t cipher, int64_t next_pn) {
  const auto ns = qc::quic_next_app_secret(ku.tx_sec);
  const auto kv = ku_derive_key_iv(cipher, ns);
  const auto np = (ku.tx_phase ^ int64_t{1});
  const auto ku2 = make_qkeyup(
    ns,
    ku.rx_sec,
    np,
    ku.rx_phase,
    ku.updates,
    next_pn,
    ku.first_rx_pn,
    ku.prev_rx_key,
    ku.prev_rx_iv,
    int64_t{0},
    ku.rx_fails,
    ku.integ_limit,
    ku.conf_limit
  );
  return std::pair<QKeyUp, std::pair<std::string, std::string>>{ku2, kv};
}

/// Increment the count of packets encrypted under the current 1-RTT write key.
[[nodiscard]] QKeyUp ku_inc_tx_pkts(QKeyUp ku) {
  return qkeyup_with_tx_pkts(ku, al_fx_add(ku.tx_pkts, int64_t{1}));
}

/// Record one 1-RTT AEAD authentication failure without mutating any key material or phase state.
// local
[[nodiscard]] KuOpenRes ku_fail(QKeyUp ku) {
  return make_kuopenres(
    int64_t{0},
    int64_t{-1},
    "",
    int64_t{0},
    qkeyup_with_rx_fails(ku, al_fx_add(ku.rx_fails, int64_t{1})),
    "",
    "",
    nullptr
  );
}

/// Pre-derive the next-phase 1-RTT receive (secret . (key . iv)) once per epoch so forged flipped-phase packets do 0 HKDF work.
[[nodiscard]] std::pair<std::string, std::pair<std::string, std::string>> ku_precompute_next_rx(int64_t cipher, std::string rx_sec) {
  if (!al_truthy(qc::quic_secret_len_ok(rx_sec))) {
    return std::pair<std::string, std::pair<std::string, std::string>>{"", al_cons("", "")};
  } else {
    const auto ns = qc::quic_next_app_secret(rx_sec);
    const auto kv = ku_derive_key_iv(cipher, ns);
    return std::pair<std::string, std::pair<std::string, std::string>>{ns, kv};
  }
}

/// Unprotect a 1-RTT short header packet with RFC 9001 Section 6 Key Update and Section 6.4 out-of-order
/// previous-phase key retention; AEAD authentication MUST succeed before any key update is committed.
/// Uses precomputed next-phase (n-sec, n-key, n-iv) when provided so unauthenticated packets never trigger HKDF.
[[nodiscard]] KuOpenRes ku_unprotect_1rtt_cached(QKeyUp ku, int64_t cipher, std::string pkt, int64_t pnoff, int64_t end, std::string cur_key, std::string cur_iv, std::string hp, int64_t largest, std::string n_sec, std::string n_key, std::string n_iv) {
  const auto u = qc::unmask_short_cipher(cipher, pkt, pnoff, end, hp, largest);
  if (al_is_null(u)) {
    return ku_fail(ku);
  } else {
    const auto pn = qc::unmaskedshort_pn(u);
    const auto b0 = qc::unmaskedshort_b0(u);
    const auto kp = (al_shr(b0, int64_t{2}) & int64_t{1});
    const auto rxp = ku.rx_phase;
    if (kp == rxp) {
      const auto pt = qc::open_short_unmasked(cipher, pkt, u, end, cur_key, cur_iv);
      if (al_is_null(pt)) {
        return ku_fail(ku);
      } else {
        const auto ku2 = al_if((pn < ku.first_rx_pn), [&]() { return qkeyup_with_first_rx_pn(ku, pn); }, [&]() { return ku; });
        return make_kuopenres(int64_t{1}, pn, pt, b0, ku2, "", "", nullptr);
      }
    } else if (pn < ku.first_rx_pn) {
      if (al_len(ku.prev_rx_key) > int64_t{0}) {
        const auto pt = qc::open_short_unmasked(cipher, pkt, u, end, ku.prev_rx_key, ku.prev_rx_iv);
        if (al_is_null(pt)) {
          return ku_fail(ku);
        } else {
          return make_kuopenres(int64_t{1}, pn, pt, b0, ku, "", "", nullptr);
        }
      } else {
        return ku_fail(ku);
      }
    } else if (!al_truthy(qc::quic_secret_len_ok(ku.rx_sec))) {
      return ku_fail(ku);
    } else {
      const auto use_cache = ((al_len(n_sec) > int64_t{0}) &&
        (al_len(n_key) > int64_t{0}) &&
        (al_len(n_iv) > int64_t{0}));
      const auto ns = al_if(al_truthy(use_cache), [&]() { return n_sec; }, [&]() { return qc::quic_next_app_secret(ku.rx_sec); });
      const auto nk = al_if(al_truthy(use_cache), [&]() { return n_key; }, [&]() { return al_head(ku_derive_key_iv(cipher, ns)); });
      const auto niv = al_if(al_truthy(use_cache), [&]() { return n_iv; }, [&]() { return al_tail(ku_derive_key_iv(cipher, ns)); });
      const auto pt = qc::open_short_unmasked(cipher, pkt, u, end, nk, niv);
      if (al_is_null(pt)) {
        return ku_fail(ku);
      } else {
        const auto rot_tx = (!(ku.tx_phase == kp));
        const auto ku2 = make_qkeyup(
          ku.tx_sec,
          ns,
          ku.tx_phase,
          kp,
          al_fx_add(ku.updates, int64_t{1}),
          ku.first_tx_pn,
          pn,
          cur_key,
          cur_iv,
          ku.tx_pkts,
          ku.rx_fails,
          ku.integ_limit,
          ku.conf_limit
        );
        return make_kuopenres(int64_t{2}, pn, pt, b0, ku2, nk, niv, rot_tx);
      }
    }
  }
}

/// Unprotect a 1-RTT short header packet without a precomputed next-phase key cache (derives on demand).
[[nodiscard]] KuOpenRes ku_unprotect_1rtt(QKeyUp ku, int64_t cipher, std::string pkt, int64_t pnoff, int64_t end, std::string cur_key, std::string cur_iv, std::string hp, int64_t largest) {
  return ku_unprotect_1rtt_cached(
    ku,
    cipher,
    pkt,
    pnoff,
    end,
    cur_key,
    cur_iv,
    hp,
    largest,
    "",
    "",
    ""
  );
}

/// RFC 8446 / 9001 HkdfLabel wire encoding for secret-slot-hkdf-expand / -iv12.
// local
[[nodiscard]] std::string sku_hkdf_info(int64_t out_len, std::string label) {
  const auto full = al_cat("tls13 ", label);
  return al_cat(al_bytes_byte((al_shr(out_len, int64_t{8}) & int64_t{255})), al_bytes_byte((out_len & int64_t{255})), al_bytes_byte(al_len(full)), full, al_bytes_byte(int64_t{0}));
}

/// Hash algorithm ID (1=SHA-256, 2=SHA-384) and secret length (32/48) for cipher.
// local
[[nodiscard]] int64_t sku_halg(int64_t cipher) {
  if (cipher == qc::cipher_aes_256_gcm()) {
    return int64_t{2};
  } else {
    return int64_t{1};
  }
}

/// Secret length in bytes (48 for AES-256-GCM-SHA384, 32 otherwise).
// local
[[nodiscard]] int64_t sku_seclen(int64_t cipher) {
  if (cipher == qc::cipher_aes_256_gcm()) {
    return int64_t{48};
  } else {
    return int64_t{32};
  }
}

/// Wipe a SecretSlot handle if positive and live.
// local
[[nodiscard]] bool wipe_if(int64_t h) {
  if ((h > int64_t{0}) && al_truthy(secret_slot_live_p(h))) {
    return al_truthy(secret_slot_wipe_bang(h));
  } else {
    return false;
  }
}

/// Empty SecretSlot 1-RTT key state prior to handshake completion.
[[nodiscard]] QSlotKu sku_empty() {
  return make_qslotku(
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{-1},
    int64_t{0},
    int64_t{0},
    "",
    int64_t{0},
    "",
    int64_t{0},
    "",
    int64_t{0},
    "",
    int64_t{0},
    "",
    int64_t{0},
    int64_t{0},
    "",
    int64_t{0},
    int64_t{0},
    int64_t{4503599627370496LL},
    int64_t{8388608}
  );
}

/// True iff live 1-RTT TX and RX AEAD SecretSlots are installed.
[[nodiscard]] bool sku_live_p(QSlotKu sk) {
  return ((sk.tx_key_sl > int64_t{0}) &&
    al_truthy(secret_slot_live_p(sk.tx_key_sl)) &&
    (sk.rx_key_sl > int64_t{0}) &&
    al_truthy(secret_slot_live_p(sk.rx_key_sl)));
}

/// Initialize QSlotKu from initial 1-RTT application traffic secrets, moving all keys/secrets into SecretSlots
/// and precomputing the next RX key phase directly SecretSlot -> SecretSlot.
[[nodiscard]] QSlotKu sku_init(int64_t cipher, std::string tx_sec, std::string rx_sec) {
  const auto halg = ((al_len(rx_sec) == int64_t{48}) ? int64_t{2} : int64_t{1});
  const auto hl = al_len(rx_sec);
  const auto kl = qc::quic_key_len(cipher);
  const auto t_ss = secret_slot_from_bytes(tx_sec);
  const auto r_ss = secret_slot_from_bytes(rx_sec);
  const auto t_ks = secret_slot_hkdf_expand(halg, t_ss, sku_hkdf_info(kl, "quic key"), kl);
  const auto t_iv = secret_slot_hkdf_iv12(halg, t_ss, sku_hkdf_info(int64_t{12}, "quic iv"));
  const auto r_ks = secret_slot_hkdf_expand(halg, r_ss, sku_hkdf_info(kl, "quic key"), kl);
  const auto r_iv = secret_slot_hkdf_iv12(halg, r_ss, sku_hkdf_info(int64_t{12}, "quic iv"));
  const auto aes128 = (cipher == qc::cipher_aes_128_gcm());
  const auto t_hps = al_if(al_truthy(aes128), [&]() { return secret_slot_hkdf_expand(halg, t_ss, sku_hkdf_info(int64_t{16}, "quic hp"), int64_t{16}); }, [&]() { return int64_t{0}; });
  const auto t_hp = al_if(al_truthy(aes128), [&]() { return ""; }, [&]() { return qc::quic_hkdf_label(tx_sec, "quic hp", kl); });
  const auto r_hps = al_if(al_truthy(aes128), [&]() { return secret_slot_hkdf_expand(halg, r_ss, sku_hkdf_info(int64_t{16}, "quic hp"), int64_t{16}); }, [&]() { return int64_t{0}; });
  const auto r_hp = al_if(al_truthy(aes128), [&]() { return ""; }, [&]() { return qc::quic_hkdf_label(rx_sec, "quic hp", kl); });
  const auto nr_ss = secret_slot_hkdf_expand(halg, r_ss, sku_hkdf_info(hl, "quic ku"), hl);
  const auto nr_ks = secret_slot_hkdf_expand(halg, nr_ss, sku_hkdf_info(kl, "quic key"), kl);
  const auto nr_iv = secret_slot_hkdf_iv12(halg, nr_ss, sku_hkdf_info(int64_t{12}, "quic iv"));
  return make_qslotku(
    cipher,
    t_ss,
    r_ss,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    t_ks,
    t_iv,
    t_hps,
    t_hp,
    r_ks,
    r_iv,
    r_hps,
    r_hp,
    int64_t{0},
    "",
    nr_ss,
    nr_ks,
    nr_iv,
    int64_t{0},
    int64_t{0},
    qc::quic_aead_integ_limit(cipher),
    qc::quic_aead_conf_limit(cipher)
  );
}

/// True when local 1-RTT Key Update initiation is permitted per RFC 9001 Section 6.2.
[[nodiscard]] bool sku_can_initiate(QSlotKu sk, int64_t largest_acked) {
  return (sku_live_p(sk) &&
    (sk.tx_sec_sl > int64_t{0}) &&
    al_truthy(secret_slot_live_p(sk.tx_sec_sl)) &&
    (sk.tx_phase == sk.rx_phase) &&
    (sk.first_tx_pn >= int64_t{0}) &&
    (largest_acked >= sk.first_tx_pn));
}

/// Deterministically wipe and clear previous-phase 1-RTT RX SecretSlot once 3-PTO window expires.
[[nodiscard]] QSlotKu sku_clear_prev_bang(QSlotKu sk) {
  const auto psl = sk.prev_rx_key_sl;
  if (psl <= int64_t{0}) {
    return sk;
  } else {
    [[maybe_unused]] const auto _w = wipe_if(psl);
    return qslotku_with_prev_rx_iv(qslotku_with_prev_rx_key_sl(sk, int64_t{0}), "");
  }
}

/// Advance local 1-RTT TX SecretSlots to the next key phase directly SecretSlot -> SecretSlot, wiping old TX slots.
[[nodiscard]] QSlotKu sku_rotate_tx_bang(QSlotKu sk, int64_t next_pn) {
  const auto cipher = sk.cipher;
  const auto old_ss = sk.tx_sec_sl;
  const auto old_ks = sk.tx_key_sl;
  const auto hl = sku_seclen(cipher);
  const auto halg = sku_halg(cipher);
  const auto kl = qc::quic_key_len(cipher);
  const auto nss = secret_slot_hkdf_expand(halg, old_ss, sku_hkdf_info(hl, "quic ku"), hl);
  const auto nks = secret_slot_hkdf_expand(halg, nss, sku_hkdf_info(kl, "quic key"), kl);
  const auto niv = secret_slot_hkdf_iv12(halg, nss, sku_hkdf_info(int64_t{12}, "quic iv"));
  [[maybe_unused]] const auto _w1 = wipe_if(old_ks);
  [[maybe_unused]] const auto _w2 = wipe_if(old_ss);
  return make_qslotku(
    cipher,
    nss,
    sk.rx_sec_sl,
    (sk.tx_phase ^ int64_t{1}),
    sk.rx_phase,
    sk.updates,
    next_pn,
    sk.first_rx_pn,
    nks,
    niv,
    sk.tx_hp_sl,
    sk.tx_hp,
    sk.rx_key_sl,
    sk.rx_iv,
    sk.rx_hp_sl,
    sk.rx_hp,
    sk.prev_rx_key_sl,
    sk.prev_rx_iv,
    sk.next_rx_sec_sl,
    sk.next_rx_key_sl,
    sk.next_rx_iv,
    int64_t{0},
    sk.rx_fails,
    sk.integ_limit,
    sk.conf_limit
  );
}

/// Increment the count of packets encrypted under the current 1-RTT TX SecretSlot.
[[nodiscard]] QSlotKu sku_inc_tx_pkts(QSlotKu sk) {
  return qslotku_with_tx_pkts(sk, al_fx_add(sk.tx_pkts, int64_t{1}));
}

/// Record one 1-RTT AEAD authentication failure without mutating any SecretSlot.
// local
[[nodiscard]] SkuOpenRes sku_fail(QSlotKu sk) {
  return make_skuopenres(
    int64_t{0},
    int64_t{-1},
    "",
    int64_t{0},
    qslotku_with_rx_fails(sk, al_fx_add(sk.rx_fails, int64_t{1})),
    nullptr
  );
}

/// Unprotect a 1-RTT packet using SecretSlot current/prev/next keys WITHOUT committing a candidate Key Update
/// until caller passes state/reserved-bit/dup-PN checks (zero SecretSlot mutation on rejected candidate).
[[nodiscard]] SkuOpenRes sku_unprotect_1rtt(QSlotKu sk, std::string pkt, int64_t pnoff, int64_t end, int64_t largest) {
  if (!sku_live_p(sk)) {
    return sku_fail(sk);
  } else {
    const auto cipher = sk.cipher;
    const auto u = qc::unmask_short_slot_cipher(cipher, pkt, pnoff, end, sk.rx_hp_sl, sk.rx_hp, largest);
    if (al_is_null(u)) {
      return sku_fail(sk);
    } else {
      const auto pn = qc::unmaskedshort_pn(u);
      const auto b0 = qc::unmaskedshort_b0(u);
      const auto kp = (al_shr(b0, int64_t{2}) & int64_t{1});
      const auto rxp = sk.rx_phase;
      if (kp == rxp) {
        const auto pt = qc::open_short_slot_unmasked(cipher, pkt, u, end, sk.rx_key_sl, sk.rx_iv);
        if (al_is_null(pt)) {
          return sku_fail(sk);
        } else {
          const auto sk2 = al_if((pn < sk.first_rx_pn), [&]() { return qslotku_with_first_rx_pn(sk, pn); }, [&]() { return sk; });
          return make_skuopenres(int64_t{1}, pn, pt, b0, sk2, nullptr);
        }
      } else if (pn < sk.first_rx_pn) {
        if (sk.prev_rx_key_sl > int64_t{0}) {
          const auto pt = qc::open_short_slot_unmasked(cipher, pkt, u, end, sk.prev_rx_key_sl, sk.prev_rx_iv);
          if (al_is_null(pt)) {
            return sku_fail(sk);
          } else {
            return make_skuopenres(int64_t{1}, pn, pt, b0, sk, nullptr);
          }
        } else {
          return sku_fail(sk);
        }
      } else if ((sk.next_rx_key_sl <= int64_t{0}) || (!al_truthy(secret_slot_live_p(sk.next_rx_key_sl)))) {
        return sku_fail(sk);
      } else {
        const auto pt = qc::open_short_slot_unmasked(cipher, pkt, u, end, sk.next_rx_key_sl, sk.next_rx_iv);
        if (al_is_null(pt)) {
          return sku_fail(sk);
        } else {
          return make_skuopenres(int64_t{2}, pn, pt, b0, sk, (!(sk.tx_phase == kp)));
        }
      }
    }
  }
}

/// Commit an authenticated candidate 1-RTT Key Update: wipes old rx-sec & old prev-rx-key SecretSlots,
/// moves current rx-key into prev-rx-key, promotes next-rx -> current, precomputes fresh next-rx directly
/// SecretSlot -> SecretSlot, and rotates TX if rotate-tx is true.
[[nodiscard]] QSlotKu sku_commit_rx_bang(QSlotKu sk, int64_t pn, bool rot_tx, int64_t next_tx_pn) {
  const auto cipher = sk.cipher;
  const auto hl = sku_seclen(cipher);
  const auto halg = sku_halg(cipher);
  const auto kl = qc::quic_key_len(cipher);
  const auto new_rx_ss = sk.next_rx_sec_sl;
  const auto new_rx_ks = sk.next_rx_key_sl;
  const auto new_rx_iv = sk.next_rx_iv;
  [[maybe_unused]] const auto _w1 = wipe_if(sk.rx_sec_sl);
  [[maybe_unused]] const auto _w2 = wipe_if(sk.prev_rx_key_sl);
  const auto nn_ss = secret_slot_hkdf_expand(halg, new_rx_ss, sku_hkdf_info(hl, "quic ku"), hl);
  const auto nn_ks = secret_slot_hkdf_expand(halg, nn_ss, sku_hkdf_info(kl, "quic key"), kl);
  const auto nn_iv = secret_slot_hkdf_iv12(halg, nn_ss, sku_hkdf_info(int64_t{12}, "quic iv"));
  const auto sk1 = make_qslotku(
    cipher,
    sk.tx_sec_sl,
    new_rx_ss,
    sk.tx_phase,
    (sk.rx_phase ^ int64_t{1}),
    al_fx_add(sk.updates, int64_t{1}),
    sk.first_tx_pn,
    pn,
    sk.tx_key_sl,
    sk.tx_iv,
    sk.tx_hp_sl,
    sk.tx_hp,
    new_rx_ks,
    new_rx_iv,
    sk.rx_hp_sl,
    sk.rx_hp,
    sk.rx_key_sl,
    sk.rx_iv,
    nn_ss,
    nn_ks,
    nn_iv,
    sk.tx_pkts,
    sk.rx_fails,
    sk.integ_limit,
    sk.conf_limit
  );
  if (rot_tx) {
    return sku_rotate_tx_bang(sk1, next_tx_pn);
  } else {
    return sk1;
  }
}

/// Protect a 1-RTT short header packet directly from QSlotKu TX SecretSlots (optional 1200 B path padding).
[[nodiscard]] std::string sku_protect_1rtt(QSlotKu sk, std::string dcid, int64_t pn, int64_t la, std::string raw, bool pad_path) {
  if (!sku_live_p(sk)) {
    return "";
  } else {
    const auto payload = al_if(pad_path, [&]() { return w::pad_short_1200(raw, al_len(dcid), pn, la); }, [&]() { return raw; });
    return qc::protect_short_slot_cipher(
      sk.cipher,
      sk.tx_phase,
      dcid,
      pn,
      la,
      payload,
      sk.tx_key_sl,
      sk.tx_iv,
      sk.tx_hp_sl,
      sk.tx_hp
    );
  }
}

/// Build a padded migration probe packet directly from QSlotKu TX SecretSlots if anti-amplification permits.
[[nodiscard]] std::pair<qcc::Qpath, bool> sku_mig_finish_probe(qcc::Qpath p1, QSlotKu sk, std::string dcid, int64_t pn, int64_t la, std::string raw) {
  const auto ppkt = sku_protect_1rtt(sk, dcid, pn, la, raw, al_truthy(qcc::path_amp_ok(p1, int64_t{1200})));
  const auto ok = al_and(
    (al_len(ppkt) > int64_t{0}),
    [&]() -> AlVal {
      return qcc::path_amp_ok(p1, al_len(ppkt));
    }
  );
  return std::pair<qcc::Qpath, bool>{al_if(al_truthy(ok), [&]() { return qcc::qpath_with_probe(qcc::path_add_tx(p1, al_len(ppkt)), ppkt); }, [&]() { return p1; }), ok};
}

/// Deterministically wipe (store-rel + fence) every live SecretSlot owned by QSlotKu.
[[nodiscard]] QSlotKu sku_wipe_bang(QSlotKu sk) {
  [[maybe_unused]] const auto _1 = wipe_if(sk.tx_sec_sl);
  [[maybe_unused]] const auto _2 = wipe_if(sk.rx_sec_sl);
  [[maybe_unused]] const auto _3 = wipe_if(sk.tx_key_sl);
  [[maybe_unused]] const auto _4 = wipe_if(sk.rx_key_sl);
  [[maybe_unused]] const auto _5 = wipe_if(sk.prev_rx_key_sl);
  [[maybe_unused]] const auto _6 = wipe_if(sk.next_rx_sec_sl);
  [[maybe_unused]] const auto _7 = wipe_if(sk.next_rx_key_sl);
  [[maybe_unused]] const auto _8 = wipe_if(sk.tx_hp_sl);
  [[maybe_unused]] const auto _9 = wipe_if(sk.rx_hp_sl);
  return sku_empty();
}

/// Construct an error handshake step result.
// local
[[nodiscard]] HsStepRes hs_err(int64_t code, std::string reason, w::Qhs hs, w::Qflow fl) {
  return make_hsstepres(code, reason, hs, fl, "", "", "", "", "", "", nullptr, int64_t{0});
}

/// Construct a successful handshake step result updating only hs and flow.
// local
[[nodiscard]] HsStepRes hs_ok(w::Qhs hs, w::Qflow fl) {
  return make_hsstepres(int64_t{-1}, "", hs, fl, "", "", "", "", "", "", nullptr, int64_t{0});
}

/// Drop ephemeral private material, handshake secrets, and transcript once handshake completes so live QHs cannot
/// reconstruct initial 1-RTT secrets after key updates.
// local
[[nodiscard]] w::Qhs qhs_scrub(w::Qhs hs, int64_t step) {
  return w::make_qhs(
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    w::qhs_peer_key(hs),
    step,
    w::qhs_cipher(hs),
    w::qhs_cipher_pref(hs)
  );
}

/// Client: ServerHello -> cipher suite, X25519/X25519MLKEM768 secret, handshake traffic secrets.
// local
[[nodiscard]] HsStepRes hs_cli_sh(w::Qhs hs, w::Qflow fl, std::string body, std::string raw) {
  const auto sh = qc::tls_parse_sh(body, w::qhs_cipher_pref(hs));
  if (al_is_null(sh)) {
    return hs_err(int64_t{306}, "bad ServerHello", hs, fl);
  } else {
    const auto cipher = al_head(sh);
    const auto shared = qc::quic_cli_kex(w::qhs_priv(hs), al_tail(sh));
    if (al_len(shared) == int64_t{0}) {
      return hs_err(int64_t{303}, "degenerate key share", hs, fl);
    } else {
      const auto tr = al_cat(w::qhs_transcript(hs), raw);
      const auto sec = w::hs_secrets(shared, tc::tls_th(cipher, tr));
      const auto hs2 = w::qhs_with_priv(
        w::qhs_with_cipher(
          w::qhs_with_step(
            w::qhs_with_s_hs(
              w::qhs_with_c_hs(
                w::qhs_with_hs_secret(w::qhs_with_transcript(hs, tr), al_nth(int64_t{0}, sec)),
                al_nth(int64_t{1}, sec)
              ),
              al_nth(int64_t{2}, sec)
            ),
            int64_t{1}
          ),
          cipher
        ),
        ""
      );
      return make_hsstepres(
        int64_t{-1},
        "",
        hs2,
        fl,
        "",
        "",
        al_nth(int64_t{1}, sec),
        al_nth(int64_t{2}, sec),
        "",
        "",
        nullptr,
        int64_t{0}
      );
    }
  }
}

/// Client: EncryptedExtensions -> ALPN check and peer transport parameters.
// local
[[nodiscard]] HsStepRes hs_cli_ee(w::Qhs hs, w::Qflow fl, std::string alpn, std::string dcid, std::string odcid, std::string body, std::string raw) {
  const auto ee = qc::tls_parse_ee(body);
  if (al_is_null(ee)) {
    return hs_err(int64_t{306}, "bad EncryptedExtensions", hs, fl);
  } else {
    const auto tpm = w::decode_tp(al_tail(ee), int64_t{0}, AlMap{});
    if (!(al_equal(al_head(ee), alpn))) {
      return hs_err(int64_t{376}, "ALPN mismatch", hs, fl);
    } else if (al_is_null(tpm)) {
      return hs_err(int64_t{8}, "malformed transport parameters", hs, fl);
    } else {
      const auto fl2 = w::peer_tp_flow(tpm, fl, true, dcid, odcid);
      if (al_is_null(fl2)) {
        return hs_err(int64_t{8}, "transport parameter error", hs, fl);
      } else {
        return hs_ok(
          w::qhs_with_step(
            w::qhs_with_transcript(hs, al_cat(w::qhs_transcript(hs), raw)),
            int64_t{2}
          ),
          fl2
        );
      }
    }
  }
}

/// Client: Certificate (X.509 DER Ed25519 or ML-DSA-44/65/87) -> extract the leaf public key and verify the pin.
// local
[[nodiscard]] HsStepRes hs_cli_cert(w::Qhs hs, w::Qflow fl, std::string pin, std::string body, std::string raw) {
  const auto ck = qc::tls_parse_cert_key(body);
  const auto pub = al_if(al_is_null(ck), [&]() { return ""; }, [&]() { return al_tail(ck); });
  if (al_len(pub) == int64_t{0}) {
    return hs_err(int64_t{298}, "bad certificate", hs, fl);
  } else if ((al_len(pin) > int64_t{0}) && (!(al_equal(pin, pub)))) {
    return hs_err(int64_t{298}, "server key does not match pin", hs, fl);
  } else {
    return hs_ok(
      w::qhs_with_step(
        w::qhs_with_peer_key(
          w::qhs_with_transcript(hs, al_cat(w::qhs_transcript(hs), raw)),
          pub
        ),
        int64_t{3}
      ),
      fl
    );
  }
}

/// Client: CertificateVerify -> Ed25519 or ML-DSA proof of possession over the suite's transcript hash.
// local
[[nodiscard]] HsStepRes hs_cli_cv(w::Qhs hs, w::Qflow fl, std::string body, std::string raw) {
  const auto th = tc::tls_th(w::qhs_cipher(hs), w::qhs_transcript(hs));
  const auto cv = qc::tls_parse_cv(body);
  if (al_is_null(cv) ||
    (!(al_truthy(qc::quic_cv_verify(w::qhs_peer_key(hs), al_head(cv), al_tail(cv), th))))) {
    return hs_err(int64_t{307}, "CertificateVerify failed", hs, fl);
  } else {
    return hs_ok(
      w::qhs_with_step(
        w::qhs_with_transcript(hs, al_cat(w::qhs_transcript(hs), raw)),
        int64_t{4}
      ),
      fl
    );
  }
}

/// Client: server Finished -> 1-RTT secrets, client Finished, discard Initial space.
// local
[[nodiscard]] HsStepRes hs_cli_fin(w::Qhs hs, w::Qflow fl, std::string body, std::string raw) {
  const auto expect = w::finished_mac(w::qhs_s_hs(hs), tc::tls_th(w::qhs_cipher(hs), w::qhs_transcript(hs)));
  if (!(al_truthy(w::ct_eq(body, expect)))) {
    return hs_err(int64_t{307}, "server Finished mismatch", hs, fl);
  } else {
    const auto tr = al_cat(w::qhs_transcript(hs), raw);
    const auto th = tc::tls_th(w::qhs_cipher(hs), tr);
    const auto aps = w::ap_secrets(w::qhs_hs_secret(hs), th);
    const auto cfin = w::hs_wrap(int64_t{20}, w::finished_mac(w::qhs_c_hs(hs), th));
    const auto hs2 = qhs_scrub(hs, int64_t{5});
    return make_hsstepres(
      int64_t{-1},
      "",
      hs2,
      fl,
      "",
      cfin,
      "",
      "",
      al_head(aps),
      al_tail(aps),
      true,
      int64_t{1}
    );
  }
}

/// Server: ClientHello -> ServerHello, full server flight, handshake and 1-RTT traffic secrets.
// local
[[nodiscard]] HsStepRes hs_srv_ch(w::Qhs hs, w::Qflow fl, std::string alpn, std::string seed, std::string pub, std::string dcid, std::string odcid, std::string local_tp, std::string body, std::string raw) {
  const auto ch = qc::tls_parse_ch(body, alpn, w::qhs_cipher_pref(hs));
  if (!(qc::tlschparsed_err(ch) == int64_t{0})) {
    return hs_err(qc::tlschparsed_err(ch), "bad ClientHello", hs, fl);
  } else {
    const auto tpm = w::decode_tp(qc::tlschparsed_tp(ch), int64_t{0}, AlMap{});
    const auto kx = qc::quic_srv_kex(w::qhs_priv(hs), qc::tlschparsed_peer_pub(ch));
    if (al_is_null(tpm)) {
      return hs_err(int64_t{8}, "malformed transport parameters", hs, fl);
    } else if (al_len(al_tail(kx)) == int64_t{0}) {
      return hs_err(int64_t{303}, "degenerate key share", hs, fl);
    } else if (!(al_truthy(qc::tls_ch_sig_offered(body, qc::quic_server_scheme(seed, pub))))) {
      return hs_err(int64_t{296}, "no common signature algorithm", hs, fl);
    } else {
      const auto fl2 = w::peer_tp_flow(tpm, fl, nullptr, dcid, odcid);
      if (al_is_null(fl2)) {
        return hs_err(int64_t{8}, "transport parameter error", hs, fl);
      } else {
        const auto cipher = qc::tlschparsed_cipher(ch);
        const auto sh = qc::tls_build_sh(w::qhs_random(hs), qc::tlschparsed_session_id(ch), cipher, al_head(kx));
        const auto tr1 = al_cat(raw, sh);
        const auto sec = w::hs_secrets(al_tail(kx), tc::tls_th(cipher, tr1));
        const auto ee = qc::tls_build_ee(qc::tlschparsed_alpn(ch), local_tp);
        const auto cert = qc::tls_build_cert(qc::quic_server_cert(seed, pub));
        const auto tr2 = al_cat(tr1, ee, cert);
        const auto cv = qc::quic_server_cv(
          seed,
          pub,
          tc::tls_th(cipher, tr2),
          tls::hkdf_expand_label(w::qhs_priv(hs), "quic mldsa rnd", "", int64_t{32})
        );
        const auto tr3 = al_cat(tr2, cv);
        const auto sfin = w::hs_wrap(
          int64_t{20},
          w::finished_mac(al_nth(int64_t{2}, sec), tc::tls_th(cipher, tr3))
        );
        const auto tr4 = al_cat(tr3, sfin);
        const auto aps = w::ap_secrets(al_nth(int64_t{0}, sec), tc::tls_th(cipher, tr4));
        const auto hs2 = w::qhs_with_priv(
          w::qhs_with_cipher(
            w::qhs_with_step(
              w::qhs_with_s_hs(
                w::qhs_with_c_hs(
                  w::qhs_with_hs_secret(w::qhs_with_transcript(hs, tr4), al_nth(int64_t{0}, sec)),
                  al_nth(int64_t{1}, sec)
                ),
                al_nth(int64_t{2}, sec)
              ),
              int64_t{11}
            ),
            cipher
          ),
          ""
        );
        return make_hsstepres(
          int64_t{-1},
          "",
          hs2,
          fl2,
          sh,
          al_cat(ee, cert, cv, sfin),
          al_nth(int64_t{2}, sec),
          al_nth(int64_t{1}, sec),
          al_tail(aps),
          al_head(aps),
          nullptr,
          int64_t{0}
        );
      }
    }
  }
}

/// Server: client Finished -> verify MAC, scrub handshake secrets, and mark handshake established.
// local
[[nodiscard]] HsStepRes hs_srv_fin(w::Qhs hs, w::Qflow fl, std::string body) {
  const auto expect = w::finished_mac(w::qhs_c_hs(hs), tc::tls_th(w::qhs_cipher(hs), w::qhs_transcript(hs)));
  if (!(al_truthy(w::ct_eq(body, expect)))) {
    return hs_err(int64_t{307}, "client Finished mismatch", hs, fl);
  } else {
    return make_hsstepres(
      int64_t{-1},
      "",
      qhs_scrub(hs, int64_t{12}),
      fl,
      "",
      "",
      "",
      "",
      "",
      "",
      true,
      int64_t{2}
    );
  }
}

/// Dispatch one complete TLS 1.3 handshake message by role, space, and expected step.
[[nodiscard]] HsStepRes hs_step_msg(bool cl, int64_t i, int64_t mt, w::Qhs hs, w::Qflow fl, std::string alpn, std::string seed, std::string pub, std::string dcid, std::string odcid, std::string local_tp, std::string body, std::string raw) {
  const auto step = w::qhs_step(hs);
  if (cl && (i == int64_t{0}) && (mt == int64_t{2}) && (step == int64_t{0})) {
    return hs_cli_sh(hs, fl, body, raw);
  } else if (cl && (i == int64_t{1}) && (mt == int64_t{8}) && (step == int64_t{1})) {
    return hs_cli_ee(hs, fl, alpn, dcid, odcid, body, raw);
  } else if (cl && (i == int64_t{1}) && (mt == int64_t{11}) && (step == int64_t{2})) {
    return hs_cli_cert(hs, fl, pub, body, raw);
  } else if (cl && (i == int64_t{1}) && (mt == int64_t{15}) && (step == int64_t{3})) {
    return hs_cli_cv(hs, fl, body, raw);
  } else if (cl && (i == int64_t{1}) && (mt == int64_t{20}) && (step == int64_t{4})) {
    return hs_cli_fin(hs, fl, body, raw);
  } else if ((!cl) && (i == int64_t{0}) && (mt == int64_t{1}) && (step == int64_t{10})) {
    return hs_srv_ch(hs, fl, alpn, seed, pub, dcid, odcid, local_tp, body, raw);
  } else if ((!cl) && (i == int64_t{1}) && (mt == int64_t{20}) && (step == int64_t{11})) {
    return hs_srv_fin(hs, fl, body);
  } else {
    return hs_err(int64_t{266}, "unexpected handshake message", hs, fl);
  }
}

/// Implicitly open peer streams of one type with indices from..to in O(n) via reversed accumulation (RFC 9000 3.2).
// local
[[nodiscard]] StreamPartRes open_peer_acc(bool cl, bool uni, int64_t from, int64_t to, int64_t msd, std::unordered_map<int64_t, w::Qstream> sm, std::vector<int64_t> acc, std::vector<int64_t> ns, w::Qflow fl) {
  if (from > to) {
    return make_streampartres(
      int64_t{-1},
      "",
      sm,
      al_append(ns, al_reverse(acc)),
      al_if(uni, [&]() { return w::qflow_with_peer_uni_count(fl, al_fx_add(to, int64_t{1})); }, [&]() { return w::qflow_with_peer_bidi_count(fl, al_fx_add(to, int64_t{1})); })
    );
  } else {
    const auto sid = al_fx_add(al_fx_mul(from, int64_t{4}), al_fx_add((cl ? int64_t{1} : int64_t{0}), (uni ? int64_t{2} : int64_t{0})));
    const auto st = w::new_stream(
      sid,
      al_if(uni, [&]() { return int64_t{0}; }, [&]() { return w::qflow_peer_sd_bl(fl); }),
      msd
    );
    return open_peer_acc(
      cl,
      uni,
      al_fx_add(from, int64_t{1}),
      to,
      msd,
      al_put(sm, sid, st),
      al_cons(sid, acc),
      ns,
      fl
    );
  }
}

/// Implicitly open peer streams of one type with indices from..to (RFC 9000 Section 3.2).
// local
[[nodiscard]] StreamPartRes open_peer_loop(bool cl, bool uni, int64_t from, int64_t to, int64_t msd, std::unordered_map<int64_t, w::Qstream> sm, std::vector<int64_t> ns, w::Qflow fl) {
  return open_peer_acc(cl, uni, from, to, msd, sm, {}, ns, fl);
}

/// Validate a receive-side (send-side = nil) or send-side (send-side = t) stream frame,
/// enforcing direction/limits and opening implicit peer streams as required by RFC 9000 Section 3.2.
[[nodiscard]] StreamPartRes stream_part_check(bool cl, bool send_side, int64_t sid, std::string what, int64_t msd, std::unordered_map<int64_t, w::Qstream> sm, std::vector<int64_t> ns, w::Qflow fl) {
  const auto local = ((sid & int64_t{1}) == (cl ? int64_t{0} : int64_t{1}));
  const auto uni = w::uni_sid(sid);
  const auto idx = al_shr(sid, int64_t{2});
  if ((!send_side) && al_truthy(local) && al_truthy(uni)) {
    return make_streampartres(int64_t{5}, al_cat(what, " on send-only stream"), sm, ns, fl);
  } else if (send_side && al_truthy(uni) && (!al_truthy(local))) {
    return make_streampartres(int64_t{5}, al_cat(what, " on receive-only stream"), sm, ns, fl);
  } else if (al_has(sm, sid)) {
    return make_streampartres(int64_t{-1}, "", sm, ns, fl);
  } else if (al_truthy(local)) {
    const auto nxt = al_if((send_side && al_truthy(uni)), [&]() { return w::qflow_next_uni(fl); }, [&]() { return w::qflow_next_bidi(fl); });
    if (idx < nxt) {
      return make_streampartres(int64_t{-1}, "", sm, ns, fl);
    } else {
      return make_streampartres(int64_t{5}, al_cat(what, " on unopened stream"), sm, ns, fl);
    }
  } else {
    const auto cnt = al_if(((!send_side) && al_truthy(uni)), [&]() { return w::qflow_peer_uni_count(fl); }, [&]() { return w::qflow_peer_bidi_count(fl); });
    const auto lim = al_if(((!send_side) && al_truthy(uni)), [&]() { return w::qflow_our_max_uni(fl); }, [&]() { return w::qflow_our_max_bidi(fl); });
    if (idx < cnt) {
      return make_streampartres(int64_t{-1}, "", sm, ns, fl);
    } else if (idx >= lim) {
      return make_streampartres(int64_t{4}, "stream limit exceeded", sm, ns, fl);
    } else {
      return open_peer_loop(cl, ((!send_side) && al_truthy(uni)), cnt, idx, msd, sm, ns, fl);
    }
  }
}

/// Build a padded RFC 9000 Section 8.2.1 1-RTT migration probe packet if candidate-path budget allows.
[[nodiscard]] std::string mig_build_probe(int64_t cipher, int64_t phase, std::string dcid, int64_t pn, int64_t la, std::string raw, std::string key, std::string iv, std::string hp, bool pad1200) {
  const auto pl = al_if(pad1200, [&]() { return w::pad_short_1200(raw, al_len(dcid), pn, la); }, [&]() { return raw; });
  return qc::protect_short_cipher(cipher, phase, dcid, pn, la, pl, key, iv, hp);
}

/// Fold newly acknowledged packets ps (in order) through CUBIC.
// local
template <typename F = AlVal>
[[nodiscard]] w::Qcong ack_cc_fold(w::Qcong cc, std::vector<w::Qsent<F>> ps, int64_t now) {
  if (al_list_empty(ps)) {
    return cc;
  } else {
    return ack_cc_fold(qcc::cubic_on_ack(cc, al_head(ps), now), al_tail(ps), now);
  }
}

/// Retire the packets ps that the ACK ranges rs cover from SentTree (one O(log n) range cut per ACK range,
/// not one delete per packet) and fold them through CUBIC, without copying QConn.
template <typename F = AlVal>
[[nodiscard]] std::pair<w::Senttree<F>, w::Qcong> ack_fold(w::Senttree<F> sent, w::Qcong cc, std::vector<w::Qsent<F>> ps, std::vector<std::pair<int64_t, int64_t>> rs, int64_t now) {
  return std::pair<w::Senttree<F>, w::Qcong>{w::sn_del_acked(sent, rs), ack_cc_fold(cc, ps, now)};
}

/// True when both receive and transmit directions of stream st are finished so it can be garbage collected.
[[nodiscard]] bool stream_gc_ready(w::Qstream st, bool local, bool uni) {
  return (((uni && local) ||
      al_truthy(w::qstream_fin_delivered(st)) ||
      (w::qstream_rx_reset(st) >= int64_t{0})) &&
    ((uni && (!local)) ||
      al_truthy(w::qstream_tx_reset(st)) ||
      al_truthy(w::stream_tx_done(st))));
}

/// Take leading chunks from forward-ordered xs up to max-bytes (always taking at least one chunk).
// local
[[nodiscard]] std::pair<std::vector<std::string>, std::vector<std::string>> take_rx_chunks(std::vector<std::string> xs, int64_t max_b, int64_t got, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return std::pair<std::vector<std::string>, std::vector<std::string>>{al_reverse(acc), nullptr};
  } else {
    const auto c = al_head(xs);
    const auto n = al_len(c);
    if ((!al_list_empty(acc)) && (al_fx_add(got, n) > max_b)) {
      return std::pair<std::vector<std::string>, std::vector<std::string>>{al_reverse(acc), xs};
    } else {
      return take_rx_chunks(al_tail(xs), max_b, al_fx_add(got, n), al_cons(c, acc));
    }
  }
}

/// Pull up to max-b bytes from reversed ready queue rq (total length rlen), preserving chunk order.
[[nodiscard]] RxPull pull_rx_chunks(std::vector<std::string> rq, int64_t rlen, bool fin_all, int64_t max_b) {
  if (al_list_empty(rq)) {
    return make_rxpull("", nullptr, int64_t{0}, fin_all);
  } else if (rlen <= max_b) {
    const auto data = al_if(al_list_empty(al_tail(rq)), [&]() { return al_head(rq); }, [&]() { return al_bytes_concat(al_reverse(rq)); });
    return make_rxpull(data, nullptr, int64_t{0}, fin_all);
  } else {
    const auto fwd = al_reverse(rq);
    const auto tk = take_rx_chunks(fwd, max_b, int64_t{0}, {});
    const auto taken = al_head(tk);
    const auto rem = al_tail(tk);
    const auto data = al_if(al_is_null(al_tail(taken)), [&]() { return al_head(taken); }, [&]() { return al_bytes_concat(taken); });
    return make_rxpull(
      data,
      al_reverse(rem),
      al_fx_sub(rlen, al_len(data)),
      al_and(fin_all, [&]() -> AlVal { return al_is_null(rem); })
    );
  }
}

/// Stream st with its whole send side replaced in one record copy: head chunk, read position in it, forward
/// (q) and reversed (rq) tail chunks, unsent byte total, next send offset, FIN requested and FIN sent.
// local
[[nodiscard]] w::Qstream with_tx(w::Qstream st, std::string head, int64_t pos, std::vector<std::string> q, std::vector<std::string> rq, int64_t unsent, int64_t off, bool fin, bool fin_sent) {
  return w::make_qstream(
    w::qstream_id(st),
    head,
    pos,
    q,
    rq,
    unsent,
    off,
    fin,
    fin_sent,
    w::qstream_tx_max(st),
    w::qstream_tx_reset(st),
    w::qstream_rx_chunks(st),
    w::qstream_rx_off(st),
    w::qstream_rx_ready(st),
    w::qstream_rx_ready_len(st),
    w::qstream_rx_fin(st),
    w::qstream_rx_high(st),
    w::qstream_rx_max(st),
    w::qstream_rx_read(st),
    w::qstream_rx_reset(st),
    w::qstream_fin_delivered(st)
  );
}

/// Append outbound data (and a latched FIN) onto st in O(1): an empty queue takes data as its head chunk, a busy
/// one conses it onto the reversed tail; an empty write stores no chunk and returns st itself when FIN is unchanged.
[[nodiscard]] w::Qstream stream_append_tx(w::Qstream st, std::string data, bool fin) {
  const auto n = al_len(data);
  const auto u = w::qstream_tx_unsent(st);
  const auto f = al_or(w::qstream_tx_fin(st), [&]() -> AlVal { return fin; });
  if (n == int64_t{0}) {
    if (al_eq(f, w::qstream_tx_fin(st))) {
      return st;
    } else {
      return w::qstream_with_tx_fin(st, f);
    }
  } else if (u == int64_t{0}) {
    return with_tx(
      st,
      data,
      int64_t{0},
      {},
      {},
      n,
      w::qstream_tx_off(st),
      al_truthy(f),
      al_truthy(w::qstream_tx_fin_sent(st))
    );
  } else {
    return with_tx(
      st,
      w::qstream_tx_head(st),
      w::qstream_tx_pos(st),
      w::qstream_tx_q(st),
      al_cons(data, w::qstream_tx_rq(st)),
      al_fx_add(u, n),
      w::qstream_tx_off(st),
      al_truthy(f),
      al_truthy(w::qstream_tx_fin_sent(st))
    );
  }
}

/// Abandon the send side (RFC 9000 Section 3.1 "Reset Sent"): mark st reset and drop every queued chunk.
[[nodiscard]] w::Qstream stream_reset_tx(w::Qstream st) {
  return w::qstream_with_tx_reset(
    with_tx(
      st,
      "",
      int64_t{0},
      {},
      {},
      int64_t{0},
      w::qstream_tx_off(st),
      al_truthy(w::qstream_tx_fin(st)),
      al_truthy(w::qstream_tx_fin_sent(st))
    ),
    true
  );
}

/// One frame payload from the reversed pieces ps (zero-copy when a single piece).
// local
[[nodiscard]] std::string txq_join(std::vector<std::string> ps) {
  if (al_list_empty(al_tail(ps))) {
    return al_head(ps);
  } else {
    return al_bytes_concat(al_reverse(ps));
  }
}

/// Take n > 0 bytes from pos of head on, then from q, then from rq reversed once per refill (amortized O(1) per chunk);
/// pieces holds earlier parts newest first. A whole unread head passes through uncopied; an emptied queue leaves "".
// local
[[nodiscard]] TxTake txq_take(std::string head, int64_t pos, std::vector<std::string> q, std::vector<std::string> rq, int64_t n, std::vector<std::string> pieces) {
  const auto hl = al_len(head);
  const auto r = al_fx_sub(hl, pos);
  if (n < r) {
    return make_txtake(
      txq_join(al_cons(al_sub(head, pos, al_fx_add(pos, n)), pieces)),
      head,
      al_fx_add(pos, n),
      q,
      rq
    );
  } else {
    const auto ps = al_cons(al_if((pos == int64_t{0}), [&]() { return head; }, [&]() { return al_sub(head, pos, hl); }), pieces);
    const auto fq = al_if(al_list_empty(q), [&]() { return al_reverse(rq); }, [&]() { return q; });
    const auto frq = al_if(al_list_empty(q), [&]() { return nullptr; }, [&]() { return rq; });
    if (al_list_empty(fq)) {
      return make_txtake(txq_join(ps), "", int64_t{0}, nullptr, nullptr);
    } else if (n == r) {
      return make_txtake(txq_join(ps), al_head(fq), int64_t{0}, al_tail(fq), frq);
    } else {
      return txq_take(al_head(fq), int64_t{0}, al_tail(fq), frq, al_fx_sub(n, r), ps);
    }
  }
}

/// Carve one STREAM frame out of st within room bytes and stream/connection flow credit, coalescing across
/// queued chunk boundaries; FIN rides on the frame that drains the queue (or alone once it is empty).
[[nodiscard]] FillStep fill_one_stream(w::Qstream st, w::Qflow fl, int64_t sid, int64_t room) {
  const auto rem = w::qstream_tx_unsent(st);
  const auto off = w::qstream_tx_off(st);
  const auto hdr = al_fx_add(int64_t{3}, al_fx_add(w::vlq_len(sid), al_if((off > int64_t{0}), [&]() { return w::vlq_len(off); }, [&]() { return int64_t{0}; })));
  const auto credit = w::imin(
    al_fx_sub(w::qstream_tx_max(st), off),
    al_fx_sub(w::qflow_peer_max_data(fl), w::qflow_tx_data(fl))
  );
  const auto n = w::imax(int64_t{0}, w::imin(w::imin(rem, credit), al_fx_sub(room, hdr)));
  const auto fin_now = al_and(
    w::qstream_tx_fin(st),
    [&]() -> AlVal {
      return ((!al_truthy(w::qstream_tx_fin_sent(st))) && (n == rem));
    }
  );
  if (al_truthy(w::qstream_tx_reset(st)) ||
    (room < hdr) ||
    ((n == int64_t{0}) && (!al_truthy(fin_now)))) {
    return make_fillstep(nullptr, st, fl, off, "", nullptr, int64_t{0}, nullptr);
  } else {
    const auto tk = [&]() -> AlVal {
      if (n > int64_t{0}) {
        return txq_take(
          w::qstream_tx_head(st),
          w::qstream_tx_pos(st),
          w::qstream_tx_q(st),
          w::qstream_tx_rq(st),
          n,
          {}
        );
      } else {
        return make_txtake("", "", int64_t{0}, nullptr, nullptr);
      }
    }();
    const auto d = tk.data;
    const auto m = al_len(d);
    const auto st2 = with_tx(
      st,
      tk.head,
      tk.pos,
      tk.q,
      tk.rq,
      al_fx_sub(rem, m),
      al_fx_add(off, m),
      al_truthy(w::qstream_tx_fin(st)),
      (al_truthy(w::qstream_tx_fin_sent(st)) || al_truthy(fin_now))
    );
    const auto fl2 = w::qflow_with_tx_data(fl, al_fx_add(w::qflow_tx_data(fl), m));
    return make_fillstep(
      true,
      st2,
      fl2,
      off,
      d,
      fin_now,
      al_fx_add(hdr, m),
      w::stream_sendable(st2)
    );
  }
}

/// Split a payload string into <= chunk-sz pieces so cross-actor stream sends hit the 4 KiB slab cache.
// local
[[nodiscard]] std::vector<std::string> split_chunks_loop(std::string s, int64_t pos, int64_t n, int64_t csz, std::vector<std::string> acc) {
  if (pos >= n) {
    return al_reverse(acc);
  } else {
    const auto e = w::imin(n, al_fx_add(pos, csz));
    return split_chunks_loop(s, e, n, csz, al_cons(al_sub(s, pos, e), acc));
  }
}

/// Split s into <= csz byte slices (zero-copy single-element list when csz <= 0 or (len s) <= csz).
[[nodiscard]] std::vector<std::string> split_send_chunks(std::string s, int64_t csz) {
  if ((csz <= int64_t{0}) || (al_len(s) <= csz)) {
    return std::vector<std::string>{s};
  } else {
    return split_chunks_loop(s, int64_t{0}, al_len(s), csz, {});
  }
}

/// Compute PTO deadline for space i given latest in-flight send time ls and congestion state cc, or -1.
[[nodiscard]] int64_t pto_deadline_val(int64_t ls, bool has_tx, w::Qcong cc, int64_t i) {
  if ((ls < int64_t{0}) || (!has_tx)) {
    return int64_t{-1};
  } else {
    return w::fx_sat_add(
      ls,
      w::fx_sat_mul_pos(
        w::pto_period(cc, i),
        al_shl(int64_t{1}, w::imin(int64_t{10}, w::imax(int64_t{0}, w::qcong_pto_count(cc))))
      )
    );
  }
}

/// Partition a batch of UDP datagrams into <= 3400 B sublists so every actor message hits the 4 KiB slab cache.
// local
[[nodiscard]] std::vector<std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>>> chunk_dgrams_loop(std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>> ds, int64_t bytes, std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>> cur, std::vector<std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>>> out) {
  if (al_list_empty(ds)) {
    return al_reverse(al_if(al_list_empty(cur), [&]() { return out; }, [&]() { return al_cons(al_reverse(cur), out); }));
  } else {
    const auto it = al_head(ds);
    const auto sz = al_fx_add(al_len(al_head(it)), int64_t{96});
    if ((!al_list_empty(cur)) && (al_fx_add(bytes, sz) > int64_t{3400})) {
      return chunk_dgrams_loop(
        al_tail(ds),
        sz,
        std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>>{it},
        al_cons(al_reverse(cur), out)
      );
    } else {
      return chunk_dgrams_loop(al_tail(ds), al_fx_add(bytes, sz), al_cons(it, cur), out);
    }
  }
}

/// Partition ds into <= 3400 B arrival-order sublists for lock-free 4 KiB actor mailbox delivery.
[[nodiscard]] std::vector<std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>>> chunk_dgrams(std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>> ds) {
  return chunk_dgrams_loop(ds, int64_t{0}, {}, {});
}

/// Receive a batch of UDP datagrams via UDP_GRO recvmsg (with small-packet drain) or recvmmsg(2).
// effects: !io
[[nodiscard]] std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>> recv_dgram_batch(int64_t fd, bool gro) {
  const auto b0 = al_if(gro, [&]() { return net::acr_udp_recv_gro(fd, int64_t{65535}, int64_t{100}); }, [&]() { return net::udp_recv_batch(fd, int64_t{2048}, int64_t{24}, int64_t{100}); });
  if (gro &&
    (!al_is_null(b0)) &&
    al_is_null(al_tail(b0)) &&
    (al_len(al_head(al_head(b0))) < int64_t{400})) {
    return gro_drain(fd, int64_t{7}, b0);
  } else {
    return b0;
  }
}

/// Kill a monitored socket reader and wait for its :DOWN notice, retrying up to tries times (2 s each).
// effects: (!io !actors)
template <typename M = AlVal>
[[nodiscard]] bool stop_reader_generic(AlPid<M> rd, int64_t tries) {
  if (tries <= int64_t{0}) {
    return false;
  } else {
    (void)(sup::exit_actor(rd, al_sym("kill")));
    const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
    if (al_is_null(xar_msg)) {
      return stop_reader_generic(rd, al_fx_sub(tries, int64_t{1}));
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, rd)) {
          return true;
        }
      }
      return false;
    }
  }
}

/// Close fd only after the reader actor's exit is confirmed by :DOWN.
// effects: (!io !actors)
template <typename M = AlVal>
[[nodiscard]] bool close_after_reader_generic(AlPid<M> rd, int64_t fd) {
  if (stop_reader_generic(rd, int64_t{10})) {
    (void)(net::acr_udp_close(fd));
    return true;
  } else {
    return false;
  }
}

/// Force-kill every actor in ps.
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] bool kill_all_generic(std::vector<AlPid<M>> ps) {
  if (al_list_empty(ps)) {
    return true;
  } else {
    (void)(sup::exit_actor(al_head(ps), al_sym("kill")));
    return kill_all_generic(al_tail(ps));
  }
}

/// Send msg once to every distinct pid in ps.
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] bool close_all_generic(std::vector<AlPid<M>> ps, std::vector<AlPid<M>> seen, M msg) {
  if (al_list_empty(ps)) {
    return true;
  } else if (al_truthy(al_member(al_head(ps), seen))) {
    return close_all_generic(al_tail(ps), seen, msg);
  } else {
    (void)(al_send(al_head(ps), msg));
    return close_all_generic(al_tail(ps), al_cons(al_head(ps), seen), msg);
  }
}

/// Compute safe 1-RTT frame room from local max-dgram (default 1200) and peer max_udp_payload_size.
[[nodiscard]] int64_t app_frame_room(int64_t max_dgram, int64_t peer_max_udp) {
  const auto lim = w::imin(max_dgram, peer_max_udp);
  if (lim <= int64_t{1200}) {
    return int64_t{1140};
  } else {
    return w::imax(int64_t{1140}, al_fx_sub(lim, int64_t{48}));
  }
}

/// Convert idle-ms to nanoseconds, clamped to [0, 57646075230] ms (~1.8 yr) so 61-bit ns math never wraps.
// local
[[nodiscard]] int64_t idle_timeout_ns(int64_t idle_ms) {
  return al_fx_mul(w::imax(int64_t{0}, w::imin(idle_ms, int64_t{57646075230LL})), int64_t{1000000});
}

/// Compute earliest connection timer deadline across calls, close, handshake, idle, PTO, and loss.
[[nodiscard]] int64_t ku_next_deadline(int64_t state, bool client, int64_t calls, int64_t crd, int64_t linger, int64_t born, int64_t hs_tmo, int64_t last_rx, int64_t idle_ms, int64_t pto, int64_t l0, int64_t l1, int64_t l2) {
  if (state >= int64_t{2}) {
    return w::dl_min(calls, linger);
  } else {
    return w::dl_min(
      w::dl_min(calls, crd),
      w::dl_min(
        al_if((client || (!(state == int64_t{0}))), [&]() { return int64_t{-1}; }, [&]() { return w::fx_sat_add(born, w::imax(int64_t{0}, hs_tmo)); }),
        w::dl_min(
          w::fx_sat_add(last_rx, idle_timeout_ns(idle_ms)),
          w::dl_min(pto, w::dl_min(l0, w::dl_min(l1, l2)))
        )
      )
    );
  }
}

/// Highest space with send keys, preferring 1-RTT for application closes.
[[nodiscard]] int64_t close_space_idx(bool k0, bool k1, bool k2, int64_t state) {
  if (k2) {
    if (state == int64_t{1}) {
      return int64_t{2};
    } else if (k1) {
      return int64_t{1};
    } else {
      return int64_t{2};
    }
  } else if (k1) {
    return int64_t{1};
  } else if (k0) {
    return int64_t{0};
  } else {
    return int64_t{-1};
  }
}

/// Build a padded migration probe packet for candidate path p1 if anti-amplification budget permits.
[[nodiscard]] std::pair<qcc::Qpath, bool> mig_finish_probe(qcc::Qpath p1, int64_t cipher, int64_t phase, std::string dcid, int64_t pn, int64_t la, std::string raw, std::string key, std::string iv, std::string hp) {
  const auto ppkt = mig_build_probe(
    cipher,
    phase,
    dcid,
    pn,
    la,
    raw,
    key,
    iv,
    hp,
    al_truthy(qcc::path_amp_ok(p1, int64_t{1200}))
  );
  const auto ok = qcc::path_amp_ok(p1, al_len(ppkt));
  return std::pair<qcc::Qpath, bool>{al_if(al_truthy(ok), [&]() { return qcc::qpath_with_probe(qcc::path_add_tx(p1, al_len(ppkt)), ppkt); }, [&]() { return p1; }), ok};
}

/// Protect a single packet in space i (0 Initial, 1 Handshake, 2 1-RTT) with optional path padding.
[[nodiscard]] std::string protect_space_pkt(int64_t i, int64_t cipher, int64_t phase, std::string dcid, std::string scid, int64_t pn, int64_t la, std::string raw, std::string key, std::string iv, std::string hp, bool pad_path) {
  const auto payload = [&]() -> AlVal {
    if (i == int64_t{0}) {
      return w::pad_min(raw, int64_t{1162});
    } else if ((i == int64_t{2}) && pad_path) {
      return w::pad_short_1200(raw, al_len(dcid), pn, la);
    } else {
      return raw;
    }
  }();
  if (i < int64_t{0}) {
    return "";
  } else if (i == int64_t{2}) {
    return qc::protect_short_cipher(cipher, phase, dcid, pn, la, payload, key, iv, hp);
  } else {
    return qc::protect_long_cipher(
      qc::quic_suite_for_key(cipher, key),
      ((i == int64_t{0}) ? int64_t{0} : int64_t{2}),
      dcid,
      scid,
      "",
      pn,
      la,
      payload,
      key,
      iv,
      hp
    );
  }
}

/// Bind an ephemeral local UDP socket matching the address family of peer ip.
// effects: !io
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> bind_any_udp(std::string ip) {
  return net::acr_udp_bind_opt(
    ((al_bytes_find_byte(ip, int64_t{0}, int64_t{58}) >= int64_t{0}) ? "::" : "0.0.0.0"),
    int64_t{0}
  );
}

/// RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID.
[[nodiscard]] std::pair<std::string, std::string> initial_secrets_raw(std::string odcid) {
  const auto init = tls::hkdf_extract(w::hexc("38762cf7f55934b34d179ae6a4c80cadccbb7f0a"), odcid);
  return std::pair<std::string, std::string>{tls::hkdf_expand_label(init, "client in", "", int64_t{32}), tls::hkdf_expand_label(init, "server in", "", int64_t{32})};
}

/// True when a connection has hit its idle timeout or unestablished server handshake timeout.
[[nodiscard]] bool conn_idle_expired(int64_t now, int64_t last_rx, int64_t idle_ms, bool client, int64_t state, int64_t born, int64_t hs_tmo) {
  return ((al_fx_sub(now, last_rx) >= idle_timeout_ns(idle_ms)) ||
    ((!client) && (state == int64_t{0}) && (al_fx_sub(now, born) >= hs_tmo)));
}

/// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
// local
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] bool _x_acr_rt_pid_alive(AlPid<M> p) {
  [[maybe_unused]] const auto _s = al_self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return al_is_pid(p);
  }
}

/// Return t iff local actor p is still alive (zero leaked monitors).
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] bool pid_alive_p(AlPid<M> p) {
  return _x_acr_rt_pid_alive(p);
}

}  // namespace acr_quic_tx

