// [Alien pure view (cpp) | 168 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
}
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
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
inline std::vector<int32_t> al_i32_vec_make(int64_t n, int64_t v) { return std::vector<int32_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<int32_t>(v)); }
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
inline std::vector<uint8_t> al_u8_vec_make(int64_t n, int64_t v) { return std::vector<uint8_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<uint8_t>(v)); }
inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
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
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
template <typename E> inline std::vector<E> al_vec_sub(const std::vector<E>& v, int64_t lo, int64_t hi) {
  if (lo < 0 || hi < lo || static_cast<std::size_t>(hi) > v.size()) throw std::out_of_range("Index out of bounds");
  return std::vector<E>(v.begin() + lo, v.begin() + hi);
}

namespace acr_ets_core {

// export: ets-fx-max, ets-fx-min, ets-parse-fixnum, ets-counter-add, ets-i64-checked-add, splitmix61, splitmix61-seeded, fastrange60, hash-str60, hash-str60-seeded, hash-str31, ets-shard-idx-str, ets-shard-idx-str-seeded, ets-shard-idx-i64, ets-shard-idx-i64-seeded, ets-pow2-cap, i64t-new, i64t-new-seeded, i64t-cap, i64t-mask, i64t-size, i64t-has0, i64t-val0, i64t-nid0, i64t-set-nid0, i64t-ret0, i64t-seed, i64t-needs-grow-p, i64t-can-grow-p, i64t-should-shrink-p, i64t-shrink-target, i64t-find-slot, i64t-get, i64t-has, i64t-put-no-grow, i64t-put, i64t-resize-copy, i64t-grow-copy, i64t-remap-tnodes, i64t-remap-wheel, i64t-shift-wheel, i64t-shift-tnodes, i64t-del-slot, i64t-del-zero, i64t-del, i64t-keys, strt-side-thresh, strt-new-meta, strt-new-meta-seeded, strt-new-slab, strt-cap, strt-mask, strt-size, strt-used, strt-live, strt-seed, strt-init-slab, strt-big-len, strt-big-live, strt-bfree-len, strt-needs-grow-p, strt-can-grow-meta-p, strt-can-fit-slab-p, strt-can-alloc-big-p, strt-should-shrink-meta-p, strt-shrink-meta-target, strt-should-shrink-slab-p, strt-should-reset-bigs-p, strt-find-slot, strt-get, strt-has, strt-slot-val-at, strt-slot-side-vid, strt-slot-inplace-ok-p, strt-slot-entry-bytes, strt-entry-need, strt-slab-fits-p, strt-slab-should-compact-p, strt-slab-target-cap, strt-compact-slab, strt-shrink-slab, strt-compact-meta, strt-grow-slab, strt-write-slab-val-inplace, strt-write-slab-entry, strt-write-slab-side-entry, strt-meta-update-inplace, strt-meta-write-slot, strt-meta-write-side-slot, strt-meta-alloc-big, strt-meta-free-big, strt-meta-reset-bigs, strt-grow-bigs, strt-grow-bfree, strt-meta-resize-copy, strt-meta-grow-copy, strt-remap-tnodes, strt-remap-wheel, strt-shift-wheel, strt-shift-tnodes, strt-del-slot, strt-keys, strt-read-many

// namespace wh = acr_ets_wheel  (import acr_ets_wheel)

/// Largest 61-bit signed fixnum (2^60 - 1).
[[nodiscard]] int64_t ets_fx_max() {
  return int64_t{1152921504606846975LL};
}

/// Smallest 61-bit signed fixnum (-2^60).
[[nodiscard]] int64_t ets_fx_min() {
  return int64_t{-1152921504606846976LL};
}

/// Accumulate decimal digits with fixnum-only overflow check before each step; nil on bad input.
// local
[[nodiscard]] std::optional<int64_t> parse_digits(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto b = al_at(s, i);
    if ((b < int64_t{48}) || (b > int64_t{57})) {
      return std::nullopt;
    } else {
      const auto d = al_fx_sub(b, int64_t{48});
      if (acc > al_fx_div(al_fx_sub(ets_fx_max(), d), int64_t{10})) {
        return std::nullopt;
      } else {
        return parse_digits(s, al_fx_add(i, int64_t{1}), n, al_fx_add(al_fx_mul(acc, int64_t{10}), d));
      }
    }
  }
}

/// Parse an optionally negative decimal string into a 61-bit fixnum, or nil if invalid/out of range.
[[nodiscard]] std::optional<int64_t> ets_parse_fixnum(std::string s) {
  const auto n = al_len(s);
  const auto neg = ((n > int64_t{0}) && (al_at_c<0>(s) == int64_t{45}));
  const auto start = (al_truthy(neg) ? int64_t{1} : int64_t{0});
  if (start >= n) {
    return std::nullopt;
  } else if (al_equal(s, "-1152921504606846976")) {
    return ets_fx_min();
  } else {
    const auto mag = parse_digits(s, start, n, int64_t{0});
    if (al_is_null(mag)) {
      return std::nullopt;
    } else if (al_truthy(neg)) {
      return al_fx_sub(int64_t{0}, mag);
    } else {
      return al_narrow<std::optional<int64_t>>(mag);
    }
  }
}

/// Add delta to optional decimal counter text without wrap; returns new i64 or 'badarg/'overflow.
[[nodiscard]] AlVal /* int64_t | AlSym */ ets_counter_add(std::optional<std::string> cur_text, int64_t delta) {
  const auto cur = al_if(al_is_null(cur_text), [&]() { return int64_t{0}; }, [&]() { return ets_parse_fixnum((*cur_text)); });
  if (al_is_null(cur)) {
    return al_sym("badarg");
  } else if ((delta > int64_t{0}) && (cur > al_fx_sub(ets_fx_max(), delta))) {
    return al_sym("overflow");
  } else if ((delta < int64_t{0}) && (cur < al_fx_sub(ets_fx_min(), delta))) {
    return al_sym("overflow");
  } else {
    return al_fx_add(cur, delta);
  }
}

/// Checked fixnum addition returning nil on 61-bit overflow instead of wrapping.
[[nodiscard]] std::optional<int64_t> ets_i64_checked_add(int64_t cur, int64_t delta) {
  if ((delta > int64_t{0}) && (cur > al_fx_sub(ets_fx_max(), delta))) {
    return std::nullopt;
  } else if ((delta < int64_t{0}) && (cur < al_fx_sub(ets_fx_min(), delta))) {
    return std::nullopt;
  } else {
    return al_fx_add(cur, delta);
  }
}

/// Keyed 2-round 61-bit SplitMix permutation (XOR-keyed before both rounds to resist HashDoS).
[[nodiscard]] int64_t splitmix61_seeded(int64_t x, int64_t seed) {
  const auto m = int64_t{1152921504606846975LL};
  const auto s = al_fx_add((x ^ seed), int64_t{712545724962285505LL});
  const auto a = ((s ^ al_shr(s, int64_t{30})) & m);
  const auto b = (al_fx_mul(a, int64_t{1105712113983612345LL}) & m);
  const auto c = (al_fx_mul(((b ^ al_shr(b, int64_t{27})) ^ seed), int64_t{346858237876965867LL}) & m);
  return (c ^ al_shr(c, int64_t{31}));
}

/// Unseeded 2-round 61-bit SplitMix hash in [0, 2^60 - 1] for deterministic standalone callers.
[[nodiscard]] int64_t splitmix61(int64_t x) {
  return splitmix61_seeded(x, int64_t{0});
}

/// Map non-negative 60-bit hash h60 uniformly into [0, n - 1] via single-multiply Lemire fastrange.
[[nodiscard]] int64_t fastrange60(int64_t h60, int64_t n) {
  return fxmulhi(h60, n);
}

/// Keyed allocation-free 60-bit string hash: inline word loads for <= 8 B, seeded XXH32 for > 8 B.
[[nodiscard]] int64_t hash_str60_seeded(std::string s, int64_t seed) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return splitmix61_seeded(int64_t{0}, seed);
  } else if (n <= int64_t{3}) {
    const auto w = (al_at_c<0>(s) | (al_shl(al_at(s, al_shr(n, int64_t{1})), int64_t{8}) | (al_shl(al_at(s, al_fx_sub(n, int64_t{1})), int64_t{16}) | al_shl(n, int64_t{24}))));
    return splitmix61_seeded(w, seed);
  } else if (n <= int64_t{8}) {
    const auto m = int64_t{1152921504606846975LL};
    const auto lo = (al_bytes_u32_at(s, int64_t{0}) ^ seed);
    const auto hi = (al_bytes_u32_at(s, al_fx_sub(n, int64_t{4})) ^ al_shr(seed, int64_t{17}));
    const auto a = (al_fx_mul(al_fx_add(lo, al_shl(n, int64_t{32})), int64_t{1105712113983612345LL}) & m);
    const auto b = (al_fx_mul(((a ^ al_shr(a, int64_t{27})) ^ hi), int64_t{346858237876965867LL}) & m);
    return (b ^ al_shr(b, int64_t{31}));
  } else {
    const auto s32 = ((seed ^ int64_t{2654435761LL}) & int64_t{4294967295LL});
    return splitmix61_seeded((bytes_xxh32(s, int64_t{0}, n, s32) | al_shl(n, int64_t{32})), seed);
  }
}

/// Unseeded 60-bit string hash for deterministic standalone callers.
[[nodiscard]] int64_t hash_str60(std::string s) {
  return hash_str60_seeded(s, int64_t{0});
}

/// Extract a non-zero positive 31-bit hash tag in [1, 2^31 - 1] from a 60-bit hash (0 = empty).
[[nodiscard]] int64_t hash_str31(int64_t h60) {
  const auto h = (h60 & int64_t{2147483647});
  if (h == int64_t{0}) {
    return int64_t{1};
  } else {
    return h;
  }
}

/// Keyed shard index in [0, n-shards - 1] for a string key using top hash bits via fastrange.
[[nodiscard]] int64_t ets_shard_idx_str_seeded(std::string key, int64_t n_shards, int64_t seed) {
  if (n_shards <= int64_t{1}) {
    return int64_t{0};
  } else {
    return fastrange60(hash_str60_seeded(key, seed), n_shards);
  }
}

/// Unseeded shard index in [0, n-shards - 1] for a string key.
[[nodiscard]] int64_t ets_shard_idx_str(std::string key, int64_t n_shards) {
  return ets_shard_idx_str_seeded(key, n_shards, int64_t{0});
}

/// Keyed shard index in [0, n-shards - 1] for an i64 key using top hash bits via fastrange.
[[nodiscard]] int64_t ets_shard_idx_i64_seeded(int64_t key, int64_t n_shards, int64_t seed) {
  if (n_shards <= int64_t{1}) {
    return int64_t{0};
  } else {
    return fastrange60(splitmix61_seeded(key, seed), n_shards);
  }
}

/// Unseeded shard index in [0, n-shards - 1] for an i64 key.
[[nodiscard]] int64_t ets_shard_idx_i64(int64_t key, int64_t n_shards) {
  return ets_shard_idx_i64_seeded(key, n_shards, int64_t{0});
}

/// Round n up to a power of two within [16, max-cap], capping at 2^59 so left-shift never wraps 61-bit fixnums.
// local
[[nodiscard]] int64_t pow2_loop(int64_t n, int64_t p, int64_t max_cap) {
  if ((p >= n) || (p >= max_cap) || (p >= int64_t{576460752303423488LL})) {
    return p;
  } else {
    return pow2_loop(n, al_shl(p, int64_t{1}), max_cap);
  }
}

