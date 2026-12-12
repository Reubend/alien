// [Alien pure view (cpp) | 40 fns, 13 structs | 30 effectful]
// effects: spawn=5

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
template <typename R, typename T> inline R al_narrow(T&& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, R>) return static_cast<T&&>(x);
  else if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return R{}; }
  else if constexpr (requires { typename R::value_type; std::declval<const R&>().has_value(); *std::declval<const R&>(); }) {
    if constexpr (requires { x.is_null(); }) return x.is_null() ? R{} : R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));
    else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? R(al_narrow<typename R::value_type>(*x)) : R{};
    else return R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));
  } else if constexpr (requires { x.template try_as<R>(); }) {
    if (const auto* p = x.template try_as<R>()) return *p;
    if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));
    else return R{};
  } else if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_narrow<R>(*x) : R{};
  else if constexpr (!std::is_pointer_v<D> && requires { static_cast<bool>(x); *x; }) return static_cast<bool>(x) ? al_narrow<R>(*x) : R{};
  else if constexpr (!std::is_same_v<R, std::string> && !std::is_same_v<D, std::string> &&
                     requires { typename R::value_type; std::declval<R&>().push_back(std::declval<typename R::value_type>()); } &&
                     requires { x.begin(); x.end(); x.size(); }) {
    R out;
    if constexpr (requires { out.reserve(x.size()); }) out.reserve(x.size());
    for (const auto& e : x) out.push_back(al_narrow<typename R::value_type>(e));
    return out;
  } else { (void)x; return R{}; }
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
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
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
template <typename T> inline bool al_is_sym(const T& x) {
  if constexpr (requires { x.is_sym(); }) return x.is_sym();
  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);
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
inline AlVal al_recv() { return nullptr; }
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
inline AlVal al_monitor(const AlVal&) { return nullptr; }
template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};
template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};
template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };
template <template <typename...> class V, typename Head, typename... Tail>
struct al_find_spec<V, Head, Tail...> {
  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;
};
template <typename T, typename U> inline const T* al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (std::is_same_v<D, T>) return &x;
  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);
  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;
  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();
  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();
  else { (void)x; return nullptr; }
}
template <template <typename...> class V, typename... Alts>
inline auto al_get_if(const std::variant<Alts...>& x) {
  using Match = typename al_find_spec<V, Alts...>::type;
  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);
  else return std::get_if<Match>(&x);
}
template <template <typename...> class V, typename U>
inline auto al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (al_is_spec_of<V, D>::value) return &x;
  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {
    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);
  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();
  else { (void)x; return static_cast<const V<>*>(nullptr); }
}

