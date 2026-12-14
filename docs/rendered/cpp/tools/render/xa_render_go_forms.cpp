// [Alien pure view (cpp) | 70 fns, 0 structs | 0 effectful]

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
template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    return xs.empty() ? static_cast<E>(d) : xs.front();
  } else { (void)xs; return AlVal(d); }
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
template <typename T> inline bool al_is_str(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }
  else if constexpr (requires { x.is_str(); }) return x.is_str();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);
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
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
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

[[nodiscard]] AlVal xar_go_render_stmts(auto stmts, auto mode, auto lvl, auto env, auto stbl, auto multi_ret, auto acc);
[[nodiscard]] AlVal xar_go_fmt_tparams_decl(auto tvars, auto acc);
[[nodiscard]] std::string xar_go_trait_defaults(auto f, std::string tname, std::string tv, auto env, auto stbl, auto kw, auto tpset);
[[nodiscard]] AlVal xar_go_any_tparams_stbl(auto impl, auto stbl);
[[nodiscard]] AlVal xar_go_impl_tpset(auto cs, auto tvars, auto m);
[[nodiscard]] AlVal xar_go_impl_embeds(auto f, auto tf, auto ty, std::string tystr, auto gen, auto tpset, auto env, auto stbl, auto kw);
[[nodiscard]] AlVal xar_go_super_impl_recs(auto raws, std::string lab, auto env, auto stbl, auto acc);
[[nodiscard]] std::string xar_go_impl_recv_in(auto impl, auto env, auto stbl, auto kw);
[[nodiscard]] std::string xar_go_render_impl_bodies(auto ds, auto env, auto stbl, XarStrlist acc);
[[nodiscard]] AlVal xar_go_render_top_loop(auto forms, auto stbl, auto annotate, auto env, auto docmap, auto doc_pfx, auto idx, auto acc);
[[nodiscard]] std::string xar_go_fpx_prelude(AlMap used);

/// Emit a rendered Go expression as a `return` statement in return mode or a bare call / `_ =` statement in void mode.
[[nodiscard]] AlVal xar_go_emit_ret_str(auto s, auto mode, auto lvl, [[maybe_unused]] auto _multi_ret) {
  const auto pad = xar_go_indent(lvl);
  const auto s2 = xar_indent_cont(s, pad);
  if (al_equal(mode, "void")) {
    if (al_truthy(xar_go_call_stmt_p(s))) {
      return al_cat(pad, s2, "\n");
    } else {
      return al_cat(pad, "_ = ", s2, "\n");
    }
  } else {
    return al_cat(pad, "return ", s2, "\n");
  }
}

/// Emit a fallback return statement for empty return-mode blocks, or empty text in void mode.
[[nodiscard]] AlVal xar_go_emit_pass(auto mode, auto lvl, auto multi_ret) {
  return xar_go_emit_nil_fallback(mode, lvl, multi_ret);
}

/// Format a single Go local binding as `_ =`, typed `var`, or short `:=` declaration with optional `// !unique` marker.
[[nodiscard]] AlVal xar_go_emit_let_line(auto nm, auto rstr, auto ty_s, auto is_u, auto pad) {
  const auto r2 = xar_indent_cont(rstr, pad);
  const auto ucmt = (al_truthy(is_u) ? " // !unique" : "");
  if (al_equal(nm, "_")) {
    return al_cat(pad, "_ = ", r2, ucmt, "\n");
  } else if (!al_is_null(ty_s)) {
    return al_cat(pad, "var ", nm, " ", ty_s, " = ", r2, ucmt, "\n");
  } else {
    return al_cat(pad, nm, " := ", r2, ucmt, "\n");
  }
}

/// Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Go names for the LHS bindings.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_go_let_prep_loop(auto bnds, auto outer_env, auto env, auto stbl, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(al_reverse(acc), env, stbl);
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto rstr = xar_go_render_expr(rhs, outer_env, stbl);
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto [nm, env2] = xar_go_env_alloc_wild(sym, env);
    const auto ty_s = al_if(al_truthy(has_ty), [&]() { return xar_go_render_type(ty, xar_env_kw(env), outer_env, stbl); }, [&]() { return nullptr; });
    const auto ity = [&]() -> AlVal {
      if (al_is_null(ty_s)) {
        return al_or(
          xar_t18_go_let_type(sym, rhs, outer_env, stbl),
          [&]() -> AlVal {
            return xar_t15_go_let_inferred_ty(rhs, outer_env, stbl);
          }
        );
      } else {
        return ty_s;
      }
    }();
    const auto stbl2 = [&]() -> AlVal {
      if ((!al_is_null(stbl)) &&
        al_is_str(ity) &&
        (!(al_equal(nm, "_"))) &&
        (!(al_equal(ity, "any")))) {
        return al_put(stbl, al_cat("__go_ltype_", nm), ity);
      } else {
        return stbl;
      }
    }();
    const auto is_u = al_and(has_ty, [&]() -> AlVal { return xar_ty_is_unique_p(ty); });
    return xar_go_let_prep_loop(
      al_tail(bnds),
      outer_env,
      env2,
      stbl2,
      al_cons(std::vector<AlVal>{nm, rstr, ty_s, is_u}, acc)
    );
  }
}

/// Emit prepared `let`/`par-let` variable declarations at the requested Go indentation level.
[[nodiscard]] AlVal xar_go_emit_let_bnds(auto pbnds, auto lvl, auto acc) {
  if (al_is_null(pbnds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto b = al_head(pbnds);
    const auto line = xar_go_emit_let_line(
      al_at_c<0>(b),
      al_at_c<1>(b),
      al_at_c<2>(b),
      al_at_c<3>(b),
      xar_go_indent(lvl)
    );
    return xar_go_emit_let_bnds(al_tail(pbnds), lvl, al_cons(line, acc));
  }
}

/// Emit sequential `let*` bindings in Go, extending the lexical scope after each binding so later RHS forms see earlier names.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_go_letstar_emit_loop(auto bnds, auto lvl, auto env, auto stbl, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(env, stbl, al_bytes_concat(al_reverse(acc)));
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto rstr = xar_go_render_expr(rhs, env, stbl);
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto ty_s = al_if(al_truthy(has_ty), [&]() { return xar_go_render_type(ty, xar_env_kw(env), env, stbl); }, [&]() { return nullptr; });
    const auto is_u = al_and(has_ty, [&]() -> AlVal { return xar_ty_is_unique_p(ty); });
    const auto [nm, env2] = xar_go_env_alloc_wild(sym, env);
    const auto ity = al_if(al_is_null(ty_s), [&]() { return xar_t15_go_let_inferred_ty(rhs, env, stbl); }, [&]() { return ty_s; });
    const auto stbl2 = [&]() -> AlVal {
      if ((!al_is_null(stbl)) &&
        al_is_str(ity) &&
        (!(al_equal(nm, "_"))) &&
        (!(al_equal(ity, "any")))) {
        return al_put(stbl, al_cat("__go_ltype_", nm), ity);
      } else {
        return stbl;
      }
    }();
    const auto line = xar_go_emit_let_line(nm, rstr, ty_s, is_u, xar_go_indent(lvl));
    return xar_go_letstar_emit_loop(al_tail(bnds), lvl, env2, stbl2, al_cons(line, acc));
  }
}

/// Check whether raw symbol `sym` appears anywhere inside AST `x` so unused Go `bind` variables can emit `_`.
// local
[[nodiscard]] bool xar_go_sym_in_body_p(auto sym, auto x) {
  if (al_is_sym(x)) {
    return al_eq(x, sym);
  } else if (al_is_pair(x)) {
    return (xar_go_sym_in_body_p(sym, al_head(x)) || xar_go_sym_in_body_p(sym, al_tail(x)));
  } else {
    return false;
  }
}

/// Allocate Go target variable names for `mv-let`/`bind` and track whether at least one non-blank variable requires `:=`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_go_mvlet_bind_loop(auto vars, auto body, auto env, auto acc, auto has_nonwild) {
  if (al_is_null(vars)) {
    return std::make_tuple(al_reverse(acc), env, has_nonwild);
  } else {
    const auto [sym, _ht, _ty] = xar_split_let_lhs(al_head(vars));
    const auto use_sym = al_if((al_is_sym(sym) && (!(al_equal(al_str(sym), "_"))) && (!(xar_go_sym_in_body_p(sym, body)))), [&]() { return al_sym("_"); }, [&]() { return sym; });
    const auto [nm, env2] = xar_go_env_alloc_wild(use_sym, env);
    return xar_go_mvlet_bind_loop(
      al_tail(vars),
      body,
      env2,
      al_cons(nm, acc),
      al_or(has_nonwild, [&]() -> AlVal { return (!(al_equal(nm, "_"))); })
    );
  }
}

/// Emit a Go multi-value destructuring assignment for `mv-let`/`bind`, unpacking direct `(values ...)` producers cleanly.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_go_emit_mvlet(auto vars, auto prod, auto body, auto lvl, auto env, auto stbl) {
  const auto pad = xar_go_indent(lvl);
  if (al_is_null(vars) || (!al_truthy(xar_proper_list_p(vars)))) {
    return std::make_tuple(env, xar_go_emit_ret_str(xar_go_render_expr(prod, env, stbl), "void", lvl, nullptr));
  } else {
    const auto [nms, env2, has_nw] = xar_go_mvlet_bind_loop(vars, body, env, nullptr, nullptr);
    const auto op = (al_truthy(has_nw) ? " := " : " = ");
    const auto rhs = [&]() -> AlVal {
      if (al_is_pair(prod) &&
        al_is_sym(al_head(prod)) &&
        al_eq(al_head(prod), al_sym("values")) &&
        (xar_proper_list_len(al_tail(prod)) == xar_proper_list_len(nms))) {
        return al_string_join(xar_go_render_expr_list(al_tail(prod), env, stbl, nullptr), ", ");
      } else {
        return xar_go_render_expr(prod, env, stbl);
      }
    }();
    return std::make_tuple(env2, al_cat(pad, al_string_join(nms, ", "), op, rhs, "\n"));
  }
}

/// Tail-recursively render arbitrarily deep nested Go `if`/`cond` statements in O(1) stack and O(N) time.
// local
[[nodiscard]] std::string xar_go_ifcond_loop(auto work, auto mode, auto stbl, auto multi_ret, auto acc) {
  if (al_is_null(work)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto fr = al_head(work);
    const auto rem = al_tail(work);
    const auto tag = al_at_c<0>(fr);
    if (al_eq(tag, al_sym("raw"))) {
      return xar_go_ifcond_loop(rem, mode, stbl, multi_ret, al_cons(al_at_c<1>(fr), acc));
    } else if (al_eq(tag, al_sym("stmts"))) {
      return xar_go_ifcond_loop(
        rem,
        mode,
        stbl,
        multi_ret,
        al_cons(xar_go_render_stmts(
          al_at_c<1>(fr),
          mode,
          al_at_c<2>(fr),
          al_at_c<3>(fr),
          stbl,
          multi_ret,
          nullptr
        ), acc)
      );
    } else if (al_eq(tag, al_sym("stmt"))) {
      const auto e = al_at_c<1>(fr);
      const auto lvl = al_at_c<2>(fr);
      const auto env = al_at_c<3>(fr);
      const auto ip = xar_if_parts(e);
      if (!al_is_null(ip)) {
        return xar_go_ifcond_loop(
          al_cons(std::vector<AlVal>{
            al_sym("if-chain"),
            al_at_c<0>(ip),
            al_at_c<1>(ip),
            al_at_c<2>(ip),
            lvl,
            true,
            env,
          }, rem),
          mode,
          stbl,
          multi_ret,
          acc
        );
      } else if (al_is_pair(e) && al_is_sym(al_head(e)) && al_eq(al_head(e), al_sym("cond"))) {
        return xar_go_ifcond_loop(
          al_cons(std::vector<AlVal>{al_sym("cond-chain"), al_tail(e), lvl, true, env}, rem),
          mode,
          stbl,
          multi_ret,
          acc
        );
      } else {
        return xar_go_ifcond_loop(
          rem,
          mode,
          stbl,
          multi_ret,
          al_cons(xar_go_render_stmts(al_list(e), mode, lvl, env, stbl, multi_ret, nullptr), acc)
        );
      }
    } else if (al_eq(tag, al_sym("if-chain"))) {
      const auto tst = al_at_c<1>(fr);
      const auto thn = al_at_c<2>(fr);
      const auto els = al_at_c<3>(fr);
      const auto lvl = al_at_c<4>(fr);
      const auto is_first = al_at_c<5>(fr);
      const auto env = al_at_c<6>(fr);
      const auto pad = xar_go_indent(lvl);
      const auto cstr = xar_indent_cont(xar_go_render_cond(tst, env, stbl), pad);
      const auto hdr = al_cat(pad, (al_truthy(is_first) ? "if " : "} else if "), cstr, " {\n");
      const auto eip = xar_if_parts(els);
      const auto after = [&]() -> AlVal {
        if (!al_is_null(eip)) {
          return al_cons(std::vector<AlVal>{
            al_sym("if-chain"),
            al_at_c<0>(eip),
            al_at_c<1>(eip),
            al_at_c<2>(eip),
            lvl,
            nullptr,
            env,
          }, rem);
        } else if (al_is_null(els) && al_equal(mode, "void")) {
          return al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, rem);
        } else if (al_is_null(els) && al_equal(mode, "ret-typed")) {
          return al_cons(std::vector<AlVal>{
            al_sym("raw"),
            al_cat(pad, "} else {\n", xar_go_emit_nil_fallback(mode, al_fx_add(lvl, int64_t{1}), multi_ret), pad, "}\n"),
          }, rem);
        } else {
          return al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "} else {\n")}, al_cons(std::vector<AlVal>{al_sym("stmt"), els, al_fx_add(lvl, int64_t{1}), env}, al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, rem)));
        }
      }();
      return xar_go_ifcond_loop(
        al_cons(std::vector<AlVal>{al_sym("stmt"), thn, al_fx_add(lvl, int64_t{1}), env}, after),
        mode,
        stbl,
        multi_ret,
        al_cons(hdr, acc)
      );
    } else {
      const auto clauses = al_at_c<1>(fr);
      const auto lvl = al_at_c<2>(fr);
      const auto is_first = al_at_c<3>(fr);
      const auto env = al_at_c<4>(fr);
      if (!al_is_pair(clauses)) {
        const auto tail = [&]() -> AlVal {
          if (!(al_equal(mode, "void"))) {
            const auto pad = xar_go_indent(lvl);
            if (al_truthy(is_first)) {
              return xar_go_emit_nil_fallback(mode, lvl, multi_ret);
            } else {
              return al_cat(pad, "} else {\n", xar_go_emit_nil_fallback(mode, al_fx_add(lvl, int64_t{1}), multi_ret), pad, "}\n");
            }
          } else if (al_truthy(is_first)) {
            return "";
          } else {
            return al_cat(xar_go_indent(lvl), "}\n");
          }
        }();
        return xar_go_ifcond_loop(
          rem,
          mode,
          stbl,
          multi_ret,
          al_if((al_len(tail) == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(tail, acc); })
        );
      } else {
        const auto cl = al_head(clauses);
        const auto crem = al_tail(clauses);
        if (!al_is_pair(cl)) {
          return xar_go_ifcond_loop(
            al_cons(std::vector<AlVal>{al_sym("cond-chain"), crem, lvl, is_first, env}, rem),
            mode,
            stbl,
            multi_ret,
            acc
          );
        } else {
          const auto tst = al_head(cl);
          const auto no_body = al_is_null(al_tail(cl));
          const auto body = al_if(al_truthy(no_body), [&]() { return al_list(tst); }, [&]() { return al_tail(cl); });
          const auto is_else = ((al_eq(tst, true) && al_is_null(al_get(xar_env_rmap(env), "t"))) ||
            (al_is_pair(tst) &&
              al_eq(al_head(tst), al_sym("quote")) &&
              al_eq(al_head(al_tail(tst)), true)));
          const auto pad = xar_go_indent(lvl);
          const auto bfr = [&]() -> AlVal {
            if (al_is_pair(body) && al_is_null(al_tail(body))) {
              return std::vector<AlVal>{
                al_sym("stmt"),
                al_head(body),
                al_if((al_truthy(is_else) && al_truthy(is_first)), [&]() { return lvl; }, [&]() { return al_fx_add(lvl, int64_t{1}); }),
                env,
              };
            } else {
              return std::vector<AlVal>{
                al_sym("stmts"),
                body,
                al_if((al_truthy(is_else) && al_truthy(is_first)), [&]() { return lvl; }, [&]() { return al_fx_add(lvl, int64_t{1}); }),
                env,
              };
            }
          }();
          if (al_truthy(is_else)) {
            if (al_truthy(is_first)) {
              return xar_go_ifcond_loop(al_cons(bfr, rem), mode, stbl, multi_ret, acc);
            } else {
              return xar_go_ifcond_loop(
                al_cons(bfr, al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, rem)),
                mode,
                stbl,
                multi_ret,
                al_cons(al_cat(pad, "} else {\n"), acc)
              );
            }
          } else if (al_truthy(no_body)) {
            const auto [cv, env2] = xar_go_env_alloc(al_sym("__xar_cond"), env);
            const auto tstr = xar_indent_cont(xar_go_render_expr(tst, env, stbl), pad);
            const auto hdr = al_cat(pad, (al_truthy(is_first) ? "if " : "} else if "), cv, " := ", tstr, "; alTruthy(", cv, ") {\n");
            const auto bstr = xar_go_emit_ret_str(cv, mode, al_fx_add(lvl, int64_t{1}), multi_ret);
            return xar_go_ifcond_loop(
              al_cons(std::vector<AlVal>{al_sym("cond-chain"), crem, lvl, nullptr, env2}, rem),
              mode,
              stbl,
              multi_ret,
              al_cons(bstr, al_cons(hdr, acc))
            );
          } else {
            const auto cstr = xar_indent_cont(xar_go_render_cond(tst, env, stbl), pad);
            const auto hdr = al_cat(pad, (al_truthy(is_first) ? "if " : "} else if "), cstr, " {\n");
            return xar_go_ifcond_loop(
              al_cons(bfr, al_cons(std::vector<AlVal>{al_sym("cond-chain"), crem, lvl, nullptr, env}, rem)),
              mode,
              stbl,
              multi_ret,
              al_cons(hdr, acc)
            );
          }
        }
      }
    }
  }
}

