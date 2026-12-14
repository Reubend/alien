// [Alien pure view (cpp) | 103 fns, 8 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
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

namespace acr_quic_sansio_core {

// export: qso-suite-gcm128, qso-aead-limit-gcm, qso-space-initial, qso-space-handshake, qso-space-1rtt, qsopolicy, make-qsopolicy, qsopolicy-sni, qsopolicy-pins, qsopolicy-kex-policy, qsofacts, make-qsofacts, qsofacts-tls-ver, qsofacts-chain-ok, qsofacts-san-ok, qsofacts-pin-ok, qsofacts-kex-hybrid, qsofacts-alpn, qsofacts-resumed, qsofacts-key-ok, qsotlsstep, make-qsotlsstep, qsotlsstep-tx-crypto-init, qsotlsstep-tx-crypto-hs, qsotlsstep-hs-keys-ready, qsotlsstep-app-keys-ready, qsotlsstep-verified-id-fin, qsotlsstep-alpn, qsotlsstep-tp-init-scid, qsotlsstep-tp-orig-dcid, qsotlsstep-tp-retry-scid, qsotlsstep-tp-max-data, qsotlsstep-tp-max-stream-data, qsotlsstep-tp-max-bidi, qsotlsstep-tp-max-uni, qsotlsstep-tp-reset-token, qsotlsstep-facts, qsoctx, make-qsoctx, qsoctx-session-id, qsoctx-gen, qsoctx-suite-id, qsoctx-aead-limit, qsoctx-rx-ku-epoch, qsoctx-tx-ku-epoch, qsoctx-cur-rx-phase, qsoctx-cur-tx-phase, qsoctx-prev-key-live, qsoctx-scrubbed, qsoctx-opaque-handle, qsoctx-hs-state, qsocandtoken, qsocandtoken-session-id, qsocandtoken-gen, qsocandtoken-prev-rx-epoch, qsocandtoken-next-rx-epoch, qsocandtoken-next-phase, qsocandtoken-trigger-pn, qsocandtoken-valid, qso-init-ctx, qso-rekey-initial!, qso-discard-hs-keys!, qso-ku-retire-prev!, qso-scrub-keys!, qso-slots-live-p, qso-seal-initial, qso-open-initial, qso-seal-hs, qso-open-hs, qso-seal-1rtt, qso-open-1rtt-cur, qso-open-1rtt-prev, qso-open-1rtt-cand, qso-ku-commit-rx-and-respond-tx!, qso-ku-commit-port-epoch!, qso-ku-advance-tx!, qso-ku-advance-tx-port!, qso-hp-mask, qso-verify-retry-tag, qso-compute-retry-tag, qso-tls-step, qso-decode-transport-params, qso1rttkeys, qso1rttkeys-tx-epoch, qso1rttkeys-rx-epoch, qso1rttkeys-wiped, qso-epoch-keys-open, qso-epoch-keys-live-p, qso-epoch-seal-1rtt, qso-epoch-open-1rtt, qso-epoch-seal-1rtt-into, qso-epoch-open-1rtt-into, qso-epoch-open-1rtt-into!, qso-epoch-hp-mask, qso-epoch-hp-mask!, qso-epoch-protect-1rtt-into, qso-epoch-unprotect-1rtt-into, qso-epoch-unprotect-1rtt-into!, qso-epoch-keys-wipe!, qsosrvflight, make-qsosrvflight, qsosrvflight-sh, qsosrvflight-hs-flight, qsosrvflight-init-slot, qsosrvflight-hs-slot, qsosrvflight-app-slot, qsosrvflight-leaf-pin, qsosrvflight-leaf-ed-pub, qso-build-server-flight, qso-srv-seal-1rtt, qso-srv-open-1rtt, qso-srv-ku-advance!

// namespace r = result  (import result)
// namespace c = crypto  (import crypto)
// namespace kem = crypto_mlkem  (import crypto_mlkem)
// namespace tc = acr_tls_crypto  (import acr_tls_crypto)
// namespace pqc = acr_tls_pqc  (import acr_tls_pqc)
// namespace x509 = x509  (import x509)
// namespace xext = x509_ext  (import x509_ext)
// namespace xver = x509_verify  (import x509_verify)
// namespace xpqc = x509_pqc  (import x509_pqc)

/// Per-connection TLS policy passed into qso-tls-step.
struct QsoPolicy {
  std::string sni;
  std::vector<std::string> pins;
  int64_t kex_policy;
};

[[nodiscard]] inline QsoPolicy make_qsopolicy(std::string sni, std::vector<std::string> pins, int64_t kex_policy) {
  return QsoPolicy{std::move(sni), std::move(pins), std::move(kex_policy)};
}

/// Verified TLS 1.3 handshake facts returned on handshake completion.
struct QsoFacts {
  int64_t tls_ver;
  int64_t chain_ok;
  int64_t san_ok;
  int64_t pin_ok;
  int64_t kex_hybrid;
  std::string alpn;
  int64_t resumed;
  int64_t key_ok;
};

[[nodiscard]] inline QsoFacts make_qsofacts(int64_t tls_ver, int64_t chain_ok, int64_t san_ok, int64_t pin_ok, int64_t kex_hybrid, std::string alpn, int64_t resumed, int64_t key_ok) {
  return QsoFacts{std::move(tls_ver), std::move(chain_ok), std::move(san_ok), std::move(pin_ok), std::move(kex_hybrid), std::move(alpn), std::move(resumed), std::move(key_ok)};
}

/// Output of one pure TLS-over-QUIC handshake step including RFC 9000 Section 7.3 CID params.
struct QsoTlsStep {
  std::string tx_crypto_init;
  std::string tx_crypto_hs;
  bool hs_keys_ready;
  bool app_keys_ready;
  bool verified_id_fin;
  std::string alpn;
  std::string tp_init_scid;
  std::string tp_orig_dcid;
  std::string tp_retry_scid;
  int64_t tp_max_data;
  int64_t tp_max_stream_data;
  int64_t tp_max_bidi;
  int64_t tp_max_uni;
  std::string tp_reset_token;
  QsoFacts facts;
};

[[nodiscard]] inline QsoTlsStep make_qsotlsstep(std::string tx_crypto_init, std::string tx_crypto_hs, bool hs_keys_ready, bool app_keys_ready, bool verified_id_fin, std::string alpn, std::string tp_init_scid, std::string tp_orig_dcid, std::string tp_retry_scid, int64_t tp_max_data, int64_t tp_max_stream_data, int64_t tp_max_bidi, int64_t tp_max_uni, std::string tp_reset_token, QsoFacts facts) {
  return QsoTlsStep{std::move(tx_crypto_init), std::move(tx_crypto_hs), std::move(hs_keys_ready), std::move(app_keys_ready), std::move(verified_id_fin), std::move(alpn), std::move(tp_init_scid), std::move(tp_orig_dcid), std::move(tp_retry_scid), std::move(tp_max_data), std::move(tp_max_stream_data), std::move(tp_max_bidi), std::move(tp_max_uni), std::move(tp_reset_token), std::move(facts)};
}

/// Pure sans-I/O QUIC crypto context; post-handshake opaque-handle holds ONE 128-byte SecretSlot
/// (cur_tx_sec[32] || cur_rx_sec[32] || prev_rx_sec[32] || tx_hp[16] || rx_hp[16]) and hs-state == "".
struct QsoCtx {
  int64_t session_id;
  int64_t gen;
  int64_t suite_id;
  int64_t aead_limit;
  int64_t rx_ku_epoch;
  int64_t tx_ku_epoch;
  int64_t cur_rx_phase;
  int64_t cur_tx_phase;
  bool prev_key_live;
  bool scrubbed;
  int64_t opaque_handle;
  std::string hs_state;
};

[[nodiscard]] inline QsoCtx make_qsoctx(int64_t session_id, int64_t gen, int64_t suite_id, int64_t aead_limit, int64_t rx_ku_epoch, int64_t tx_ku_epoch, int64_t cur_rx_phase, int64_t cur_tx_phase, bool prev_key_live, bool scrubbed, int64_t opaque_handle, std::string hs_state) {
  return QsoCtx{std::move(session_id), std::move(gen), std::move(suite_id), std::move(aead_limit), std::move(rx_ku_epoch), std::move(tx_ku_epoch), std::move(cur_rx_phase), std::move(cur_tx_phase), std::move(prev_key_live), std::move(scrubbed), std::move(opaque_handle), std::move(hs_state)};
}

/// Authenticated candidate KeyUpdate token minted ONLY on successful qso-open-1rtt-cand AEAD open.
struct QsoCandToken {
  int64_t session_id;
  int64_t gen;
  int64_t prev_rx_epoch;
  int64_t next_rx_epoch;
  int64_t next_phase;
  int64_t trigger_pn;
  bool valid;
};

[[nodiscard]] inline QsoCandToken make_qsocandtoken(int64_t session_id, int64_t gen, int64_t prev_rx_epoch, int64_t next_rx_epoch, int64_t next_phase, int64_t trigger_pn, bool valid) {
  return QsoCandToken{std::move(session_id), std::move(gen), std::move(prev_rx_epoch), std::move(next_rx_epoch), std::move(next_phase), std::move(trigger_pn), std::move(valid)};
}

/// Deterministic RFC 9001 server flight bundle for self-tests and loopback interop.
struct QsoSrvFlight {
  std::string sh;
  std::string hs_flight;
  int64_t init_slot;
  int64_t hs_slot;
  int64_t app_slot;
  std::string leaf_pin;
  std::string leaf_ed_pub;
};

[[nodiscard]] inline QsoSrvFlight make_qsosrvflight(std::string sh, std::string hs_flight, int64_t init_slot, int64_t hs_slot, int64_t app_slot, std::string leaf_pin, std::string leaf_ed_pub) {
  return QsoSrvFlight{std::move(sh), std::move(hs_flight), std::move(init_slot), std::move(hs_slot), std::move(app_slot), std::move(leaf_pin), std::move(leaf_ed_pub)};
}

/// Cached per-epoch 1-RTT SecretSlot key set (persistent TX/RX AES-128-GCM key slots, pre-decoded IVs, HP slots,
/// and packed 44-byte `key(16) || iv(12) || hp(16)` bundles for single-call zero-allocation 1-RTT packet protection).
struct Qso1RttKeys {
  int64_t tx_epoch;
  int64_t rx_epoch;
  int64_t tx_key_sl;
  std::string tx_iv;
  int64_t tx_w0;
  int64_t tx_w1;
  int64_t tx_w2;
  int64_t rx_key_sl;
  std::string rx_iv;
  int64_t rx_w0;
  int64_t rx_w1;
  int64_t rx_w2;
  int64_t tx_hp_sl;
  int64_t rx_hp_sl;
  int64_t tx_quic_sl;
  int64_t rx_quic_sl;
  bool wiped;
};

[[nodiscard]] inline Qso1RttKeys make_qso1rttkeys(int64_t tx_epoch, int64_t rx_epoch, int64_t tx_key_sl, std::string tx_iv, int64_t tx_w0, int64_t tx_w1, int64_t tx_w2, int64_t rx_key_sl, std::string rx_iv, int64_t rx_w0, int64_t rx_w1, int64_t rx_w2, int64_t tx_hp_sl, int64_t rx_hp_sl, int64_t tx_quic_sl, int64_t rx_quic_sl, bool wiped) {
  return Qso1RttKeys{std::move(tx_epoch), std::move(rx_epoch), std::move(tx_key_sl), std::move(tx_iv), std::move(tx_w0), std::move(tx_w1), std::move(tx_w2), std::move(rx_key_sl), std::move(rx_iv), std::move(rx_w0), std::move(rx_w1), std::move(rx_w2), std::move(tx_hp_sl), std::move(rx_hp_sl), std::move(tx_quic_sl), std::move(rx_quic_sl), std::move(wiped)};
}

/// Decoded non-secret handshake state (ALL secret keys live exclusively in SecretSlot handles;
/// wrapped-fkc is AEAD-sealed under wrap-sl so zero plaintext secrets reside in hs-state).
struct HsState {
  int64_t stage;
  int64_t init_sl;
  int64_t hs_sl;
  int64_t wrap_sl;
  int64_t hs_sec_sl;
  std::string client_scid;
  std::string orig_dcid;
  std::string transcript;
  std::string hs_buf;
  std::string wrapped_fkc;
};

[[nodiscard]] inline HsState make_hsstate(int64_t stage, int64_t init_sl, int64_t hs_sl, int64_t wrap_sl, int64_t hs_sec_sl, std::string client_scid, std::string orig_dcid, std::string transcript, std::string hs_buf, std::string wrapped_fkc) {
  return HsState{std::move(stage), std::move(init_sl), std::move(hs_sl), std::move(wrap_sl), std::move(hs_sec_sl), std::move(client_scid), std::move(orig_dcid), std::move(transcript), std::move(hs_buf), std::move(wrapped_fkc)};
}

struct QsoPolicy;
struct QsoFacts;
struct QsoTlsStep;
struct QsoCtx;
struct QsoCandToken;
struct QsoSrvFlight;
struct Qso1RttKeys;
struct HsState;
[[nodiscard]] std::string zbytes_loop(Strbuf sb, int64_t n);
[[nodiscard]] bool app_1rtt_ready_p(QsoCtx cr);
[[nodiscard]] r::Result<QsoCtx, std::string> qso_ku_advance_tx_bang(QsoCtx cr);

/// TLS_AES_128_GCM_SHA256 (0x1301).
[[nodiscard]] int64_t qso_suite_gcm128() {
  return int64_t{4865};
}

/// RFC 9001 Section 6.6 AEAD confidentiality packet limit for AES-GCM (2^23).
[[nodiscard]] int64_t qso_aead_limit_gcm() {
  return int64_t{8388608};
}

/// Packet number spaces matching os_net_quic_access.
[[nodiscard]] int64_t qso_space_initial() {
  return int64_t{0};
}

/// Handshake packet number space.
[[nodiscard]] int64_t qso_space_handshake() {
  return int64_t{1};
}

/// 1-RTT application packet number space.
[[nodiscard]] int64_t qso_space_1rtt() {
  return int64_t{2};
}

/// Hard DoS limits for sans-I/O QUIC handshake buffering.
// local
[[nodiscard]] int64_t max_hs_buf() {
  return int64_t{16384};
}

// local
[[nodiscard]] int64_t max_transcript() {
  return int64_t{24576};
}

/// Wipe a SecretSlot handle if positive and live.
// local
[[nodiscard]] bool wipe_sl(int64_t h) {
  if ((h > int64_t{0}) && al_truthy(secret_slot_live_p(h))) {
    return al_truthy(secret_slot_wipe_bang(h));
  } else {
    return false;
  }
}

/// Big-endian 16-bit encoding.
// local
[[nodiscard]] std::string u16be(int64_t v) {
  return al_cat(al_bytes_byte((al_shr(v, int64_t{8}) & int64_t{255})), al_bytes_byte((v & int64_t{255})));
}

/// Big-endian 24-bit encoding.
// local
[[nodiscard]] std::string u24be(int64_t v) {
  return al_cat(al_bytes_byte((al_shr(v, int64_t{16}) & int64_t{255})), al_bytes_byte((al_shr(v, int64_t{8}) & int64_t{255})), al_bytes_byte((v & int64_t{255})));
}

/// Read big-endian 16-bit integer at s[p..p+2).
// local
[[nodiscard]] int64_t rd16(std::string s, int64_t p) {
  return bytes_u16be_at(s, p);
}

/// Read big-endian 24-bit integer at s[p..p+3).
// local
[[nodiscard]] int64_t rd24(std::string s, int64_t p) {
  return (al_shl(bytes_u16be_at(s, p), int64_t{8}) | al_at(s, al_fx_add(p, int64_t{2})));
}

/// Encode QUIC VLQ integer (RFC 9000 Section 16).
// local
[[nodiscard]] std::string enc_vlq(int64_t v) {
  if (v < int64_t{64}) {
    return al_bytes_byte(v);
  } else if (v < int64_t{16384}) {
    return u16be((int64_t{16384} | v));
  } else if (v < int64_t{1073741824}) {
    return al_cat(u16be((int64_t{32768} | al_shr(v, int64_t{16}))), u16be((v & int64_t{65535})));
  } else {
    return al_cat(u16be((int64_t{49152} | al_shr(v, int64_t{48}))), u16be((al_shr(v, int64_t{32}) & int64_t{65535})), u16be((al_shr(v, int64_t{16}) & int64_t{65535})), u16be((v & int64_t{65535})));
  }
}

/// Decode one QUIC VLQ integer at s[p..end), returning (val . next-p) or nil.
// local
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> dec_vlq(std::string s, int64_t p, int64_t end) {
  if (p >= end) {
    return std::nullopt;
  } else {
    const auto b0 = al_at(s, p);
    const auto k = al_shr(b0, int64_t{6});
    const auto xar_case_k = k;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return al_cons((b0 & int64_t{63}), al_fx_add(p, int64_t{1}));
        }
        case int64_t{1}:
        {
          if (al_fx_add(p, int64_t{2}) > end) {
            return std::nullopt;
          } else {
            return al_cons((al_shl((b0 & int64_t{63}), int64_t{8}) | al_at(s, al_fx_add(p, int64_t{1}))), al_fx_add(p, int64_t{2}));
          }
        }
        case int64_t{2}:
        {
          if (al_fx_add(p, int64_t{4}) > end) {
            return std::nullopt;
          } else {
            return al_cons((al_shl((b0 & int64_t{63}), int64_t{24}) | (al_shl(al_at(s, al_fx_add(p, int64_t{1})), int64_t{16}) | bytes_u16be_at(s, al_fx_add(p, int64_t{2})))), al_fx_add(p, int64_t{4}));
          }
        }
        default: break;
      }
    }
    if (al_fx_add(p, int64_t{8}) > end) {
      return std::nullopt;
    } else {
      const auto hi = (al_shl((b0 & int64_t{63}), int64_t{24}) | (al_shl(al_at(s, al_fx_add(p, int64_t{1})), int64_t{16}) | bytes_u16be_at(s, al_fx_add(p, int64_t{2}))));
      const auto lo = bytes_u32be_at(s, al_fx_add(p, int64_t{4}));
      if (hi > int64_t{268435455}) {
        return std::nullopt;
      } else {
        return al_cons((al_shl(hi, int64_t{32}) | lo), al_fx_add(p, int64_t{8}));
      }
    }
  }
}