namespace acr_session {

// export: sessionclosed, make-sessionclosed, sessionclosed-p, sessionclosed-reason, sessionreply, make-sessionreply, sessionreply-p, sessionreply-value, sessionresult, replychan, session-spawn, session-spawn-bounded, session-close, session-call, sessionwire, sessionpeer, session-send, session-recv, select, offer, offer-p, offer-right, session-select, session-offer, boundedchan, boundedreceiver, bounded-chan-new, bounded-chan-send, bounded-chan-recv, bounded-chan-close, protocol, protocolstep, protocolend, protocolsend, protocolrecv, protocoloffer, protocolselect, protocol-dual, protocol-compatible-p, protocol-deadlock-free-p

/// In-band terminal result for an abandoned, crashed or closed session.
struct SessionClosed {
  AlSym reason;
};

[[nodiscard]] inline SessionClosed make_sessionclosed(AlSym reason) {
  return SessionClosed{std::move(reason)};
}

/// A success wrapper distinguishes even a nil payload from abandonment.
template <typename A = AlVal>
struct SessionReply {
  A value;
};

template <typename A>
[[nodiscard]] inline SessionReply<A> make_sessionreply(A value) {
  return SessionReply<A>{std::move(value)};
}

/// Result of a reply or receive, including peer failure.
template <typename A = AlVal>
using SessionResult = AlVal /* SessionReply<A> | SessionClosed */;

/// Per-call wire envelope. The fresh worker pid is the correlation key.
template <typename A = AlVal>
struct SessionAnswer {
  AlPid<AlSym> from;
  SessionResult<A> result;
};

template <typename A = AlVal>
using ReplyFrame = std::variant<SessionAnswer<A>>;

/// A private-to-the-call, typed destination for the worker's single reply.
template <typename A = AlVal>
using ReplyChan = AlPid<ReplyFrame<A>>;

/// Wire protocol for a credited binary conversation (excluding runtime DOWN notices).
template <typename A = AlVal>
struct SessionData {
  AlPid<AlSym> from;
  A value;
};

template <typename A = AlVal>
struct Select {
  AlPid<AlSym> from;
  bool right;
};

template <typename A = AlVal>
struct SessionAck {
  AlPid<AlSym> from;
  int64_t count;
};

template <typename A = AlVal>
struct SessionPending {
  AlPid<AlSym> from;
  int64_t count;
};

template <typename A = AlVal>
struct SessionPeerDown {
  AlPid<AlSym> from;
  AlSym reason;
};

template <typename A = AlVal>
using SessionWire = std::variant<SessionData<A>, Select<A>, SessionAck<A>, SessionPending<A>, SessionPeerDown<A>>;

/// The accepted arm of an external choice.
struct Offer {
  bool right;
};

[[nodiscard]] inline Offer make_offer(bool right) {
  return Offer{std::move(right)};
}

/// The two wire types are fixed together so data receives infer the payload
/// from the endpoint, not from an unrelated caller-chosen return annotation.
/// gate is an endpoint-local sentinel actor retired synchronously the instant
/// this endpoint consumes its peer's terminal DOWN, cleanly separating an
/// already-consumed DOWN from one still in flight in rt_acr_reap_actor.
template <typename Incoming = AlVal, typename Outgoing = AlVal>
struct SessionPeer {
  AlPid<SessionWire<Incoming>> local;
  AlPid<SessionWire<Outgoing>> remote;
  AlPid<AlSym> remote_id;
  int64_t capacity;
  AlPid<AlSym> gate;
};

template <typename Incoming, typename Outgoing>
[[nodiscard]] inline SessionPeer<Incoming, Outgoing> make_sessionpeer(AlPid<SessionWire<Incoming>> local, AlPid<SessionWire<Outgoing>> remote, AlPid<AlSym> remote_id, int64_t capacity, AlPid<AlSym> gate) {
  return SessionPeer<Incoming, Outgoing>{std::move(local), std::move(remote), std::move(remote_id), std::move(capacity), std::move(gate)};
}

/// The private consumer inbox holds only credited data, EOF, producer abort, and local batch count.
template <typename A = AlVal>
struct BoundedItem {
  A value;
};

template <typename A = AlVal>
struct BoundedEnd {};

template <typename A = AlVal>
struct BoundedAbort {
  AlSym reason;
};

template <typename A = AlVal>
struct BoundedPending {
  int64_t count;
};

template <typename A = AlVal>
using BoundedFrame = std::variant<BoundedItem<A>, BoundedEnd<A>, BoundedAbort<A>, BoundedPending<A>>;

/// Single-shot acknowledgement from the coordinator to the producer, also used once as its start-up notice.
struct ChanAck {
  AlPid<AlSym> from;
  AlVal /* bool | SessionClosed */ result;
};

using ChanReply = std::variant<ChanAck>;

/// Pending producer payload parked at the coordinator while credits == 0 (supports nil payloads).
template <typename A = AlVal>
struct NoPendingSend {};

template <typename A = AlVal>
struct HasPendingSend {
  A value;
};

template <typename A = AlVal>
using PendingSend = std::variant<NoPendingSend<A>, HasPendingSend<A>>;

/// Messages delivered to the per-channel credit and atomic handoff coordinator.
template <typename A = AlVal>
struct ChanSendReq {
  AlPid<ChanReply> reply;
  A value;
};

template <typename A = AlVal>
struct ChanCloseReq {
  AlPid<ChanReply> reply;
};

template <typename A = AlVal>
struct ChanCredit {
  AlPid<AlSym> from;
  int64_t count;
};

template <typename A = AlVal>
struct ChanDrained {
  AlPid<AlSym> from;
};

template <typename A = AlVal>
using ChanCtrlMsg = std::variant<ChanSendReq<A>, ChanCloseReq<A>, ChanCredit<A>, ChanDrained<A>>;

/// An actor-local SPSC writer backed by a monitored credit and handoff coordinator.
template <typename A = AlVal>
struct BoundedChan {
  AlPid<ChanReply> owner;
  AlPid<ChanCtrlMsg<A>> ctrl;
  int64_t capacity;
};

template <typename A>
[[nodiscard]] inline BoundedChan<A> make_boundedchan(AlPid<ChanReply> owner, AlPid<ChanCtrlMsg<A>> ctrl, int64_t capacity) {
  return BoundedChan<A>{std::move(owner), std::move(ctrl), std::move(capacity)};
}

/// The read capability belongs to the private consumer worker.
template <typename A = AlVal>
struct BoundedReceiver {
  AlPid<BoundedFrame<A>> reader;
  AlPid<ChanCtrlMsg<A>> ctrl;
  int64_t batch;
};

template <typename A>
[[nodiscard]] inline BoundedReceiver<A> make_boundedreceiver(AlPid<BoundedFrame<A>> reader, AlPid<ChanCtrlMsg<A>> ctrl, int64_t batch) {
  return BoundedReceiver<A>{std::move(reader), std::move(ctrl), std::move(batch)};
}

/// Finite graph node. Payload labels are application-level type names;
/// choice edge order is significant (left then right).
struct ProtocolEnd {};

struct ProtocolSend {
  AlSym label;
  int64_t next;
};

struct ProtocolRecv {
  AlSym label;
  int64_t next;
};

struct ProtocolOffer {
  int64_t left;
  int64_t right;
};

struct ProtocolSelect {
  int64_t left;
  int64_t right;
};

using ProtocolStep = std::variant<ProtocolEnd, ProtocolSend, ProtocolRecv, ProtocolOffer, ProtocolSelect>;

/// Node zero is the initial state; edges are zero-based indices, including back edges.
using Protocol = std::vector<ProtocolStep>;

struct SessionClosed;
template <typename A>
struct SessionReply;
struct Offer;
template <typename Incoming, typename Outgoing>
struct SessionPeer;
template <typename A>
struct BoundedChan;
template <typename A>
struct BoundedReceiver;
template <typename M = AlVal>
[[nodiscard]] AlSym await_down(AlPid<M> peer);
template <typename A = AlVal>
[[nodiscard]] bool chan_ctrl_loop(AlPid<ChanReply> owner, AlPid<BoundedFrame<A>> worker, int64_t credits, PendingSend<A> pending_send, bool waiting_close);
template <typename M = AlVal>
[[nodiscard]] bool _x_acr_rt_pid_alive(AlPid<M> p);

/// Endpoint-local sentinel actor: exits on 'close (when its owning endpoint consumes
/// peer DOWN) or when its owner exits, leaving zero leaked actors or stale mail.
// local
// effects: !actors
[[nodiscard]] bool session_gate_loop(AlPid<AlSym> owner) {
  const auto xar_msg = al_recv(); // recv-match
  if (al_eq(xar_msg, al_sym("close"))) {
    return true;
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto from = al_head(al_tail(xar_msg));
    if (al_equal(from, owner)) {
      return true;
    }
  }
  return false;
}

/// Spawn a sentinel gate actor bound to owner's lifetime.
// local
// effects: !actors
[[nodiscard]] AlPid<AlSym> session_spawn_gate(AlPid<AlSym> owner) {
  return al_spawn([=]() -> AlVal {
    (void)(al_monitor(owner));
    return session_gate_loop(owner);
  }, nullptr);
}

/// Discard any unread mail in an exiting worker's private mailbox before retiring its gate
/// so ALIEN_ACR_MAX_MBOX=4 always has headroom for the gate's DOWN notice.
// local
// effects: !actors
[[nodiscard]] bool session_drain_all() {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return true;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    return session_drain_all();
  }
}

/// Synchronously retire gate and consume its DOWN so (__acr_rt_pid_alive gate) is guaranteed
/// nil before returning and zero stale notices or live-actor slots remain.
// local
// effects: !actors
[[nodiscard]] bool session_retire_gate(AlPid<AlSym> gate) {
  if (!_x_acr_rt_pid_alive(gate)) {
    return true;
  } else {
    (void)(al_monitor(gate));
    (void)(al_send(gate, al_sym("close")));
    (void)(await_down(gate));
    return true;
  }
}