/// Compute a valid power-of-two table capacity in [16, min(max-cap, 2^59)].
[[nodiscard]] int64_t ets_pow2_cap(int64_t n, int64_t max_cap) {
  const auto hi = [&]() -> AlVal {
    if (max_cap < int64_t{16}) {
      return int64_t{16};
    } else if (max_cap > int64_t{576460752303423488LL}) {
      return int64_t{576460752303423488LL};
    } else {
      return max_cap;
    }
  }();
  return pow2_loop(((n < int64_t{16}) ? int64_t{16} : n), int64_t{16}, hi);
}

/// Round non-negative byte size n up to a 64-byte cache-line multiple.
// local
[[nodiscard]] int64_t align64(int64_t n) {
  return al_shl(al_shr(al_fx_add(n, int64_t{63}), int64_t{6}), int64_t{6});
}

/// True iff cyclic backward-shift must move slot cur into hole given home bucket home.
// local
[[nodiscard]] bool shift_needed_p(int64_t hole, int64_t cur, int64_t home, int64_t mask) {
  return ((al_fx_sub(hole, home) & mask) < (al_fx_sub(cur, home) & mask));
}

/// Header offset: slot capacity (power of two).
// local
[[nodiscard]] int64_t it_off_cap() {
  return int64_t{0};
}

/// Header offset: slot bitmask (cap - 1).
// local
[[nodiscard]] int64_t it_off_mask() {
  return int64_t{1};
}

/// Header offset: live entry count (including key 0 when present).
// local
[[nodiscard]] int64_t it_off_cnt() {
  return int64_t{2};
}

/// Header offset: 1 iff key 0 is stored, else 0.
// local
[[nodiscard]] int64_t it_off_has0() {
  return int64_t{3};
}

/// Header offset: stored value for key 0.
// local
[[nodiscard]] int64_t it_off_val0() {
  return int64_t{4};
}

/// Header offset: timing-wheel node id for key 0 (-1 if none).
// local
[[nodiscard]] int64_t it_off_nid0() {
  return int64_t{5};
}

/// Header offset: scratch return slot 0.
// local
[[nodiscard]] int64_t it_off_ret0() {
  return int64_t{6};
}

/// Header offset: per-table 60-bit HashDoS seed.
// local
[[nodiscard]] int64_t it_off_seed() {
  return int64_t{7};
}

/// Header offset: minimum initial capacity floor preserved across shrink.
// local
[[nodiscard]] int64_t it_off_icap() {
  return int64_t{8};
}

/// Arena offset: start of interleaved [key, val] slots.
// local
[[nodiscard]] int64_t it_off_slots() {
  return int64_t{10};
}

/// Hard maximum slot count for packed i64 tables (10 + 2*8388608 <= 33554432).
// local
[[nodiscard]] int64_t it_max_cap() {
  return int64_t{8388608};
}

/// Allocate a fresh keyed packed i64->i64 table with power-of-two capacity >= init-cap and HashDoS seed.
// !unique: -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_new_seeded(int64_t init_cap, int64_t seed) {
  const auto cap = ets_pow2_cap(init_cap, it_max_cap());
  const std::vector<int64_t> v = al_i64_vec_make(al_fx_add(it_off_slots(), al_shl(cap, int64_t{1})), int64_t{0}); // !unique
  return al_vec_set(al_vec_set(al_vec_set(al_vec_set(al_vec_set(v, it_off_cap(), cap), it_off_mask(), al_fx_sub(cap, int64_t{1})), it_off_nid0(), int64_t{-1}), it_off_seed(), seed), it_off_icap(), cap);
}

/// Allocate a fresh unseeded packed i64->i64 table (seed = 0) for deterministic standalone callers.
// !unique: -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_new(int64_t init_cap) {
  return i64t_new_seeded(init_cap, int64_t{0});
}

/// Read table slot capacity (power of two).
[[nodiscard]] int64_t i64t_cap(const std::vector<int64_t>& tab) {
  return al_vec_ref(tab, it_off_cap());
}

/// Read table slot bitmask (cap - 1).
[[nodiscard]] int64_t i64t_mask(const std::vector<int64_t>& tab) {
  return al_vec_ref(tab, it_off_mask());
}

/// Read total live entry count (including key 0 when present).
[[nodiscard]] int64_t i64t_size(const std::vector<int64_t>& tab) {
  return al_vec_ref(tab, it_off_cnt());
}

/// Return 1 if key 0 is currently stored, else 0.
[[nodiscard]] int64_t i64t_has0(const std::vector<int64_t>& tab) {
  return al_vec_ref(tab, it_off_has0());
}

/// Read stored value for key 0 (valid when i64t-has0 is 1).
[[nodiscard]] int64_t i64t_val0(const std::vector<int64_t>& tab) {
  return al_vec_ref(tab, it_off_val0());
}

/// Read timing-wheel node id for key 0 (-1 if persistent or absent).
[[nodiscard]] int64_t i64t_nid0(const std::vector<int64_t>& tab) {
  return al_vec_ref(tab, it_off_nid0());
}

/// Update timing-wheel node id for key 0 in place.
// !unique: tab: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_set_nid0(std::vector<int64_t> tab, int64_t nid) {
  return al_vec_set(tab, it_off_nid0(), nid);
}

/// Read scratch return slot 0 from the last mutation.
[[nodiscard]] int64_t i64t_ret0(const std::vector<int64_t>& tab) {
  return al_vec_ref(tab, it_off_ret0());
}

/// Read the 60-bit per-table HashDoS seed stored in tab.
[[nodiscard]] int64_t i64t_seed(const std::vector<int64_t>& tab) {
  return al_vec_ref(tab, it_off_seed());
}

/// True when inserting a brand-new nonzero key would reach the 75% load threshold.
[[nodiscard]] bool i64t_needs_grow_p(const std::vector<int64_t>& tab) {
  const auto nzc = al_fx_sub(al_vec_ref(tab, it_off_cnt()), al_vec_ref(tab, it_off_has0()));
  const auto cap = al_vec_ref(tab, it_off_cap());
  return (al_shl(al_fx_add(nzc, int64_t{1}), int64_t{2}) >= al_fx_mul(cap, int64_t{3}));
}

/// True iff tab can double its slot capacity without exceeding the 8,388,608-slot cap.
[[nodiscard]] bool i64t_can_grow_p(const std::vector<int64_t>& tab) {
  return (al_vec_ref(tab, it_off_cap()) < it_max_cap());
}

/// True when load falls to <= 12.5% (or empty) above the initial floor, warranting a hysteresis-safe shrink.
[[nodiscard]] bool i64t_should_shrink_p(const std::vector<int64_t>& tab) {
  const auto cap = al_vec_ref(tab, it_off_cap());
  const auto icap = al_vec_ref(tab, it_off_icap());
  const auto nzc = al_fx_sub(al_vec_ref(tab, it_off_cnt()), al_vec_ref(tab, it_off_has0()));
  return ((cap > icap) &&
    ((nzc == int64_t{0}) || ((cap >= int64_t{64}) && (al_shl(nzc, int64_t{3}) <= cap))));
}

/// Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink).
[[nodiscard]] int64_t i64t_shrink_target(const std::vector<int64_t>& tab) {
  const auto icap = al_vec_ref(tab, it_off_icap());
  const auto nzc = al_fx_sub(al_vec_ref(tab, it_off_cnt()), al_vec_ref(tab, it_off_has0()));
  const auto need = al_shl(nzc, int64_t{2});
  const auto p = ets_pow2_cap(
    al_if((need < int64_t{16}), [&]() { return int64_t{16}; }, [&]() { return need; }),
    it_max_cap()
  );
  if (p < icap) {
    return icap;
  } else {
    return p;
  }
}

/// Linear probe for nonzero key: returns slot >= 0 on hit or -(empty_slot + 1) < 0 on miss.
// local
[[nodiscard]] int64_t i64t_probe(const std::vector<int64_t>& tab, int64_t key, int64_t slot, int64_t mask) {
  const auto k = al_vec_ref(tab, al_fx_add(it_off_slots(), al_shl(slot, int64_t{1})));
  if (k == key) {
    return slot;
  } else if (k == int64_t{0}) {
    return al_fx_sub(int64_t{-1}, slot);
  } else {
    return i64t_probe(tab, key, (al_fx_add(slot, int64_t{1}) & mask), mask);
  }
}

/// Locate key: -2 if key == 0 and present, >= 0 for nonzero hit slot, -1 if absent.
[[nodiscard]] int64_t i64t_find_slot(const std::vector<int64_t>& tab, int64_t key) {
  if (key == int64_t{0}) {
    if (al_vec_ref(tab, it_off_has0()) == int64_t{1}) {
      return int64_t{-2};
    } else {
      return int64_t{-1};
    }
  } else {
    const auto mask = al_vec_ref(tab, it_off_mask());
    const auto seed = al_vec_ref(tab, it_off_seed());
    const auto r = i64t_probe(tab, key, (splitmix61_seeded(key, seed) & mask), mask);
    if (r >= int64_t{0}) {
      return r;
    } else {
      return int64_t{-1};
    }
  }
}

/// Retrieve value for key in O(1), or nil if absent.
[[nodiscard]] std::optional<int64_t> i64t_get(const std::vector<int64_t>& tab, int64_t key) {
  if (key == int64_t{0}) {
    if (al_vec_ref(tab, it_off_has0()) == int64_t{1}) {
      return al_vec_ref(tab, it_off_val0());
    } else {
      return std::nullopt;
    }
  } else {
    const auto mask = al_vec_ref(tab, it_off_mask());
    const auto seed = al_vec_ref(tab, it_off_seed());
    const auto r = i64t_probe(tab, key, (splitmix61_seeded(key, seed) & mask), mask);
    if (r >= int64_t{0}) {
      return al_vec_ref(tab, al_fx_add(al_fx_add(it_off_slots(), al_shl(r, int64_t{1})), int64_t{1}));
    } else {
      return std::nullopt;
    }
  }
}

/// Return t iff key is currently stored in tab.
[[nodiscard]] bool i64t_has(const std::vector<int64_t>& tab, int64_t key) {
  return (!(i64t_find_slot(tab, key) == int64_t{-1}));
}

/// Insert a distinct nonzero (key, val) pair into an empty slot during table resize.
// local
// !unique: dst: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_rehash_insert(std::vector<int64_t> dst, int64_t key, int64_t val, int64_t slot, int64_t mask) {
  const auto off = al_fx_add(it_off_slots(), al_shl(slot, int64_t{1}));
  if (al_vec_ref(dst, off) == int64_t{0}) {
    return al_vec_set(al_vec_set(dst, off, key), al_fx_add(off, int64_t{1}), val);
  } else {
    return i64t_rehash_insert(dst, key, val, (al_fx_add(slot, int64_t{1}) & mask), mask);
  }
}

/// Scan old slots [i..old-cap) and rehash all nonzero entries into dst under seed.
// local
// !unique: dst: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_resize_loop(const std::vector<int64_t>& old, std::vector<int64_t> dst, int64_t i, int64_t old_cap, int64_t nmask, int64_t seed) {
  if (i >= old_cap) {
    return dst;
  } else {
    const auto off = al_fx_add(it_off_slots(), al_shl(i, int64_t{1}));
    const auto k = al_vec_ref(old, off);
    if (k == int64_t{0}) {
      return i64t_resize_loop(old, dst, al_fx_add(i, int64_t{1}), old_cap, nmask, seed);
    } else {
      const auto v = al_vec_ref(old, al_fx_add(off, int64_t{1}));
      return i64t_resize_loop(
        old,
        i64t_rehash_insert(dst, k, v, (splitmix61_seeded(k, seed) & nmask), nmask),
        al_fx_add(i, int64_t{1}),
        old_cap,
        nmask,
        seed
      );
    }
  }
}