/// Render nested `(if ...)` trees as flat Go `if` / `else if` / `else` chains, omitting empty `else` blocks in void mode.
[[nodiscard]] AlVal xar_go_render_if_chain(auto tst, auto thn, auto els, auto mode, auto lvl, auto env, auto stbl, auto is_first, auto multi_ret, auto acc) {
  return xar_go_ifcond_loop(
    al_list(std::vector<AlVal>{al_sym("if-chain"), tst, thn, els, lvl, is_first, env}),
    mode,
    stbl,
    multi_ret,
    acc
  );
}

/// Render `(cond ...)` clauses as Go `if` / `else if` / `else` statements, preserving single-eval test-only clauses.
[[nodiscard]] AlVal xar_go_render_cond_chain(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto is_first, auto multi_ret, auto acc) {
  return xar_go_ifcond_loop(
    al_list(std::vector<AlVal>{al_sym("cond-chain"), clauses, lvl, is_first, env}),
    mode,
    stbl,
    multi_ret,
    acc
  );
}

/// Render a list of `(case ...)` datum keys as comma-separated Go `case` literal expressions.
[[nodiscard]] AlVal xar_go_switch_keys_list(auto ks, auto acc) {
  if (!al_is_pair(ks)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    return xar_go_switch_keys_list(al_tail(ks), al_cons(xar_go_render_quote(al_head(ks)), acc));
  }
}

/// Emit Go `switch` `case`/`default` arms, dropping unreachable clauses after the first `t`/`else` default and filling missing returns.
[[nodiscard]] AlVal xar_go_render_switch_clauses(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto has_def, auto multi_ret, auto acc) {
  if (!al_is_pair(clauses)) {
    const auto acc2 = al_if(((!al_truthy(has_def)) && (!(al_equal(mode, "void")))), [&]() { return al_cons(al_cat(xar_go_indent(lvl), "default:\n", xar_go_emit_nil_fallback(mode, al_fx_add(lvl, int64_t{1}), multi_ret)), acc); }, [&]() { return acc; });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_go_render_switch_clauses(rem, mode, lvl, env, stbl, has_def, multi_ret, acc);
    } else {
      const auto kpat = al_head(cl);
      const auto body = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(cl); });
      const auto is_else = xar_case_default_p(kpat);
      const auto pad = xar_go_indent(lvl);
      const auto keys = al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return xar_case_keys(kpat); });
      if ((!al_truthy(is_else)) && al_is_null(keys)) {
        return xar_go_render_switch_clauses(rem, mode, lvl, env, stbl, has_def, multi_ret, acc);
      } else if (al_truthy(is_else) && al_truthy(has_def)) {
        return xar_go_render_switch_clauses(nullptr, mode, lvl, env, stbl, has_def, multi_ret, acc);
      } else {
        const auto lbl = al_if(al_truthy(is_else), [&]() { return al_cat(pad, "default:\n"); }, [&]() { return al_cat(pad, "case ", xar_go_switch_keys_list(keys, nullptr), ":\n"); });
        const auto bstr = xar_go_render_stmts(
          body,
          mode,
          al_fx_add(lvl, int64_t{1}),
          env,
          stbl,
          multi_ret,
          nullptr
        );
        return xar_go_render_switch_clauses(
          al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return rem; }),
          mode,
          lvl,
          env,
          stbl,
          al_or(has_def, [&]() -> AlVal { return is_else; }),
          multi_ret,
          al_cons(bstr, al_cons(lbl, acc))
        );
      }
    }
  }
}

/// Render `(case ...)` as a Go `switch`, binding the key to a local variable first so composite literals cannot collide with `{`.
[[nodiscard]] AlVal xar_go_render_case_stmt(auto key, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto multi_ret) {
  const auto pad = xar_go_indent(lvl);
  const auto kstr = xar_indent_cont(xar_go_render_expr(key, env, stbl), pad);
  const auto [kv, env2] = xar_go_env_alloc(al_sym("__xar_case_k"), env);
  return al_cat(pad, kv, " := ", kstr, "\n", pad, "switch ", kv, " {\n", xar_go_render_switch_clauses(
    clauses,
    mode,
    lvl,
    env2,
    stbl,
    nullptr,
    multi_ret,
    nullptr
  ), pad, "}\n");
}

/// Render `(match ...)` in Go by binding the scrutinee once (widening direct ADT constructor
/// literals to `any` so Go type assertions stay valid), propagating any known local struct type,
/// and emitting the clause `if`/`else if` chain.
[[nodiscard]] AlVal xar_go_render_match_stmt(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto multi_ret) {
  const auto pad = xar_go_indent(lvl);
  const auto sstr = xar_indent_cont(xar_go_render_expr(scrut, env, stbl), pad);
  const auto is_adt = xar_match_adt_in_p(clauses, env, stbl);
  const auto is_adt_lit = al_or(
    al_and(
      al_is_pair(scrut),
      [&]() -> AlVal {
        return al_and(
          al_is_sym(al_head(scrut)),
          [&]() -> AlVal {
            return xar_adt_ctor_head_p(al_str(al_head(scrut)), env, stbl);
          }
        );
      }
    ),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(scrut),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_get(xar_env_rmap(env), al_str(scrut))),
            [&]() -> AlVal {
              return xar_adt_zero_field_in_p(scrut, env, stbl);
            }
          );
        }
      );
    }
  );
  const auto [mv, env2] = xar_go_env_alloc(al_sym("__xar_m"), env);
  const auto slt = al_if((al_is_sym(scrut) && (!al_is_null(stbl))), [&]() { return al_get(stbl, al_cat("__go_ltype_", sstr)); }, [&]() { return nullptr; });
  const auto stbl2 = al_if(al_is_str(slt), [&]() { return al_put(stbl, al_cat("__go_ltype_", mv), slt); }, [&]() { return stbl; });
  const auto mstr = xar_go_render_match_clauses(
    mv,
    clauses,
    mode,
    lvl,
    env2,
    stbl2,
    true,
    is_adt,
    multi_ret,
    nullptr
  );
  const auto bind_s = [&]() -> AlVal {
    if (!(al_truthy(xar_str_contains_p(mstr, mv)))) {
      return al_cat(pad, "_ = ", sstr, "\n");
    } else if (al_truthy(is_adt_lit)) {
      return al_cat(pad, "var ", mv, " any = ", sstr, "\n");
    } else {
      return al_cat(pad, mv, " := ", sstr, "\n");
    }
  }();
  return al_cat(bind_s, mstr);
}

/// Render `(recv-match ...)` in Go using `alRecv()` or `alRecvTimeout(...)` with timeout and message-matching branches.
[[nodiscard]] AlVal xar_go_render_recv_match_stmt(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto multi_ret) {
  const auto [pcls, has_after, to_e, abody] = xar_split_recv_clauses(clauses, nullptr);
  const auto pad = xar_go_indent(lvl);
  const auto is_adt = xar_match_adt_in_p(pcls, env, stbl);
  if (!al_truthy(has_after)) {
    const auto [mv, env2] = xar_go_env_alloc(al_sym("__xar_msg"), env);
    return al_cat(pad, mv, " := alRecv() // recv-match\n", [&]() -> AlVal {
      if (al_is_null(pcls)) {
        return xar_go_emit_pass(mode, lvl, multi_ret);
      } else {
        return xar_go_render_match_clauses(
          mv,
          pcls,
          mode,
          lvl,
          env2,
          stbl,
          true,
          is_adt,
          multi_ret,
          nullptr
        );
      }
    }());
  } else {
    const auto [msgv, env1] = xar_go_env_alloc(al_sym("__xar_msg"), env);
    const auto [mv, env2] = xar_go_env_alloc(al_sym("__xar_m"), env1);
    const auto tstr = xar_go_render_expr(to_e, env, stbl);
    const auto pad1 = xar_go_indent(al_fx_add(lvl, int64_t{1}));
    const auto astr = xar_go_render_stmts(
      abody,
      mode,
      al_fx_add(lvl, int64_t{1}),
      env1,
      stbl,
      multi_ret,
      nullptr
    );
    const auto mstr = [&]() -> AlVal {
      if (al_is_null(pcls)) {
        return xar_go_emit_pass(mode, al_fx_add(lvl, int64_t{1}), multi_ret);
      } else {
        return xar_go_render_match_clauses(
          mv,
          pcls,
          mode,
          al_fx_add(lvl, int64_t{1}),
          env2,
          stbl,
          true,
          is_adt,
          multi_ret,
          nullptr
        );
      }
    }();
    return al_cat(pad, msgv, " := alRecvTimeout(", tstr, ") // recv-match\n", pad, "if ", msgv, " == nil {\n", astr, pad, "} else {\n", al_if(al_is_null(pcls), [&]() { return ""; }, [&]() { return al_cat(pad1, mv, " := alAt(", msgv, ", 1)\n"); }), mstr, pad, "}\n");
  }
}