/// Length-prefixed 16-bit TLS vector.
// local
[[nodiscard]] std::string vec16(std::string s) {
  return al_cat(u16be(al_len(s)), s);
}

/// Length-prefixed 24-bit TLS vector.
// local
[[nodiscard]] std::string vec24(std::string s) {
  return al_cat(u24be(al_len(s)), s);
}

/// TLS extension (type u16, len u16, body).
// local
[[nodiscard]] std::string tls_ext(int64_t etype, std::string body) {
  return al_cat(u16be(etype), vec16(body));
}

/// Wrap a TLS handshake message (type u8, len u24, body).
// local
[[nodiscard]] std::string hs_wrap(int64_t mt, std::string body) {
  return al_cat(al_bytes_byte(mt), vec24(body));
}

/// Decode known-valid constant hex string.
// local
[[nodiscard]] std::string hx(std::string s) {
  (void)(c::hex_decode(s));
  if (false) {
    return b;
  }
  if (false) {
    return "";
  }
  return {};
}

/// Produce n zero bytes.
// local
[[nodiscard]] std::string zbytes(int64_t n) {
  return zbytes_loop(strbuf_new(n), n);
}

/// Append n zero bytes into sb.
// local
// !unique: sb: !strbuf
[[nodiscard]] std::string zbytes_loop(Strbuf sb, int64_t n) {
  if (n <= int64_t{0}) {
    return strbuf_to_str(sb);
  } else {
    return zbytes_loop(strbuf_push_byte_bang(sb, int64_t{0}), al_fx_sub(n, int64_t{1}));
  }
}

/// RFC 8446 / 9001 HkdfLabel wire encoding (length u16 || "tls13 " + label || context).
// local
[[nodiscard]] std::string hkdf_label_info(int64_t out_len, std::string label, std::string ctx) {
  const auto full = al_cat("tls13 ", label);
  return al_cat(u16be(out_len), al_bytes_byte(al_len(full)), full, al_bytes_byte(al_len(ctx)), ctx);
}

/// Pre-encoded RFC 9001 HkdfLabel byte strings for hot packet-protection and KeyUpdate paths.
// local
[[nodiscard]] std::string hkdf_quic_key() {
  return hx("00100e746c7331332071756963206b657900");
}

// local
[[nodiscard]] std::string hkdf_quic_iv() {
  return hx("000c0d746c733133207175696320697600");
}

// local
[[nodiscard]] std::string hkdf_quic_hp() {
  return hx("00100d746c733133207175696320687000");
}

// local
[[nodiscard]] std::string hkdf_quic_ku() {
  return hx("00200d746c7331332071756963206b7500");
}

/// Byte-swap an unsigned 32-bit integer (little-endian <-> big-endian) without branching.
// local
[[nodiscard]] int64_t bswap32(int64_t x) {
  return (al_shl((x & int64_t{255}), int64_t{24}) | (al_shl((al_shr(x, int64_t{8}) & int64_t{255}), int64_t{16}) | (al_shl((al_shr(x, int64_t{16}) & int64_t{255}), int64_t{8}) | (al_shr(x, int64_t{24}) & int64_t{255}))));
}

/// XOR 12-byte base IV with 64-bit big-endian packet number pn (RFC 9001 Section 5.3; 3x u32 CT-verified).
// local
[[nodiscard]] std::string pn_nonce(std::string iv, int64_t pn) {
  const Strbuf sb = strbuf_new(int64_t{12}); // !unique
  const Strbuf sb_2 = strbuf_push_u32_bang(sb, al_bytes_u32_at(iv, int64_t{0})); // !unique
  const Strbuf sb_3 = strbuf_push_u32_bang(
    sb_2,
    (al_bytes_u32_at(iv, int64_t{4}) ^ bswap32((al_shr(pn, int64_t{32}) & int64_t{4294967295LL})))
  ); // !unique
  return strbuf_to_str(
    strbuf_push_u32_bang(
      sb_3,
      (al_bytes_u32_at(iv, int64_t{8}) ^ bswap32((pn & int64_t{4294967295LL})))
    )
  );
}

/// Derive RFC 9001 Section 5.2 Initial secrets (client_in[32] || server_in[32]) into ONE 64 B SecretSlot.
// local
[[nodiscard]] int64_t derive_initial_pair_slot(std::string odcid) {
  const auto salt = hx("38762cf7f55934b34d179ae6a4c80cadccbb7f0a");
  const auto init_prk = secret_slot_from_bytes(c::hkdf_extract(salt, odcid));
  const auto c_sl = secret_slot_hkdf_expand(
    int64_t{1},
    init_prk,
    hkdf_label_info(int64_t{32}, "client in", ""),
    int64_t{32}
  );
  const auto s_sl = secret_slot_hkdf_expand(
    int64_t{1},
    init_prk,
    hkdf_label_info(int64_t{32}, "server in", ""),
    int64_t{32}
  );
  const auto pair_sl = secret_slot_concat(c_sl, s_sl);
  [[maybe_unused]] const auto _w1 = wipe_sl(init_prk);
  [[maybe_unused]] const auto _w2 = wipe_sl(c_sl);
  [[maybe_unused]] const auto _w3 = wipe_sl(s_sl);
  return pair_sl;
}

/// Pack 4 post-handshake 1-RTT secrets (cur_tx[32] || cur_rx[32] || tx_hp[16] || rx_hp[16])
/// into ONE 96-byte SecretSlot (exact SecretSlot payload capacity), wiping concat intermediates.
// local
[[nodiscard]] int64_t pack_1rtt_96(int64_t tx_sl, int64_t rx_sl, int64_t tx_hp, int64_t rx_hp) {
  const auto ab = secret_slot_concat(tx_sl, rx_sl);
  const auto cd = secret_slot_concat(tx_hp, rx_hp);
  const auto all = secret_slot_concat(ab, cd);
  [[maybe_unused]] const auto _w1 = wipe_sl(ab);
  [[maybe_unused]] const auto _w2 = wipe_sl(cd);
  return all;
}

/// Seal one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h.
// local
[[nodiscard]] std::optional<std::string> seal_from_sec_slice(int64_t slot_h, int64_t off, int64_t pn, std::string hdr, std::string pt) {
  if ((slot_h <= int64_t{0}) || (!al_truthy(secret_slot_live_p(slot_h))) || (pn < int64_t{0})) {
    return std::nullopt;
  } else {
    const auto sec = secret_slot_slice(slot_h, off, int64_t{32});
    const auto ks = secret_slot_hkdf_expand(int64_t{1}, sec, hkdf_quic_key(), int64_t{16});
    const auto iv = secret_slot_hkdf_iv12(int64_t{1}, sec, hkdf_quic_iv());
    const auto ct = secret_slot_aead_seal(int64_t{1}, ks, pn_nonce(iv, pn), hdr, pt);
    [[maybe_unused]] const auto _w1 = wipe_sl(ks);
    [[maybe_unused]] const auto _w2 = wipe_sl(sec);
    return ct;
  }
}

/// Open one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h.
// local
[[nodiscard]] std::optional<std::string> open_from_sec_slice(int64_t slot_h, int64_t off, int64_t pn, std::string hdr, std::string ct) {
  if ((slot_h <= int64_t{0}) ||
    (!al_truthy(secret_slot_live_p(slot_h))) ||
    (pn < int64_t{0}) ||
    (al_len(ct) < int64_t{16})) {
    return std::nullopt;
  } else {
    const auto sec = secret_slot_slice(slot_h, off, int64_t{32});
    const auto ks = secret_slot_hkdf_expand(int64_t{1}, sec, hkdf_quic_key(), int64_t{16});
    const auto iv = secret_slot_hkdf_iv12(int64_t{1}, sec, hkdf_quic_iv());
    const auto pt = secret_slot_aead_open(int64_t{1}, ks, pn_nonce(iv, pn), hdr, ct);
    [[maybe_unused]] const auto _w1 = wipe_sl(ks);
    [[maybe_unused]] const auto _w2 = wipe_sl(sec);
    return pt;
  }
}

/// Compute 5-byte AES-128-ECB HP mask from 32-byte traffic secret at [off..off+32) inside slot-h.
// local
[[nodiscard]] std::optional<std::string> hp_from_sec_slice(int64_t slot_h, int64_t off, std::string sample16) {
  if ((slot_h <= int64_t{0}) ||
    (!al_truthy(secret_slot_live_p(slot_h))) ||
    (!(al_len(sample16) == int64_t{16}))) {
    return std::nullopt;
  } else {
    const auto sec = secret_slot_slice(slot_h, off, int64_t{32});
    const auto hps = secret_slot_hkdf_expand(int64_t{1}, sec, hkdf_quic_hp(), int64_t{16});
    const auto blk = secret_slot_aes128_ecb(hps, sample16);
    [[maybe_unused]] const auto _w1 = wipe_sl(hps);
    [[maybe_unused]] const auto _w2 = wipe_sl(sec);
    return al_sub(blk, int64_t{0}, int64_t{5});
  }
}

/// XOR 3 pre-decoded little-endian u32 IV words with 64-bit big-endian packet number pn.
// local
[[nodiscard]] std::string pn_nonce_w(int64_t w0, int64_t w1, int64_t w2, int64_t pn) {
  const Strbuf sb = strbuf_new(int64_t{12}); // !unique
  const Strbuf sb_2 = strbuf_push_u32_bang(sb, w0); // !unique
  const Strbuf sb_3 = strbuf_push_u32_bang(
    sb_2,
    (w1 ^ bswap32((al_shr(pn, int64_t{32}) & int64_t{4294967295LL})))
  ); // !unique
  return strbuf_to_str(strbuf_push_u32_bang(sb_3, (w2 ^ bswap32((pn & int64_t{4294967295LL})))));
}

/// XOR 12-byte base IV with 64-bit big-endian packet number pn using fast 1-call bytes-patch-u32 when pn < 2^32.
// local
[[nodiscard]] std::string pn_nonce_fast(std::string iv, int64_t w0, int64_t w1, int64_t w2, int64_t pn) {
  if (al_shr(pn, int64_t{32}) == int64_t{0}) {
    return bytes_patch_u32(iv, int64_t{8}, (w2 ^ bswap32(pn)));
  } else {
    return pn_nonce_w(w0, w1, w2, pn);
  }
}

/// Pack `key(16) || iv(12) || hp(16)` into one 44-byte SecretSlot without copying secret bytes onto the GC heap.
// local
[[nodiscard]] int64_t pack_quic_44(int64_t ks, int64_t sec, int64_t hp) {
  const auto iv_sl = secret_slot_hkdf_expand(int64_t{1}, sec, hkdf_quic_iv(), int64_t{12});
  const auto kiv = secret_slot_concat(ks, iv_sl);
  const auto all = secret_slot_concat(kiv, hp);
  [[maybe_unused]] const auto _w1 = wipe_sl(iv_sl);
  [[maybe_unused]] const auto _w2 = wipe_sl(kiv);
  return all;
}

/// Derive a persistent per-epoch Qso1RttKeys cache from an established 1-RTT QsoCtx.
[[nodiscard]] r::Result<Qso1RttKeys, std::string> qso_epoch_keys_open(QsoCtx cr) {
  if (!app_1rtt_ready_p(cr)) {
    return r::err("ERR_STATE");
  } else {
    const auto sl = cr.opaque_handle;
    const auto tx_sec = secret_slot_slice(sl, int64_t{0}, int64_t{32});
    const auto rx_sec = secret_slot_slice(sl, int64_t{32}, int64_t{32});
    const auto tx_ks = secret_slot_hkdf_expand(int64_t{1}, tx_sec, hkdf_quic_key(), int64_t{16});
    const auto tx_iv = secret_slot_hkdf_iv12(int64_t{1}, tx_sec, hkdf_quic_iv());
    const auto rx_ks = secret_slot_hkdf_expand(int64_t{1}, rx_sec, hkdf_quic_key(), int64_t{16});
    const auto rx_iv = secret_slot_hkdf_iv12(int64_t{1}, rx_sec, hkdf_quic_iv());
    const auto tx_hp = secret_slot_slice(sl, int64_t{64}, int64_t{16});
    const auto rx_hp = secret_slot_slice(sl, int64_t{80}, int64_t{16});
    const auto tx_qsl = pack_quic_44(tx_ks, tx_sec, tx_hp);
    const auto rx_qsl = pack_quic_44(rx_ks, rx_sec, rx_hp);
    [[maybe_unused]] const auto _w1 = wipe_sl(tx_sec);
    [[maybe_unused]] const auto _w2 = wipe_sl(rx_sec);
    return r::ok(
      make_qso1rttkeys(
        cr.tx_ku_epoch,
        cr.rx_ku_epoch,
        tx_ks,
        tx_iv,
        al_bytes_u32_at(tx_iv, int64_t{0}),
        al_bytes_u32_at(tx_iv, int64_t{4}),
        al_bytes_u32_at(tx_iv, int64_t{8}),
        rx_ks,
        rx_iv,
        al_bytes_u32_at(rx_iv, int64_t{0}),
        al_bytes_u32_at(rx_iv, int64_t{4}),
        al_bytes_u32_at(rx_iv, int64_t{8}),
        tx_hp,
        rx_hp,
        tx_qsl,
        rx_qsl,
        nullptr
      )
    );
  }
}

/// True iff every SecretSlot inside Qso1RttKeys k is live and unwiped.
[[nodiscard]] bool qso_epoch_keys_live_p(Qso1RttKeys k) {
  return ((!al_truthy(k.wiped)) &&
    (k.tx_key_sl > int64_t{0}) &&
    al_truthy(secret_slot_live_p(k.tx_key_sl)) &&
    (k.rx_key_sl > int64_t{0}) &&
    al_truthy(secret_slot_live_p(k.rx_key_sl)) &&
    (k.tx_hp_sl > int64_t{0}) &&
    al_truthy(secret_slot_live_p(k.tx_hp_sl)) &&
    (k.rx_hp_sl > int64_t{0}) &&
    al_truthy(secret_slot_live_p(k.rx_hp_sl)) &&
    (k.tx_quic_sl > int64_t{0}) &&
    al_truthy(secret_slot_live_p(k.tx_quic_sl)) &&
    (k.rx_quic_sl > int64_t{0}) &&
    al_truthy(secret_slot_live_p(k.rx_quic_sl)));
}