/// Start a local typed worker with an explicit per-lane credit window.
/// Each endpoint monitors its peer; call session-close or receive DOWN to finish cleanly.
// effects: (!actors !e)
template <typename Incoming = AlVal, typename Outgoing = AlVal, typename Ignored = AlVal>
[[nodiscard]] SessionPeer<Incoming, Outgoing> session_spawn_bounded(int64_t capacity, std::type_identity_t<std::function<Ignored(SessionPeer<Outgoing, Incoming>)>> worker) {
  if (capacity <= int64_t{0}) {
    throw std::runtime_error(al_str("session-spawn-bounded: capacity must be positive"));
  } else {
    const AlPid<AlSym> owner_id = al_self();
    const AlPid<SessionWire<Incoming>> owner = al_self();
    const auto owner_gate = session_spawn_gate(owner_id);
    const auto raw_peer = al_spawn([=]() -> AlVal {
      (void)(al_monitor(owner));
      const AlPid<SessionWire<Outgoing>> local = al_self();
      const AlPid<AlSym> local_id = al_self();
      const auto peer_gate = session_spawn_gate(local_id);
      (void)(al_send(local, SessionAck{owner_id, capacity}));
      (void)(worker(make_sessionpeer(local, owner, owner_id, capacity, peer_gate)));
      (void)(session_drain_all());
      return session_retire_gate(peer_gate);
    }, nullptr);
    const AlPid<AlSym> peer_id = raw_peer;
    const AlPid<SessionWire<Outgoing>> peer = raw_peer;
    (void)(al_monitor(peer));
    (void)(al_send(owner, SessionAck{peer_id, capacity}));
    return make_sessionpeer(owner, peer, peer_id, capacity, owner_gate);
  }
}

/// Start a local typed worker with a default credit window of 2 per lane
/// (safe under ALIEN_ACR_MAX_MBOX=4).
// effects: (!actors !e)
template <typename Incoming = AlVal, typename Outgoing = AlVal, typename Ignored = AlVal>
[[nodiscard]] SessionPeer<Incoming, Outgoing> session_spawn(std::type_identity_t<std::function<Ignored(SessionPeer<Outgoing, Incoming>)>> worker) {
  return session_spawn_bounded(int64_t{2}, worker);
}

/// Consume the worker's terminal notification so successful calls leave no DOWN behind.
// local
// effects: !actors
template <typename M>
[[nodiscard]] AlSym await_down(AlPid<M> peer) {
  const auto xar_msg = al_recv(); // recv-match
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto from = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_equal(from, peer)) {
      return reason;
    }
  }
  return {};
}

/// Run a call in a fresh, gated worker. Returning nil abandons the reply;
/// returning a result publishes it once, before the worker exits. Crashes
/// and normal abandonment need no timeout or cooperation from the worker.
// effects: (!actors !e)
template <typename Req = AlVal, typename Res = AlVal>
[[nodiscard]] SessionResult<Res> session_call(std::type_identity_t<std::function<std::optional<SessionResult<Res>>(Req)>> handler, Req request) {
  const ReplyChan<Res> reply_to = al_self();
  const AlPid<AlSym> worker = al_spawn([=]() -> AlVal {
    (void)(al_monitor(reply_to));
    const auto xar_msg = al_recv(); // recv-match
    if (al_eq(xar_msg, al_sym("start"))) {
      const auto result = handler(request);
      if (al_is_null(result)) {
        return nullptr;
      } else {
        return al_send(reply_to, SessionAnswer{al_self(), result});
      }
    }
    if (al_is_pair(xar_msg) &&
      al_eq(al_head(xar_msg), al_sym("down")) &&
      (al_is_pair(al_tail(xar_msg)) &&
        (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
      const auto from = al_head(al_tail(xar_msg));
      if (al_equal(from, reply_to)) {
        return nullptr;
      }
    }
    return nullptr;
  }, nullptr);
  (void)(al_monitor(worker));
  (void)(al_send(worker, al_sym("start")));
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<SessionAnswer>(xar_msg)) {
    const auto from = xar_v->from;
    const auto result = xar_v->result;
    if (al_equal(from, worker)) {
      (void)(await_down(worker));
      return result;
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto from = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_equal(from, worker)) {
      return make_sessionclosed(reason);
    }
  }
  return {};
}

/// Drain any queued credit acks and local pending credit counters from peer without blocking.
// local
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] bool session_drain_acks(AlPid<M> peer) {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return true;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<SessionAck>(xar_m)) {
      const auto from = xar_v->from;
      if (al_equal(from, peer)) {
        return session_drain_acks(peer);
      }
    }
    if (const auto* xar_v = al_get_if<SessionPending>(xar_m)) {
      const auto from = xar_v->from;
      if (al_equal(from, peer)) {
        return session_drain_acks(peer);
      }
    }
    return false;
  }
}

/// Pop any local unacknowledged receive count for peer without blocking.
// local
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] int64_t session_pop_pending(AlPid<M> peer) {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return int64_t{0};
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<SessionPending>(xar_m)) {
      const auto from = xar_v->from;
      const auto count = xar_v->count;
      if (al_equal(from, peer)) {
        return count;
      }
    }
    return {};
  }
}

/// Batch returned credits by the lane capacity so at most one SessionAck is ever in flight per lane
/// and endpoint mailbox occupancy never exceeds capacity + 2 (so capacity 2 fits ALIEN_ACR_MAX_MBOX=4).
// local
// effects: !actors
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] bool session_return_credit(AlPid<SessionWire<A>> owner, AlPid<SessionWire<B>> peer, AlPid<AlSym> peer_id, int64_t cap) {
  if (cap <= int64_t{1}) {
    (void)(al_send(peer, SessionAck{al_self(), int64_t{1}}));
    return true;
  } else {
    const auto n = al_fx_add(session_pop_pending(peer), int64_t{1});
    if (n >= cap) {
      (void)(al_send(peer, SessionAck{al_self(), n}));
      return true;
    } else {
      (void)(al_send(owner, SessionPending{peer_id, n}));
      return true;
    }
  }
}

/// Spend one outgoing credit before sending a frame; record peer DOWN if observed, and fail
/// immediately if this endpoint's gate is already retired (peer DOWN already consumed).
// local
// effects: !actors
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] bool session_spend(SessionPeer<A, B> endpoint) {
  const auto owner = endpoint.local;
  const auto peer = endpoint.remote;
  const auto gate = endpoint.gate;
  if ((!(al_equal(al_self(), owner))) || (!_x_acr_rt_pid_alive(gate))) {
    return false;
  } else {
    const auto dead = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
      if (al_is_null(xar_msg)) {
        return nullptr;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<SessionPeerDown>(xar_m)) {
          const auto from = xar_v->from;
          const auto reason = xar_v->reason;
          if (al_equal(from, peer)) {
            (void)(al_send(owner, SessionPeerDown{from, reason}));
            return true;
          }
        }
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto from = al_head(al_tail(xar_m));
          const auto reason = al_head(al_tail(al_tail(xar_m)));
          if (al_equal(from, peer)) {
            (void)(session_drain_acks(peer));
            (void)(al_send(owner, SessionPeerDown{from, reason}));
            return true;
          }
        }
        return nullptr;
      }
    }();
    if (al_truthy(dead)) {
      return false;
    } else {
      const auto xar_msg = al_recv(); // recv-match
      if (const auto* xar_v = al_get_if<SessionAck>(xar_msg)) {
        const auto from = xar_v->from;
        const auto count = xar_v->count;
        if (al_equal(from, peer)) {
          if (count > int64_t{1}) {
            (void)(al_send(owner, SessionAck{from, al_fx_sub(count, int64_t{1})}));
          }
          return true;
        }
      }
      if (const auto* xar_v = al_get_if<SessionPeerDown>(xar_msg)) {
        const auto from = xar_v->from;
        const auto reason = xar_v->reason;
        if (al_equal(from, peer)) {
          (void)(al_send(owner, SessionPeerDown{from, reason}));
          return false;
        }
      }
      if (al_is_pair(xar_msg) &&
        al_eq(al_head(xar_msg), al_sym("down")) &&
        (al_is_pair(al_tail(xar_msg)) &&
          (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
        const auto from = al_head(al_tail(xar_msg));
        const auto reason = al_head(al_tail(al_tail(xar_msg)));
        if (al_equal(from, peer)) {
          (void)(session_drain_acks(peer));
          (void)(al_send(owner, SessionPeerDown{from, reason}));
          return false;
        }
      }
      return false;
    }
  }
}