/// Render a sequence of Alien body forms into Go statements in either `ret` or `void` mode, wrapping
/// non-tail binding blocks in `{ ... }` so sequential `let`/`let*` bindings never redeclare Go locals.
[[nodiscard]] AlVal xar_go_render_stmts(auto stmts, auto mode, auto lvl, auto env, auto stbl, auto multi_ret, auto acc) {
  if (!al_is_pair(stmts)) {
    return al_bytes_concat(al_reverse(al_cons(xar_go_emit_pass(mode, lvl, multi_ret), acc)));
  } else {
    const auto cur = al_head(stmts);
    const auto rem = al_tail(stmts);
    if (al_is_pair(rem)) {
      const auto s1 = [&]() -> AlVal {
        if (al_truthy(xar_stmt_needs_block_p(cur, true))) {
          const auto pad = xar_go_indent(lvl);
          return al_cat(pad, "{\n", xar_go_render_stmts(
            al_list(cur),
            "void",
            al_fx_add(lvl, int64_t{1}),
            env,
            stbl,
            nullptr,
            nullptr
          ), pad, "}\n");
        } else {
          return xar_go_render_stmts(al_list(cur), "void", lvl, env, stbl, nullptr, nullptr);
        }
      }();
      return xar_go_render_stmts(rem, mode, lvl, env, stbl, multi_ret, al_cons(s1, acc));
    } else if (al_is_pair(cur) && al_is_sym(al_head(cur))) {
      const auto hn = al_str(al_head(cur));
      const auto args = al_tail(cur);
      if (al_equal(hn, "progn")) {
        if (al_is_null(args)) {
          return al_bytes_concat(al_reverse(al_cons(xar_go_emit_pass(mode, lvl, multi_ret), acc)));
        } else {
          return xar_go_render_stmts(args, mode, lvl, env, stbl, multi_ret, acc);
        }
      } else if (al_equal(hn, "with-arena")) {
        const auto pad = xar_go_indent(lvl);
        const auto cbody = al_if(al_is_null(args), [&]() { return al_list(nullptr); }, [&]() { return args; });
        return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "// with-arena\n", xar_go_render_stmts(cbody, mode, lvl, env, stbl, multi_ret, nullptr)), acc)));
      } else if (al_truthy(xar_str_eq2(hn, "let", "par-let")) && al_is_pair(args)) {
        const auto bnds = al_head(args);
        const auto body = al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); });
        const auto is_par = al_equal(hn, "par-let");
        const auto pad = xar_go_indent(lvl);
        if (!al_truthy(xar_proper_list_p(bnds))) {
          return xar_go_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc);
        } else {
          const auto [pbnds, env2, stbl2] = xar_go_let_prep_loop(bnds, env, env, stbl, nullptr);
          const auto cmt = al_if(al_truthy(is_par), [&]() { return al_cat(pad, "// par-let\n"); }, [&]() { return ""; });
          const auto bstr = al_cat(cmt, xar_go_emit_let_bnds(pbnds, lvl, nullptr));
          return xar_go_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, al_cons(bstr, acc));
        }
      } else if (al_equal(hn, "let*") && al_is_pair(args)) {
        const auto bnds = al_head(args);
        const auto body = al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); });
        if (!al_truthy(xar_proper_list_p(bnds))) {
          return xar_go_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc);
        } else {
          const auto [env2, stbl2, bstr] = xar_go_letstar_emit_loop(bnds, lvl, env, stbl, nullptr);
          return xar_go_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, al_cons(bstr, acc));
        }
      } else if (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto vars = al_head(args);
        const auto prod = al_head(al_tail(args));
        const auto body = al_if(al_is_null(al_tail(al_tail(args))), [&]() { return al_list(nullptr); }, [&]() { return al_tail(al_tail(args)); });
        const auto [env2, bstr] = xar_go_emit_mvlet(vars, prod, body, lvl, env, stbl);
        return xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, al_cons(bstr, acc));
      } else if (al_equal(hn, "if")) {
        const auto n = xar_proper_list_len(args);
        if (n < int64_t{2}) {
          return al_bytes_concat(al_reverse(al_cons(xar_go_emit_pass(mode, lvl, multi_ret), acc)));
        } else {
          const auto tst = al_head(args);
          const auto thn = al_head(al_tail(args));
          const auto els = al_if((n >= int64_t{3}), [&]() { return al_head(al_tail(al_tail(args))); }, [&]() { return nullptr; });
          const auto s = xar_go_render_if_chain(tst, thn, els, mode, lvl, env, stbl, true, multi_ret, nullptr);
          return al_bytes_concat(al_reverse(al_cons(s, acc)));
        }
      } else if (al_equal(hn, "cond")) {
        return al_bytes_concat(al_reverse(al_cons(xar_go_render_cond_chain(args, mode, lvl, env, stbl, true, multi_ret, nullptr), acc)));
      } else if (al_equal(hn, "->>")) {
        return xar_go_render_stmts(
          al_list(xar_desugar_thread(args, env)),
          mode,
          lvl,
          env,
          stbl,
          multi_ret,
          acc
        );
      } else if (al_equal(hn, "case") && al_is_pair(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_go_render_case_stmt(al_head(args), al_tail(args), mode, lvl, env, stbl, multi_ret), acc)));
      } else if (al_equal(hn, "match") && al_is_pair(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_go_render_match_stmt(al_head(args), al_tail(args), mode, lvl, env, stbl, multi_ret), acc)));
      } else if (al_equal(hn, "recv-match") && al_is_pair(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_go_render_recv_match_stmt(args, mode, lvl, env, stbl, multi_ret), acc)));
      } else if (al_equal(hn, "error")) {
        const auto pad = xar_go_indent(lvl);
        const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
        const auto arg_s = al_list_head_or(vals, "\"error\"");
        return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "panic(", arg_s, ")\n"), acc)));
      } else if (al_equal(hn, "setq") &&
        (xar_proper_list_len(args) == int64_t{2}) &&
        al_is_sym(al_head(args))) {
        const auto pad = xar_go_indent(lvl);
        const auto vnm = xar_go_env_lookup(al_str(al_head(args)), env, stbl);
        const auto val = xar_indent_cont(xar_go_render_expr(al_head(al_tail(args)), env, stbl), pad);
        const auto asgn = al_cat(pad, vnm, " = ", val, "\n");
        const auto tail = al_if(al_equal(mode, "void"), [&]() { return ""; }, [&]() { return al_cat(pad, "return ", vnm, "\n"); });
        return al_bytes_concat(al_reverse(al_cons(al_cat(asgn, tail), acc)));
      } else if (al_equal(hn, "while") && al_is_pair(args)) {
        const auto pad = xar_go_indent(lvl);
        const auto cstr = xar_indent_cont(xar_go_render_cond(al_head(args), env, stbl), pad);
        const auto bstr = xar_go_render_stmts(
          al_tail(args),
          "void",
          al_fx_add(lvl, int64_t{1}),
          env,
          stbl,
          nullptr,
          nullptr
        );
        const auto loop_s = al_cat(pad, "for ", cstr, " {\n", bstr, pad, "}\n");
        const auto tail = al_if(al_equal(mode, "void"), [&]() { return ""; }, [&]() { return xar_go_emit_ret_str("nil", mode, lvl, multi_ret); });
        return al_bytes_concat(al_reverse(al_cons(al_cat(loop_s, tail), acc)));
      } else if (al_equal(hn, "catch-return")) {
        const auto pad = xar_go_indent(lvl);
        const auto cbody = al_if(al_is_null(args), [&]() { return al_list(nullptr); }, [&]() { return args; });
        const auto stbl_any = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_put(stbl, "__go_cur_ret_ty", nullptr); });
        const auto bstr = xar_go_render_stmts(
          cbody,
          "ret",
          al_fx_add(lvl, int64_t{1}),
          env,
          stbl_any,
          nullptr,
          nullptr
        );
        const auto call = al_cat("alCatchReturn(func() any {\n", bstr, pad, "})");
        return al_bytes_concat(al_reverse(al_cons(xar_go_emit_ret_str(call, mode, lvl, multi_ret), acc)));
      } else if (al_equal(hn, "return-val")) {
        const auto pad = xar_go_indent(lvl);
        const auto vstr = al_if(al_is_null(args), [&]() { return "nil"; }, [&]() { return xar_indent_cont(xar_go_render_expr(al_head(args), env, stbl), pad); });
        return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "alReturnVal(", vstr, ")\n"), acc)));
      } else if (al_equal(hn, "values")) {
        const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
        const auto n = xar_proper_list_len(vals);
        const auto pad = xar_go_indent(lvl);
        if (al_equal(mode, "void")) {
          return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "_ = alValues(", xar_indent_cont(al_string_join(vals, ", "), pad), ")\n"), acc)));
        } else if (n == int64_t{0}) {
          return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "return nil\n"), acc)));
        } else if (n == int64_t{1}) {
          return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "return ", xar_indent_cont(al_head(vals), pad), "\n"), acc)));
        } else if (al_truthy(multi_ret)) {
          return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "return ", xar_indent_cont(al_string_join(vals, ", "), pad), "\n"), acc)));
        } else {
          return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "return alValues(", xar_indent_cont(al_string_join(vals, ", "), pad), ")\n"), acc)));
        }
      } else {
        const auto estr = al_if(al_equal(mode, "void"), [&]() { return xar_go_render_expr(cur, env, stbl); }, [&]() { return xar_go_render_ret_expr(cur, env, stbl); });
        return al_bytes_concat(al_reverse(al_cons(xar_go_emit_ret_str(estr, mode, lvl, multi_ret), acc)));
      }
    } else {
      const auto estr = al_if(al_equal(mode, "void"), [&]() { return xar_go_render_expr(cur, env, stbl); }, [&]() { return xar_go_render_ret_expr(cur, env, stbl); });
      return al_bytes_concat(al_reverse(al_cons(xar_go_emit_ret_str(estr, mode, lvl, multi_ret), acc)));
    }
  }
}

[[maybe_unused]] static const int xar_init_18 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_bind_params_loop,
      ps(is_macro, env, stbl, acc_n, acc_t, acc_p, acc_u),
      [&]() -> AlVal {
        const auto kw = xar_env_kw(env);
        if (al_is_null(ps)) {
          return al_values(al_reverse(acc_n), al_reverse(acc_t), nullptr, al_reverse(acc_p), al_reverse(acc_u), env);
        } else if (al_is_pair(ps) &&
          al_is_sym(al_head(ps)) &&
          al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
          if (al_is_pair(al_tail(ps))) {
            const auto [sym, has_ty, ty, has_pred, pred] = xar_split_typed_param(al_head(al_tail(ps)));
            const auto [nm, env2] = xar_l_env_alloc_wild(sym, env);
            const auto tys = al_if(al_truthy(has_ty), [&]() { return xar_l_render_type(xar_rest_elem_ty(ty, env, stbl), kw, env, stbl); }, [&]() { return xar_l_pick("any", "AlVal"); });
            const auto nacc_p = al_if(al_truthy(has_pred), [&]() { return al_cons(pred, acc_p); }, [&]() { return acc_p; });
            return al_values(al_reverse(al_cons(nm, acc_n)), al_reverse(al_cons(tys, acc_t)), true, al_reverse(nacc_p), al_reverse(acc_u), env2);
          } else {
            return al_values(al_reverse(acc_n), al_reverse(acc_t), nullptr, al_reverse(acc_p), al_reverse(acc_u), env);
          }
        } else if (al_is_pair(ps)) {
          const auto [sym, has_ty, ty, has_pred, pred] = xar_split_typed_param(al_head(ps));
          const auto [nm, env2] = xar_l_env_alloc_wild(sym, env);
          const auto tys = al_if(al_truthy(has_ty), [&]() { return (xar_l_pick(xar_l_render_type, xar_l_render_param_type))(xar_l_pick(xar_t21_bor_erase(ty), ty), kw, env, stbl); }, [&]() { return xar_l_pick("any", "auto"); });
          const auto nacc_p = al_if(al_truthy(has_pred), [&]() { return al_cons(pred, acc_p); }, [&]() { return acc_p; });
          const auto nacc_u = al_if((al_truthy(has_ty) && al_truthy(xar_ty_is_unique_p(ty))), [&]() { return al_cons(al_cat(nm, ": ", al_str(ty)), acc_u); }, [&]() { return acc_u; });
          return xar_l_bind_params_loop(
            al_tail(ps),
            is_macro,
            env2,
            stbl,
            al_cons(nm, acc_n),
            al_cons(tys, acc_t),
            nacc_p,
            nacc_u
          );
        } else if (al_is_sym(ps)) {
          const auto [nm, env2] = xar_l_env_alloc_wild(ps, env);
          return al_values(al_reverse(al_cons(nm, acc_n)), al_reverse(al_cons(xar_l_pick("any", "auto"), acc_t)), is_macro, al_reverse(acc_p), al_reverse(acc_u), env2);
        } else {
          return al_values(al_reverse(acc_n), al_reverse(acc_t), nullptr, al_reverse(acc_p), al_reverse(acc_u), env);
        }
      }()
    )
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_19 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_bind_params,
      params(is_macro, env0, stbl),
      [&]() -> AlVal {
        const auto top_used = xar_env_used(env0);
        const auto param_env0 = xar_env_with_used(env0, AlMap{});
        const auto [pnames, ptypes, has_rest, preqs, uniq_ps, env1_raw] = xar_l_bind_params_loop(
          params,
          is_macro,
          param_env0,
          stbl,
          nullptr,
          nullptr,
          nullptr,
          nullptr
        );
        const auto env1 = xar_env_with_used(
          env1_raw,
          xar_merge_used_loop(al_map_keys(xar_env_used(env1_raw)), top_used)
        );
        return al_values(pnames, ptypes, has_rest, preqs, uniq_ps, env1);
      }()
    )
  ));
  return 0;
}();

/// Record rendered Go parameter types in the function-local symbol table so `match` can recognize
/// concrete 1-variant struct scrutinees.
[[nodiscard]] AlVal xar_go_record_param_types(auto pnames, auto ptypes, auto stbl) {
  if (al_is_null(pnames) || al_is_null(ptypes)) {
    return stbl;
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    return xar_go_record_param_types(
      al_tail(pnames),
      al_tail(ptypes),
      al_if((al_is_str(ty) && (!(al_equal(ty, "any")))), [&]() { return al_put(stbl, al_cat("__go_ltype_", nm), ty); }, [&]() { return stbl; })
    );
  }
}

/// Format bound parameter names and Go types into a parameter list, emitting `...T` for variadic `&rest` parameters.
[[nodiscard]] AlVal xar_go_fmt_params(auto pnames, auto ptypes, auto has_rest, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto is_last = al_is_null(al_tail(pnames));
    const auto entry = al_if((al_truthy(has_rest) && al_truthy(is_last)), [&]() { return al_cat(nm, " ...", ty); }, [&]() { return al_cat(nm, " ", ty); });
    return xar_go_fmt_params(al_tail(pnames), al_tail(ptypes), has_rest, al_cons(entry, acc));
  }
}

[[maybe_unused]] static const int xar_init_22 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_render_contract_asserts,
      exprs(kind, env, stbl, acc),
      [&]() -> AlVal {
        if (al_is_null(exprs)) {
          return al_bytes_concat(al_reverse(acc));
        } else {
          const auto es = xar_l_render_cond(al_head(exprs), env, stbl);
          const auto line = al_cat(xar_l_pick("\talAssert(", "  al_assert("), es, ", \"", kind, xar_l_pick("\")\n", "\");\n"));
          return xar_l_render_contract_asserts(al_tail(exprs), kind, env, stbl, al_cons(line, acc));
        }
      }()
    ),
    def(
      xar_l_render_contract_comments,
      exprs(kind, env, stbl, acc),
      [&]() -> AlVal {
        if (al_is_null(exprs)) {
          return al_bytes_concat(al_reverse(acc));
        } else {
          const auto es = (xar_l_pick(xar_sanitize_comment, xar_l_sanitize_comment))(xar_l_render_expr(al_head(exprs), env, stbl), nullptr);
          const auto line = al_cat(xar_l_pick("\t// ", "  // "), kind, ": ", es, "\n");
          return xar_l_render_contract_comments(al_tail(exprs), kind, env, stbl, al_cons(line, acc));
        }
      }()
    )
  ));
  return 0;
}();