/// Seal a 1-RTT packet using cached TX AES-128-GCM key slot (zero per-packet HKDF/slot churn).
[[nodiscard]] r::Result<std::string, std::string> qso_epoch_seal_1rtt(Qso1RttKeys k, int64_t pn, std::string hdr, std::string pt) {
  const auto ks = k.tx_key_sl;
  if (al_truthy(k.wiped) ||
    (ks <= int64_t{0}) ||
    (!al_truthy(secret_slot_live_p(ks))) ||
    (pn < int64_t{0})) {
    return r::err("ERR_STATE");
  } else {
    return r::ok(
      secret_slot_aead_seal(
        int64_t{1},
        ks,
        pn_nonce_w(k.tx_w0, k.tx_w1, k.tx_w2, pn),
        hdr,
        pt
      )
    );
  }
}

/// Open a 1-RTT packet using cached RX AES-128-GCM key slot (zero per-packet HKDF/slot churn).
[[nodiscard]] r::Result<std::string, std::string> qso_epoch_open_1rtt(Qso1RttKeys k, int64_t pn, std::string hdr, std::string ct) {
  const auto ks = k.rx_key_sl;
  if (al_truthy(k.wiped) ||
    (ks <= int64_t{0}) ||
    (!al_truthy(secret_slot_live_p(ks))) ||
    (pn < int64_t{0}) ||
    (al_len(ct) < int64_t{16})) {
    return r::err("ERR_STATE");
  } else {
    const auto pt = secret_slot_aead_open(
      int64_t{1},
      ks,
      pn_nonce_w(k.rx_w0, k.rx_w1, k.rx_w2, pn),
      hdr,
      ct
    );
    if (al_is_null(pt)) {
      return r::err("ERR_PROTO");
    } else {
      return r::ok(pt);
    }
  }
}

/// Zero-allocation FBIP 1-RTT seal directly into !u8-vec dst from &u8-vec pt[0..pt-len).
/// secret-slot-aead-seal-into validates handle generation atomically under the slot lock.
// !unique: dst: !u8-vec, -> !u8-vec
[[nodiscard]] std::vector<uint8_t> qso_epoch_seal_1rtt_into(std::vector<uint8_t> dst, Qso1RttKeys k, int64_t pn, std::string hdr, const std::vector<uint8_t>& pt, int64_t pt_len) {
  const auto ks = k.tx_key_sl;
  if (al_truthy(k.wiped) || (ks <= int64_t{0}) || (pn < int64_t{0})) {
    throw std::runtime_error(al_str("qso: wiped or invalid 1-RTT epoch key"));
  } else {
    return secret_slot_aead_seal_into(
      dst,
      int64_t{1},
      ks,
      pn_nonce_fast(k.tx_iv, k.tx_w0, k.tx_w1, k.tx_w2, pn),
      hdr,
      pt,
      pt_len
    );
  }
}

/// Zero-allocation FBIP 1-RTT open directly into !u8-vec dst from &u8-vec ct[0..ct-len); nil on auth failure.
// !unique: dst: !u8-vec
[[nodiscard]] std::optional<std::vector<uint8_t>> qso_epoch_open_1rtt_into(std::vector<uint8_t> dst, Qso1RttKeys k, int64_t pn, std::string hdr, const std::vector<uint8_t>& ct, int64_t ct_len) {
  const auto ks = k.rx_key_sl;
  if (al_truthy(k.wiped) ||
    (ks <= int64_t{0}) ||
    (!al_truthy(secret_slot_live_p(ks))) ||
    (pn < int64_t{0}) ||
    (ct_len < int64_t{16})) {
    return std::nullopt;
  } else {
    return secret_slot_aead_open_into(
      dst,
      int64_t{1},
      ks,
      pn_nonce_fast(k.rx_iv, k.rx_w0, k.rx_w1, k.rx_w2, pn),
      hdr,
      ct,
      ct_len
    );
  }
}

/// Zero-allocation FBIP 1-RTT open preserving !u8-vec uniqueness in-place (fails closed via error on auth failure).
/// secret-slot-aead-open-into validates handle generation atomically under the slot lock.
// !unique: dst: !u8-vec, -> !u8-vec
[[nodiscard]] std::vector<uint8_t> qso_epoch_open_1rtt_into_bang(std::vector<uint8_t> dst, Qso1RttKeys k, int64_t pn, std::string hdr, const std::vector<uint8_t>& ct, int64_t ct_len) {
  const auto ks = k.rx_key_sl;
  if (al_truthy(k.wiped) || (ks <= int64_t{0}) || (pn < int64_t{0}) || (ct_len < int64_t{16})) {
    throw std::runtime_error(al_str("qso: wiped or invalid 1-RTT epoch key"));
  } else {
    const std::optional<std::vector<uint8_t>> res = secret_slot_aead_open_into(
      dst,
      int64_t{1},
      ks,
      pn_nonce_fast(k.rx_iv, k.rx_w0, k.rx_w1, k.rx_w2, pn),
      hdr,
      ct,
      ct_len
    );
    if (al_is_vec(res)) {
      return (*res);
    } else {
      throw std::runtime_error(al_str("qso: 1-RTT authentication failed"));
    }
  }
}

/// Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot (tx-p=t for TX, nil for RX).
[[nodiscard]] r::Result<std::string, std::string> qso_epoch_hp_mask(Qso1RttKeys k, bool tx_p, std::string sample16) {
  const auto hps = al_if(tx_p, [&]() { return k.tx_hp_sl; }, [&]() { return k.rx_hp_sl; });
  if (al_truthy(k.wiped) ||
    (hps <= int64_t{0}) ||
    (!al_truthy(secret_slot_live_p(hps))) ||
    (!(al_len(sample16) == int64_t{16}))) {
    return r::err("ERR_STATE");
  } else {
    return r::ok(al_sub(secret_slot_aes128_ecb(hps, sample16), int64_t{0}, int64_t{5}));
  }
}

/// Fast non-Result 5-byte 1-RTT AES-128-ECB header protection mask (fails closed via error on wiped/invalid key).
/// secret-slot-aes128-ecb validates handle generation and sample length atomically.
[[nodiscard]] std::string qso_epoch_hp_mask_bang(Qso1RttKeys k, bool tx_p, std::string sample16) {
  const auto hps = al_if(tx_p, [&]() { return k.tx_hp_sl; }, [&]() { return k.rx_hp_sl; });
  if (al_truthy(k.wiped) || (hps <= int64_t{0})) {
    throw std::runtime_error(al_str("qso: wiped or invalid 1-RTT HP key"));
  } else {
    return al_sub(secret_slot_aes128_ecb(hps, sample16), int64_t{0}, int64_t{5});
  }
}

/// Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB header protection in place inside `pkt`).
// !unique: pkt: !u8-vec, -> !u8-vec
[[nodiscard]] std::vector<uint8_t> qso_epoch_protect_1rtt_into(std::vector<uint8_t> pkt, Qso1RttKeys k, int64_t pn, int64_t pn_off, int64_t pn_len, const std::vector<uint8_t>& pt, int64_t pt_len) {
  const auto qsl = k.tx_quic_sl;
  if (al_truthy(k.wiped) || (qsl <= int64_t{0}) || (pn < int64_t{0})) {
    throw std::runtime_error(al_str("qso: wiped or invalid 1-RTT epoch key"));
  } else {
    return secret_slot_quic_1rtt_seal_into(pkt, int64_t{1}, qsl, pn, pn_off, pn_len, pt, pt_len);
  }
}

/// Zero-allocation 1-RTT packet unprotection (HP removal + RFC 9000 App A.3 PN recovery + AEAD open); nil on failure.
// !unique: dst: !u8-vec
[[nodiscard]] std::optional<std::vector<uint8_t>> qso_epoch_unprotect_1rtt_into(std::vector<uint8_t> dst, Qso1RttKeys k, int64_t largest_pn, int64_t pn_off, const std::vector<uint8_t>& pkt, int64_t pkt_len) {
  const auto qsl = k.rx_quic_sl;
  if (al_truthy(k.wiped) ||
    (qsl <= int64_t{0}) ||
    (!al_truthy(secret_slot_live_p(qsl))) ||
    (largest_pn < int64_t{-1})) {
    return std::nullopt;
  } else {
    return secret_slot_quic_1rtt_open_into(dst, int64_t{1}, qsl, largest_pn, pn_off, pkt, pkt_len);
  }
}

/// Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure).
// !unique: dst: !u8-vec, -> !u8-vec
[[nodiscard]] std::vector<uint8_t> qso_epoch_unprotect_1rtt_into_bang(std::vector<uint8_t> dst, Qso1RttKeys k, int64_t largest_pn, int64_t pn_off, const std::vector<uint8_t>& pkt, int64_t pkt_len) {
  const auto qsl = k.rx_quic_sl;
  if (al_truthy(k.wiped) || (qsl <= int64_t{0}) || (largest_pn < int64_t{-1})) {
    throw std::runtime_error(al_str("qso: wiped or invalid 1-RTT epoch key"));
  } else {
    const std::optional<std::vector<uint8_t>> res = secret_slot_quic_1rtt_open_into(dst, int64_t{1}, qsl, largest_pn, pn_off, pkt, pkt_len);
    if (al_is_vec(res)) {
      return (*res);
    } else {
      throw std::runtime_error(al_str("qso: 1-RTT authentication failed"));
    }
  }
}

/// Deterministically wipe all six SecretSlots in Qso1RttKeys k.
[[nodiscard]] Qso1RttKeys qso_epoch_keys_wipe_bang(Qso1RttKeys k) {
  [[maybe_unused]] const auto _1 = wipe_sl(k.tx_key_sl);
  [[maybe_unused]] const auto _2 = wipe_sl(k.rx_key_sl);
  [[maybe_unused]] const auto _3 = wipe_sl(k.tx_hp_sl);
  [[maybe_unused]] const auto _4 = wipe_sl(k.rx_hp_sl);
  [[maybe_unused]] const auto _5 = wipe_sl(k.tx_quic_sl);
  [[maybe_unused]] const auto _6 = wipe_sl(k.rx_quic_sl);
  return make_qso1rttkeys(
    k.tx_epoch,
    k.rx_epoch,
    int64_t{0},
    "",
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    "",
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    true
  );
}

/// Compute 5-byte AES-128-ECB HP mask directly from 16-byte HP key at [off..off+16) inside 96 B 1-RTT slot.
// local
[[nodiscard]] std::optional<std::string> hp_from_1rtt_slice(int64_t slot96, int64_t off, std::string sample16) {
  if ((slot96 <= int64_t{0}) ||
    (!al_truthy(secret_slot_live_p(slot96))) ||
    (!(secret_slot_len(slot96) == int64_t{96})) ||
    (!(al_len(sample16) == int64_t{16}))) {
    return std::nullopt;
  } else {
    const auto hps = secret_slot_slice(slot96, off, int64_t{16});
    const auto blk = secret_slot_aes128_ecb(hps, sample16);
    [[maybe_unused]] const auto _w = wipe_sl(hps);
    return al_sub(blk, int64_t{0}, int64_t{5});
  }
}

/// Encode a length-prefixed field (u32be len || bytes).
// local
[[nodiscard]] std::string lp_enc(std::string s) {
  const auto n = al_len(s);
  return al_cat(u16be(al_shr(n, int64_t{16})), u16be((n & int64_t{65535})), s);
}

/// Encode an integer field as decimal ASCII length-prefixed string.
// local
[[nodiscard]] std::string lp_int(int64_t v) {
  return lp_enc(al_str(v));
}

/// Decode one length-prefixed field at s[p..end) returning (bytes . next-p) or nil.
// local
[[nodiscard]] std::optional<std::pair<std::string, int64_t>> lp_dec(std::string s, int64_t p, int64_t end) {
  if (al_fx_add(p, int64_t{4}) > end) {
    return std::nullopt;
  } else {
    const auto n = bytes_u32be_at(s, p);
    if ((n < int64_t{0}) || (al_fx_add(al_fx_add(p, int64_t{4}), n) > end)) {
      return std::nullopt;
    } else {
      return al_cons(al_sub(s, al_fx_add(p, int64_t{4}), al_fx_add(al_fx_add(p, int64_t{4}), n)), al_fx_add(al_fx_add(p, int64_t{4}), n));
    }
  }
}

/// Serialize HsState into hs-state string (non-secret handles + public TLS handshake bytes + AEAD-wrapped fk_c).
// local
[[nodiscard]] std::string encode_hs_state(HsState h) {
  return al_cat("QSO1", lp_int(h.stage), lp_int(h.init_sl), lp_int(h.hs_sl), lp_int(h.wrap_sl), lp_int(h.hs_sec_sl), lp_enc(h.client_scid), lp_enc(h.orig_dcid), lp_enc(h.transcript), lp_enc(h.hs_buf), lp_enc(h.wrapped_fkc));
}

/// Extract string value from a proven non-null lp-dec pair.
// local
[[nodiscard]] std::string lp_val(std::optional<std::pair<std::string, int64_t>> p) {
  if (al_is_null(p)) {
    return "";
  } else {
    return al_head(p);
  }
}

/// Deserialize hs-state string back into HsState, or nil on empty/malformed state.
// local
[[nodiscard]] std::optional<HsState> decode_hs_state(std::string s) {
  const auto n = al_len(s);
  if ((n < int64_t{4}) || (!(al_equal(al_sub(s, int64_t{0}, int64_t{4}), "QSO1")))) {
    return std::nullopt;
  } else {
    const auto f0 = lp_dec(s, int64_t{4}, n);
    const auto f1 = al_if(al_is_null(f0), [&]() { return nullptr; }, [&]() { return lp_dec(s, al_tail(f0), n); });
    const auto f2 = al_if(al_is_null(f1), [&]() { return nullptr; }, [&]() { return lp_dec(s, al_tail(f1), n); });
    const auto f3 = al_if(al_is_null(f2), [&]() { return nullptr; }, [&]() { return lp_dec(s, al_tail(f2), n); });
    const auto f4 = al_if(al_is_null(f3), [&]() { return nullptr; }, [&]() { return lp_dec(s, al_tail(f3), n); });
    const auto f5 = al_if(al_is_null(f4), [&]() { return nullptr; }, [&]() { return lp_dec(s, al_tail(f4), n); });
    const auto f6 = al_if(al_is_null(f5), [&]() { return nullptr; }, [&]() { return lp_dec(s, al_tail(f5), n); });
    const auto f7 = al_if(al_is_null(f6), [&]() { return nullptr; }, [&]() { return lp_dec(s, al_tail(f6), n); });
    const auto f8 = al_if(al_is_null(f7), [&]() { return nullptr; }, [&]() { return lp_dec(s, al_tail(f7), n); });
    const auto f9 = al_if(al_is_null(f8), [&]() { return nullptr; }, [&]() { return lp_dec(s, al_tail(f8), n); });
    if (al_is_null(f9) || (!(al_tail(f9) == n))) {
      return std::nullopt;
    } else {
      return make_hsstate(
        al_int(lp_val(f0)),
        al_int(lp_val(f1)),
        al_int(lp_val(f2)),
        al_int(lp_val(f3)),
        al_int(lp_val(f4)),
        lp_val(f5),
        lp_val(f6),
        lp_val(f7),
        lp_val(f8),
        lp_val(f9)
      );
    }
  }
}

/// Parse post-FIN pending Handshake TX handle "QHSF:<hs-sl>" (used solely to seal Client Finished once).
// local
[[nodiscard]] int64_t parse_pending_hs_sl(std::string s) {
  if ((al_len(s) > int64_t{5}) && al_equal(al_sub(s, int64_t{0}, int64_t{5}), "QHSF:")) {
    return al_int(al_sub(s, int64_t{5}, al_len(s)));
  } else {
    return int64_t{0};
  }
}

/// Parse previous-epoch 1-RTT RX secret handle "QPRV:<prev-sl>" (transient 3-PTO KU overlap window).
// local
[[nodiscard]] int64_t parse_prev_rx_sl(std::string s) {
  if ((al_len(s) > int64_t{5}) && al_equal(al_sub(s, int64_t{0}, int64_t{5}), "QPRV:")) {
    return al_int(al_sub(s, int64_t{5}, al_len(s)));
  } else {
    return int64_t{0};
  }
}

/// Wipe every SecretSlot referenced by HsState.
// local
[[nodiscard]] bool wipe_hs_state_bang(std::optional<HsState> h) {
  if (al_is_null(h)) {
    return false;
  } else {
    [[maybe_unused]] const auto _1 = wipe_sl(h.init_sl);
    [[maybe_unused]] const auto _2 = wipe_sl(h.hs_sl);
    [[maybe_unused]] const auto _3 = wipe_sl(h.wrap_sl);
    [[maybe_unused]] const auto _4 = wipe_sl(h.hs_sec_sl);
    return true;
  }
}