/// Allocate a table of capacity ncap and rehash all entries from old (preserving key 0, seed, init-cap).
// !unique: -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_resize_copy(const std::vector<int64_t>& old, int64_t ncap) {
  if (ncap > it_max_cap()) {
    throw std::runtime_error(al_str("acr_ets_core: i64 shard capacity exceeded"));
  } else {
    const auto ocap = al_vec_ref(old, it_off_cap());
    const auto nmask = al_fx_sub(ncap, int64_t{1});
    const auto seed = al_vec_ref(old, it_off_seed());
    const std::vector<int64_t> d0 = al_i64_vec_make(al_fx_add(it_off_slots(), al_shl(ncap, int64_t{1})), int64_t{0}); // !unique
    const std::vector<int64_t> d1 = al_vec_set(al_vec_set(al_vec_set(d0, it_off_cap(), ncap), it_off_mask(), nmask), it_off_cnt(), al_vec_ref(old, it_off_cnt())); // !unique
    const std::vector<int64_t> d2 = al_vec_set(al_vec_set(al_vec_set(al_vec_set(d1, it_off_has0(), al_vec_ref(old, it_off_has0())), it_off_val0(), al_vec_ref(old, it_off_val0())), it_off_nid0(), al_vec_ref(old, it_off_nid0())), it_off_seed(), seed); // !unique
    const std::vector<int64_t> d3 = al_vec_set(d2, it_off_icap(), al_vec_ref(old, it_off_icap())); // !unique
    return i64t_resize_loop(old, d3, int64_t{0}, ocap, nmask, seed);
  }
}

/// Allocate a 2x-capacity table and rehash all entries from borrowed old table.
// !unique: -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_grow_copy(const std::vector<int64_t>& old) {
  const auto ocap = al_vec_ref(old, it_off_cap());
  if (ocap >= it_max_cap()) {
    throw std::runtime_error(al_str("acr_ets_core: i64 shard capacity exceeded"));
  } else {
    return i64t_resize_copy(old, al_shl(ocap, int64_t{1}));
  }
}

/// Remap TTL node back-index array from old table slots to resized ntab slots.
// !unique: ntn: !i32-vec, -> !i32-vec
[[nodiscard]] std::vector<int32_t> i64t_remap_tnodes(const std::vector<int64_t>& old, const std::vector<int64_t>& ntab, const std::vector<int32_t>& otn, std::vector<int32_t> ntn, int64_t i, int64_t ocap) {
  if (i >= ocap) {
    return ntn;
  } else {
    const auto nid = al_vec_ref(otn, i);
    if (nid < int64_t{0}) {
      return i64t_remap_tnodes(old, ntab, otn, ntn, al_fx_add(i, int64_t{1}), ocap);
    } else {
      const auto k = al_vec_ref(old, al_fx_add(it_off_slots(), al_shl(i, int64_t{1})));
      const auto ns = i64t_find_slot(ntab, k);
      return i64t_remap_tnodes(
        old,
        ntab,
        otn,
        al_if((ns >= int64_t{0}), [&]() { return al_vec_set(ntn, ns, nid); }, [&]() { return ntn; }),
        al_fx_add(i, int64_t{1}),
        ocap
      );
    }
  }
}

/// Remap timing-wheel ht-slot back-pointers from old table slots to resized ntab slots.
// !unique: w: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_remap_wheel(const std::vector<int64_t>& old, const std::vector<int64_t>& ntab, const std::vector<int32_t>& otn, std::vector<int64_t> w, int64_t i, int64_t ocap) {
  if (i >= ocap) {
    return w;
  } else {
    const auto nid = al_vec_ref(otn, i);
    if (nid < int64_t{0}) {
      return i64t_remap_wheel(old, ntab, otn, w, al_fx_add(i, int64_t{1}), ocap);
    } else {
      const auto k = al_vec_ref(old, al_fx_add(it_off_slots(), al_shl(i, int64_t{1})));
      const auto ns = i64t_find_slot(ntab, k);
      return i64t_remap_wheel(
        old,
        ntab,
        otn,
        al_if((ns >= int64_t{0}), [&]() { return wh::wheel_set_ht(w, nid, ns); }, [&]() { return w; }),
        al_fx_add(i, int64_t{1}),
        ocap
      );
    }
  }
}

/// Insert or update (key, val) assuming capacity already suffices; sets ret0=slot (-2 for key 0).
// !unique: tab: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_put_no_grow(std::vector<int64_t> tab, int64_t key, int64_t val) {
  if (key == int64_t{0}) {
    const auto was0 = al_vec_ref(tab, it_off_has0());
    const auto cnt = al_vec_ref(tab, it_off_cnt());
    const std::vector<int64_t> t1 = al_vec_set(al_vec_set(al_vec_set(tab, it_off_has0(), int64_t{1}), it_off_val0(), val), it_off_cnt(), al_if((was0 == int64_t{0}), [&]() { return al_fx_add(cnt, int64_t{1}); }, [&]() { return cnt; })); // !unique
    return al_vec_set(t1, it_off_ret0(), int64_t{-2});
  } else {
    const auto mask = al_vec_ref(tab, it_off_mask());
    const auto seed = al_vec_ref(tab, it_off_seed());
    const auto r = i64t_probe(tab, key, (splitmix61_seeded(key, seed) & mask), mask);
    if (r >= int64_t{0}) {
      const auto off = al_fx_add(it_off_slots(), al_shl(r, int64_t{1}));
      return al_vec_set(al_vec_set(tab, al_fx_add(off, int64_t{1}), val), it_off_ret0(), r);
    } else {
      const auto slot = al_fx_sub(int64_t{-1}, r);
      const auto off = al_fx_add(it_off_slots(), al_shl(slot, int64_t{1}));
      const auto cnt = al_vec_ref(tab, it_off_cnt());
      const std::vector<int64_t> t1 = al_vec_set(al_vec_set(al_vec_set(tab, off, key), al_fx_add(off, int64_t{1}), val), it_off_cnt(), al_fx_add(cnt, int64_t{1})); // !unique
      return al_vec_set(t1, it_off_ret0(), slot);
    }
  }
}

/// Insert or update (key, val) with automatic 2x growth at 75% load (no grow on update of existing key).
// !unique: tab: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_put(std::vector<int64_t> tab, int64_t key, int64_t val) {
  if ((!(key == int64_t{0})) && i64t_needs_grow_p(tab)) {
    const auto hit = i64t_find_slot(tab, key);
    if (hit >= int64_t{0}) {
      return i64t_put_no_grow(tab, key, val);
    } else {
      return i64t_put_no_grow(i64t_grow_copy(tab), key, val);
    }
  } else {
    return i64t_put_no_grow(tab, key, val);
  }
}

/// Pass 1 (TTL active): update timing-wheel ht-slot back-pointers along the backward-shift chain from hole.
// local
// !unique: w: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_shift_wheel_loop(const std::vector<int64_t>& tab, const std::vector<int32_t>& tn, std::vector<int64_t> w, int64_t mask, int64_t seed, int64_t hole, int64_t cur) {
  const auto k = al_vec_ref(tab, al_fx_add(it_off_slots(), al_shl(cur, int64_t{1})));
  if (k == int64_t{0}) {
    return w;
  } else {
    const auto home = (splitmix61_seeded(k, seed) & mask);
    if (shift_needed_p(hole, cur, home, mask)) {
      const auto nid = al_vec_ref(tn, cur);
      const std::vector<int64_t> w1 = al_if((nid >= int64_t{0}), [&]() { return wh::wheel_set_ht(w, nid, hole); }, [&]() { return w; }); // !unique
      return i64t_shift_wheel_loop(tab, tn, w1, mask, seed, cur, (al_fx_add(cur, int64_t{1}) & mask));
    } else {
      return i64t_shift_wheel_loop(tab, tn, w, mask, seed, hole, (al_fx_add(cur, int64_t{1}) & mask));
    }
  }
}

/// Update timing-wheel back-pointers prior to deleting slot hole from tab.
// !unique: w: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_shift_wheel(const std::vector<int64_t>& tab, const std::vector<int32_t>& tn, std::vector<int64_t> w, int64_t hole) {
  const auto mask = al_vec_ref(tab, it_off_mask());
  const auto seed = al_vec_ref(tab, it_off_seed());
  return i64t_shift_wheel_loop(
    tab,
    tn,
    w,
    mask,
    seed,
    hole,
    (al_fx_add(hole, int64_t{1}) & mask)
  );
}

/// Pass 2 (TTL active): shift tnodes entries along the backward-shift chain and clear vacated tail to -1.
// local
// !unique: tn: !i32-vec, -> !i32-vec
[[nodiscard]] std::vector<int32_t> i64t_shift_tn_loop(const std::vector<int64_t>& tab, std::vector<int32_t> tn, int64_t mask, int64_t seed, int64_t hole, int64_t cur) {
  const auto k = al_vec_ref(tab, al_fx_add(it_off_slots(), al_shl(cur, int64_t{1})));
  if (k == int64_t{0}) {
    return al_vec_set(tn, hole, int64_t{-1});
  } else {
    const auto home = (splitmix61_seeded(k, seed) & mask);
    if (shift_needed_p(hole, cur, home, mask)) {
      const auto nid = al_vec_ref(tn, cur);
      return i64t_shift_tn_loop(
        tab,
        al_vec_set(tn, hole, nid),
        mask,
        seed,
        cur,
        (al_fx_add(cur, int64_t{1}) & mask)
      );
    } else {
      return i64t_shift_tn_loop(tab, tn, mask, seed, hole, (al_fx_add(cur, int64_t{1}) & mask));
    }
  }
}

/// Shift TTL node index side array prior to deleting slot hole from tab.
// !unique: tn: !i32-vec, -> !i32-vec
[[nodiscard]] std::vector<int32_t> i64t_shift_tnodes(const std::vector<int64_t>& tab, std::vector<int32_t> tn, int64_t hole) {
  const auto mask = al_vec_ref(tab, it_off_mask());
  const auto seed = al_vec_ref(tab, it_off_seed());
  return i64t_shift_tn_loop(tab, tn, mask, seed, hole, (al_fx_add(hole, int64_t{1}) & mask));
}

/// Pass 3: backward-shift [key, val] slots in tab and zero the vacated tail slot (0 tombstones).
// local
// !unique: tab: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_shift_tab_loop(std::vector<int64_t> tab, int64_t mask, int64_t seed, int64_t hole, int64_t cur) {
  const auto coff = al_fx_add(it_off_slots(), al_shl(cur, int64_t{1}));
  const auto k = al_vec_ref(tab, coff);
  if (k == int64_t{0}) {
    const auto hoff = al_fx_add(it_off_slots(), al_shl(hole, int64_t{1}));
    return al_vec_set(al_vec_set(tab, hoff, int64_t{0}), al_fx_add(hoff, int64_t{1}), int64_t{0});
  } else {
    const auto home = (splitmix61_seeded(k, seed) & mask);
    if (shift_needed_p(hole, cur, home, mask)) {
      const auto v = al_vec_ref(tab, al_fx_add(coff, int64_t{1}));
      const auto hoff = al_fx_add(it_off_slots(), al_shl(hole, int64_t{1}));
      const std::vector<int64_t> t1 = al_vec_set(al_vec_set(tab, hoff, k), al_fx_add(hoff, int64_t{1}), v); // !unique
      return i64t_shift_tab_loop(t1, mask, seed, cur, (al_fx_add(cur, int64_t{1}) & mask));
    } else {
      return i64t_shift_tab_loop(tab, mask, seed, hole, (al_fx_add(cur, int64_t{1}) & mask));
    }
  }
}