/// Render a top-level or module `def`/`defun`/`def-`/`defmacro` as a Go `func` (with optional generic type params) or `var` constant.
[[nodiscard]] AlVal xar_go_render_defun_env(auto form, auto kind_tag, auto env0, auto stbl) {
  const auto [_fn_sym, fn_raw, tparams0] = xar_split_fn_hdr(al_head(al_tail(form)));
  const auto [tparams_all, evars] = xar_partition_tparams(tparams0);
  const auto lenvs = xar_t12_len_tparams(form, tparams_all);
  const auto tparams = xar_t12_strip_len_tps(tparams_all, lenvs, nullptr);
  const auto params = al_head(al_tail(al_tail(form)));
  const auto rest = al_tail(al_tail(al_tail(form)));
  const auto kw = xar_env_kw(env0);
  const auto cm = xar_env_curmod(env0);
  const auto base_fn = xar_go_sanitize_ident(fn_raw, kw);
  const auto fn_name = al_if(((!al_is_null(cm)) && (!(al_truthy(xar_go_sole_mod_p(cm, stbl))))), [&]() { return xar_go_fix_head(al_cat(xar_go_mod_flat_pfx(cm, kw), "__", base_fn), kw); }, [&]() { return base_fn; });
  const auto mod_ctx = xar_env_to_mod_ctx(env0);
  const auto [tvars0, tpset0] = xar_disambig_tparams(tparams, kw, true);
  const auto tpset = xar_t12_tpset_with_lens(tpset0, lenvs);
  const auto bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(al_head(al_tail(form))), nullptr);
  const auto evset = al_if(al_is_null(evars), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(evars, AlMap{}); });
  const auto stbl_tp0 = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
  const auto [tvars, dnames, dtypes, stbl_tp] = xar_t15_go_defun_where(al_head(al_tail(form)), tvars0, tpset, env0, stbl_tp0);
  const auto tdecl = xar_go_fmt_tparams_decl(tvars, nullptr);
  const auto req_note = al_if(al_truthy(xar_any_bounds_p(bounds)), [&]() { return al_cat("// requires: ", xar_sanitize_comment(xar_bounds_note(tvars0, bounds, stbl, kw, nullptr), nullptr), " (checked by Alien; Go reaches impls through the trait forwarders)\n"); }, [&]() { return ""; });
  if (!(al_is_null(params) || al_is_pair(params) || al_is_sym(params))) {
    return al_cat("var ", fn_name, " = ", xar_go_render_expr(params, env0, stbl), "\n\n");
  } else {
    const auto [has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body] = xar_split_defun_parts_ev(rest, evset);
    const auto [ret_ty_expr, has_rpred, rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
      if (al_truthy(has_ret)) {
        return xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx);
      } else {
        return std::make_tuple(nullptr, nullptr, nullptr);
      }
    }();
    const auto [pnames0, ptypes0, has_rest, param_reqs, uniq_ps, env1_raw] = xar_go_bind_params(params, al_equal(kind_tag, "macro"), env0, stbl_tp);
    const auto pnames = xar_append_fast(dnames, pnames0);
    const auto ptypes = xar_append_fast(dtypes, ptypes0);
    const auto env1 = xar_t15_go_bind_dicts_env(dnames, env1_raw);
    const auto stbl_fn0 = xar_go_record_param_types(pnames, ptypes, stbl_tp);
    const auto stbl_fn = xar_t15_go_record_param_atys(pnames0, params, stbl_fn0);
    const auto reqs = xar_append_fast(param_reqs, reqs0);
    const auto ens = al_if(al_truthy(has_rpred), [&]() { return al_cons(rpred, ens0); }, [&]() { return ens0; });
    const auto inferred_mv = al_if(al_truthy(has_ret), [&]() { return int64_t{0}; }, [&]() { return xar_go_body_values_arity(body); });
    const auto multi_ret = al_or(
      al_and(has_ret, [&]() -> AlVal { return xar_go_multi_ret_ty_p(ret_ty_expr); }),
      [&]() -> AlVal {
        return (inferred_mv >= int64_t{2});
      }
    );
    const auto ret_ann = [&]() -> AlVal {
      if (al_truthy(has_ret)) {
        return xar_go_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset);
      } else if (inferred_mv >= int64_t{2}) {
        return xar_go_any_tuple(inferred_mv, nullptr);
      } else {
        return "any";
      }
    }();
    const auto ret_mode = ((al_equal(ret_ann, "any") || (al_len(ret_ann) == int64_t{0})) ? "ret" : "ret-typed");
    const auto stbl_body = al_if((al_equal(ret_mode, "ret-typed") && (!al_truthy(multi_ret))), [&]() { return al_put(stbl_fn, "__go_cur_ret_ty", ret_ann); }, [&]() { return al_put(stbl_fn, "__go_cur_ret_ty", nullptr); });
    const auto ret_sp = al_if((al_len(ret_ann) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" ", ret_ann); });
    const auto uniq_all = al_if((al_truthy(has_ret) && al_truthy(xar_ty_is_unique_p(ret_ty_expr))), [&]() { return xar_append_fast(uniq_ps, al_list(al_cat("-> ", al_str(ret_ty_expr)))); }, [&]() { return uniq_ps; });
    const auto cap_s = [&]() -> AlVal {
      if (al_truthy(has_cap)) {
        return xar_fmt_cap_spec(cap_spec);
      } else if (!al_is_null(evars)) {
        return al_string_join(evars, " ");
      } else {
        return nullptr;
      }
    }();
    const auto kind_cmt = [&]() -> AlVal {
      if (al_equal(kind_tag, "local")) {
        return "// local\n";
      } else if (al_equal(kind_tag, "macro")) {
        return "// macro\n";
      } else {
        return "";
      }
    }();
    const auto cap_cmt = al_if(al_is_null(cap_s), [&]() { return ""; }, [&]() { return al_cat("// !caps: ", xar_sanitize_comment(cap_s, nullptr), "\n"); });
    const auto uniq_cmt = al_if(al_is_null(uniq_all), [&]() { return ""; }, [&]() { return al_cat("// !unique: ", xar_sanitize_comment(al_string_join(uniq_all, ", "), nullptr), "\n"); });
    const auto bor_cmt = xar_t21_bor_comment(params, pnames0, "// &borrow: ");
    const auto dec_s = xar_go_render_contract_comments(decs, "decreases", env1, stbl_fn, nullptr);
    const auto req_s = xar_go_render_contract_asserts(reqs, "requires", env1, stbl_fn, nullptr);
    const auto pstr = xar_go_fmt_params(pnames, ptypes, has_rest, nullptr);
    const auto bstr = [&]() -> AlVal {
      if (al_is_null(ens)) {
        return xar_go_render_stmts(body, ret_mode, int64_t{1}, env1, stbl_body, multi_ret, nullptr);
      } else if (al_truthy(multi_ret)) {
        return al_cat(xar_go_render_contract_comments(ens, "ensures", env1, stbl_fn, nullptr), xar_go_render_stmts(body, ret_mode, int64_t{1}, env1, stbl_body, multi_ret, nullptr));
      } else {
        const auto [res_nm, env_ens] = xar_go_env_alloc(al_sym("result"), env1);
        const auto res_bind = al_if((al_is_null(al_tail(body)) && (!al_truthy(xar_go_compound_form_p(al_head(body))))), [&]() { return al_cat("\t", res_nm, " := ", xar_go_render_ret_expr(al_head(body), env1, stbl_body), "\n"); }, [&]() { return al_cat("\t", res_nm, " := func()", ret_sp, " {\n", xar_go_render_stmts(body, ret_mode, int64_t{2}, env1, stbl_body, nullptr, nullptr), "\t}()\n"); });
        return al_cat(res_bind, xar_go_render_contract_asserts(ens, "ensures", env_ens, stbl_fn, nullptr), "\treturn ", res_nm, "\n");
      }
    }();
    return al_cat(kind_cmt, req_note, cap_cmt, uniq_cmt, bor_cmt, "func ", fn_name, tdecl, "(", pstr, ")", ret_sp, " {\n", dec_s, req_s, bstr, "}\n\n");
  }
}

/// Format Go generic type parameter declarations as `[T any, U any]` when non-empty.
[[nodiscard]] AlVal xar_go_fmt_tparams_decl(auto tvars, auto acc) {
  if (al_is_null(tvars)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_cat("[", al_string_join(al_reverse(acc), ", "), "]");
    }
  } else {
    return xar_go_fmt_tparams_decl(al_tail(tvars), al_cons(al_cat(al_head(tvars), " any"), acc));
  }
}

/// Exported Go name of a trait resolved in `env`, prefixing non-sole inline modules (`M__Ord`)
/// and honoring the declaration's own casing.
[[nodiscard]] std::string xar_go_trait_name_in(std::string traw, auto env, auto stbl, auto kw) {
  const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
  const auto tmod = xar_trait_key_mod(tkey, stbl);
  const auto tbase = xar_trait_key_base(tkey, stbl);
  const auto pbase = xar_go_pascal_ident(al_map_get_or(stbl, al_cat("__trait_pascal_", tkey), tbase), kw);
  if ((!al_is_null(tmod)) && (!(al_truthy(xar_go_sole_mod_p(tmod, stbl))))) {
    return xar_go_fix_head(al_cat(xar_go_mod_pascal_pfx(tmod, kw), "__", pbase), kw);
  } else {
    return pbase;
  }
}

/// Format the `name Type` parameters of a Go trait method or generated forwarder.
[[nodiscard]] std::string xar_go_sig_params(auto params, auto env, auto stbl, auto kw, auto tpset, XarStrlist acc) {
  if (!al_is_pair(params)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto [psym, has_ty, ty] = xar_split_typed_item(al_head(params));
    return xar_go_sig_params(
      al_tail(params),
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat(xar_go_sanitize_ident(al_str(psym), kw), " ", al_if(al_truthy(has_ty), [&]() { return xar_go_render_type_tp(ty, kw, env, stbl, tpset); }, [&]() { return "any"; })), acc)
    );
  }
}

/// Argument list of a generated Go forwarder, the parameter names in declaration order.
[[nodiscard]] std::string xar_go_sig_args(auto params, auto kw, XarStrlist acc) {
  if (!al_is_pair(params)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto [psym, _ht, _ty] = xar_split_typed_item(al_head(params));
    return xar_go_sig_args(
      al_tail(params),
      kw,
      al_cons(xar_go_sanitize_ident(al_str(psym), kw), acc)
    );
  }
}

/// Emit the method set of a Go trait interface.
[[nodiscard]] std::string xar_go_trait_methods(auto ms, auto env, auto stbl, auto kw, auto tpset, XarStrlist acc) {
  if (al_is_null(ms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(al_head(ms));
    return xar_go_trait_methods(
      al_tail(ms),
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat("\t", xar_go_sanitize_ident(mraw, kw), "(", xar_go_sig_params(params, env, stbl, kw, tpset, nullptr), ") ", al_if(al_truthy(has_ret), [&]() { return xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset); }, [&]() { return "any"; }), "\n"), acc)
    );
  }
}

/// Render a Wave-T9C trait as a Go constraint interface embedding its supertraits, plus the defaults
/// struct its impls embed.
[[nodiscard]] AlVal xar_go_render_trait_env(auto f, auto env, auto stbl) {
  if (al_truthy(xar_t15_trait_p(f))) {
    return al_cat(xar_t18b_trait_eff_comment(f, "// "), xar_t15_go_render_trait(f, env, stbl), xar_t18b_go_t15_dyn_iface(f, env, stbl));
  } else if (al_truthy(xar_t18b_trait_is_dyn_p(f))) {
    return xar_t18b_go_dyn_trait(f, env, stbl);
  } else {
    const auto [traw, tyvar] = xar_trait_hdr(f);
    const auto kw = xar_env_kw(env);
    const auto tname = xar_go_trait_name_in(traw, env, stbl, kw);
    const auto tv = al_if(al_equal(tyvar, ""), [&]() { return ""; }, [&]() { return xar_go_pascal_ident(tyvar, kw); });
    const auto tpset = al_if(al_equal(tyvar, ""), [&]() { return nullptr; }, [&]() { return al_put(AlMap{}, tyvar, tv); });
    const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    const auto body = xar_go_trait_methods(xar_trait_methods(f), env, stbl_tp, kw, tpset, nullptr);
    const auto sups = xar_map_list(
      xar_trait_super_raws(f),
      [=](auto r) -> AlVal {
        return al_cat("\t", xar_go_trait_name_in(al_narrow<std::string>(r), env, stbl, kw), al_if(al_equal(tv, ""), [&]() { return ""; }, [&]() { return al_cat("[", tv, "]"); }), "\n");
      }
    );
    return al_cat("// ", xar_sanitize_comment(xar_trait_note(tname), nullptr), "\n", xar_t18b_trait_eff_comment(f, "// "), "type ", tname, al_if(al_equal(tv, ""), [&]() { return ""; }, [&]() { return al_cat("[", tv, " any]"); }), " interface {\n", al_bytes_concat(sups), body, "}\n\n", xar_go_trait_defaults(f, tname, tv, env, stbl_tp, kw, tpset));
  }
}

/// Go spelling of the reference a trait's defaults struct makes to one default's shared function,
/// resolved through the scope like any call so a module-homed function gets its flattened name.
[[nodiscard]] std::string xar_go_default_ref(auto tf, std::string mlow, auto env, auto stbl, [[maybe_unused]] auto kw) {
  return xar_go_render_expr(xar_trait_default_ref(tf, mlow), env, stbl);
}

/// Collision-free Go name of the struct carrying a trait's default methods (`OrdDefaults`).
[[nodiscard]] std::string xar_go_defaults_name(std::string tname, auto stbl) {
  return xar_t11_fresh(al_cat(tname, "Defaults"), stbl);
}

/// Emit a trait's Go default-method helper: an empty generic struct whose methods forward to the
/// shared default functions, which every impl struct embeds so an omitted method is promoted from it.
[[nodiscard]] std::string xar_go_trait_defaults(auto f, std::string tname, std::string tv, auto env, auto stbl, auto kw, auto tpset) {
  const auto ds = xar_filter(
    xar_trait_defaults(f),
    [=](auto d) -> AlVal {
      return (!(al_truthy(xar_default_mono_p(f, d))));
    }
  );
  if (al_is_null(ds)) {
    return "";
  } else {
    const auto [traw, _tyv] = xar_trait_hdr(f);
    const auto dn = xar_go_defaults_name(tname, stbl);
    const auto recv = al_if(al_equal(tv, ""), [&]() { return dn; }, [&]() { return al_cat(dn, "[", tv, "]"); });
    const auto tlow = al_string_downcase(traw);
    return al_cat("// ", dn, " supplies ", tname, "'s default methods: an impl struct embeds it and inherits each method it omits.\n", "type ", dn, al_if(al_equal(tv, ""), [&]() { return ""; }, [&]() { return al_cat("[", tv, " any]"); }), " struct{}\n\n", al_bytes_concat(xar_map_list(
      ds,
      [=](auto d) -> AlVal {
        const auto [params, has_ret, ret, _body] = xar_default_parts(d);
        return al_cat("func (", recv, ") ", xar_go_sanitize_ident(al_str(al_head(al_tail(d))), kw), "(", xar_go_sig_params(params, env, stbl, kw, tpset, nullptr), ") ", al_if(al_truthy(has_ret), [&]() { return xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset); }, [&]() { return "any"; }), " {\n", "\treturn ", xar_go_default_ref(f, al_string_downcase(al_str(al_head(al_tail(d)))), env, stbl, kw), "(", xar_go_sig_args(params, kw, nullptr), ")\n}\n\n");
      }
    )));
  }
}

/// Resolve a per-impl or forwarder function name in Go for module `mod`, applying the flattened
/// inline-module prefix when `mod` is non-nil and not the sole package module.
[[nodiscard]] std::string xar_go_mod_fn_name_for(std::string raw, auto mod, auto stbl, auto kw) {
  const auto base = xar_go_sanitize_ident(raw, kw);
  if ((!al_is_null(mod)) && (!(al_truthy(xar_go_sole_mod_p(mod, stbl))))) {
    return xar_go_fix_head(al_cat(xar_go_mod_flat_pfx(mod, kw), "__", base), kw);
  } else {
    return base;
  }
}

/// Resolve a per-impl function name in Go using the active scope's enclosing module.
[[nodiscard]] std::string xar_go_mod_fn_name(std::string raw, auto env, auto stbl, auto kw) {
  return xar_go_mod_fn_name_for(raw, xar_env_curmod(env), stbl, kw);
}

/// Emit the Go dictionary methods of one impl, each forwarding to the per-impl function that carries
/// the rendered body (instantiated explicitly with a parameterized impl's type parameters).
[[nodiscard]] std::string xar_go_impl_methods(auto ds, std::string recv, std::string base, auto env, auto stbl, auto kw, XarStrlist acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto d = al_head(ds);
    const auto mlow = al_string_downcase(xar_impl_member_name(d));
    const auto lb = al_string_find(recv, "[", int64_t{0});
    const auto fn = al_cat(xar_go_mod_fn_name(al_cat(base, "-", mlow), env, stbl, kw), al_if((lb < int64_t{0}), [&]() { return ""; }, [&]() { return al_sub(recv, lb, al_len(recv)); }));
    const auto [params, has_ret, ret] = xar_def_sig_parts(d);
    return xar_go_impl_methods(
      al_tail(ds),
      recv,
      base,
      env,
      stbl,
      kw,
      al_cons(al_cat("func (", recv, ") ", xar_go_sanitize_ident(mlow, kw), "(", xar_go_sig_params(params, env, stbl, kw, nullptr, nullptr), ") ", al_if(al_truthy(has_ret), [&]() { return xar_go_render_ret_type(ret, kw, env, stbl); }, [&]() { return "any"; }), " {\n", "\treturn ", fn, "(", xar_go_sig_args(params, kw, nullptr), ")\n}\n\n"), acc)
    );
  }
}

/// Format the `x any, y any` parameter list a Go forwarder declares: one forwarder spans every impl
/// of the method, so its parameters stay dynamically typed and each clause asserts its own types.
[[nodiscard]] std::string xar_go_any_params(auto params, auto kw, XarStrlist acc) {
  if (!al_is_pair(params)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto [psym, _ht, _ty] = xar_split_typed_item(al_head(params));
    return xar_go_any_params(
      al_tail(params),
      kw,
      al_cons(al_cat(xar_go_sanitize_ident(al_str(psym), kw), " any"), acc)
    );
  }
}

/// Format one impl clause's arguments using the forwarder's own parameter names `fnames`, asserting
/// each argument to the type that impl declares so impls with different parameter names stay valid.
[[nodiscard]] std::string xar_go_assert_args(XarStrlist fnames, auto params, auto env, auto stbl, auto kw, XarStrlist acc) {
  if (al_is_null(fnames) || (!al_is_pair(params))) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto [_psym, has_ty, ty] = xar_split_typed_item(al_head(params));
    const auto nm = al_head(fnames);
    return xar_go_assert_args(
      al_tail(fnames),
      al_tail(params),
      env,
      stbl,
      kw,
      al_cons(al_if(al_truthy(has_ty), [&]() { return al_cat(nm, ".(", xar_go_render_type(ty, kw, env, stbl), ")"); }, [&]() { return nm; }), acc)
    );
  }
}