/// Initialize a pure sans-I/O QUIC crypto context from orig-dcid, client-scid, and a 32-byte seed.
/// Moves seed and Initial secrets immediately into non-moving wipeable SecretSlots.
[[nodiscard]] r::Result<QsoCtx, std::string> qso_init_ctx(int64_t session_id, int64_t gen, std::string orig_dcid, std::string client_scid, std::string seed32) {
  if ((al_len(orig_dcid) < int64_t{1}) || (al_len(orig_dcid) > int64_t{20})) {
    return r::err("ERR_ARG");
  } else if (al_len(client_scid) > int64_t{20}) {
    return r::err("ERR_ARG");
  } else if (!(al_len(seed32) == int64_t{32})) {
    return r::err("ERR_ARG");
  } else {
    const auto init_sl = derive_initial_pair_slot(orig_dcid);
    const auto wrap_sl = secret_slot_from_bytes(c::sha256(al_cat("qso-wrap:", seed32)));
    const auto hs = make_hsstate(
      int64_t{0},
      init_sl,
      int64_t{0},
      wrap_sl,
      int64_t{0},
      client_scid,
      orig_dcid,
      "",
      "",
      ""
    );
    return r::ok(
      make_qsoctx(
        session_id,
        gen,
        qso_suite_gcm128(),
        qso_aead_limit_gcm(),
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        init_sl,
        encode_hs_state(hs)
      )
    );
  }
}

/// Re-key Initial secrets after a verified RFC 9000 Retry packet (Stage 0/1 only; wipes previous Initial
/// SecretSlot and resets handshake transcript/buffer for the post-Retry ClientHello).
[[nodiscard]] r::Result<QsoCtx, std::string> qso_rekey_initial_bang(QsoCtx cr, std::string retry_scid) {
  const auto hs = decode_hs_state(cr.hs_state);
  if (al_truthy(cr.scrubbed) || al_is_null(hs)) {
    return r::err("ERR_STATE");
  } else if ((!(hs.stage == int64_t{0})) && (!(hs.stage == int64_t{1}))) {
    return r::err("ERR_STATE");
  } else if ((al_len(retry_scid) < int64_t{1}) || (al_len(retry_scid) > int64_t{20})) {
    return r::err("ERR_ARG");
  } else {
    [[maybe_unused]] const auto _w = wipe_sl(hs.init_sl);
    const auto ninit = derive_initial_pair_slot(retry_scid);
    const auto hs2 = make_hsstate(
      int64_t{0},
      ninit,
      hs.hs_sl,
      hs.wrap_sl,
      hs.hs_sec_sl,
      hs.client_scid,
      hs.orig_dcid,
      "",
      "",
      ""
    );
    return r::ok(
      make_qsoctx(
        cr.session_id,
        cr.gen,
        cr.suite_id,
        cr.aead_limit,
        cr.rx_ku_epoch,
        cr.tx_ku_epoch,
        cr.cur_rx_phase,
        cr.cur_tx_phase,
        cr.prev_key_live,
        nullptr,
        ninit,
        encode_hs_state(hs2)
      )
    );
  }
}

/// Discard Handshake keys upon RFC 9001 Section 4.9.2 handshake confirmation (HANDSHAKE_DONE):
/// wipes the retained post-FIN Handshake SecretSlot and clears hs-state to "".
[[nodiscard]] QsoCtx qso_discard_hs_keys_bang(QsoCtx cr) {
  const auto pend_sl = parse_pending_hs_sl(cr.hs_state);
  if (pend_sl <= int64_t{0}) {
    return cr;
  } else {
    [[maybe_unused]] const auto _w = wipe_sl(pend_sl);
    return make_qsoctx(
      cr.session_id,
      cr.gen,
      cr.suite_id,
      cr.aead_limit,
      cr.rx_ku_epoch,
      cr.tx_ku_epoch,
      cr.cur_rx_phase,
      cr.cur_tx_phase,
      cr.prev_key_live,
      cr.scrubbed,
      cr.opaque_handle,
      ""
    );
  }
}

/// Retire previous-epoch 1-RTT RX SecretSlot after RFC 9001 Section 6.5 3-PTO reordering window,
/// restoring hs-state == "" and prev-key-live == nil for strict forward secrecy.
[[nodiscard]] QsoCtx qso_ku_retire_prev_bang(QsoCtx cr) {
  const auto prev_sl = parse_prev_rx_sl(cr.hs_state);
  if ((prev_sl <= int64_t{0}) && (!al_truthy(cr.prev_key_live))) {
    return cr;
  } else {
    [[maybe_unused]] const auto _w = wipe_sl(prev_sl);
    return make_qsoctx(
      cr.session_id,
      cr.gen,
      cr.suite_id,
      cr.aead_limit,
      cr.rx_ku_epoch,
      cr.tx_ku_epoch,
      cr.cur_rx_phase,
      cr.cur_tx_phase,
      nullptr,
      cr.scrubbed,
      cr.opaque_handle,
      ""
    );
  }
}

/// Unconditionally wipe EVERY live SecretSlot (handshake + pending FIN + prev RX + 1-RTT) and clear hs-state to "".
[[nodiscard]] QsoCtx qso_scrub_keys_bang(QsoCtx cr) {
  [[maybe_unused]] const auto _1 = wipe_hs_state_bang(decode_hs_state(cr.hs_state));
  [[maybe_unused]] const auto _2 = wipe_sl(parse_pending_hs_sl(cr.hs_state));
  [[maybe_unused]] const auto _3 = wipe_sl(parse_prev_rx_sl(cr.hs_state));
  [[maybe_unused]] const auto _4 = wipe_sl(cr.opaque_handle);
  return make_qsoctx(
    cr.session_id,
    cr.gen,
    cr.suite_id,
    cr.aead_limit,
    cr.rx_ku_epoch,
    cr.tx_ku_epoch,
    cr.cur_rx_phase,
    cr.cur_tx_phase,
    nullptr,
    true,
    int64_t{0},
    ""
  );
}

/// True iff cr is unwiped and its opaque-handle SecretSlot is live.
[[nodiscard]] bool qso_slots_live_p(QsoCtx cr) {
  return ((!al_truthy(cr.scrubbed)) &&
    (cr.opaque_handle > int64_t{0}) &&
    al_truthy(secret_slot_live_p(cr.opaque_handle)));
}

/// Compute the 16-byte RFC 9001 Section 5.8 Retry Integrity Tag over orig-dcid and retry-pkt-without-tag.
[[nodiscard]] std::string qso_compute_retry_tag(std::string orig_dcid, std::string retry_no_tag) {
  const auto key = hx("be0c690b9f66575a1d766b54e368c84e");
  const auto nonce = hx("461599d35d632bf2239825bb");
  const auto pseudo = al_cat(al_bytes_byte(al_len(orig_dcid)), orig_dcid, retry_no_tag);
  return bytes_aes128_gcm_seal(key, nonce, pseudo, "");
}

/// Verify RFC 9001 Section 5.8 Retry Integrity Tag on raw-retry-pkt in constant time.
[[nodiscard]] bool qso_verify_retry_tag(std::string orig_dcid, std::string raw_retry_pkt) {
  const auto n = al_len(raw_retry_pkt);
  if ((al_len(orig_dcid) > int64_t{20}) || (n < int64_t{17})) {
    return false;
  } else {
    const auto want = qso_compute_retry_tag(
      orig_dcid,
      al_sub(raw_retry_pkt, int64_t{0}, al_fx_sub(n, int64_t{16}))
    );
    const auto got = al_sub(raw_retry_pkt, al_fx_sub(n, int64_t{16}), n);
    return al_truthy(c::ct_eq(want, got));
  }
}

/// Seal an Initial packet (client TX = [0..32) of init-sl).
[[nodiscard]] r::Result<std::pair<QsoCtx, std::string>, std::string> qso_seal_initial(QsoCtx cr, int64_t pn, std::string hdr, std::string pt) {
  const auto hs = decode_hs_state(cr.hs_state);
  if (al_truthy(cr.scrubbed) || al_is_null(hs)) {
    return r::err("ERR_STATE");
  } else {
    const auto ct = seal_from_sec_slice(hs.init_sl, int64_t{0}, pn, hdr, pt);
    if (al_is_null(ct)) {
      return r::err("ERR_PROTO");
    } else {
      return r::ok(al_cons(cr, ct));
    }
  }
}

/// Open an Initial packet (client RX = [32..64) of init-sl).
[[nodiscard]] r::Result<std::pair<QsoCtx, std::string>, std::string> qso_open_initial(QsoCtx cr, int64_t pn, std::string hdr, std::string ct) {
  const auto hs = decode_hs_state(cr.hs_state);
  if (al_truthy(cr.scrubbed) || al_is_null(hs)) {
    return r::err("ERR_STATE");
  } else {
    const auto pt = open_from_sec_slice(hs.init_sl, int64_t{32}, pn, hdr, ct);
    if (al_is_null(pt)) {
      return r::err("ERR_PROTO");
    } else {
      return r::ok(al_cons(cr, pt));
    }
  }
}

/// Seal a Handshake packet (client TX = [0..32) of hs-sl); keeps QHSF:<hs-sl> alive for HP masking and
/// Client Finished retransmission until explicit qso-discard-hs-keys! on HANDSHAKE_DONE or qso-scrub-keys!.
[[nodiscard]] r::Result<std::pair<QsoCtx, std::string>, std::string> qso_seal_hs(QsoCtx cr, int64_t pn, std::string hdr, std::string pt) {
  const auto hs = decode_hs_state(cr.hs_state);
  const auto pend_sl = parse_pending_hs_sl(cr.hs_state);
  if (al_truthy(cr.scrubbed)) {
    return r::err("ERR_STATE");
  } else if ((!al_is_null(hs)) && (hs.hs_sl > int64_t{0})) {
    const auto ct = seal_from_sec_slice(hs.hs_sl, int64_t{0}, pn, hdr, pt);
    if (al_is_null(ct)) {
      return r::err("ERR_PROTO");
    } else {
      return r::ok(al_cons(cr, ct));
    }
  } else if (pend_sl > int64_t{0}) {
    const auto ct = seal_from_sec_slice(pend_sl, int64_t{0}, pn, hdr, pt);
    if (al_is_null(ct)) {
      return r::err("ERR_PROTO");
    } else {
      return r::ok(al_cons(cr, ct));
    }
  } else {
    return r::err("ERR_STATE");
  }
}

/// Open a Handshake packet (client RX = [32..64) of hs-sl, including Handshake ACKs while QHSF:<hs-sl> is live).
[[nodiscard]] r::Result<std::pair<QsoCtx, std::string>, std::string> qso_open_hs(QsoCtx cr, int64_t pn, std::string hdr, std::string ct) {
  const auto hs = decode_hs_state(cr.hs_state);
  const auto pend_sl = parse_pending_hs_sl(cr.hs_state);
  if (al_truthy(cr.scrubbed)) {
    return r::err("ERR_STATE");
  } else if ((!al_is_null(hs)) && (hs.hs_sl > int64_t{0})) {
    const auto pt = open_from_sec_slice(hs.hs_sl, int64_t{32}, pn, hdr, ct);
    if (al_is_null(pt)) {
      return r::err("ERR_PROTO");
    } else {
      return r::ok(al_cons(cr, pt));
    }
  } else if (pend_sl > int64_t{0}) {
    const auto pt = open_from_sec_slice(pend_sl, int64_t{32}, pn, hdr, ct);
    if (al_is_null(pt)) {
      return r::err("ERR_PROTO");
    } else {
      return r::ok(al_cons(cr, pt));
    }
  } else {
    return r::err("ERR_STATE");
  }
}

/// True iff cr holds an active 96-byte post-handshake 1-RTT SecretSlot.
// local
[[nodiscard]] bool app_1rtt_ready_p(QsoCtx cr) {
  return ((!al_truthy(cr.scrubbed)) &&
    (cr.opaque_handle > int64_t{0}) &&
    al_truthy(secret_slot_live_p(cr.opaque_handle)) &&
    (secret_slot_len(cr.opaque_handle) == int64_t{96}));
}

/// Seal a 1-RTT packet using cur_tx_sec at [0..32) of the 96 B SecretSlot.
[[nodiscard]] r::Result<std::pair<QsoCtx, std::string>, std::string> qso_seal_1rtt(QsoCtx cr, int64_t pn, std::string hdr, std::string pt) {
  if (!app_1rtt_ready_p(cr)) {
    return r::err("ERR_STATE");
  } else {
    const auto ct = seal_from_sec_slice(cr.opaque_handle, int64_t{0}, pn, hdr, pt);
    if (al_is_null(ct)) {
      return r::err("ERR_PROTO");
    } else {
      return r::ok(al_cons(cr, ct));
    }
  }
}

/// Open a current-phase 1-RTT packet using cur_rx_sec at [32..64) of the 96 B SecretSlot.
[[nodiscard]] r::Result<std::pair<QsoCtx, std::string>, std::string> qso_open_1rtt_cur(QsoCtx cr, int64_t pn, std::string hdr, std::string ct) {
  if (!app_1rtt_ready_p(cr)) {
    return r::err("ERR_STATE");
  } else {
    const auto pt = open_from_sec_slice(cr.opaque_handle, int64_t{32}, pn, hdr, ct);
    if (al_is_null(pt)) {
      return r::err("ERR_PROTO");
    } else {
      return r::ok(al_cons(cr, pt));
    }
  }
}

/// Open a reordered previous-phase 1-RTT packet using the retained prev_rx SecretSlot (only when prev-key-live).
[[nodiscard]] r::Result<std::pair<QsoCtx, std::string>, std::string> qso_open_1rtt_prev(QsoCtx cr, int64_t pn, std::string hdr, std::string ct) {
  const auto prev_sl = parse_prev_rx_sl(cr.hs_state);
  if ((!app_1rtt_ready_p(cr)) || (!al_truthy(cr.prev_key_live)) || (prev_sl <= int64_t{0})) {
    return r::err("ERR_STATE");
  } else {
    const auto pt = open_from_sec_slice(prev_sl, int64_t{0}, pn, hdr, ct);
    if (al_is_null(pt)) {
      return r::err("ERR_PROTO");
    } else {
      return r::ok(al_cons(cr, pt));
    }
  }
}

/// Probe a candidate opposite-phase 1-RTT packet under ku(cur_rx_sec) WITHOUT mutating cr;
/// mints a valid QsoCandToken ONLY on AEAD authentication success.
[[nodiscard]] r::Result<std::pair<std::string, QsoCandToken>, std::string> qso_open_1rtt_cand(QsoCtx cr, int64_t pn, std::string hdr, std::string ct) {
  if ((!app_1rtt_ready_p(cr)) || (pn < int64_t{0}) || (al_len(ct) < int64_t{16})) {
    return r::err("ERR_STATE");
  } else {
    const auto sl = cr.opaque_handle;
    const auto cur_rx = secret_slot_slice(sl, int64_t{32}, int64_t{32});
    const auto cand_rx = secret_slot_hkdf_expand(
      int64_t{1},
      cur_rx,
      hkdf_label_info(int64_t{32}, "quic ku", ""),
      int64_t{32}
    );
    const auto ks = secret_slot_hkdf_expand(
      int64_t{1},
      cand_rx,
      hkdf_label_info(int64_t{16}, "quic key", ""),
      int64_t{16}
    );
    const auto iv = secret_slot_hkdf_iv12(int64_t{1}, cand_rx, hkdf_label_info(int64_t{12}, "quic iv", ""));
    const auto pt = secret_slot_aead_open(int64_t{1}, ks, pn_nonce(iv, pn), hdr, ct);
    [[maybe_unused]] const auto _w1 = wipe_sl(ks);
    [[maybe_unused]] const auto _w2 = wipe_sl(cand_rx);
    [[maybe_unused]] const auto _w3 = wipe_sl(cur_rx);
    if (al_is_null(pt)) {
      return r::err("ERR_PROTO");
    } else {
      const auto rx_ep = cr.rx_ku_epoch;
      return r::ok(
        al_cons(pt, make_qsocandtoken(
          cr.session_id,
          cr.gen,
          rx_ep,
          al_fx_add(rx_ep, int64_t{1}),
          (cr.cur_rx_phase ^ int64_t{1}),
          pn,
          true
        ))
      );
    }
  }
}