/// Delete occupied nonzero slot hole via backward-shift deletion and decrement live count.
// !unique: tab: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_del_slot(std::vector<int64_t> tab, int64_t hole) {
  const auto mask = al_vec_ref(tab, it_off_mask());
  const auto seed = al_vec_ref(tab, it_off_seed());
  const auto cnt = al_vec_ref(tab, it_off_cnt());
  const std::vector<int64_t> t1 = i64t_shift_tab_loop(tab, mask, seed, hole, (al_fx_add(hole, int64_t{1}) & mask)); // !unique
  return al_vec_set(al_vec_set(t1, it_off_cnt(), al_if((cnt > int64_t{0}), [&]() { return al_fx_sub(cnt, int64_t{1}); }, [&]() { return int64_t{0}; })), it_off_ret0(), int64_t{1});
}

/// Delete key 0 if present, clearing has0/val0/nid0 and decrementing count; sets ret0=1 if deleted.
// !unique: tab: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_del_zero(std::vector<int64_t> tab) {
  if (al_vec_ref(tab, it_off_has0()) == int64_t{0}) {
    return al_vec_set(tab, it_off_ret0(), int64_t{0});
  } else {
    const auto cnt = al_vec_ref(tab, it_off_cnt());
    return al_vec_set(al_vec_set(al_vec_set(al_vec_set(al_vec_set(tab, it_off_has0(), int64_t{0}), it_off_val0(), int64_t{0}), it_off_nid0(), int64_t{-1}), it_off_cnt(), al_if((cnt > int64_t{0}), [&]() { return al_fx_sub(cnt, int64_t{1}); }, [&]() { return int64_t{0}; })), it_off_ret0(), int64_t{1});
  }
}

/// Delete key from tab (non-TTL fast path with automatic hysteresis shrink); sets ret0=1 if deleted.
// !unique: tab: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64t_del(std::vector<int64_t> tab, int64_t key) {
  const std::vector<int64_t> t1 = [&]() -> AlVal {
    if (key == int64_t{0}) {
      return i64t_del_zero(tab);
    } else {
      const auto slot = i64t_find_slot(tab, key);
      if (slot < int64_t{0}) {
        return al_vec_set(tab, it_off_ret0(), int64_t{0});
      } else {
        return i64t_del_slot(tab, slot);
      }
    }
  }(); // !unique
  if ((al_vec_ref(t1, it_off_ret0()) == int64_t{1}) && i64t_should_shrink_p(t1)) {
    return al_vec_set(i64t_resize_copy(t1, i64t_shrink_target(t1)), it_off_ret0(), int64_t{1});
  } else {
    return t1;
  }
}

/// Collect all live keys in tab into a list (descending scan, O(cap) no reverse).
// local
[[nodiscard]] std::vector<int64_t> i64t_keys_loop(const std::vector<int64_t>& tab, int64_t i, std::vector<int64_t> acc) {
  if (i < int64_t{0}) {
    if (al_vec_ref(tab, it_off_has0()) == int64_t{1}) {
      return al_cons(int64_t{0}, acc);
    } else {
      return acc;
    }
  } else {
    const auto k = al_vec_ref(tab, al_fx_add(it_off_slots(), al_shl(i, int64_t{1})));
    return i64t_keys_loop(
      tab,
      al_fx_sub(i, int64_t{1}),
      al_if((k == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(k, acc); })
    );
  }
}

/// Return all live keys stored in tab.
[[nodiscard]] std::vector<int64_t> i64t_keys(const std::vector<int64_t>& tab) {
  return i64t_keys_loop(tab, al_fx_sub(al_vec_ref(tab, it_off_cap()), int64_t{1}), {});
}

/// Header offset: slot capacity (power of two).
// local
[[nodiscard]] int64_t sm_off_cap() {
  return int64_t{0};
}

/// Header offset: slot bitmask (cap - 1).
// local
[[nodiscard]] int64_t sm_off_mask() {
  return int64_t{1};
}

/// Header offset: live entry count.
// local
[[nodiscard]] int64_t sm_off_cnt() {
  return int64_t{2};
}

/// Header offset: slab bump pointer (bytes used).
// local
[[nodiscard]] int64_t sm_off_used() {
  return int64_t{3};
}

/// Header offset: sum of live entry byte footprints in slab.
// local
[[nodiscard]] int64_t sm_off_live() {
  return int64_t{4};
}

/// Header offset: bump high-water mark into side bigs vector.
// local
[[nodiscard]] int64_t sm_off_blen() {
  return int64_t{5};
}

/// Header offset: count of live entries stored in side bigs vector.
// local
[[nodiscard]] int64_t sm_off_blive() {
  return int64_t{6};
}

/// Header offset: per-table 60-bit HashDoS seed.
// local
[[nodiscard]] int64_t sm_off_seed() {
  return int64_t{7};
}

/// Header offset: free-index stack depth in bfree.
// local
[[nodiscard]] int64_t sm_off_bfree() {
  return int64_t{8};
}

/// Header offset: minimum initial slot capacity floor for shrink.
// local
[[nodiscard]] int64_t sm_off_icap() {
  return int64_t{9};
}

/// Header offset: minimum initial slab byte floor for shrink.
// local
[[nodiscard]] int64_t sm_off_islab() {
  return int64_t{10};
}

/// Header offset: scratch return slot 0.
// local
[[nodiscard]] int64_t sm_off_ret0() {
  return int64_t{11};
}

/// Arena offset: start of interleaved [tag, slab_off] slots.
// local
[[nodiscard]] int64_t sm_off_slots() {
  return int64_t{12};
}

/// Hard maximum slot count for string meta tables (12 + 2*8388608 <= 33554432).
// local
[[nodiscard]] int64_t sm_max_cap() {
  return int64_t{8388608};
}

/// Hard maximum byte slab size per shard (256 MiB u8-vec-make limit).
// local
[[nodiscard]] int64_t sm_max_slab() {
  return int64_t{268435456};
}

/// Hard maximum side-arena large-value slots per shard.
// local
[[nodiscard]] int64_t sm_max_bigs() {
  return int64_t{8388608};
}

/// Inline vtag sentinel identifying a zero-copy side-arena value (>= 1024 B) in bigs[vid].
// local
[[nodiscard]] int64_t sm_side_val() {
  return int64_t{16382};
}

/// Inline length sentinel marking an 8-byte slab header for keys >= 16383 B.
// local
[[nodiscard]] int64_t sm_large() {
  return int64_t{16383};
}

/// Byte threshold at or above which string values are stored zero-copy in the side !vec str arena.
[[nodiscard]] int64_t strt_side_thresh() {
  return int64_t{1024};
}

/// Allocate a zero-initialized keyed string metadata vector with capacity >= init-cap, slab floor, and seed.
// !unique: -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_new_meta_seeded(int64_t init_cap, int64_t init_slab, int64_t seed) {
  const auto cap = ets_pow2_cap(init_cap, sm_max_cap());
  const auto isl = align64(
    [&]() -> AlVal {
      if (init_slab < int64_t{256}) {
        return int64_t{256};
      } else if (init_slab > int64_t{4194304}) {
        return int64_t{4194304};
      } else {
        return init_slab;
      }
    }()
  );
  const std::vector<int64_t> m = al_i64_vec_make(al_fx_add(sm_off_slots(), al_shl(cap, int64_t{1})), int64_t{0}); // !unique
  return al_vec_set(al_vec_set(al_vec_set(al_vec_set(al_vec_set(m, sm_off_cap(), cap), sm_off_mask(), al_fx_sub(cap, int64_t{1})), sm_off_seed(), seed), sm_off_icap(), cap), sm_off_islab(), isl);
}

/// Allocate an unseeded string metadata vector (seed = 0, slab floor 256 B) for standalone callers.
// !unique: -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_new_meta(int64_t init_cap) {
  return strt_new_meta_seeded(init_cap, int64_t{256}, int64_t{0});
}

/// Allocate an initial 64-byte-aligned byte slab (minimum 256 B, capped at 256 MiB).
// !unique: -> !u8-vec
[[nodiscard]] std::vector<uint8_t> strt_new_slab(int64_t init_bytes) {
  const auto sz = align64(
    [&]() -> AlVal {
      if (init_bytes < int64_t{256}) {
        return int64_t{256};
      } else if (init_bytes > sm_max_slab()) {
        return sm_max_slab();
      } else {
        return init_bytes;
      }
    }()
  );
  return al_u8_vec_make(sz, int64_t{0});
}

/// Read string table slot capacity.
[[nodiscard]] int64_t strt_cap(const std::vector<int64_t>& meta) {
  return al_vec_ref(meta, sm_off_cap());
}

/// Read string table slot mask (cap - 1).
[[nodiscard]] int64_t strt_mask(const std::vector<int64_t>& meta) {
  return al_vec_ref(meta, sm_off_mask());
}

/// Read string table live entry count.
[[nodiscard]] int64_t strt_size(const std::vector<int64_t>& meta) {
  return al_vec_ref(meta, sm_off_cnt());
}

/// Read current slab bump pointer (bytes used).
[[nodiscard]] int64_t strt_used(const std::vector<int64_t>& meta) {
  return al_vec_ref(meta, sm_off_used());
}

/// Read current sum of live entry byte footprints in the slab.
[[nodiscard]] int64_t strt_live(const std::vector<int64_t>& meta) {
  return al_vec_ref(meta, sm_off_live());
}

/// Read the 60-bit per-table HashDoS seed stored in meta.
[[nodiscard]] int64_t strt_seed(const std::vector<int64_t>& meta) {
  return al_vec_ref(meta, sm_off_seed());
}

/// Read minimum initial slab byte floor stored in meta.
[[nodiscard]] int64_t strt_init_slab(const std::vector<int64_t>& meta) {
  return al_vec_ref(meta, sm_off_islab());
}

/// Read bump high-water mark of the side large-value vector.
[[nodiscard]] int64_t strt_big_len(const std::vector<int64_t>& meta) {
  return al_vec_ref(meta, sm_off_blen());
}

/// Read count of live values currently stored in the side large-value vector.
[[nodiscard]] int64_t strt_big_live(const std::vector<int64_t>& meta) {
  return al_vec_ref(meta, sm_off_blive());
}

/// Read free-index stack depth in bfree.
[[nodiscard]] int64_t strt_bfree_len(const std::vector<int64_t>& meta) {
  return al_vec_ref(meta, sm_off_bfree());
}

/// True when inserting one new entry would reach the 75% load threshold.
[[nodiscard]] bool strt_needs_grow_p(const std::vector<int64_t>& meta) {
  return (al_shl(al_fx_add(al_vec_ref(meta, sm_off_cnt()), int64_t{1}), int64_t{2}) >= al_fx_mul(al_vec_ref(meta, sm_off_cap()), int64_t{3}));
}

/// True iff meta can double its slot capacity without exceeding the 8,388,608-slot cap.
[[nodiscard]] bool strt_can_grow_meta_p(const std::vector<int64_t>& meta) {
  return (al_vec_ref(meta, sm_off_cap()) < sm_max_cap());
}

/// True iff appending need bytes will fit in slab (directly, via growth, or via compaction) within 256 MiB.
[[nodiscard]] bool strt_can_fit_slab_p(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, int64_t need) {
  return ((al_fx_add(al_vec_ref(meta, sm_off_used()), need) <= al_len(slab)) ||
    (al_fx_add(al_vec_ref(meta, sm_off_used()), need) <= sm_max_slab()) ||
    (al_fx_add(al_vec_ref(meta, sm_off_live()), need) <= sm_max_slab()));
}

/// True iff allocating one new side large-value slot will succeed within the 8,388,608-entry cap.
[[nodiscard]] bool strt_can_alloc_big_p(const std::vector<int64_t>& meta) {
  return ((al_vec_ref(meta, sm_off_bfree()) > int64_t{0}) ||
    (al_vec_ref(meta, sm_off_blen()) < sm_max_bigs()));
}