/// Emit one type-asserted `if` clause per impl record in a Go multi-impl forwarder, resolving each
/// impl's helper function and target type in that impl's own module scope, adding a `len(...)` check
/// for a length-indexed vector impl, instantiating a parameterized impl's function at `any` explicitly
/// (Go cannot infer it through a generic interface ADT), and leaving the last impl unguarded.
[[nodiscard]] std::string xar_go_forwarder_clauses(auto recs, std::string tkey, std::string mlow, XarStrlist fnames, std::string vn, auto env, auto stbl, auto kw, XarStrlist acc) {
  if (al_is_null(recs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto rec = al_head(recs);
    const auto f = xar_impl_rec_form(rec);
    const auto imod = xar_impl_rec_mod(rec);
    const auto ienv = xar_impl_rec_env(rec, env);
    const auto [_traw, ty] = xar_impl_hdr(f);
    const auto last = al_is_null(al_tail(recs));
    const auto d = al_head(xar_filter(
      xar_impl_members(f),
      [=](auto m) -> AlVal {
        return al_equal(al_string_downcase(xar_impl_member_name(m)), mlow);
      }
    ));
    const auto cs = xar_impl_cons(f);
    const auto fn = al_cat(xar_go_mod_fn_name_for(
      al_cat(xar_impl_base_raw_in(tkey, imod, ty), "-", mlow),
      imod,
      stbl,
      kw
    ), [&]() -> AlVal {
      if (al_is_null(cs)) {
        return "";
      } else {
        return al_cat("[", al_string_join(xar_map_list(
          cs,
          [=]([[maybe_unused]] auto _c) -> AlVal {
            return "any";
          }
        ), ", "), "]");
      }
    }());
    const auto stbl_a = xar_go_any_tparams_stbl(f, stbl);
    const auto gty = xar_go_render_type(ty, kw, ienv, stbl_a);
    const auto vlen = xar_ty_sized_len(ty);
    const auto lchk = al_if((vlen >= int64_t{0}), [&]() { return al_cat(" && len(", vn, ".(", gty, ")) == ", al_str(vlen)); }, [&]() { return ""; });
    const auto [params, _hr, _rt] = xar_def_sig_parts(d);
    const auto pclause = xar_t18b_go_pstruct_fwd_clause(f, d, tkey, mlow, fnames, vn, last, ienv, stbl, kw);
    const auto call = al_cat(fn, "(", xar_go_assert_args(fnames, params, ienv, stbl_a, kw, nullptr), ")");
    return xar_go_forwarder_clauses(
      al_tail(recs),
      tkey,
      mlow,
      fnames,
      vn,
      env,
      stbl,
      kw,
      al_cons([&]() -> AlVal {
        if (!al_is_null(pclause)) {
          return pclause;
        } else if (al_truthy(last)) {
          return al_cat("\treturn ", call, "\n");
        } else {
          return al_cat("\tif _, ok := ", vn, ".(", gty, "); ok", lchk, " {\n", "\t\treturn ", call, "\n\t}\n");
        }
      }(), acc)
    );
  }
}

/// Symbol table spelling a parameterized impl's type parameters as `any`, the element type a Go
/// forwarder asserts (`x.([]any)`) since a type switch cannot name a generic instantiation.
[[nodiscard]] AlVal xar_go_any_tparams_stbl(auto impl, auto stbl) {
  const auto cs = xar_impl_cons(impl);
  if (al_is_null(cs)) {
    return stbl;
  } else {
    return xar_stbl_with_tpset(
      stbl,
      xar_go_impl_tpset(
        cs,
        xar_map_list(
          cs,
          [=]([[maybe_unused]] auto _c) -> AlVal {
            return "any";
          }
        ),
        AlMap{}
      )
    );
  }
}

/// Check whether every impl record in `recs` renders the same Go return type for `mlow`; return that
/// common type, or `"any"` when impls disagree (such as a method returning the trait's type parameter `a`).
[[nodiscard]] std::string xar_go_common_ret_type(auto recs, std::string mlow, std::string cur, auto env, auto stbl, auto kw) {
  if (al_is_null(recs)) {
    return cur;
  } else {
    const auto rec = al_head(recs);
    const auto f = xar_impl_rec_form(rec);
    const auto ienv = xar_impl_rec_env(rec, env);
    const auto d = al_head(xar_filter(
      xar_impl_members(f),
      [=](auto m) -> AlVal {
        return al_equal(al_string_downcase(xar_impl_member_name(m)), mlow);
      }
    ));
    const auto [_p, has_ret, ret] = xar_def_sig_parts(d);
    const auto rty = al_if(al_truthy(has_ret), [&]() { return xar_go_render_ret_type(ret, kw, ienv, xar_go_any_tparams_stbl(f, stbl)); }, [&]() { return "any"; });
    if (al_equal(cur, "")) {
      return xar_go_common_ret_type(al_tail(recs), mlow, rty, env, stbl, kw);
    } else if (al_equal(xar_strip_blk_cmts(cur), xar_strip_blk_cmts(rty))) {
      return xar_go_common_ret_type(al_tail(recs), mlow, cur, env, stbl, kw);
    } else {
      return "any";
    }
  }
}

/// Emit the Go monomorphic forwarders of a trait: one package-level function per method (prefixed with
/// the trait's declaring module when non-sole), forwarding to the single impl or asserting types across several.
[[nodiscard]] std::string xar_go_trait_forwarders(auto mlows, std::string tkey, auto tf, auto recs, auto env, auto stbl, auto kw, XarStrlist acc) {
  if (al_is_null(mlows)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto mlow = al_head(mlows);
    const auto tmod = xar_trait_key_mod(tkey, stbl);
    const auto defs = xar_filter(
      recs,
      [=](auto r) -> AlVal {
        return xar_impl_has_member_p(xar_impl_rec_form(r), mlow);
      }
    );
    const auto skip = (al_is_null(defs) || (!(al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl)))));
    return xar_go_trait_forwarders(
      al_tail(mlows),
      tkey,
      tf,
      recs,
      env,
      stbl,
      kw,
      [&]() -> AlVal {
        if (al_truthy(skip)) {
          return acc;
        } else {
          const auto r0 = al_head(defs);
          const auto f0 = xar_impl_rec_form(r0);
          const auto d = al_head(xar_filter(
            xar_impl_members(f0),
            [=](auto m) -> AlVal {
              return al_equal(al_string_downcase(xar_impl_member_name(m)), mlow);
            }
          ));
          const auto [params, _has_ret, _ret] = xar_def_sig_parts(d);
          const auto didx = xar_trait_dispatch_idx(mlow, tf);
          const auto names = xar_map_list(
            xar_param_syms(params, nullptr),
            [=](auto ps) -> AlVal {
              return xar_go_sanitize_ident(al_str(ps), kw);
            }
          );
          const auto vn = al_if(((didx < int64_t{0}) || (didx >= xar_proper_list_len(names))), [&]() { return ""; }, [&]() { return al_nth(didx, names); });
          const auto ordered = [&]() -> AlVal {
            if (al_is_null(al_tail(defs))) {
              return defs;
            } else if (al_equal(vn, "")) {
              return al_list(r0);
            } else {
              return defs;
            }
          }();
          const auto ret_s = xar_go_common_ret_type(ordered, mlow, "", env, stbl, kw);
          const auto fwd_nm = xar_go_mod_fn_name_for(mlow, tmod, stbl, kw);
          return al_cons(al_cat("// ", xar_sanitize_comment(
            al_cat("Alien resolves trait method ", mlow, " statically; this view forwards to the impls."),
            nullptr
          ), "\n", "func ", fwd_nm, "(", xar_go_any_params(params, kw, nullptr), ") ", ret_s, " {\n", xar_go_forwarder_clauses(ordered, tkey, mlow, names, vn, env, stbl, kw, nullptr), "}\n\n"), acc);
        }
      }()
    );
  }
}

/// Flatten an impl target type into a Go label resolved in `env`/`stbl`, qualifying non-sole module
/// types (`m-pt` -> `MPt`, `n-pt` -> `NPt`) so Go impl dict types never collide across modules.
[[nodiscard]] std::string xar_go_impl_ty_label(auto ty, auto env, auto stbl) {
  if (al_is_sym(ty)) {
    const auto raw = al_str(ty);
    if (al_is_null(env) || al_is_null(stbl)) {
      return al_string_downcase(raw);
    } else {
      const auto [tmod, mem] = xar_resolve_mod_sym(raw, true, env, stbl);
      if (al_is_null(tmod)) {
        return al_string_downcase(raw);
      } else if (al_truthy(xar_go_sole_mod_p(tmod, stbl))) {
        return al_string_downcase(mem);
      } else {
        return al_cat(xar_slash_to_dash(tmod), "-", al_string_downcase(mem));
      }
    }
  } else if (al_is_null(ty)) {
    return "nil";
  } else if (al_is_pair(ty)) {
    return al_string_join(xar_map_list(
      ty,
      [=](auto x) -> AlVal {
        return xar_go_impl_ty_label(x, env, stbl);
      }
    ), "-");
  } else {
    return al_string_downcase(al_str(ty));
  }
}

/// Render a Wave-T9C impl in Go: the per-impl functions, a dictionary type (generic for a parameterized
/// impl, embedding supertrait impls and inherited defaults) carrying the trait methods and prefixed by
/// the trait's and target type's modules when non-sole, a compile-time conformance check (concrete
/// impls of declared traits), and the monomorphic forwarders.
[[nodiscard]] AlVal xar_go_render_impl_env(auto f, auto env, auto stbl) {
  if (al_truthy(xar_t15_impl_p(f, env, stbl))) {
    return al_cat(xar_t15_go_render_impl(f, env, stbl), xar_t18b_go_dyn_impl_extra(f, env, stbl));
  } else {
    const auto [traw, ty] = xar_impl_hdr(f);
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
    const auto tname = xar_go_trait_name_in(traw, env, stbl, kw);
    const auto base = xar_impl_base_raw_in(tkey, cm, ty);
    const auto cs = xar_impl_cons(f);
    const auto tvars = xar_map_list(
      cs,
      [=](auto c) -> AlVal {
        return xar_go_pascal_ident(al_string_downcase(al_str(al_head(c))), kw);
      }
    );
    const auto tpset = xar_go_impl_tpset(cs, tvars, AlMap{});
    const auto stbl_ip = al_if(al_is_null(cs), [&]() { return stbl; }, [&]() { return xar_stbl_with_tpset(stbl, tpset); });
    const auto recv0 = xar_go_impl_recv_in(f, env, stbl, kw);
    const auto recv = al_if(al_is_null(tvars), [&]() { return recv0; }, [&]() { return al_cat(recv0, "[", al_string_join(tvars, ", "), "]"); });
    const auto ds = xar_filter(
      xar_impl_members(f),
      [=](auto d) -> AlVal {
        return al_or(
          (!(al_truthy(xar_impl_member_stub_p(f, d)))),
          [&]() -> AlVal {
            return xar_str_in_list_p(
              al_string_downcase(xar_impl_member_name(d)),
              xar_impl_mono_stub_lows(f)
            );
          }
        );
      }
    );
    const auto bodies = xar_go_render_impl_bodies(xar_impl_renamed_members_in(f, tkey, cm), env, stbl, nullptr);
    const auto tf = xar_trait_form_of(tkey, stbl);
    const auto is_dyn = al_and((!al_is_null(tf)), [&]() -> AlVal { return xar_t18b_trait_is_dyn_p(tf); });
    const auto recs = xar_trait_impl_recs(tkey, stbl);
    const auto gen = [&]() -> AlVal {
      if (al_is_null(tf)) {
        return nullptr;
      } else {
        const auto [_tr, tyv] = xar_trait_hdr(tf);
        return (!(al_equal(tyv, "")));
      }
    }();
    const auto tystr = xar_go_render_type(ty, kw, env, stbl_ip);
    const auto embeds = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return xar_go_impl_embeds(f, tf, ty, tystr, gen, tpset, env, stbl, kw); });
    const auto conf = al_if((al_is_null(tf) || (!al_is_null(cs)) || al_truthy(is_dyn)), [&]() { return ""; }, [&]() { return al_cat("var _ ", tname, al_if(al_truthy(gen), [&]() { return al_cat("[", tystr, "]"); }, [&]() { return ""; }), " = ", recv0, "{}\n\n"); });
    const auto dyn_extra = al_if(al_truthy(is_dyn), [&]() { return xar_t18b_go_dyn_impl_extra(f, env, stbl); }, [&]() { return ""; });
    const auto pstruct_extra = xar_t18b_go_pstruct_methods(f, tkey, base, tvars, stbl_ip, env, stbl, kw);
    const auto fwd = [&]() -> AlVal {
      if (al_truthy(xar_impl_is_last_rec_p(f, cm, recs))) {
        return xar_go_trait_forwarders(
          xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)),
          tkey,
          tf,
          recs,
          env,
          stbl,
          kw,
          nullptr
        );
      } else {
        return "";
      }
    }();
    return al_cat(bodies, pstruct_extra, "// ", xar_sanitize_comment(
      al_cat("Alien impl (", tname, " ", xar_ty_expr_label(ty), ")"),
      nullptr
    ), "\n", [&]() -> AlVal {
      if (al_truthy(is_dyn)) {
        return "";
      } else {
        return al_cat("type ", recv0, [&]() -> AlVal {
          if (al_is_null(tvars)) {
            return "";
          } else {
            return al_cat("[", al_string_join(xar_map_list(
              tvars,
              [=](auto v) -> AlVal {
                return al_cat(v, " any");
              }
            ), ", "), "]");
          }
        }(), [&]() -> AlVal {
          if (al_is_null(embeds)) {
            return " struct{}\n\n";
          } else {
            return al_cat(" struct {\n", al_bytes_concat(xar_map_list(
              embeds,
              [=](auto e) -> AlVal {
                return al_cat("\t", e, "\n");
              }
            )), "}\n\n");
          }
        }(), xar_go_impl_methods(ds, recv, base, env, stbl_ip, kw, nullptr));
      }
    }(), conf, dyn_extra, fwd);
  }
}

/// Map each lowercased parameterized-impl type parameter to its Go name.
// local
[[nodiscard]] AlVal xar_go_impl_tpset(auto cs, auto tvars, auto m) {
  if (al_is_null(cs) || al_is_null(tvars)) {
    return m;
  } else {
    return xar_go_impl_tpset(
      al_tail(cs),
      al_tail(tvars),
      al_put(m, al_string_downcase(al_str(al_head(al_head(cs)))), al_head(tvars))
    );
  }
}

/// Fields a Go impl struct embeds: the same type's impl structs of every supertrait (so the struct
/// satisfies the embedded interfaces) and the trait's defaults struct when the impl inherits a default.
[[nodiscard]] AlVal xar_go_impl_embeds(auto f, auto tf, auto ty, std::string tystr, auto gen, auto tpset, auto env, auto stbl, auto kw) {
  const auto lab = xar_ty_expr_label(ty);
  const auto sup_recs = xar_go_super_impl_recs(xar_trait_super_raws(tf), lab, env, stbl, nullptr);
  const auto sup_fields = xar_map_list(
    sup_recs,
    [=](auto r) -> AlVal {
      const auto i = xar_impl_rec_form(r);
      const auto ienv = xar_impl_rec_env(r, env);
      const auto cs = xar_impl_cons(i);
      return al_cat(xar_go_impl_recv_in(i, ienv, stbl, kw), [&]() -> AlVal {
        if (al_is_null(cs)) {
          return "";
        } else {
          return al_cat("[", al_string_join(xar_map_list(
            cs,
            [=](auto c) -> AlVal {
              const auto v = al_string_downcase(al_str(al_head(c)));
              return al_map_get_or(tpset, v, xar_go_pascal_ident(v, kw));
            }
          ), ", "), "]");
        }
      }());
    }
  );
  const auto dflt = [&]() -> AlVal {
    if (xar_proper_list_len(xar_impl_default_stub_lows(f)) == xar_proper_list_len(xar_impl_mono_stub_lows(f))) {
      return nullptr;
    } else {
      const auto [traw, _tv] = xar_trait_hdr(tf);
      return al_list(al_cat(xar_go_defaults_name(xar_go_trait_name_in(traw, env, stbl, kw), stbl), al_if(al_truthy(gen), [&]() { return al_cat("[", tystr, "]"); }, [&]() { return ""; })));
    }
  }();
  return xar_append_fast(sup_fields, dflt);
}