/// Atomically commit a verified candidate RX Key Update and respond with TX rotation when rx_epoch' > tx_epoch
/// (RFC 9001 Section 6.2), rejecting pre-confirmation KU and wiping superseded SecretSlots deterministically.
[[nodiscard]] r::Result<QsoCtx, std::string> qso_ku_commit_rx_and_respond_tx_bang(QsoCtx cr, QsoCandToken tok) {
  if ((!app_1rtt_ready_p(cr)) || (parse_pending_hs_sl(cr.hs_state) > int64_t{0})) {
    return r::err("ERR_STATE");
  } else if ((!al_truthy(tok.valid)) ||
    (!(tok.session_id == cr.session_id)) ||
    (!(tok.gen == cr.gen)) ||
    (!(tok.prev_rx_epoch == cr.rx_ku_epoch)) ||
    (!(tok.next_rx_epoch == al_fx_add(cr.rx_ku_epoch, int64_t{1}))) ||
    (!(tok.next_phase == (cr.cur_rx_phase ^ int64_t{1})))) {
    return r::err("ERR_PROTO");
  } else {
    const auto old_sl = cr.opaque_handle;
    const auto old_prev = parse_prev_rx_sl(cr.hs_state);
    const auto nrx_ep = tok.next_rx_epoch;
    const auto rot_tx = (nrx_ep > cr.tx_ku_epoch);
    const auto old_tx = secret_slot_slice(old_sl, int64_t{0}, int64_t{32});
    const auto old_rx = secret_slot_slice(old_sl, int64_t{32}, int64_t{32});
    const auto tx_hp = secret_slot_slice(old_sl, int64_t{64}, int64_t{16});
    const auto rx_hp = secret_slot_slice(old_sl, int64_t{80}, int64_t{16});
    const auto new_rx = secret_slot_hkdf_expand(
      int64_t{1},
      old_rx,
      hkdf_label_info(int64_t{32}, "quic ku", ""),
      int64_t{32}
    );
    const auto new_tx = [&]() -> AlVal {
      if (al_truthy(rot_tx)) {
        return secret_slot_hkdf_expand(
          int64_t{1},
          old_tx,
          hkdf_label_info(int64_t{32}, "quic ku", ""),
          int64_t{32}
        );
      } else {
        return old_tx;
      }
    }();
    const auto new_sl = pack_1rtt_96(new_tx, new_rx, tx_hp, rx_hp);
    [[maybe_unused]] const auto _w0 = wipe_sl(old_prev);
    [[maybe_unused]] const auto _w1 = al_if(al_truthy(rot_tx), [&]() { return wipe_sl(new_tx); }, [&]() { return nullptr; });
    [[maybe_unused]] const auto _w2 = wipe_sl(new_rx);
    [[maybe_unused]] const auto _w3 = wipe_sl(old_tx);
    [[maybe_unused]] const auto _w5 = wipe_sl(tx_hp);
    [[maybe_unused]] const auto _w6 = wipe_sl(rx_hp);
    [[maybe_unused]] const auto _w7 = wipe_sl(old_sl);
    return r::ok(
      make_qsoctx(
        cr.session_id,
        cr.gen,
        cr.suite_id,
        cr.aead_limit,
        nrx_ep,
        al_if(al_truthy(rot_tx), [&]() { return al_fx_add(cr.tx_ku_epoch, int64_t{1}); }, [&]() { return cr.tx_ku_epoch; }),
        tok.next_phase,
        al_if(al_truthy(rot_tx), [&]() { return (cr.cur_tx_phase ^ int64_t{1}); }, [&]() { return cr.cur_tx_phase; }),
        true,
        nullptr,
        new_sl,
        al_cat("QPRV:", al_str(old_rx))
      )
    );
  }
}

/// Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-verified peer Key Update: validates all
/// epoch/phase/session/gen/trigger-pn invariants BEFORE mutating or discarding any retained QHSF Handshake
/// SecretSlot (zero stale-slot side effects on error; callers must still authenticate via qso-open-1rtt-cand).
[[nodiscard]] r::Result<QsoCtx, std::string> qso_ku_commit_port_epoch_bang(QsoCtx cr, int64_t sid, int64_t gen, int64_t prev_ep, int64_t next_ep, int64_t next_phase, int64_t trig_pn, bool valid) {
  if (!app_1rtt_ready_p(cr)) {
    return r::err("ERR_STATE");
  } else if ((!valid) ||
    (trig_pn < int64_t{0}) ||
    (!(sid == cr.session_id)) ||
    (!(gen == cr.gen)) ||
    (!(prev_ep == cr.rx_ku_epoch)) ||
    (!(next_ep == al_fx_add(cr.rx_ku_epoch, int64_t{1}))) ||
    (!(next_phase == (cr.cur_rx_phase ^ int64_t{1})))) {
    return r::err("ERR_PROTO");
  } else {
    const auto c_clean = qso_discard_hs_keys_bang(cr);
    return qso_ku_commit_rx_and_respond_tx_bang(
      c_clean,
      make_qsocandtoken(sid, gen, prev_ep, next_ep, next_phase, trig_pn, true)
    );
  }
}

/// Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-confirmed local TX Key Update:
/// validates 1-RTT readiness and tx_ku_epoch == rx_ku_epoch BEFORE discarding any retained QHSF slot.
[[nodiscard]] r::Result<QsoCtx, std::string> qso_ku_advance_tx_port_bang(QsoCtx cr) {
  if ((!app_1rtt_ready_p(cr)) || (!(cr.tx_ku_epoch == cr.rx_ku_epoch))) {
    return r::err("ERR_STATE");
  } else {
    return qso_ku_advance_tx_bang(qso_discard_hs_keys_bang(cr));
  }
}

/// Locally initiate a 1-RTT TX Key Update (RFC 9001 Section 6.2): requires handshake confirmed
/// (hs keys discarded) and tx_ku_epoch == rx_ku_epoch (no unconfirmed local update in flight).
[[nodiscard]] r::Result<QsoCtx, std::string> qso_ku_advance_tx_bang(QsoCtx cr) {
  if ((!app_1rtt_ready_p(cr)) ||
    (parse_pending_hs_sl(cr.hs_state) > int64_t{0}) ||
    (!(cr.tx_ku_epoch == cr.rx_ku_epoch))) {
    return r::err("ERR_STATE");
  } else {
    const auto old_sl = cr.opaque_handle;
    const auto old_tx = secret_slot_slice(old_sl, int64_t{0}, int64_t{32});
    const auto cur_rx = secret_slot_slice(old_sl, int64_t{32}, int64_t{32});
    const auto tx_hp = secret_slot_slice(old_sl, int64_t{64}, int64_t{16});
    const auto rx_hp = secret_slot_slice(old_sl, int64_t{80}, int64_t{16});
    const auto new_tx = secret_slot_hkdf_expand(
      int64_t{1},
      old_tx,
      hkdf_label_info(int64_t{32}, "quic ku", ""),
      int64_t{32}
    );
    const auto new_sl = pack_1rtt_96(new_tx, cur_rx, tx_hp, rx_hp);
    [[maybe_unused]] const auto _w1 = wipe_sl(new_tx);
    [[maybe_unused]] const auto _w2 = wipe_sl(old_tx);
    [[maybe_unused]] const auto _w3 = wipe_sl(cur_rx);
    [[maybe_unused]] const auto _w5 = wipe_sl(tx_hp);
    [[maybe_unused]] const auto _w6 = wipe_sl(rx_hp);
    [[maybe_unused]] const auto _w7 = wipe_sl(old_sl);
    return r::ok(
      make_qsoctx(
        cr.session_id,
        cr.gen,
        cr.suite_id,
        cr.aead_limit,
        cr.rx_ku_epoch,
        al_fx_add(cr.tx_ku_epoch, int64_t{1}),
        cr.cur_rx_phase,
        (cr.cur_tx_phase ^ int64_t{1}),
        cr.prev_key_live,
        nullptr,
        new_sl,
        cr.hs_state
      )
    );
  }
}

/// Compute 5-byte RFC 9001 Section 5.4.3 AES-128-ECB header protection mask for space (0/1/2 RX or 10/11/12 TX).
[[nodiscard]] r::Result<std::string, std::string> qso_hp_mask(QsoCtx cr, int64_t space, std::string sample16) {
  if (al_truthy(cr.scrubbed) || (!(al_len(sample16) == int64_t{16}))) {
    return r::err("ERR_STATE");
  } else if ((space == int64_t{2}) || (space == int64_t{12})) {
    const auto m = hp_from_1rtt_slice(
      cr.opaque_handle,
      ((space == int64_t{12}) ? int64_t{64} : int64_t{80}),
      sample16
    );
    if (al_is_null(m)) {
      return r::err("ERR_STATE");
    } else {
      return r::ok(m);
    }
  } else {
    const auto hs = decode_hs_state(cr.hs_state);
    const auto pend_sl = parse_pending_hs_sl(cr.hs_state);
    if ((!al_is_null(hs)) && ((space == int64_t{0}) || (space == int64_t{10}))) {
      const auto m = hp_from_sec_slice(
        hs.init_sl,
        ((space == int64_t{10}) ? int64_t{0} : int64_t{32}),
        sample16
      );
      if (al_is_null(m)) {
        return r::err("ERR_STATE");
      } else {
        return r::ok(m);
      }
    } else if ((!al_is_null(hs)) && ((space == int64_t{1}) || (space == int64_t{11}))) {
      const auto m = hp_from_sec_slice(
        hs.hs_sl,
        ((space == int64_t{11}) ? int64_t{0} : int64_t{32}),
        sample16
      );
      if (al_is_null(m)) {
        return r::err("ERR_STATE");
      } else {
        return r::ok(m);
      }
    } else if ((pend_sl > int64_t{0}) && ((space == int64_t{1}) || (space == int64_t{11}))) {
      const auto m = hp_from_sec_slice(
        pend_sl,
        ((space == int64_t{11}) ? int64_t{0} : int64_t{32}),
        sample16
      );
      if (al_is_null(m)) {
        return r::err("ERR_STATE");
      } else {
        return r::ok(m);
      }
    } else {
      return r::err("ERR_STATE");
    }
  }
}

/// Empty default QsoFacts before handshake verification.
// local
[[nodiscard]] QsoFacts empty_facts() {
  return make_qsofacts(
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    "",
    int64_t{0},
    int64_t{0}
  );
}

/// Encode one QUIC transport parameter (id, bytes).
// local
[[nodiscard]] std::string tp_bytes(int64_t id, std::string b) {
  return al_cat(enc_vlq(id), enc_vlq(al_len(b)), b);
}

/// Encode one QUIC integer transport parameter.
// local
[[nodiscard]] std::string tp_int(int64_t id, int64_t v) {
  return tp_bytes(id, enc_vlq(v));
}

/// Build client QUIC transport parameters carrying initial_source_connection_id and conservative limits.
// local
[[nodiscard]] std::string build_client_tp(std::string scid) {
  return al_cat(tp_int(int64_t{1}, int64_t{30000}), tp_int(int64_t{3}, int64_t{1452}), tp_int(int64_t{4}, int64_t{1048576}), tp_int(int64_t{5}, int64_t{262144}), tp_int(int64_t{6}, int64_t{262144}), tp_int(int64_t{7}, int64_t{262144}), tp_int(int64_t{8}, int64_t{100}), tp_int(int64_t{9}, int64_t{100}), tp_int(int64_t{14}, int64_t{4}), tp_bytes(int64_t{15}, scid));
}

/// Decode QUIC transport parameters into (map id -> raw bytes), rejecting duplicates and truncation.
/// Parameter IDs span the full RFC 9000 62-bit VLQ range: IDs < 2^60 are stored by numeric i64 key in acc,
/// while unknown IDs in [2^60, 2^62-1] have unique 8-byte wire encodings tracked in seen-hi for exact
/// duplicate detection and skipped after checking their value length against remaining bytes (end - p).
// local
[[nodiscard]] std::optional<std::unordered_map<int64_t, std::string>> decode_tp(std::string s, int64_t off, int64_t end, std::unordered_map<int64_t, std::string> acc, std::unordered_map<std::string, bool> seen_hi) {
  if (off >= end) {
    return acc;
  } else {
    const auto b0 = al_at(s, off);
    const auto k = al_shr(b0, int64_t{6});
    if ((k == int64_t{3}) &&
      (al_fx_add(off, int64_t{8}) <= end) &&
      ((al_shl((b0 & int64_t{63}), int64_t{24}) | (al_shl(al_at(s, al_fx_add(off, int64_t{1})), int64_t{16}) | bytes_u16be_at(s, al_fx_add(off, int64_t{2})))) > int64_t{268435455})) {
      const auto raw_id = al_sub(s, off, al_fx_add(off, int64_t{8}));
      const auto len_r = dec_vlq(s, al_fx_add(off, int64_t{8}), end);
      if (al_is_null(len_r) || al_has(seen_hi, raw_id)) {
        return std::nullopt;
      } else {
        const auto p = al_tail(len_r);
        const auto n = al_head(len_r);
        if ((n < int64_t{0}) || (n > al_fx_sub(end, p))) {
          return std::nullopt;
        } else {
          return decode_tp(s, al_fx_add(p, n), end, acc, al_put(seen_hi, raw_id, true));
        }
      }
    } else {
      const auto id_r = dec_vlq(s, off, end);
      if (al_is_null(id_r)) {
        return std::nullopt;
      } else {
        const auto len_r = dec_vlq(s, al_tail(id_r), end);
        if (al_is_null(len_r)) {
          return std::nullopt;
        } else {
          const auto p = al_tail(len_r);
          const auto n = al_head(len_r);
          if ((n < int64_t{0}) || (n > al_fx_sub(end, p)) || al_has(acc, al_head(id_r))) {
            return std::nullopt;
          } else {
            return decode_tp(
              s,
              al_fx_add(p, n),
              end,
              al_put(acc, al_head(id_r), al_sub(s, p, al_fx_add(p, n))),
              seen_hi
            );
          }
        }
      }
    }
  }
}

/// Decode a raw QUIC transport_parameters extension body into (map id -> raw bytes) for IDs < 2^60, or nil on truncation or duplicates.
/// Unknown IDs >= 2^60 (up to 2^62 - 1) are duplicate-checked and length-checked, then skipped rather than inserted into the map.
[[nodiscard]] std::optional<std::unordered_map<int64_t, std::string>> qso_decode_transport_params(std::string s) {
  return decode_tp(s, int64_t{0}, al_len(s), {}, {});
}

/// Decode integer transport parameter or default/error (-1).
// local
[[nodiscard]] int64_t tp_get_int(std::unordered_map<int64_t, std::string> m, int64_t id, int64_t dflt) {
  if (!(al_has(m, id))) {
    return dflt;
  } else {
    const auto raw = al_get(m, id);
    const auto r0 = dec_vlq(raw, int64_t{0}, al_len(raw));
    if ((!al_is_null(r0)) && (al_tail(r0) == al_len(raw))) {
      return al_head(r0);
    } else {
      return int64_t{-1};
    }
  }
}

