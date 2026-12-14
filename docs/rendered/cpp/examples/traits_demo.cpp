// [Alien pure view (cpp) | 41 fns, 3 structs | 3 effectful]

#include <any>
#include <concepts>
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
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }

struct Score;
struct MemStore;
template <typename S = AlVal>
struct Layered;

/// Named record ordered by points first and tag second, showing traits over a user struct type.
struct Score {
  std::string tag;
  int64_t pts;
};

[[nodiscard]] inline Score make_score(std::string tag, int64_t pts) {
  return Score{std::move(tag), std::move(pts)};
}

/// Total order over one type: cmp returns a negative, zero, or positive i64 like strcmp.
[[nodiscard]] int64_t cmp(int64_t x, int64_t y);
[[nodiscard]] int64_t cmp(std::string x, std::string y);
[[nodiscard]] int64_t cmp(Score x, Score y);

// Alien trait Ord: statically monomorphized, zero runtime dispatch.
template <typename A>
concept Ord = requires(A cmp_x, A cmp_y) {
  { cmp(cmp_x, cmp_y) } -> std::convertible_to<int64_t>;
};

/// Rendering of one type to a stable, human-readable string.
[[nodiscard]] std::string show(int64_t x);
[[nodiscard]] std::string show(std::string x);
[[nodiscard]] std::string show(Score x);

// Alien trait Show: statically monomorphized, zero runtime dispatch.
template <typename A>
concept Show = requires(A show_x) {
  { show(show_x) } -> std::convertible_to<std::string>;
};

struct ShowDyn {
  virtual ~ShowDyn() = default;
  virtual std::string show() const = 0;
};

template <typename T>
struct ShowDynModel final : ShowDyn {
  T recv;
  explicit ShowDynModel(T r) : recv(std::move(r)) {}
  std::string show() const override {
    return ::show(recv);
  }
};

template <typename T>
[[nodiscard]] inline std::shared_ptr<ShowDyn> make_show_dyn(T x) {
  return std::make_shared<ShowDynModel<std::decay_t<T>>>(std::move(x));
}

/// Structural record with an optional :note key, checked statically on map literals and updates.
using ScoreRec = AlMap /* record {:note?: std::string, :pts: int64_t, :tag: std::string} */;

/// Multi-parameter conversion trait resolved at compile time from argument and expected types.
// Alien trait Convert<A, B>
template <typename A, typename B>
struct Convert;

/// Sequence trait with an associated element type Elem, avoiding extra type parameters on callers.
// Alien trait Seq<C> (associated types: Elem)
template <typename C>
struct Seq;

/// Key-value source whose lookups perform effect !e: each impl binds !e, to !pure for an in-memory map or
/// to a capability for an effectful source (the !fs-ro FileStore of examples/traits_fs_demo.aln).
[[nodiscard]] std::optional<std::string> store_get(MemStore x, std::string k);
template <typename S = AlVal>
[[nodiscard]] std::optional<std::string> store_get(Layered<S> x, std::string k);

// Alien trait Store: statically monomorphized, zero runtime dispatch.
// Effects: !e
template <typename S>
concept Store = requires(S store_get_x, std::string store_get_k) {
  { store_get(store_get_x, store_get_k) } -> std::convertible_to<std::optional<std::string>>;
};

struct StoreDyn {
  virtual ~StoreDyn() = default;
  virtual std::optional<std::string> store_get(std::string k) const = 0;
};

template <typename T>
struct StoreDynModel final : StoreDyn {
  T recv;
  explicit StoreDynModel(T r) : recv(std::move(r)) {}
  std::optional<std::string> store_get(std::string k) const override {
    return ::store_get(recv, std::move(k));
  }
};

template <typename T>
[[nodiscard]] inline std::shared_ptr<StoreDyn> make_store_dyn(T x) {
  return std::make_shared<StoreDynModel<std::decay_t<T>>>(std::move(x));
}

/// Pure in-memory store.
struct MemStore {
  std::unordered_map<std::string, std::string> m;
};

[[nodiscard]] inline MemStore make_memstore(std::unordered_map<std::string, std::string> m) {
  return MemStore{std::move(m)};
}

/// Overlay store: a pure top map consulted before a base store of any type and any effects.
template <typename S>
struct Layered {
  std::unordered_map<std::string, std::string> top;
  S base;
};