/// For each supertrait, the impl record of it for the same type (matched by type label) resolved in
/// `env`, when one exists, so a module-scoped supertrait's impl is found under its canonical key.
// local
[[nodiscard]] AlVal xar_go_super_impl_recs(auto raws, std::string lab, auto env, auto stbl, auto acc) {
  if (al_is_null(raws)) {
    return al_reverse(acc);
  } else {
    const auto hit = al_head(xar_filter(
      xar_trait_impl_recs(xar_resolve_trait_key_env(al_head(raws), env, stbl), stbl),
      [=](auto r) -> AlVal {
        const auto [_t, ity] = xar_impl_hdr(xar_impl_rec_form(r));
        return al_equal(xar_ty_expr_label(ity), lab);
      }
    ));
    return xar_go_super_impl_recs(
      al_tail(raws),
      lab,
      env,
      stbl,
      al_if(al_is_null(hit), [&]() { return acc; }, [&]() { return al_cons(hit, acc); })
    );
  }
}

/// Collision-free Go name of an impl's dictionary struct resolved in `env` (`OrdI64`, `M__OrdPt`),
/// qualifying a non-sole module's trait and target type so dict types never collide across modules.
[[nodiscard]] std::string xar_go_impl_recv_in(auto impl, auto env, auto stbl, auto kw) {
  const auto [traw, ty] = xar_impl_hdr(impl);
  return xar_t11_fresh(
    xar_go_fix_head(
      al_cat(xar_go_trait_name_in(traw, env, stbl, kw), xar_go_pascal_ident(xar_go_impl_ty_label(ty, env, stbl), kw)),
      kw
    ),
    stbl
  );
}

/// Render the per-impl member functions of an impl with the ordinary Go function renderer.
[[nodiscard]] std::string xar_go_render_impl_bodies(auto ds, auto env, auto stbl, XarStrlist acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_go_render_impl_bodies(
      al_tail(ds),
      env,
      stbl,
      al_cons(xar_go_render_defun_env(al_head(ds), "pub", env, stbl), acc)
    );
  }
}

/// Format Go generic type argument applications as `[T, U]` when non-empty.
[[nodiscard]] AlVal xar_go_fmt_tparams_use(auto tvars) {
  if (al_is_null(tvars)) {
    return "";
  } else {
    return al_cat("[", al_string_join(tvars, ", "), "]");
  }
}

/// Prepare deduplicated exported Go field names, constructor param names, and field types, adding `*` on direct self-recursive fields.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_go_prep_struct_fields(auto fields, auto env, auto stbl, auto kw, auto slow, auto tpset, auto acc_fn, auto acc_pn, auto acc_t, auto seen_f) {
  if (!al_is_pair(fields)) {
    return std::make_tuple(al_reverse(acc_fn), al_reverse(acc_pn), al_reverse(acc_t));
  } else {
    const auto [fsym, has_ty, ty] = xar_split_typed_item(al_head(fields));
    const auto fbase = xar_go_field_name(al_str(fsym), kw);
    const auto fnm = al_if(al_has(seen_f, fbase), [&]() { return xar_mangle_fresh(fbase, int64_t{2}, seen_f, seen_f); }, [&]() { return fbase; });
    const auto pnm = xar_go_sanitize_ident(al_str(fsym), kw);
    const auto fty0 = al_if(al_truthy(has_ty), [&]() { return xar_go_render_type_tp(ty, kw, env, stbl, tpset); }, [&]() { return "any"; });
    const auto is_self = al_and(
      has_ty,
      [&]() -> AlVal {
        return ((!al_is_null(slow)) &&
          ((al_is_sym(ty) && al_equal(al_string_downcase(al_str(ty)), slow)) ||
            (al_is_pair(ty) &&
              al_is_sym(al_head(ty)) &&
              al_equal(al_string_downcase(al_str(al_head(ty))), slow))));
      }
    );
    const auto fty = al_if(al_truthy(is_self), [&]() { return al_cat("*", fty0); }, [&]() { return fty0; });
    return xar_go_prep_struct_fields(
      al_tail(fields),
      env,
      stbl,
      kw,
      slow,
      tpset,
      al_cons(fnm, acc_fn),
      al_cons(pnm, acc_pn),
      al_cons(fty, acc_t),
      al_put(seen_f, fnm, true)
    );
  }
}

/// Format Go struct field declarations as tab-indented `Field Type` lines.
[[nodiscard]] AlVal xar_go_struct_field_lines(auto fnames, auto ftypes, auto acc) {
  if (al_is_null(fnames)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_go_struct_field_lines(
      al_tail(fnames),
      al_tail(ftypes),
      al_cons(al_cat("\t", al_head(fnames), " ", al_head(ftypes), "\n"), acc)
    );
  }
}

[[maybe_unused]] static const int xar_init_52 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_ctor_params,
      pnames(ftypes, acc),
      [&]() -> AlVal {
        if (al_is_null(pnames)) {
          return al_string_join(al_reverse(acc), ", ");
        } else {
          return xar_l_ctor_params(
            al_tail(pnames),
            al_tail(ftypes),
            al_cons(xar_l_pick(
              al_cat(al_head(pnames), " ", al_head(ftypes)),
              al_cat(al_head(ftypes), " ", al_head(pnames))
            ), acc)
          );
        }
      }()
    )
  ));
  return 0;
}();

/// Render `(struct ...)` / `(defstruct ...)` as a Go `type ... struct` declaration plus a `make*` constructor unless user-defined.
[[nodiscard]] AlVal xar_go_render_defstruct_env(auto form, auto env, auto stbl) {
  const auto [_ssym, sname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto kw = xar_env_kw(env);
  const auto cm = xar_env_curmod(env);
  const auto slow = al_string_downcase(sname_raw);
  const auto cname = xar_go_lookup_pascal(sname_raw, env, stbl, kw);
  const auto [tvars, tpset] = xar_disambig_tparams(tparams, kw, true);
  const auto tdecl = xar_go_fmt_tparams_decl(tvars, nullptr);
  const auto tuse = xar_go_fmt_tparams_use(tvars);
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
  const auto fields = xar_struct_fields_ctx(
    form,
    stbl_tp,
    al_if(al_is_null(tpset), [&]() { return AlMap{}; }, [&]() { return tpset; }),
    xar_env_to_mod_ctx(env)
  );
  const auto [fnames, pnames, ftypes] = xar_go_prep_struct_fields(
    fields,
    env,
    stbl_tp,
    kw,
    slow,
    tpset,
    nullptr,
    nullptr,
    nullptr,
    AlMap{}
  );
  const auto tdef = al_if(al_is_null(fnames), [&]() { return al_cat("type ", cname, tdecl, " struct{}\n\n"); }, [&]() { return al_cat("type ", cname, tdecl, " struct {\n", xar_go_struct_field_lines(fnames, ftypes, nullptr), "}\n\n"); });
  const auto make_raw = al_cat("make-", sname_raw);
  const auto user_has_make = (!(al_is_null(al_get(xar_env_rmap(env), make_raw))));
  const auto make_base = xar_go_sanitize_ident(make_raw, kw);
  const auto make_fn = al_if(((!al_is_null(cm)) && (!(al_truthy(xar_go_sole_mod_p(cm, stbl))))), [&]() { return xar_go_fix_head(al_cat(xar_go_mod_flat_pfx(cm, kw), "__", make_base), kw); }, [&]() { return make_base; });
  const auto ctor = al_if(al_truthy(user_has_make), [&]() { return ""; }, [&]() { return al_cat("func ", make_fn, tdecl, "(", xar_go_ctor_params(pnames, ftypes, nullptr), ") ", cname, tuse, " {\n", "\treturn ", cname, tuse, "{", xar_fmt_rust_closure_params(fnames, pnames, nullptr), "}\n", "}\n\n"); });
  return al_cat(tdef, ctor);
}

/// Render each `(data ...)` ADT variant as a Go struct type, omitting the marker method for 1-variant
/// same-name ADTs and disambiguating any colliding variant struct name in multi-variant ADTs.
[[nodiscard]] AlVal xar_go_render_data_variants(auto variants, auto env, auto tname, auto tvars, auto tpset, auto stbl, auto kw, auto omit_iface, auto acc) {
  if (al_is_null(variants)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto v = al_head(variants);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto vname0 = xar_go_lookup_pascal(vraw, env, stbl, kw);
    const auto vname = al_if(((!al_truthy(omit_iface)) && al_equal(vname0, tname)), [&]() { return al_cat(vname0, "Variant"); }, [&]() { return vname0; });
    const auto fields = al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; });
    const auto tdecl = xar_go_fmt_tparams_decl(tvars, nullptr);
    const auto tuse = xar_go_fmt_tparams_use(tvars);
    const auto marker = al_cat("is", tname, "()");
    const auto [fnames, _pnames, ftypes] = xar_go_prep_struct_fields(
      fields,
      env,
      stbl,
      kw,
      nullptr,
      tpset,
      nullptr,
      nullptr,
      nullptr,
      AlMap{}
    );
    const auto mdef = al_if(al_truthy(omit_iface), [&]() { return ""; }, [&]() { return al_cat("func (", vname, tuse, ") ", marker, " {}\n\n"); });
    const auto vdef = al_if(al_is_null(fnames), [&]() { return al_cat("type ", vname, tdecl, " struct{}\n\n", mdef); }, [&]() { return al_cat("type ", vname, tdecl, " struct {\n", xar_go_struct_field_lines(fnames, ftypes, nullptr), "}\n\n", mdef); });
    return xar_go_render_data_variants(
      al_tail(variants),
      env,
      tname,
      tvars,
      tpset,
      stbl,
      kw,
      omit_iface,
      al_cons(vdef, acc)
    );
  }
}

/// Render an algebraic `(data ...)` type as a Go sealed marker interface followed by concrete variant
/// struct types, or directly as a concrete struct when a single variant shares the ADT's exact name.
[[nodiscard]] AlVal xar_go_render_data_env(auto form, auto env, auto stbl) {
  const auto [_tsym, tname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto kw = xar_env_kw(env);
  const auto tname = xar_go_lookup_pascal(tname_raw, env, stbl, kw);
  const auto [tvars, tpset] = xar_disambig_tparams(tparams, kw, true);
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
  const auto tdecl = xar_go_fmt_tparams_decl(tvars, nullptr);
  const auto vs = al_tail(al_tail(form));
  const auto single_same = al_and(
    al_is_pair(vs),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(vs)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto v0 = al_head(vs);
            const auto vraw = al_if(al_is_pair(v0), [&]() { return al_str(al_head(v0)); }, [&]() { return al_str(v0); });
            return al_equal(xar_go_lookup_pascal(vraw, env, stbl, kw), tname);
          }();
        }
      );
    }
  );
  const auto iface = al_if(al_truthy(single_same), [&]() { return ""; }, [&]() { return al_cat("type ", tname, tdecl, " interface {\n\tis", tname, "()\n}\n\n"); });
  const auto vdefs = xar_go_render_data_variants(
    vs,
    env,
    tname,
    tvars,
    tpset,
    stbl_tp,
    kw,
    single_same,
    nullptr
  );
  return al_cat(iface, vdefs);
}

/// Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a Go type alias.
[[nodiscard]] AlVal xar_go_render_type_alias_env(auto form, auto env, auto stbl) {
  const auto [_tsym, tname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto kw = xar_env_kw(env);
  const auto cname = xar_go_lookup_pascal(tname_raw, env, stbl, kw);
  const auto [tvars, tpset] = xar_disambig_tparams(tparams, kw, true);
  const auto tdecl = xar_go_fmt_tparams_decl(tvars, nullptr);
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
  const auto rhs = xar_go_render_type_tp(al_head(al_tail(al_tail(form))), kw, env, stbl_tp, tpset);
  return al_cat("type ", cname, tdecl, " = ", rhs, "\n\n");
}

/// Render external `(import ...)` forms as Go comments while eliding imports of inline modules defined in the same file.
[[nodiscard]] AlVal xar_go_render_import(auto args, auto stbl) {
  if (al_is_null(args) || (!al_is_sym(al_head(args)))) {
    return "";
  } else {
    const auto mraw = al_str(al_head(args));
    const auto mlow = al_string_downcase(mraw);
    if (al_truthy(xar_inline_mod_p(mlow, stbl))) {
      return "";
    } else {
      const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(args), nullptr, nullptr, nullptr, nullptr);
      const auto ap = al_if(al_truthy(has_al), [&]() { return al_cat(" as ", al_str(alias)); }, [&]() { return ""; });
      const auto op = al_if((al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))), [&]() { return al_cat(" (", al_string_join(xar_export_names(onlys, nullptr), ", "), ")"); }, [&]() { return ""; });
      return al_cat("// import ", xar_sanitize_comment(al_cat(mraw, ap, op), nullptr), "\n\n");
    }
  }
}

/// Render a `(module ...)` block in Go by seeding a module-scoped environment and emitting its comment header and flattened body.
[[nodiscard]] AlVal xar_go_render_module_env(auto form, auto env, auto stbl, auto annotate, auto docmap, auto doc_pfx) {
  const auto mname = al_str(al_head(al_tail(form)));
  const auto mlow = al_string_downcase(mname);
  const auto body = al_tail(al_tail(form));
  const auto menv0 = xar_env_with_mod(
    xar_env_with_used(xar_go_env_empty(stbl), xar_env_used(env)),
    mlow,
    AlMap{},
    AlMap{}
  );
  const auto menv = xar_go_env_seed_top_defs(body, menv0, stbl);
  const auto bstr = xar_go_render_top_loop(body, stbl, annotate, menv, docmap, doc_pfx, int64_t{0}, nullptr);
  return al_cat("// module ", xar_sanitize_comment(mname, nullptr), "\n\n", bstr);
}