/// Send a credited typed data step to the peer in a local session.
// effects: !actors
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] bool session_send(SessionPeer<A, B> endpoint, B value) {
  if (session_spend(endpoint)) {
    (void)(al_send(endpoint.remote, SessionData{al_self(), value}));
    return true;
  } else {
    return false;
  }
}

/// Receive the next frame from a monitored peer, returning batched credit. A choice
/// in a data step is an error, rather than a message to skip past.
// effects: !actors
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] SessionResult<A> session_recv(SessionPeer<A, B> endpoint) {
  const auto owner = endpoint.local;
  const auto peer = endpoint.remote;
  const auto peer_id = endpoint.remote_id;
  const auto cap = endpoint.capacity;
  const auto gate = endpoint.gate;
  if (!(al_equal(al_self(), owner))) {
    return make_sessionclosed(al_sym("not-owner"));
  } else if (!_x_acr_rt_pid_alive(gate)) {
    return make_sessionclosed(al_sym("closed"));
  } else {
    const auto xar_msg = al_recv(); // recv-match
    if (const auto* xar_v = al_get_if<SessionData>(xar_msg)) {
      const auto from = xar_v->from;
      const auto value = xar_v->value;
      if (al_equal(from, peer)) {
        (void)(session_return_credit(owner, peer, peer_id, cap));
        return make_sessionreply(value);
      }
    }
    if (const auto* xar_v = al_get_if<Select>(xar_msg)) {
      const auto from = xar_v->from;
      if (al_equal(from, peer)) {
        (void)(session_return_credit(owner, peer, peer_id, cap));
        return make_sessionclosed(al_sym("protocol"));
      }
    }
    if (const auto* xar_v = al_get_if<SessionPeerDown>(xar_msg)) {
      const auto from = xar_v->from;
      const auto reason = xar_v->reason;
      if (al_equal(from, peer)) {
        (void)(session_drain_acks(peer));
        (void)(session_retire_gate(gate));
        return make_sessionclosed(reason);
      }
    }
    if (al_is_pair(xar_msg) &&
      al_eq(al_head(xar_msg), al_sym("down")) &&
      (al_is_pair(al_tail(xar_msg)) &&
        (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
      const auto from = al_head(al_tail(xar_msg));
      const auto reason = al_head(al_tail(al_tail(xar_msg)));
      if (al_equal(from, peer)) {
        (void)(session_drain_acks(peer));
        (void)(session_retire_gate(gate));
        return make_sessionclosed(reason);
      }
    }
    return {};
  }
}

/// Choose the next branch (nil left, t right) for both session participants.
// effects: !actors
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] bool session_select(SessionPeer<A, B> endpoint, bool right) {
  if (session_spend(endpoint)) {
    (void)(al_send(endpoint.remote, Select{al_self(), right}));
    return true;
  } else {
    return false;
  }
}

/// Accept the peer's choice, returning batched credit, or report a wrong step or peer exit.
// effects: !actors
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] AlVal /* Offer | SessionClosed */ session_offer(SessionPeer<A, B> endpoint) {
  const auto owner = endpoint.local;
  const auto peer = endpoint.remote;
  const auto peer_id = endpoint.remote_id;
  const auto cap = endpoint.capacity;
  const auto gate = endpoint.gate;
  if (!(al_equal(al_self(), owner))) {
    return make_sessionclosed(al_sym("not-owner"));
  } else if (!_x_acr_rt_pid_alive(gate)) {
    return make_sessionclosed(al_sym("closed"));
  } else {
    const auto xar_msg = al_recv(); // recv-match
    if (const auto* xar_v = al_get_if<Select>(xar_msg)) {
      const auto from = xar_v->from;
      const auto right = xar_v->right;
      if (al_equal(from, peer)) {
        (void)(session_return_credit(owner, peer, peer_id, cap));
        return make_offer(right);
      }
    }
    if (const auto* xar_v = al_get_if<SessionData>(xar_msg)) {
      const auto from = xar_v->from;
      if (al_equal(from, peer)) {
        (void)(session_return_credit(owner, peer, peer_id, cap));
        return make_sessionclosed(al_sym("protocol"));
      }
    }
    if (const auto* xar_v = al_get_if<SessionPeerDown>(xar_msg)) {
      const auto from = xar_v->from;
      const auto reason = xar_v->reason;
      if (al_equal(from, peer)) {
        (void)(session_drain_acks(peer));
        (void)(session_retire_gate(gate));
        return make_sessionclosed(reason);
      }
    }
    if (al_is_pair(xar_msg) &&
      al_eq(al_head(xar_msg), al_sym("down")) &&
      (al_is_pair(al_tail(xar_msg)) &&
        (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
      const auto from = al_head(al_tail(xar_msg));
      const auto reason = al_head(al_tail(al_tail(xar_msg)));
      if (al_equal(from, peer)) {
        (void)(session_drain_acks(peer));
        (void)(session_retire_gate(gate));
        return make_sessionclosed(reason);
      }
    }
    return {};
  }
}

/// Drain remaining peer frames and credits until the peer's terminal DOWN arrives,
/// then retire the endpoint gate so subsequent calls return SessionClosed 'closed immediately.
// local
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] AlVal /* bool | SessionClosed */ session_join_peer(AlPid<M> peer, AlPid<AlSym> gate) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<SessionPeerDown>(xar_msg)) {
    const auto from = xar_v->from;
    const auto reason = xar_v->reason;
    if (al_equal(from, peer)) {
      (void)(session_drain_acks(peer));
      (void)(session_retire_gate(gate));
      if (al_eq(reason, al_sym("normal"))) {
        return true;
      } else {
        return make_sessionclosed(reason);
      }
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto from = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_equal(from, peer)) {
      (void)(session_drain_acks(peer));
      (void)(session_retire_gate(gate));
      if (al_eq(reason, al_sym("normal"))) {
        return true;
      } else {
        return make_sessionclosed(reason);
      }
    }
  }
  if (const auto* xar_v = al_get_if<SessionAck>(xar_msg)) {
    const auto from = xar_v->from;
    if (al_equal(from, peer)) {
      return session_join_peer(peer, gate);
    }
  }
  if (const auto* xar_v = al_get_if<SessionPending>(xar_msg)) {
    const auto from = xar_v->from;
    if (al_equal(from, peer)) {
      return session_join_peer(peer, gate);
    }
  }
  if (const auto* xar_v = al_get_if<SessionData>(xar_msg)) {
    const auto from = xar_v->from;
    if (al_equal(from, peer)) {
      return session_join_peer(peer, gate);
    }
  }
  if (const auto* xar_v = al_get_if<Select>(xar_msg)) {
    const auto from = xar_v->from;
    if (al_equal(from, peer)) {
      return session_join_peer(peer, gate);
    }
  }
  return {};
}

