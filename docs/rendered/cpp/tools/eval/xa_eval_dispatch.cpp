// [Alien pure view (cpp) | 21 fns, 0 structs | 7 effectful]
// effects: sys-exec=1, xa-jit-call=1, spawn=1, pmap=1, io=5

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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }
[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }

// Alien `int` is an exact integer; this C++20 view spells it as 64-bit AlInt: int arithmetic is checked and
// throws std::overflow_error past the int64_t range, as does evaluating an integer literal beyond it.
using AlInt = int64_t;

[[nodiscard]] std::tuple<AlVal, AlVal> xae_dispatch_builtin_go(auto bname, auto arg_vals, auto genv);

/// Finish pure dispatch with scalar floats, persistent vectors, aliases, and foreign-operation diagnostics.
// local
[[nodiscard]] AlVal xae_dispatch_pure_tail(auto bname, auto arg_vals, auto genv) {
  const auto xar_case_k = bname;
  if (al_equal(xar_case_k, al_sym("f64"))) {
    return xae_b_f64(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64->int"))) {
    return xae_b_f64_to_int(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64->str"))) {
    return xae_b_f64_to_str(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64p"))) {
    return xae_b_f64p(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64+"))) {
    return xae_b_f64_add(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-"))) {
    return xae_b_f64_sub(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64*"))) {
    return xae_b_f64_mul(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64/"))) {
    return xae_b_f64_div(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64sqrt"))) {
    return xae_b_f64sqrt(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-floor"))) {
    return xae_b_f64_floor(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-ceil"))) {
    return xae_b_f64_ceil(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-trunc"))) {
    return xae_b_f64_trunc(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-fma"))) {
    return xae_b_f64_fma(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32-fma"))) {
    return xae_b_f32_fma(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f16-bits->f32"))) {
    return xae_b_f16_widen(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32->f16-bits"))) {
    return xae_b_f16_narrow(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64<"))) {
    return xae_b_f64_lt(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64>"))) {
    return xae_b_f64_gt(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64="))) {
    return xae_b_f64_eq(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("pvec-empty"))) {
    return xae_b_pvec_empty(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("pvecp"))) {
    return xae_b_pvecp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("pvec-len"))) {
    return xae_b_pvec_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("pvec-ref"))) {
    return xae_b_pvec_ref(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("pvec-set"))) {
    return xae_b_pvec_set(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("pvec-push"))) {
    return xae_b_pvec_push(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("xa-pvec-ok-p"))) {
    return xae_b_xa_pvec_ok_p(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("xa-pvec-len"))) {
    return xae_b_xa_pvec_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("xa-pvec-ref"))) {
    return xae_b_xa_pvec_ref(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("map"))) {
    return xae_b_map(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("len"))) {
    return xae_b_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("at"))) {
    return xae_b_at(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("put"))) {
    return xae_b_put(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("str"))) {
    return xae_b_str(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("sym"))) {
    return xae_b_sym(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("int"))) {
    return xae_b_int(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("cat"))) {
    return xae_b_string_append(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("sub"))) {
    return xae_b_substring(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("byte"))) {
    return xae_b_byte(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("get"))) {
    return xae_b_map_get(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("has"))) {
    return xae_b_map_has(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("del"))) {
    return xae_b_map_del(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("map-get-or"))) {
    return xae_b_map_get_or(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("get-or"))) {
    return xae_b_map_get_or(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("vec-get-or"))) {
    return xae_b_vec_get_or(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("pvec-get-or"))) {
    return xae_b_pvec_get_or(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("list-head-or"))) {
    return xae_b_list_head_or(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("try-parse-lisp"))) {
    return xae_b_try_parse_lisp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("xa-std-parse-lisp-try"))) {
    return xae_b_xa_std_parse_lisp_try(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("futurep"))) {
    return xae_b_futurep(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("vec-append")) || al_equal(xar_case_k, al_sym("vec-push")) || al_equal(xar_case_k, al_sym("vec-sub")) || al_equal(xar_case_k, al_sym("vec-take")) || al_equal(xar_case_k, al_sym("vec-drop")) || al_equal(xar_case_k, al_sym("vec-tail"))) {
    return xae_t21_dispatch(bname, arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("ffi-null-ptr"))) {
    (void)(xae_arity0(arg_vals, "ffi-null-ptr"));
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("ffi-ptr-null?"))) {
    const auto p = xae_expect_int(xae_arity1(arg_vals, "ffi-ptr-null?"), "ffi-ptr-null?");
    return (p == int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("ffi-ptr-add")) || al_equal(xar_case_k, al_sym("ffi-read-bytes")) || al_equal(xar_case_k, al_sym("ffi-write-bytes")) || al_equal(xar_case_k, al_sym("ffi-read-str")) || al_equal(xar_case_k, al_sym("ffi-read-cstr")) || al_equal(xar_case_k, al_sym("ffi-read-i64")) || al_equal(xar_case_k, al_sym("ffi-read-i64-fx")) || al_equal(xar_case_k, al_sym("ffi-write-i64")) || al_equal(xar_case_k, al_sym("ffi-read-i32")) || al_equal(xar_case_k, al_sym("ffi-read-u32")) || al_equal(xar_case_k, al_sym("ffi-write-i32")) || al_equal(xar_case_k, al_sym("ffi-read-f64")) || al_equal(xar_case_k, al_sym("ffi-write-f64")) || al_equal(xar_case_k, al_sym("ffi-read-f32")) || al_equal(xar_case_k, al_sym("ffi-write-f32")) || al_equal(xar_case_k, al_sym("ffi-read-u32-be")) || al_equal(xar_case_k, al_sym("ffi-write-u32-be")) || al_equal(xar_case_k, al_sym("ffi-read-u64-be")) || al_equal(xar_case_k, al_sym("ffi-write-u64-be")) || al_equal(xar_case_k, al_sym("ffi-find-json-special")) || al_equal(xar_case_k, al_sym("ffi-skip-json-ws")) || al_equal(xar_case_k, al_sym("ffi-read-u8")) || al_equal(xar_case_k, al_sym("ffi-write-u8")) || al_equal(xar_case_k, al_sym("ffi-memcpy")) || al_equal(xar_case_k, al_sym("ffi-memset")) || al_equal(xar_case_k, al_sym("ffi-span-eq")) || al_equal(xar_case_k, al_sym("ffi-memeq")) || al_equal(xar_case_k, al_sym("ffi-copy-at")) || al_equal(xar_case_k, al_sym("ffi-scan-copy-json-str")) || al_equal(xar_case_k, al_sym("ffi-parse-i64-to")) || al_equal(xar_case_k, al_sym("ffi-parse-f64-to")) || al_equal(xar_case_k, al_sym("ffi-read-leb128-to")) || al_equal(xar_case_k, al_sym("ffi-read-zigzag-to")) || al_equal(xar_case_k, al_sym("ffi-read-zigzag-array")) || al_equal(xar_case_k, al_sym("ffi-write-leb128")) || al_equal(xar_case_k, al_sym("ffi-write-zigzag")) || al_equal(xar_case_k, al_sym("ffi-write-zigzag-from")) || al_equal(xar_case_k, al_sym("ffi-write-zigzag-array")) || al_equal(xar_case_k, al_sym("ffi-write-i64-dec")) || al_equal(xar_case_k, al_sym("ffi-read-f64-vec")) || al_equal(xar_case_k, al_sym("ffi-read-f64-vec-into!")) || al_equal(xar_case_k, al_sym("ffi-write-f64-vec")) || al_equal(xar_case_k, al_sym("ffi-read-i64-vec")) || al_equal(xar_case_k, al_sym("ffi-write-i64-vec")) || al_equal(xar_case_k, al_sym("ffi-f64-dot-ptr")) || al_equal(xar_case_k, al_sym("ffi-f64-dot-norm-ptr")) || al_equal(xar_case_k, al_sym("ffi-alloc-buf")) || al_equal(xar_case_k, al_sym("ffi-free-buf")) || al_equal(xar_case_k, al_sym("ffi-state-get")) || al_equal(xar_case_k, al_sym("ffi-state-set")) || al_equal(xar_case_k, al_sym("ffi-secret-alloc")) || al_equal(xar_case_k, al_sym("ffi-zeroize!")) || al_equal(xar_case_k, al_sym("secret-slot-from-ffi")) || al_equal(xar_case_k, al_sym("ffi-aes128-gcm-seal")) || al_equal(xar_case_k, al_sym("ffi-aes128-gcm-open")) || al_equal(xar_case_k, al_sym("ffi-aes256-gcm-seal")) || al_equal(xar_case_k, al_sym("ffi-aes256-gcm-open")) || al_equal(xar_case_k, al_sym("ffi-chacha20-poly1305-seal")) || al_equal(xar_case_k, al_sym("ffi-chacha20-poly1305-open")) || al_equal(xar_case_k, al_sym("ffi-sha256")) || al_equal(xar_case_k, al_sym("ffi-hmac-sha256"))) {
    return xae_raise(al_cat("FFI error: cannot execute foreign memory builtin '", al_str(bname), "' in alien-eval interpreter (compile with --out-obj)"));
  } else if (al_equal(xar_case_k, al_sym("sys-fd-read-ptr")) || al_equal(xar_case_k, al_sym("sys-fd-read-exact-ptr")) || al_equal(xar_case_k, al_sym("sys-fd-write-ptr")) || al_equal(xar_case_k, al_sym("sys-fd-read-bytes")) || al_equal(xar_case_k, al_sym("sys-fd-write-bytes"))) {
    return xae_raise(al_cat("IO error: cannot execute raw-fd I/O builtin '", al_str(bname), "' in alien-eval interpreter (compile with --out-obj)"));
  } else {
    return xae_dispatch_word(bname, arg_vals, genv);
  }
}

/// Dispatch fixnum, byte, slice, map, and packed vector operations before the remaining pure builtins.
[[nodiscard]] AlVal xae_dispatch_pure_2(auto bname, auto arg_vals, auto genv) {
  const auto xar_case_k = bname;
  if (al_equal(xar_case_k, al_sym("fx+"))) {
    return xae_b_fx_add(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return xae_b_fx_sub(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fx*"))) {
    return xae_b_fx_mul(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fx/"))) {
    return xae_b_fx_div(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fxmod"))) {
    return xae_b_fx_mod(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return xae_b_fx_lt(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return xae_b_fx_gt(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return xae_b_fx_le(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return xae_b_fx_ge(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return xae_b_fx_eq(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fxand"))) {
    return xae_b_fxand(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fxor"))) {
    return xae_b_fxor(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fxxor"))) {
    return xae_b_fxxor(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fxshl"))) {
    return xae_b_fxshl(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fxshr"))) {
    return xae_b_fxshr(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-skip-ws"))) {
    return xae_b_bytes_skip_ws(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-scan-atom"))) {
    return xae_b_bytes_scan_atom(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-find-byte"))) {
    return xae_b_bytes_find_byte(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-find-non-ascii"))) {
    return xae_b_bytes_find_non_ascii(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-find-html-special"))) {
    return xae_b_bytes_find_html_special(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-find-byte-in"))) {
    return xae_b_bounded_scan(arg_vals, "bytes-find-byte-in", al_sym("find"));
  } else if (al_equal(xar_case_k, al_sym("bytes-find-json-special"))) {
    return xae_b_bounded_scan(arg_vals, "bytes-find-json-special", al_sym("special"));
  } else if (al_equal(xar_case_k, al_sym("bytes-skip-json-ws"))) {
    return xae_b_bounded_scan(arg_vals, "bytes-skip-json-ws", al_sym("ws"));
  } else if (al_equal(xar_case_k, al_sym("bytes-span-eq"))) {
    return xae_b_string_eq_at(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("strbuf-new"))) {
    return xae_b_strbuf_new(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("strbufp"))) {
    return xae_b_strbufp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("strbuf-len"))) {
    return xae_b_strbuf_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("strbuf-push-byte!"))) {
    return xae_b_strbuf_push_byte(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("strbuf-push-str!"))) {
    return xae_b_strbuf_push_str(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("strbuf-push-slice!"))) {
    return xae_b_strbuf_push_slice(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("strbuf-push-backref!"))) {
    return xae_b_strbuf_push_backref(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("strbuf-push-i64!"))) {
    return xae_b_strbuf_push_i64(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("strbuf-to-str"))) {
    return xae_b_strbuf_to_str(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("strbuf-clear!"))) {
    return xae_b_strbuf_clear(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-i64-at"))) {
    return xae_b_bytes_i64_at(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("slice"))) {
    return xae_b_slice(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("slicep"))) {
    return xae_b_slicep(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("slice-len"))) {
    return xae_b_slice_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("slice-ref"))) {
    return xae_b_slice_ref(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("slice-to-string"))) {
    return xae_b_slice_to_string(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("slice-to-symbol"))) {
    return xae_b_slice_to_symbol(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("slice-eq"))) {
    return xae_b_slice_eq(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("map-from-pairs"))) {
    return xae_b_map_from_pairs(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("map-merge"))) {
    return xae_b_map_merge(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-vec-from-list"))) {
    return xae_b_f64_vec_from_list(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-vec-len"))) {
    return xae_b_f64_vec_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-vec-ref"))) {
    return xae_b_f64_vec_ref(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-vec-set"))) {
    return xae_b_f64_vec_set(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-vec-dot"))) {
    return xae_b_f64_vec_dot(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-vec-add"))) {
    return xae_b_f64_vec_add(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-vec-mul"))) {
    return xae_b_f64_vec_mul(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-vec-scale"))) {
    return xae_b_f64_vec_scale(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-vec-sum"))) {
    return xae_b_f64_vec_sum(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-vecp"))) {
    return xae_b_f64_vecp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f64-vec-axpy"))) {
    return xae_b_f64_vec_axpy(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i64-vec-make"))) {
    return xae_b_i64_vec_make(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i64-vec-from-list"))) {
    return xae_b_i64_vec_from_list(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i64-vec-len"))) {
    return xae_b_i64_vec_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i64-vec-ref"))) {
    return xae_b_i64_vec_ref(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i64-vec-set"))) {
    return xae_b_i64_vec_set(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i64-vec-sum"))) {
    return xae_b_i64_vec_sum(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i64-vecp"))) {
    return xae_b_i64_vecp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32-vec-make"))) {
    return xae_b_f32_vec_make(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32-vec-from-list"))) {
    return xae_b_f32_vec_from_list(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32-vecp"))) {
    return xae_b_f32_vecp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32-vec-len"))) {
    return xae_b_f32_vec_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32-vec-ref"))) {
    return xae_b_f32_vec_ref(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32-vec-set"))) {
    return xae_b_f32_vec_set(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32-vec-dot"))) {
    return xae_b_f32_vec_dot(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32-vec-add"))) {
    return xae_b_f32_vec_add(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32-vec-scale"))) {
    return xae_b_f32_vec_scale(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("f32-vec-sum"))) {
    return xae_b_f32_vec_sum(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i32-vec-make"))) {
    return xae_b_i32_vec_make(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i32-vec-from-list"))) {
    return xae_b_i32_vec_from_list(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i32-vecp"))) {
    return xae_b_i32_vecp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i32-vec-len"))) {
    return xae_b_i32_vec_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i32-vec-ref"))) {
    return xae_b_i32_vec_ref(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i32-vec-set"))) {
    return xae_b_i32_vec_set(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i32-vec-add"))) {
    return xae_b_i32_vec_add(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i32-vec-dot"))) {
    return xae_b_i32_vec_dot(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("i32-vec-sum"))) {
    return xae_b_i32_vec_sum(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("u8-vec-make"))) {
    return xae_b_u8_vec_make(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("u8-vec-from-list"))) {
    return xae_b_u8_vec_from_list(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("u8-vecp"))) {
    return xae_b_u8_vecp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("u8-vec-len"))) {
    return xae_b_u8_vec_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("u8-vec-ref"))) {
    return xae_b_u8_vec_ref(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("u8-vec-set"))) {
    return xae_b_u8_vec_set(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("u8-vec-copy-str"))) {
    return xae_b_u8_vec_copy_str(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("u8-vec-copy-str-2d"))) {
    return xae_b_u8_vec_copy_str_2d(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("u8-vec-blit-2d"))) {
    return xae_b_u8_vec_blit_2d(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("u8-vec-find"))) {
    return xae_b_u8_vec_find(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("u8-vec-sum"))) {
    return xae_b_u8_vec_sum(arg_vals, genv);
  } else {
    return xae_dispatch_pure_tail(bname, arg_vals, genv);
  }
}

/// First-stage pure builtin case dispatcher covering pairs, arithmetic, strings, vecs, maps, bytes, and formatting.
[[nodiscard]] AlVal xae_dispatch_pure_1(auto bname, auto arg_vals, auto genv) {
  const auto xar_case_k = bname;
  if (al_equal(xar_case_k, al_sym("cons"))) {
    return xae_b_cons(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("car"))) {
    return xae_b_car(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("cdr"))) {
    return xae_b_cdr(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("cadr"))) {
    return xae_b_cadr(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("cddr"))) {
    return xae_b_cddr(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("caar"))) {
    return xae_b_caar(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("cdar"))) {
    return xae_b_cdar(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("list"))) {
    return xae_b_list(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("null"))) {
    return xae_b_null(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("not"))) {
    return xae_b_not(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("pairp"))) {
    return xae_b_pairp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("symbolp"))) {
    return xae_b_symbolp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("stringp"))) {
    return xae_b_stringp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("numberp")) || al_equal(xar_case_k, al_sym("integerp"))) {
    return xae_b_numberp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("fixnump"))) {
    return xae_b_fixnump(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("functionp"))) {
    return xae_b_functionp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("eq"))) {
    return xae_b_eq(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("equal"))) {
    return xae_b_equal(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("append"))) {
    return xae_b_append(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("reverse"))) {
    return xae_b_reverse(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("length"))) {
    return xae_b_length(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("nth"))) {
    return xae_b_nth(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("elt"))) {
    return xae_b_elt(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("assoc"))) {
    return xae_b_assoc(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("member"))) {
    return xae_b_member(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("+"))) {
    return xae_b_add(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return xae_b_sub(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("*"))) {
    return xae_b_mul(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("/"))) {
    return xae_b_div(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("mod"))) {
    return xae_b_mod(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("<"))) {
    return xae_b_lt(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return xae_b_gt(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return xae_b_le(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return xae_b_ge(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return xae_b_num_eq(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("string-length"))) {
    return xae_b_string_length(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("string-ref"))) {
    return xae_b_string_ref(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("substring"))) {
    return xae_b_substring(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("string-append"))) {
    return xae_b_string_append(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("string-downcase"))) {
    return xae_b_string_downcase(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("sha256"))) {
    return xae_b_sha256(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("hmac-sha256"))) {
    return xae_b_hmac_sha256(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-sha256-slice"))) {
    return xae_b_bytes_sha256_slice(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("char-code"))) {
    return xae_b_char_code(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("string-to-symbol"))) {
    return xae_b_string_to_symbol(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("symbol-to-string"))) {
    return xae_b_symbol_to_string(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("string-to-number"))) {
    return xae_b_string_to_number(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("number-to-string"))) {
    return xae_b_number_to_string(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("format-sexp"))) {
    return xae_b_format_sexp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("format-program"))) {
    return xae_b_format_program(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("parse-lisp"))) {
    return xae_b_parse_lisp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("error"))) {
    return xae_b_error(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("vec"))) {
    return xae_b_vec(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("vec-ref"))) {
    return xae_b_vec_ref(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("vec-set"))) {
    return xae_b_vec_set(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("vec-len"))) {
    return xae_b_vec_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("vecp"))) {
    return xae_b_vecp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("plain-vec-p"))) {
    return xae_plain_vec_p(al_head(arg_vals));
  } else if (al_equal(xar_case_k, al_sym("raw-f64-struct-p"))) {
    const auto v = al_head(arg_vals);
    const auto nf = al_head(al_tail(arg_vals));
    const auto tag = al_nth(int64_t{2}, arg_vals);
    return al_and(
      xae_raw_struct_p(v),
      [&]() -> AlVal {
        return al_and(
          al_eq(xae_raw_struct_rkind(v), al_sym("raw-f64")),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto iv = xae_raw_struct_inner(v);
              return ((al_len(iv) == al_fx_add(nf, int64_t{1})) && al_eq(al_at_c<0>(iv), tag));
            }();
          }
        );
      }
    );
  } else if (al_equal(xar_case_k, al_sym("raw-i64-struct-p"))) {
    const auto v = al_head(arg_vals);
    const auto nf = al_head(al_tail(arg_vals));
    const auto tag = al_nth(int64_t{2}, arg_vals);
    return al_and(
      xae_raw_struct_p(v),
      [&]() -> AlVal {
        return al_and(
          al_eq(xae_raw_struct_rkind(v), al_sym("raw-i64")),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto iv = xae_raw_struct_inner(v);
              return ((al_len(iv) == al_fx_add(nf, int64_t{1})) && al_eq(al_at_c<0>(iv), tag));
            }();
          }
        );
      }
    );
  } else if (al_equal(xar_case_k, al_sym("make-map"))) {
    return xae_b_make_map(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("map-get"))) {
    return xae_b_map_get(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("map-put"))) {
    return xae_b_map_put(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("map-del"))) {
    return xae_b_map_del(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("map-has"))) {
    return xae_b_map_has(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("map-len"))) {
    return xae_b_map_len(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("map-keys"))) {
    return xae_b_map_keys(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("mapp"))) {
    return xae_b_mapp(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-byte"))) {
    return xae_b_bytes_byte(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-u32"))) {
    return xae_b_bytes_u32(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-u64"))) {
    return xae_b_bytes_u64(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-concat"))) {
    return xae_b_bytes_concat(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-patch-u32"))) {
    return xae_b_bytes_patch_u32(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-u32-at"))) {
    return xae_b_bytes_u32_at(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-u64-at"))) {
    return xae_b_bytes_u64_at(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("char-code-at"))) {
    return xae_b_char_code_at(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("string-eq-at"))) {
    return xae_b_string_eq_at(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("string-find"))) {
    return xae_b_string_find(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("string-join"))) {
    return xae_b_string_join(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("pidp"))) {
    return xae_b_pidp(arg_vals, genv);
  } else {
    return xae_dispatch_pure_2(bname, arg_vals, genv);
  }
}

/// Unwraps a host-guarded leaf builtin result #(ok #(xae-ok-sentinel v ng)) or unwinds evaluator/host errors cleanly.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_unwrap_guard_mv(auto tr) {
  if (al_is_vec(tr) && al_eq(al_at_c<0>(tr), al_sym("ok"))) {
    const auto res = al_at_c<1>(tr);
    if (al_is_vec(res) && (al_len(res) == int64_t{3}) && al_eq(al_at_c<0>(res), xae_ok_sentinel)) {
      return std::make_tuple(al_at_c<1>(res), al_at_c<2>(res));
    } else {
      al_return_val(res);
    }
  } else {
    return xae_raise_nonl(al_at_c<1>(tr));
  }
}

/// Dispatches leaf effectful and host-throwing builtins returning (values result new-genv) for guarded execution.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_dispatch_leaf(auto bname, auto arg_vals, auto genv) {
  const auto xar_case_k = bname;
  if (al_equal(xar_case_k, al_sym("read-file"))) {
    return std::make_tuple(xae_b_read_file(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("mmap-file"))) {
    return std::make_tuple(xae_b_read_file(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("write-file"))) {
    return std::make_tuple(xae_b_write_file(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("write-stdout"))) {
    return std::make_tuple(xae_b_write_stdout(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("append-file"))) {
    return std::make_tuple(xae_b_append_file(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("read-line"))) {
    return std::make_tuple(xae_b_read_line(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("bytes-write-file"))) {
    return std::make_tuple(xae_b_bytes_write_file(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("spawn"))) {
    return std::make_tuple(xae_b_spawn(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("make-pid"))) {
    return std::make_tuple(xae_b_make_pid(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("send"))) {
    return std::make_tuple(xae_b_send(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("recv"))) {
    return xae_b_recv(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("recv-timeout"))) {
    return xae_b_recv_timeout(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("monitor"))) {
    return std::make_tuple(xae_b_monitor(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("node-listen"))) {
    return xae_b_node_listen(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("node-connect"))) {
    return xae_b_node_connect(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("sys-stat"))) {
    return std::make_tuple(xae_b_sys_stat(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("sys-lstat"))) {
    return std::make_tuple(xae_b_sys_lstat(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("sys-readlink"))) {
    return std::make_tuple(xae_b_sys_readlink(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("sys-getcwd"))) {
    return std::make_tuple(xae_b_sys_getcwd(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("sys-mkdir"))) {
    return std::make_tuple(xae_b_sys_mkdir(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("sys-rename"))) {
    return std::make_tuple(xae_b_sys_rename(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("sys-unlink"))) {
    return std::make_tuple(xae_b_sys_unlink(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("sys-readdir"))) {
    return std::make_tuple(xae_b_sys_readdir(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("sys-exec"))) {
    return std::make_tuple(xae_b_sys_exec(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("proc-spawn"))) {
    return std::make_tuple(xae_b_proc_spawn(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("proc-write"))) {
    return std::make_tuple(xae_b_proc_write(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("proc-read-line"))) {
    return std::make_tuple(xae_b_proc_read_line(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("proc-wait"))) {
    return std::make_tuple(xae_b_proc_wait(arg_vals, genv), genv);
  } else {
    return std::make_tuple(xae_dispatch_pure_1(bname, arg_vals, genv), genv);
  }
}

/// Preserve native builder errors, translating the host representation of interpreter-only wrapper values.
// local
// effects: !try
[[nodiscard]] AlVal xae_dispatch_strbuf(AlSym bname, std::vector<AlVal> args, AlVal genv) {
  const auto r = al_try([=]() -> AlVal {
    return al_catch_return([&]() -> AlVal {
        return std::vector<AlVal>{xae_ok_sentinel, xae_dispatch_pure_1(bname, args, genv), genv};
      });
  });
  const auto prefix = "strbuf: expected builder, got ";
  if (al_eq(al_at_c<0>(r), al_sym("err")) && al_truthy(xae_str_pfx_p(al_at_c<1>(r), prefix))) {
    return xae_raise_nonl(al_cat(prefix, xae_type_name(al_head(args)), "\n"));
  } else {
    return xae_unwrap_guard_mv(r);
  }
}

/// Top-level builtin dispatcher guarding leaf effectful and host-throwing builtins with xa-try while keeping recursion
/// unclamped. An effectful builtin first checks the running function's capability context (`xae-caps-check`).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_dispatch_builtin(auto bname, auto arg_vals, auto genv) {
  (void)(xae_caps_check(bname, arg_vals, genv));
  return xae_dispatch_builtin_go(bname, arg_vals, genv);
}

/// Builtin dispatch proper, after the capability check.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_dispatch_builtin_go(auto bname, auto arg_vals, auto genv) {
  const auto xar_case_k = bname;
  if (al_equal(xar_case_k, al_sym("funcall"))) {
    return xae_b_funcall(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("apply"))) {
    return xae_b_apply(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("cli-args"))) {
    return std::make_tuple(xae_b_cli_args(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("print"))) {
    return std::make_tuple(xae_b_print(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("print-err"))) {
    return std::make_tuple(xae_b_print_err(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("self"))) {
    return std::make_tuple(xae_b_self(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("sys-argv"))) {
    return std::make_tuple(xae_b_sys_argv(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("sys-time-ns"))) {
    return std::make_tuple(xae_b_sys_time_ns(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("sys-wall-seconds"))) {
    return std::make_tuple(xae_b_sys_wall_seconds(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("xa-jit-call"))) {
    return std::make_tuple(xae_b_xa_jit_call(arg_vals, genv), al_if(al_eq(al_at_c<17>(genv), al_sym("plain-maps")), [&]() { return al_put(genv, int64_t{17}, nullptr); }, [&]() { return genv; }));
  } else if (al_equal(xar_case_k, al_sym("pmap"))) {
    return xae_b_pmap(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("xa-try"))) {
    const auto [v, ng] = xae_b_xa_try(arg_vals, genv);
    return std::make_tuple(v, xae_genv_with_caps(ng, xae_genv_caps(genv)));
  } else if (al_equal(xar_case_k, al_sym("pmap-vec"))) {
    return xae_b_pmap_vec(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("pfold"))) {
    return xae_b_pfold(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("map-fold"))) {
    return xae_b_map_fold(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("force"))) {
    return xae_b_force(arg_vals, genv);
  } else if (al_equal(xar_case_k, al_sym("strbuf-new")) || al_equal(xar_case_k, al_sym("strbuf-len")) || al_equal(xar_case_k, al_sym("strbuf-push-byte!")) || al_equal(xar_case_k, al_sym("strbuf-push-str!")) || al_equal(xar_case_k, al_sym("strbuf-push-slice!")) || al_equal(xar_case_k, al_sym("strbuf-push-i64!")) || al_equal(xar_case_k, al_sym("strbuf-push-backref!")) || al_equal(xar_case_k, al_sym("strbuf-to-str")) || al_equal(xar_case_k, al_sym("strbuf-clear!")) || al_equal(xar_case_k, al_sym("strbuf-push-u16!")) || al_equal(xar_case_k, al_sym("strbuf-push-u32!")) || al_equal(xar_case_k, al_sym("strbuf-push-u56!")) || al_equal(xar_case_k, al_sym("strbuf-push-u64!")) || al_equal(xar_case_k, al_sym("strbuf-push-f64!")) || al_equal(xar_case_k, al_sym("strbuf-push-f32!"))) {
    return xae_dispatch_strbuf(
      al_narrow<AlSym>(bname),
      al_narrow<std::vector<AlVal>>(arg_vals),
      genv
    );
  } else if (al_equal(xar_case_k, al_sym("read-file")) || al_equal(xar_case_k, al_sym("mmap-file")) || al_equal(xar_case_k, al_sym("write-file")) || al_equal(xar_case_k, al_sym("write-stdout")) || al_equal(xar_case_k, al_sym("append-file")) || al_equal(xar_case_k, al_sym("read-line")) || al_equal(xar_case_k, al_sym("bytes-write-file")) || al_equal(xar_case_k, al_sym("spawn")) || al_equal(xar_case_k, al_sym("make-pid")) || al_equal(xar_case_k, al_sym("send")) || al_equal(xar_case_k, al_sym("recv")) || al_equal(xar_case_k, al_sym("recv-timeout")) || al_equal(xar_case_k, al_sym("monitor")) || al_equal(xar_case_k, al_sym("node-listen")) || al_equal(xar_case_k, al_sym("node-connect")) || al_equal(xar_case_k, al_sym("sys-stat")) || al_equal(xar_case_k, al_sym("sys-lstat")) || al_equal(xar_case_k, al_sym("sys-readlink")) || al_equal(xar_case_k, al_sym("sys-getcwd")) || al_equal(xar_case_k, al_sym("sys-mkdir")) || al_equal(xar_case_k, al_sym("sys-rename")) || al_equal(xar_case_k, al_sym("sys-unlink")) || al_equal(xar_case_k, al_sym("sys-readdir")) || al_equal(xar_case_k, al_sym("sys-exec")) || al_equal(xar_case_k, al_sym("proc-spawn")) || al_equal(xar_case_k, al_sym("proc-write")) || al_equal(xar_case_k, al_sym("proc-read-line")) || al_equal(xar_case_k, al_sym("proc-wait")) || al_equal(xar_case_k, al_sym("f64")) || al_equal(xar_case_k, al_sym("f64->int")) || al_equal(xar_case_k, al_sym("int")) || al_equal(xar_case_k, al_sym("string-to-number")) || al_equal(xar_case_k, al_sym("f64->str")) || al_equal(xar_case_k, al_sym("f64sqrt")) || al_equal(xar_case_k, al_sym("f64-floor")) || al_equal(xar_case_k, al_sym("f64-ceil")) || al_equal(xar_case_k, al_sym("f64-trunc")) || al_equal(xar_case_k, al_sym("f64-fma")) || al_equal(xar_case_k, al_sym("f32-fma")) || al_equal(xar_case_k, al_sym("f16-bits->f32")) || al_equal(xar_case_k, al_sym("f32->f16-bits")) || al_equal(xar_case_k, al_sym("f64-vec-from-list")) || al_equal(xar_case_k, al_sym("f64-vec-dot")) || al_equal(xar_case_k, al_sym("f64-vec-add")) || al_equal(xar_case_k, al_sym("f64-vec-mul")) || al_equal(xar_case_k, al_sym("f64-vec-scale")) || al_equal(xar_case_k, al_sym("f64-vec-axpy")) || al_equal(xar_case_k, al_sym("i64-vec-make")) || al_equal(xar_case_k, al_sym("i64-vec-from-list")) || al_equal(xar_case_k, al_sym("i64-vec-sum")) || al_equal(xar_case_k, al_sym("f32-vec-make")) || al_equal(xar_case_k, al_sym("f32-vec-from-list")) || al_equal(xar_case_k, al_sym("f32-vec-dot")) || al_equal(xar_case_k, al_sym("f32-vec-add")) || al_equal(xar_case_k, al_sym("f32-vec-scale")) || al_equal(xar_case_k, al_sym("i32-vec-make")) || al_equal(xar_case_k, al_sym("i32-vec-from-list")) || al_equal(xar_case_k, al_sym("i32-vec-sum")) || al_equal(xar_case_k, al_sym("u8-vec-make")) || al_equal(xar_case_k, al_sym("u8-vec-from-list")) || al_equal(xar_case_k, al_sym("u8-vec-sum")) || al_equal(xar_case_k, al_sym("bytes-byte")) || al_equal(xar_case_k, al_sym("bytes-u32")) || al_equal(xar_case_k, al_sym("bytes-u64")) || al_equal(xar_case_k, al_sym("bytes-concat")) || al_equal(xar_case_k, al_sym("bytes-patch-u32")) || al_equal(xar_case_k, al_sym("bytes-u32-at")) || al_equal(xar_case_k, al_sym("bytes-u64-at")) || al_equal(xar_case_k, al_sym("bytes-i64-at")) || al_equal(xar_case_k, al_sym("bytes-xxh32")) || al_equal(xar_case_k, al_sym("bytes-xxh64")) || al_equal(xar_case_k, al_sym("bytes-xxh64-low")) || al_equal(xar_case_k, al_sym("f64-vec-make")) || al_equal(xar_case_k, al_sym("vec-make")) || al_equal(xar_case_k, al_sym("f64->bits")) || al_equal(xar_case_k, al_sym("bits->f64")) || al_equal(xar_case_k, al_sym("i64-popcnt")) || al_equal(xar_case_k, al_sym("i64-ctz")) || al_equal(xar_case_k, al_sym("i64-clz")) || al_equal(xar_case_k, al_sym("crc32-ieee-str")) || al_equal(xar_case_k, al_sym("crc32-ieee-u8-vec")) || al_equal(xar_case_k, al_sym("adler32-update")) || al_equal(xar_case_k, al_sym("adler32-combine")) || al_equal(xar_case_k, al_sym("u8-vec-u16-at")) || al_equal(xar_case_k, al_sym("u8-vec-u32-at")) || al_equal(xar_case_k, al_sym("u8-vec-u56-at")) || al_equal(xar_case_k, al_sym("u8-vec-set-u16")) || al_equal(xar_case_k, al_sym("u8-vec-set-u32")) || al_equal(xar_case_k, al_sym("u8-vec-set-u56")) || al_equal(xar_case_k, al_sym("u8-vec-copy")) || al_equal(xar_case_k, al_sym("u8-vec-fill")) || al_equal(xar_case_k, al_sym("u8-vec-eq-range")) || al_equal(xar_case_k, al_sym("u64")) || al_equal(xar_case_k, al_sym("u64->i64")) || al_equal(xar_case_k, al_sym("u64-not")) || al_equal(xar_case_k, al_sym("u64-bswap")) || al_equal(xar_case_k, al_sym("u64+")) || al_equal(xar_case_k, al_sym("u64-")) || al_equal(xar_case_k, al_sym("u64*")) || al_equal(xar_case_k, al_sym("u64-mulhi")) || al_equal(xar_case_k, al_sym("u64-div")) || al_equal(xar_case_k, al_sym("u64-rem")) || al_equal(xar_case_k, al_sym("u64-add-carry")) || al_equal(xar_case_k, al_sym("u64-sub-borrow")) || al_equal(xar_case_k, al_sym("u64-and")) || al_equal(xar_case_k, al_sym("u64-or")) || al_equal(xar_case_k, al_sym("u64-xor")) || al_equal(xar_case_k, al_sym("u64-shl")) || al_equal(xar_case_k, al_sym("u64-shr")) || al_equal(xar_case_k, al_sym("u64-sar")) || al_equal(xar_case_k, al_sym("u64-rotl")) || al_equal(xar_case_k, al_sym("u64-rotr")) || al_equal(xar_case_k, al_sym("u64=")) || al_equal(xar_case_k, al_sym("u64<")) || al_equal(xar_case_k, al_sym("u64<=")) || al_equal(xar_case_k, al_sym("u64>")) || al_equal(xar_case_k, al_sym("u64>=")) || al_equal(xar_case_k, al_sym("sha256")) || al_equal(xar_case_k, al_sym("hmac-sha256")) || al_equal(xar_case_k, al_sym("bytes-sha256-slice"))) {
    if (xae_genv_try_depth(genv) > int64_t{0}) {
      return xae_dispatch_leaf(bname, arg_vals, genv);
    } else {
      return xae_unwrap_guard_mv(
        al_try([=]() -> AlVal {
          return al_catch_return([&]() -> AlVal {
              const auto [v, ng] = xae_dispatch_leaf(bname, arg_vals, genv);
              return std::vector<AlVal>{xae_ok_sentinel, v, ng};
            });
        })
      );
    }
  } else {
    return std::make_tuple(xae_dispatch_pure_1(bname, arg_vals, genv), genv);
  }
}

/// Registers a list of builtin symbol names as descriptor closures in the global binding map.
[[nodiscard]] XaeSymMap xae_reg_builtins(XaeSymMap m, XaeSymList specs) {
  if (al_is_null(specs)) {
    return m;
  } else {
    const auto sym = al_head(specs);
    return xae_reg_builtins(al_put(m, sym, xae_make_builtin(sym)), al_tail(specs));
  }
}

/// Constructs a fresh full evaluator genv populated with all 115+ builtins and child-actor flag.
/// Populates a symbol-to-integer dispatch table from a static alternating `#(sym code ...)` vector.
// local
[[nodiscard]] std::unordered_map<AlSym, int64_t> xae_put_sym_codes(std::vector<AlVal> v, int64_t i, int64_t n, std::unordered_map<AlSym, int64_t> m) {
  if (i >= n) {
    return m;
  } else {
    return xae_put_sym_codes(
      v,
      al_fx_add(i, int64_t{2}),
      n,
      al_put(m, al_at(v, i), al_at(v, al_fx_add(i, int64_t{1})))
    );
  }
}

/// Builds the O(1) symbol-to-opcode map stored in `genv` slot 19 for `xae-eval-special-d`.
// local
[[nodiscard]] std::unordered_map<AlSym, int64_t> xae_make_special_map() {
  const auto v = al_cons(al_sym("byte"), al_cons(int64_t{1}, al_cons(al_sym("mod"), al_cons(int64_t{2}, al_cons(al_sym("*"), al_cons(int64_t{3}, al_cons(al_sym("<"), al_cons(int64_t{4}, al_cons(al_sym(">"), al_cons(int64_t{5}, al_cons(al_sym("<="), al_cons(int64_t{6}, al_cons(al_sym(">="), al_cons(int64_t{7}, al_cons(al_sym("cadr"), al_cons(int64_t{8}, al_cons(al_sym("cddr"), al_cons(int64_t{9}, al_cons(al_sym("nth"), al_cons(int64_t{10}, al_cons(al_sym("numberp"), al_cons(int64_t{11}, al_cons(al_sym("symbolp"), al_cons(int64_t{12}, al_cons(al_sym("pairp"), al_cons(int64_t{13}, al_cons(al_sym("stringp"), al_cons(int64_t{14}, al_cons(al_sym("equal"), al_cons(int64_t{15}, al_cons(al_sym("map-get"), al_cons(int64_t{16}, al_cons(al_sym("get"), al_cons(int64_t{16}, al_cons(al_sym("map-put"), al_cons(int64_t{17}, al_cons(al_sym("fx*"), al_cons(int64_t{18}, al_cons(al_sym("list"), al_cons(int64_t{19}, al_cons(al_sym("null"), al_cons(int64_t{20}, al_cons(al_sym("not"), al_cons(int64_t{20}, al_cons(al_sym("eq"), al_cons(int64_t{21}, al_cons(al_sym("funcall"), al_cons(int64_t{22}, al_cons(al_sym("apply"), al_cons(int64_t{23}, al_cons(al_sym("f64+"), al_cons(int64_t{24}, al_cons(al_sym("f64-"), al_cons(int64_t{25}, al_cons(al_sym("fx>"), al_cons(int64_t{26}, al_cons(al_sym("fx<="), al_cons(int64_t{27}, al_cons(al_sym("fx>="), al_cons(int64_t{28}, al_cons(al_sym("quote"), al_cons(int64_t{29}, al_cons(al_sym("ffi-callback"), al_cons(int64_t{30}, al_cons(al_sym("par-let"), al_cons(int64_t{31}, al_cons(al_sym("values"), al_cons(int64_t{32}, al_cons(al_sym("mv-let"), al_cons(int64_t{33}, al_cons(al_sym("bind"), al_cons(int64_t{33}, al_cons(al_sym("progn"), al_cons(int64_t{34}, al_cons(al_sym("with-arena"), al_cons(int64_t{35}, al_cons(al_sym("and"), al_cons(int64_t{36}, al_cons(al_sym("or"), al_cons(int64_t{37}, al_cons(al_sym("cond"), al_cons(int64_t{38}, al_cons(al_sym("case"), al_cons(int64_t{39}, al_cons(al_sym("lambda"), al_cons(int64_t{40}, al_cons(al_sym("let*"), al_cons(int64_t{41}, al_cons(al_sym("future"), al_cons(int64_t{42}, al_cons(al_sym("quasiquote"), al_cons(int64_t{43}, al_cons(al_sym("unquote"), al_cons(int64_t{44}, al_cons(al_sym("unquote-splicing"), al_cons(int64_t{45}, al_cons(al_sym("->>"), al_cons(int64_t{46}, al_cons(al_sym("defvar"), al_cons(int64_t{47}, al_cons(al_sym("setq"), al_cons(int64_t{47}, al_cons(al_sym("while"), al_cons(int64_t{47}, al_cons(al_sym("catch-return"), al_cons(int64_t{48}, al_cons(al_sym("return-val"), al_cons(int64_t{49}, al_cons(al_sym("export"), al_cons(int64_t{50}, al_cons(al_sym("defun"), al_cons(int64_t{51}, al_cons(al_sym("defun-local"), al_cons(int64_t{51}, al_cons(al_sym("def"), al_cons(int64_t{51}, al_cons(al_sym("def-"), al_cons(int64_t{51}, al_cons(al_sym("extern-c"), al_cons(int64_t{51}, al_cons(al_sym("export-c"), al_cons(int64_t{51}, al_cons(al_sym("defstruct"), al_cons(int64_t{51}, al_cons(al_sym("struct"), al_cons(int64_t{51}, al_cons(al_sym("data"), al_cons(int64_t{51}, al_cons(al_sym("trait"), al_cons(int64_t{51}, al_cons(al_sym("impl"), al_cons(int64_t{51}, al_cons(al_sym("pack-dyn"), al_cons(int64_t{52}, al_cons(al_sym("__xae_b_tcon_chk"), al_cons(int64_t{53}, al_cons(al_sym("__xae_b_ref_all"), al_cons(int64_t{54}, al_cons(al_sym("__xae_b_nt_ok_p"), al_cons(int64_t{55}, al_cons(al_sym("newtype"), al_cons(int64_t{56}, al_cons(al_sym("match"), al_cons(int64_t{57}, al_cons(al_sym("recv-match"), al_cons(int64_t{58}, al_cons(al_sym("if-some"), al_cons(int64_t{59}, al_cons(al_sym("when-some"), al_cons(int64_t{59}, al_cons(al_sym("if-match"), al_cons(int64_t{60}, al_cons(al_sym("when-match"), al_cons(int64_t{60}, al_cons(al_sym("module"), al_cons(int64_t{61}, al_cons(al_sym("import"), al_cons(int64_t{62}, sexp(
    int64_t{63},
    al_sym("__xae_b_vec"),
    int64_t{64},
    al_sym("__xae_b_vecp"),
    int64_t{64},
    al_sym("__xae_b_vec-len"),
    int64_t{64},
    al_sym("__xae_b_vec-ref"),
    int64_t{64},
    al_sym("__xae_b_vec-set"),
    int64_t{64},
    al_sym("__xae_b_plain-vec-p"),
    int64_t{64},
    al_sym("__xae_b_raw-f64-struct-p"),
    int64_t{64},
    al_sym("__xae_b_raw-i64-struct-p"),
    int64_t{64},
    al_sym("__xae_b_eq"),
    int64_t{64},
    al_sym("__xae_b_fx="),
    int64_t{64},
    al_sym("__xae_b_fx>="),
    int64_t{64},
    al_sym("__xae_b_fx<"),
    int64_t{64},
    al_sym("__xae_b_fx-"),
    int64_t{64},
    al_sym("__xae_b_fx+"),
    int64_t{64},
    al_sym("__xae_b_>="),
    int64_t{64},
    al_sym("__xae_b_<"),
    int64_t{64},
    al_sym("__xae_b_numberp"),
    int64_t{64},
    al_sym("fxshl"),
    int64_t{65},
    al_sym("fxshr"),
    int64_t{65}
  )))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))));
  return xae_put_sym_codes(v, int64_t{0}, al_len(v), {});
}

/// Constructs a fresh evaluator environment with all builtins, capability mask, and slot-19 special-form opcode map.
[[nodiscard]] std::vector<AlVal> xae_make_env_ex(bool is_child) {
  const auto m0 = AlMap{};
  const auto m1 = xae_reg_builtins(
    m0,
    sexp(
      al_sym("cons"),
      al_sym("car"),
      al_sym("cdr"),
      al_sym("cadr"),
      al_sym("cddr"),
      al_sym("caar"),
      al_sym("cdar"),
      al_sym("list"),
      al_sym("null"),
      al_sym("not"),
      al_sym("pairp"),
      al_sym("symbolp"),
      al_sym("stringp"),
      al_sym("numberp"),
      al_sym("integerp"),
      al_sym("fixnump"),
      al_sym("functionp"),
      al_sym("eq"),
      al_sym("equal"),
      al_sym("append"),
      al_sym("reverse"),
      al_sym("length"),
      al_sym("nth"),
      al_sym("elt"),
      al_sym("assoc"),
      al_sym("member"),
      al_sym("+"),
      al_sym("-"),
      al_sym("*"),
      al_sym("/"),
      al_sym("mod"),
      al_sym("<"),
      al_sym(">"),
      al_sym("<="),
      al_sym(">="),
      al_sym("="),
      al_sym("string-length"),
      al_sym("string-ref"),
      al_sym("substring"),
      al_sym("string-append"),
      al_sym("string-downcase"),
      al_sym("sha256"),
      al_sym("hmac-sha256"),
      al_sym("bytes-sha256-slice"),
      al_sym("char-code"),
      al_sym("string-to-symbol"),
      al_sym("symbol-to-string"),
      al_sym("string-to-number"),
      al_sym("number-to-string"),
      al_sym("funcall"),
      al_sym("apply"),
      al_sym("read-file"),
      al_sym("mmap-file"),
      al_sym("write-file"),
      al_sym("write-stdout"),
      al_sym("append-file"),
      al_sym("read-line"),
      al_sym("cli-args"),
      al_sym("format-sexp"),
      al_sym("format-program"),
      al_sym("parse-lisp"),
      al_sym("print"),
      al_sym("print-err"),
      al_sym("error")
    )
  );
  const auto m2 = xae_reg_builtins(
    m1,
    sexp(
      al_sym("vec"),
      al_sym("vec-ref"),
      al_sym("vec-set"),
      al_sym("vec-len"),
      al_sym("vecp"),
      al_sym("make-map"),
      al_sym("map-get"),
      al_sym("map-put"),
      al_sym("map-del"),
      al_sym("map-has"),
      al_sym("map-len"),
      al_sym("map-keys"),
      al_sym("mapp"),
      al_sym("bytes-byte"),
      al_sym("bytes-u32"),
      al_sym("bytes-u64"),
      al_sym("bytes-concat"),
      al_sym("bytes-patch-u32"),
      al_sym("bytes-write-file"),
      al_sym("bytes-u32-at"),
      al_sym("bytes-u64-at"),
      al_sym("char-code-at"),
      al_sym("string-eq-at"),
      al_sym("string-find"),
      al_sym("string-join"),
      al_sym("fx+"),
      al_sym("fx-"),
      al_sym("fx*"),
      al_sym("fx/"),
      al_sym("fxmod"),
      al_sym("fx<"),
      al_sym("fx>"),
      al_sym("fx<="),
      al_sym("fx>="),
      al_sym("fx="),
      al_sym("fxand"),
      al_sym("fxor"),
      al_sym("fxxor"),
      al_sym("fxshl"),
      al_sym("fxshr"),
      al_sym("spawn"),
      al_sym("self"),
      al_sym("pidp"),
      al_sym("make-pid"),
      al_sym("send"),
      al_sym("recv"),
      al_sym("recv-timeout"),
      al_sym("monitor"),
      al_sym("node-listen"),
      al_sym("node-connect"),
      al_sym("xa-jit-call"),
      al_sym("sys-argv"),
      al_sym("sys-stat"),
      al_sym("sys-lstat"),
      al_sym("sys-readlink"),
      al_sym("sys-getcwd"),
      al_sym("sys-mkdir"),
      al_sym("sys-rename"),
      al_sym("sys-unlink"),
      al_sym("sys-time-ns"),
      al_sym("sys-wall-seconds"),
      al_sym("sys-readdir"),
      al_sym("sys-exec"),
      al_sym("proc-spawn"),
      al_sym("proc-write"),
      al_sym("proc-read-line"),
      al_sym("proc-wait"),
      al_sym("pmap"),
      al_sym("pmap-vec"),
      al_sym("pfold"),
      al_sym("force"),
      al_sym("futurep"),
      al_sym("bytes-skip-ws"),
      al_sym("bytes-scan-atom"),
      al_sym("bytes-find-byte"),
      al_sym("bytes-find-non-ascii"),
      al_sym("bytes-find-html-special"),
      al_sym("bytes-i64-at"),
      al_sym("bytes-find-byte-in"),
      al_sym("bytes-find-json-special"),
      al_sym("bytes-skip-json-ws"),
      al_sym("bytes-span-eq"),
      al_sym("strbuf-new"),
      al_sym("strbufp"),
      al_sym("strbuf-len"),
      al_sym("strbuf-push-byte!"),
      al_sym("strbuf-push-str!"),
      al_sym("strbuf-push-slice!"),
      al_sym("strbuf-push-i64!"),
      al_sym("strbuf-push-backref!"),
      al_sym("strbuf-to-str"),
      al_sym("strbuf-clear!"),
      al_sym("slice"),
      al_sym("slicep"),
      al_sym("slice-len"),
      al_sym("slice-ref"),
      al_sym("slice-to-string"),
      al_sym("slice-to-symbol"),
      al_sym("slice-eq"),
      al_sym("map-from-pairs"),
      al_sym("map-merge"),
      al_sym("map-fold"),
      al_sym("f64-vec-from-list"),
      al_sym("f64-vec-len"),
      al_sym("f64-vec-ref"),
      al_sym("f64-vec-set"),
      al_sym("f64-vec-dot"),
      al_sym("f64-vec-add"),
      al_sym("f64-vec-mul"),
      al_sym("f64-vec-scale"),
      al_sym("f64-vec-sum"),
      al_sym("f64-vecp"),
      al_sym("f64-vec-axpy"),
      al_sym("i64-vec-make"),
      al_sym("i64-vec-from-list"),
      al_sym("i64-vec-len"),
      al_sym("i64-vec-ref"),
      al_sym("i64-vec-set"),
      al_sym("i64-vec-sum"),
      al_sym("i64-vecp"),
      al_sym("f32-vec-make"),
      al_sym("f32-vec-from-list"),
      al_sym("f32-vecp"),
      al_sym("f32-vec-len"),
      al_sym("f32-vec-ref"),
      al_sym("f32-vec-set"),
      al_sym("f32-vec-dot"),
      al_sym("f32-vec-add"),
      al_sym("f32-vec-scale"),
      al_sym("f32-vec-sum"),
      al_sym("i32-vec-make"),
      al_sym("i32-vec-from-list"),
      al_sym("i32-vecp"),
      al_sym("i32-vec-len"),
      al_sym("i32-vec-ref"),
      al_sym("i32-vec-set"),
      al_sym("i32-vec-add"),
      al_sym("i32-vec-dot"),
      al_sym("i32-vec-sum"),
      al_sym("u8-vec-make"),
      al_sym("u8-vec-from-list"),
      al_sym("u8-vecp"),
      al_sym("u8-vec-len"),
      al_sym("u8-vec-ref"),
      al_sym("u8-vec-set"),
      al_sym("u8-vec-copy-str"),
      al_sym("u8-vec-copy-str-2d"),
      al_sym("u8-vec-blit-2d"),
      al_sym("u8-vec-find"),
      al_sym("u8-vec-sum"),
      al_sym("f64"),
      al_sym("f64->int"),
      al_sym("f64->str"),
      al_sym("f64p"),
      al_sym("f64+"),
      al_sym("f64-"),
      al_sym("f64*"),
      al_sym("f64/"),
      al_sym("f64sqrt"),
      al_sym("f64-floor"),
      al_sym("f64-ceil"),
      al_sym("f64-trunc"),
      al_sym("f64<"),
      al_sym("f64>"),
      al_sym("f64="),
      al_sym("f64-fma"),
      al_sym("f32-fma"),
      al_sym("f16-bits->f32"),
      al_sym("f32->f16-bits"),
      al_sym("pvec-empty"),
      al_sym("pvecp"),
      al_sym("pvec-len"),
      al_sym("pvec-ref"),
      al_sym("pvec-set"),
      al_sym("pvec-push"),
      al_sym("xa-pvec-ok-p"),
      al_sym("xa-pvec-len"),
      al_sym("xa-pvec-ref"),
      al_sym("xa-std-parse-lisp-try"),
      al_sym("map"),
      al_sym("len"),
      al_sym("at"),
      al_sym("put"),
      al_sym("str"),
      al_sym("sym"),
      al_sym("int"),
      al_sym("cat"),
      al_sym("sub"),
      al_sym("byte"),
      al_sym("xa-try"),
      al_sym("get"),
      al_sym("has"),
      al_sym("del"),
      al_sym("map-get-or"),
      al_sym("get-or"),
      al_sym("vec-get-or"),
      al_sym("pvec-get-or"),
      al_sym("list-head-or"),
      al_sym("try-parse-lisp"),
      al_sym("ffi-null-ptr"),
      al_sym("ffi-ptr-null?"),
      al_sym("ffi-ptr-add"),
      al_sym("ffi-read-bytes"),
      al_sym("ffi-write-bytes"),
      al_sym("ffi-find-json-special"),
      al_sym("ffi-skip-json-ws"),
      al_sym("ffi-read-str"),
      al_sym("ffi-read-cstr"),
      al_sym("ffi-read-i64"),
      al_sym("ffi-read-i64-fx"),
      al_sym("ffi-write-i64"),
      al_sym("ffi-read-i32"),
      al_sym("ffi-read-u32"),
      al_sym("ffi-write-i32"),
      al_sym("ffi-read-f64"),
      al_sym("ffi-write-f64"),
      al_sym("ffi-read-f32"),
      al_sym("ffi-write-f32"),
      al_sym("ffi-read-u32-be"),
      al_sym("ffi-write-u32-be"),
      al_sym("ffi-read-u64-be"),
      al_sym("ffi-write-u64-be"),
      al_sym("ffi-span-eq"),
      al_sym("ffi-memeq"),
      al_sym("ffi-copy-at"),
      al_sym("ffi-scan-copy-json-str"),
      al_sym("ffi-parse-i64-to"),
      al_sym("ffi-parse-f64-to"),
      al_sym("ffi-read-leb128-to"),
      al_sym("ffi-read-zigzag-to"),
      al_sym("ffi-read-zigzag-array"),
      al_sym("ffi-write-leb128"),
      al_sym("ffi-write-zigzag"),
      al_sym("ffi-write-zigzag-from"),
      al_sym("ffi-write-zigzag-array"),
      al_sym("ffi-write-i64-dec"),
      al_sym("ffi-read-u8"),
      al_sym("ffi-write-u8"),
      al_sym("ffi-memcpy"),
      al_sym("ffi-memset"),
      al_sym("ffi-read-f64-vec"),
      al_sym("ffi-read-f64-vec-into!"),
      al_sym("ffi-write-f64-vec"),
      al_sym("ffi-read-i64-vec"),
      al_sym("ffi-write-i64-vec"),
      al_sym("ffi-f64-dot-ptr"),
      al_sym("ffi-f64-dot-norm-ptr"),
      al_sym("ffi-alloc-buf"),
      al_sym("ffi-free-buf"),
      al_sym("ffi-state-get"),
      al_sym("ffi-state-set"),
      al_sym("ffi-secret-alloc"),
      al_sym("ffi-zeroize!"),
      al_sym("secret-slot-from-ffi"),
      al_sym("ffi-aes128-gcm-seal"),
      al_sym("ffi-aes128-gcm-open"),
      al_sym("ffi-aes256-gcm-seal"),
      al_sym("ffi-aes256-gcm-open"),
      al_sym("ffi-chacha20-poly1305-seal"),
      al_sym("ffi-chacha20-poly1305-open"),
      al_sym("ffi-sha256"),
      al_sym("ffi-hmac-sha256"),
      al_sym("sys-fd-read-ptr"),
      al_sym("sys-fd-read-exact-ptr"),
      al_sym("sys-fd-write-ptr"),
      al_sym("sys-fd-read-bytes"),
      al_sym("sys-fd-write-bytes")
    )
  );
  return std::vector<AlVal>{
    xae_t21_reg_builtins(xae_word_reg_builtins(m2)),
    int64_t{0},
    AlMap{},
    AlMap{},
    is_child,
    AlMap{},
    nullptr,
    al_cons(al_sym("env-id"), is_child),
    int64_t{0},
    nullptr,
    nullptr,
    al_cons(int64_t{0}, AlMap{}),
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr,
    xae_caps_all(),
    xae_make_special_map(),
  };
}

/// Removes a list of keys from a map (used to strip impure builtins from macro environments).
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] std::unordered_map<K, V> xae_del_syms(std::unordered_map<K, V> m, std::vector<K> syms) {
  if (al_list_empty(syms)) {
    return m;
  } else {
    return xae_del_syms(al_del(m, al_head(syms)), al_tail(syms));
  }
}

/// Constructs a sandboxed pure evaluator environment for macro expansion by stripping all IO/FS/net/actor/JIT builtins.
[[nodiscard]] std::vector<AlVal> xae_make_pure_env() {
  const auto env = xae_make_env_ex(false);
  const auto bm = xae_del_syms(
    xae_genv_bindings(env),
    sexp(
      al_sym("read-file"),
      al_sym("mmap-file"),
      al_sym("write-file"),
      al_sym("write-stdout"),
      al_sym("append-file"),
      al_sym("read-line"),
      al_sym("cli-args"),
      al_sym("print"),
      al_sym("print-err"),
      al_sym("bytes-write-file"),
      al_sym("spawn"),
      al_sym("self"),
      al_sym("make-pid"),
      al_sym("send"),
      al_sym("recv"),
      al_sym("recv-timeout"),
      al_sym("monitor"),
      al_sym("node-listen"),
      al_sym("node-connect"),
      al_sym("xa-jit-call"),
      al_sym("sys-argv"),
      al_sym("sys-stat"),
      al_sym("sys-lstat"),
      al_sym("sys-readlink"),
      al_sym("sys-getcwd"),
      al_sym("sys-mkdir"),
      al_sym("sys-rename"),
      al_sym("sys-unlink"),
      al_sym("sys-time-ns"),
      al_sym("sys-wall-seconds"),
      al_sym("sys-readdir"),
      al_sym("sys-exec"),
      al_sym("proc-spawn"),
      al_sym("proc-write"),
      al_sym("proc-read-line"),
      al_sym("proc-wait"),
      al_sym("xa-try"),
      al_sym("ffi-ptr-add"),
      al_sym("ffi-read-bytes"),
      al_sym("ffi-write-bytes"),
      al_sym("ffi-read-str"),
      al_sym("ffi-read-cstr"),
      al_sym("ffi-find-json-special"),
      al_sym("ffi-skip-json-ws"),
      al_sym("ffi-read-i64"),
      al_sym("ffi-read-i64-fx"),
      al_sym("ffi-write-i64"),
      al_sym("ffi-read-i32"),
      al_sym("ffi-read-u32"),
      al_sym("ffi-write-i32"),
      al_sym("ffi-read-f64"),
      al_sym("ffi-write-f64"),
      al_sym("ffi-read-f32"),
      al_sym("ffi-write-f32"),
      al_sym("ffi-read-u32-be"),
      al_sym("ffi-write-u32-be"),
      al_sym("ffi-read-u64-be"),
      al_sym("ffi-write-u64-be"),
      al_sym("ffi-span-eq"),
      al_sym("ffi-memeq"),
      al_sym("ffi-copy-at"),
      al_sym("ffi-scan-copy-json-str"),
      al_sym("ffi-parse-i64-to"),
      al_sym("ffi-parse-f64-to"),
      al_sym("ffi-read-leb128-to"),
      al_sym("ffi-read-zigzag-to"),
      al_sym("ffi-read-zigzag-array"),
      al_sym("ffi-write-leb128"),
      al_sym("ffi-write-zigzag"),
      al_sym("ffi-write-zigzag-from"),
      al_sym("ffi-write-zigzag-array"),
      al_sym("ffi-write-i64-dec"),
      al_sym("ffi-read-u8"),
      al_sym("ffi-write-u8"),
      al_sym("ffi-memcpy"),
      al_sym("ffi-memset"),
      al_sym("ffi-read-f64-vec"),
      al_sym("ffi-read-f64-vec-into!"),
      al_sym("ffi-write-f64-vec"),
      al_sym("ffi-read-i64-vec"),
      al_sym("ffi-write-i64-vec"),
      al_sym("ffi-f64-dot-ptr"),
      al_sym("ffi-f64-dot-norm-ptr"),
      al_sym("ffi-alloc-buf"),
      al_sym("ffi-free-buf"),
      al_sym("ffi-state-get"),
      al_sym("ffi-state-set"),
      al_sym("ffi-secret-alloc"),
      al_sym("ffi-zeroize!"),
      al_sym("secret-slot-from-ffi"),
      al_sym("ffi-aes128-gcm-seal"),
      al_sym("ffi-aes128-gcm-open"),
      al_sym("ffi-aes256-gcm-seal"),
      al_sym("ffi-aes256-gcm-open"),
      al_sym("ffi-chacha20-poly1305-seal"),
      al_sym("ffi-chacha20-poly1305-open"),
      al_sym("ffi-sha256"),
      al_sym("ffi-hmac-sha256"),
      al_sym("sys-fd-read-ptr"),
      al_sym("sys-fd-read-exact-ptr"),
      al_sym("sys-fd-write-ptr"),
      al_sym("sys-fd-read-bytes"),
      al_sym("sys-fd-write-bytes")
    )
  );
  return al_put(xae_genv_with_bindings(env, bm), int64_t{7}, al_cons(al_sym("pure-env"), nullptr));
}

/// Constructs a fresh top-level evaluator environment with default (non-contract-checking) settings.
[[nodiscard]] std::vector<AlVal> xae_make_env() {
  return xae_make_env_ex(false);
}

/// Contracts (requires/ensures/decreases/refinements) are only checked when
/// enabled (CLI --check-contracts), matching the compiled default.
[[nodiscard]] std::vector<AlVal> xae_make_env_ct() {
  return xae_genv_with_ctr(xae_make_env_ex(false), true);
}

/// Strips a single trailing newline from a caught host runtime error string for clean CLI reporting.
[[nodiscard]] std::string xae_strip_trailing_nl(std::string s) {
  const auto n = al_len(s);
  if ((n > int64_t{0}) && (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{10})) {
    return al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1}));
  } else {
    return s;
  }
}

/// Evaluates Alien source inside catch-return with host-guarded parsing and builtins, returning (values ok-p val-or-err new-genv).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_try_run_ex(std::string src, std::vector<AlVal> genv) {
  const auto res = al_catch_return([&]() -> AlVal {
    const auto ptr = al_try([=]() -> AlVal {
      return al_catch_return([&]() -> AlVal {
          return std::vector<AlVal>{xae_ok_sentinel, xae_parse_lisp(src)};
        });
    });
    const auto forms = [&]() -> AlVal {
      if (al_is_vec(ptr) && al_eq(al_at_c<0>(ptr), al_sym("ok"))) {
        const auto pr = al_at_c<1>(ptr);
        if (al_is_vec(pr) && (al_len(pr) == int64_t{2}) && al_eq(al_at_c<0>(pr), xae_ok_sentinel)) {
          return al_at_c<1>(pr);
        } else {
          al_return_val(pr);
        }
      } else {
        return xae_raise_nonl(al_at_c<1>(ptr));
      }
    }();
    const auto [v, ng] = xae_eval_program(forms, genv);
    return std::vector<AlVal>{xae_ok_sentinel, v, ng};
  });
  if (al_is_vec(res) && (al_len(res) == int64_t{3}) && al_eq(al_at_c<0>(res), xae_ok_sentinel)) {
    return std::make_tuple(true, al_at_c<1>(res), al_at_c<2>(res));
  } else if (al_is_pair(res) && al_eq(al_head(res), xae_err_sentinel)) {
    return std::make_tuple(nullptr, xae_strip_trailing_nl(xae_err_text(al_tail(res))), genv);
  } else {
    return std::make_tuple(nullptr, "Uncaught return-val outside catch-return", genv);
  }
}

/// Returns (cons t value) on success, or (cons nil err-msg) on interpreter error.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] XaeTryRes xae_try_run(std::string src, std::vector<AlVal> genv) {
  const auto [ok, v, _ng] = xae_try_run_ex(src, genv);
  return al_cons(ok, v);
}

/// Invokes a named global function with pre-parsed args inside catch-return, returning (t . val) or (nil . err).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] XaeTryRes xae_try_call(std::vector<AlVal> genv, std::string fn_name, std::vector<AlVal> call_args) {
  const auto res = al_catch_return([&]() -> AlVal {
    const auto fn = xae_env_lookup(al_sym(fn_name), nullptr, genv);
    const auto [v, _ng] = xae_apply_tail(fn, call_args, genv);
    return al_cons(xae_ok_sentinel, xae_single(v));
  });
  if (al_is_pair(res) && al_eq(al_head(res), xae_ok_sentinel)) {
    return al_cons(true, al_tail(res));
  } else if (al_is_pair(res) && al_eq(al_head(res), xae_err_sentinel)) {
    return al_cons(nullptr, xae_strip_trailing_nl(xae_err_text(al_tail(res))));
  } else {
    return al_cons(nullptr, "Uncaught return-val outside catch-return");
  }
}

/// Parses the CLI --args string and validates it is a single proper list S-expression.
[[nodiscard]] XaeTryRes xae_try_parse_args(std::string args_str) {
  const auto res = al_catch_return([&]() -> AlVal {
    const auto forms = xae_parse_lisp(args_str);
    if (al_is_pair(forms) && al_is_null(al_tail(forms))) {
      const auto al = al_head(forms);
      (void)(xae_check_proper_list(al, "cli --args"));
      return al_cons(xae_ok_sentinel, al);
    } else {
      return xae_raise("--args must be a single proper list S-expression");
    }
  });
  if (al_is_pair(res) && al_eq(al_head(res), xae_ok_sentinel)) {
    return al_cons(true, al_tail(res));
  } else {
    return al_cons(nullptr, xae_err_text(al_tail(res)));
  }
}