/// Dispatch a top-level or module form to its Go renderer, wrapping bare expressions in `func init()` blocks.
[[nodiscard]] AlVal xar_go_render_top_form(auto f, auto env, auto stbl, auto annotate, auto docmap, auto doc_pfx, auto idx) {
  if (al_is_pair(f) && al_is_sym(al_head(f))) {
    const auto hn = al_str(al_head(f));
    const auto flen = xar_proper_list_len(f);
    if ((flen >= int64_t{3}) &&
      (((al_equal(hn, "defun") ||
            al_equal(hn, "defun-local") ||
            al_equal(hn, "def") ||
            al_equal(hn, "def-")) &&
          al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
        (al_equal(hn, "defmacro") && al_is_sym(al_head(al_tail(f)))))) {
      const auto ktag = [&]() -> AlVal {
        if (al_truthy(xar_str_eq2(hn, "defun-local", "def-"))) {
          return "local";
        } else if (al_equal(hn, "defmacro")) {
          return "macro";
        } else {
          return "pub";
        }
      }();
      return xar_go_render_defun_env(f, ktag, env, stbl);
    } else if (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) &&
      (flen >= int64_t{2}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      return xar_go_render_defstruct_env(f, env, stbl);
    } else if (al_equal(hn, "data") &&
      (flen >= int64_t{2}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      return xar_go_render_data_env(f, env, stbl);
    } else if ((al_equal(hn, "type") || al_equal(hn, "newtype")) &&
      (flen >= int64_t{3}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      if (al_equal(hn, "newtype")) {
        return xar_t21a_render_go_decl(f, env, stbl);
      } else {
        return xar_go_render_type_alias_env(f, env, stbl);
      }
    } else if (al_equal(hn, "defvar") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
      const auto vnm = xar_go_sanitize_ident(al_str(al_head(al_tail(f))), xar_env_kw(env));
      const auto vval = al_if((flen >= int64_t{3}), [&]() { return xar_go_render_expr(al_head(al_tail(al_tail(f))), env, stbl); }, [&]() { return "nil"; });
      return al_cat("var ", vnm, " = ", vval, "\n\n");
    } else if (al_equal(hn, "export")) {
      return al_cat("// export: ", xar_sanitize_comment(
        al_string_join(xar_export_names(al_tail(f), nullptr), ", "),
        nullptr
      ), "\n\n");
    } else if (al_equal(hn, "extern-c")) {
      return xar_render_extern_c(f, env, "go");
    } else if (al_equal(hn, "export-c")) {
      return xar_render_export_c(f, env, "go");
    } else if (al_equal(hn, "import")) {
      return xar_go_render_import(al_tail(f), stbl);
    } else if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
      const auto cpfx = al_if(al_equal(doc_pfx, "t:"), [&]() { return al_cat("m:", al_str(idx), ":"); }, [&]() { return ""; });
      return xar_go_render_module_env(f, env, stbl, annotate, docmap, cpfx);
    } else if (al_truthy(xar_trait_form_p(f))) {
      return xar_go_render_trait_env(f, env, stbl);
    } else if (al_truthy(xar_impl_form_p(f))) {
      return xar_go_render_impl_env(f, env, stbl);
    } else {
      return al_cat("func init() {\n", xar_go_render_stmts(al_list(f), "void", int64_t{1}, env, stbl, nullptr, nullptr), "}\n\n");
    }
  } else {
    return al_cat("func init() {\n", xar_go_render_stmts(al_list(f), "void", int64_t{1}, env, stbl, nullptr, nullptr), "}\n\n");
  }
}

/// Walk top-level or module forms in order, applying imports to the scope and prepending positional docblocks and optional `--annotate` lines.
[[nodiscard]] AlVal xar_go_render_top_loop(auto forms, auto stbl, auto annotate, auto env, auto docmap, auto doc_pfx, auto idx, auto acc) {
  if (al_is_null(forms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    const auto is_imp = (al_is_pair(f) && al_is_sym(al_head(f)) && al_equal(al_str(al_head(f)), "import"));
    const auto env2 = al_if(al_truthy(is_imp), [&]() { return xar_go_env_apply_import(env, f, stbl); }, [&]() { return env; });
    const auto code = xar_go_render_top_form(f, env, stbl, annotate, docmap, doc_pfx, idx);
    if (al_truthy(is_imp) && (al_len(code) == int64_t{0})) {
      return xar_go_render_top_loop(
        al_tail(forms),
        stbl,
        annotate,
        env2,
        docmap,
        doc_pfx,
        al_fx_add(idx, int64_t{1}),
        acc
      );
    } else {
      const auto ann = al_if(al_truthy(annotate), [&]() { return xar_annotate_line(f, "go"); }, [&]() { return ""; });
      const auto doc = xar_render_docblock_for(f, docmap, doc_pfx, idx, "go");
      return xar_go_render_top_loop(
        al_tail(forms),
        stbl,
        annotate,
        env2,
        docmap,
        doc_pfx,
        al_fx_add(idx, int64_t{1}),
        al_cons(code, al_cons(doc, al_cons(ann, acc)))
      );
    }
  }
}

/// ---- Selective Zero-Import Go Prelude ----
/// Emit Go value types, truthiness, equality and fixnum helpers.
// local
[[nodiscard]] std::string xar_go_prelude_values(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "AlSym"("alSym")("type AlSym string\n\n"),
    "AlPid"("type AlPid[M any] any\n\n"),
    ("AlPair"("alCons", "alHead", "alTail", "alIsPair"))("type AlPair struct {\n\tHead any\n\tTail any\n}\n\n"),
    "alSym"("func alSym(s string) AlSym { return AlSym(s) }\n"),
    "alTruthy"("func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, \"\", [] are true)\n"),
    "alAnd"("func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }\n"),
    "alOr"("func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }\n"),
    "alEq"("func alEq(a, b any) (eq bool) {\n", "\tswitch a.(type) {\n", "\tcase []any, map[any]any:\n", "\t\treturn false\n", "\t}\n", "\tdefer func() {\n", "\t\tif recover() != nil {\n", "\t\t\teq = false\n", "\t\t}\n", "\t}()\n", "\treturn a == b\n", "}\n"),
    "alEqual"("func alEqual(a, b any) bool { // structural equality\n", "\tswitch x := a.(type) {\n", "\tcase []any:\n", "\t\ty, ok := b.([]any)\n", "\t\tif !ok || len(x) != len(y) {\n", "\t\t\treturn false\n", "\t\t}\n", "\t\tfor i := range x {\n", "\t\t\tif !alEqual(x[i], y[i]) {\n", "\t\t\t\treturn false\n", "\t\t\t}\n", "\t\t}\n", "\t\treturn true\n", "\tcase map[any]any:\n", "\t\ty, ok := b.(map[any]any)\n", "\t\tif !ok || len(x) != len(y) {\n", "\t\t\treturn false\n", "\t\t}\n", "\t\tfor k, v := range x {\n", "\t\t\tyv, exists := y[k]\n", "\t\t\tif !exists || !alEqual(v, yv) {\n", "\t\t\t\treturn false\n", "\t\t\t}\n", "\t\t}\n", "\t\treturn true\n", "\tcase AlPair:\n", "\t\ty, ok := b.(AlPair)\n", "\t\treturn ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)\n", "\tdefault:\n", "\t\treturn alEq(a, b)\n", "\t}\n", "}\n"),
    "alDiv"("func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored\n"),
    "alMod"("func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored\n"),
    "alWrap"("func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap\n"),
    "alShl"("func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }\n"),
    "alShr"("func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }\n")
  );
}

/// Emit indexing and vector construction before vector operations.
// local
[[nodiscard]] std::string xar_go_prelude_vector_access(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "alAt"("func alAt(v any, i int64) any {\n", "\tswitch x := v.(type) {\n", "\tcase string:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn int64(x[i])\n", "\tcase []any:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn x[i]\n", "\tcase []float64:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn x[i]\n", "\tcase []int64:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn x[i]\n", "\tcase []float32:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn float64(x[i])\n", "\tcase []int32:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn int64(x[i])\n", "\tcase []uint8:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn int64(x[i])\n", "\tdefault:\n", "\t\treturn nil\n", "\t}\n", "}\n"),
    "alVecRef"("func alVecRef(v any, i int64) any { return alAt(v, i) }\n"),
    "alVecFromList"("func alVecFromList(xs any) []any {\n", "\tif s, ok := xs.([]any); ok {\n", "\t\tout := make([]any, len(s))\n", "\t\tcopy(out, s)\n", "\t\treturn out\n", "\t}\n", "\tvar out []any\n", "\tfor p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {\n", "\t\tout = append(out, p.Head)\n", "\t\txs = p.Tail\n", "\t}\n", "\treturn out\n", "}\n")
  );
}

/// Emit vector reduction, safe lookup, length and slicing helpers.
// local
[[nodiscard]] std::string xar_go_prelude_vector_ops(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "alVecSum"("func alVecSum(v any) any {\n", "\tswitch xs := v.(type) {\n", "\tcase []float64:\n", "\t\tvar s float64\n", "\t\tfor _, x := range xs {\n", "\t\t\ts += x\n", "\t\t}\n", "\t\treturn s\n", "\tcase []float32:\n", "\t\tvar s float64\n", "\t\tfor _, x := range xs {\n", "\t\t\ts += float64(x)\n", "\t\t}\n", "\t\treturn s\n", "\tcase []int64:\n", "\t\tvar s int64\n", "\t\tfor _, x := range xs {\n", "\t\t\ts += x\n", "\t\t}\n", "\t\treturn s\n", "\tcase []int32:\n", "\t\tvar s int64\n", "\t\tfor _, x := range xs {\n", "\t\t\ts += int64(x)\n", "\t\t}\n", "\t\treturn s\n", "\tcase []uint8:\n", "\t\tvar s int64\n", "\t\tfor _, x := range xs {\n", "\t\t\ts += int64(x)\n", "\t\t}\n", "\t\treturn s\n", "\tcase []any:\n", "\t\tvar sf float64\n", "\t\tvar si int64\n", "\t\tisF := false\n", "\t\tfor _, e := range xs {\n", "\t\t\tswitch n := e.(type) {\n", "\t\t\tcase float64:\n", "\t\t\t\tif !isF {\n", "\t\t\t\t\tsf = float64(si)\n", "\t\t\t\t\tisF = true\n", "\t\t\t\t}\n", "\t\t\t\tsf += n\n", "\t\t\tcase int64:\n", "\t\t\t\tif isF {\n", "\t\t\t\t\tsf += float64(n)\n", "\t\t\t\t} else {\n", "\t\t\t\t\tsi += n\n", "\t\t\t\t}\n", "\t\t\tcase int:\n", "\t\t\t\tif isF {\n", "\t\t\t\t\tsf += float64(n)\n", "\t\t\t\t} else {\n", "\t\t\t\t\tsi += int64(n)\n", "\t\t\t\t}\n", "\t\t\t}\n", "\t\t}\n", "\t\tif isF {\n", "\t\t\treturn sf\n", "\t\t}\n", "\t\treturn si\n", "\tdefault:\n", "\t\treturn int64(0)\n", "\t}\n", "}\n"),
    "alVecGetOr"("func alVecGetOr(v any, i any, d any) any {\n", "\txs, ok := v.([]any)\n", "\tif !ok {\n", "\t\tpanic(\"vec-get-or: expected vec\")\n", "\t}\n", "\tvar idx int64\n", "\tswitch iv := i.(type) {\n", "\tcase int64:\n", "\t\tidx = iv\n", "\tcase int:\n", "\t\tidx = int64(iv)\n", "\tdefault:\n", "\t\tpanic(\"vec-get-or: expected integer index\")\n", "\t}\n", "\tif idx < 0 {\n", "\t\tidx += int64(len(xs))\n", "\t}\n", "\tif idx < 0 || idx >= int64(len(xs)) {\n", "\t\treturn d\n", "\t}\n", "\treturn xs[idx]\n", "}\n"),
    "alLen"("func alLen(v any) int64 {\n", "\tswitch x := v.(type) {\n", "\tcase string:\n", "\t\treturn int64(len(x))\n", "\tcase []any:\n", "\t\treturn int64(len(x))\n", "\tcase []float64:\n", "\t\treturn int64(len(x))\n", "\tcase []int64:\n", "\t\treturn int64(len(x))\n", "\tcase []float32:\n", "\t\treturn int64(len(x))\n", "\tcase []int32:\n", "\t\treturn int64(len(x))\n", "\tcase []uint8:\n", "\t\treturn int64(len(x))\n", "\tcase map[any]any:\n", "\t\treturn int64(len(x))\n", "\tcase AlPair:\n", "\t\tvar n int64\n", "\t\tcur := v\n", "\t\tfor p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {\n", "\t\t\tn++\n", "\t\t\tcur = p.Tail\n", "\t\t}\n", "\t\tif s, ok := cur.([]any); ok {\n", "\t\t\tn += int64(len(s))\n", "\t\t}\n", "\t\treturn n\n", "\tdefault:\n", "\t\treturn 0\n", "\t}\n", "}\n"),
    "alSub"("func alSub(s any, i, j int64) any {\n", "\tswitch x := s.(type) {\n", "\tcase string:\n", "\t\treturn x[i:j]\n", "\tcase []any:\n", "\t\treturn x[i:j]\n", "\tdefault:\n", "\t\treturn nil\n", "\t}\n", "}\n")
  );
}

/// Emit conversions, list/map operations and control helpers.
// local
[[nodiscard]] std::string xar_go_prelude_runtime(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "alInt"("func alInt(x any) int64 {\n", "\tswitch v := x.(type) {\n", "\tcase int64:\n", "\t\treturn v\n", "\tcase int:\n", "\t\treturn int64(v)\n", "\tcase float64:\n", "\t\treturn int64(v)\n", "\tcase string:\n", "\t\tvar n int64\n", "\t\tneg := false\n", "\t\ti := 0\n", "\t\tif i < len(v) && v[i] == '-' { neg = true; i++ }\n", "\t\tfor ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }\n", "\t\tif neg { return -n }\n", "\t\treturn n\n", "\tdefault:\n", "\t\treturn 0\n", "\t}\n", "}\n"),
    "alStr"("func alStr(x any) string {\n", "\tswitch v := x.(type) {\n", "\tcase string:\n", "\t\treturn v\n", "\tcase int64:\n", "\t\tif v == 0 { return \"0\" }\n", "\t\tneg := v < 0\n", "\t\tvar u uint64\n", "\t\tif neg { u = uint64(-v) } else { u = uint64(v) }\n", "\t\tvar buf [20]byte\n", "\t\ti := len(buf)\n", "\t\tfor u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }\n", "\t\tif neg { i--; buf[i] = '-' }\n", "\t\treturn string(buf[i:])\n", "\tcase int:\n", "\t\treturn alStr(int64(v))\n", "\tcase bool:\n", "\t\tif v { return \"t\" }\n", "\t\treturn \"nil\"\n", "\tcase nil:\n", "\t\treturn \"nil\"\n", "\tdefault:\n", "\t\treturn \"\"\n", "\t}\n", "}\n"),
    "alCat"("func alCat(parts ...any) string { out := \"\"; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }\n"),
    "alCons"("func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }\n"),
    "alHead"("func alHead(x any) any { return x.(AlPair).Head }\n"),
    "alListHeadOr"("func alListHeadOr(xs any, d any) any {\n", "\tif xs == nil {\n", "\t\treturn d\n", "\t}\n", "\tswitch v := xs.(type) {\n", "\tcase AlPair:\n", "\t\treturn v.Head\n", "\tcase []any:\n", "\t\tif len(v) == 0 {\n", "\t\t\treturn d\n", "\t\t}\n", "\t\treturn v[0]\n", "\tdefault:\n", "\t\tpanic(\"list-head-or: expected list\")\n", "\t}\n", "}\n"),
    "alTail"("func alTail(x any) any { return x.(AlPair).Tail }\n"),
    "alIsPair"("func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }\n"),
    "alIsVec"("func alIsVec(x any) bool { _, ok := x.([]any); return ok }\n"),
    "alList"("func alList(xs ...any) []any { return xs }\n"),
    "alGet"("func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic(\"get: expected map[any]any\") }\n"),
    "alMapGetOr"("func alMapGetOr(m any, k any, d any) any {\n", "\tmp, ok := m.(map[any]any)\n", "\tif !ok {\n", "\t\tpanic(\"map-get-or: expected map\")\n", "\t}\n", "\tif v, found := mp[k]; found {\n", "\t\treturn v\n", "\t}\n", "\treturn d\n", "}\n"),
    "alMapFold"("func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {\n", "\tacc := init\n", "\tfor k, v := range m {\n", "\t\tacc = fn(acc, k, v)\n", "\t}\n", "\treturn acc\n", "}\n"),
    "alPut"("func alPut(m any, k, v any) any {\n", "\tif mp, ok := m.(map[any]any); ok {\n", "\t\tout := make(map[any]any, len(mp)+1)\n", "\t\tfor mk, mv := range mp { out[mk] = mv }\n", "\t\tout[k] = v\n", "\t\treturn out\n", "\t}\n", "\treturn m\n", "}\n"),
    "alHas"("func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic(\"map-has: expected map\") }\n"),
    "alDel"("func alDel(m any, k any) map[any]any {\n", "\tmp, ok := m.(map[any]any)\n", "\tif !ok { panic(\"map-del: expected map\") }\n", "\tout := make(map[any]any, len(mp))\n", "\tfor mk, mv := range mp { if mk != k { out[mk] = mv } }\n", "\treturn out\n", "}\n"),
    "alApply"("func alApply(fn any, args any) any { _ = args; return fn }\n"),
    "alAssert"("func alAssert(ok bool, kind string) { if !ok { panic(kind + \" contract failed\") } }\n"),
    "alBigInt"("func alBigInt(s string) any { panic(\"Alien integer literal \" + s + \" exceeds the Go view's 64-bit range\") }\n"),
    "alNaN"("func alNaN() float64 { var z float64; return z / z }\n"),
    "alInf"("func alInf(sign float64) float64 { var z float64; return sign / z }\n"),
    "alNegZero"("func alNegZero() float64 { var z float64; return -z }\n"),
    "alCatchReturn"("func alCatchReturn(fn func() any) (res any) {\n", "\tdefer func() {\n", "\t\tif r := recover(); r != nil {\n", "\t\t\tres = r\n", "\t\t}\n", "\t}()\n", "\treturn fn()\n", "}\n"),
    "alReturnVal"("func alReturnVal(v any) any { panic(v) }\n"),
    "alFuture"("func alFuture(fn func() any) chan any { ch := make(chan any, 1); go func() { ch <- fn() }(); return ch }\n"),
    "alForce"("func alForce(ch chan any) any { return <-ch }\n"),
    "alRecv"("func alRecv() any { return nil }\n"),
    "alRecvTimeout"("func alRecvTimeout(ms int64) any { _ = ms; return nil }\n"),
    "alQuasiquote"("func alQuasiquote(x any) any { return x }\n"),
    "alUnquote"("func alUnquote(x any) any { return x }\n"),
    "alUnquoteSplice"("func alUnquoteSplice(x any) any { return x }\n"),
    "alValues"("func alValues(xs ...any) []any { return xs }\n")
  );
}