/// Finish a local session cleanly when the owner ends on send/select, draining
/// remaining credits and consuming the peer's DOWN notice with zero stale messages.
// effects: !actors
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] AlVal /* bool | SessionClosed */ session_close(SessionPeer<A, B> endpoint) {
  const auto peer = endpoint.remote;
  const auto gate = endpoint.gate;
  if (!(al_equal(al_self(), endpoint.local))) {
    return make_sessionclosed(al_sym("not-owner"));
  } else if (!_x_acr_rt_pid_alive(gate)) {
    return make_sessionclosed(al_sym("closed"));
  } else {
    return session_join_peer(peer, gate);
  }
}

/// Return t iff the coordinator holds an unacknowledged producer send waiting for credit.
// local
template <typename A = AlVal>
[[nodiscard]] bool pending_send_p(PendingSend<A> ps) {
  const auto xar_m = ps;
  if (const auto* xar_v = std::get_if<HasPendingSend<A>>(&xar_m)) {
    (void)xar_v;
    return true;
  }
  if (const auto* xar_v = std::get_if<NoPendingSend<A>>(&xar_m)) {
    (void)xar_v;
    return false;
  }
  return false;
}

/// After the producer exits without completing EOF, wait until a free slot is guaranteed (via credit
/// return if sent is nil), deliver BoundedAbort once, and exit once the consumer exits.
// local
// effects: !actors
template <typename A = AlVal>
[[nodiscard]] bool chan_ctrl_owner_dead(AlPid<BoundedFrame<A>> worker, AlSym reason, bool sent) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<ChanCredit>(xar_msg)) {
    const auto from = xar_v->from;
    if (al_equal(from, worker)) {
      if (sent) {
        return chan_ctrl_owner_dead(worker, reason, true);
      } else {
        (void)(al_send(worker, BoundedAbort{reason}));
        return chan_ctrl_owner_dead(worker, reason, true);
      }
    }
  }
  if (const auto* xar_v = al_get_if<ChanDrained>(xar_msg)) {
    const auto from = xar_v->from;
    if (al_equal(from, worker)) {
      return chan_ctrl_owner_dead(worker, reason, true);
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto from = al_head(al_tail(xar_msg));
    if (al_equal(from, worker)) {
      return true;
    }
  }
  return false;
}

/// After the consumer dies before close, answer further sends immediately with SessionClosed;
/// answer the producer's close the same way and exit, or exit once the producer terminates.
// local
// effects: !actors
[[nodiscard]] bool chan_ctrl_dead(AlPid<ChanReply> owner, AlSym reason) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<ChanSendReq>(xar_msg)) {
    const auto reply = xar_v->reply;
    (void)(al_send(reply, ChanAck{al_self(), make_sessionclosed(reason)}));
    return chan_ctrl_dead(owner, reason);
  }
  if (const auto* xar_v = al_get_if<ChanCloseReq>(xar_msg)) {
    const auto reply = xar_v->reply;
    (void)(al_send(reply, ChanAck{al_self(), make_sessionclosed(reason)}));
    return true;
  }
  if (const auto* xar_v = al_get_if<ChanCredit>(xar_msg)) {
    (void)xar_v;
    return chan_ctrl_dead(owner, reason);
  }
  if (const auto* xar_v = al_get_if<ChanDrained>(xar_msg)) {
    (void)xar_v;
    return chan_ctrl_dead(owner, reason);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto from = al_head(al_tail(xar_msg));
    if (al_equal(from, owner)) {
      return true;
    }
  }
  return false;
}

/// Wait for consumer exit after BoundedEnd has already been delivered atomically by the coordinator, then
/// answer the close and exit. If the producer dies first, the consumer already has BoundedEnd and exits cleanly.
// local
// effects: !actors
template <typename A = AlVal>
[[nodiscard]] bool chan_ctrl_joining(AlPid<ChanReply> owner, AlPid<BoundedFrame<A>> worker, bool drained) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<ChanCredit>(xar_msg)) {
    const auto from = xar_v->from;
    if (al_equal(from, worker)) {
      return chan_ctrl_joining(owner, worker, drained);
    }
  }
  if (const auto* xar_v = al_get_if<ChanDrained>(xar_msg)) {
    const auto from = xar_v->from;
    if (al_equal(from, worker)) {
      return chan_ctrl_joining(owner, worker, true);
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto from = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_equal(from, worker)) {
      if (drained && al_eq(reason, al_sym("normal"))) {
        (void)(al_send(owner, ChanAck{al_self(), true}));
      } else {
        (void)(al_send(owner, ChanAck{al_self(), make_sessionclosed(reason)}));
      }
      return true;
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto from = al_head(al_tail(xar_msg));
    if (al_equal(from, owner)) {
      return true;
    }
  }
  return false;
}