/// Build TLS 1.3 QUIC ClientHello (ALPN "h3", TLS_AES_128_GCM_SHA256, X25519MLKEM768 + X25519, ext 0x0039).
// local
[[nodiscard]] r::Result<std::string, std::string> build_quic_ch(std::string sni, std::string scid, std::string seed32, int64_t kex_policy) {
  const auto rnd = tc::hkdf_expand_label_h(int64_t{32}, seed32, "qso ch random", "", int64_t{32});
  const auto xpk = [&]() -> AlVal {
    if (kex_policy == int64_t{1}) {
      return "";
    } else {
      const auto xsk = tc::hkdf_expand_label_h(int64_t{32}, seed32, "qso x25519", "", int64_t{32});
      (void)(c::x25519_base(xsk));
      if (false) {
        return p;
      }
      if (false) {
        return "";
      }
      return nullptr;
    }
  }();
  const auto hyb_pk = [&]() -> AlVal {
    if (kex_policy == int64_t{2}) {
      return "";
    } else {
      const auto ml_seed = tc::hkdf_expand_label_h(int64_t{32}, seed32, "qso mlkem seed", "", int64_t{64});
      const auto hyb_xsk = tc::hkdf_expand_label_h(int64_t{32}, seed32, "qso hyb x25519", "", int64_t{32});
      (void)(kem::x25519_mlkem768_client_share(ml_seed, hyb_xsk));
      if (false) {
        return p;
      }
      if (false) {
        return "";
      }
      return nullptr;
    }
  }();
  if ((!(kex_policy == int64_t{1})) && (!(al_len(xpk) == int64_t{32}))) {
    return r::err("ERR_PROTO");
  } else if ((kex_policy == int64_t{1}) && (!(al_len(hyb_pk) == int64_t{1216}))) {
    return r::err("ERR_PROTO");
  } else {
    const auto sni_ext = al_if((al_len(sni) == int64_t{0}), [&]() { return ""; }, [&]() { return tls_ext(int64_t{0}, vec16(al_cat(al_bytes_byte(int64_t{0}), vec16(sni)))); });
    const auto alpn_ext = tls_ext(int64_t{16}, vec16(al_cat(al_bytes_byte(int64_t{2}), "h3")));
    const auto sv_ext = tls_ext(int64_t{43}, al_cat(al_bytes_byte(int64_t{2}), u16be(int64_t{772})));
    const auto sa_ext = tls_ext(
      int64_t{13},
      vec16(al_cat(u16be(int64_t{2055}), u16be(int64_t{1027}), u16be(int64_t{1283}), u16be(int64_t{2052}), u16be(int64_t{2308}), u16be(int64_t{2309}), u16be(int64_t{2310})))
    );
    const auto use_hyb = (al_len(hyb_pk) == int64_t{1216});
    const auto only_hyb = al_and(use_hyb, [&]() -> AlVal { return (kex_policy == int64_t{1}); });
    const auto groups = [&]() -> AlVal {
      if (al_truthy(only_hyb)) {
        return u16be(int64_t{4588});
      } else if (al_truthy(use_hyb)) {
        return al_cat(u16be(int64_t{4588}), u16be(int64_t{29}));
      } else {
        return u16be(int64_t{29});
      }
    }();
    const auto shares = [&]() -> AlVal {
      if (al_truthy(only_hyb)) {
        return al_cat(u16be(int64_t{4588}), vec16(hyb_pk));
      } else if (al_truthy(use_hyb)) {
        return al_cat(u16be(int64_t{4588}), vec16(hyb_pk), u16be(int64_t{29}), vec16(xpk));
      } else {
        return al_cat(u16be(int64_t{29}), vec16(xpk));
      }
    }();
    const auto sg_ext = tls_ext(int64_t{10}, vec16(groups));
    const auto ks_ext = tls_ext(int64_t{51}, vec16(shares));
    const auto tp_ext = tls_ext(int64_t{57}, build_client_tp(scid));
    const auto exts = al_cat(sni_ext, alpn_ext, sv_ext, sa_ext, sg_ext, ks_ext, tp_ext);
    const auto body = al_cat(u16be(int64_t{771}), rnd, al_bytes_byte(int64_t{0}), vec16(u16be(int64_t{4865})), al_cat(al_bytes_byte(int64_t{1}), al_bytes_byte(int64_t{0})), vec16(exts));
    return r::ok(hs_wrap(int64_t{1}, body));
  }
}

/// Parse ServerHello extensions rejecting duplicates and malformed lengths on known extensions (43, 51).
// local
[[nodiscard]] std::optional<std::pair<int64_t, std::pair<int64_t, std::string>>> parse_sh_exts(std::string s, int64_t p, int64_t end, std::unordered_map<int64_t, bool> seen, int64_t ver, int64_t grp, std::string sh) {
  if (p == end) {
    return al_cons(ver, al_cons(grp, sh));
  } else if (al_fx_add(p, int64_t{4}) > end) {
    return std::nullopt;
  } else {
    const auto et = rd16(s, p);
    const auto el = rd16(s, al_fx_add(p, int64_t{2}));
    const auto vp = al_fx_add(p, int64_t{4});
    const auto nxt = al_fx_add(vp, el);
    if ((nxt > end) || al_has(seen, et)) {
      return std::nullopt;
    } else if (et == int64_t{43}) {
      if (!(el == int64_t{2})) {
        return std::nullopt;
      } else {
        return parse_sh_exts(s, nxt, end, al_put(seen, et, true), rd16(s, vp), grp, sh);
      }
    } else if (et == int64_t{51}) {
      if (el < int64_t{4}) {
        return std::nullopt;
      } else {
        const auto g = rd16(s, vp);
        const auto kl = rd16(s, al_fx_add(vp, int64_t{2}));
        if (!(al_fx_add(int64_t{4}, kl) == el)) {
          return std::nullopt;
        } else {
          return parse_sh_exts(
            s,
            nxt,
            end,
            al_put(seen, et, true),
            ver,
            g,
            al_sub(s, al_fx_add(vp, int64_t{4}), nxt)
          );
        }
      }
    } else {
      return parse_sh_exts(s, nxt, end, al_put(seen, et, true), ver, grp, sh);
    }
  }
}

/// Parse ServerHello body, verifying legacy_version 0x0303, 0-byte echoed session ID, TLS 1.3 (0x0304),
/// suite 0x1301, and rejecting HRR magic + RFC 8446 Section 4.1.3 downgrade sentinels.
// local
[[nodiscard]] std::optional<std::pair<int64_t, std::string>> parse_sh(std::string body) {
  const auto n = al_len(body);
  if (n < int64_t{40}) {
    return std::nullopt;
  } else {
    const auto lver = rd16(body, int64_t{0});
    const auto rnd = al_sub(body, int64_t{2}, int64_t{34});
    const auto tail8 = al_sub(body, int64_t{26}, int64_t{34});
    const auto sid_len = al_at_c<34>(body);
    const auto p1 = al_fx_add(int64_t{35}, sid_len);
    if ((!(lver == int64_t{771})) ||
      (!(sid_len == int64_t{0})) ||
      al_equal(rnd, hx("cf21ad74e59a6111be1d8c021e65b891c2a211167abb8c5e079e09e2c8a8339c")) ||
      al_equal(tail8, hx("444f574e47524401")) ||
      al_equal(tail8, hx("444f574e47524400")) ||
      (al_fx_add(p1, int64_t{5}) > n)) {
      return std::nullopt;
    } else {
      const auto cs = rd16(body, p1);
      const auto comp = al_at(body, al_fx_add(p1, int64_t{2}));
      const auto el = rd16(body, al_fx_add(p1, int64_t{3}));
      if ((!(cs == int64_t{4865})) ||
        (!(comp == int64_t{0})) ||
        (!(al_fx_add(al_fx_add(p1, int64_t{5}), el) == n))) {
        return std::nullopt;
      } else {
        const auto ex = parse_sh_exts(body, al_fx_add(p1, int64_t{5}), n, {}, int64_t{0}, int64_t{0}, "");
        if (al_is_null(ex) || (!(al_head(ex) == int64_t{772}))) {
          return std::nullopt;
        } else {
          return al_tail(ex);
        }
      }
    }
  }
}

/// Parse EncryptedExtensions rejecting duplicates and malformed ALPN lengths; returns (alpn . tp-bytes) or nil.
// local
[[nodiscard]] std::optional<std::pair<std::string, std::string>> parse_ee_loop(std::string s, int64_t p, int64_t end, std::unordered_map<int64_t, bool> seen, std::string alpn, std::string tp) {
  if (p == end) {
    return al_cons(alpn, tp);
  } else if (al_fx_add(p, int64_t{4}) > end) {
    return std::nullopt;
  } else {
    const auto et = rd16(s, p);
    const auto el = rd16(s, al_fx_add(p, int64_t{2}));
    const auto vp = al_fx_add(p, int64_t{4});
    const auto nxt = al_fx_add(vp, el);
    if ((nxt > end) || al_has(seen, et)) {
      return std::nullopt;
    } else if (et == int64_t{16}) {
      if (el < int64_t{4}) {
        return std::nullopt;
      } else {
        const auto ll = rd16(s, vp);
        const auto pl = al_at(s, al_fx_add(vp, int64_t{2}));
        if ((!(al_fx_add(int64_t{2}, ll) == el)) ||
          (!(al_fx_add(int64_t{1}, pl) == ll)) ||
          (pl == int64_t{0})) {
          return std::nullopt;
        } else {
          return parse_ee_loop(
            s,
            nxt,
            end,
            al_put(seen, et, true),
            al_sub(s, al_fx_add(vp, int64_t{3}), nxt),
            tp
          );
        }
      }
    } else if (et == int64_t{57}) {
      return parse_ee_loop(s, nxt, end, al_put(seen, et, true), alpn, al_sub(s, vp, nxt));
    } else {
      return parse_ee_loop(s, nxt, end, al_put(seen, et, true), alpn, tp);
    }
  }
}

/// Extract leaf DER certificate from a TLS 1.3 Certificate message body, requiring empty request context
/// (RFC 8446 Section 4.4.2) and valid CertificateEntry extensions bounds, or "".
// local
[[nodiscard]] std::string parse_cert_leaf(std::string body) {
  const auto n = al_len(body);
  if ((n < int64_t{4}) || (!(al_at_c<0>(body) == int64_t{0}))) {
    return "";
  } else {
    const auto clen = rd24(body, int64_t{1});
    if ((!(al_fx_add(int64_t{4}, clen) == n)) || (clen < int64_t{5})) {
      return "";
    } else {
      const auto dlen = rd24(body, int64_t{4});
      if ((dlen <= int64_t{0}) || (al_fx_add(int64_t{9}, dlen) > n)) {
        return "";
      } else {
        const auto elen = rd16(body, al_fx_add(int64_t{7}, dlen));
        if (al_fx_add(al_fx_add(int64_t{9}, dlen), elen) > n) {
          return "";
        } else {
          return al_sub(body, int64_t{7}, al_fx_add(int64_t{7}, dlen));
        }
      }
    }
  }
}

/// True iff pins contains a 32-byte match for either SHA-256(spki-der) or raw 32-byte Ed25519 leaf pubkey.
// local
[[nodiscard]] bool pin_matches_p(std::vector<std::string> pins, std::string spki_pin, std::string raw_ed) {
  if (al_list_empty(pins)) {
    return false;
  } else if ((al_len(al_head(pins)) == int64_t{32}) &&
    (al_truthy(c::ct_eq(al_head(pins), spki_pin)) ||
      ((al_len(raw_ed) == int64_t{32}) && al_truthy(c::ct_eq(al_head(pins), raw_ed))))) {
    return true;
  } else {
    return pin_matches_p(al_tail(pins), spki_pin, raw_ed);
  }
}