/// Emit selected Go helpers in declaration dependency order.
[[nodiscard]] AlVal xar_go_prelude_code(auto used) {
  return al_cat(xar_go_prelude_values(al_narrow<AlMap>(used)), xar_go_prelude_vector_access(al_narrow<AlMap>(used)), xar_go_prelude_vector_ops(al_narrow<AlMap>(used)), xar_go_prelude_runtime(al_narrow<AlMap>(used)), xar_go_fpx_prelude(al_narrow<AlMap>(used)), xar_t15_go_prelude_narrow(used));
}

/// Emit native binary64 FMA, exact binary32 FMA via round-to-odd, and binary16 bit converters.
// local
[[nodiscard]] std::string xar_go_fpx_prelude(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "alF64Fma"("func alF64Fma(a, b, c float64) float64 { return alMath.FMA(a, b, c) }\n"),
    "alF64Floor"("func alF64Floor(x float64) float64 { return alMath.Floor(x) }\n"),
    "alF64Ceil"("func alF64Ceil(x float64) float64 { return alMath.Ceil(x) }\n"),
    "alF64Trunc"("func alF64Trunc(x float64) float64 { return alMath.Trunc(x) }\n"),
    "alF32Fma"("func alF32Fma(a, b, c float64) float64 {\n", "\ta, b, c = float64(float32(a)), float64(float32(b)), float64(float32(c))\n", "\tp := a * b // The binary32 product is exact in binary64.\n", "\tif alMath.Abs(p) < alMath.Abs(c) { p, c = c, p }\n", "\ts := p + c\n", "\tif alMath.IsInf(s, 0) || alMath.IsNaN(s) { return s }\n", "\terr := c - (s - p) // FastTwoSum residual.\n", "\tif err != 0 && alMath.Float64bits(s)&1 == 0 { s = alMath.Nextafter(s, alMath.Copysign(alMath.Inf(1), err)) }\n", "\treturn float64(float32(s)) // Round-to-odd above prevents double rounding.\n}\n"),
    "alF16Widen"("func alF16Widen(h int64) float64 {\n", "\tsign, exp, frac := (uint64(h)&0x8000)<<48, (uint64(h)>>10)&31, uint64(h)&1023\n", "\tif exp == 0 { return alMath.Float64frombits(sign | alMath.Float64bits(float64(frac) * 0x1p-24)) }\n", "\tif exp == 31 {\n", "\t\texp = 2047\n", "\t\tif frac != 0 { frac |= 512 } // Quiet, preserving sign and payload.\n", "\t} else { exp += 1008 }\n", "\treturn alMath.Float64frombits(sign | exp<<52 | frac<<42)\n}\n"),
    "alF16Narrow"("func alF16Narrow(x float64) int64 {\n", "\tbits := alMath.Float32bits(float32(x))\n", "\tsign, exp, frac := (bits>>16)&0x8000, (bits>>23)&255, bits&0x7fffff\n", "\tif exp == 255 && frac != 0 { return 0x7e00 }\n", "\tif exp >= 143 { return int64(sign | 0x7c00) }\n", "\tif exp < 102 { return int64(sign) }\n", "\tvar base, shift, mant uint32 = 0, 126 - exp, frac | 0x800000\n", "\tif exp >= 113 { base, shift, mant = (exp-112)<<10, 13, frac }\n", "\t// Add half minus one, plus the retained bit for ties-to-even.\n", "\trounded := (mant + ((1<<(shift-1))-1) + ((mant>>shift)&1)) >> shift\n", "\treturn int64(sign | (base + rounded))\n}\n")
  );
}

/// Scan rendered Go body text for referenced helpers and types before emitting the selective prelude.
[[nodiscard]] AlVal xar_go_render_prelude(auto body) {
  const auto names = xar_helpers_used_loop(xar_go_helper_names(), body, nullptr);
  const auto u0 = xar_list_to_set(names);
  const auto u0b = al_if(al_truthy(xar_str_contains_p(body, "alNarrow[")), [&]() { return al_put(u0, "alNarrow", true); }, [&]() { return u0; });
  const auto u1 = al_if((al_has(u0b, "alAnd") || al_has(u0b, "alOr")), [&]() { return al_put(u0b, "alTruthy", true); }, [&]() { return u0b; });
  const auto u2 = al_if(al_has(u1, "alVecRef"), [&]() { return al_put(u1, "alAt", true); }, [&]() { return u1; });
  const auto u2b = al_if(al_has(u2, "alEqual"), [&]() { return al_put(u2, "alEq", true); }, [&]() { return u2; });
  const auto u3 = al_if(al_truthy(xar_str_contains_p(body, "AlSym")), [&]() { return al_put(u2b, "AlSym", true); }, [&]() { return u2b; });
  const auto u4 = al_if(al_truthy(xar_str_contains_p(body, "AlPid")), [&]() { return al_put(u3, "AlPid", true); }, [&]() { return u3; });
  const auto u5 = [&]() -> AlVal {
    if (al_truthy(xar_str_contains_p(body, "AlPair")) ||
      al_has(u4, "alListHeadOr") ||
      al_has(u4, "alVecFromList") ||
      al_has(u4, "alLen") ||
      al_has(u4, "alEqual")) {
      return al_put(u4, "AlPair", true);
    } else {
      return u4;
    }
  }();
  const auto t21 = xar_t21_go_prelude(body);
  if ((al_len(al_map_keys(u5)) == int64_t{0}) && (al_len(t21) == int64_t{0})) {
    return "";
  } else {
    return al_cat("// Alien semantics helpers used below\n", xar_go_prelude_code(u5), t21, "\n");
  }
}

/// Emit the Go view summary header comment, optional effect list, and `package <name>` declaration.
[[nodiscard]] AlVal xar_go_render_banner(auto stats, auto pkg_name) {
  const auto df = al_at_c<0>(stats);
  const auto st = al_at_c<1>(stats);
  const auto ef = al_at_c<2>(stats);
  const auto head = al_cat("// [Alien pure view (go) | ", al_str(df), " fns, ", al_str(st), " structs | ", al_str(ef), " effectful]\n");
  const auto eff = xar_format_effects(stats);
  const auto eff_line = al_if(al_is_null(eff), [&]() { return ""; }, [&]() { return al_cat("// effects: ", eff, "\n"); });
  return al_cat(head, eff_line, "package ", pkg_name, "\n\n");
}

/// Extract raw parameter type annotations (or nil for untyped params) from a Go function parameter list.
[[nodiscard]] AlVal xar_go_extract_param_tys(auto ps, auto stbl, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(ps)) && al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
    if (al_is_pair(al_tail(ps))) {
      const auto [_sym, has_ty, ty, _hp, _pred] = xar_split_typed_param(al_head(al_tail(ps)));
      return al_reverse(al_cons(al_if(al_truthy(has_ty), [&]() { return xar_rest_elem_ty(ty, nullptr, stbl); }, [&]() { return nullptr; }), acc));
    } else {
      return al_reverse(acc);
    }
  } else {
    const auto [_sym, has_ty, ty, _hp, _pred] = xar_split_typed_param(al_head(ps));
    return xar_go_extract_param_tys(
      al_tail(ps),
      stbl,
      al_cons(al_if(al_truthy(has_ty), [&]() { return ty; }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Record Go generic-ADT parent links and colliding multi-variant `<Name>Variant` renames for every
/// variant of a `(data ...)` declaration in `stbl`.
[[nodiscard]] AlVal xar_go_prescan_data_variants(auto vs, auto mod_pfx, auto tlow, auto tname, auto is_multi, auto is_gen, auto menv, auto kw, auto stbl) {
  if (!al_is_pair(vs)) {
    return stbl;
  } else {
    const auto v = al_head(vs);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto vlow = al_string_downcase(vraw);
    const auto vkey = al_if(al_is_null(mod_pfx), [&]() { return vlow; }, [&]() { return al_cat(mod_pfx, "/", vlow); });
    const auto vname = xar_go_lookup_pascal(vraw, menv, stbl, kw);
    const auto same = (al_equal(tlow, vlow) || al_equal(tname, vname));
    const auto s1 = [&]() -> AlVal {
      if (al_truthy(same) && (!al_truthy(is_multi))) {
        return al_put(stbl, al_cat("__go_single___adt_", vkey), true);
      } else if (al_truthy(same) && al_truthy(is_multi)) {
        return al_put(stbl, al_cat("__go_vrename___adt_", vkey), al_cat(vname, "Variant"));
      } else {
        return stbl;
      }
    }();
    const auto s2 = al_if(al_truthy(is_gen), [&]() { return al_put(s1, al_cat("__go_vgeneric___adt_", vkey), tname); }, [&]() { return s1; });
    return xar_go_prescan_data_variants(
      al_tail(vs),
      mod_pfx,
      tlow,
      tname,
      is_multi,
      is_gen,
      menv,
      kw,
      s2
    );
  }
}

/// Prescan Go single-variant and multi-variant same-name ADTs, generic ADT variant links, and function
/// parameter type lists into `stbl` so constructors and matches emit `go vet`-clean Go code.
[[nodiscard]] AlVal xar_go_prescan_extras(auto forms, auto mod_pfx, auto kw, auto stbl) {
  if (al_is_null(forms)) {
    return stbl;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_go_prescan_extras(rem, mod_pfx, kw, stbl);
    } else {
      const auto hn = al_str(al_head(f));
      const auto flen = xar_proper_list_len(f);
      if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto mpfx = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto s1 = xar_go_prescan_extras(al_tail(al_tail(f)), mpfx, kw, stbl);
        return xar_go_prescan_extras(rem, mod_pfx, kw, s1);
      } else if (al_equal(hn, "data") &&
        (flen >= int64_t{3}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_tsym, traw, tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto vs = al_tail(al_tail(f));
        const auto tlow = al_string_downcase(traw);
        const auto menv = xar_env_with_mod(xar_go_env_empty(stbl), mod_pfx, AlMap{}, AlMap{});
        const auto tname = xar_go_lookup_pascal(traw, menv, stbl, kw);
        const auto is_multi = (al_is_pair(vs) && al_is_pair(al_tail(vs)));
        const auto is_gen = (!al_is_null(tps));
        const auto s1 = xar_go_prescan_data_variants(vs, mod_pfx, tlow, tname, is_multi, is_gen, menv, kw, stbl);
        return xar_go_prescan_extras(rem, mod_pfx, kw, s1);
      } else if ((flen >= int64_t{3}) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
        const auto params = al_head(al_tail(al_tail(f)));
        const auto ptys = al_if(al_is_pair(params), [&]() { return xar_go_extract_param_tys(params, stbl, nullptr); }, [&]() { return nullptr; });
        const auto flow = al_string_downcase(fraw);
        const auto fkey = al_if(al_is_null(mod_pfx), [&]() { return flow; }, [&]() { return al_cat(mod_pfx, "/", flow); });
        const auto wcs = xar_t15_where(al_head(al_tail(f)));
        const auto s0 = al_if(al_is_null(ptys), [&]() { return stbl; }, [&]() { return al_put(stbl, al_cat("__go_fn_ptys_", fkey), ptys); });
        const auto s1 = al_if(al_is_null(wcs), [&]() { return s0; }, [&]() { return al_put(s0, al_cat("__go_fn_where_", fkey), wcs); });
        return xar_go_prescan_extras(rem, mod_pfx, kw, s1);
      } else {
        return xar_go_prescan_extras(rem, mod_pfx, kw, stbl);
      }
    }
  }
}

/// Full Go rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling, sole-module package
/// detection, selective prelude, the checked exact-numeric preamble, and UTF-8 sanitization.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_render_go_program_full(auto forms0, auto annotate, auto cases, auto docs) {
  const auto r = [&]() -> AlVal {
    // with-arena
    const auto [forms, info] = xar_t11_prepare(forms0, "go");
    const auto stats = xar_prescan_with_cases(forms, cases);
    const auto kw = xar_go_build_mangle(forms, al_at_c<7>(stats));
    const auto sole_mod = xar_go_detect_sole_mod(forms);
    const auto pkg_name = xar_go_pkg_name(sole_mod, kw);
    const auto stbl0 = xar_t11_stbl(
      xar_fix_pascal_collisions(al_put(al_at_c<7>(stats), "__kw_go", kw)),
      info,
      "go"
    );
    const auto stbl1 = al_if(al_is_null(sole_mod), [&]() { return stbl0; }, [&]() { return al_put(stbl0, "__go_sole_mod", sole_mod); });
    const auto stbl = xar_go_prescan_extras(forms, nullptr, kw, stbl1);
    const auto banner = xar_go_render_banner(stats, pkg_name);
    const auto env0 = xar_go_env_seed_top_defs(forms, xar_go_env_empty(stbl), stbl);
    const auto body = xar_go_render_top_loop(forms, stbl, annotate, env0, docs, "t:", int64_t{0}, nullptr);
    const auto prelude = xar_go_render_prelude(body);
    const auto numpre = xar_t11_num_prelude("go", stbl);
    const auto out = xar_go_fix_utf8(al_if((al_len(body) == int64_t{0}), [&]() { return banner; }, [&]() { return al_cat(banner, (al_truthy(xar_str_contains_p(prelude, "alMath.")) ? "import alMath \"math\"\n\n" : ""), prelude, numpre, body); }));
    return std::vector<AlVal>{
      out,
      al_at_c<0>(stats),
      al_at_c<1>(stats),
      al_at_c<2>(stats),
      xar_count_lines(out),
    };
  }();
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r), al_at_c<4>(r));
}

/// Render an Alien file to Go using raw source text to preserve declaration casing and `;;` docblocks.
[[nodiscard]] AlVal xar_render_go_program_src(auto src, auto forms, auto annotate) {
  return xar_render_go_program_full(
    forms,
    annotate,
    xar_scan_decl_cases(src),
    xar_scan_docblocks(src)
  );
}