template <typename S>
[[nodiscard]] inline Layered<S> make_layered(std::unordered_map<std::string, std::string> top, S base) {
  return Layered<S>{std::move(top), std::move(base)};
}

template <>
struct Convert<int64_t, std::string> {
  [[nodiscard]] static std::string convert(int64_t x);
};

template <>
struct Convert<Score, std::string> {
  [[nodiscard]] static std::string convert(Score x);
};

template <typename A>
struct Seq<std::vector<A>> {
  using Elem = A;
  [[nodiscard]] static std::optional<A> seq_head(std::vector<A> xs);
  [[nodiscard]] static int64_t seq_len(std::vector<A> xs);
};

template <>
struct Seq<std::string> {
  using Elem = int64_t;
  [[nodiscard]] static std::optional<int64_t> seq_head(std::string xs);
  [[nodiscard]] static int64_t seq_len(std::string xs);
};

/// Three-way integer comparison normalized to -1/0/1, contracted so callers may rely on the sign
/// alone and never on a subtraction that could overflow the 61-bit fixnum range.
// local
[[nodiscard]] int64_t i64_cmp(int64_t x, int64_t y) {
  const int64_t result = [&]() -> int64_t {
    if (x < y) {
      return int64_t{-1};
    } else if (x > y) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  }();
  al_assert(((result >= int64_t{-1}) && (result <= int64_t{1})), "ensures");
  return result;
}

// Alien impl (Ord i64)
[[nodiscard]] int64_t cmp(int64_t x, int64_t y) {
  return i64_cmp(x, y);
}

// Alien impl (Show i64)
[[nodiscard]] std::string show(int64_t x) {
  return al_str(x);
}

/// Compares two strings byte by byte from index i, the loop behind the (Ord str) impl.
// local
[[nodiscard]] int64_t str_cmp_at(std::string x, std::string y, int64_t i) {
  // decreases: (al_len(x) - i)
  al_assert(((i >= int64_t{0}) && (i <= al_len(x))), "requires");
  if ((i >= al_len(x)) && (i >= al_len(y))) {
    return int64_t{0};
  } else if (i >= al_len(x)) {
    return int64_t{-1};
  } else if (i >= al_len(y)) {
    return int64_t{1};
  } else if (al_at(x, i) < al_at(y, i)) {
    return int64_t{-1};
  } else if (al_at(x, i) > al_at(y, i)) {
    return int64_t{1};
  } else {
    return str_cmp_at(x, y, (i + int64_t{1}));
  }
}

// Alien impl (Ord str)
[[nodiscard]] int64_t cmp(std::string x, std::string y) {
  return str_cmp_at(x, y, int64_t{0});
}

// Alien impl (Show str)
[[nodiscard]] std::string show(std::string x) {
  return x;
}

// Alien impl (Ord score)
[[nodiscard]] int64_t cmp(Score x, Score y) {
  const auto d = cmp(x.pts, y.pts);
  if (d == int64_t{0}) {
    return cmp(x.tag, y.tag);
  } else {
    return d;
  }
}

// Alien impl (Show score)
[[nodiscard]] std::string show(Score x) {
  return al_cat(x.tag, ":", al_str(x.pts));
}