/// Verify TLS 1.3 CertificateVerify signature over transcript hash th using parsed leaf cert public key.
// local
[[nodiscard]] bool verify_leaf_cv(xext::X509cert cert, int64_t scheme, std::string sig, std::string th) {
  const auto msg = al_cat(zbytes(int64_t{0}), "                                                                ", "TLS 1.3, server CertificateVerify", al_bytes_byte(int64_t{0}), th);
  const auto pub = xext::x509cert_spki(cert);
  const auto salg = [&]() -> AlVal {
    if (scheme == int64_t{2055}) {
      return xext::make_sigalg("1.3.101.112", al_sym("ed25519"), nullptr);
    } else if (scheme == int64_t{1027}) {
      return xext::make_sigalg("1.2.840.10045.4.3.2", al_sym("ecdsa-sha256"), nullptr);
    } else if (scheme == int64_t{1283}) {
      return xext::make_sigalg("1.2.840.10045.4.3.3", al_sym("ecdsa-sha384"), nullptr);
    } else if (scheme == int64_t{2052}) {
      return xext::make_sigalg(
        "1.2.840.113549.1.1.10",
        al_sym("rsa-pss"),
        xext::make_pssparams(al_sym("sha256"), al_sym("sha256"), int64_t{32})
      );
    } else if (scheme == int64_t{2308}) {
      return xext::make_sigalg("2.16.840.1.101.3.4.3.17", al_sym("mldsa44"), nullptr);
    } else if (scheme == int64_t{2309}) {
      return xext::make_sigalg("2.16.840.1.101.3.4.3.18", al_sym("mldsa65"), nullptr);
    } else if (scheme == int64_t{2310}) {
      return xext::make_sigalg("2.16.840.1.101.3.4.3.19", al_sym("mldsa87"), nullptr);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(salg)) {
    return false;
  } else {
    (void)(xver::x509_verify_signature(msg, salg, sig, pub, int64_t{2048}, nullptr));
    if (false) {
      return al_truthy(ok);
    }
    if (false) {
      return false;
    }
    return false;
  }
}

/// Walk TLS 1.3 Handshake flight messages (EE, Certificate, CertificateVerify, Finished) from buf.
// local
[[nodiscard]] r::Result<std::pair<std::vector<std::pair<int64_t, std::pair<std::string, std::string>>>, std::string>, std::string> parse_hs_flight(std::string buf, int64_t p, int64_t n, std::vector<std::pair<int64_t, std::pair<std::string, std::string>>> acc) {
  if (al_fx_sub(n, p) < int64_t{4}) {
    return r::ok(al_cons(al_reverse(acc), al_sub(buf, p, n)));
  } else {
    const auto mt = al_at(buf, p);
    const auto ml = rd24(buf, al_fx_add(p, int64_t{1}));
    if (ml > max_hs_buf()) {
      return r::err("ERR_PROTO");
    } else if (al_fx_add(al_fx_add(p, int64_t{4}), ml) > n) {
      return r::ok(al_cons(al_reverse(acc), al_sub(buf, p, n)));
    } else {
      const auto end = al_fx_add(al_fx_add(p, int64_t{4}), ml);
      return parse_hs_flight(
        buf,
        end,
        n,
        al_cons(al_cons(mt, al_cons(al_sub(buf, al_fx_add(p, int64_t{4}), end), al_sub(buf, p, end))), acc)
      );
    }
  }
}

/// Complete Handshake flight verification (EE + Cert + CV + Fin), derive 1-RTT 128 B SecretSlot,
/// wipe handshake SecretSlots, clear hs-state == "", and return Client Finished in tx-crypto-hs.
// local
[[nodiscard]] r::Result<std::pair<QsoCtx, QsoTlsStep>, std::string> finish_hs_flight(QsoCtx cr, HsState hs, std::vector<std::pair<int64_t, std::pair<std::string, std::string>>> msgs, QsoPolicy pol) {
  if (!(al_len(msgs) == int64_t{4})) {
    return r::err("ERR_PROTO");
  } else {
    const auto m_ee = al_nth(int64_t{0}, msgs);
    const auto m_ct = al_nth(int64_t{1}, msgs);
    const auto m_cv = al_nth(int64_t{2}, msgs);
    const auto m_fn = al_nth(int64_t{3}, msgs);
    if (!((al_head(m_ee) == int64_t{8}) &&
      (al_head(m_ct) == int64_t{11}) &&
      (al_head(m_cv) == int64_t{15}) &&
      (al_head(m_fn) == int64_t{20}))) {
      return r::err("ERR_PROTO");
    } else {
      const auto ee_b = al_head(al_tail(m_ee));
      const auto ee_r = [&]() -> AlVal {
        if ((al_len(ee_b) >= int64_t{2}) &&
          (al_fx_add(int64_t{2}, rd16(ee_b, int64_t{0})) == al_len(ee_b))) {
          return parse_ee_loop(ee_b, int64_t{2}, al_len(ee_b), {}, "", "");
        } else {
          return nullptr;
        }
      }();
      const auto tpm = al_if(al_is_null(ee_r), [&]() { return nullptr; }, [&]() { return qso_decode_transport_params(al_tail(ee_r)); });
      if (al_is_null(ee_r) || al_is_null(tpm) || (al_len(al_tail(ee_r)) == int64_t{0})) {
        return r::err("ERR_PROTO");
      } else {
        const auto alpn = al_head(ee_r);
        const auto tp_odcid = al_map_get_or(tpm, int64_t{0}, "");
        const auto tp_iscid = al_map_get_or(tpm, int64_t{15}, "");
        const auto tp_md = tp_get_int(tpm, int64_t{4}, int64_t{0});
        const auto tp_sd_bl = tp_get_int(tpm, int64_t{5}, int64_t{0});
        const auto tp_sd_br = tp_get_int(tpm, int64_t{6}, int64_t{0});
        const auto tp_sd_u = tp_get_int(tpm, int64_t{7}, int64_t{0});
        const auto tp_mb = tp_get_int(tpm, int64_t{8}, int64_t{0});
        const auto tp_mu = tp_get_int(tpm, int64_t{9}, int64_t{0});
        const auto tp_ade = tp_get_int(tpm, int64_t{10}, int64_t{3});
        const auto tp_mad = tp_get_int(tpm, int64_t{11}, int64_t{25});
        const auto tp_acl = tp_get_int(tpm, int64_t{14}, int64_t{2});
        const auto tp_mig_bad = (al_has(tpm, int64_t{12}) && (!(al_len(al_get(tpm, int64_t{12})) == int64_t{0})));
        const auto rtok = al_map_get_or(tpm, int64_t{2}, "");
        const auto tp_ok = al_and(
          al_equal(alpn, "h3"),
          [&]() -> AlVal {
            return al_and(
              al_has(tpm, int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  c::ct_eq(tp_odcid, hs.orig_dcid),
                  [&]() -> AlVal {
                    return (al_has(tpm, int64_t{15}) &&
                      (al_len(tp_iscid) > int64_t{0}) &&
                      (al_len(tp_iscid) <= int64_t{20}) &&
                      ((!(al_has(tpm, int64_t{2}))) || (al_len(rtok) == int64_t{16})) &&
                      (!al_truthy(tp_mig_bad)) &&
                      (tp_md >= int64_t{0}) &&
                      (tp_sd_bl >= int64_t{0}) &&
                      (tp_sd_br >= int64_t{0}) &&
                      (tp_sd_u >= int64_t{0}) &&
                      (tp_mb >= int64_t{0}) &&
                      (tp_mu >= int64_t{0}) &&
                      (tp_ade >= int64_t{0}) &&
                      (tp_ade <= int64_t{20}) &&
                      (tp_mad >= int64_t{0}) &&
                      (tp_mad < int64_t{16384}) &&
                      (tp_acl >= int64_t{2}));
                  }
                );
              }
            );
          }
        );
        const auto leaf_der = parse_cert_leaf(al_head(al_tail(m_ct)));
        const auto cert_r = al_if((al_truthy(tp_ok) && (al_len(leaf_der) > int64_t{0})), [&]() { return x509::x509_parse_der(leaf_der); }, [&]() { return r::err("bad"); });
        const auto cv_b = al_head(al_tail(m_cv));
        const auto tr_ee = al_cat(hs.transcript, al_tail(al_tail(m_ee)));
        const auto tr_ct = al_cat(tr_ee, al_tail(al_tail(m_ct)));
        const auto tr_cv = al_cat(tr_ct, al_tail(al_tail(m_cv)));
        const auto tr_sf = al_cat(tr_cv, al_tail(al_tail(m_fn)));
        (void)(cert_r);
        if (false) {
          return r::err("ERR_PROTO");
        }
        if (false) {
          if ((al_len(cv_b) < int64_t{4}) ||
            (!(al_fx_add(int64_t{4}, rd16(cv_b, int64_t{2})) == al_len(cv_b)))) {
            return r::err("ERR_PROTO");
          } else {
            const auto cv_ok = verify_leaf_cv(
              cert,
              rd16(cv_b, int64_t{0}),
              al_sub(cv_b, int64_t{4}, al_len(cv_b)),
              c::sha256(tr_ct)
            );
            const auto has_sni = (al_len(pol.sni) > int64_t{0});
            const auto san_ok = al_and(
              has_sni,
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  (void)(xext::x509_verify_host(cert, pol.sni, true));
                  if (false) {
                    return ok;
                  }
                  if (false) {
                    return nullptr;
                  }
                  return nullptr;
                }();
              }
            );
            const auto spki_pin = c::sha256(xext::x509cert_spki_der(cert));
            const auto raw_ed = [&]() -> AlVal {
              (void)(xext::x509cert_spki(cert));
              if (false) {
                return pk;
              }
              return "";
            }();
            const auto pin_ok = pin_matches_p(pol.pins, spki_pin, raw_ed);
            const auto sfin_raw = al_head(al_tail(m_fn));
            const auto fin_ok = [&]() -> AlVal {
              if (!(al_len(sfin_raw) == int64_t{32})) {
                return nullptr;
              } else {
                const auto s_hs_sl = secret_slot_slice(hs.hs_sl, int64_t{32}, int64_t{32});
                const auto fk_s_sl = secret_slot_hkdf_expand(
                  int64_t{1},
                  s_hs_sl,
                  hkdf_label_info(int64_t{32}, "finished", ""),
                  int64_t{32}
                );
                const auto exp_sfin_sl = secret_slot_hmac_into(int64_t{1}, fk_s_sl, c::sha256(tr_cv));
                const auto got_sfin_sl = secret_slot_from_bytes(sfin_raw);
                const auto eq_ok = secret_slot_ct_eq(exp_sfin_sl, got_sfin_sl);
                [[maybe_unused]] const auto _wf1 = wipe_sl(s_hs_sl);
                [[maybe_unused]] const auto _wf2 = wipe_sl(fk_s_sl);
                [[maybe_unused]] const auto _wf3 = wipe_sl(exp_sfin_sl);
                [[maybe_unused]] const auto _wf4 = wipe_sl(got_sfin_sl);
                return eq_ok;
              }
            }();
            if ((!al_truthy(cv_ok)) || (!al_truthy(fin_ok))) {
              return r::err("ERR_PROTO");
            } else if ((!al_truthy(san_ok)) || (!al_truthy(pin_ok))) {
              return r::err("ERR_RIGHTS");
            } else {
              const auto hs_sec_sl = hs.hs_sec_sl;
              const auto d_sl = secret_slot_hkdf_expand(
                int64_t{1},
                hs_sec_sl,
                hkdf_label_info(int64_t{32}, "derived", c::sha256("")),
                int64_t{32}
              );
              const auto master_sl = secret_slot_hmac_into(int64_t{1}, d_sl, zbytes(int64_t{32}));
              const auto th_sf = c::sha256(tr_sf);
              const auto c_ap_sl = secret_slot_hkdf_expand(
                int64_t{1},
                master_sl,
                hkdf_label_info(int64_t{32}, "c ap traffic", th_sf),
                int64_t{32}
              );
              const auto s_ap_sl = secret_slot_hkdf_expand(
                int64_t{1},
                master_sl,
                hkdf_label_info(int64_t{32}, "s ap traffic", th_sf),
                int64_t{32}
              );
              const auto tx_hp_sl = secret_slot_hkdf_expand(
                int64_t{1},
                c_ap_sl,
                hkdf_label_info(int64_t{16}, "quic hp", ""),
                int64_t{16}
              );
              const auto rx_hp_sl = secret_slot_hkdf_expand(
                int64_t{1},
                s_ap_sl,
                hkdf_label_info(int64_t{16}, "quic hp", ""),
                int64_t{16}
              );
              const auto slot96 = pack_1rtt_96(c_ap_sl, s_ap_sl, tx_hp_sl, rx_hp_sl);
              const auto fk_c = secret_slot_aead_open(
                int64_t{2},
                hs.wrap_sl,
                zbytes(int64_t{12}),
                "qso-fkc",
                hs.wrapped_fkc
              );
              const auto cfin_vd = al_if(((!al_is_null(fk_c)) && (al_len(fk_c) == int64_t{32})), [&]() { return c::hmac_sha256(fk_c, th_sf); }, [&]() { return ""; });
              [[maybe_unused]] const auto _wm1 = wipe_sl(d_sl);
              [[maybe_unused]] const auto _wm2 = wipe_sl(master_sl);
              [[maybe_unused]] const auto _wm3 = wipe_sl(c_ap_sl);
              [[maybe_unused]] const auto _wm4 = wipe_sl(s_ap_sl);
              [[maybe_unused]] const auto _wm6 = wipe_sl(tx_hp_sl);
              [[maybe_unused]] const auto _wm7 = wipe_sl(rx_hp_sl);
              [[maybe_unused]] const auto _wi = wipe_sl(hs.init_sl);
              [[maybe_unused]] const auto _ww = wipe_sl(hs.wrap_sl);
              [[maybe_unused]] const auto _ws = wipe_sl(hs.hs_sec_sl);
              const auto hyb_bit = ((hs.stage == int64_t{2}) ? int64_t{1} : int64_t{0});
              if (!(al_len(cfin_vd) == int64_t{32})) {
                (void)(wipe_sl(hs.hs_sl));
                (void)(wipe_sl(slot96));
                return r::err("ERR_STATE");
              } else {
                const auto cfin_msg = hs_wrap(int64_t{20}, cfin_vd);
                const auto cr2 = make_qsoctx(
                  cr.session_id,
                  cr.gen,
                  qso_suite_gcm128(),
                  cr.aead_limit,
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  nullptr,
                  nullptr,
                  slot96,
                  al_cat("QHSF:", al_str(hs.hs_sl))
                );
                const auto facts = make_qsofacts(
                  int64_t{772},
                  int64_t{0},
                  (al_truthy(san_ok) ? int64_t{1} : int64_t{0}),
                  (al_truthy(pin_ok) ? int64_t{1} : int64_t{0}),
                  hyb_bit,
                  alpn,
                  int64_t{0},
                  int64_t{1}
                );
                const auto step = make_qsotlsstep(
                  "",
                  cfin_msg,
                  true,
                  true,
                  true,
                  alpn,
                  tp_iscid,
                  tp_odcid,
                  al_map_get_or(tpm, int64_t{16}, ""),
                  tp_md,
                  tp_sd_br,
                  tp_mb,
                  tp_mu,
                  rtok,
                  facts
                );
                return r::ok(al_cons(cr2, step));
              }
            }
          }
        }
        return {};
      }
    }
  }
}

/// Execute one pure TLS-over-QUIC 1.3 handshake step (Initial CH/SH with fragmented SH buffering, or
/// Handshake EE+Cert+CV+Fin). Requires a 32-byte eph-seed32 during Stages 0 and 1.
[[nodiscard]] r::Result<std::pair<QsoCtx, QsoTlsStep>, std::string> qso_tls_step(QsoCtx cr, int64_t space, std::string in_crypto, QsoPolicy pol, std::string eph_seed32) {
  const auto hs = decode_hs_state(cr.hs_state);
  if (al_truthy(cr.scrubbed) || al_is_null(hs)) {
    return r::err("ERR_STATE");
  } else if ((hs.stage == int64_t{0}) &&
    (space == qso_space_initial()) &&
    (al_len(in_crypto) == int64_t{0})) {
    if (!(al_len(eph_seed32) == int64_t{32})) {
      return r::err("ERR_ARG");
    } else {
      (void)(build_quic_ch(pol.sni, hs.client_scid, eph_seed32, pol.kex_policy));
      if (false) {
        return r::err(e);
      }
      if (false) {
        const auto hs2 = make_hsstate(
          int64_t{1},
          hs.init_sl,
          int64_t{0},
          hs.wrap_sl,
          int64_t{0},
          hs.client_scid,
          hs.orig_dcid,
          ch,
          "",
          ""
        );
        const auto cr2 = make_qsoctx(
          cr.session_id,
          cr.gen,
          cr.suite_id,
          cr.aead_limit,
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr,
          hs.init_sl,
          encode_hs_state(hs2)
        );
        const auto st0 = make_qsotlsstep(
          ch,
          "",
          nullptr,
          nullptr,
          nullptr,
          "",
          "",
          "",
          "",
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          "",
          empty_facts()
        );
        return r::ok(al_cons(cr2, st0));
      }
      return {};
    }
  } else if ((hs.stage == int64_t{1}) && (space == qso_space_initial())) {
    const auto shbuf = al_cat(hs.hs_buf, in_crypto);
    if (!(al_len(eph_seed32) == int64_t{32})) {
      return r::err("ERR_ARG");
    } else if (al_len(shbuf) > max_hs_buf()) {
      return r::err("ERR_PROTO");
    } else if (al_len(shbuf) < int64_t{4}) {
      const auto hs2 = make_hsstate(
        int64_t{1},
        hs.init_sl,
        int64_t{0},
        hs.wrap_sl,
        int64_t{0},
        hs.client_scid,
        hs.orig_dcid,
        hs.transcript,
        shbuf,
        ""
      );
      const auto cr2 = make_qsoctx(
        cr.session_id,
        cr.gen,
        cr.suite_id,
        cr.aead_limit,
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        hs.init_sl,
        encode_hs_state(hs2)
      );
      return r::ok(
        al_cons(cr2, make_qsotlsstep(
          "",
          "",
          nullptr,
          nullptr,
          nullptr,
          "",
          "",
          "",
          "",
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          "",
          empty_facts()
        ))
      );
    } else {
      const auto mt = al_at_c<0>(shbuf);
      const auto ml = rd24(shbuf, int64_t{1});
      if ((!(mt == int64_t{2})) || (ml > max_hs_buf())) {
        return r::err("ERR_PROTO");
      } else if (al_len(shbuf) < al_fx_add(int64_t{4}, ml)) {
        const auto hs2 = make_hsstate(
          int64_t{1},
          hs.init_sl,
          int64_t{0},
          hs.wrap_sl,
          int64_t{0},
          hs.client_scid,
          hs.orig_dcid,
          hs.transcript,
          shbuf,
          ""
        );
        const auto cr2 = make_qsoctx(
          cr.session_id,
          cr.gen,
          cr.suite_id,
          cr.aead_limit,
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr,
          hs.init_sl,
          encode_hs_state(hs2)
        );
        return r::ok(
          al_cons(cr2, make_qsotlsstep(
            "",
            "",
            nullptr,
            nullptr,
            nullptr,
            "",
            "",
            "",
            "",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            "",
            empty_facts()
          ))
        );
      } else if (!(al_fx_add(int64_t{4}, ml) == al_len(shbuf))) {
        return r::err("ERR_PROTO");
      } else {
        const auto sh = parse_sh(al_sub(shbuf, int64_t{4}, al_len(shbuf)));
        if (al_is_null(sh)) {
          return r::err("ERR_PROTO");
        } else {
          const auto grp = al_head(sh);
          const auto peer_share = al_tail(sh);
          const auto is_hyb = (grp == int64_t{4588});
          const auto pol_ok = [&]() -> AlVal {
            if (pol.kex_policy == int64_t{1}) {
              return is_hyb;
            } else if (pol.kex_policy == int64_t{2}) {
              return (grp == int64_t{29});
            } else {
              return al_or(is_hyb, [&]() -> AlVal { return (grp == int64_t{29}); });
            }
          }();
          const auto ss = [&]() -> AlVal {
            if (!al_truthy(pol_ok)) {
              return "";
            } else if (al_truthy(is_hyb) && (al_len(peer_share) == int64_t{1120})) {
              const auto ml_seed = tc::hkdf_expand_label_h(int64_t{32}, eph_seed32, "qso mlkem seed", "", int64_t{64});
              const auto hxsk = tc::hkdf_expand_label_h(int64_t{32}, eph_seed32, "qso hyb x25519", "", int64_t{32});
              (void)(kem::x25519_mlkem768_client_decaps(ml_seed, hxsk, peer_share));
              if (false) {
                return s;
              }
              if (false) {
                return "";
              }
              return nullptr;
            } else if ((grp == int64_t{29}) && (al_len(peer_share) == int64_t{32})) {
              const auto xsk = tc::hkdf_expand_label_h(int64_t{32}, eph_seed32, "qso x25519", "", int64_t{32});
              (void)(c::x25519(xsk, peer_share));
              if (false) {
                return s;
              }
              if (false) {
                return "";
              }
              return nullptr;
            } else {
              return "";
            }
          }();
          if (al_len(ss) == int64_t{0}) {
            return r::err("ERR_PROTO");
          } else {
            const auto tr = al_cat(hs.transcript, shbuf);
            const auto th = c::sha256(tr);
            const auto early = c::hkdf_extract(zbytes(int64_t{32}), zbytes(int64_t{32}));
            const auto d0 = tc::derive_secret_h(int64_t{32}, early, "derived", "");
            const auto hs_sec_raw = c::hkdf_extract(d0, ss);
            const auto hs_sec_sl = secret_slot_from_bytes(hs_sec_raw);
            const auto c_hs_raw = tc::hkdf_expand_label_h(int64_t{32}, hs_sec_raw, "c hs traffic", th, int64_t{32});
            const auto fk_c_raw = tc::hkdf_expand_label_h(int64_t{32}, c_hs_raw, "finished", "", int64_t{32});
            const auto wrapped_fkc = secret_slot_aead_seal(int64_t{2}, hs.wrap_sl, zbytes(int64_t{12}), "qso-fkc", fk_c_raw);
            const auto c_hs_sl = secret_slot_hkdf_expand(
              int64_t{1},
              hs_sec_sl,
              hkdf_label_info(int64_t{32}, "c hs traffic", th),
              int64_t{32}
            );
            const auto s_hs_sl = secret_slot_hkdf_expand(
              int64_t{1},
              hs_sec_sl,
              hkdf_label_info(int64_t{32}, "s hs traffic", th),
              int64_t{32}
            );
            const auto hs_pair_sl = secret_slot_concat(c_hs_sl, s_hs_sl);
            [[maybe_unused]] const auto _w1 = wipe_sl(c_hs_sl);
            [[maybe_unused]] const auto _w2 = wipe_sl(s_hs_sl);
            const auto hs2 = make_hsstate(
              (al_truthy(is_hyb) ? int64_t{2} : int64_t{3}),
              hs.init_sl,
              hs_pair_sl,
              hs.wrap_sl,
              hs_sec_sl,
              hs.client_scid,
              hs.orig_dcid,
              tr,
              "",
              wrapped_fkc
            );
            const auto cr2 = make_qsoctx(
              cr.session_id,
              cr.gen,
              cr.suite_id,
              cr.aead_limit,
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              nullptr,
              nullptr,
              hs_pair_sl,
              encode_hs_state(hs2)
            );
            const auto st1 = make_qsotlsstep(
              "",
              "",
              true,
              nullptr,
              nullptr,
              "",
              "",
              "",
              "",
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              "",
              empty_facts()
            );
            return r::ok(al_cons(cr2, st1));
          }
        }
      }
    }
  } else if (((hs.stage == int64_t{2}) || (hs.stage == int64_t{3})) && (space == qso_space_handshake())) {
    const auto nbuf = al_cat(hs.hs_buf, in_crypto);
    if (al_len(nbuf) > max_hs_buf()) {
      return r::err("ERR_PROTO");
    } else {
      (void)(parse_hs_flight(nbuf, int64_t{0}, al_len(nbuf), {}));
      if (false) {
        return r::err(e);
      }
      if (false) {
        const auto msgs = al_head(pr);
        const auto rem = al_tail(pr);
        if (al_len(msgs) < int64_t{4}) {
          const auto hs2 = make_hsstate(
            hs.stage,
            hs.init_sl,
            hs.hs_sl,
            hs.wrap_sl,
            hs.hs_sec_sl,
            hs.client_scid,
            hs.orig_dcid,
            hs.transcript,
            nbuf,
            hs.wrapped_fkc
          );
          const auto cr2 = make_qsoctx(
            cr.session_id,
            cr.gen,
            cr.suite_id,
            cr.aead_limit,
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            nullptr,
            nullptr,
            cr.opaque_handle,
            encode_hs_state(hs2)
          );
          return r::ok(
            al_cons(cr2, make_qsotlsstep(
              "",
              "",
              true,
              nullptr,
              nullptr,
              "",
              "",
              "",
              "",
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              "",
              empty_facts()
            ))
          );
        } else if (al_len(rem) > int64_t{0}) {
          return r::err("ERR_PROTO");
        } else {
          return finish_hs_flight(cr, (*hs), msgs, pol);
        }
      }
      return {};
    }
  } else {
    return r::err("ERR_STATE");
  }
}