/// True when slot load drops to <= 12.5% (or empty) above initial floor, triggering hysteresis-safe meta shrink.
[[nodiscard]] bool strt_should_shrink_meta_p(const std::vector<int64_t>& meta) {
  const auto cap = al_vec_ref(meta, sm_off_cap());
  const auto icap = al_vec_ref(meta, sm_off_icap());
  const auto cnt = al_vec_ref(meta, sm_off_cnt());
  return ((cap > icap) &&
    ((cnt == int64_t{0}) || ((cap >= int64_t{64}) && (al_shl(cnt, int64_t{3}) <= cap))));
}

/// Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink).
[[nodiscard]] int64_t strt_shrink_meta_target(const std::vector<int64_t>& meta) {
  const auto icap = al_vec_ref(meta, sm_off_icap());
  const auto need = al_shl(al_vec_ref(meta, sm_off_cnt()), int64_t{2});
  const auto p = ets_pow2_cap(
    al_if((need < int64_t{16}), [&]() { return int64_t{16}; }, [&]() { return need; }),
    sm_max_cap()
  );
  if (p < icap) {
    return icap;
  } else {
    return p;
  }
}

/// True when live slab bytes fall to 0 or <= 25% of slab capacity above init-slab.
[[nodiscard]] bool strt_should_shrink_slab_p(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab) {
  const auto scap = al_len(slab);
  const auto isl = al_vec_ref(meta, sm_off_islab());
  const auto live = al_vec_ref(meta, sm_off_live());
  return ((scap > isl) &&
    ((live == int64_t{0}) || ((scap >= int64_t{4096}) && (al_shl(live, int64_t{2}) <= scap))));
}

/// True when all side large values have been deleted and the backing vector holds > 32 empty slots.
[[nodiscard]] bool strt_should_reset_bigs_p(const std::vector<int64_t>& meta, const std::vector<std::string>& bigs) {
  return ((al_vec_ref(meta, sm_off_blive()) == int64_t{0}) && (al_len(bigs) > int64_t{32}));
}

/// Pack (h31, klen, vlen) for an inline (< 1024 B) value into a positive 59-bit slot tag.
// local
[[nodiscard]] int64_t pack_inline_tag(int64_t h31, int64_t klen, int64_t vlen) {
  if (klen < sm_large()) {
    return (al_shl(h31, int64_t{28}) | (al_shl(klen, int64_t{14}) | vlen));
  } else {
    return (al_shl(h31, int64_t{28}) | int64_t{268435455});
  }
}

/// Pack (h31, klen) for a side-arena (>= 1024 B) value into a positive 59-bit slot tag.
// local
[[nodiscard]] int64_t pack_side_tag(int64_t h31, int64_t klen) {
  const auto kt = al_if((klen < sm_large()), [&]() { return klen; }, [&]() { return sm_large(); });
  return (al_shl(h31, int64_t{28}) | (al_shl(kt, int64_t{14}) | sm_side_val()));
}

/// True iff tag denotes a large key (>= 16383 B) with a u32 klen header in slab.
// local
[[nodiscard]] bool tag_large_key_p(int64_t tag) {
  return ((al_shr(tag, int64_t{14}) & sm_large()) == sm_large());
}

/// True iff tag denotes a value stored zero-copy in side bigs[vid].
// local
[[nodiscard]] bool tag_side_val_p(int64_t tag) {
  return ((tag & sm_large()) == sm_side_val());
}

/// Extract 31-bit hash tag from slot tag.
// local
[[nodiscard]] int64_t tag_h31(int64_t tag) {
  return al_shr(tag, int64_t{28});
}

/// Extract inline klen (valid when not tag-large-key-p).
// local
[[nodiscard]] int64_t tag_klen(int64_t tag) {
  return (al_shr(tag, int64_t{14}) & sm_large());
}

/// Extract inline vlen (valid when neither tag-large-key-p nor tag-side-val-p).
// local
[[nodiscard]] int64_t tag_vlen(int64_t tag) {
  return (tag & sm_large());
}

/// Total bytes required in slab for a (klen, vlen) entry (side values take only 4 B for u32 vid).
[[nodiscard]] int64_t strt_entry_need(int64_t klen, int64_t vlen) {
  if (vlen >= strt_side_thresh()) {
    if (klen < sm_large()) {
      return al_fx_add(klen, int64_t{4});
    } else {
      return al_fx_add(int64_t{8}, klen);
    }
  } else if (klen < sm_large()) {
    return al_fx_add(klen, vlen);
  } else {
    return al_fx_add(int64_t{8}, al_fx_add(klen, vlen));
  }
}

/// Total bytes currently occupied in slab by slot s.
[[nodiscard]] int64_t strt_slot_entry_bytes(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, int64_t s) {
  const auto moff = al_fx_add(sm_off_slots(), al_shl(s, int64_t{1}));
  const auto tag = al_vec_ref(meta, moff);
  const auto soff = al_vec_ref(meta, al_fx_add(moff, int64_t{1}));
  if (tag_side_val_p(tag)) {
    if (tag_large_key_p(tag)) {
      return al_fx_add(int64_t{8}, u8_vec_u32_at(slab, soff));
    } else {
      return al_fx_add(tag_klen(tag), int64_t{4});
    }
  } else if (tag_large_key_p(tag)) {
    return al_fx_add(int64_t{8}, al_fx_add(u8_vec_u32_at(slab, soff), u8_vec_u32_at(slab, al_fx_add(soff, int64_t{4}))));
  } else {
    return al_fx_add(tag_klen(tag), tag_vlen(tag));
  }
}

/// Return side-arena value index vid >= 0 for slot s, or -1 if slot s stores its value inline in slab.
[[nodiscard]] int64_t strt_slot_side_vid(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, int64_t s) {
  const auto moff = al_fx_add(sm_off_slots(), al_shl(s, int64_t{1}));
  const auto tag = al_vec_ref(meta, moff);
  if (!tag_side_val_p(tag)) {
    return int64_t{-1};
  } else {
    const auto soff = al_vec_ref(meta, al_fx_add(moff, int64_t{1}));
    if (tag_large_key_p(tag)) {
      return u8_vec_u32_at(slab, al_fx_add(soff, int64_t{4}));
    } else {
      return u8_vec_u32_at(slab, al_fx_add(soff, tag_klen(tag)));
    }
  }
}

/// Materialize n bytes at slab[off..off+n) into an immutable str while borrowing slab (used for <1 KiB only).
// local
[[nodiscard]] std::string slab_read_str(const std::vector<uint8_t>& slab, int64_t off, int64_t n) {
  if (n == int64_t{0}) {
    return "";
  } else if (n == int64_t{1}) {
    return al_bytes_byte(al_vec_ref(slab, off));
  } else if (n == int64_t{4}) {
    return al_bytes_u32(u8_vec_u32_at(slab, off));
  } else {
    return bytes_from_tvec(al_vec_sub(slab, off, al_fx_add(off, n)), int64_t{0}, n);
  }
}

/// Tail-recursive 7-byte u56 chunk comparison for strings longer than 14 bytes.
// local
[[nodiscard]] bool slab_eq_long(const std::vector<uint8_t>& slab, int64_t off, std::string s, int64_t i, int64_t n) {
  if (al_fx_add(i, int64_t{7}) > n) {
    const auto tail = al_fx_sub(n, int64_t{7});
    return (u8_vec_u56_at(slab, al_fx_add(off, tail)) == bytes_u56_at(s, tail));
  } else if (u8_vec_u56_at(slab, al_fx_add(off, i)) == bytes_u56_at(s, i)) {
    return slab_eq_long(slab, off, s, al_fx_add(i, int64_t{7}), n);
  } else {
    return false;
  }
}

/// Zero-allocation inline byte comparison of slab[off..off+n) against str s of length n.
// local
[[nodiscard]] bool slab_eq_str(const std::vector<uint8_t>& slab, int64_t off, std::string s, int64_t n) {
  if (n == int64_t{0}) {
    return true;
  } else if (n == int64_t{1}) {
    return (al_vec_ref(slab, off) == al_at_c<0>(s));
  } else if (n == int64_t{2}) {
    return (u8_vec_u16_at(slab, off) == bytes_u16_at(s, int64_t{0}));
  } else if (n == int64_t{3}) {
    return ((u8_vec_u16_at(slab, off) == bytes_u16_at(s, int64_t{0})) &&
      (al_vec_ref(slab, al_fx_add(off, int64_t{2})) == al_at_c<2>(s)));
  } else if (n <= int64_t{6}) {
    const auto d = al_fx_sub(n, int64_t{4});
    return ((u8_vec_u32_at(slab, off) == al_bytes_u32_at(s, int64_t{0})) &&
      (u8_vec_u32_at(slab, al_fx_add(off, d)) == al_bytes_u32_at(s, d)));
  } else if (n == int64_t{7}) {
    return (u8_vec_u56_at(slab, off) == bytes_u56_at(s, int64_t{0}));
  } else if (n <= int64_t{14}) {
    const auto d = al_fx_sub(n, int64_t{7});
    return ((u8_vec_u56_at(slab, off) == bytes_u56_at(s, int64_t{0})) &&
      (u8_vec_u56_at(slab, al_fx_add(off, d)) == bytes_u56_at(s, d)));
  } else {
    return slab_eq_long(slab, off, s, int64_t{0}, n);
  }
}

/// Check whether occupied slot with (tag, soff) matches (key, klen, h31).
// local
[[nodiscard]] bool slot_key_match_p(const std::vector<uint8_t>& slab, int64_t tag, int64_t soff, std::string key, int64_t klen, int64_t h31) {
  if (!(tag_h31(tag) == h31)) {
    return false;
  } else if (tag_large_key_p(tag)) {
    return ((u8_vec_u32_at(slab, soff) == klen) &&
      slab_eq_str(slab, al_fx_add(soff, int64_t{8}), key, klen));
  } else {
    return ((tag_klen(tag) == klen) && slab_eq_str(slab, soff, key, klen));
  }
}

/// Linear probe for small key (klen < 16383): checks both h31 and klen in one integer compare.
// local
[[nodiscard]] int64_t strt_probe_small(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, int64_t mask, std::string key, int64_t klen, int64_t want_hk, int64_t h31, int64_t slot) {
  const auto moff = al_fx_add(sm_off_slots(), al_shl(slot, int64_t{1}));
  const auto tag = al_vec_ref(meta, moff);
  if (tag == int64_t{0}) {
    return al_fx_sub(int64_t{-1}, slot);
  } else if ((al_shr(tag, int64_t{14}) == want_hk) &&
    slab_eq_str(slab, al_vec_ref(meta, al_fx_add(moff, int64_t{1})), key, klen)) {
    return slot;
  } else {
    return strt_probe_small(
      meta,
      slab,
      mask,
      key,
      klen,
      want_hk,
      h31,
      (al_fx_add(slot, int64_t{1}) & mask)
    );
  }
}

/// Linear probe for large key (klen >= 16383).
// local
[[nodiscard]] int64_t strt_probe_large(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, int64_t mask, std::string key, int64_t klen, int64_t h31, int64_t slot) {
  const auto moff = al_fx_add(sm_off_slots(), al_shl(slot, int64_t{1}));
  const auto tag = al_vec_ref(meta, moff);
  if (tag == int64_t{0}) {
    return al_fx_sub(int64_t{-1}, slot);
  } else if (slot_key_match_p(
    slab,
    tag,
    al_vec_ref(meta, al_fx_add(moff, int64_t{1})),
    key,
    klen,
    h31
  )) {
    return slot;
  } else {
    return strt_probe_large(meta, slab, mask, key, klen, h31, (al_fx_add(slot, int64_t{1}) & mask));
  }
}

/// Locate string key: returns slot >= 0 on hit, or -(empty_slot + 1) < 0 on miss.
[[nodiscard]] int64_t strt_find_slot(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, std::string key, int64_t h31) {
  const auto mask = al_vec_ref(meta, sm_off_mask());
  const auto klen = al_len(key);
  if (klen < sm_large()) {
    return strt_probe_small(
      meta,
      slab,
      mask,
      key,
      klen,
      (al_shl(h31, int64_t{14}) | klen),
      h31,
      (h31 & mask)
    );
  } else {
    return strt_probe_large(meta, slab, mask, key, klen, h31, (h31 & mask));
  }
}