/// Receive the next control or lifecycle event for the bounded channel coordinator.
// local
// effects: !actors
template <typename A = AlVal>
[[nodiscard]] bool chan_ctrl_recv(AlPid<ChanReply> owner, AlPid<BoundedFrame<A>> worker, int64_t credits, PendingSend<A> pending_send, bool waiting_close) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<ChanSendReq>(xar_msg)) {
    const auto reply = xar_v->reply;
    const auto value = xar_v->value;
    if (credits > int64_t{0}) {
      (void)(al_send(worker, BoundedItem{value}));
      (void)(al_send(reply, ChanAck{al_self(), true}));
      return chan_ctrl_loop(
        owner,
        worker,
        al_fx_sub(credits, int64_t{1}),
        NoPendingSend<AlVal>{},
        false
      );
    } else {
      return chan_ctrl_loop(owner, worker, credits, HasPendingSend{value}, false);
    }
  }
  if (const auto* xar_v = al_get_if<ChanCloseReq>(xar_msg)) {
    [[maybe_unused]] const auto _reply = xar_v->reply;
    if (credits > int64_t{0}) {
      (void)(al_send(worker, BoundedEnd<AlVal>{}));
      return chan_ctrl_joining(owner, worker, false);
    } else {
      return chan_ctrl_loop(owner, worker, credits, NoPendingSend<AlVal>{}, true);
    }
  }
  if (const auto* xar_v = al_get_if<ChanCredit>(xar_msg)) {
    const auto from = xar_v->from;
    const auto count = xar_v->count;
    if (al_equal(from, worker)) {
      return chan_ctrl_loop(owner, worker, al_fx_add(credits, count), pending_send, waiting_close);
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto from = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_equal(from, worker)) {
      if (waiting_close) {
        (void)(al_send(owner, ChanAck{al_self(), make_sessionclosed(reason)}));
        return true;
      } else if (pending_send_p(pending_send)) {
        (void)(al_send(owner, ChanAck{al_self(), make_sessionclosed(reason)}));
        return chan_ctrl_dead(owner, reason);
      } else {
        return chan_ctrl_dead(owner, reason);
      }
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto from = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_equal(from, owner)) {
      if (credits > int64_t{0}) {
        (void)(al_send(worker, BoundedAbort{reason}));
        return chan_ctrl_owner_dead(worker, reason, true);
      } else {
        return chan_ctrl_owner_dead(worker, reason, false);
      }
    }
  }
  return false;
}

/// Coordinate bounded channel credits and atomic frame/EOF handoff so credits never leak when a
/// producer raises or dies, consumer mailboxes never exceed capacity, and neither side is orphaned.
// local
// effects: !actors
template <typename A>
[[nodiscard]] bool chan_ctrl_loop(AlPid<ChanReply> owner, AlPid<BoundedFrame<A>> worker, int64_t credits, PendingSend<A> pending_send, bool waiting_close) {
  const auto xar_m = pending_send;
  if (const auto* xar_v = std::get_if<HasPendingSend<A>>(&xar_m)) {
    const auto value = xar_v->value;
    if (credits > int64_t{0}) {
      (void)(al_send(worker, BoundedItem{value}));
      (void)(al_send(owner, ChanAck{al_self(), true}));
      return chan_ctrl_loop(
        owner,
        worker,
        al_fx_sub(credits, int64_t{1}),
        NoPendingSend<AlVal>{},
        false
      );
    } else {
      return chan_ctrl_recv(owner, worker, credits, pending_send, false);
    }
  }
  if (const auto* xar_v = std::get_if<NoPendingSend<A>>(&xar_m)) {
    (void)xar_v;
    if (waiting_close && (credits > int64_t{0})) {
      (void)(al_send(worker, BoundedEnd<AlVal>{}));
      return chan_ctrl_joining(owner, worker, false);
    } else {
      return chan_ctrl_recv(owner, worker, credits, pending_send, waiting_close);
    }
  }
  return false;
}

/// Start a credit coordinator that spawns and monitors the private consumer itself and then reports ready, so
/// neither actor can be orphaned: a producer that dies at any point leaves the coordinator to abort the consumer,
/// and a failed consumer spawn ends the coordinator, which this call raises as an error. Consumer credit returns
/// are batched at ceil(capacity/2) so at most 2 credit messages can be in flight, preserving mailbox headroom
/// for DOWN even when capacity == ALIEN_ACR_MAX_MBOX.
// effects: (!actors !e)
template <typename A = AlVal, typename Ignored = AlVal>
[[nodiscard]] BoundedChan<A> bounded_chan_new(int64_t capacity, std::type_identity_t<std::function<Ignored(BoundedReceiver<A>)>> consume) {
  if (capacity <= int64_t{0}) {
    throw std::runtime_error(al_str("bounded-chan-new: capacity must be positive"));
  } else {
    const AlPid<ChanReply> owner = al_self();
    const auto batch = al_fx_add(al_fx_div(capacity, int64_t{2}), (capacity & int64_t{1}));
    const AlPid<ChanCtrlMsg<A>> ctrl = al_spawn([=]() -> AlVal {
      (void)(al_monitor(owner));
      const AlPid<ChanCtrlMsg<A>> me = al_self();
      const auto raw_worker = al_spawn([=]() -> AlVal {
        const AlPid<BoundedFrame<A>> reader = al_self();
        return consume(make_boundedreceiver(reader, me, batch));
      }, nullptr);
      const AlPid<BoundedFrame<A>> worker = raw_worker;
      (void)(al_monitor(worker));
      (void)(al_send(owner, ChanAck{al_self(), true}));
      return chan_ctrl_loop(owner, worker, capacity, NoPendingSend<AlVal>{}, false);
    }, nullptr);
    (void)(al_monitor(ctrl));
    const auto xar_msg = al_recv(); // recv-match
    if (const auto* xar_v = al_get_if<ChanAck>(xar_msg)) {
      const auto from = xar_v->from;
      if (al_equal(from, ctrl)) {
        return make_boundedchan(owner, ctrl, capacity);
      }
    }
    if (al_is_pair(xar_msg) &&
      al_eq(al_head(xar_msg), al_sym("down")) &&
      (al_is_pair(al_tail(xar_msg)) &&
        (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
      const auto from = al_head(al_tail(xar_msg));
      const auto reason = al_head(al_tail(al_tail(xar_msg)));
      if (al_equal(from, ctrl)) {
        throw std::runtime_error(al_str(al_cat("bounded-chan-new: coordinator exited before start: ", al_str(reason))));
      }
    }
    return {};
  }
}

/// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p).
/// Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
// local
// effects: !actors
template <typename M>
[[nodiscard]] bool _x_acr_rt_pid_alive(AlPid<M> p) {
  [[maybe_unused]] const auto _s = al_self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return al_is_pid(p);
  }
}

/// Answer an operation on a coordinator that has exited. A finished close already consumed its DOWN; the DOWN
/// of a coordinator that crashed or was killed is consumed here once it has arrived, reporting its reason.
// local
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] SessionClosed chan_exited_result(AlPid<M> ctrl) {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return make_sessionclosed(al_sym("closed"));
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto from = al_head(al_tail(xar_m));
      const auto reason = al_head(al_tail(al_tail(xar_m)));
      if (al_equal(from, ctrl)) {
        return make_sessionclosed(reason);
      }
    }
    return {};
  }
}