/// Extract client key share (group . share-bytes) from a ClientHello built by build-quic-ch.
// local
[[nodiscard]] std::optional<std::pair<int64_t, std::string>> find_ch_share(std::string s, int64_t p, int64_t end) {
  if (al_fx_add(p, int64_t{4}) > end) {
    return std::nullopt;
  } else {
    const auto et = rd16(s, p);
    const auto el = rd16(s, al_fx_add(p, int64_t{2}));
    const auto vp = al_fx_add(p, int64_t{4});
    const auto nxt = al_fx_add(vp, el);
    if (nxt > end) {
      return std::nullopt;
    } else if ((et == int64_t{51}) && (el >= int64_t{6})) {
      const auto g = rd16(s, al_fx_add(vp, int64_t{2}));
      const auto kl = rd16(s, al_fx_add(vp, int64_t{4}));
      if (al_fx_add(al_fx_add(vp, int64_t{6}), kl) > nxt) {
        return std::nullopt;
      } else {
        return al_cons(g, al_sub(s, al_fx_add(vp, int64_t{6}), al_fx_add(al_fx_add(vp, int64_t{6}), kl)));
      }
    } else {
      return find_ch_share(s, nxt, end);
    }
  }
}

/// Build a complete RFC 9001 server handshake flight (SH + EE/Cert/CV/Fin) + server SecretSlots
/// answering client-ch for sni, orig-dcid, srv-scid, retry-scid ("" if no Retry), and 16-byte reset-token.
[[nodiscard]] r::Result<QsoSrvFlight, std::string> qso_build_server_flight(std::string client_ch, std::string sni, std::string orig_dcid, std::string srv_scid, std::string retry_scid, std::string reset_tok16, std::string srv_seed32) {
  if ((al_len(client_ch) < int64_t{45}) || (!(al_len(srv_seed32) == int64_t{32}))) {
    return r::err("ERR_ARG");
  } else {
    const auto ch_b = al_sub(client_ch, int64_t{4}, al_len(client_ch));
    const auto p1 = al_fx_add(int64_t{35}, al_at_c<34>(ch_b));
    const auto p2 = al_fx_add(al_fx_add(p1, int64_t{2}), rd16(ch_b, p1));
    const auto p3 = al_fx_add(al_fx_add(p2, int64_t{1}), al_at(ch_b, p2));
    const auto ex_end = al_fx_add(al_fx_add(p3, int64_t{2}), rd16(ch_b, p3));
    const auto ks = al_if((ex_end <= al_len(ch_b)), [&]() { return find_ch_share(ch_b, al_fx_add(p3, int64_t{2}), ex_end); }, [&]() { return nullptr; });
    if (al_is_null(ks)) {
      return r::err("ERR_PROTO");
    } else {
      const auto grp = al_head(ks);
      const auto cli_pub = al_tail(ks);
      const auto kex_r = [&]() -> AlVal {
        if (grp == int64_t{4588}) {
          (void)(kem::x25519_mlkem768_server_encaps(
            cli_pub,
            tc::hkdf_expand_label_h(int64_t{32}, srv_seed32, "qso srv m", "", int64_t{32}),
            tc::hkdf_expand_label_h(int64_t{32}, srv_seed32, "qso srv hyb x", "", int64_t{32})
          ));
          if (false) {
            return al_cons(kem::kemenc_ct(e), kem::kemenc_ss(e));
          }
          if (false) {
            return al_cons("", "");
          }
          return nullptr;
        } else {
          const auto xsk = tc::hkdf_expand_label_h(int64_t{32}, srv_seed32, "qso srv x", "", int64_t{32});
          (void)(c::x25519(xsk, cli_pub));
          if (false) {
            (void)(c::x25519_base(xsk));
            if (false) {
              return al_cons(pk, ss);
            }
            if (false) {
              return al_cons("", "");
            }
            return nullptr;
          }
          if (false) {
            return al_cons("", "");
          }
          return nullptr;
        }
      }();
      const auto srv_share = al_head(kex_r);
      const auto ss = al_tail(kex_r);
      if (al_len(ss) == int64_t{0}) {
        return r::err("ERR_PROTO");
      } else {
        const auto srnd = tc::hkdf_expand_label_h(int64_t{32}, srv_seed32, "qso sh rnd", "", int64_t{32});
        const auto sh_exts = al_cat(tls_ext(int64_t{43}, u16be(int64_t{772})), tls_ext(int64_t{51}, al_cat(u16be(grp), vec16(srv_share))));
        const auto sh = hs_wrap(
          int64_t{2},
          al_cat(u16be(int64_t{771}), srnd, al_bytes_byte(int64_t{0}), u16be(int64_t{4865}), al_bytes_byte(int64_t{0}), vec16(sh_exts))
        );
        const auto tr_sh = al_cat(client_ch, sh);
        const auto th_sh = c::sha256(tr_sh);
        const auto early = c::hkdf_extract(zbytes(int64_t{32}), zbytes(int64_t{32}));
        const auto d0 = tc::derive_secret_h(int64_t{32}, early, "derived", "");
        const auto hs_sec = c::hkdf_extract(d0, ss);
        const auto c_hs = tc::hkdf_expand_label_h(int64_t{32}, hs_sec, "c hs traffic", th_sh, int64_t{32});
        const auto s_hs = tc::hkdf_expand_label_h(int64_t{32}, hs_sec, "s hs traffic", th_sh, int64_t{32});
        const auto ed_seed = tc::hkdf_expand_label_h(int64_t{32}, srv_seed32, "qso leaf ed25519", "", int64_t{32});
        const auto ed_pub = [&]() -> AlVal {
          (void)(c::ed25519_public_key(ed_seed));
          if (false) {
            return p;
          }
          if (false) {
            return "";
          }
          return nullptr;
        }();
        const auto dn = al_list(al_cons("CN", sni));
        const auto spec = x509::make_certbuildspec(
          int64_t{1},
          dn,
          dn,
          int64_t{1700000000},
          int64_t{1900000000},
          nullptr,
          nullptr,
          int64_t{0},
          xext::ku_digital_signature(),
          al_list(xext::oid_eku_server_auth()),
          al_list(sni),
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr
        );
        const auto leaf_der = [&]() -> AlVal {
          (void)(x509::x509_build_cert(spec, xext::pked25519(ed_pub), x509::prived25519(ed_seed, ed_pub)));
          if (false) {
            return d;
          }
          if (false) {
            return "";
          }
          return nullptr;
        }();
        const auto leaf_cert = [&]() -> AlVal {
          (void)(x509::x509_parse_der(leaf_der));
          if (false) {
            return ct;
          }
          if (false) {
            throw std::runtime_error(al_str(e));
          }
          return nullptr;
        }();
        const auto leaf_pin = c::sha256(xext::x509cert_spki_der(leaf_cert));
        const auto srv_tp = al_cat(tp_bytes(int64_t{0}, orig_dcid), al_if((al_len(reset_tok16) == int64_t{16}), [&]() { return tp_bytes(int64_t{2}, reset_tok16); }, [&]() { return ""; }), tp_int(int64_t{4}, int64_t{1048576}), tp_int(int64_t{5}, int64_t{262144}), tp_int(int64_t{6}, int64_t{262144}), tp_int(int64_t{7}, int64_t{262144}), tp_int(int64_t{8}, int64_t{100}), tp_int(int64_t{9}, int64_t{100}), tp_bytes(int64_t{15}, srv_scid), al_if((al_len(retry_scid) > int64_t{0}), [&]() { return tp_bytes(int64_t{16}, retry_scid); }, [&]() { return ""; }));
        const auto ee = hs_wrap(
          int64_t{8},
          vec16(al_cat(tls_ext(int64_t{16}, vec16(al_cat(al_bytes_byte(int64_t{2}), "h3"))), tls_ext(int64_t{57}, srv_tp)))
        );
        const auto cert_msg = hs_wrap(
          int64_t{11},
          al_cat(al_bytes_byte(int64_t{0}), vec24(al_cat(vec24(leaf_der), u16be(int64_t{0}))))
        );
        const auto tr_ct = al_cat(tr_sh, ee, cert_msg);
        const auto cv_msg_bytes = al_cat("                                                                ", "TLS 1.3, server CertificateVerify", al_bytes_byte(int64_t{0}), c::sha256(tr_ct));
        const auto cv_sig = [&]() -> AlVal {
          (void)(c::ed25519_sign(ed_seed, cv_msg_bytes));
          if (false) {
            return sg;
          }
          if (false) {
            return "";
          }
          return nullptr;
        }();
        const auto cv = hs_wrap(int64_t{15}, al_cat(u16be(int64_t{2055}), vec16(cv_sig)));
        const auto tr_cv = al_cat(tr_ct, cv);
        const auto sfin = hs_wrap(int64_t{20}, tc::tls13_finished_verify(s_hs, c::sha256(tr_cv)));
        const auto tr_sf = al_cat(tr_cv, sfin);
        const auto th_sf = c::sha256(tr_sf);
        const auto d1 = tc::derive_secret_h(int64_t{32}, hs_sec, "derived", "");
        const auto master = c::hkdf_extract(d1, zbytes(int64_t{32}));
        const auto c_ap = tc::hkdf_expand_label_h(int64_t{32}, master, "c ap traffic", th_sf, int64_t{32});
        const auto s_ap = tc::hkdf_expand_label_h(int64_t{32}, master, "s ap traffic", th_sf, int64_t{32});
        const auto s_ap_sl = secret_slot_from_bytes(s_ap);
        const auto c_ap_sl = secret_slot_from_bytes(c_ap);
        const auto tx_hp = secret_slot_hkdf_expand(
          int64_t{1},
          s_ap_sl,
          hkdf_label_info(int64_t{16}, "quic hp", ""),
          int64_t{16}
        );
        const auto rx_hp = secret_slot_hkdf_expand(
          int64_t{1},
          c_ap_sl,
          hkdf_label_info(int64_t{16}, "quic hp", ""),
          int64_t{16}
        );
        const auto srv_app_sl = pack_1rtt_96(s_ap_sl, c_ap_sl, tx_hp, rx_hp);
        const auto srv_init_sl = derive_initial_pair_slot(orig_dcid);
        const auto c_hs_sl = secret_slot_from_bytes(c_hs);
        const auto s_hs_sl = secret_slot_from_bytes(s_hs);
        const auto srv_hs_sl = secret_slot_concat(c_hs_sl, s_hs_sl);
        [[maybe_unused]] const auto _w1 = wipe_sl(s_ap_sl);
        [[maybe_unused]] const auto _w2 = wipe_sl(c_ap_sl);
        [[maybe_unused]] const auto _w4 = wipe_sl(tx_hp);
        [[maybe_unused]] const auto _w5 = wipe_sl(rx_hp);
        [[maybe_unused]] const auto _w6 = wipe_sl(c_hs_sl);
        [[maybe_unused]] const auto _w7 = wipe_sl(s_hs_sl);
        return r::ok(
          make_qsosrvflight(
            sh,
            al_cat(ee, cert_msg, cv, sfin),
            srv_init_sl,
            srv_hs_sl,
            srv_app_sl,
            leaf_pin,
            ed_pub
          )
        );
      }
    }
  }
}

/// Server-side 1-RTT seal using server 96 B SecretSlot ([0..32) = s_ap).
[[nodiscard]] std::optional<std::string> qso_srv_seal_1rtt(int64_t srv_app_sl, int64_t pn, std::string hdr, std::string pt) {
  return seal_from_sec_slice(srv_app_sl, int64_t{0}, pn, hdr, pt);
}

/// Server-side 1-RTT open using server 96 B SecretSlot ([32..64) = c_ap).
[[nodiscard]] std::optional<std::string> qso_srv_open_1rtt(int64_t srv_app_sl, int64_t pn, std::string hdr, std::string ct) {
  return open_from_sec_slice(srv_app_sl, int64_t{32}, pn, hdr, ct);
}

/// Advance server 96 B SecretSlot (tx and/or rx) by one RFC 9001 Key Update generation, wiping old slot.
[[nodiscard]] int64_t qso_srv_ku_advance_bang(int64_t srv_app_sl, bool adv_tx, bool adv_rx) {
  const auto old_tx = secret_slot_slice(srv_app_sl, int64_t{0}, int64_t{32});
  const auto old_rx = secret_slot_slice(srv_app_sl, int64_t{32}, int64_t{32});
  const auto tx_hp = secret_slot_slice(srv_app_sl, int64_t{64}, int64_t{16});
  const auto rx_hp = secret_slot_slice(srv_app_sl, int64_t{80}, int64_t{16});
  const auto new_tx = [&]() -> AlVal {
    if (adv_tx) {
      return secret_slot_hkdf_expand(
        int64_t{1},
        old_tx,
        hkdf_label_info(int64_t{32}, "quic ku", ""),
        int64_t{32}
      );
    } else {
      return old_tx;
    }
  }();
  const auto new_rx = [&]() -> AlVal {
    if (adv_rx) {
      return secret_slot_hkdf_expand(
        int64_t{1},
        old_rx,
        hkdf_label_info(int64_t{32}, "quic ku", ""),
        int64_t{32}
      );
    } else {
      return old_rx;
    }
  }();
  const auto new_sl = pack_1rtt_96(new_tx, new_rx, tx_hp, rx_hp);
  [[maybe_unused]] const auto _w1 = al_if(adv_tx, [&]() { return wipe_sl(new_tx); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _w2 = al_if(adv_rx, [&]() { return wipe_sl(new_rx); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _w3 = wipe_sl(old_tx);
  [[maybe_unused]] const auto _w4 = wipe_sl(old_rx);
  [[maybe_unused]] const auto _w6 = wipe_sl(tx_hp);
  [[maybe_unused]] const auto _w7 = wipe_sl(rx_hp);
  [[maybe_unused]] const auto _w8 = wipe_sl(srv_app_sl);
  return new_sl;
}

}  // namespace acr_quic_sansio_core