/// Return the stored value at occupied slot s (zero-copy from bigs for >=1 KiB values).
[[nodiscard]] std::string strt_slot_val_at(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, const std::vector<std::string>& bigs, int64_t s) {
  const auto moff = al_fx_add(sm_off_slots(), al_shl(s, int64_t{1}));
  const auto tag = al_vec_ref(meta, moff);
  const auto soff = al_vec_ref(meta, al_fx_add(moff, int64_t{1}));
  if (tag_side_val_p(tag)) {
    const auto vid = al_if(tag_large_key_p(tag), [&]() { return u8_vec_u32_at(slab, al_fx_add(soff, int64_t{4})); }, [&]() { return u8_vec_u32_at(slab, al_fx_add(soff, tag_klen(tag))); });
    return al_vec_ref(bigs, vid);
  } else if (tag_large_key_p(tag)) {
    const auto kl = u8_vec_u32_at(slab, soff);
    const auto vl = u8_vec_u32_at(slab, al_fx_add(soff, int64_t{4}));
    return slab_read_str(slab, al_fx_add(al_fx_add(soff, int64_t{8}), kl), vl);
  } else {
    return slab_read_str(slab, al_fx_add(soff, tag_klen(tag)), tag_vlen(tag));
  }
}

/// Lookup string key in O(1), returning stored value (zero-copy for >=1 KiB) or nil if absent.
[[nodiscard]] std::optional<std::string> strt_get(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, const std::vector<std::string>& bigs, std::string key, int64_t h31) {
  const auto r = strt_find_slot(meta, slab, key, h31);
  if (r >= int64_t{0}) {
    return strt_slot_val_at(meta, slab, bigs, r);
  } else {
    return std::nullopt;
  }
}

/// Return t iff string key is present.
[[nodiscard]] bool strt_has(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, std::string key, int64_t h31) {
  return (strt_find_slot(meta, slab, key, h31) >= int64_t{0});
}

/// True iff updating occupied inline slot s with a small value (<1024 B) fits in place in slab.
[[nodiscard]] bool strt_slot_inplace_ok_p(const std::vector<int64_t>& meta, int64_t s, int64_t new_vlen) {
  const auto tag = al_vec_ref(meta, al_fx_add(sm_off_slots(), al_shl(s, int64_t{1})));
  return ((!tag_large_key_p(tag)) &&
    (!tag_side_val_p(tag)) &&
    (new_vlen < strt_side_thresh()) &&
    (new_vlen <= tag_vlen(tag)));
}

/// Overwrite an existing inline slot's value bytes in place in slab (0 bump advance).
// !unique: slab: !u8-vec, -> !u8-vec
[[nodiscard]] std::vector<uint8_t> strt_write_slab_val_inplace(const std::vector<int64_t>& meta, std::vector<uint8_t> slab, int64_t s, std::string val) {
  const auto vl = al_len(val);
  if (vl == int64_t{0}) {
    return slab;
  } else {
    const auto moff = al_fx_add(sm_off_slots(), al_shl(s, int64_t{1}));
    const auto kl = tag_klen(al_vec_ref(meta, moff));
    const auto soff = al_vec_ref(meta, al_fx_add(moff, int64_t{1}));
    return u8_vec_copy_str(slab, al_fx_add(soff, kl), val);
  }
}

/// Update meta tag and live byte count after an in-place inline value overwrite at slot s.
// !unique: meta: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_meta_update_inplace(std::vector<int64_t> meta, int64_t s, int64_t h31, int64_t new_vlen) {
  const auto moff = al_fx_add(sm_off_slots(), al_shl(s, int64_t{1}));
  const auto tag = al_vec_ref(meta, moff);
  const auto kl = tag_klen(tag);
  const auto old_vl = tag_vlen(tag);
  const auto live = al_vec_ref(meta, sm_off_live());
  const auto nt = pack_inline_tag(h31, kl, new_vlen);
  return al_vec_set(al_vec_set(meta, moff, nt), sm_off_live(), al_fx_sub(live, al_fx_sub(old_vl, new_vlen)));
}

/// True iff appending need bytes fits in slab without compaction or growth.
[[nodiscard]] bool strt_slab_fits_p(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, int64_t need) {
  return (al_fx_add(al_vec_ref(meta, sm_off_used()), need) <= al_len(slab));
}

/// True iff compacting dead slab bytes (dead >= live or hitting 256 MiB) should run instead of growing.
[[nodiscard]] bool strt_slab_should_compact_p(const std::vector<int64_t>& meta, [[maybe_unused]] const std::vector<uint8_t>& slab, int64_t need) {
  const auto live = al_vec_ref(meta, sm_off_live());
  const auto used = al_vec_ref(meta, sm_off_used());
  return ((al_fx_add(live, need) <= sm_max_slab()) &&
    ((al_fx_sub(used, live) >= live) || (al_fx_add(used, need) > sm_max_slab())));
}

/// Compute 64-byte-aligned slab capacity >= max(256, min-bytes), capped at 256 MiB.
[[nodiscard]] int64_t strt_slab_target_cap(int64_t min_bytes) {
  if (min_bytes > sm_max_slab()) {
    throw std::runtime_error(al_str("acr_ets_core: string shard slab capacity exceeded"));
  } else {
    const auto a = align64(((min_bytes < int64_t{256}) ? int64_t{256} : min_bytes));
    if (a > sm_max_slab()) {
      return sm_max_slab();
    } else {
      return a;
    }
  }
}

/// Compaction Pass 1: copy all live entries sequentially into fresh nslab while borrowing meta & old-slab.
// local
// !unique: nslab: !u8-vec, -> !u8-vec
[[nodiscard]] std::vector<uint8_t> strt_compact_slab_loop(const std::vector<int64_t>& meta, const std::vector<uint8_t>& oslab, std::vector<uint8_t> nslab, int64_t s, int64_t cap, int64_t cur) {
  if (s >= cap) {
    return nslab;
  } else {
    const auto moff = al_fx_add(sm_off_slots(), al_shl(s, int64_t{1}));
    const auto tag = al_vec_ref(meta, moff);
    if (tag == int64_t{0}) {
      return strt_compact_slab_loop(meta, oslab, nslab, al_fx_add(s, int64_t{1}), cap, cur);
    } else {
      const auto soff = al_vec_ref(meta, al_fx_add(moff, int64_t{1}));
      const auto eb = strt_slot_entry_bytes(meta, oslab, s);
      const std::vector<uint8_t> ns1 = al_if((eb > int64_t{0}), [&]() { return u8_vec_copy(nslab, cur, oslab, soff, eb); }, [&]() { return nslab; }); // !unique
      return strt_compact_slab_loop(
        meta,
        oslab,
        ns1,
        al_fx_add(s, int64_t{1}),
        cap,
        al_fx_add(cur, eb)
      );
    }
  }
}

/// Allocate and populate a compacted slab targeting ~1.25x (live + need) bytes (tight memory footprint).
// !unique: -> !u8-vec
[[nodiscard]] std::vector<uint8_t> strt_compact_slab(const std::vector<int64_t>& meta, const std::vector<uint8_t>& oslab, int64_t need) {
  const auto live = al_vec_ref(meta, sm_off_live());
  const auto isl = al_vec_ref(meta, sm_off_islab());
  const auto req = al_fx_add(live, need);
  const auto pad = al_fx_add(req, al_shr(req, int64_t{2}));
  const auto want = al_if((pad < isl), [&]() { return isl; }, [&]() { return pad; });
  const auto tcap = strt_slab_target_cap(al_if((want > sm_max_slab()), [&]() { return req; }, [&]() { return want; }));
  return strt_compact_slab_loop(
    meta,
    oslab,
    al_u8_vec_make(tcap, int64_t{0}),
    int64_t{0},
    al_vec_ref(meta, sm_off_cap()),
    int64_t{0}
  );
}

/// Allocate and populate a shrunk slab targeting max(init-slab, ~1.5x live bytes) after mass deletes.
// !unique: -> !u8-vec
[[nodiscard]] std::vector<uint8_t> strt_shrink_slab(const std::vector<int64_t>& meta, const std::vector<uint8_t>& oslab) {
  const auto live = al_vec_ref(meta, sm_off_live());
  const auto isl = al_vec_ref(meta, sm_off_islab());
  const auto want = al_fx_add(live, al_shr(live, int64_t{1}));
  const auto tcap = strt_slab_target_cap(al_if((want < isl), [&]() { return isl; }, [&]() { return want; }));
  return strt_compact_slab_loop(
    meta,
    oslab,
    al_u8_vec_make(tcap, int64_t{0}),
    int64_t{0},
    al_vec_ref(meta, sm_off_cap()),
    int64_t{0}
  );
}

/// Compaction Pass 2: rewrite each live slot's slab_off to match compacted layout and reset used=live.
// local
// !unique: meta: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_compact_meta_loop(std::vector<int64_t> meta, const std::vector<uint8_t>& oslab, int64_t s, int64_t cap, int64_t cur) {
  if (s >= cap) {
    return al_vec_set(al_vec_set(meta, sm_off_used(), cur), sm_off_live(), cur);
  } else {
    const auto moff = al_fx_add(sm_off_slots(), al_shl(s, int64_t{1}));
    const auto tag = al_vec_ref(meta, moff);
    if (tag == int64_t{0}) {
      return strt_compact_meta_loop(meta, oslab, al_fx_add(s, int64_t{1}), cap, cur);
    } else {
      const auto eb = strt_slot_entry_bytes(meta, oslab, s);
      return strt_compact_meta_loop(
        al_vec_set(meta, al_fx_add(moff, int64_t{1}), cur),
        oslab,
        al_fx_add(s, int64_t{1}),
        cap,
        al_fx_add(cur, eb)
      );
    }
  }
}

/// Rewrite slot offsets in meta after strt-compact-slab or strt-shrink-slab while old slab is borrowed.
// !unique: meta: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_compact_meta(std::vector<int64_t> meta, const std::vector<uint8_t>& oslab) {
  const auto cap = al_vec_ref(meta, sm_off_cap());
  return strt_compact_meta_loop(meta, oslab, int64_t{0}, cap, int64_t{0});
}

/// Grow slab by ~1.5x (up to 256 MiB) and bulk-copy used bytes via u8-vec-copy.
// !unique: -> !u8-vec
[[nodiscard]] std::vector<uint8_t> strt_grow_slab(const std::vector<uint8_t>& slab, int64_t used, int64_t need) {
  const auto scap = al_len(slab);
  const auto g15 = al_fx_add(scap, al_shr(scap, int64_t{1}));
  const auto req = al_fx_add(used, need);
  const auto reqp = al_fx_add(req, al_shr(req, int64_t{3}));
  const auto want = al_if((g15 > reqp), [&]() { return g15; }, [&]() { return reqp; });
  const auto ncap = strt_slab_target_cap(al_if((want > sm_max_slab()), [&]() { return req; }, [&]() { return want; }));
  const std::vector<uint8_t> ns = al_u8_vec_make(ncap, int64_t{0}); // !unique
  if (used > int64_t{0}) {
    return u8_vec_copy(ns, int64_t{0}, slab, int64_t{0}, used);
  } else {
    return ns;
  }
}