/// Reverses one element list onto acc in a single tail-recursive pass, the loop every worker shares.
// local
template <typename A = AlVal>
[[nodiscard]] std::vector<A> rev_onto(std::vector<A> xs, std::vector<A> acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return rev_onto(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Reverses a list of runs, the same loop one level up, so each merge pass can rebuild in input order.
// local
template <typename A = AlVal>
[[nodiscard]] std::vector<std::vector<A>> rev_runs(std::vector<std::vector<A>> runs, std::vector<std::vector<A>> acc) {
  if (al_list_empty(runs)) {
    return acc;
  } else {
    return rev_runs(al_tail(runs), al_cons(al_head(runs), acc));
  }
}

/// Merges two Ord-sorted lists into one, accumulating in reverse to stay tail recursive and stable.
// local
template <Ord A>
[[nodiscard]] std::vector<A> merge_onto(std::vector<A> xs, std::vector<A> ys, std::vector<A> acc) {
  if (al_list_empty(xs)) {
    return rev_onto(acc, ys);
  } else if (al_list_empty(ys)) {
    return rev_onto(acc, xs);
  } else if (cmp(al_head(xs), al_head(ys)) <= int64_t{0}) {
    return merge_onto(al_tail(xs), ys, al_cons(al_head(xs), acc));
  } else {
    return merge_onto(xs, al_tail(ys), al_cons(al_head(ys), acc));
  }
}

/// Wraps one element as a one-element run, the base case every bottom-up merge starts from.
// local
template <typename A = AlVal>
[[nodiscard]] std::vector<A> one_run(A x) {
  return std::vector<A>{x};
}

/// Seeds the bottom-up sort with one single-element run per input element, in input order.
// local
template <typename A = AlVal>
[[nodiscard]] std::vector<std::vector<A>> singletons(std::vector<A> xs, std::vector<std::vector<A>> acc) {
  if (al_list_empty(xs)) {
    return rev_runs(acc, {});
  } else {
    return singletons(al_tail(xs), al_cons(one_run(al_head(xs)), acc));
  }
}

/// Merges adjacent run pairs once, halving the run count while preserving stability.
// local
template <Ord A>
[[nodiscard]] std::vector<std::vector<A>> merge_pass(std::vector<std::vector<A>> runs, std::vector<std::vector<A>> acc) {
  if (al_list_empty(runs)) {
    return rev_runs(acc, {});
  } else if (al_list_empty(al_tail(runs))) {
    return merge_pass(al_tail(runs), al_cons(merge_onto(al_head(runs), {}, {}), acc));
  } else {
    return merge_pass(
      al_tail(al_tail(runs)),
      al_cons(merge_onto(al_head(runs), al_head(al_tail(runs)), {}), acc)
    );
  }
}

/// Repeats merge passes until a single run remains, giving O(n log n) merges in O(1) stack.
// local
template <Ord A>
[[nodiscard]] std::vector<A> merge_rounds(std::vector<std::vector<A>> runs) {
  if (al_list_empty(runs)) {
    return {};
  } else if (al_list_empty(al_tail(runs))) {
    return al_head(runs);
  } else {
    return merge_rounds(merge_pass(runs, {}));
  }
}

/// Stable bottom-up merge sort for any Ord type, specialized per element type with no dispatch.
template <Ord A>
[[nodiscard]] std::vector<A> merge_sort(std::vector<A> xs) {
  return merge_rounds(singletons(xs, {}));
}

/// Clamps x into the inclusive lo..hi window of any Ord type, returning one of its three arguments.
template <Ord A>
[[nodiscard]] A clamp(A x, A lo, A hi) {
  const A result = [&]() -> A {
    if (cmp(x, lo) < int64_t{0}) {
      return lo;
    } else if (cmp(x, hi) > int64_t{0}) {
      return hi;
    } else {
      return x;
    }
  }();
  al_assert((al_equal(result, x) || al_equal(result, lo) || al_equal(result, hi)), "ensures");
  return result;
}

/// Applies an effect-annotated transform to every element, preserving order and the caller's effect.
// local
// effects: !e
template <typename A = AlVal>
[[nodiscard]] std::vector<A> map_onto(std::type_identity_t<std::function<A(A)>> f, std::vector<A> xs, std::vector<A> acc) {
  if (al_list_empty(xs)) {
    return rev_onto(acc, {});
  } else {
    return map_onto(f, al_tail(xs), al_cons(f(al_head(xs)), acc));
  }
}

/// Sorts first, then maps: one constrained generic that is generic in its element type and its effect.
// effects: !e
template <Ord A>
[[nodiscard]] std::vector<A> map_sorted(std::type_identity_t<std::function<A(A)>> f, std::vector<A> xs) {
  return map_onto(f, merge_sort(xs), {});
}

/// Joins shown elements with commas, the tail-recursive worker behind render.
// local
template <Show A>
[[nodiscard]] std::string show_onto(std::vector<A> xs, std::string acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return show_onto(
      al_tail(xs),
      (al_equal(acc, "") ? al_str(show(al_head(xs))) : al_str(al_cat(acc, ",", show(al_head(xs)))))
    );
  }
}

/// Renders any Show list as a single comma-separated line, so every demo row prints identically.
template <Show A>
[[nodiscard]] std::string render(std::vector<A> xs) {
  return show_onto(xs, "");
}

/// Doubles a score's points, the pure transform passed to map-sorted at the Score instance.
// local
[[nodiscard]] Score double_pts(Score s) {
  return make_score(s.tag, (int64_t{2} * s.pts));
}

/// Integer sample carrying duplicates and negatives, declared so its element type is inferable.
// local
[[nodiscard]] std::vector<int64_t> nums() {
  return std::vector<int64_t>{
    int64_t{42},
    int64_t{-7},
    int64_t{13},
    int64_t{0},
    int64_t{13},
    int64_t{99},
    int64_t{-7},
  };
}

/// String sample carrying a duplicate and a shared prefix, to exercise lexicographic byte order.
// local
[[nodiscard]] std::vector<std::string> fruits() {
  return std::vector<std::string>{"pear", "fig", "apple", "fig", "quince"};
}

/// Score roster whose ties on points are broken by tag, exercising both impls of the struct type.
// local
[[nodiscard]] std::vector<Score> roster() {
  return std::vector<Score>{
    make_score("mu", int64_t{30}),
    make_score("alpha", int64_t{12}),
    make_score("zeta", int64_t{30}),
    make_score("beta", int64_t{7}),
  };
}

[[nodiscard]] inline std::string Convert<int64_t, std::string>::convert(int64_t x) {
  return al_str(x);
}

[[nodiscard]] inline std::string Convert<Score, std::string>::convert(Score x) {
  return al_cat(x.tag, "=", al_str(x.pts));
}

/// Renders a ScoreRec structural record, including its optional :note when present.
// local
[[nodiscard]] std::string format_rec(ScoreRec x) {
  const auto note = al_map_get_or(x, al_sym(":note"), "");
  if (al_equal(note, "")) {
    return al_cat(al_get(x, al_sym(":tag")), ":", al_str(al_get(x, al_sym(":pts"))));
  } else {
    return al_cat(al_get(x, al_sym(":tag")), ":", al_str(al_get(x, al_sym(":pts"))), "[", note, "]");
  }
}

template <typename A>
[[nodiscard]] inline std::optional<A> Seq<std::vector<A>>::seq_head(std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return std::nullopt;
  } else {
    return al_head(xs);
  }
}