/// Atomically enqueue an item through the coordinator, blocking only when no credit is available.
/// Sends after SessionClosed or after close return SessionClosed immediately without blocking.
// effects: !actors
template <typename A = AlVal>
[[nodiscard]] AlVal /* bool | SessionClosed */ bounded_chan_send(BoundedChan<A> ch, A value) {
  const auto owner = ch.owner;
  const auto ctrl = ch.ctrl;
  if (!(al_equal(al_self(), owner))) {
    return make_sessionclosed(al_sym("not-owner"));
  } else if (!_x_acr_rt_pid_alive(ctrl)) {
    return chan_exited_result(ctrl);
  } else {
    (void)(al_send(ctrl, ChanSendReq{owner, value}));
    const auto xar_msg = al_recv(); // recv-match
    if (const auto* xar_v = al_get_if<ChanAck>(xar_msg)) {
      const auto from = xar_v->from;
      const auto result = xar_v->result;
      if (al_equal(from, ctrl)) {
        return result;
      }
    }
    if (al_is_pair(xar_msg) &&
      al_eq(al_head(xar_msg), al_sym("down")) &&
      (al_is_pair(al_tail(xar_msg)) &&
        (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
      const auto from = al_head(al_tail(xar_msg));
      const auto reason = al_head(al_tail(al_tail(xar_msg)));
      if (al_equal(from, ctrl)) {
        return make_sessionclosed(reason);
      }
    }
    return {};
  }
}

/// Pop any local batched credit count without blocking.
// local
// effects: !actors
[[nodiscard]] int64_t bounded_pop_pending() {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return int64_t{0};
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<BoundedPending>(xar_m)) {
      const auto count = xar_v->count;
      return count;
    }
    return {};
  }
}

/// Consume the next item in FIFO order, batching credit returns so at most
/// two credit messages can be in flight at once. EOF and producer abort are final.
// effects: !actors
template <typename A = AlVal>
[[nodiscard]] SessionResult<A> bounded_chan_recv(BoundedReceiver<A> receiver) {
  const auto reader = receiver.reader;
  const auto ctrl = receiver.ctrl;
  const auto batch = receiver.batch;
  if (!(al_equal(al_self(), reader))) {
    return make_sessionclosed(al_sym("not-owner"));
  } else {
    const auto xar_msg = al_recv(); // recv-match
    if (const auto* xar_v = al_get_if<BoundedItem>(xar_msg)) {
      const auto value = xar_v->value;
      if (batch <= int64_t{1}) {
        (void)(al_send(ctrl, ChanCredit{al_self(), int64_t{1}}));
      } else {
        const auto n = al_fx_add(bounded_pop_pending(), int64_t{1});
        if (n >= batch) {
          (void)(al_send(ctrl, ChanCredit{al_self(), n}));
        } else {
          (void)(al_send(reader, BoundedPending{n}));
        }
      }
      return make_sessionreply(value);
    }
    if (const auto* xar_v = al_get_if<BoundedEnd>(xar_msg)) {
      (void)xar_v;
      (void)(bounded_pop_pending());
      (void)(al_send(ctrl, ChanDrained{al_self()}));
      return make_sessionclosed(al_sym("closed"));
    }
    if (const auto* xar_v = al_get_if<BoundedAbort>(xar_msg)) {
      const auto reason = xar_v->reason;
      (void)(bounded_pop_pending());
      return make_sessionclosed(reason);
    }
    return {};
  }
}