/// Append inline (<1024 B val) (key, val) entry into slab at offset off.
// !unique: slab: !u8-vec, -> !u8-vec
[[nodiscard]] std::vector<uint8_t> strt_write_slab_entry(std::vector<uint8_t> slab, int64_t off, std::string key, std::string val) {
  const auto kl = al_len(key);
  const auto vl = al_len(val);
  if (kl < sm_large()) {
    const std::vector<uint8_t> s1 = al_if((kl > int64_t{0}), [&]() { return u8_vec_copy_str(slab, off, key); }, [&]() { return slab; }); // !unique
    if (vl > int64_t{0}) {
      return u8_vec_copy_str(s1, al_fx_add(off, kl), val);
    } else {
      return s1;
    }
  } else {
    const std::vector<uint8_t> s0 = u8_vec_set_u32(u8_vec_set_u32(slab, off, kl), al_fx_add(off, int64_t{4}), vl); // !unique
    const std::vector<uint8_t> s1 = al_if((kl > int64_t{0}), [&]() { return u8_vec_copy_str(s0, al_fx_add(off, int64_t{8}), key); }, [&]() { return s0; }); // !unique
    if (vl > int64_t{0}) {
      return u8_vec_copy_str(s1, al_fx_add(al_fx_add(off, int64_t{8}), kl), val);
    } else {
      return s1;
    }
  }
}

/// Append side-arena (>=1024 B val) entry ([key][u32 vid] or [u32 klen][u32 vid][key]) into slab at off.
// !unique: slab: !u8-vec, -> !u8-vec
[[nodiscard]] std::vector<uint8_t> strt_write_slab_side_entry(std::vector<uint8_t> slab, int64_t off, std::string key, int64_t vid) {
  const auto kl = al_len(key);
  if (kl < sm_large()) {
    const std::vector<uint8_t> s1 = al_if((kl > int64_t{0}), [&]() { return u8_vec_copy_str(slab, off, key); }, [&]() { return slab; }); // !unique
    return u8_vec_set_u32(s1, al_fx_add(off, kl), vid);
  } else {
    const std::vector<uint8_t> s0 = u8_vec_set_u32(u8_vec_set_u32(slab, off, kl), al_fx_add(off, int64_t{4}), vid); // !unique
    if (kl > int64_t{0}) {
      return u8_vec_copy_str(s0, al_fx_add(off, int64_t{8}), key);
    } else {
      return s0;
    }
  }
}

/// Write inline-val slot s and update cnt/used/live (old-bytes=0 on fresh insert).
// !unique: meta: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_meta_write_slot(std::vector<int64_t> meta, int64_t s, int64_t h31, int64_t klen, int64_t vlen, int64_t new_off, int64_t need, int64_t old_bytes, bool is_new) {
  const auto moff = al_fx_add(sm_off_slots(), al_shl(s, int64_t{1}));
  const auto tag = pack_inline_tag(h31, klen, vlen);
  const auto cnt = al_vec_ref(meta, sm_off_cnt());
  const auto live = al_vec_ref(meta, sm_off_live());
  const std::vector<int64_t> m1 = al_vec_set(al_vec_set(meta, moff, tag), al_fx_add(moff, int64_t{1}), new_off); // !unique
  const std::vector<int64_t> m2 = al_vec_set(al_vec_set(m1, sm_off_used(), al_fx_add(new_off, need)), sm_off_live(), al_fx_add(al_fx_sub(live, old_bytes), need)); // !unique
  if (is_new) {
    return al_vec_set(m2, sm_off_cnt(), al_fx_add(cnt, int64_t{1}));
  } else {
    return m2;
  }
}

/// Write side-val slot s and update cnt/used/live (old-bytes=0 on fresh insert).
// !unique: meta: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_meta_write_side_slot(std::vector<int64_t> meta, int64_t s, int64_t h31, int64_t klen, int64_t new_off, int64_t need, int64_t old_bytes, bool is_new) {
  const auto moff = al_fx_add(sm_off_slots(), al_shl(s, int64_t{1}));
  const auto tag = pack_side_tag(h31, klen);
  const auto cnt = al_vec_ref(meta, sm_off_cnt());
  const auto live = al_vec_ref(meta, sm_off_live());
  const std::vector<int64_t> m1 = al_vec_set(al_vec_set(meta, moff, tag), al_fx_add(moff, int64_t{1}), new_off); // !unique
  const std::vector<int64_t> m2 = al_vec_set(al_vec_set(m1, sm_off_used(), al_fx_add(new_off, need)), sm_off_live(), al_fx_add(al_fx_sub(live, old_bytes), need)); // !unique
  if (is_new) {
    return al_vec_set(m2, sm_off_cnt(), al_fx_add(cnt, int64_t{1}));
  } else {
    return m2;
  }
}

/// Update meta counters when allocating one side large-value slot (from bfree if non-empty, else bump).
// !unique: meta: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_meta_alloc_big(std::vector<int64_t> meta, bool from_free) {
  const auto blive = al_vec_ref(meta, sm_off_blive());
  if (from_free) {
    const auto bf = al_vec_ref(meta, sm_off_bfree());
    return al_vec_set(al_vec_set(meta, sm_off_bfree(), al_fx_sub(bf, int64_t{1})), sm_off_blive(), al_fx_add(blive, int64_t{1}));
  } else {
    const auto blen = al_vec_ref(meta, sm_off_blen());
    return al_vec_set(al_vec_set(meta, sm_off_blen(), al_fx_add(blen, int64_t{1})), sm_off_blive(), al_fx_add(blive, int64_t{1}));
  }
}

/// Update meta counters when freeing one side large-value slot onto bfree.
// !unique: meta: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_meta_free_big(std::vector<int64_t> meta) {
  const auto bf = al_vec_ref(meta, sm_off_bfree());
  const auto blive = al_vec_ref(meta, sm_off_blive());
  return al_vec_set(al_vec_set(meta, sm_off_bfree(), al_fx_add(bf, int64_t{1})), sm_off_blive(), al_if((blive > int64_t{0}), [&]() { return al_fx_sub(blive, int64_t{1}); }, [&]() { return int64_t{0}; }));
}

/// Reset side-arena bump/freelist counters after reclaiming an empty bigs vector.
// !unique: meta: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_meta_reset_bigs(std::vector<int64_t> meta) {
  return al_vec_set(al_vec_set(meta, sm_off_blen(), int64_t{0}), sm_off_bfree(), int64_t{0});
}

/// Copy [i..n) entries from src string vector into fresh dst string vector.
// local
// !unique: dst: (!vec str), -> (!vec str)
[[nodiscard]] std::vector<std::string> copy_str_vec(const std::vector<std::string>& src, std::vector<std::string> dst, int64_t i, int64_t n) {
  if (i >= n) {
    return dst;
  } else {
    return copy_str_vec(src, al_vec_set(dst, i, al_vec_ref(src, i)), al_fx_add(i, int64_t{1}), n);
  }
}

/// Grow side bigs vector by ~1.5x (min 16, max 8,388,608) while preserving indices.
// !unique: -> (!vec str)
[[nodiscard]] std::vector<std::string> strt_grow_bigs(const std::vector<std::string>& bigs) {
  const auto ocap = al_len(bigs);
  const auto g15 = al_if((ocap < int64_t{16}), [&]() { return int64_t{16}; }, [&]() { return al_fx_add(ocap, al_shr(ocap, int64_t{1})); });
  const auto ncap = al_if((g15 > sm_max_bigs()), [&]() { return sm_max_bigs(); }, [&]() { return g15; });
  return copy_str_vec(bigs, al_vec_make(ncap, ""), int64_t{0}, ocap);
}

/// Copy [i..n) entries from src i32-vec into fresh dst i32-vec.
// local
// !unique: dst: !i32-vec, -> !i32-vec
[[nodiscard]] std::vector<int32_t> copy_i32_vec(const std::vector<int32_t>& src, std::vector<int32_t> dst, int64_t i, int64_t n) {
  if (i >= n) {
    return dst;
  } else {
    return copy_i32_vec(src, al_vec_set(dst, i, al_vec_ref(src, i)), al_fx_add(i, int64_t{1}), n);
  }
}

/// Grow bfree i32-vec to match ncap (matching bigs capacity so freeing never overflows bfree).
// !unique: -> !i32-vec
[[nodiscard]] std::vector<int32_t> strt_grow_bfree(const std::vector<int32_t>& bfree, int64_t bfree_len, int64_t ncap) {
  return copy_i32_vec(bfree, al_i32_vec_make(ncap, int64_t{0}), int64_t{0}, bfree_len);
}

/// Rehash one (tag, soff) slot into an empty bucket of resized meta dst.
// local
// !unique: dst: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_rehash_put(std::vector<int64_t> dst, int64_t tag, int64_t soff, int64_t slot, int64_t nmask) {
  const auto moff = al_fx_add(sm_off_slots(), al_shl(slot, int64_t{1}));
  if (al_vec_ref(dst, moff) == int64_t{0}) {
    return al_vec_set(al_vec_set(dst, moff, tag), al_fx_add(moff, int64_t{1}), soff);
  } else {
    return strt_rehash_put(dst, tag, soff, (al_fx_add(slot, int64_t{1}) & nmask), nmask);
  }
}

/// Single-pass meta resize loop: rehashes directly from stored h31 without touching slab.
// local
// !unique: dst: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_meta_resize_loop(const std::vector<int64_t>& old, std::vector<int64_t> dst, int64_t i, int64_t ocap, int64_t nmask) {
  if (i >= ocap) {
    return dst;
  } else {
    const auto moff = al_fx_add(sm_off_slots(), al_shl(i, int64_t{1}));
    const auto tag = al_vec_ref(old, moff);
    if (tag == int64_t{0}) {
      return strt_meta_resize_loop(old, dst, al_fx_add(i, int64_t{1}), ocap, nmask);
    } else {
      const auto soff = al_vec_ref(old, al_fx_add(moff, int64_t{1}));
      return strt_meta_resize_loop(
        old,
        strt_rehash_put(dst, tag, soff, (tag_h31(tag) & nmask), nmask),
        al_fx_add(i, int64_t{1}),
        ocap,
        nmask
      );
    }
  }
}

/// Allocate a string metadata table of capacity ncap and rehash all entries in one pass (preserving headers).
// !unique: -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_meta_resize_copy(const std::vector<int64_t>& old, int64_t ncap) {
  if (ncap > sm_max_cap()) {
    throw std::runtime_error(al_str("acr_ets_core: string shard capacity exceeded"));
  } else {
    const auto ocap = al_vec_ref(old, sm_off_cap());
    const auto nmask = al_fx_sub(ncap, int64_t{1});
    const std::vector<int64_t> d0 = al_i64_vec_make(al_fx_add(sm_off_slots(), al_shl(ncap, int64_t{1})), int64_t{0}); // !unique
    const std::vector<int64_t> d1 = al_vec_set(al_vec_set(al_vec_set(d0, sm_off_cap(), ncap), sm_off_mask(), nmask), sm_off_cnt(), al_vec_ref(old, sm_off_cnt())); // !unique
    const std::vector<int64_t> d2 = al_vec_set(al_vec_set(al_vec_set(d1, sm_off_used(), al_vec_ref(old, sm_off_used())), sm_off_live(), al_vec_ref(old, sm_off_live())), sm_off_blen(), al_vec_ref(old, sm_off_blen())); // !unique
    const std::vector<int64_t> d3 = al_vec_set(al_vec_set(al_vec_set(d2, sm_off_blive(), al_vec_ref(old, sm_off_blive())), sm_off_seed(), al_vec_ref(old, sm_off_seed())), sm_off_bfree(), al_vec_ref(old, sm_off_bfree())); // !unique
    const std::vector<int64_t> d4 = al_vec_set(al_vec_set(d3, sm_off_icap(), al_vec_ref(old, sm_off_icap())), sm_off_islab(), al_vec_ref(old, sm_off_islab())); // !unique
    return strt_meta_resize_loop(old, d4, int64_t{0}, ocap, nmask);
  }
}