template <typename A>
[[nodiscard]] inline int64_t Seq<std::vector<A>>::seq_len(std::vector<A> xs) {
  return al_len(xs);
}

[[nodiscard]] inline std::optional<int64_t> Seq<std::string>::seq_head(std::string xs) {
  if (al_len(xs) == int64_t{0}) {
    return std::nullopt;
  } else {
    return al_at_c<0>(xs);
  }
}

[[nodiscard]] inline int64_t Seq<std::string>::seq_len(std::string xs) {
  return al_len(xs);
}

/// Returns the leading element of any Seq container, falling back to default d when empty.
template <typename C>
requires (requires { typename Seq<C>::Elem; Seq<C>::seq_head(std::declval<C>()); Seq<C>::seq_len(std::declval<C>()); })
[[nodiscard]] typename Seq<C>::Elem first_or(C xs, typename Seq<C>::Elem d) {
  const auto h = Seq<C>::seq_head(xs);
  if (al_is_null(h)) {
    return d;
  } else {
    return (*h);
  }
}

/// Row-polymorphic updater that replaces :tag while preserving every other key of the caller's record.
[[nodiscard]] AlMap /* record {:tag: std::string} open */ with_tag(AlMap /* record {:tag: std::string} open */ rec, std::string tag) {
  return al_put(rec, al_sym(":tag"), tag);
}

// Alien impl (Store memstore)
[[nodiscard]] std::optional<std::string> store_get(MemStore x, std::string k) {
  return al_narrow<std::optional<std::string>>(al_get(x.m, k));
}

// Alien impl (Store layered-s)
// requires: Store<S> (checked by Alien; these overloads are declared unconstrained above the concept so it can see them)
template <typename S = AlVal>
[[nodiscard]] std::optional<std::string> store_get(Layered<S> x, std::string k) {
  const auto h = al_get(x.top, k);
  if (al_truthy(h)) {
    return h;
  } else {
    return store_get(x.base, k);
  }
}

/// Effect-polymorphic lookup with a default: each specialization takes its store's effects, so the pure
/// instances below run under --caps none and an effectful store requires its capability at the caller.
// effects: !e
template <Store A>
[[nodiscard]] std::string fetch_or(A st, std::string k, std::string d) {
  const auto v = store_get(st, k);
  if (al_truthy(v)) {
    return v;
  } else {
    return d;
  }
}