/// Atomically send credited EOF through the coordinator, join the consumer, and consume the coordinator's
/// DOWN, so a finished close leaves no actor behind even in a long-lived producer. Closes or sends after
/// close or SessionClosed return SessionClosed immediately without blocking.
// effects: !actors
template <typename A = AlVal>
[[nodiscard]] AlVal /* bool | SessionClosed */ bounded_chan_close(BoundedChan<A> ch) {
  const auto owner = ch.owner;
  const auto ctrl = ch.ctrl;
  if (!(al_equal(al_self(), owner))) {
    return make_sessionclosed(al_sym("not-owner"));
  } else if (!_x_acr_rt_pid_alive(ctrl)) {
    return chan_exited_result(ctrl);
  } else {
    (void)(al_send(ctrl, ChanCloseReq{owner}));
    const auto xar_msg = al_recv(); // recv-match
    if (const auto* xar_v = al_get_if<ChanAck>(xar_msg)) {
      const auto from = xar_v->from;
      const auto res = xar_v->result;
      if (al_equal(from, ctrl)) {
        (void)(await_down(ctrl));
        return res;
      }
    }
    if (al_is_pair(xar_msg) &&
      al_eq(al_head(xar_msg), al_sym("down")) &&
      (al_is_pair(al_tail(xar_msg)) &&
        (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
      const auto from = al_head(al_tail(xar_msg));
      const auto reason = al_head(al_tail(al_tail(xar_msg)));
      if (al_equal(from, ctrl)) {
        return make_sessionclosed(reason);
      }
    }
    return {};
  }
}

/// Swap node directions without changing the graph topology or labels.
// local
[[nodiscard]] ProtocolStep dual_step(ProtocolStep step) {
  const auto xar_m = step;
  if (const auto* xar_v = std::get_if<ProtocolEnd>(&xar_m)) {
    (void)xar_v;
    return step;
  }
  if (const auto* xar_v = std::get_if<ProtocolSend>(&xar_m)) {
    const auto label = xar_v->label;
    const auto next = xar_v->next;
    return ProtocolRecv{label, next};
  }
  if (const auto* xar_v = std::get_if<ProtocolRecv>(&xar_m)) {
    const auto label = xar_v->label;
    const auto next = xar_v->next;
    return ProtocolSend{label, next};
  }
  if (const auto* xar_v = std::get_if<ProtocolOffer>(&xar_m)) {
    const auto left = xar_v->left;
    const auto right = xar_v->right;
    return ProtocolSelect{left, right};
  }
  if (const auto* xar_v = std::get_if<ProtocolSelect>(&xar_m)) {
    const auto left = xar_v->left;
    const auto right = xar_v->right;
    return ProtocolOffer{left, right};
  }
  return {};
}

/// Build the vector of dual nodes in original index order without apply-arity limits.
// local
[[nodiscard]] Protocol dual_nodes(Protocol p, int64_t i, int64_t n, Protocol acc) {
  if (i >= n) {
    return acc;
  } else {
    return dual_nodes(p, al_fx_add(i, int64_t{1}), n, al_put(acc, i, dual_step(al_at(p, i))));
  }
}

/// Construct the dual finite automaton, leaving malformed edges for validation.
[[nodiscard]] Protocol protocol_dual(Protocol p) {
  return dual_nodes(p, int64_t{0}, al_len(p), p);
}

/// Check that a state reference is valid before indexing.
// local
[[nodiscard]] bool valid_index(int64_t i, int64_t n) {
  return ((i >= int64_t{0}) && (i < n));
}

/// Reject malformed edges, even in unreachable states.
// local
[[nodiscard]] bool valid_nodes(Protocol p, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    return (al_truthy([&]() -> AlVal {
        const auto xar_m = al_at(p, i);
        if (const auto* xar_v = al_get_if<ProtocolEnd>(xar_m)) {
          (void)xar_v;
          return true;
        }
        if (const auto* xar_v = al_get_if<ProtocolSend>(xar_m)) {
          const auto next = xar_v->next;
          return valid_index(next, n);
        }
        if (const auto* xar_v = al_get_if<ProtocolRecv>(xar_m)) {
          const auto next = xar_v->next;
          return valid_index(next, n);
        }
        if (const auto* xar_v = al_get_if<ProtocolOffer>(xar_m)) {
          const auto l = xar_v->left;
          const auto r = xar_v->right;
          return (valid_index(l, n) && valid_index(r, n));
        }
        if (const auto* xar_v = al_get_if<ProtocolSelect>(xar_m)) {
          const auto l = xar_v->left;
          const auto r = xar_v->right;
          return (valid_index(l, n) && valid_index(r, n));
        }
        return nullptr;
      }()) &&
      valid_nodes(p, al_fx_add(i, int64_t{1}), n));
  }
}

/// Compare one pair of node heads and enqueue their continuations.
/// Nil is an empty worklist, not a mismatch, so mismatch uses a symbol.
// local
[[nodiscard]] AlVal /* AlSym | std::vector<std::pair<int64_t, int64_t>> */ dual_edges(ProtocolStep a, ProtocolStep b, std::vector<std::pair<int64_t, int64_t>> todo) {
  const auto xar_m = al_cons(a, b);
  if (al_is_pair(xar_m) && (al_get_if<ProtocolEnd>(al_head(xar_m)) != nullptr) && (al_get_if<ProtocolEnd>(al_tail(xar_m)) != nullptr)) {
    return todo;
  }
  if (al_is_pair(xar_m) && (al_get_if<ProtocolSend>(al_head(xar_m)) != nullptr) && (al_get_if<ProtocolRecv>(al_tail(xar_m)) != nullptr)) {
    const auto l = (*al_get_if<ProtocolSend>(al_head(xar_m))).label;
    const auto n = (*al_get_if<ProtocolSend>(al_head(xar_m))).next;
    const auto r = (*al_get_if<ProtocolRecv>(al_tail(xar_m))).label;
    const auto m = (*al_get_if<ProtocolRecv>(al_tail(xar_m))).next;
    if (al_eq(l, r)) {
      return al_cons(al_cons(n, m), todo);
    } else {
      return al_sym("mismatch");
    }
  }
  if (al_is_pair(xar_m) && (al_get_if<ProtocolRecv>(al_head(xar_m)) != nullptr) && (al_get_if<ProtocolSend>(al_tail(xar_m)) != nullptr)) {
    const auto l = (*al_get_if<ProtocolRecv>(al_head(xar_m))).label;
    const auto n = (*al_get_if<ProtocolRecv>(al_head(xar_m))).next;
    const auto r = (*al_get_if<ProtocolSend>(al_tail(xar_m))).label;
    const auto m = (*al_get_if<ProtocolSend>(al_tail(xar_m))).next;
    if (al_eq(l, r)) {
      return al_cons(al_cons(n, m), todo);
    } else {
      return al_sym("mismatch");
    }
  }
  if (al_is_pair(xar_m) && (al_get_if<ProtocolOffer>(al_head(xar_m)) != nullptr) && (al_get_if<ProtocolSelect>(al_tail(xar_m)) != nullptr)) {
    const auto l = (*al_get_if<ProtocolOffer>(al_head(xar_m))).left;
    const auto r = (*al_get_if<ProtocolOffer>(al_head(xar_m))).right;
    const auto m = (*al_get_if<ProtocolSelect>(al_tail(xar_m))).left;
    const auto n = (*al_get_if<ProtocolSelect>(al_tail(xar_m))).right;
    return al_cons(al_cons(l, m), al_cons(al_cons(r, n), todo));
  }
  if (al_is_pair(xar_m) && (al_get_if<ProtocolSelect>(al_head(xar_m)) != nullptr) && (al_get_if<ProtocolOffer>(al_tail(xar_m)) != nullptr)) {
    const auto l = (*al_get_if<ProtocolSelect>(al_head(xar_m))).left;
    const auto r = (*al_get_if<ProtocolSelect>(al_head(xar_m))).right;
    const auto m = (*al_get_if<ProtocolOffer>(al_tail(xar_m))).left;
    const auto n = (*al_get_if<ProtocolOffer>(al_tail(xar_m))).right;
    return al_cons(al_cons(l, m), al_cons(al_cons(r, n), todo));
  }
  return al_sym("mismatch");
}

/// Explore the product only once per pair; cycles and different node numbering are allowed.
// local
[[nodiscard]] bool dual_work(Protocol a, Protocol b, std::vector<std::pair<int64_t, int64_t>> todo, std::unordered_map<int64_t, std::unordered_map<int64_t, bool>> seen) {
  if (al_list_empty(todo)) {
    return true;
  } else {
    const auto edge = al_head(todo);
    const auto i = al_head(edge);
    const auto j = al_tail(edge);
    const std::unordered_map<int64_t, bool> row = al_narrow<std::unordered_map<int64_t, bool>>(al_map_get_or(seen, i, AlMap{}));
    if (al_has(row, j)) {
      return dual_work(a, b, al_tail(todo), seen);
    } else {
      const auto next = dual_edges(al_at(a, i), al_at(b, j), al_tail(todo));
      if (al_is_sym(next)) {
        return false;
      } else {
        return dual_work(a, b, next, al_put(seen, i, al_put(row, j, true)));
      }
    }
  }
}

/// Validate both graphs and check exact duality at their initial states.
[[nodiscard]] bool protocol_compatible_p(Protocol a, Protocol b) {
  const auto na = al_len(a);
  const auto nb = al_len(b);
  return ((na > int64_t{0}) &&
    (nb > int64_t{0}) &&
    valid_nodes(a, int64_t{0}, na) &&
    valid_nodes(b, int64_t{0}, nb) &&
    dual_work(
      a,
      b,
      std::vector<std::pair<int64_t, int64_t>>{al_cons(int64_t{0}, int64_t{0})},
      {}
    ));
}

/// Exact duals with positive credit capacity can step until end under credited
/// session lanes (session-spawn-bounded). This checks descriptors, not callbacks.
[[nodiscard]] bool protocol_deadlock_free_p(Protocol a, Protocol b, int64_t capacity) {
  return ((capacity > int64_t{0}) && protocol_compatible_p(a, b));
}

}  // namespace acr_session

