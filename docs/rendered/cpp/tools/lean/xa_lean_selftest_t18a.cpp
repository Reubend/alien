// [Alien pure view (cpp) | 12 fns, 0 structs | 4 effectful]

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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }

/// The positive program: the contract's worked examples plus BigInt-versus-i64, lazy and trapping defaults, a
/// closed record pattern that skips a required key, a default visible to its guard and the binding forms.
// local
[[nodiscard]] std::string xal_st_t18a_src() {
  return al_cat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64 (match q\n", "  ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n", "  ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v) (match v (nil 0) ((: n i64) n) ((: s str) (len s)) ((record (:path p) &open) (len p))))\n", "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n", "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n", "(def w (a) (when-some (x a) (+ x 1)))\n", "(def wm (v) (when-match (: s str) v (len s)))\n", "(def k (v) (match v ((: n i64) 1) ((: b int) 2)))\n", "(def lazy (v) (match v ((record (:a :opt x (sym 5)) &open) x) (_ 'later)))\n", "(type R2 (record (:a i64) (:b i64)))\n", "(def cr ((r R2)) -> i64 (match r ((record (:a x)) 1) ((record (:a x) (:b y)) 2)))\n", "(def gd (v) (match v ((record (:t :opt x 5) &open) :when (> x 3) x) (_ 0)))\n", "(data Sh (Circle (r i64)) (Sq (s i64)))\n", "(def sh (v) (match v ((: c Sh) 1) ((: o (? (or str sym))) 2)))\n", "(data Opt (None) (Some (v i64)))\n", "(def u (o) (match o ((Some x) x) (nil 0) ((None) 1)))\n", "(def u5 (o) (match o ((Some x) x) (nil 0)))\n");
}

/// Lean map literal over `(key . value-text)` entries.
// local
[[nodiscard]] std::string xal_st_t18a_m(auto kvs) {
  return al_cat("(AVal.map [", xal_join(
    xal_list_map(
      [=](auto kv) -> AlVal {
        return al_cat("(AVal.sym \"", al_head(kv), "\", ", al_tail(kv), ")");
      },
      kvs
    ),
    ", "
  ), "])");
}

/// Lean string value text.
// local
[[nodiscard]] std::string xal_st_t18a_s(std::string x) {
  return al_cat("(AVal.str (", xal_lean_bytes(x), "))");
}

/// Positive theorems, each closed by `rfl` (the model evaluates the arms; no unmodelled marker is reached).
// local
[[nodiscard]] std::string xal_st_t18a_pos_thms() {
  const auto get = al_cons(":method", xal_st_t18a_s("GET"));
  return xal_join(
    al_list(
      al_cat("theorem t18a_route1 : route ", xal_st_t18a_m(al_list(get, al_cons(":path", xal_st_t18a_s("/ab")))), " = AVal.int 5003 := by rfl"),
      al_cat("theorem t18a_route2 : route ", xal_st_t18a_m(al_list(get, al_cons(":path", xal_st_t18a_s("/ab")), al_cons(":timeout", "AVal.int 7"))), " = AVal.int 10 := by rfl"),
      al_cat("theorem t18a_route3 : route ", xal_st_t18a_m(al_list(al_cons(":method", xal_st_t18a_s("POST")), al_cons(":path", xal_st_t18a_s("/")))), " = AVal.int 4 := by rfl"),
      "theorem t18a_desc_nil : describe AVal.nil = AVal.int 0 := by rfl",
      "theorem t18a_desc_int : describe (AVal.int 7) = AVal.int 7 := by rfl",
      al_cat("theorem t18a_desc_str : describe ", xal_st_t18a_s("abc"), " = AVal.int 3 := by rfl"),
      al_cat("theorem t18a_desc_rec : describe ", xal_st_t18a_m(al_list(al_cons(":path", xal_st_t18a_s("xy")), al_cons(":z", "AVal.int 1"))), " = AVal.int 2 := by rfl"),
      "theorem t18a_desc_sym : describe (AVal.sym \"q\") = AVal.err \"Match failure\" := by rfl",
      "theorem t18a_desc_big : describe (AVal.int 4611686018427387904) = AVal.err \"Match failure\" := by rfl",
      "theorem t18a_desc_fix_edge : describe (AVal.int 1152921504606846975) = AVal.int 1152921504606846975 := by rfl",
      al_cat("theorem t18a_f1 : f ", xal_st_t18a_m(al_list(al_cons(":a", "AVal.int 1"))), " = AVal.int 1 := by rfl"),
      al_cat("theorem t18a_f_closed : f ", xal_st_t18a_m(al_list(al_cons(":a", "AVal.int 1"), al_cons(":b", "AVal.int 2"))), " = AVal.sym \"no\" := by rfl"),
      al_cat("theorem t18a_f_nil : f ", xal_st_t18a_m(al_list(al_cons(":a", "AVal.nil"))), " = AVal.nil := by rfl"),
      "theorem t18a_f_empty : f (AVal.map []) = AVal.sym \"no\" := by rfl",
      al_cat("theorem t18a_g1 : g ", xal_st_t18a_m(al_list(al_cons(":a", "AVal.int 4"), al_cons(":q", "AVal.int 0"))), " = AVal.int 8 := by rfl"),
      al_cat("theorem t18a_g2 : g ", xal_st_t18a_m(al_list(al_cons(":a", xal_st_t18a_s("s")))), " = AVal.int (-1) := by rfl"),
      "theorem t18a_h1 : h (AVal.int 1) (AVal.int 2) = aList [AVal.int 1, AVal.int 3] := by rfl",
      "theorem t18a_h2 : h AVal.nil (AVal.int 2) = AVal.sym \"none\" := by rfl",
      "theorem t18a_w : w (AVal.int 1) = AVal.int 2 ∧ w AVal.nil = AVal.nil := by constructor <;> rfl",
      al_cat("theorem t18a_wm : wm ", xal_st_t18a_s("ab"), " = AVal.int 2 ∧ wm (AVal.int 1) = AVal.nil := by constructor <;> rfl"),
      "theorem t18a_k_big : k (AVal.int 1152921504606846976) = AVal.int 2 := by rfl",
      "theorem t18a_k_fix : k (AVal.int (-1152921504606846976)) = AVal.int 1 := by rfl",
      al_cat("theorem t18a_lazy_present : lazy ", xal_st_t18a_m(al_list(al_cons(":a", "AVal.int 3"))), " = AVal.int 3 := by rfl"),
      "theorem t18a_trap_absent : lazy (AVal.map []) = AVal.err \"type\" := by rfl",
      al_cat("theorem t18a_cr : cr ", xal_st_t18a_m(al_list(al_cons(":a", "AVal.int 1"), al_cons(":b", "AVal.int 2"))), " = AVal.int 2 := by rfl"),
      "theorem t18a_gd_dflt : gd (AVal.map []) = AVal.int 5 := by rfl",
      al_cat("theorem t18a_gd_guard : gd ", xal_st_t18a_m(al_list(al_cons(":t", "AVal.int 1"))), " = AVal.int 0 := by rfl"),
      "theorem t18a_u : u AVal.nil = AVal.int 0 ∧ u (AVal.vec [AVal.err \"__data_3:opt:some\", AVal.int 3]) = AVal.int 3 ∧ u (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.int 1 := by refine ⟨?_, ?_, ?_⟩ <;> rfl",
      "theorem t18a_u5 : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.err \"Match failure\" := by rfl",
      al_cat("theorem t18a_sh : sh ", xal_st_t18a_s("x"), " = AVal.int 2 ∧ sh AVal.nil = AVal.int 2 ∧ sh (AVal.int 1) = AVal.err \"Match failure\" := by refine ⟨?_, ?_, ?_⟩ <;> rfl")
    ),
    "\n"
  );
}

/// Number of positive theorems in xal-st-t18a-pos-thms.
// local
[[nodiscard]] int64_t xal_st_t18a_pos_count() {
  return int64_t{30};
}

/// Kernel negatives: each false claim, appended alone to the extracted program, must be refuted (`simp` reduces it
/// to an unsolved `False`).
// local
[[nodiscard]] AlVal xal_st_t18a_neg_thms() {
  return al_list(
    "theorem t18a_neg_fix61 : k (AVal.int 1152921504606846976) = AVal.int 1 := by simp [k]",
    "theorem t18a_neg_desc : describe (AVal.int 1152921504606846976) = AVal.int 1152921504606846976 := by simp [describe]",
    "theorem t18a_neg_trap : lazy (AVal.map []) = AVal.sym \"later\" := by simp [lazy]",
    al_cat("theorem t18a_neg_lazy : lazy ", xal_st_t18a_m(al_list(al_cons(":a", "AVal.int 3"))), " = AVal.err \"type\" := by simp [lazy]"),
    al_cat("theorem t18a_neg_closed : cr ", xal_st_t18a_m(al_list(al_cons(":a", "AVal.int 1"), al_cons(":b", "AVal.int 2"))), " = AVal.int 1 := by simp [cr]"),
    al_cat("theorem t18a_neg_f : f ", xal_st_t18a_m(al_list(al_cons(":a", "AVal.int 1"), al_cons(":b", "AVal.int 2"))), " = AVal.int 1 := by simp [f]"),
    "theorem t18a_neg_fall : describe (AVal.sym \"q\") = AVal.nil := by simp [describe]",
    "theorem t18a_neg_adt_fall : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.nil := by simp [u5]"
  );
}

/// Programs that must be rejected at extraction, each for its own reason: `(source . message-substring)`.
// local
[[nodiscard]] AlVal xal_st_t18a_extract_negs() {
  return al_list(
    al_cons("(def f (v) (match v ((: g fn) 1) (_ 0)))", "Unmodelled type pattern fn"),
    al_cons("(def f (v) (match v ((: g slice) 1) (_ 0)))", "Unmodelled type pattern slice"),
    al_cons("(def f (v) (match v ((: g pid) 1) (_ 0)))", "Unmodelled type pattern pid"),
    al_cons("(def f (v) (match v ((: g future) 1) (_ 0)))", "Unmodelled type pattern future"),
    al_cons("(def f (v) (match v ((: g (fn (i64) i64)) 1) (_ 0)))", "Unmodelled type pattern (fn"),
    al_cons("(def (f a) ((v a)) -> i64 (match v ((: x a) 1) (_ 0)))", "Match error: type pattern cannot test a"),
    al_cons("(def f (v) (match v ((: x NoSuchType) 1) (_ 0)))", "Match error: type pattern cannot test nosuchtype"),
    al_cons("(type P (i64 p (> p 0))) (def f (v) (match v ((: x P) 1) (_ 0)))", "Unmodelled type pattern p"),
    al_cons("(type R (record (:a i64))) (def f (v) (match v ((: x R) 1) (_ 0)))", "Unmodelled type pattern r"),
    al_cons("(def f (v) (match v ((record (a x)) 1) (_ 0)))", "Match error: record pattern key must be a keyword symbol, got a"),
    al_cons("(def f (v) (match v ((record (:a x) (:a y)) 1) (_ 0)))", "Match error: duplicate record pattern key :a"),
    al_cons("(def f (v) (match v ((record (:a x y z q)) 1) (_ 0)))", "Match error: malformed record field pattern (:a x y z q)"),
    al_cons("(def f (v) (match v ((record (:a :opt (cons x y) 1)) 1) (_ 0)))", "needs a binder or _ (a refutable pattern cannot follow a default)"),
    al_cons("(def f (v) (match v ((record (:t)) 1) (_ 0)))", "Match error: record pattern pun (:t) cannot bind t; write (:t name)"),
    al_cons("(def f (v) (match v ((or (record (:a :opt x 1)) (record (:b x))) 1) (_ 0)))", "defaults are not allowed inside an or pattern"),
    al_cons("(def f (v) (match v ((record &open (:a x)) 1) (_ 0)))", "Match error: &open must end a record pattern"),
    al_cons("(def f (v) (match v ((: x) 1) (_ 0)))", "Match error: type pattern expects (: pattern type), got (: x)"),
    al_cons("(def f (a) (if-some (1 a) 1 0))", "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols"),
    al_cons("(def f (a) (if-some (x a) 1 0 2))", "if-some: expected at most 1 else expression"),
    al_cons("(def f (a) (if-match x a))", "if-match: expected (if-match pattern expr then [else])"),
    al_cons("(def f (a) (when-match x))", "when-match: expected (when-match pattern expr body ...)"),
    al_cons("(def f (m) (match m ((record (:a x) (:b :opt y x)) 1) (_ 0)))", "a default names x"),
    al_cons("(def f (a) (let ((__xt18a_g0_0 a)) 1))", "Reserved extractor name")
  );
}

/// Every extraction negative is rejected with its expected message; returns `(cons ok count-or-detail)`.
// local
[[nodiscard]] AlVal xal_st_t18a_rejects(auto cases, int64_t n) {
  if (al_is_null(cases)) {
    return al_cons(true, n);
  } else {
    const auto pr = xal_parse_lisp(al_head(al_head(cases)));
    if (al_is_null(al_head(pr))) {
      return al_cons(nullptr, al_cat("unparsable negative: ", al_head(al_head(cases))));
    } else {
      const auto [ok, msg, _dc, _lc] = xal_translate_program(al_tail(pr), "T18aReject");
      if (al_truthy(ok)) {
        return al_cons(nullptr, al_cat("accepted: ", al_head(al_head(cases))));
      } else if (!(al_truthy(xal_str_contains_p(msg, al_tail(al_head(cases)))))) {
        return al_cons(nullptr, al_cat("wrong reason (", msg, ") for: ", al_head(al_head(cases))));
      } else {
        return xal_st_t18a_rejects(al_tail(cases), al_fx_add(n, int64_t{1}));
      }
    }
  }
}

/// Write each kernel negative as its own Lean file; returns `(cons jobs keys)`.
// local
// effects: !fs
[[nodiscard]] AlVal xal_st_t18a_write_negs(auto negs, std::string code, std::string tmp_dir, int64_t i, auto jobs, auto keys) {
  if (al_is_null(negs)) {
    return al_cons(al_reverse(jobs), al_reverse(keys));
  } else {
    const auto key = al_cat("t18a_neg_", al_str(i));
    const auto p = al_cat(tmp_dir, "/", key, ".lean");
    (void)(al_write_file(p, xal_st_t15_insert(code, "T18aTest", al_head(negs))));
    return xal_st_t18a_write_negs(
      al_tail(negs),
      code,
      tmp_dir,
      al_fx_add(i, int64_t{1}),
      al_cons(al_list(key, p), jobs),
      al_cons(al_cons(key, p), keys)
    );
  }
}

/// Prepares the Wave-T18A suite: extraction-time rejections, the positive file and one file per kernel negative.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_t18a(auto lean_bin, auto tmp_dir, auto use_pre) {
  const auto rj = xal_st_t18a_rejects(xal_st_t18a_extract_negs(), int64_t{0});
  const auto pres = xal_parse_lisp(xal_st_t18a_src());
  if (al_is_null(al_head(rj))) {
    return std::vector<AlVal>{al_sym("done"), nullptr, al_tail(rj)};
  } else if (al_is_null(al_head(pres))) {
    return std::vector<AlVal>{al_sym("done"), nullptr, al_tail(pres)};
  } else if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto [ok, code, dcnt, _lcnt] = xal_translate_program_opts(al_tail(pres), "T18aTest", use_pre);
    if (al_is_null(ok)) {
      return std::vector<AlVal>{
        al_sym("done"),
        nullptr,
        al_cat("T18A positive suite failed to extract: ", code),
      };
    } else {
      const auto p = al_cat(tmp_dir, "/t18a_patterns.lean");
      const auto full = xal_st_t15_insert(code, "T18aTest", xal_st_t18a_pos_thms());
      const auto has_model = al_and(
        xal_str_contains_p(code, "aIsFix61 __xal_m"),
        [&]() -> AlVal {
          return al_and(
            xal_str_contains_p(code, "aMapHasB __xal_m (AVal.sym \":timeout\")"),
            [&]() -> AlVal {
              return al_and(
                xal_str_contains_p(code, "if aIsErr __xal_t18d0 then __xal_t18d0 else"),
                [&]() -> AlVal {
                  return al_and(
                    xal_str_contains_p(code, "(AVal.err \"Match failure\")"),
                    [&]() -> AlVal {
                      return xal_str_contains_p(code, "aMapLenN __xal_m =");
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(full, "sorry"))));
      const auto nr = [&]() -> AlVal {
        (void)(al_write_file(p, full));
        return xal_st_t18a_write_negs(
          xal_st_t18a_neg_thms(),
          code,
          al_narrow<std::string>(tmp_dir),
          int64_t{0},
          nullptr,
          nullptr
        );
      }();
      return std::vector<AlVal>{
        al_sym("run"),
        al_cons(al_list("t18a_patterns", p), al_head(nr)),
        std::vector<AlVal>{p, dcnt, al_tail(rj), no_sorry_src, has_model, al_tail(nr)},
      };
    }
  }
}

/// True when every kernel negative was refuted: non-zero exit with `simp` reducing the false claim to `False`.
// local
// effects: !exec
[[nodiscard]] AlVal xal_st_t18a_refuted_p(auto lean_bin, auto tmp_dir, auto res_map, auto keys, auto use_pre) {
  if (al_is_null(keys)) {
    return true;
  } else {
    const auto ex = xal_st_get_lean_res(
      lean_bin,
      tmp_dir,
      res_map,
      al_head(al_head(keys)),
      al_tail(al_head(keys)),
      use_pre
    );
    const auto both = al_cat(al_nth(int64_t{1}, ex), "\n", al_nth(int64_t{2}, ex));
    return al_and(
      (!(al_nth(int64_t{0}, ex) == int64_t{0})),
      [&]() -> AlVal {
        return al_and(
          xal_str_contains_p(both, "unsolved goals"),
          [&]() -> AlVal {
            return al_and(
              xal_str_contains_p(both, "⊢ False"),
              [&]() -> AlVal {
                return al_and(
                  (!(al_truthy(xal_str_contains_p(both, "sorry")))),
                  [&]() -> AlVal {
                    return xal_st_t18a_refuted_p(lean_bin, tmp_dir, res_map, al_tail(keys), use_pre);
                  }
                );
              }
            );
          }
        );
      }
    );
  }
}

/// Checks the live Lean results for the Wave-T18A suite.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_t18a(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("t18a-patterns-lean4");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("t18a-patterns-lean4", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto ex = xal_st_get_lean_res(
      lean_bin,
      tmp_dir,
      res_map,
      "t18a_patterns",
      al_at_c<0>(st),
      use_pre
    );
    const auto out = al_nth(int64_t{1}, ex);
    const auto err = al_nth(int64_t{2}, ex);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
    const auto no_warn = xal_st_no_warn_p(out, err);
    const auto kern_ok = xal_st_t18a_refuted_p(lean_bin, tmp_dir, res_map, al_at_c<5>(st), use_pre);
    const auto pass = al_and(
      (al_nth(int64_t{0}, ex) == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          al_at_c<3>(st),
          [&]() -> AlVal {
            return al_and(
              no_sorry_ax,
              [&]() -> AlVal {
                return al_and(
                  no_warn,
                  [&]() -> AlVal {
                    return al_and(al_at_c<4>(st), [&]() -> AlVal { return kern_ok; });
                  }
                );
              }
            );
          }
        );
      }
    );
    return xal_st_report(
      "t18a-patterns-lean4",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 sorryAx=0 warnings=0 defuns=", al_str(al_at_c<1>(st)), " positive_theorems=", al_str(xal_st_t18a_pos_count()), " kernel_refuted=", al_str(xal_proper_list_len(al_at_c<5>(st))), " extract_rejected=", al_str(al_at_c<2>(st))); }, [&]() { return al_cat("rc=", al_str(al_nth(int64_t{0}, ex)), " warn_ok=", (al_truthy(no_warn) ? "t" : "nil"), " has_model=", (al_truthy(al_at_c<4>(st)) ? "t" : "nil"), " kernel_refuted=", (al_truthy(kern_ok) ? "t" : "nil"), " err=", err, " out=", out); })
    );
  }
}