/// Joins a heterogeneous list of (dyn Show) trait objects, each dispatched through its own pack's vtable.
// local
[[nodiscard]] std::string show_dyns(std::vector<std::shared_ptr<ShowDyn>> xs, std::string acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return show_dyns(
      al_tail(xs),
      [&]() -> AlVal {
        const auto s = al_head(xs)->show();
        if (al_equal(acc, "")) {
          return s;
        } else {
          return al_cat(acc, ",", s);
        }
      }()
    );
  }
}

/// First store in a (dyn Store) chain holding k, or d; one loop serves packs of different concrete types.
// local
[[nodiscard]] std::string dyn_fetch(std::vector<std::shared_ptr<StoreDyn>> xs, std::string k, std::string d) {
  if (al_list_empty(xs)) {
    return d;
  } else {
    const auto v = al_head(xs)->store_get(k);
    if (al_truthy(v)) {
      return v;
    } else {
      return dyn_fetch(al_tail(xs), k, d);
    }
  }
}

/// The Wave-T18B rows: effect-polymorphic lookups on a pure and a layered store, then the same Show and
/// Store traits used as runtime trait objects over heterogeneous element types.
// local
[[nodiscard]] std::vector<std::string> t18b_rows() {
  const MemStore mem = make_memstore(AlMap{{"lang", "alien"}, {"ed", "mem"}});
  const Layered<MemStore> layered = make_layered(AlMap{{"ed", "top"}}, mem);
  const std::vector<std::shared_ptr<ShowDyn>> shows = std::vector<std::shared_ptr<ShowDyn>>{
    make_show_dyn(int64_t{42}),
    make_show_dyn("fig"),
    make_show_dyn(make_score("mu", int64_t{30})),
  };
  const std::vector<std::shared_ptr<StoreDyn>> chain = std::vector<std::shared_ptr<StoreDyn>>{make_store_dyn(layered), make_store_dyn(mem)};
  return std::vector<std::string>{
    al_cat("fetch=", fetch_or(mem, "lang", "?"), "/", fetch_or(layered, "ed", "?"), "/", fetch_or(layered, "zz", "-")),
    al_cat("dyn=", show_dyns(shows, "")),
    al_cat("chain=", dyn_fetch(chain, "ed", "-"), "/", dyn_fetch(chain, "lang", "-"), "/", dyn_fetch(chain, "zz", "-")),
  };
}

/// One generic sort, one generic clamp, an effect-polymorphic map, and the Wave-T15 and Wave-T18B demos.
[[nodiscard]] std::vector<std::string> main_() {
  const std::vector<int64_t> clamped_i64 = std::vector<int64_t>{
    clamp(int64_t{42}, int64_t{0}, int64_t{10}),
    clamp(int64_t{-7}, int64_t{0}, int64_t{10}),
    clamp(int64_t{5}, int64_t{0}, int64_t{10}),
  };
  const std::vector<std::string> clamped_str = std::vector<std::string>{
    clamp(std::string("pear"), std::string("fig"), std::string("kiwi")),
    clamp(std::string("ant"), std::string("fig"), std::string("kiwi")),
  };
  const std::vector<Score> clamped_score = std::vector<Score>{
    clamp(
      make_score("mu", int64_t{30}),
      make_score("beta", int64_t{7}),
      make_score("alpha", int64_t{12})
    ),
  };
  const ScoreRec rec0 = AlMap{{al_sym(":tag"), "omega"}, {al_sym(":pts"), int64_t{42}}};
  const ScoreRec rec1 = with_tag(al_put(rec0, al_sym(":note"), "top"), "prime");
  const std::string conv_n = Convert<int64_t, std::string>::convert(int64_t{42});
  const std::string conv_s = Convert<Score, std::string>::convert(make_score("omega", int64_t{42}));
  const Score lead = first_or(merge_sort(roster()), make_score("none", int64_t{0}));
  const auto lead_byte = first_or(al_str("Alien"), int64_t{0});
  return al_append(al_list(
    render(merge_sort(nums())),
    render(merge_sort(fruits())),
    render(merge_sort(roster())),
    render(clamped_i64),
    render(clamped_str),
    render(clamped_score),
    render(map_sorted(double_pts, roster())),
    al_cat(conv_n, "/", conv_s),
    format_rec(rec1),
    al_cat(show(lead), "/", al_str(Seq<std::vector<Score>>::seq_len(roster()))),
    al_cat("b0=", al_str(lead_byte), "/len=", al_str(Seq<std::string>::seq_len("Alien")))
  ), t18b_rows());
}