/// Allocate a 2x-capacity string metadata table and rehash all entries in one pass.
// !unique: -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_meta_grow_copy(const std::vector<int64_t>& old) {
  const auto ocap = al_vec_ref(old, sm_off_cap());
  if (ocap >= sm_max_cap()) {
    throw std::runtime_error(al_str("acr_ets_core: string shard capacity exceeded"));
  } else {
    return strt_meta_resize_copy(old, al_shl(ocap, int64_t{1}));
  }
}

/// Find the exact slot in resized nmeta carrying (tag, soff) by probing from (tag-h31 & nmask).
// local
[[nodiscard]] int64_t strt_find_by_soff(const std::vector<int64_t>& nmeta, int64_t tag, int64_t soff, int64_t slot, int64_t nmask) {
  const auto moff = al_fx_add(sm_off_slots(), al_shl(slot, int64_t{1}));
  const auto nt = al_vec_ref(nmeta, moff);
  if (nt == int64_t{0}) {
    return int64_t{-1};
  } else if ((nt == tag) && (al_vec_ref(nmeta, al_fx_add(moff, int64_t{1})) == soff)) {
    return slot;
  } else {
    return strt_find_by_soff(nmeta, tag, soff, (al_fx_add(slot, int64_t{1}) & nmask), nmask);
  }
}

/// Remap TTL node back-index array from old meta slots to resized nmeta slots.
// !unique: ntn: !i32-vec, -> !i32-vec
[[nodiscard]] std::vector<int32_t> strt_remap_tnodes(const std::vector<int64_t>& old, const std::vector<int64_t>& nmeta, const std::vector<int32_t>& otn, std::vector<int32_t> ntn, int64_t i, int64_t ocap) {
  if (i >= ocap) {
    return ntn;
  } else {
    const auto nid = al_vec_ref(otn, i);
    if (nid < int64_t{0}) {
      return strt_remap_tnodes(old, nmeta, otn, ntn, al_fx_add(i, int64_t{1}), ocap);
    } else {
      const auto moff = al_fx_add(sm_off_slots(), al_shl(i, int64_t{1}));
      const auto tag = al_vec_ref(old, moff);
      const auto soff = al_vec_ref(old, al_fx_add(moff, int64_t{1}));
      const auto nmask = al_vec_ref(nmeta, sm_off_mask());
      const auto ns = strt_find_by_soff(nmeta, tag, soff, (tag_h31(tag) & nmask), nmask);
      return strt_remap_tnodes(
        old,
        nmeta,
        otn,
        al_if((ns >= int64_t{0}), [&]() { return al_vec_set(ntn, ns, nid); }, [&]() { return ntn; }),
        al_fx_add(i, int64_t{1}),
        ocap
      );
    }
  }
}

/// Remap timing-wheel ht-slot back-pointers from old meta slots to resized nmeta slots.
// !unique: w: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_remap_wheel(const std::vector<int64_t>& old, const std::vector<int64_t>& nmeta, const std::vector<int32_t>& otn, std::vector<int64_t> w, int64_t i, int64_t ocap) {
  if (i >= ocap) {
    return w;
  } else {
    const auto nid = al_vec_ref(otn, i);
    if (nid < int64_t{0}) {
      return strt_remap_wheel(old, nmeta, otn, w, al_fx_add(i, int64_t{1}), ocap);
    } else {
      const auto moff = al_fx_add(sm_off_slots(), al_shl(i, int64_t{1}));
      const auto tag = al_vec_ref(old, moff);
      const auto soff = al_vec_ref(old, al_fx_add(moff, int64_t{1}));
      const auto nmask = al_vec_ref(nmeta, sm_off_mask());
      const auto ns = strt_find_by_soff(nmeta, tag, soff, (tag_h31(tag) & nmask), nmask);
      return strt_remap_wheel(
        old,
        nmeta,
        otn,
        al_if((ns >= int64_t{0}), [&]() { return wh::wheel_set_ht(w, nid, ns); }, [&]() { return w; }),
        al_fx_add(i, int64_t{1}),
        ocap
      );
    }
  }
}

/// Backward-shift Pass 1 (TTL active): update wheel ht-slot back-pointers using unmodified meta.
// local
// !unique: w: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_sh_wh_loop(const std::vector<int64_t>& meta, const std::vector<int32_t>& tn, std::vector<int64_t> w, int64_t mask, int64_t hole, int64_t cur) {
  const auto tag = al_vec_ref(meta, al_fx_add(sm_off_slots(), al_shl(cur, int64_t{1})));
  if (tag == int64_t{0}) {
    return w;
  } else if (shift_needed_p(hole, cur, (tag_h31(tag) & mask), mask)) {
    const auto nid = al_vec_ref(tn, cur);
    const std::vector<int64_t> w1 = al_if((nid >= int64_t{0}), [&]() { return wh::wheel_set_ht(w, nid, hole); }, [&]() { return w; }); // !unique
    return strt_sh_wh_loop(meta, tn, w1, mask, cur, (al_fx_add(cur, int64_t{1}) & mask));
  } else {
    return strt_sh_wh_loop(meta, tn, w, mask, hole, (al_fx_add(cur, int64_t{1}) & mask));
  }
}

/// Update timing-wheel ht-slot back-pointers prior to deleting slot hole from string meta.
// !unique: w: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_shift_wheel(const std::vector<int64_t>& meta, const std::vector<int32_t>& tn, std::vector<int64_t> w, int64_t hole) {
  const auto mask = al_vec_ref(meta, sm_off_mask());
  return strt_sh_wh_loop(meta, tn, w, mask, hole, (al_fx_add(hole, int64_t{1}) & mask));
}

/// Backward-shift Pass 2 (TTL active): shift tnodes entries and clear vacated tail to -1.
// local
// !unique: tn: !i32-vec, -> !i32-vec
[[nodiscard]] std::vector<int32_t> strt_sh_tn_loop(const std::vector<int64_t>& meta, std::vector<int32_t> tn, int64_t mask, int64_t hole, int64_t cur) {
  const auto tag = al_vec_ref(meta, al_fx_add(sm_off_slots(), al_shl(cur, int64_t{1})));
  if (tag == int64_t{0}) {
    return al_vec_set(tn, hole, int64_t{-1});
  } else if (shift_needed_p(hole, cur, (tag_h31(tag) & mask), mask)) {
    const auto nid = al_vec_ref(tn, cur);
    return strt_sh_tn_loop(
      meta,
      al_vec_set(tn, hole, nid),
      mask,
      cur,
      (al_fx_add(cur, int64_t{1}) & mask)
    );
  } else {
    return strt_sh_tn_loop(meta, tn, mask, hole, (al_fx_add(cur, int64_t{1}) & mask));
  }
}

/// Shift TTL node index side array prior to deleting slot hole from string meta.
// !unique: tn: !i32-vec, -> !i32-vec
[[nodiscard]] std::vector<int32_t> strt_shift_tnodes(const std::vector<int64_t>& meta, std::vector<int32_t> tn, int64_t hole) {
  const auto mask = al_vec_ref(meta, sm_off_mask());
  return strt_sh_tn_loop(meta, tn, mask, hole, (al_fx_add(hole, int64_t{1}) & mask));
}

/// Backward-shift Pass 3: shift [tag, slab_off] slots in meta and zero vacated tail (0 tombstones).
// local
// !unique: meta: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_sh_meta_loop(std::vector<int64_t> meta, int64_t mask, int64_t hole, int64_t cur) {
  const auto coff = al_fx_add(sm_off_slots(), al_shl(cur, int64_t{1}));
  const auto tag = al_vec_ref(meta, coff);
  if (tag == int64_t{0}) {
    const auto hoff = al_fx_add(sm_off_slots(), al_shl(hole, int64_t{1}));
    return al_vec_set(al_vec_set(meta, hoff, int64_t{0}), al_fx_add(hoff, int64_t{1}), int64_t{0});
  } else if (shift_needed_p(hole, cur, (tag_h31(tag) & mask), mask)) {
    const auto soff = al_vec_ref(meta, al_fx_add(coff, int64_t{1}));
    const auto hoff = al_fx_add(sm_off_slots(), al_shl(hole, int64_t{1}));
    const std::vector<int64_t> m1 = al_vec_set(al_vec_set(meta, hoff, tag), al_fx_add(hoff, int64_t{1}), soff); // !unique
    return strt_sh_meta_loop(m1, mask, cur, (al_fx_add(cur, int64_t{1}) & mask));
  } else {
    return strt_sh_meta_loop(meta, mask, hole, (al_fx_add(cur, int64_t{1}) & mask));
  }
}

/// Delete occupied string slot hole via backward-shift and decrement cnt and slab-live.
// !unique: meta: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> strt_del_slot(std::vector<int64_t> meta, const std::vector<uint8_t>& slab, int64_t hole) {
  const auto eb = strt_slot_entry_bytes(meta, slab, hole);
  const auto mask = al_vec_ref(meta, sm_off_mask());
  const auto cnt = al_vec_ref(meta, sm_off_cnt());
  const auto live = al_vec_ref(meta, sm_off_live());
  const std::vector<int64_t> m1 = strt_sh_meta_loop(meta, mask, hole, (al_fx_add(hole, int64_t{1}) & mask)); // !unique
  return al_vec_set(al_vec_set(m1, sm_off_cnt(), al_if((cnt > int64_t{0}), [&]() { return al_fx_sub(cnt, int64_t{1}); }, [&]() { return int64_t{0}; })), sm_off_live(), al_if((live > eb), [&]() { return al_fx_sub(live, eb); }, [&]() { return int64_t{0}; }));
}

/// Materialize the stored key string at occupied slot s.
// local
[[nodiscard]] std::string strt_slot_key_at(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, int64_t s) {
  const auto moff = al_fx_add(sm_off_slots(), al_shl(s, int64_t{1}));
  const auto tag = al_vec_ref(meta, moff);
  const auto soff = al_vec_ref(meta, al_fx_add(moff, int64_t{1}));
  if (tag_large_key_p(tag)) {
    return slab_read_str(slab, al_fx_add(soff, int64_t{8}), u8_vec_u32_at(slab, soff));
  } else {
    return slab_read_str(slab, soff, tag_klen(tag));
  }
}

/// Collect all live string keys in descending slot order (O(cap), no sort or reverse).
// local
[[nodiscard]] std::vector<std::string> strt_keys_loop(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, int64_t i, std::vector<std::string> acc) {
  if (i < int64_t{0}) {
    return acc;
  } else if (al_vec_ref(meta, al_fx_add(sm_off_slots(), al_shl(i, int64_t{1}))) == int64_t{0}) {
    return strt_keys_loop(meta, slab, al_fx_sub(i, int64_t{1}), acc);
  } else {
    return strt_keys_loop(
      meta,
      slab,
      al_fx_sub(i, int64_t{1}),
      al_cons(strt_slot_key_at(meta, slab, i), acc)
    );
  }
}

/// Return all live string keys currently stored in the hybrid table.
[[nodiscard]] std::vector<std::string> strt_keys(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab) {
  return strt_keys_loop(meta, slab, al_fx_sub(al_vec_ref(meta, sm_off_cap()), int64_t{1}), {});
}

/// Read all present keys from a batch list into (key . val) pairs using the table's HashDoS seed.
[[nodiscard]] std::vector<std::pair<std::string, std::string>> strt_read_many(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, const std::vector<std::string>& bigs, std::vector<std::string> keys, std::vector<std::pair<std::string, std::string>> acc) {
  if (al_list_empty(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto v = strt_get(meta, slab, bigs, k, hash_str31(hash_str60_seeded(k, strt_seed(meta))));
    return strt_read_many(
      meta,
      slab,
      bigs,
      al_tail(keys),
      al_if(al_is_null(v), [&]() { return acc; }, [&]() { return al_cons(al_cons(k, v), acc); })
    );
  }
}

}  // namespace acr_ets_core

