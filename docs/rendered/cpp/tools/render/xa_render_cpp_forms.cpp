// [Alien pure view (cpp) | 113 fns, 0 structs | 0 effectful]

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

template <typename T, typename U> struct al_box_accepts : std::is_same<T, U> {};
template <typename... Alts, typename U>
struct al_box_accepts<std::variant<Alts...>, U>
  : std::bool_constant<std::is_same_v<std::variant<Alts...>, U> || (std::is_same_v<Alts, U> || ...)> {};
template <typename T> struct AlBox {
  std::shared_ptr<T> ptr;
  AlBox() = default;
  AlBox(std::nullptr_t) : ptr(nullptr) {}
  AlBox(std::shared_ptr<T> p) : ptr(std::move(p)) {}
  template <typename U, std::enable_if_t<al_box_accepts<T, std::decay_t<U>>::value, int> = 0>
  AlBox(U&& v) : ptr(std::make_shared<T>(std::forward<U>(v))) {}
  const T& operator*() const { return *ptr; }
  T& operator*() { return *ptr; }
  const T* operator->() const { return ptr.get(); }
  T* operator->() { return ptr.get(); }
  explicit operator bool() const { return ptr != nullptr; }
  bool is_null() const { return ptr == nullptr; }
  operator const T&() const { return *ptr; }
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
template <typename T> struct al_is_tuple : std::false_type {};
template <typename... Ts> struct al_is_tuple<std::tuple<Ts...>> : std::true_type {};
template <typename T> inline auto al_first_val(T&& x) {
  using D = std::decay_t<T>;
  if constexpr (al_is_tuple<D>::value) {
    if constexpr (std::tuple_size_v<D> > 0) return std::get<0>(std::forward<T>(x));
    else return nullptr;
  } else {
    return std::forward<T>(x);
  }
}
template <typename T> inline const T& al_unbox(const T& x) { return x; }
template <typename... Alts> inline const std::variant<Alts...>& al_unbox(const AlBox<std::variant<Alts...>>& x) { return *x.ptr; }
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
template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }
[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }
inline AlVal al_recv() { return nullptr; }
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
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

[[nodiscard]] AlVal xar_cpp_pat_cond(auto pat, auto scrut, auto env, auto stbl);
[[nodiscard]] AlVal xar_cpp_pat_collect_binds(auto pat, auto access, auto env, auto stbl, auto acc);
[[nodiscard]] AlVal xar_cpp_render_match_clauses_loop(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto is_adt, auto multi_ret, auto done_var, auto acc);
[[nodiscard]] AlVal xar_cpp_sym_mut_in_p(auto sym, auto stbl);
[[nodiscard]] AlVal xar_cpp_strip_outer_parens(auto s);
[[nodiscard]] AlVal xar_cpp_render_stmts(auto stmts, auto mode, auto lvl, auto env, auto stbl, auto multi_ret, auto acc);
[[nodiscard]] bool xar_ty_mentions_tpset_p(auto ty, auto tpset);
[[nodiscard]] AlVal xar_cpp_collect_form_refs_in(auto expr, auto want, auto acc);
[[nodiscard]] AlVal xar_cpp_collect_form_refs(auto expr, auto acc);
[[nodiscard]] AlVal xar_cpp_ty_list_refs_set_p(auto tys, auto tset);
[[nodiscard]] AlVal xar_cpp_collect_ty_list_refs(auto tys, auto cand_set, auto acc);
[[nodiscard]] AlVal xar_cpp_mark_undef_refs(auto ks, auto defined, auto self_low, auto need_fwd);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_cpp_render_pass1(auto items, auto last_ty, auto all_tys, auto fwd_types, auto defined, auto split_mods, auto split_states, auto stbl, auto annotate, auto env, auto docmap, auto doc_pfx, auto acc);
[[nodiscard]] AlVal xar_cpp_render_pass2(auto items, auto last_val, auto split_states, auto stbl, auto annotate, auto env, auto docmap, auto doc_pfx, auto acc);
[[nodiscard]] AlVal xar_cpp_render_module_env(auto form, auto env, auto stbl, auto annotate, auto docmap, auto doc_pfx);

/// Compile a `(vec ...)` match pattern into a C++20 `al_is_vec` + length check conjoined with element predicates.
[[nodiscard]] AlVal xar_cpp_pat_vec(auto pats, auto idx, auto n, auto scrut, auto env, auto stbl, auto acc) {
  if (!al_is_pair(pats)) {
    const auto hdr = al_cat("al_is_vec(", scrut, ") && (al_len(", scrut, ") == ", xar_cpp_int_lit(n), ")");
    return al_cat("(", al_string_join(al_cons(hdr, al_reverse(acc)), " && "), ")");
  } else {
    return xar_cpp_pat_vec(
      al_tail(pats),
      al_fx_add(idx, int64_t{1}),
      n,
      scrut,
      env,
      stbl,
      al_cons(xar_cpp_pat_cond(
        al_head(pats),
        al_cat("al_at_c<", al_str(idx), ">(", scrut, ")"),
        env,
        stbl
      ), acc)
    );
  }
}

/// Check whether a C++20 scrutinee variable has a known static `std::variant` ADT type owning variant `hn`.
[[nodiscard]] AlVal xar_cpp_scrut_is_variant_p(auto scrut, auto hn, auto env, auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else {
    const auto [ak, _bk, _m, _tm] = xar_resolve_adt_var(hn, env, stbl);
    const auto adt_tname = al_if(al_is_null(ak), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__cpp_vowner_", ak)); });
    const auto lt = al_get(stbl, al_cat("__cpp_ltype_", scrut));
    return al_and(
      al_is_str(adt_tname),
      [&]() -> AlVal {
        return al_and(
          al_is_str(lt),
          [&]() -> AlVal {
            return al_and(
              (!(al_has(stbl, al_cat("__cpp_single_", ak)))),
              [&]() -> AlVal {
                return xar_cpp_type_matches_p(lt, adt_tname);
              }
            );
          }
        );
      }
    );
  }
}

/// Format a C++20 field access over a pointer `v->field` or value `v.field`.
[[nodiscard]] AlVal xar_cpp_field_access(auto base, auto is_ptr, auto raw_field, auto kw) {
  return al_cat(base, (al_truthy(is_ptr) ? "->" : "."), xar_cpp_sanitize_ident(raw_field, kw));
}

/// Test whether field `raw-field` on struct/variant `hn` was boxed in `AlBox<T>` during prescan.
[[nodiscard]] AlVal xar_cpp_pat_field_boxed_p(auto hn, auto raw_field, auto env, auto stbl) {
  if (al_is_null(stbl) || al_is_null(hn)) {
    return nullptr;
  } else {
    const auto bx = al_get(stbl, "__cpp_acc_boxed");
    if (al_is_null(bx)) {
      return nullptr;
    } else {
      const auto flow = al_string_downcase(raw_field);
      const auto cm = xar_env_curmod(env);
      const auto [tmod, mem] = xar_resolve_mod_sym(hn, true, env, stbl);
      const auto base = al_if((!al_is_null(tmod)), [&]() { return al_cat(tmod, "/", al_string_downcase(mem), "-", flow); }, [&]() { return al_cat(al_string_downcase(hn), "-", flow); });
      const auto cm_key = al_if(((!al_is_null(tmod)) || al_is_null(cm)), [&]() { return nullptr; }, [&]() { return al_cat(cm, "/", base); });
      return (al_has(bx, base) || ((!al_is_null(cm_key)) && al_has(bx, cm_key)));
    }
  }
}

/// Compile struct/ADT pattern sub-patterns into C++20 field predicates over a bound pointer or direct struct.
[[nodiscard]] AlVal xar_cpp_pat_struct_fields_direct(auto fields, auto args, auto base, auto is_ptr, auto env, auto stbl, auto acc) {
  if ((!al_is_pair(fields)) || (!al_is_pair(args))) {
    return al_reverse(acc);
  } else {
    const auto facc = xar_cpp_field_access(base, is_ptr, al_str(al_head(fields)), xar_cpp_stbl_kw(stbl));
    const auto sub = xar_cpp_pat_cond(al_head(args), facc, env, stbl);
    return xar_cpp_pat_struct_fields_direct(
      al_tail(fields),
      al_tail(args),
      base,
      is_ptr,
      env,
      stbl,
      al_if(al_equal(sub, "true"), [&]() { return acc; }, [&]() { return al_cons(sub, acc); })
    );
  }
}

/// Compile a nested struct/ADT variant pattern into a C++20 `al_get_if<T>` predicate conjoined with field predicates.
[[nodiscard]] AlVal xar_cpp_pat_struct(auto hn, auto fields, auto args, auto scrut, auto env, auto stbl) {
  const auto kw = xar_cpp_stbl_kw(stbl);
  const auto sname = xar_cpp_pat_struct_name(hn, scrut, env, stbl, kw);
  const auto is_single = xar_cpp_single_adt_p(hn, env, stbl);
  const auto direct = al_and(is_single, [&]() -> AlVal { return xar_cpp_scrut_is_struct_p(scrut, sname, stbl); });
  const auto use_std = xar_cpp_scrut_is_variant_p(scrut, hn, env, stbl);
  const auto get_expr = al_if(al_truthy(use_std), [&]() { return al_cat("std::get_if<", sname, ">(&", scrut, ")"); }, [&]() { return al_cat("al_get_if<", sname, ">(", scrut, ")"); });
  const auto hdr = al_if(al_truthy(direct), [&]() { return "true"; }, [&]() { return al_cat("(", get_expr, " != nullptr)"); });
  const auto base = al_if(al_truthy(direct), [&]() { return scrut; }, [&]() { return al_cat("(*", get_expr, ")"); });
  const auto subs = xar_cpp_pat_struct_fields_direct(fields, args, base, nullptr, env, stbl, nullptr);
  if (al_is_null(subs)) {
    return hdr;
  } else if (al_truthy(direct)) {
    if (al_is_null(al_tail(subs))) {
      return al_head(subs);
    } else {
      return al_cat("(", al_string_join(subs, " && "), ")");
    }
  } else {
    return al_cat("(", al_string_join(al_cons(hdr, subs), " && "), ")");
  }
}

/// Compile a quoted literal pattern into a C++20 equality test.
[[nodiscard]] AlVal xar_cpp_pat_quote_eq(auto q, auto scrut) {
  if (al_is_null(q)) {
    return al_cat("al_is_null(", scrut, ")");
  } else if (al_eq(q, true)) {
    return al_cat("al_eq(", scrut, ", true)");
  } else if (al_is_int(q) || al_truthy(xar_finite_f64_p(q)) || al_is_str(q) || al_is_sym(q)) {
    return al_cat("al_eq(", scrut, ", ", xar_cpp_render_quote(q), ")");
  } else {
    return al_cat("al_equal(", scrut, ", ", xar_cpp_render_quote(q), ")");
  }
}

/// Compile a single Alien `match` pattern into a C++20 boolean predicate expression over `scrut`, using `al_eq` for literal arms.
[[nodiscard]] AlVal xar_cpp_pat_cond(auto pat, auto scrut, auto env, auto stbl) {
  const auto null_fn = (((!al_is_null(stbl)) && al_truthy(al_get(stbl, al_cat("__cpp_is_list_", scrut)))) ? "al_list_empty(" : "al_is_null(");
  if (al_is_null(pat)) {
    return al_cat(null_fn, scrut, ")");
  } else if (al_eq(pat, true)) {
    return al_cat("al_eq(", scrut, ", true)");
  } else if (al_is_int(pat)) {
    return al_cat("al_eq(", scrut, ", ", xar_cpp_int_lit(pat), ")");
  } else if (al_is_f64(pat)) {
    if (al_truthy(xar_finite_f64_p(pat))) {
      return al_cat("al_eq(", scrut, ", ", xar_cpp_f64_lit(pat), ")");
    } else {
      return al_cat("al_equal(", scrut, ", ", xar_cpp_f64_lit(pat), ")");
    }
  } else if (al_is_str(pat)) {
    return al_cat("al_equal(", scrut, ", ", xar_cpp_escape_str(pat), ")");
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "nil")) {
      return al_cat(null_fn, scrut, ")");
    } else if (al_equal(nm, "t")) {
      return al_cat("al_eq(", scrut, ", true)");
    } else if (al_truthy(xar_cpp_keyword_sym_p(nm))) {
      return al_cat("al_eq(", scrut, ", al_sym(", xar_cpp_escape_str(nm), "))");
    } else if (al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
      return xar_cpp_pat_struct(nm, nullptr, nullptr, scrut, env, stbl);
    } else {
      return "true";
    }
  } else if (!al_is_pair(pat)) {
    return "true";
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("quote"))) {
    if (al_is_null(al_head(al_tail(pat)))) {
      return al_cat(null_fn, scrut, ")");
    } else {
      return xar_cpp_pat_quote_eq(al_head(al_tail(pat)), scrut);
    }
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return al_cat("al_equal(", scrut, ", ", xar_cpp_render_quote(pat), ")");
  } else if (al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "or")) {
      return xar_cpp_pat_or(args, scrut, env, stbl, nullptr);
    } else if (al_equal(hn, "cons")) {
      if (xar_proper_list_len(args) == int64_t{2}) {
        return al_cat("(al_is_pair(", scrut, ") && ", xar_cpp_pat_cond(al_head(args), al_cat("al_head(", scrut, ")"), env, stbl), " && ", xar_cpp_pat_cond(al_head(al_tail(args)), al_cat("al_tail(", scrut, ")"), env, stbl), ")");
      } else {
        return "false";
      }
    } else if (al_equal(hn, "list")) {
      return xar_cpp_pat_list(args, scrut, env, stbl);
    } else if (al_equal(hn, "vec")) {
      return xar_cpp_pat_vec(args, int64_t{0}, xar_proper_list_len(args), scrut, env, stbl, nullptr);
    } else if (al_truthy(xar_stbl_has_in_p(hn, env, stbl))) {
      return xar_cpp_pat_struct(hn, xar_stbl_get_fields_in(hn, env, stbl), args, scrut, env, stbl);
    } else {
      return "false";
    }
  } else {
    return "false";
  }
}

/// Collect pattern variable bindings from a `(vec ...)` pattern using indexed `al_at_c<idx>(scrut)` accessors.
[[nodiscard]] AlVal xar_cpp_pat_collect_vec_binds(auto pats, auto idx, auto access, auto env, auto stbl, auto acc) {
  if (!al_is_pair(pats)) {
    return acc;
  } else {
    return xar_cpp_pat_collect_vec_binds(
      al_tail(pats),
      al_fx_add(idx, int64_t{1}),
      access,
      env,
      stbl,
      xar_cpp_pat_collect_binds(
        al_head(pats),
        al_cat("al_at_c<", al_str(idx), ">(", access, ")"),
        env,
        stbl,
        acc
      )
    );
  }
}

/// Collect pattern variable bindings from struct/ADT fields over a bound pointer (`v->f`) or value (`v.f`), marking boxed fields.
[[nodiscard]] AlVal xar_cpp_pat_collect_struct_binds_direct(auto hn, auto fields, auto args, auto base, auto is_ptr, auto env, auto stbl, auto acc) {
  if ((!al_is_pair(fields)) || (!al_is_pair(args))) {
    return acc;
  } else {
    const auto fraw = al_str(al_head(fields));
    const auto facc = xar_cpp_field_access(base, is_ptr, fraw, xar_cpp_stbl_kw(stbl));
    const auto p = al_head(args);
    const auto acc2 = [&]() -> AlVal {
      if (al_is_sym(p) &&
        (!(al_equal(al_str(p), "_"))) &&
        (!(al_equal(al_str(p), "nil"))) &&
        (!(al_equal(al_str(p), "t"))) &&
        (!al_truthy(xar_cpp_keyword_sym_p(al_str(p)))) &&
        (!(al_truthy(xar_adt_zero_field_in_p(p, env, stbl))))) {
        return al_cons(std::vector<AlVal>{p, facc, xar_cpp_pat_field_boxed_p(hn, fraw, env, stbl)}, acc);
      } else {
        return xar_cpp_pat_collect_binds(p, facc, env, stbl, acc);
      }
    }();
    return xar_cpp_pat_collect_struct_binds_direct(
      hn,
      al_tail(fields),
      al_tail(args),
      base,
      is_ptr,
      env,
      stbl,
      acc2
    );
  }
}

/// Walk a `match` pattern and accumulate `#(var access-expr is-boxed)` triples for every non-wildcard pattern variable.
[[nodiscard]] AlVal xar_cpp_pat_collect_binds(auto pat, auto access, auto env, auto stbl, auto acc) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return acc;
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_truthy(xar_cpp_keyword_sym_p(nm)) ||
      al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
      return acc;
    } else {
      return al_cons(std::vector<AlVal>{pat, access, nullptr}, acc);
    }
  } else if (!al_is_pair(pat)) {
    return acc;
  } else if (al_is_sym(al_head(pat)) &&
    (al_eq(al_head(pat), al_sym("quote")) ||
      al_eq(al_head(pat), al_sym("__xa_vec_lit")) ||
      al_eq(al_head(pat), al_sym("or")))) {
    return acc;
  } else if (al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "cons") && (xar_proper_list_len(args) == int64_t{2})) {
      return xar_cpp_pat_collect_binds(
        al_head(al_tail(args)),
        al_cat("al_tail(", access, ")"),
        env,
        stbl,
        xar_cpp_pat_collect_binds(
          al_head(args),
          al_cat("al_head(", access, ")"),
          env,
          stbl,
          acc
        )
      );
    } else if (al_equal(hn, "list")) {
      return xar_cpp_pat_collect_list_binds(args, access, env, stbl, acc);
    } else if (al_equal(hn, "vec")) {
      return xar_cpp_pat_collect_vec_binds(args, int64_t{0}, access, env, stbl, acc);
    } else if (al_truthy(xar_stbl_has_in_p(hn, env, stbl))) {
      const auto sname = xar_cpp_pat_struct_name(hn, access, env, stbl, xar_cpp_stbl_kw(stbl));
      const auto is_single = xar_cpp_single_adt_p(hn, env, stbl);
      const auto direct = al_and(is_single, [&]() -> AlVal { return xar_cpp_scrut_is_struct_p(access, sname, stbl); });
      const auto use_std = xar_cpp_scrut_is_variant_p(access, hn, env, stbl);
      const auto base = [&]() -> AlVal {
        if (al_truthy(direct)) {
          return access;
        } else if (al_truthy(use_std)) {
          return al_cat("(*std::get_if<", sname, ">(&", access, "))");
        } else {
          return al_cat("(*al_get_if<", sname, ">(", access, "))");
        }
      }();
      return xar_cpp_pat_collect_struct_binds_direct(
        hn,
        xar_stbl_get_fields_in(hn, env, stbl),
        args,
        base,
        nullptr,
        env,
        stbl,
        acc
      );
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/// Test whether raw symbol name starts with `_` (intentional unused binder convention) so C++20 emits `[[maybe_unused]]`.
[[nodiscard]] AlVal xar_cpp_under_prefixed_p(auto sym) {
  return al_and(
    al_is_sym(sym),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_str(sym);
        return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{95}));
      }();
    }
  );
}

/// Emit pattern variable bindings for a C++20 `match` arm, unwrapping `AlBox<std::variant<...>>` via `al_unbox` and respecting `setq` mutability and `[[maybe_unused]]`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_cpp_emit_pat_binds(auto bnds, auto lvl, auto env, auto stbl, auto body_refs, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(env, stbl, al_bytes_concat(al_reverse(acc)));
  } else {
    const auto b = al_head(bnds);
    const auto sym = al_at_c<0>(b);
    const auto rhs0 = al_at_c<1>(b);
    const auto is_box = al_at_c<2>(b);
    const auto rhs = al_if(al_truthy(is_box), [&]() { return al_cat("al_unbox(", rhs0, ")"); }, [&]() { return rhs0; });
    const auto pad = xar_cpp_indent(lvl);
    const auto is_mut = xar_cpp_sym_mut_in_p(sym, stbl);
    const auto is_unused = al_or(
      xar_cpp_under_prefixed_p(sym),
      [&]() -> AlVal {
        return ((!al_is_null(body_refs)) && al_is_sym(sym) && (!(al_has(body_refs, al_str(sym)))));
      }
    );
    const auto mu_pfx = (al_truthy(is_unused) ? "[[maybe_unused]] " : "");
    const auto c_pfx = (al_truthy(is_mut) ? "" : "const ");
    const auto [nm, env2] = xar_cpp_env_alloc(sym, env);
    const auto stbl2 = al_if((al_truthy(is_box) && (!al_is_null(stbl))), [&]() { return al_put(stbl, al_cat("__cpp_ltype_", nm), "AlBox<>"); }, [&]() { return stbl; });
    return xar_cpp_emit_pat_binds(
      al_tail(bnds),
      lvl,
      env2,
      stbl2,
      body_refs,
      al_cons(al_cat(pad, mu_pfx, c_pfx, "auto ", nm, " = ", rhs, ";\n"), acc)
    );
  }
}

/// Inspect whether a top-level `match` pattern is a direct struct or ADT variant pattern for `std::get_if`/`al_get_if`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xar_cpp_match_struct_pat_info(auto pat, auto scrut, auto env, auto stbl) {
  const auto kw = xar_cpp_stbl_kw(stbl);
  if (al_is_sym(pat) && al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
    const auto hn = al_str(pat);
    const auto sname = xar_cpp_pat_struct_name(hn, scrut, env, stbl, kw);
    const auto is_single = xar_cpp_single_adt_p(hn, env, stbl);
    const auto direct = al_and(is_single, [&]() -> AlVal { return xar_cpp_scrut_is_struct_p(scrut, sname, stbl); });
    const auto use_std = xar_cpp_scrut_is_variant_p(scrut, hn, env, stbl);
    return std::make_tuple(true, hn, sname, nullptr, nullptr, direct, use_std);
  } else if (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    al_truthy(xar_stbl_has_in_p(al_str(al_head(pat)), env, stbl))) {
    const auto hn = al_str(al_head(pat));
    const auto sname = xar_cpp_pat_struct_name(hn, scrut, env, stbl, kw);
    const auto fields = xar_stbl_get_fields_in(hn, env, stbl);
    const auto is_single = xar_cpp_single_adt_p(hn, env, stbl);
    const auto direct = al_and(is_single, [&]() -> AlVal { return xar_cpp_scrut_is_struct_p(scrut, sname, stbl); });
    const auto use_std = xar_cpp_scrut_is_variant_p(scrut, hn, env, stbl);
    return std::make_tuple(true, hn, sname, fields, al_tail(pat), direct, use_std);
  } else {
    return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
  }
}

/// Non-truncating whitespace flattener for inline C++20 guard lambdas that preserves spaces inside string literals.
[[nodiscard]] AlVal xar_cpp_flatten_ws_loop(auto s, auto i, auto n, auto seg, auto in_str, auto esc, auto in_ws, auto acc) {
  if (i >= n) {
    const auto acc2 = al_if(((!al_truthy(in_ws)) && (i > seg)), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
    const auto acc3 = al_if((al_is_pair(acc2) && al_equal(al_head(acc2), " ")), [&]() { return al_tail(acc2); }, [&]() { return acc2; });
    return al_bytes_concat(al_reverse(acc3));
  } else {
    const auto cc = al_at(s, i);
    if (al_truthy(in_str)) {
      if (al_truthy(esc)) {
        return xar_cpp_flatten_ws_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          seg,
          true,
          nullptr,
          nullptr,
          acc
        );
      } else if (cc == int64_t{92}) {
        return xar_cpp_flatten_ws_loop(s, al_fx_add(i, int64_t{1}), n, seg, true, true, nullptr, acc);
      } else if (cc == int64_t{34}) {
        return xar_cpp_flatten_ws_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          seg,
          nullptr,
          nullptr,
          nullptr,
          acc
        );
      } else {
        return xar_cpp_flatten_ws_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          seg,
          true,
          nullptr,
          nullptr,
          acc
        );
      }
    } else if (cc == int64_t{34}) {
      return xar_cpp_flatten_ws_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        seg,
        true,
        nullptr,
        nullptr,
        acc
      );
    } else if ((cc == int64_t{10}) || (cc == int64_t{13})) {
      const auto acc2 = al_if(((!al_truthy(in_ws)) && (i > seg)), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
      const auto acc3 = al_if((al_truthy(in_ws) || al_is_null(acc2)), [&]() { return acc2; }, [&]() { return al_cons(" ", acc2); });
      return xar_cpp_flatten_ws_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        nullptr,
        nullptr,
        true,
        acc3
      );
    } else if (al_truthy(in_ws) && ((cc == int64_t{32}) || (cc == int64_t{9}))) {
      return xar_cpp_flatten_ws_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        nullptr,
        nullptr,
        true,
        acc
      );
    } else {
      return xar_cpp_flatten_ws_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_if(al_truthy(in_ws), [&]() { return i; }, [&]() { return seg; }),
        nullptr,
        nullptr,
        nullptr,
        acc
      );
    }
  }
}

/// Flatten multi-line C++20 statements onto a single line without any length truncation.
[[nodiscard]] AlVal xar_cpp_flatten_ws(auto s) {
  return xar_cpp_flatten_ws_loop(
    s,
    int64_t{0},
    al_len(s),
    int64_t{0},
    nullptr,
    nullptr,
    true,
    nullptr
  );
}

/// Render a `:when` guard expression with pattern bindings available inside a non-truncating C++20 IIFE predicate.
[[nodiscard]] AlVal xar_cpp_render_guard_with_binds(auto guard, auto bnds, auto env, auto stbl) {
  if (al_is_null(bnds)) {
    return xar_cpp_render_cond(guard, env, stbl);
  } else {
    const auto grefs = xar_cpp_collect_form_refs(guard, AlMap{});
    const auto cap = xar_cpp_cap_ref(stbl);
    const auto stbl_in = xar_cpp_stbl_in_fn(stbl);
    const auto [env2, stbl2, bnd_s] = xar_cpp_emit_pat_binds(bnds, int64_t{0}, env, stbl_in, grefs, nullptr);
    const auto gstr = xar_cpp_render_cond(guard, env2, stbl2);
    return al_cat(cap, "() -> bool { ", xar_cpp_flatten_ws(bnd_s), " return ", gstr, "; }()");
  }
}

/// Emit a C++20 fallback statement when a `match`, `cond`, or `if` block ends without matching in return mode.
[[nodiscard]] AlVal xar_cpp_emit_nil_fallback(auto mode, auto lvl, auto env, auto stbl, [[maybe_unused]] auto _multi_ret) {
  const auto pad = xar_cpp_indent(lvl);
  const auto rty0 = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__cpp_cur_ret_ty"); });
  const auto rty = xar_cpp_resolve_alias(rty0, env, stbl);
  if (al_equal(mode, "void")) {
    return "";
  } else if (al_is_str(rty) && al_string_eq_at(rty, int64_t{0}, "std::optional<")) {
    return al_cat(pad, "return std::nullopt;\n");
  } else if (al_is_str(rty) && al_equal(rty, "bool")) {
    return al_cat(pad, "return false;\n");
  } else if (al_equal(mode, "ret-typed")) {
    return al_cat(pad, "return {};\n");
  } else {
    return al_cat(pad, "return nullptr;\n");
  }
}

/// Emit C++20 `if` arms for expanded alternatives of a guarded `(or ...)` pattern.
[[nodiscard]] AlVal xar_cpp_render_match_or_guarded(auto scrut, auto alts, auto guard, auto body, auto rem, auto mode, auto lvl, auto env, auto stbl, auto first, auto is_adt, auto multi_ret, auto done_var, auto prev_conds, auto acc) {
  if (al_is_null(alts)) {
    const auto acc2 = al_if(al_truthy(first), [&]() { return acc; }, [&]() { return al_cons(al_cat(xar_cpp_indent(lvl), "}\n"), acc); });
    return xar_cpp_render_match_clauses_loop(
      scrut,
      rem,
      mode,
      lvl,
      env,
      stbl,
      is_adt,
      multi_ret,
      done_var,
      acc2
    );
  } else {
    const auto pat = al_head(alts);
    const auto is_wild = al_or(
      al_eq(pat, al_sym("_")),
      [&]() -> AlVal {
        return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
      }
    );
    const auto cond_base = al_if(al_truthy(is_wild), [&]() { return "true"; }, [&]() { return xar_cpp_pat_cond(pat, scrut, env, stbl); });
    const auto base_true = al_equal(cond_base, "true");
    const auto pad = xar_cpp_indent(lvl);
    const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_cpp_pat_collect_binds(pat, scrut, env, stbl, nullptr)); });
    const auto brefs = xar_cpp_collect_form_refs(body, AlMap{});
    const auto [env2, stbl2, bnd_s] = xar_cpp_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, stbl, brefs, nullptr);
    const auto gstr = xar_cpp_render_guard_with_binds(guard, bnds, env, stbl);
    const auto c1 = al_if(al_truthy(base_true), [&]() { return gstr; }, [&]() { return al_cat(cond_base, " && ", gstr); });
    const auto c2 = xar_prepend_prev_negs(prev_conds, c1, "go");
    const auto c3 = al_if(al_is_null(done_var), [&]() { return c2; }, [&]() { return al_cat("!", done_var, " && (", c2, ")"); });
    const auto cond_s = xar_indent_cont(c3, pad);
    const auto mark = al_if(al_is_null(done_var), [&]() { return ""; }, [&]() { return al_cat(xar_cpp_indent(al_fx_add(lvl, int64_t{1})), done_var, " = true;\n"); });
    const auto bstr = xar_cpp_render_stmts(
      body,
      mode,
      al_fx_add(lvl, int64_t{1}),
      env2,
      stbl2,
      multi_ret,
      nullptr
    );
    const auto hdr = al_cat(pad, (al_truthy(first) ? "if (" : "} else if ("), cond_s, ") {\n");
    return xar_cpp_render_match_or_guarded(
      scrut,
      al_tail(alts),
      guard,
      body,
      rem,
      mode,
      lvl,
      env,
      stbl,
      nullptr,
      is_adt,
      multi_ret,
      done_var,
      al_cons(cond_base, prev_conds),
      al_cons(bstr, al_cons(mark, al_cons(bnd_s, al_cons(hdr, acc))))
    );
  }
}

/// Check whether any clause in a `match` clause list carries a `:when` guard (used to add `done` flag in void mode).
[[nodiscard]] AlVal xar_cpp_match_has_guard_p(auto clauses) {
  if (!al_is_pair(clauses)) {
    return nullptr;
  } else if (!al_is_pair(al_head(clauses))) {
    return xar_cpp_match_has_guard_p(al_tail(clauses));
  } else {
    const auto [_p, has_g, _g, _b] = xar_split_match_clause(al_head(clauses));
    if (al_truthy(has_g)) {
      return true;
    } else {
      return xar_cpp_match_has_guard_p(al_tail(clauses));
    }
  }
}

/// Emit sequential C++20 `if` blocks for `match` clauses using `std::get_if<...>(&scrut)` / `al_get_if<...>(scrut)`.
[[nodiscard]] AlVal xar_cpp_render_match_clauses_loop(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto is_adt, auto multi_ret, auto done_var, auto acc) {
  if (!al_is_pair(clauses)) {
    return al_bytes_concat(al_reverse(al_cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_cpp_render_match_clauses_loop(
        scrut,
        rem,
        mode,
        lvl,
        env,
        stbl,
        is_adt,
        multi_ret,
        done_var,
        acc
      );
    } else {
      const auto [pat, has_g, guard, raw_body] = xar_split_match_clause(cl);
      const auto body = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      if (al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
        const auto alts = xar_pat_expand_ors_in(pat, env, stbl);
        if (al_truthy(has_g)) {
          return xar_cpp_render_match_or_guarded(
            scrut,
            alts,
            guard,
            body,
            rem,
            mode,
            lvl,
            env,
            stbl,
            true,
            is_adt,
            multi_ret,
            done_var,
            nullptr,
            acc
          );
        } else {
          return xar_cpp_render_match_clauses_loop(
            scrut,
            xar_or_plain_clauses(alts, body, rem),
            mode,
            lvl,
            env,
            stbl,
            is_adt,
            multi_ret,
            done_var,
            acc
          );
        }
      } else {
        const auto is_wild = al_or(
          al_eq(pat, al_sym("_")),
          [&]() -> AlVal {
            return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
          }
        );
        const auto pad = xar_cpp_indent(lvl);
        const auto pad1 = xar_cpp_indent(al_fx_add(lvl, int64_t{1}));
        const auto pad2 = xar_cpp_indent(al_fx_add(lvl, int64_t{2}));
        const auto mark1 = al_if(al_is_null(done_var), [&]() { return ""; }, [&]() { return al_cat(pad1, done_var, " = true;\n"); });
        const auto mark2 = al_if(al_is_null(done_var), [&]() { return ""; }, [&]() { return al_cat(pad2, done_var, " = true;\n"); });
        const auto done_pfx = al_if(al_is_null(done_var), [&]() { return ""; }, [&]() { return al_cat("!", done_var, " && "); });
        const auto brefs = [&]() -> AlVal {
          if (al_truthy(is_wild)) {
            return AlMap{};
          } else if (al_truthy(has_g)) {
            return xar_cpp_collect_form_refs(guard, xar_cpp_collect_form_refs(body, AlMap{}));
          } else {
            return xar_cpp_collect_form_refs(body, AlMap{});
          }
        }();
        const auto [is_sp, sp_hn, sname, fields, pargs, direct, use_std] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> {
          if (al_truthy(is_wild)) {
            return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
          } else {
            return xar_cpp_match_struct_pat_info(pat, scrut, env, stbl);
          }
        }();
        if (al_truthy(is_sp)) {
          if (al_truthy(direct)) {
            const auto sub_conds = xar_cpp_pat_struct_fields_direct(fields, pargs, scrut, nullptr, env, stbl, nullptr);
            const auto bnds = al_reverse(xar_cpp_pat_collect_struct_binds_direct(
              sp_hn,
              fields,
              pargs,
              scrut,
              nullptr,
              env,
              stbl,
              nullptr
            ));
            if (al_is_null(sub_conds) && (!al_truthy(has_g)) && al_is_null(done_var)) {
              const auto [env2, stbl2, bs0] = xar_cpp_emit_pat_binds(bnds, lvl, env, stbl, brefs, nullptr);
              const auto b0 = xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, nullptr);
              return al_bytes_concat(al_reverse(al_cons(b0, al_cons(bs0, acc))));
            } else {
              const auto sub_c = al_if(al_is_null(sub_conds), [&]() { return "true"; }, [&]() { return al_string_join(sub_conds, " && "); });
              const auto full_c = [&]() -> AlVal {
                if (al_is_null(done_var)) {
                  return sub_c;
                } else if (al_equal(sub_c, "true")) {
                  return al_cat("!", done_var);
                } else {
                  return al_cat("!", done_var, " && (", sub_c, ")");
                }
              }();
              const auto [env2, stbl2, bnd_s] = xar_cpp_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, stbl, brefs, nullptr);
              const auto inner = [&]() -> AlVal {
                if (al_truthy(has_g)) {
                  const auto gstr = xar_indent_cont(
                    xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)),
                    pad1
                  );
                  const auto bstr = xar_cpp_render_stmts(
                    body,
                    mode,
                    al_fx_add(lvl, int64_t{2}),
                    env2,
                    stbl2,
                    multi_ret,
                    nullptr
                  );
                  return al_cat(bnd_s, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n");
                } else {
                  return al_cat(bnd_s, mark1, xar_cpp_render_stmts(
                    body,
                    mode,
                    al_fx_add(lvl, int64_t{1}),
                    env2,
                    stbl2,
                    multi_ret,
                    nullptr
                  ));
                }
              }();
              const auto blk = al_cat(pad, "if (", xar_indent_cont(full_c, pad), ") {\n", inner, pad, "}\n");
              return xar_cpp_render_match_clauses_loop(
                scrut,
                rem,
                mode,
                lvl,
                env,
                stbl,
                is_adt,
                multi_ret,
                done_var,
                al_cons(blk, acc)
              );
            }
          } else {
            const auto [sv, env_s] = xar_cpp_env_alloc(al_sym("xar_v"), env);
            const auto get_call = al_if(al_truthy(use_std), [&]() { return al_cat("std::get_if<", sname, ">(&", scrut, ")"); }, [&]() { return al_cat("al_get_if<", sname, ">(", scrut, ")"); });
            const auto sub_conds = xar_cpp_pat_struct_fields_direct(fields, pargs, sv, true, env, stbl, nullptr);
            const auto bnds = al_reverse(xar_cpp_pat_collect_struct_binds_direct(
              sp_hn,
              fields,
              pargs,
              sv,
              true,
              env,
              stbl,
              nullptr
            ));
            const auto need_void = (al_is_null(sub_conds) && al_is_null(bnds));
            const auto cond_tail = [&]() -> AlVal {
              if (al_is_null(done_var) && al_is_null(sub_conds)) {
                return "";
              } else if (al_is_null(sub_conds)) {
                return al_cat("; !", done_var, " && ", sv, " != nullptr");
              } else {
                return al_cat("; ", done_pfx, sv, " != nullptr && ", al_if(al_is_null(al_tail(sub_conds)), [&]() { return al_head(sub_conds); }, [&]() { return al_cat("(", al_string_join(sub_conds, " && "), ")"); }));
              }
            }();
            const auto hdr = al_cat(pad, "if (const auto* ", sv, " = ", get_call, cond_tail, ") {\n");
            const auto [env2, stbl2, bnd_s] = xar_cpp_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env_s, stbl, brefs, nullptr);
            const auto vvoid = al_if(al_truthy(need_void), [&]() { return al_cat(pad1, "(void)", sv, ";\n"); }, [&]() { return ""; });
            const auto inner = [&]() -> AlVal {
              if (al_truthy(has_g)) {
                const auto gstr = xar_indent_cont(
                  xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)),
                  pad1
                );
                const auto bstr = xar_cpp_render_stmts(
                  body,
                  mode,
                  al_fx_add(lvl, int64_t{2}),
                  env2,
                  stbl2,
                  multi_ret,
                  nullptr
                );
                return al_cat(vvoid, bnd_s, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n");
              } else {
                return al_cat(vvoid, bnd_s, mark1, xar_cpp_render_stmts(
                  body,
                  mode,
                  al_fx_add(lvl, int64_t{1}),
                  env2,
                  stbl2,
                  multi_ret,
                  nullptr
                ));
              }
            }();
            const auto blk = al_cat(hdr, inner, pad, "}\n");
            return xar_cpp_render_match_clauses_loop(
              scrut,
              rem,
              mode,
              lvl,
              env,
              stbl,
              is_adt,
              multi_ret,
              done_var,
              al_cons(blk, acc)
            );
          }
        } else {
          const auto cond_base = al_if(al_truthy(is_wild), [&]() { return "true"; }, [&]() { return xar_cpp_pat_cond(pat, scrut, env, stbl); });
          const auto base_true = al_equal(cond_base, "true");
          const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_cpp_pat_collect_binds(pat, scrut, env, stbl, nullptr)); });
          if (al_truthy(base_true) && (!al_truthy(has_g)) && al_is_null(done_var)) {
            const auto [env2, stbl2, bs0] = xar_cpp_emit_pat_binds(bnds, lvl, env, stbl, brefs, nullptr);
            const auto b0 = xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, nullptr);
            return al_bytes_concat(al_reverse(al_cons(b0, al_cons(bs0, acc))));
          } else if (al_truthy(base_true) && (!al_truthy(has_g))) {
            const auto [env2, stbl2, bnd_s] = xar_cpp_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, stbl, brefs, nullptr);
            const auto bstr = xar_cpp_render_stmts(
              body,
              mode,
              al_fx_add(lvl, int64_t{1}),
              env2,
              stbl2,
              multi_ret,
              nullptr
            );
            const auto blk = al_cat(pad, "if (!", done_var, ") {\n", bnd_s, mark1, bstr, pad, "}\n");
            return al_bytes_concat(al_reverse(al_cons(blk, acc)));
          } else if (al_truthy(base_true)) {
            const auto [env2, stbl2, bnd_s] = xar_cpp_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, stbl, brefs, nullptr);
            const auto gstr = xar_indent_cont(
              xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)),
              pad1
            );
            const auto bstr = xar_cpp_render_stmts(
              body,
              mode,
              al_fx_add(lvl, int64_t{2}),
              env2,
              stbl2,
              multi_ret,
              nullptr
            );
            const auto blk = al_if(al_is_null(done_var), [&]() { return al_cat(pad, "{\n", bnd_s, pad1, "if (", gstr, ") {\n", bstr, pad1, "}\n", pad, "}\n"); }, [&]() { return al_cat(pad, "if (!", done_var, ") {\n", bnd_s, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n", pad, "}\n"); });
            return xar_cpp_render_match_clauses_loop(
              scrut,
              rem,
              mode,
              lvl,
              env,
              stbl,
              is_adt,
              multi_ret,
              done_var,
              al_cons(blk, acc)
            );
          } else {
            const auto full_c = al_if(al_is_null(done_var), [&]() { return cond_base; }, [&]() { return al_cat("!", done_var, " && (", cond_base, ")"); });
            const auto [env2, stbl2, bnd_s] = xar_cpp_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, stbl, brefs, nullptr);
            const auto inner = [&]() -> AlVal {
              if (al_truthy(has_g)) {
                const auto gstr = xar_indent_cont(
                  xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)),
                  pad1
                );
                const auto bstr = xar_cpp_render_stmts(
                  body,
                  mode,
                  al_fx_add(lvl, int64_t{2}),
                  env2,
                  stbl2,
                  multi_ret,
                  nullptr
                );
                return al_cat(bnd_s, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n");
              } else {
                return al_cat(bnd_s, mark1, xar_cpp_render_stmts(
                  body,
                  mode,
                  al_fx_add(lvl, int64_t{1}),
                  env2,
                  stbl2,
                  multi_ret,
                  nullptr
                ));
              }
            }();
            const auto blk = al_cat(pad, "if (", xar_indent_cont(xar_cpp_strip_outer_parens(full_c), pad), ") {\n", inner, pad, "}\n");
            return xar_cpp_render_match_clauses_loop(
              scrut,
              rem,
              mode,
              lvl,
              env,
              stbl,
              is_adt,
              multi_ret,
              done_var,
              al_cons(blk, acc)
            );
          }
        }
      }
    }
  }
}

/// Emit all clauses for a C++20 `match` statement, introducing a `done` flag when in void mode.
[[nodiscard]] AlVal xar_cpp_render_match_clauses(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto is_adt, auto multi_ret) {
  if (al_equal(mode, "void") &&
    (al_is_pair(al_tail(clauses)) || al_truthy(xar_cpp_match_has_guard_p(clauses)))) {
    const auto [dv, env2] = xar_cpp_env_alloc(al_sym("xar_mdone"), env);
    return al_cat(xar_cpp_indent(lvl), "bool ", dv, " = false;\n", xar_cpp_render_match_clauses_loop(
      scrut,
      clauses,
      mode,
      lvl,
      env2,
      stbl,
      is_adt,
      multi_ret,
      dv,
      nullptr
    ));
  } else {
    return xar_cpp_render_match_clauses_loop(
      scrut,
      clauses,
      mode,
      lvl,
      env,
      stbl,
      is_adt,
      multi_ret,
      nullptr,
      nullptr
    );
  }
}

/// Pre-scan an AST body once to collect every `(setq sym ...)` target symbol string into a HAMT map for O(1) mutability checks.
[[nodiscard]] AlVal xar_cpp_collect_muts(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto a = al_head(forms);
    if (al_is_sym(a)) {
      if (al_eq(a, al_sym("quote")) || al_eq(a, al_sym("quasiquote"))) {
        return acc;
      } else if (al_eq(a, al_sym("setq")) &&
        al_is_pair(al_tail(forms)) &&
        al_is_sym(al_head(al_tail(forms)))) {
        const auto s = al_str(al_head(al_tail(forms)));
        const auto acc1 = al_if(al_has(acc, s), [&]() { return acc; }, [&]() { return al_put(acc, s, true); });
        return xar_cpp_collect_muts(al_tail(al_tail(forms)), acc1);
      } else {
        return xar_cpp_collect_muts(al_tail(forms), acc);
      }
    } else if (al_is_pair(a)) {
      return xar_cpp_collect_muts(al_tail(forms), xar_cpp_collect_muts(a, acc));
    } else {
      return xar_cpp_collect_muts(al_tail(forms), acc);
    }
  }
}

/// O(1) mutability lookup against the function body's pre-scanned `setq` target map stored in `stbl`.
[[nodiscard]] AlVal xar_cpp_sym_mut_in_p(auto sym, auto stbl) {
  return al_and(
    al_is_sym(sym),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(stbl)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto m = al_get(stbl, "__cpp_muts");
            return ((!al_is_null(m)) && al_has(m, al_str(sym)));
          }();
        }
      );
    }
  );
}

/// Emit a rendered C++20 expression as a `return expr;` statement or a void statement.
[[nodiscard]] AlVal xar_cpp_emit_ret_str(auto s, auto mode, auto lvl, [[maybe_unused]] auto _multi_ret) {
  const auto pad = xar_cpp_indent(lvl);
  const auto s2 = xar_indent_cont(s, pad);
  if (al_equal(mode, "void")) {
    return al_cat(pad, "(void)(", s2, ");\n");
  } else {
    return al_cat(pad, "return ", s2, ";\n");
  }
}

/// Format a single C++20 local binding, widening mutable `nullptr` to `AlVal` and marking `_`-prefixed bindings `[[maybe_unused]]`.
[[nodiscard]] AlVal xar_cpp_emit_let_line(auto nm, auto rstr, auto ty_s, auto is_mut, auto is_u, auto is_unused, auto pad) {
  const auto r2 = xar_indent_cont(rstr, pad);
  const auto mu_pfx = (al_truthy(is_unused) ? "[[maybe_unused]] " : "");
  const auto c_pfx = (al_truthy(is_mut) ? "" : "const ");
  const auto ucmt = (al_truthy(is_u) ? " // !unique" : "");
  if (al_equal(nm, "_")) {
    return al_cat(pad, "(void)(", r2, ");", ucmt, "\n");
  } else if (!al_is_null(ty_s)) {
    return al_cat(pad, mu_pfx, c_pfx, ty_s, " ", nm, " = ", r2, ";", ucmt, "\n");
  } else if (al_truthy(is_mut) && al_equal(rstr, "nullptr")) {
    return al_cat(pad, mu_pfx, "AlVal ", nm, " = nullptr;", ucmt, "\n");
  } else {
    return al_cat(pad, mu_pfx, c_pfx, "auto ", nm, " = ", r2, ";", ucmt, "\n");
  }
}

/// Check whether an expression is a call to a prescanned `-> (? T)` function or a `__xar_t15_call` returning `(? T)` so unannotated `let` bindings track `std::optional<>` for narrowing.
[[nodiscard]] AlVal xar_cpp_expr_is_opt_call_p(auto e, auto env, auto stbl) {
  if (al_is_null(stbl) || (!(al_is_pair(e) && al_is_sym(al_head(e))))) {
    return nullptr;
  } else if (al_equal(al_str(al_head(e)), "__xar_t15_call") &&
    al_is_pair(al_tail(e)) &&
    al_is_pair(al_head(al_tail(e)))) {
    return xar_ty_opt_p(al_nth(int64_t{5}, al_head(al_tail(e))));
  } else {
    const auto ofns = al_get(stbl, "__cpp_fn_opt");
    if (al_is_null(ofns)) {
      return nullptr;
    } else {
      const auto hn = al_str(al_head(e));
      const auto cm = xar_env_curmod(env);
      const auto low = al_string_downcase(hn);
      return (((!al_is_null(cm)) && al_has(ofns, al_cat(cm, "/", low))) || al_has(ofns, low));
    }
  }
}

/// Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh C++20 names.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_cpp_let_prep_loop(auto bnds, auto _body, auto outer_env, auto env, auto stbl, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(al_reverse(acc), env, stbl);
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto ty_s = al_if(al_truthy(has_ty), [&]() { return xar_cpp_render_type(ty, xar_env_kw(env), outer_env, stbl); }, [&]() { return nullptr; });
    const auto rstr = al_if((!al_is_null(ty_s)), [&]() { return xar_cpp_render_typed_expr(rhs, ty_s, outer_env, stbl); }, [&]() { return xar_cpp_render_expr(rhs, outer_env, stbl); });
    const auto is_mut = xar_cpp_sym_mut_in_p(sym, stbl);
    const auto is_u = al_and(has_ty, [&]() -> AlVal { return xar_ty_is_unique_p(ty); });
    const auto is_unused = xar_cpp_under_prefixed_p(sym);
    const auto is_bx = al_and(
      al_is_null(ty_s),
      [&]() -> AlVal {
        return xar_cpp_expr_is_boxed_p(rhs, outer_env, stbl);
      }
    );
    const auto is_opt = al_and(
      al_is_null(ty_s),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(is_bx)),
          [&]() -> AlVal {
            return xar_cpp_expr_is_opt_call_p(rhs, outer_env, stbl);
          }
        );
      }
    );
    const auto is_lst = al_if(al_truthy(has_ty), [&]() { return xar_cpp_alien_ty_is_list_p(ty, outer_env, stbl); }, [&]() { return xar_cpp_expr_is_list_p(rhs, outer_env, stbl); });
    const auto [nm, env2] = xar_cpp_env_alloc_wild(sym, env);
    const auto stbl1 = [&]() -> AlVal {
      if ((!(al_equal(nm, "_"))) && al_is_str(ty_s) && (!al_is_null(stbl))) {
        return al_put(stbl, al_cat("__cpp_ltype_", nm), ty_s);
      } else if ((!(al_equal(nm, "_"))) && al_truthy(is_bx) && (!al_is_null(stbl))) {
        return al_put(stbl, al_cat("__cpp_ltype_", nm), "AlBox<>");
      } else if ((!(al_equal(nm, "_"))) && al_truthy(is_opt) && (!al_is_null(stbl))) {
        return al_put(stbl, al_cat("__cpp_ltype_", nm), "std::optional<>");
      } else {
        return stbl;
      }
    }();
    const auto stbl2 = al_if(((!(al_equal(nm, "_"))) && al_truthy(is_lst) && (!al_is_null(stbl1))), [&]() { return al_put(stbl1, al_cat("__cpp_is_list_", nm), true); }, [&]() { return stbl1; });
    return xar_cpp_let_prep_loop(
      al_tail(bnds),
      _body,
      outer_env,
      env2,
      stbl2,
      al_cons(std::vector<AlVal>{nm, rstr, ty_s, is_mut, is_u, is_unused}, acc)
    );
  }
}

/// Emit prepared `let`/`par-let` variable declarations at the requested C++20 indentation level.
[[nodiscard]] AlVal xar_cpp_emit_let_bnds(auto pbnds, auto lvl, auto acc) {
  if (al_is_null(pbnds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto b = al_head(pbnds);
    const auto line = xar_cpp_emit_let_line(
      al_at_c<0>(b),
      al_at_c<1>(b),
      al_at_c<2>(b),
      al_at_c<3>(b),
      al_at_c<4>(b),
      al_at_c<5>(b),
      xar_cpp_indent(lvl)
    );
    return xar_cpp_emit_let_bnds(al_tail(pbnds), lvl, al_cons(line, acc));
  }
}

/// Emit sequential `let*` bindings in C++20, extending the lexical scope and local type table after each binding.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_cpp_letstar_emit_loop(auto bnds, auto _body, auto lvl, auto env, auto stbl, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(env, stbl, al_bytes_concat(al_reverse(acc)));
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto ty_s = al_if(al_truthy(has_ty), [&]() { return xar_cpp_render_type(ty, xar_env_kw(env), env, stbl); }, [&]() { return nullptr; });
    const auto rstr = al_if((!al_is_null(ty_s)), [&]() { return xar_cpp_render_typed_expr(rhs, ty_s, env, stbl); }, [&]() { return xar_cpp_render_expr(rhs, env, stbl); });
    const auto is_mut = xar_cpp_sym_mut_in_p(sym, stbl);
    const auto is_u = al_and(has_ty, [&]() -> AlVal { return xar_ty_is_unique_p(ty); });
    const auto is_unused = xar_cpp_under_prefixed_p(sym);
    const auto is_bx = al_and(al_is_null(ty_s), [&]() -> AlVal { return xar_cpp_expr_is_boxed_p(rhs, env, stbl); });
    const auto is_opt = al_and(
      al_is_null(ty_s),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(is_bx)),
          [&]() -> AlVal {
            return xar_cpp_expr_is_opt_call_p(rhs, env, stbl);
          }
        );
      }
    );
    const auto is_lst = al_if(al_truthy(has_ty), [&]() { return xar_cpp_alien_ty_is_list_p(ty, env, stbl); }, [&]() { return xar_cpp_expr_is_list_p(rhs, env, stbl); });
    const auto [nm, env2] = xar_cpp_env_alloc_wild(sym, env);
    const auto stbl1 = [&]() -> AlVal {
      if ((!(al_equal(nm, "_"))) && al_is_str(ty_s) && (!al_is_null(stbl))) {
        return al_put(stbl, al_cat("__cpp_ltype_", nm), ty_s);
      } else if ((!(al_equal(nm, "_"))) && al_truthy(is_bx) && (!al_is_null(stbl))) {
        return al_put(stbl, al_cat("__cpp_ltype_", nm), "AlBox<>");
      } else if ((!(al_equal(nm, "_"))) && al_truthy(is_opt) && (!al_is_null(stbl))) {
        return al_put(stbl, al_cat("__cpp_ltype_", nm), "std::optional<>");
      } else {
        return stbl;
      }
    }();
    const auto stbl2 = al_if(((!(al_equal(nm, "_"))) && al_truthy(is_lst) && (!al_is_null(stbl1))), [&]() { return al_put(stbl1, al_cat("__cpp_is_list_", nm), true); }, [&]() { return stbl1; });
    const auto line = xar_cpp_emit_let_line(nm, rstr, ty_s, is_mut, is_u, is_unused, xar_cpp_indent(lvl));
    return xar_cpp_letstar_emit_loop(al_tail(bnds), _body, lvl, env2, stbl2, al_cons(line, acc));
  }
}

/// Allocate unique C++20 target variable names for `mv-let`/`bind` structured bindings, tracking mutability and discarded `_` slots.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_cpp_mvlet_bind_loop(auto vars, auto env, auto stbl, auto acc_n, auto acc_m, auto acc_u, auto acc_disc) {
  if (al_is_null(vars)) {
    return std::make_tuple(al_reverse(acc_n), al_reverse(acc_m), al_reverse(acc_u), al_reverse(acc_disc), env);
  } else {
    const auto [sym, _ht, _ty] = xar_split_let_lhs(al_head(vars));
    const auto is_wild = (al_is_sym(sym) && al_equal(al_str(sym), "_"));
    const auto alloc_sym = al_if(al_truthy(is_wild), [&]() { return al_sym("xar_unused"); }, [&]() { return sym; });
    const auto is_mut = al_and((!al_truthy(is_wild)), [&]() -> AlVal { return xar_cpp_sym_mut_in_p(sym, stbl); });
    const auto is_un = al_or(is_wild, [&]() -> AlVal { return xar_cpp_under_prefixed_p(sym); });
    const auto [nm, env2] = xar_cpp_env_alloc(alloc_sym, env);
    return xar_cpp_mvlet_bind_loop(
      al_tail(vars),
      env2,
      stbl,
      al_cons(nm, acc_n),
      al_cons(is_mut, acc_m),
      al_cons(is_un, acc_u),
      al_if(al_truthy(is_wild), [&]() { return al_cons(nm, acc_disc); }, [&]() { return acc_disc; })
    );
  }
}

/// Check whether any boolean in a list is truthy.
[[nodiscard]] AlVal xar_cpp_any_true_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(al_head(xs))) {
    return true;
  } else {
    return xar_cpp_any_true_p(al_tail(xs));
  }
}

/// Emit `(void)nm;` suppression lines for discarded `_` structured-binding slots so `-Werror=unused-variable` never triggers.
[[nodiscard]] AlVal xar_cpp_emit_void_lines(auto nms, auto pad, auto acc) {
  if (al_is_null(nms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_cpp_emit_void_lines(
      al_tail(nms),
      pad,
      al_cons(al_cat(pad, "(void)", al_head(nms), ";\n"), acc)
    );
  }
}

/// Emit individual `const auto v = e;` (or `auto v = e;`) bindings when `mv-let`/`bind` unpacks a direct `(values ...)` producer, evaluating any surplus values for side effects.
[[nodiscard]] AlVal xar_cpp_emit_mvlet_direct(auto nms, auto muts, auto unuses, auto vars, auto exprs, auto pad, auto acc) {
  if (al_is_null(exprs)) {
    return al_bytes_concat(al_reverse(acc));
  } else if (al_is_null(nms)) {
    return xar_cpp_emit_mvlet_direct(
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      al_tail(exprs),
      pad,
      al_cons(al_cat(pad, "(void)(", xar_indent_cont(al_head(exprs), pad), ");\n"), acc)
    );
  } else {
    const auto [sym, _ht, _ty] = xar_split_let_lhs(al_head(vars));
    const auto is_wild = (al_is_sym(sym) && al_equal(al_str(sym), "_"));
    const auto e2 = xar_indent_cont(al_head(exprs), pad);
    const auto line = [&]() -> AlVal {
      if (al_truthy(is_wild)) {
        return al_cat(pad, "(void)(", e2, ");\n");
      } else {
        const auto mu = (al_truthy(al_head(unuses)) ? "[[maybe_unused]] " : "");
        const auto cp = (al_truthy(al_head(muts)) ? "" : "const ");
        if (al_truthy(al_head(muts)) && al_equal(al_head(exprs), "nullptr")) {
          return al_cat(pad, mu, "AlVal ", al_head(nms), " = nullptr;\n");
        } else {
          return al_cat(pad, mu, cp, "auto ", al_head(nms), " = ", e2, ";\n");
        }
      }
    }();
    return xar_cpp_emit_mvlet_direct(
      al_tail(nms),
      al_tail(muts),
      al_tail(unuses),
      al_tail(vars),
      al_tail(exprs),
      pad,
      al_cons(line, acc)
    );
  }
}

/// Test whether `prod` is a scalar literal that can never evaluate to a multi-value `std::tuple`.
[[nodiscard]] AlVal xar_cpp_scalar_lit_p(auto prod) {
  return (al_is_null(prod) ||
    al_eq(prod, true) ||
    al_is_int(prod) ||
    al_is_f64(prod) ||
    al_is_str(prod));
}

/// Emit a C++20 `bind`/`mv-let` binding: 1-var `bind` unwraps `std::tuple` via `al_first_val` while passing scalars through, direct bindings for `(values ...)`, or structured binding with `setq` mutability.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_cpp_emit_mvlet(auto vars, auto prod, auto lvl, auto env, auto stbl) {
  const auto pad = xar_cpp_indent(lvl);
  if (al_is_null(vars) || (!al_truthy(xar_proper_list_p(vars)))) {
    return std::make_tuple(env, stbl, xar_cpp_emit_ret_str(xar_cpp_render_expr(prod, env, stbl), "void", lvl, nullptr));
  } else if (al_is_null(al_tail(vars))) {
    const auto [sym, has_ty, ty] = xar_split_let_lhs(al_head(vars));
    const auto ty_s = al_if(al_truthy(has_ty), [&]() { return xar_cpp_render_type(ty, xar_env_kw(env), env, stbl); }, [&]() { return nullptr; });
    const auto is_mut = xar_cpp_sym_mut_in_p(sym, stbl);
    const auto is_u = al_and(has_ty, [&]() -> AlVal { return xar_ty_is_unique_p(ty); });
    const auto is_un = xar_cpp_under_prefixed_p(sym);
    const auto [nm, env2] = xar_cpp_env_alloc_wild(sym, env);
    const auto stbl2 = al_if(((!(al_equal(nm, "_"))) && al_is_str(ty_s) && (!al_is_null(stbl))), [&]() { return al_put(stbl, al_cat("__cpp_ltype_", nm), ty_s); }, [&]() { return stbl; });
    if (al_is_pair(prod) && al_is_sym(al_head(prod)) && al_eq(al_head(prod), al_sym("values"))) {
      const auto vargs = al_tail(prod);
      const auto e0 = [&]() -> AlVal {
        if (al_is_pair(vargs)) {
          if (!al_is_null(ty_s)) {
            return xar_cpp_render_typed_expr(al_head(vargs), ty_s, env, stbl);
          } else {
            return xar_cpp_render_expr(al_head(vargs), env, stbl);
          }
        } else if (!al_is_null(ty_s)) {
          return xar_cpp_render_typed_expr(nullptr, ty_s, env, stbl);
        } else {
          return "nullptr";
        }
      }();
      const auto extras = [&]() -> AlVal {
        if (al_is_pair(vargs) && al_is_pair(al_tail(vargs))) {
          return xar_cpp_emit_mvlet_direct(
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            xar_cpp_render_expr_list(al_tail(vargs), env, stbl, nullptr),
            pad,
            nullptr
          );
        } else {
          return "";
        }
      }();
      return std::make_tuple(env2, stbl2, al_cat(xar_cpp_emit_let_line(nm, e0, ty_s, is_mut, is_u, is_un, pad), extras));
    } else {
      const auto rstr0 = al_if((!al_is_null(ty_s)), [&]() { return xar_cpp_render_typed_expr(prod, ty_s, env, stbl); }, [&]() { return xar_cpp_render_expr(prod, env, stbl); });
      const auto no_wrap = al_or(
        xar_cpp_scalar_lit_p(prod),
        [&]() -> AlVal {
          return (al_equal(rstr0, "{}") || al_equal(rstr0, "std::nullopt"));
        }
      );
      const auto rstr = al_if(al_truthy(no_wrap), [&]() { return rstr0; }, [&]() { return al_cat("al_first_val(", rstr0, ")"); });
      return std::make_tuple(env2, stbl2, xar_cpp_emit_let_line(nm, rstr, ty_s, is_mut, is_u, is_un, pad));
    }
  } else {
    const auto [nms, muts, unuses, discs, env2] = xar_cpp_mvlet_bind_loop(vars, env, stbl, nullptr, nullptr, nullptr, nullptr);
    if (al_is_pair(prod) &&
      al_is_sym(al_head(prod)) &&
      al_eq(al_head(prod), al_sym("values")) &&
      (xar_proper_list_len(al_tail(prod)) >= xar_proper_list_len(nms))) {
      return std::make_tuple(env2, stbl, xar_cpp_emit_mvlet_direct(
        nms,
        muts,
        unuses,
        vars,
        xar_cpp_render_expr_list(al_tail(prod), env, stbl, nullptr),
        pad,
        nullptr
      ));
    } else {
      const auto raw_rhs = [&]() -> AlVal {
        if (al_truthy(xar_cpp_compound_form_p(prod))) {
          return xar_cpp_render_iife_ret(
            prod,
            xar_cpp_tuple_alval_loop(xar_proper_list_len(nms), nullptr),
            true,
            env,
            stbl
          );
        } else {
          return xar_cpp_render_expr(prod, env, stbl);
        }
      }();
      const auto rhs = xar_indent_cont(raw_rhs, pad);
      const auto any_mut = xar_cpp_any_true_p(muts);
      const auto c_pfx = (al_truthy(any_mut) ? "" : "const ");
      const auto voids = xar_cpp_emit_void_lines(discs, pad, nullptr);
      return std::make_tuple(env2, stbl, al_cat(pad, c_pfx, "auto [", al_string_join(nms, ", "), "] = ", rhs, ";\n", voids));
    }
  }
}

/// Check whether an outer `(...)` pair spans the entire string `s` (matching depth stays > 0 until the final byte).
[[nodiscard]] AlVal xar_cpp_wrapped_parens_loop(auto s, auto i, auto last, auto depth, auto in_str, auto esc) {
  if (i >= last) {
    return (depth == int64_t{1});
  } else {
    const auto c = al_at(s, i);
    if (al_truthy(in_str)) {
      if (al_truthy(esc)) {
        return xar_cpp_wrapped_parens_loop(s, al_fx_add(i, int64_t{1}), last, depth, true, nullptr);
      } else if (c == int64_t{92}) {
        return xar_cpp_wrapped_parens_loop(s, al_fx_add(i, int64_t{1}), last, depth, true, true);
      } else if (c == int64_t{34}) {
        return xar_cpp_wrapped_parens_loop(s, al_fx_add(i, int64_t{1}), last, depth, nullptr, nullptr);
      } else {
        return xar_cpp_wrapped_parens_loop(s, al_fx_add(i, int64_t{1}), last, depth, true, nullptr);
      }
    } else if (c == int64_t{34}) {
      return xar_cpp_wrapped_parens_loop(s, al_fx_add(i, int64_t{1}), last, depth, true, nullptr);
    } else if (c == int64_t{40}) {
      return xar_cpp_wrapped_parens_loop(
        s,
        al_fx_add(i, int64_t{1}),
        last,
        al_fx_add(depth, int64_t{1}),
        nullptr,
        nullptr
      );
    } else if (c == int64_t{41}) {
      const auto nd = al_fx_sub(depth, int64_t{1});
      if (nd <= int64_t{0}) {
        return nullptr;
      } else {
        return xar_cpp_wrapped_parens_loop(s, al_fx_add(i, int64_t{1}), last, nd, nullptr, nullptr);
      }
    } else {
      return xar_cpp_wrapped_parens_loop(s, al_fx_add(i, int64_t{1}), last, depth, nullptr, nullptr);
    }
  }
}

/// Strip redundant outermost `(...)` around an `if`/`while` condition so Clang `-Werror=parentheses-equality` never triggers.
[[nodiscard]] AlVal xar_cpp_strip_outer_parens(auto s) {
  const auto n = al_len(s);
  if ((n >= int64_t{2}) &&
    (al_at_c<0>(s) == int64_t{40}) &&
    (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{41}) &&
    al_truthy(xar_cpp_wrapped_parens_loop(
      s,
      int64_t{1},
      al_fx_sub(n, int64_t{1}),
      int64_t{1},
      nullptr,
      nullptr
    ))) {
    return xar_cpp_strip_outer_parens(al_sub(s, int64_t{1}, al_fx_sub(n, int64_t{1})));
  } else {
    return s;
  }
}

/// Tail-recursively render arbitrarily deep nested C++20 `if`/`cond` statements in O(1) stack and O(N) time.
// local
[[nodiscard]] std::string xar_cpp_ifcond_loop(auto work, auto mode, auto stbl, auto multi_ret, auto acc) {
  if (al_is_null(work)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto fr = al_head(work);
    const auto rem = al_tail(work);
    const auto tag = al_at_c<0>(fr);
    if (al_eq(tag, al_sym("raw"))) {
      return xar_cpp_ifcond_loop(rem, mode, stbl, multi_ret, al_cons(al_at_c<1>(fr), acc));
    } else if (al_eq(tag, al_sym("stmts"))) {
      return xar_cpp_ifcond_loop(
        rem,
        mode,
        stbl,
        multi_ret,
        al_cons(xar_cpp_render_stmts(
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
        return xar_cpp_ifcond_loop(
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
        return xar_cpp_ifcond_loop(
          al_cons(std::vector<AlVal>{al_sym("cond-chain"), al_tail(e), lvl, true, env}, rem),
          mode,
          stbl,
          multi_ret,
          acc
        );
      } else {
        return xar_cpp_ifcond_loop(
          rem,
          mode,
          stbl,
          multi_ret,
          al_cons(xar_cpp_render_stmts(al_list(e), mode, lvl, env, stbl, multi_ret, nullptr), acc)
        );
      }
    } else if (al_eq(tag, al_sym("if-chain"))) {
      const auto tst = al_at_c<1>(fr);
      const auto thn = al_at_c<2>(fr);
      const auto els = al_at_c<3>(fr);
      const auto lvl = al_at_c<4>(fr);
      const auto is_first = al_at_c<5>(fr);
      const auto env = al_at_c<6>(fr);
      const auto pad = xar_cpp_indent(lvl);
      const auto cstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(tst, env, stbl)), pad);
      const auto hdr = al_cat(pad, (al_truthy(is_first) ? "if (" : "} else if ("), cstr, ") {\n");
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
            al_cat(pad, "} else {\n", xar_cpp_emit_nil_fallback(mode, al_fx_add(lvl, int64_t{1}), env, stbl, multi_ret), pad, "}\n"),
          }, rem);
        } else {
          return al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "} else {\n")}, al_cons(std::vector<AlVal>{al_sym("stmt"), els, al_fx_add(lvl, int64_t{1}), env}, al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, rem)));
        }
      }();
      return xar_cpp_ifcond_loop(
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
            const auto pad = xar_cpp_indent(lvl);
            if (al_truthy(is_first)) {
              return xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret);
            } else {
              return al_cat(pad, "} else {\n", xar_cpp_emit_nil_fallback(mode, al_fx_add(lvl, int64_t{1}), env, stbl, multi_ret), pad, "}\n");
            }
          } else if (al_truthy(is_first)) {
            return "";
          } else {
            return al_cat(xar_cpp_indent(lvl), "}\n");
          }
        }();
        return xar_cpp_ifcond_loop(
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
          return xar_cpp_ifcond_loop(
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
          const auto pad = xar_cpp_indent(lvl);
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
              return xar_cpp_ifcond_loop(al_cons(bfr, rem), mode, stbl, multi_ret, acc);
            } else {
              return xar_cpp_ifcond_loop(
                al_cons(bfr, al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, rem)),
                mode,
                stbl,
                multi_ret,
                al_cons(al_cat(pad, "} else {\n"), acc)
              );
            }
          } else if (al_truthy(no_body)) {
            const auto [cv, env2] = xar_cpp_env_alloc(al_sym("xar_cond"), env);
            const auto tstr = xar_indent_cont(xar_cpp_render_expr(tst, env, stbl), pad);
            const auto tchk = al_if(al_truthy(xar_cpp_expr_is_list_p(tst, env, stbl)), [&]() { return al_cat("!al_list_empty(", cv, ")"); }, [&]() { return al_cat("al_truthy(", cv, ")"); });
            const auto hdr = al_cat(pad, (al_truthy(is_first) ? "if (" : "} else if ("), "const auto ", cv, " = ", tstr, "; ", tchk, ") {\n");
            const auto bstr = xar_cpp_emit_ret_str(cv, mode, al_fx_add(lvl, int64_t{1}), multi_ret);
            return xar_cpp_ifcond_loop(
              al_cons(std::vector<AlVal>{al_sym("cond-chain"), crem, lvl, nullptr, env2}, rem),
              mode,
              stbl,
              multi_ret,
              al_cons(bstr, al_cons(hdr, acc))
            );
          } else {
            const auto cstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(tst, env, stbl)), pad);
            const auto hdr = al_cat(pad, (al_truthy(is_first) ? "if (" : "} else if ("), cstr, ") {\n");
            return xar_cpp_ifcond_loop(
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

/// Render nested `(if ...)` trees as flat C++20 `if (...) { ... } else if (...) { ... } else { ... }` chains.
[[nodiscard]] AlVal xar_cpp_render_if_chain(auto tst, auto thn, auto els, auto mode, auto lvl, auto env, auto stbl, auto is_first, auto multi_ret, auto acc) {
  return xar_cpp_ifcond_loop(
    al_list(std::vector<AlVal>{al_sym("if-chain"), tst, thn, els, lvl, is_first, env}),
    mode,
    stbl,
    multi_ret,
    acc
  );
}

/// Render `(cond ...)` clauses as C++20 `if / else if / else` statements, preserving single-eval test-only clauses.
[[nodiscard]] AlVal xar_cpp_render_cond_chain(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto is_first, auto multi_ret, auto acc) {
  return xar_cpp_ifcond_loop(
    al_list(std::vector<AlVal>{al_sym("cond-chain"), clauses, lvl, is_first, env}),
    mode,
    stbl,
    multi_ret,
    acc
  );
}

/// Check whether every non-default key in a `(case ...)` clause list is a unique 64-bit integer safe for C++ `switch`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_cpp_case_keys_int_p(auto ks, auto seen) {
  if (al_is_null(ks)) {
    return std::make_tuple(true, seen);
  } else if (!al_is_pair(ks)) {
    return std::make_tuple(nullptr, seen);
  } else if (al_is_int(al_head(ks)) &&
    (al_head(ks) <= int64_t{9223372036854775807LL}) &&
    (al_head(ks) >= int64_t{-9223372036854775807LL-1}) &&
    (!(al_has(seen, al_str(al_head(ks)))))) {
    return xar_cpp_case_keys_int_p(al_tail(ks), al_put(seen, al_str(al_head(ks)), true));
  } else {
    return std::make_tuple(nullptr, seen);
  }
}

/// Check whether all clauses in a `(case ...)` expression can be lowered to a native C++ `switch`.
[[nodiscard]] AlVal xar_cpp_case_all_int_p(auto clauses, auto seen, auto has_key) {
  if (!al_is_pair(clauses)) {
    return has_key;
  } else {
    const auto cl = al_head(clauses);
    if (!al_is_pair(cl)) {
      return xar_cpp_case_all_int_p(al_tail(clauses), seen, has_key);
    } else {
      const auto kpat = al_head(cl);
      if (al_truthy(xar_case_default_p(kpat))) {
        return has_key;
      } else {
        const auto keys = xar_case_keys(kpat);
        const auto [ok, seen2] = xar_cpp_case_keys_int_p(keys, seen);
        if (al_truthy(ok)) {
          return xar_cpp_case_all_int_p(
            al_tail(clauses),
            seen2,
            al_or(has_key, [&]() -> AlVal { return (!al_is_null(keys)); })
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Emit `case K:` labels for a list of integer keys inside a C++20 `switch` statement.
[[nodiscard]] AlVal xar_cpp_switch_case_labels(auto ks, auto pad, auto acc) {
  if (!al_is_pair(ks)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_cpp_switch_case_labels(
      al_tail(ks),
      pad,
      al_cons(al_cat(pad, "case ", xar_cpp_int_lit(al_head(ks)), ":\n"), acc)
    );
  }
}

/// Split `(case ...)` clauses into non-default integer clauses and an optional default clause body.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_cpp_split_case_default(auto clauses, auto acc) {
  if (!al_is_pair(clauses)) {
    return std::make_tuple(al_reverse(acc), nullptr, nullptr);
  } else {
    const auto cl = al_head(clauses);
    if (!al_is_pair(cl)) {
      return xar_cpp_split_case_default(al_tail(clauses), acc);
    } else if (al_truthy(xar_case_default_p(al_head(cl)))) {
      return std::make_tuple(al_reverse(acc), true, al_if(al_is_null(al_tail(cl)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(cl); }));
    } else {
      return xar_cpp_split_case_default(al_tail(clauses), al_cons(cl, acc));
    }
  }
}

/// Emit C++20 `switch` `case`/`default` arms with `{ ... break; }` scoping and optional `hit-var` tracking.
[[nodiscard]] AlVal xar_cpp_render_switch_clauses_opt(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto has_def, auto multi_ret, auto hit_var, auto emit_break_def, auto acc) {
  if (!al_is_pair(clauses)) {
    const auto acc2 = [&]() -> AlVal {
      if (al_truthy(emit_break_def)) {
        return al_cons(al_cat(xar_cpp_indent(lvl), "default: break;\n"), acc);
      } else if ((!al_truthy(has_def)) && (!(al_equal(mode, "void")))) {
        return al_cons(al_cat(xar_cpp_indent(lvl), "default: {\n", xar_cpp_emit_nil_fallback(mode, al_fx_add(lvl, int64_t{1}), env, stbl, multi_ret), xar_cpp_indent(lvl), "}\n"), acc);
      } else {
        return acc;
      }
    }();
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_cpp_render_switch_clauses_opt(
        rem,
        mode,
        lvl,
        env,
        stbl,
        has_def,
        multi_ret,
        hit_var,
        emit_break_def,
        acc
      );
    } else {
      const auto kpat = al_head(cl);
      const auto body = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(cl); });
      const auto is_else = xar_case_default_p(kpat);
      const auto pad = xar_cpp_indent(lvl);
      const auto pad1 = xar_cpp_indent(al_fx_add(lvl, int64_t{1}));
      const auto keys = al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return xar_case_keys(kpat); });
      if ((!al_truthy(is_else)) && al_is_null(keys)) {
        return xar_cpp_render_switch_clauses_opt(
          rem,
          mode,
          lvl,
          env,
          stbl,
          has_def,
          multi_ret,
          hit_var,
          emit_break_def,
          acc
        );
      } else if (al_truthy(is_else) && al_truthy(has_def)) {
        return xar_cpp_render_switch_clauses_opt(
          nullptr,
          mode,
          lvl,
          env,
          stbl,
          has_def,
          multi_ret,
          hit_var,
          emit_break_def,
          acc
        );
      } else {
        const auto lbl = al_if(al_truthy(is_else), [&]() { return al_cat(pad, "default: {\n"); }, [&]() { return al_cat(xar_cpp_switch_case_labels(keys, pad, nullptr), pad, "{\n"); });
        const auto mark = al_if(al_is_null(hit_var), [&]() { return ""; }, [&]() { return al_cat(pad1, hit_var, " = true;\n"); });
        const auto bstr = xar_cpp_render_stmts(
          body,
          mode,
          al_fx_add(lvl, int64_t{1}),
          env,
          stbl,
          multi_ret,
          nullptr
        );
        const auto brk = al_if(al_equal(mode, "void"), [&]() { return al_cat(pad1, "break;\n"); }, [&]() { return ""; });
        const auto arm = al_cat(lbl, mark, bstr, brk, pad, "}\n");
        return xar_cpp_render_switch_clauses_opt(
          al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return rem; }),
          mode,
          lvl,
          env,
          stbl,
          al_or(has_def, [&]() -> AlVal { return is_else; }),
          multi_ret,
          hit_var,
          emit_break_def,
          al_cons(arm, acc)
        );
      }
    }
  }
}

/// Build an `||`-joined C++20 equality test comparing `kv` against each non-integer `case` key.
[[nodiscard]] AlVal xar_cpp_case_if_cond(auto kv, auto keys, auto acc) {
  if (!al_is_pair(keys)) {
    return al_string_join(al_reverse(acc), " || ");
  } else {
    return xar_cpp_case_if_cond(
      kv,
      al_tail(keys),
      al_cons(al_cat("al_equal(", kv, ", ", xar_cpp_render_quote(al_head(keys)), ")"), acc)
    );
  }
}

/// Emit C++20 `if / else if / else` arms for `(case ...)` forms with symbol, string, or mixed keys.
[[nodiscard]] AlVal xar_cpp_render_case_if_clauses(auto kv, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto is_first, auto multi_ret, auto acc) {
  if (!al_is_pair(clauses)) {
    if (!(al_equal(mode, "void"))) {
      const auto pad = xar_cpp_indent(lvl);
      const auto tail = al_if(al_truthy(is_first), [&]() { return xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret); }, [&]() { return al_cat(pad, "} else {\n", xar_cpp_emit_nil_fallback(mode, al_fx_add(lvl, int64_t{1}), env, stbl, multi_ret), pad, "}\n"); });
      return al_bytes_concat(al_reverse(al_cons(tail, acc)));
    } else if (al_truthy(is_first)) {
      return al_bytes_concat(al_reverse(acc));
    } else {
      return al_bytes_concat(al_reverse(al_cons(al_cat(xar_cpp_indent(lvl), "}\n"), acc)));
    }
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_cpp_render_case_if_clauses(kv, rem, mode, lvl, env, stbl, is_first, multi_ret, acc);
    } else {
      const auto kpat = al_head(cl);
      const auto body = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(cl); });
      const auto is_else = xar_case_default_p(kpat);
      const auto pad = xar_cpp_indent(lvl);
      const auto keys = al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return xar_case_keys(kpat); });
      if ((!al_truthy(is_else)) && al_is_null(keys)) {
        return xar_cpp_render_case_if_clauses(kv, rem, mode, lvl, env, stbl, is_first, multi_ret, acc);
      } else if (al_truthy(is_else)) {
        if (al_truthy(is_first)) {
          return al_bytes_concat(al_reverse(al_cons(xar_cpp_render_stmts(body, mode, lvl, env, stbl, multi_ret, nullptr), acc)));
        } else {
          const auto hdr = al_cat(pad, "} else {\n");
          const auto bstr = xar_cpp_render_stmts(
            body,
            mode,
            al_fx_add(lvl, int64_t{1}),
            env,
            stbl,
            multi_ret,
            nullptr
          );
          return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "}\n"), al_cons(bstr, al_cons(hdr, acc)))));
        }
      } else {
        const auto cstr = xar_cpp_case_if_cond(kv, keys, nullptr);
        const auto hdr = al_cat(pad, (al_truthy(is_first) ? "if (" : "} else if ("), cstr, ") {\n");
        const auto bstr = xar_cpp_render_stmts(
          body,
          mode,
          al_fx_add(lvl, int64_t{1}),
          env,
          stbl,
          multi_ret,
          nullptr
        );
        return xar_cpp_render_case_if_clauses(
          kv,
          rem,
          mode,
          lvl,
          env,
          stbl,
          nullptr,
          multi_ret,
          al_cons(bstr, al_cons(hdr, acc))
        );
      }
    }
  }
}

/// Check whether a `case` key expression is statically known to have a C++20 integral type (no `al_is_int` runtime guard needed).
[[nodiscard]] AlVal xar_cpp_static_int_key_p(auto key, auto kstr, auto env, auto stbl) {
  if (al_is_int(key)) {
    return true;
  } else if (al_is_sym(key) && (!al_is_null(stbl))) {
    const auto lt = xar_cpp_resolve_alias(al_get(stbl, al_cat("__cpp_ltype_", kstr)), env, stbl);
    return (al_equal(lt, "int64_t") ||
      al_equal(lt, "int32_t") ||
      al_equal(lt, "uint32_t") ||
      al_equal(lt, "uint64_t") ||
      al_equal(lt, "uint8_t"));
  } else {
    return nullptr;
  }
}

/// Render `(case ...)` as a native C++20 `switch` for integer keys (guarded by `al_is_int` on dynamic `AlVal` keys) or `if`/`else if`.
[[nodiscard]] AlVal xar_cpp_render_case_stmt(auto key, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto multi_ret) {
  const auto pad = xar_cpp_indent(lvl);
  const auto pad1 = xar_cpp_indent(al_fx_add(lvl, int64_t{1}));
  const auto kstr = xar_indent_cont(xar_cpp_render_expr(key, env, stbl), pad);
  const auto [kv, env2] = xar_cpp_env_alloc(al_sym("xar_case_k"), env);
  if (al_truthy(xar_cpp_case_all_int_p(clauses, AlMap{}, nullptr))) {
    if (al_truthy(xar_cpp_static_int_key_p(key, kstr, env, stbl))) {
      return al_cat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "switch (al_int(", kv, ")) {\n", xar_cpp_render_switch_clauses_opt(
        clauses,
        mode,
        al_fx_add(lvl, int64_t{1}),
        env2,
        stbl,
        nullptr,
        multi_ret,
        nullptr,
        nullptr,
        nullptr
      ), pad, "}\n");
    } else {
      const auto [int_cls, has_def, def_body] = xar_cpp_split_case_default(clauses, nullptr);
      if (al_equal(mode, "void")) {
        if (al_truthy(has_def)) {
          const auto [hv, env3] = xar_cpp_env_alloc(al_sym("xar_case_hit"), env2);
          return al_cat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "bool ", hv, " = false;\n", pad, "if (al_is_int(", kv, ")) {\n", pad1, "switch (al_int(", kv, ")) {\n", xar_cpp_render_switch_clauses_opt(
            int_cls,
            mode,
            al_fx_add(lvl, int64_t{2}),
            env3,
            stbl,
            true,
            multi_ret,
            hv,
            true,
            nullptr
          ), pad1, "}\n", pad, "}\n", pad, "if (!", hv, ") {\n", xar_cpp_render_stmts(
            def_body,
            mode,
            al_fx_add(lvl, int64_t{1}),
            env3,
            stbl,
            multi_ret,
            nullptr
          ), pad, "}\n");
        } else {
          return al_cat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "if (al_is_int(", kv, ")) {\n", pad1, "switch (al_int(", kv, ")) {\n", xar_cpp_render_switch_clauses_opt(
            int_cls,
            mode,
            al_fx_add(lvl, int64_t{2}),
            env2,
            stbl,
            true,
            multi_ret,
            nullptr,
            true,
            nullptr
          ), pad1, "}\n", pad, "}\n");
        }
      } else {
        return al_cat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "if (al_is_int(", kv, ")) {\n", pad1, "switch (al_int(", kv, ")) {\n", xar_cpp_render_switch_clauses_opt(
          int_cls,
          mode,
          al_fx_add(lvl, int64_t{2}),
          env2,
          stbl,
          true,
          multi_ret,
          nullptr,
          true,
          nullptr
        ), pad1, "}\n", pad, "}\n", al_if(al_truthy(has_def), [&]() { return xar_cpp_render_stmts(def_body, mode, lvl, env2, stbl, multi_ret, nullptr); }, [&]() { return xar_cpp_emit_nil_fallback(mode, lvl, env2, stbl, multi_ret); }));
      }
    }
  } else {
    return al_cat(pad, "const auto ", kv, " = ", kstr, ";\n", xar_cpp_render_case_if_clauses(
      kv,
      clauses,
      mode,
      lvl,
      env2,
      stbl,
      true,
      multi_ret,
      nullptr
    ));
  }
}

/// Render `(match ...)` in C++20 by binding the scrutinee once by value (`const auto`) and emitting `std::get_if`/`al_get_if` chains.
[[nodiscard]] AlVal xar_cpp_render_match_stmt(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto multi_ret) {
  const auto pad = xar_cpp_indent(lvl);
  const auto sstr = xar_indent_cont(xar_cpp_render_expr(scrut, env, stbl), pad);
  const auto is_adt = xar_match_adt_in_p(clauses, env, stbl);
  const auto [mv, env2] = xar_cpp_env_alloc(al_sym("xar_m"), env);
  const auto slt = al_if((al_is_sym(scrut) && (!al_is_null(stbl))), [&]() { return al_get(stbl, al_cat("__cpp_ltype_", sstr)); }, [&]() { return nullptr; });
  const auto stbl1 = al_if(al_is_str(slt), [&]() { return al_put(stbl, al_cat("__cpp_ltype_", mv), slt); }, [&]() { return stbl; });
  const auto stbl2 = al_if(((!al_is_null(stbl1)) && al_truthy(xar_cpp_expr_is_list_p(scrut, env, stbl))), [&]() { return al_put(stbl1, al_cat("__cpp_is_list_", mv), true); }, [&]() { return stbl1; });
  const auto mstr = xar_cpp_render_match_clauses(mv, clauses, mode, lvl, env2, stbl2, is_adt, multi_ret);
  const auto bind_s = al_if((!(al_truthy(xar_str_contains_p(mstr, mv)))), [&]() { return al_cat(pad, "(void)(", sstr, ");\n"); }, [&]() { return al_cat(pad, "const auto ", mv, " = ", sstr, ";\n"); });
  return al_cat(bind_s, mstr);
}

/// Render `(recv-match ...)` in C++20 using `al_recv()` or `al_recv_timeout(...)`.
[[nodiscard]] AlVal xar_cpp_render_recv_match_stmt(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto multi_ret) {
  const auto [pcls, has_after, to_e, abody] = xar_split_recv_clauses(clauses, nullptr);
  const auto pad = xar_cpp_indent(lvl);
  const auto is_adt = xar_match_adt_in_p(pcls, env, stbl);
  if (!al_truthy(has_after)) {
    const auto [mv, env2] = xar_cpp_env_alloc(al_sym("xar_msg"), env);
    return al_cat(pad, "const auto ", mv, " = al_recv(); // recv-match\n", al_if(al_is_null(pcls), [&]() { return xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret); }, [&]() { return xar_cpp_render_match_clauses(mv, pcls, mode, lvl, env2, stbl, is_adt, multi_ret); }));
  } else {
    const auto [msgv, env1] = xar_cpp_env_alloc(al_sym("xar_msg"), env);
    const auto [mv, env2] = xar_cpp_env_alloc(al_sym("xar_m"), env1);
    const auto tstr = xar_cpp_render_expr(to_e, env, stbl);
    const auto pad1 = xar_cpp_indent(al_fx_add(lvl, int64_t{1}));
    const auto astr = xar_cpp_render_stmts(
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
        return xar_cpp_emit_nil_fallback(mode, al_fx_add(lvl, int64_t{1}), env, stbl, multi_ret);
      } else {
        return xar_cpp_render_match_clauses(
          mv,
          pcls,
          mode,
          al_fx_add(lvl, int64_t{1}),
          env2,
          stbl,
          is_adt,
          multi_ret
        );
      }
    }();
    return al_cat(pad, "const auto ", msgv, " = al_recv_timeout(", tstr, "); // recv-match\n", pad, "if (al_is_null(", msgv, ")) {\n", astr, pad, "} else {\n", al_if(al_is_null(pcls), [&]() { return ""; }, [&]() { return al_cat(pad1, "const auto ", mv, " = al_at_c<1>(", msgv, ");\n"); }), mstr, pad, "}\n");
  }
}

/// Render a sequence of Alien body forms into C++20 statements in `ret`, `ret-typed`, or `void` mode.
[[nodiscard]] AlVal xar_cpp_render_stmts(auto stmts, auto mode, auto lvl, auto env, auto stbl, auto multi_ret, auto acc) {
  if (!al_is_pair(stmts)) {
    return al_bytes_concat(al_reverse(al_cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)));
  } else {
    const auto cur = al_head(stmts);
    const auto rem = al_tail(stmts);
    if (al_is_pair(rem)) {
      const auto s1 = [&]() -> AlVal {
        if (al_truthy(xar_stmt_needs_block_p(cur, true))) {
          const auto pad = xar_cpp_indent(lvl);
          return al_cat(pad, "{\n", xar_cpp_render_stmts(
            al_list(cur),
            "void",
            al_fx_add(lvl, int64_t{1}),
            env,
            stbl,
            nullptr,
            nullptr
          ), pad, "}\n");
        } else {
          return xar_cpp_render_stmts(al_list(cur), "void", lvl, env, stbl, nullptr, nullptr);
        }
      }();
      return xar_cpp_render_stmts(rem, mode, lvl, env, stbl, multi_ret, al_cons(s1, acc));
    } else if (al_is_pair(cur) && al_is_sym(al_head(cur))) {
      const auto hn = al_str(al_head(cur));
      const auto args = al_tail(cur);
      if (al_equal(hn, "progn")) {
        if (al_is_null(args)) {
          return al_bytes_concat(al_reverse(al_cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)));
        } else {
          return xar_cpp_render_stmts(args, mode, lvl, env, stbl, multi_ret, acc);
        }
      } else if (al_equal(hn, "with-arena")) {
        const auto pad = xar_cpp_indent(lvl);
        const auto cbody = al_if(al_is_null(args), [&]() { return al_list(nullptr); }, [&]() { return args; });
        return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "// with-arena\n", xar_cpp_render_stmts(cbody, mode, lvl, env, stbl, multi_ret, nullptr)), acc)));
      } else if (al_truthy(xar_str_eq2(hn, "let", "par-let")) && al_is_pair(args)) {
        const auto bnds = al_head(args);
        const auto body = al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); });
        const auto is_par = al_equal(hn, "par-let");
        const auto pad = xar_cpp_indent(lvl);
        if (!al_truthy(xar_proper_list_p(bnds))) {
          return xar_cpp_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc);
        } else {
          const auto [pbnds, env2, stbl2] = xar_cpp_let_prep_loop(bnds, body, env, env, stbl, nullptr);
          const auto cmt = al_if(al_truthy(is_par), [&]() { return al_cat(pad, "// par-let\n"); }, [&]() { return ""; });
          const auto bstr = al_cat(cmt, xar_cpp_emit_let_bnds(pbnds, lvl, nullptr));
          return xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, al_cons(bstr, acc));
        }
      } else if (al_equal(hn, "let*") && al_is_pair(args)) {
        const auto bnds = al_head(args);
        const auto body = al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); });
        if (!al_truthy(xar_proper_list_p(bnds))) {
          return xar_cpp_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc);
        } else {
          const auto [env2, stbl2, bstr] = xar_cpp_letstar_emit_loop(bnds, body, lvl, env, stbl, nullptr);
          return xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, al_cons(bstr, acc));
        }
      } else if (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto vars = al_head(args);
        const auto prod = al_head(al_tail(args));
        const auto body = al_if(al_is_null(al_tail(al_tail(args))), [&]() { return al_list(nullptr); }, [&]() { return al_tail(al_tail(args)); });
        const auto [env2, stbl2, bstr] = xar_cpp_emit_mvlet(vars, prod, lvl, env, stbl);
        return xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, al_cons(bstr, acc));
      } else if (al_equal(hn, "if")) {
        const auto n = xar_proper_list_len(args);
        if (n < int64_t{2}) {
          return al_bytes_concat(al_reverse(al_cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)));
        } else {
          const auto tst = al_head(args);
          const auto thn = al_head(al_tail(args));
          const auto els = al_if((n >= int64_t{3}), [&]() { return al_head(al_tail(al_tail(args))); }, [&]() { return nullptr; });
          const auto s = xar_cpp_render_if_chain(tst, thn, els, mode, lvl, env, stbl, true, multi_ret, nullptr);
          return al_bytes_concat(al_reverse(al_cons(s, acc)));
        }
      } else if (al_equal(hn, "cond")) {
        return al_bytes_concat(al_reverse(al_cons(xar_cpp_render_cond_chain(args, mode, lvl, env, stbl, true, multi_ret, nullptr), acc)));
      } else if (al_equal(hn, "->>")) {
        return xar_cpp_render_stmts(
          al_list(xar_desugar_thread(args, env)),
          mode,
          lvl,
          env,
          stbl,
          multi_ret,
          acc
        );
      } else if (al_equal(hn, "case") && al_is_pair(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_cpp_render_case_stmt(al_head(args), al_tail(args), mode, lvl, env, stbl, multi_ret), acc)));
      } else if (al_equal(hn, "match") && al_is_pair(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_cpp_render_match_stmt(al_head(args), al_tail(args), mode, lvl, env, stbl, multi_ret), acc)));
      } else if (al_equal(hn, "recv-match") && al_is_pair(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_cpp_render_recv_match_stmt(args, mode, lvl, env, stbl, multi_ret), acc)));
      } else if (al_equal(hn, "error")) {
        const auto pad = xar_cpp_indent(lvl);
        const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
        const auto arg_s = al_list_head_or(vals, "\"error\"");
        return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "throw std::runtime_error(al_str(", arg_s, "));\n"), acc)));
      } else if (al_equal(hn, "setq") &&
        (xar_proper_list_len(args) == int64_t{2}) &&
        al_is_sym(al_head(args))) {
        const auto pad = xar_cpp_indent(lvl);
        const auto vnm = xar_cpp_env_lookup(al_str(al_head(args)), env, stbl);
        const auto val = xar_indent_cont(xar_cpp_render_expr(al_head(al_tail(args)), env, stbl), pad);
        const auto asgn = al_cat(pad, vnm, " = ", val, ";\n");
        const auto tail = al_if(al_equal(mode, "void"), [&]() { return ""; }, [&]() { return al_cat(pad, "return ", vnm, ";\n"); });
        return al_bytes_concat(al_reverse(al_cons(al_cat(asgn, tail), acc)));
      } else if (al_equal(hn, "while") && al_is_pair(args)) {
        const auto pad = xar_cpp_indent(lvl);
        const auto cstr = xar_indent_cont(
          xar_cpp_strip_outer_parens(xar_cpp_render_cond(al_head(args), env, stbl)),
          pad
        );
        const auto bstr = xar_cpp_render_stmts(
          al_tail(args),
          "void",
          al_fx_add(lvl, int64_t{1}),
          env,
          stbl,
          nullptr,
          nullptr
        );
        const auto loop_s = al_cat(pad, "while (", cstr, ") {\n", bstr, pad, "}\n");
        const auto tail = al_if(al_equal(mode, "void"), [&]() { return ""; }, [&]() { return xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret); });
        return al_bytes_concat(al_reverse(al_cons(al_cat(loop_s, tail), acc)));
      } else if (al_equal(hn, "catch-return")) {
        const auto pad = xar_cpp_indent(lvl);
        const auto cap = xar_cpp_cap_ref(stbl);
        const auto cbody = al_if(al_is_null(args), [&]() { return al_list(nullptr); }, [&]() { return args; });
        const auto stbl_any = al_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", nullptr);
        const auto bstr = xar_cpp_render_stmts(
          cbody,
          "ret",
          al_fx_add(lvl, int64_t{1}),
          env,
          stbl_any,
          nullptr,
          nullptr
        );
        const auto call = al_cat("al_catch_return(", cap, "() -> AlVal {\n", bstr, pad, "})");
        return al_bytes_concat(al_reverse(al_cons(xar_cpp_emit_ret_str(call, mode, lvl, multi_ret), acc)));
      } else if (al_equal(hn, "return-val")) {
        const auto pad = xar_cpp_indent(lvl);
        const auto vstr = al_if(al_is_null(args), [&]() { return "nullptr"; }, [&]() { return xar_indent_cont(xar_cpp_render_expr(al_head(args), env, stbl), pad); });
        return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "al_return_val(", vstr, ");\n"), acc)));
      } else if (al_equal(hn, "values")) {
        const auto rty_cur = al_if(((!al_truthy(multi_ret)) || al_is_null(stbl)), [&]() { return nullptr; }, [&]() { return xar_cpp_resolve_alias(al_get(stbl, "__cpp_cur_ret_ty"), env, stbl); });
        const auto tup_ets = xar_cpp_tuple_elem_tys(rty_cur);
        const auto vals = al_if((al_truthy(multi_ret) && (!al_is_null(tup_ets))), [&]() { return xar_cpp_render_tuple_args(args, tup_ets, env, stbl, nullptr); }, [&]() { return xar_cpp_render_expr_list(args, env, stbl, nullptr); });
        const auto n = xar_proper_list_len(vals);
        const auto pad = xar_cpp_indent(lvl);
        if (al_equal(mode, "void")) {
          return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "(void)al_values(", xar_indent_cont(al_string_join(vals, ", "), pad), ");\n"), acc)));
        } else if (n == int64_t{0}) {
          return al_bytes_concat(al_reverse(al_cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)));
        } else if (n == int64_t{1}) {
          return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "return ", xar_indent_cont(al_head(vals), pad), ";\n"), acc)));
        } else if (al_truthy(multi_ret)) {
          return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "return std::make_tuple(", xar_indent_cont(al_string_join(vals, ", "), pad), ");\n"), acc)));
        } else {
          return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "return al_values(", xar_indent_cont(al_string_join(vals, ", "), pad), ");\n"), acc)));
        }
      } else {
        const auto estr = al_if(al_equal(mode, "void"), [&]() { return xar_cpp_render_expr(cur, env, stbl); }, [&]() { return xar_cpp_render_ret_expr(cur, env, stbl); });
        return al_bytes_concat(al_reverse(al_cons(xar_cpp_emit_ret_str(estr, mode, lvl, multi_ret), acc)));
      }
    } else {
      const auto estr = al_if(al_equal(mode, "void"), [&]() { return xar_cpp_render_expr(cur, env, stbl); }, [&]() { return xar_cpp_render_ret_expr(cur, env, stbl); });
      return al_bytes_concat(al_reverse(al_cons(xar_cpp_emit_ret_str(estr, mode, lvl, multi_ret), acc)));
    }
  }
}

/// Extract raw parameter name strings matching `xar-cpp-bind-params-loop` order (its `&rest` tail binds one name, macro or not) for unused-parameter detection.
[[nodiscard]] AlVal xar_cpp_raw_param_names_loop(auto ps, auto is_macro, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_is_pair(ps) &&
    al_is_sym(al_head(ps)) &&
    al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
    if (al_is_pair(al_tail(ps))) {
      const auto [sym, _ht, _ty, _hp, _pr] = xar_split_typed_param(al_head(al_tail(ps)));
      return al_reverse(al_cons(al_if(al_is_sym(sym), [&]() { return al_str(sym); }, [&]() { return "_"; }), acc));
    } else {
      return al_reverse(acc);
    }
  } else if (al_is_pair(ps)) {
    const auto [sym, _ht, _ty, _hp, _pr] = xar_split_typed_param(al_head(ps));
    return xar_cpp_raw_param_names_loop(
      al_tail(ps),
      is_macro,
      al_cons(al_if(al_is_sym(sym), [&]() { return al_str(sym); }, [&]() { return "_"; }), acc)
    );
  } else if (al_is_sym(ps)) {
    return al_reverse(al_cons(al_str(ps), acc));
  } else {
    return al_reverse(acc);
  }
}

/// Check whether any type expression in a list mentions a template parameter in `tpset`.
[[nodiscard]] bool xar_ty_list_mentions_tpset_p(auto xs, auto tpset) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xar_ty_mentions_tpset_p(al_head(xs), tpset)) {
    return true;
  } else {
    return xar_ty_list_mentions_tpset_p(al_tail(xs), tpset);
  }
}

/// Check whether a raw type expression mentions any template type parameter in `tpset`, used by
/// C++20 to wrap generic `std::function<...>` parameters in `std::type_identity_t<...>` so lambdas
/// do not block template argument deduction.
[[nodiscard]] bool xar_ty_mentions_tpset_p(auto ty, auto tpset) {
  if (al_is_null(tpset)) {
    return false;
  } else if (al_is_sym(ty)) {
    const auto [_isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    return al_has(tpset, nm);
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    if (al_truthy(xar_str_eq2(hn, "fn", "function"))) {
      const auto args = al_tail(ty);
      return ((al_is_pair(args) && xar_ty_list_mentions_tpset_p(al_head(args), tpset)) ||
        (al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          xar_ty_mentions_tpset_p(al_head(al_tail(args)), tpset)));
    } else {
      return xar_ty_list_mentions_tpset_p(al_tail(ty), tpset);
    }
  } else if (al_is_pair(ty)) {
    return xar_ty_list_mentions_tpset_p(ty, tpset);
  } else {
    return false;
  }
}

/// Render a C++20 parameter type, wrapping `std::function<...>` in `std::type_identity_t<...>` when
/// it references an enclosing template parameter so callers can pass lambdas directly.
[[nodiscard]] std::string xar_cpp_render_param_type(auto ty, auto kw, auto env, auto stbl) {
  if (al_truthy(xar_t21_bor_type_p(ty))) {
    return xar_t21_bor_view_cpp(ty, kw, env, stbl);
  } else {
    const auto base = xar_cpp_render_type(ty, kw, env, stbl);
    const auto tpset = xar_eff_tpset(nullptr, stbl);
    if (al_truthy(xar_ty_is_fn_p(ty)) &&
      (!al_is_null(tpset)) &&
      xar_ty_mentions_tpset_p(ty, tpset)) {
      return al_cat("std::type_identity_t<", base, ">");
    } else {
      return base;
    }
  }
}

/// Record rendered C++20 parameter types in `stbl` so `match` knows static `std::variant` and struct scrutinees.
[[nodiscard]] AlVal xar_cpp_record_param_types(auto pnames, auto ptypes, auto stbl) {
  if (al_is_null(pnames) || al_is_null(ptypes)) {
    return stbl;
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    return xar_cpp_record_param_types(
      al_tail(pnames),
      al_tail(ptypes),
      [&]() -> AlVal {
        if (al_is_str(ty) && (!(al_equal(nm, "_")))) {
          if (al_equal(ty, "AlVal") || al_equal(ty, "auto")) {
            return al_put(stbl, al_cat("__cpp_vty_", nm), ty);
          } else {
            return al_put(al_put(stbl, al_cat("__cpp_ltype_", nm), ty), al_cat("__cpp_vty_", nm), ty);
          }
        } else {
          return stbl;
        }
      }()
    );
  }
}

/// Record which bound parameters have static Alien `list` types (including `&rest` tails) so `(null xs)` distinguishes empty lists from empty vectors.
[[nodiscard]] AlVal xar_cpp_record_param_lists(auto pnames, auto raw_params, auto is_macro, auto env, auto stbl) {
  if (al_is_null(pnames) || al_is_null(raw_params)) {
    return stbl;
  } else if (al_is_pair(raw_params) &&
    al_is_sym(al_head(raw_params)) &&
    al_equal(al_string_downcase(al_str(al_head(raw_params))), "&rest")) {
    const auto nm = al_head(pnames);
    if (al_equal(nm, "_")) {
      return stbl;
    } else {
      return al_put(stbl, al_cat("__cpp_is_list_", nm), true);
    }
  } else if (al_is_pair(raw_params)) {
    const auto [_sym, has_ty, ty, _hp, _pr] = xar_split_typed_param(al_head(raw_params));
    const auto nm = al_head(pnames);
    const auto st2 = [&]() -> AlVal {
      if ((!(al_equal(nm, "_"))) &&
        al_truthy(has_ty) &&
        al_truthy(xar_cpp_alien_ty_is_list_p(ty, env, stbl))) {
        return al_put(stbl, al_cat("__cpp_is_list_", nm), true);
      } else {
        return stbl;
      }
    }();
    return xar_cpp_record_param_lists(al_tail(pnames), al_tail(raw_params), is_macro, env, st2);
  } else if (al_is_sym(raw_params) && al_truthy(is_macro)) {
    const auto nm = al_head(pnames);
    if (al_equal(nm, "_")) {
      return stbl;
    } else {
      return al_put(stbl, al_cat("__cpp_is_list_", nm), true);
    }
  } else {
    return stbl;
  }
}

/// Format bound parameter names and C++20 types for forward prototypes, collecting a variadic `&rest`
/// tail into one `const std::vector<T>& nm` parameter (`T` is `AlVal` when the tail is untyped) and
/// emitting unnamed types for `_`.
[[nodiscard]] AlVal xar_cpp_fmt_params(auto pnames, auto ptypes, auto has_rest, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto is_last = al_is_null(al_tail(pnames));
    const auto rest_ty = al_if((al_is_null(ty) || al_equal(ty, "auto")), [&]() { return "AlVal"; }, [&]() { return ty; });
    const auto entry = [&]() -> AlVal {
      if (al_truthy(has_rest) && al_truthy(is_last)) {
        return al_cat("const std::vector<", rest_ty, ">&", al_if(al_equal(nm, "_"), [&]() { return ""; }, [&]() { return al_cat(" ", nm); }));
      } else if (al_equal(nm, "_")) {
        return ty;
      } else {
        return al_cat(ty, " ", nm);
      }
    }();
    return xar_cpp_fmt_params(al_tail(pnames), al_tail(ptypes), has_rest, al_cons(entry, acc));
  }
}

/// Format parameter declarations for function/lambda definitions, marking unused parameters `[[maybe_unused]]` for `-Werror=unused-parameter` and keeping the typed `&rest` element type the prototype declares.
[[nodiscard]] AlVal xar_cpp_fmt_params_def_loop(auto pnames, auto ptypes, auto raws, auto has_rest, auto used_syms, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto raw = al_if(al_is_pair(raws), [&]() { return al_head(raws); }, [&]() { return "_"; });
    const auto rem_r = al_if(al_is_pair(raws), [&]() { return al_tail(raws); }, [&]() { return nullptr; });
    const auto is_last = al_is_null(al_tail(pnames));
    const auto rest_ty = al_if((al_is_null(ty) || al_equal(ty, "auto")), [&]() { return "AlVal"; }, [&]() { return ty; });
    const auto is_unused = ((!(al_equal(nm, "_"))) && (!al_is_null(used_syms)) && (!(al_has(used_syms, raw))));
    const auto mu = (al_truthy(is_unused) ? "[[maybe_unused]] " : "");
    const auto elide_wild = (al_equal(nm, "_") && (al_is_null(used_syms) || (!(al_has(used_syms, raw)))));
    const auto entry = [&]() -> AlVal {
      if (al_truthy(has_rest) && al_truthy(is_last)) {
        return al_cat(al_if(al_truthy(elide_wild), [&]() { return ""; }, [&]() { return mu; }), "const std::vector<", rest_ty, ">&", al_if(al_truthy(elide_wild), [&]() { return ""; }, [&]() { return al_cat(" ", nm); }));
      } else if (al_truthy(elide_wild)) {
        return ty;
      } else {
        return al_cat(mu, ty, " ", nm);
      }
    }();
    return xar_cpp_fmt_params_def_loop(
      al_tail(pnames),
      al_tail(ptypes),
      rem_r,
      has_rest,
      used_syms,
      al_cons(entry, acc)
    );
  }
}

/// Format function or lambda definition parameters with `[[maybe_unused]]` on parameters absent from `used-syms`.
[[nodiscard]] AlVal xar_cpp_fmt_params_def(auto pnames, auto ptypes, auto raw_params, auto has_rest, auto used_syms, auto is_macro) {
  const auto raws = xar_cpp_raw_param_names_loop(raw_params, is_macro, nullptr);
  return xar_cpp_fmt_params_def_loop(pnames, ptypes, raws, has_rest, used_syms, nullptr);
}

/// Inspect a list of `cond`/`case`/`match` clauses for a multi-value `(values ...)` tail arity >= 2.
[[nodiscard]] AlVal xar_cpp_clauses_values_arity(auto clauses, auto is_match) {
  if (!al_is_pair(clauses)) {
    return int64_t{0};
  } else {
    const auto cl = al_head(clauses);
    const auto a = [&]() -> AlVal {
      if (!al_is_pair(cl)) {
        return int64_t{0};
      } else if (al_truthy(is_match)) {
        const auto [_p, _hg, _g, b] = xar_split_match_clause(cl);
        return xar_cpp_body_values_arity(b);
      } else if (al_is_pair(al_tail(cl))) {
        return xar_cpp_body_values_arity(al_tail(cl));
      } else {
        return int64_t{0};
      }
    }();
    if (a >= int64_t{2}) {
      return a;
    } else {
      return xar_cpp_clauses_values_arity(al_tail(clauses), is_match);
    }
  }
}

/// Inspect a single expression in tail position to infer multi-return `(values ...)` arity (including `cond`/`case`/`match`).
[[nodiscard]] AlVal xar_cpp_expr_values_arity(auto e) {
  if (!(al_is_pair(e) && al_is_sym(al_head(e)))) {
    return int64_t{0};
  } else {
    const auto hn = al_str(al_head(e));
    const auto args = al_tail(e);
    if (al_equal(hn, "values")) {
      return xar_proper_list_len(args);
    } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
      if (al_is_pair(args) && al_is_pair(al_tail(args))) {
        return xar_cpp_body_values_arity(al_tail(args));
      } else {
        return int64_t{0};
      }
    } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
      if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args)))) {
        return xar_cpp_body_values_arity(al_tail(al_tail(args)));
      } else {
        return int64_t{0};
      }
    } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena")) {
      return xar_cpp_body_values_arity(args);
    } else if (al_equal(hn, "if") && (xar_proper_list_len(args) >= int64_t{2})) {
      const auto a1 = xar_cpp_expr_values_arity(al_head(al_tail(args)));
      if (a1 >= int64_t{2}) {
        return a1;
      } else if (al_is_pair(al_tail(al_tail(args)))) {
        return xar_cpp_expr_values_arity(al_head(al_tail(al_tail(args))));
      } else {
        return int64_t{0};
      }
    } else if (al_equal(hn, "cond")) {
      return xar_cpp_clauses_values_arity(args, nullptr);
    } else if (al_equal(hn, "case") && al_is_pair(args)) {
      return xar_cpp_clauses_values_arity(al_tail(args), nullptr);
    } else if (al_equal(hn, "match") && al_is_pair(args)) {
      return xar_cpp_clauses_values_arity(al_tail(args), true);
    } else {
      return int64_t{0};
    }
  }
}

/// Render the prototype line for a C++20 function or macro, using concrete `std::tuple<AlVal, ...>` (never deduced `auto`) for inferred multi-return.
[[nodiscard]] AlVal xar_cpp_render_defun_proto(auto form, auto kind_tag, auto env0, auto stbl) {
  const auto [_fn_sym, fn_raw, tparams0] = xar_split_fn_hdr(al_head(al_tail(form)));
  const auto [tparams_all, evars] = xar_partition_tparams(tparams0);
  const auto lenvs = xar_t12_len_tparams(form, tparams_all);
  const auto tparams = xar_t12_strip_len_tps(tparams_all, lenvs, nullptr);
  const auto params = al_head(al_tail(al_tail(form)));
  const auto rest = al_tail(al_tail(al_tail(form)));
  const auto kw = xar_env_kw(env0);
  const auto cm = xar_env_curmod(env0);
  const auto fn_name = xar_cpp_fn_name_for(fn_raw, cm, kw);
  const auto mod_ctx = xar_env_to_mod_ctx(env0);
  if (!(al_is_null(params) || al_is_pair(params) || al_is_sym(params))) {
    return "";
  } else {
    const auto [tvars, tpset0] = xar_cpp_disambig_tparams(tparams, kw, env0, stbl, nullptr);
    const auto tpset = xar_t12_tpset_with_lens(tpset0, lenvs);
    const auto bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(al_head(al_tail(form))), nullptr);
    const auto evset = al_if(al_is_null(evars), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(evars, AlMap{}); });
    const auto stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
    const auto tdecl = [&]() -> AlVal {
      if (!al_is_null(xar_t15_where(al_head(al_tail(form))))) {
        return xar_t15_cpp_tparams_decl(
          al_head(al_tail(form)),
          tvars,
          bounds,
          env0,
          stbl_tp,
          kw,
          tpset
        );
      } else if (al_truthy(xar_any_bounds_p(bounds))) {
        return xar_cpp_tparams_decl_b(tvars, bounds, env0, stbl, kw, nullptr, nullptr);
      } else {
        return xar_cpp_fmt_tparams_decl_opts(tvars, true, nullptr);
      }
    }();
    const auto [has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, body] = xar_split_defun_parts_ev(rest, evset);
    const auto [ret_ty_expr, _hrp, _rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
      if (al_truthy(has_ret)) {
        return xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx);
      } else {
        return std::make_tuple(nullptr, nullptr, nullptr);
      }
    }();
    const auto [pnames, ptypes, has_rest, _pr, _up, env1] = xar_cpp_bind_params(params, al_equal(kind_tag, "macro"), env0, stbl_tp);
    const auto inferred_mv = al_if(al_truthy(has_ret), [&]() { return int64_t{0}; }, [&]() { return xar_cpp_body_values_arity(body); });
    const auto ret_ann = [&]() -> AlVal {
      if (al_truthy(has_ret)) {
        return xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_tp, tpset);
      } else if (inferred_mv >= int64_t{2}) {
        return xar_cpp_tuple_alval_loop(inferred_mv, nullptr);
      } else {
        return "AlVal";
      }
    }();
    const auto pstr = xar_cpp_fmt_params(pnames, ptypes, has_rest, nullptr);
    return al_cat(tdecl, "[[nodiscard]] ", ret_ann, " ", fn_name, "(", pstr, ");\n");
  }
}

/// Collect non-quoted symbols inside a quasiquote template matching `want` (or all when `want` is `nil`), skipping leaf atoms inline.
[[nodiscard]] AlVal xar_cpp_collect_qq_refs_in(auto expr, auto depth, auto want, auto acc) {
  if (!al_is_pair(expr)) {
    return acc;
  } else {
    const auto a = al_head(expr);
    if (al_is_sym(a) &&
      (al_eq(a, al_sym("unquote")) || al_eq(a, al_sym("unquote-splicing"))) &&
      al_is_pair(al_tail(expr))) {
      if (depth == int64_t{1}) {
        return xar_cpp_collect_form_refs_in(al_head(al_tail(expr)), want, acc);
      } else {
        return xar_cpp_collect_qq_refs_in(
          al_head(al_tail(expr)),
          al_fx_sub(depth, int64_t{1}),
          want,
          acc
        );
      }
    } else if (al_is_sym(a) && al_eq(a, al_sym("quasiquote")) && al_is_pair(al_tail(expr))) {
      return xar_cpp_collect_qq_refs_in(
        al_head(al_tail(expr)),
        al_fx_add(depth, int64_t{1}),
        want,
        acc
      );
    } else if (al_is_pair(a)) {
      return xar_cpp_collect_qq_refs_in(
        al_tail(expr),
        depth,
        want,
        xar_cpp_collect_qq_refs_in(a, depth, want, acc)
      );
    } else {
      return xar_cpp_collect_qq_refs_in(al_tail(expr), depth, want, acc);
    }
  }
}

/// Single-pass filtered symbol collector inserting referenced symbols matching `want` (or all when `nil`) into `acc`, handling leaf atoms inline.
[[nodiscard]] AlVal xar_cpp_collect_form_refs_in(auto expr, auto want, auto acc) {
  if (al_is_pair(expr)) {
    const auto a = al_head(expr);
    if (al_is_sym(a)) {
      if (al_eq(a, al_sym("quote"))) {
        return acc;
      } else if (al_eq(a, al_sym("quasiquote"))) {
        if (al_is_pair(al_tail(expr))) {
          return xar_cpp_collect_qq_refs_in(al_head(al_tail(expr)), int64_t{1}, want, acc);
        } else {
          return acc;
        }
      } else {
        const auto s = al_str(a);
        const auto acc1 = al_if(((al_is_null(want) || al_has(want, s)) && (!(al_has(acc, s)))), [&]() { return al_put(acc, s, true); }, [&]() { return acc; });
        return xar_cpp_collect_form_refs_in(al_tail(expr), want, acc1);
      }
    } else if (al_is_pair(a)) {
      return xar_cpp_collect_form_refs_in(
        al_tail(expr),
        want,
        xar_cpp_collect_form_refs_in(a, want, acc)
      );
    } else {
      return xar_cpp_collect_form_refs_in(al_tail(expr), want, acc);
    }
  } else if (al_is_sym(expr)) {
    const auto s = al_str(expr);
    if ((al_is_null(want) || al_has(want, s)) && (!(al_has(acc, s)))) {
      return al_put(acc, s, true);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/// Single-pass symbol collector inserting every referenced symbol name in `expr` into HAMT set `acc` (O(|expr|)).
[[nodiscard]] AlVal xar_cpp_collect_form_refs(auto expr, auto acc) {
  return xar_cpp_collect_form_refs_in(expr, nullptr, acc);
}

/// Fused single-pass AST walk collecting both `(setq sym ...)` targets and referenced symbols in `want` (when non-nil).
[[nodiscard]] std::tuple<AlVal, AlVal> xar_cpp_collect_muts_and_used(auto expr, auto want, auto muts, auto used) {
  if (al_is_pair(expr)) {
    const auto a = al_head(expr);
    if (al_is_sym(a)) {
      if (al_eq(a, al_sym("quote"))) {
        return std::make_tuple(muts, used);
      } else if (al_eq(a, al_sym("quasiquote"))) {
        if ((!al_is_null(want)) && al_is_pair(al_tail(expr))) {
          return std::make_tuple(muts, xar_cpp_collect_qq_refs_in(al_head(al_tail(expr)), int64_t{1}, want, used));
        } else {
          return std::make_tuple(muts, used);
        }
      } else if (al_eq(a, al_sym("setq")) && al_is_pair(al_tail(expr)) && al_is_sym(al_head(al_tail(expr)))) {
        const auto sv = al_str(al_head(al_tail(expr)));
        const auto m1 = al_if(al_has(muts, sv), [&]() { return muts; }, [&]() { return al_put(muts, sv, true); });
        const auto u1 = al_if(((!al_is_null(want)) && al_has(want, sv) && (!(al_has(used, sv)))), [&]() { return al_put(used, sv, true); }, [&]() { return used; });
        const auto u2 = al_if(((!al_is_null(want)) && al_has(want, "setq") && (!(al_has(u1, "setq")))), [&]() { return al_put(u1, "setq", true); }, [&]() { return u1; });
        return xar_cpp_collect_muts_and_used(al_tail(al_tail(expr)), want, m1, u2);
      } else {
        const auto u1 = [&]() -> AlVal {
          if (!al_is_null(want)) {
            const auto s = al_str(a);
            if (al_has(want, s) && (!(al_has(used, s)))) {
              return al_put(used, s, true);
            } else {
              return used;
            }
          } else {
            return used;
          }
        }();
        return xar_cpp_collect_muts_and_used(al_tail(expr), want, muts, u1);
      }
    } else if (al_is_pair(a)) {
      const auto [m1, u1] = xar_cpp_collect_muts_and_used(a, want, muts, used);
      return xar_cpp_collect_muts_and_used(al_tail(expr), want, m1, u1);
    } else {
      return xar_cpp_collect_muts_and_used(al_tail(expr), want, muts, used);
    }
  } else if ((!al_is_null(want)) && al_is_sym(expr)) {
    const auto s = al_str(expr);
    if (al_has(want, s) && (!(al_has(used, s)))) {
      return std::make_tuple(muts, al_put(used, s, true));
    } else {
      return std::make_tuple(muts, used);
    }
  } else {
    return std::make_tuple(muts, used);
  }
}

/// Check whether a form is a `def`/`defun`/`def-`/`defun-local`/`defmacro` callable declaration.
[[nodiscard]] AlVal xar_cpp_is_fn_or_macro_p(auto f) {
  return al_and(
    al_is_pair(f),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(f)),
        [&]() -> AlVal {
          return al_and(
            (xar_proper_list_len(f) >= int64_t{3}),
            [&]() -> AlVal {
              return al_or(
                al_and(
                  (al_eq(al_head(f), al_sym("def")) ||
                    al_eq(al_head(f), al_sym("defun")) ||
                    al_eq(al_head(f), al_sym("def-")) ||
                    al_eq(al_head(f), al_sym("defun-local"))),
                  [&]() -> AlVal {
                    return xar_fn_hdr_p(al_head(al_tail(f)));
                  }
                ),
                [&]() -> AlVal {
                  return (al_eq(al_head(f), al_sym("defmacro")) && al_is_sym(al_head(al_tail(f))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Extract the raw name and kind tag of a `def`/`defmacro` form, or `nil`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_cpp_fn_form_info(auto f) {
  if (!al_truthy(xar_cpp_is_fn_or_macro_p(f))) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto hn = al_head(f);
    if (al_eq(hn, al_sym("defmacro"))) {
      return std::make_tuple(al_str(al_head(al_tail(f))), "macro");
    } else {
      const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      return std::make_tuple(fraw, ((al_eq(hn, al_sym("def-")) || al_eq(hn, al_sym("defun-local"))) ? "local" : "pub"));
    }
  }
}

/// Emit `struct Name;` forward declarations for surviving structs in `forms` right before function prototypes.
[[nodiscard]] AlVal xar_cpp_collect_struct_fwds_loop(auto forms, auto idx, auto last_ty, auto env, auto stbl, auto acc) {
  if (al_is_null(forms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (al_eq(al_head(f), al_sym("struct")) || al_eq(al_head(f), al_sym("defstruct"))) &&
      al_is_pair(al_tail(f)) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      const auto [_ssym, sname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(f)));
      const auto kw = xar_env_kw(env);
      const auto cm = xar_env_curmod(env);
      const auto cname = xar_cpp_decl_pascal(sname_raw, cm, stbl, kw);
      if (!(al_equal(al_get(last_ty, cname), idx))) {
        return xar_cpp_collect_struct_fwds_loop(
          rem,
          al_fx_add(idx, int64_t{1}),
          last_ty,
          env,
          stbl,
          acc
        );
      } else {
        const auto [tvars, _tpset] = xar_cpp_disambig_tparams(tparams, kw, env, stbl, al_list(cname));
        const auto tdecl = xar_cpp_fmt_tparams_decl(tvars, nullptr);
        return xar_cpp_collect_struct_fwds_loop(
          rem,
          al_fx_add(idx, int64_t{1}),
          last_ty,
          env,
          stbl,
          al_cons(al_cat(tdecl, "struct ", cname, ";\n"), acc)
        );
      }
    } else {
      return xar_cpp_collect_struct_fwds_loop(
        rem,
        al_fx_add(idx, int64_t{1}),
        last_ty,
        env,
        stbl,
        acc
      );
    }
  }
}

/// Collect forward declarations and the set of forward-declared C++ function names in O(N).
[[nodiscard]] std::tuple<AlVal, AlVal> xar_cpp_collect_fwd_decls_loop(auto forms, auto idx, auto last_val, auto want_fns, auto seen_refs, auto env, auto stbl, auto acc, auto fwd_set) {
  if (al_is_null(forms)) {
    return std::make_tuple(al_if(al_is_null(acc), [&]() { return ""; }, [&]() { return al_cat(al_bytes_concat(al_reverse(acc)), "\n"); }), fwd_set);
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    const auto skip_seen = (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (al_eq(al_head(f), al_sym("export")) || al_eq(al_head(f), al_sym("import"))));
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    const auto [fraw, ktag] = xar_cpp_fn_form_info(f);
    const auto cn = al_if(al_is_null(fraw), [&]() { return nullptr; }, [&]() { return xar_cpp_fn_name_for(fraw, cm, kw); });
    const auto is_surv = (al_is_null(fraw) ? true : al_equal(al_get(last_val, cn), idx));
    const auto needs_fwd = al_and(
      (!al_is_null(fraw)),
      [&]() -> AlVal {
        return al_and(is_surv, [&]() -> AlVal { return al_has(seen_refs, fraw); });
      }
    );
    const auto proto = al_if(al_truthy(needs_fwd), [&]() { return xar_cpp_render_defun_proto(f, ktag, env, stbl); }, [&]() { return ""; });
    const auto has_p = (al_len(proto) > int64_t{0});
    const auto acc2 = al_if(al_truthy(has_p), [&]() { return al_cons(proto, acc); }, [&]() { return acc; });
    const auto fwd2 = al_if(al_truthy(has_p), [&]() { return al_put(fwd_set, cn, true); }, [&]() { return fwd_set; });
    const auto seen2 = al_if((al_truthy(skip_seen) || (!al_truthy(is_surv))), [&]() { return seen_refs; }, [&]() { return xar_cpp_collect_form_refs_in(f, want_fns, seen_refs); });
    return xar_cpp_collect_fwd_decls_loop(
      rem,
      al_fx_add(idx, int64_t{1}),
      last_val,
      want_fns,
      seen2,
      env,
      stbl,
      acc2,
      fwd2
    );
  }
}

/// Render a top-level or namespace `def`/`defun`/`def-`/`defmacro` as a clean C++20 function or `inline const auto`.
[[nodiscard]] AlVal xar_cpp_render_defun_env(auto form, auto kind_tag, auto env0, auto stbl) {
  const auto [_fn_sym, fn_raw, tparams0] = xar_split_fn_hdr(al_head(al_tail(form)));
  const auto [tparams_all, evars] = xar_partition_tparams(tparams0);
  const auto lenvs = xar_t12_len_tparams(form, tparams_all);
  const auto tparams = xar_t12_strip_len_tps(tparams_all, lenvs, nullptr);
  const auto params = al_head(al_tail(al_tail(form)));
  const auto rest = al_tail(al_tail(al_tail(form)));
  const auto kw = xar_env_kw(env0);
  const auto cm = xar_env_curmod(env0);
  const auto fn_name = xar_cpp_fn_name_for(fn_raw, cm, kw);
  const auto mod_ctx = xar_env_to_mod_ctx(env0);
  const auto fwd_fns = al_get(stbl, "__cpp_fwd_fns");
  const auto was_fwd = ((!al_is_null(fwd_fns)) && al_has(fwd_fns, fn_name));
  const auto [tvars, tpset0] = xar_cpp_disambig_tparams(tparams, kw, env0, stbl, nullptr);
  const auto tpset = xar_t12_tpset_with_lens(tpset0, lenvs);
  const auto bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(al_head(al_tail(form))), nullptr);
  const auto evset = al_if(al_is_null(evars), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(evars, AlMap{}); });
  const auto stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
  const auto tdecl = [&]() -> AlVal {
    if (!al_is_null(xar_t15_where(al_head(al_tail(form))))) {
      return xar_t15_cpp_tparams_decl(
        al_head(al_tail(form)),
        tvars,
        bounds,
        env0,
        stbl_tp,
        kw,
        tpset
      );
    } else if (al_truthy(xar_any_bounds_p(bounds))) {
      return xar_cpp_tparams_decl_b(tvars, bounds, env0, stbl, kw, nullptr, nullptr);
    } else {
      return xar_cpp_fmt_tparams_decl_opts(tvars, (!al_truthy(was_fwd)), nullptr);
    }
  }();
  if (!(al_is_null(params) || al_is_pair(params) || al_is_sym(params))) {
    return al_cat("inline const auto ", fn_name, " = ", xar_cpp_render_expr(params, env0, stbl), ";\n\n");
  } else {
    const auto [has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body] = xar_split_defun_parts_ev(rest, evset);
    const auto [ret_ty_expr, has_rpred, rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
      if (al_truthy(has_ret)) {
        return xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx);
      } else {
        return std::make_tuple(nullptr, nullptr, nullptr);
      }
    }();
    const auto [pnames, ptypes, has_rest, param_reqs, uniq_ps, env1] = xar_cpp_bind_params(params, al_equal(kind_tag, "macro"), env0, stbl_tp);
    const auto is_mac = al_equal(kind_tag, "macro");
    const auto reqs = xar_append_fast(param_reqs, reqs0);
    const auto ens = al_if(al_truthy(has_rpred), [&]() { return al_cons(rpred, ens0); }, [&]() { return ens0; });
    const auto want_ps = al_if(al_is_null(params), [&]() { return nullptr; }, [&]() { return xar_cpp_param_raw_set(params, is_mac, AlMap{}); });
    const auto [muts0, used0] = xar_cpp_collect_muts_and_used(body, want_ps, AlMap{}, AlMap{});
    const auto muts = al_if((al_len(al_map_keys(muts0)) == int64_t{0}), [&]() { return nullptr; }, [&]() { return muts0; });
    const auto stbl_in = al_put(al_put(xar_cpp_stbl_in_fn(stbl_tp), "__cpp_muts", muts), "__cpp_cur_ret_ty", nullptr);
    const auto stbl_fn0 = xar_cpp_record_param_types(pnames, ptypes, stbl_in);
    const auto stbl_fn = xar_cpp_record_param_lists(pnames, params, is_mac, env1, stbl_fn0);
    const auto inferred_mv = al_if(al_truthy(has_ret), [&]() { return int64_t{0}; }, [&]() { return xar_cpp_body_values_arity(body); });
    const auto multi_ret = al_or(
      al_and(has_ret, [&]() -> AlVal { return xar_cpp_multi_ret_ty_p(ret_ty_expr); }),
      [&]() -> AlVal {
        return (inferred_mv >= int64_t{2});
      }
    );
    const auto ret_ann = [&]() -> AlVal {
      if (al_truthy(has_ret)) {
        return xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset);
      } else if (inferred_mv >= int64_t{2}) {
        return xar_cpp_tuple_alval_loop(inferred_mv, nullptr);
      } else {
        return "AlVal";
      }
    }();
    const auto ret_mode = ((al_equal(ret_ann, "AlVal") || (al_len(ret_ann) == int64_t{0})) ? "ret" : "ret-typed");
    const auto stbl_body = al_if(al_equal(ret_mode, "ret-typed"), [&]() { return al_put(stbl_fn, "__cpp_cur_ret_ty", ret_ann); }, [&]() { return al_put(stbl_fn, "__cpp_cur_ret_ty", nullptr); });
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
      } else if (al_truthy(is_mac)) {
        return "// macro\n";
      } else {
        return "";
      }
    }();
    const auto cap_cmt = al_if(al_is_null(cap_s), [&]() { return ""; }, [&]() { return al_cat("// effects: ", xar_cpp_sanitize_comment(cap_s, nullptr), "\n"); });
    const auto uniq_cmt = al_if(al_is_null(uniq_all), [&]() { return ""; }, [&]() { return al_cat("// !unique: ", xar_cpp_sanitize_comment(al_string_join(uniq_all, ", "), nullptr), "\n"); });
    const auto used1 = al_if((al_is_null(want_ps) || al_is_null(reqs)), [&]() { return used0; }, [&]() { return xar_cpp_collect_form_refs_in(reqs, want_ps, used0); });
    const auto used2 = al_if((al_is_null(want_ps) || al_is_null(ens)), [&]() { return used1; }, [&]() { return xar_cpp_collect_form_refs_in(ens, want_ps, used1); });
    const auto used_syms = al_if((al_is_null(want_ps) || al_is_null(decs)), [&]() { return used2; }, [&]() { return xar_cpp_collect_form_refs_in(decs, want_ps, used2); });
    const auto dec_s = xar_cpp_render_contract_comments(decs, "decreases", env1, stbl_fn, nullptr);
    const auto req_s = xar_cpp_render_contract_asserts(reqs, "requires", env1, stbl_fn, nullptr);
    const auto pstr = xar_cpp_fmt_params_def(pnames, ptypes, params, has_rest, used_syms, is_mac);
    const auto bstr = [&]() -> AlVal {
      if (al_is_null(ens)) {
        return xar_cpp_render_stmts(body, ret_mode, int64_t{1}, env1, stbl_body, multi_ret, nullptr);
      } else if (al_truthy(multi_ret)) {
        return al_cat(xar_cpp_render_contract_comments(ens, "ensures", env1, stbl_fn, nullptr), xar_cpp_render_stmts(body, ret_mode, int64_t{1}, env1, stbl_body, multi_ret, nullptr));
      } else {
        const auto [res_nm, env_ens] = xar_cpp_env_alloc(al_sym("result"), env1);
        const auto stbl_ens = al_if((al_is_str(ret_ann) && (!(al_equal(ret_ann, "AlVal")))), [&]() { return al_put(stbl_fn, al_cat("__cpp_ltype_", res_nm), ret_ann); }, [&]() { return stbl_fn; });
        const auto res_bind = [&]() -> AlVal {
          if (al_is_pair(body) &&
            al_is_null(al_tail(body)) &&
            (!al_truthy(xar_cpp_compound_form_p(al_head(body))))) {
            return al_cat("  const ", ret_ann, " ", res_nm, " = ", xar_cpp_render_ret_expr(al_head(body), env1, stbl_body), ";\n");
          } else {
            return al_cat("  const ", ret_ann, " ", res_nm, " = [&]() -> ", ret_ann, " {\n", xar_cpp_render_stmts(body, ret_mode, int64_t{2}, env1, stbl_body, nullptr, nullptr), "  }();\n");
          }
        }();
        return al_cat(res_bind, xar_cpp_render_contract_asserts(ens, "ensures", env_ens, stbl_ens, nullptr), "  return ", res_nm, ";\n");
      }
    }();
    return al_cat(kind_cmt, cap_cmt, uniq_cmt, tdecl, "[[nodiscard]] ", ret_ann, " ", fn_name, "(", pstr, ") {\n", dec_s, req_s, bstr, "}\n\n");
  }
}

/// Prepare deduplicated C++20 struct field names, constructor param names, and field types (boxing recursive/incomplete types in `AlBox<T>`).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_cpp_prep_struct_fields(auto fields, auto env, auto stbl, auto kw, auto tpset, auto box_set, auto acc_fn, auto acc_pn, auto acc_t, auto seen_f) {
  if (!al_is_pair(fields)) {
    return std::make_tuple(al_reverse(acc_fn), al_reverse(acc_pn), al_reverse(acc_t));
  } else {
    const auto [fsym, has_ty, ty] = xar_split_typed_item(al_head(fields));
    const auto fbase = xar_cpp_sanitize_ident(al_str(fsym), kw);
    const auto fnm = al_if(al_has(seen_f, fbase), [&]() { return xar_mangle_fresh(fbase, int64_t{2}, seen_f, seen_f); }, [&]() { return fbase; });
    const auto pnm = fnm;
    const auto stbl_b = al_if((al_is_null(box_set) || al_is_null(stbl)), [&]() { return stbl; }, [&]() { return al_put(stbl, "__cpp_box_types", box_set); });
    const auto fty = al_if(al_truthy(has_ty), [&]() { return xar_cpp_render_type_tp(ty, kw, env, stbl_b, tpset); }, [&]() { return "AlVal"; });
    return xar_cpp_prep_struct_fields(
      al_tail(fields),
      env,
      stbl,
      kw,
      tpset,
      box_set,
      al_cons(fnm, acc_fn),
      al_cons(pnm, acc_pn),
      al_cons(fty, acc_t),
      al_put(seen_f, fnm, true)
    );
  }
}

/// Format C++20 struct member declarations as 2-space indented `Type field;` lines.
[[nodiscard]] AlVal xar_cpp_struct_field_lines(auto fnames, auto ftypes, auto acc) {
  if (al_is_null(fnames)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_cpp_struct_field_lines(
      al_tail(fnames),
      al_tail(ftypes),
      al_cons(al_cat("  ", al_head(ftypes), " ", al_head(fnames), ";\n"), acc)
    );
  }
}

/// Format brace-initializer arguments as comma-separated `std::move(param)` items for C++20 constructors.
[[nodiscard]] AlVal xar_cpp_ctor_inits(auto pnames, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    return xar_cpp_ctor_inits(
      al_tail(pnames),
      al_cons(al_cat("std::move(", al_head(pnames), ")"), acc)
    );
  }
}

/// Render `(struct ...)` / `(defstruct ...)` as a C++20 `struct Name { ... };` plus an inline `make_name` constructor unless user-defined.
[[nodiscard]] AlVal xar_cpp_render_defstruct_env(auto form, auto env, auto stbl, auto fwd_types, auto box_set) {
  const auto [_ssym, sname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto kw = xar_env_kw(env);
  const auto cm = xar_env_curmod(env);
  const auto slow = al_string_downcase(sname_raw);
  const auto cname = xar_cpp_decl_pascal(sname_raw, cm, stbl, kw);
  const auto was_fwd = ((!al_is_null(fwd_types)) && al_has(fwd_types, slow));
  const auto [tvars, tpset] = xar_cpp_disambig_tparams(tparams, kw, env, stbl, al_list(cname));
  const auto tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, (!al_truthy(was_fwd)), nullptr);
  const auto tdecl_ctor = xar_cpp_fmt_tparams_decl(tvars, nullptr);
  const auto tuse = xar_cpp_fmt_tparams_use(tvars);
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
  const auto fields = xar_struct_fields_ctx(
    form,
    stbl_tp,
    al_if(al_is_null(tpset), [&]() { return AlMap{}; }, [&]() { return tpset; }),
    xar_env_to_mod_ctx(env)
  );
  const auto bset = al_put(al_if(al_is_null(box_set), [&]() { return AlMap{}; }, [&]() { return box_set; }), slow, true);
  const auto [fnames, pnames, ftypes] = xar_cpp_prep_struct_fields(
    fields,
    env,
    stbl_tp,
    kw,
    tpset,
    bset,
    nullptr,
    nullptr,
    nullptr,
    AlMap{}
  );
  const auto sdef = al_if(al_is_null(fnames), [&]() { return al_cat(tdecl, "struct ", cname, " {};\n\n"); }, [&]() { return al_cat(tdecl, "struct ", cname, " {\n", xar_cpp_struct_field_lines(fnames, ftypes, nullptr), "};\n\n"); });
  const auto make_raw = al_cat("make-", sname_raw);
  const auto user_has_make = (!(al_is_null(al_get(xar_env_rmap(env), make_raw))));
  const auto make_fn = xar_cpp_sanitize_ident(make_raw, kw);
  const auto ctor = al_if(al_truthy(user_has_make), [&]() { return ""; }, [&]() { return al_cat(tdecl_ctor, "[[nodiscard]] inline ", cname, tuse, " ", make_fn, "(", xar_cpp_ctor_params(pnames, ftypes, nullptr), ") {\n", "  return ", cname, tuse, "{", xar_cpp_ctor_inits(pnames, nullptr), "};\n", "}\n\n"); });
  return al_cat(sdef, ctor);
}

/// Collect PascalCase names of a `data`/`deftype` ADT and all its variants for seeding template-parameter disambiguation.
[[nodiscard]] AlVal xar_cpp_data_decl_names(auto variants, auto tname, auto cm, auto stbl, auto kw, auto single_same, auto acc) {
  if (al_is_null(variants)) {
    return al_cons(tname, acc);
  } else {
    const auto v = al_head(variants);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto vname0 = xar_cpp_decl_pascal(vraw, cm, stbl, kw);
    const auto vname = al_if(((!al_truthy(single_same)) && al_equal(vname0, tname)), [&]() { return al_cat(vname0, "Variant"); }, [&]() { return vname0; });
    return xar_cpp_data_decl_names(
      al_tail(variants),
      tname,
      cm,
      stbl,
      kw,
      single_same,
      al_cons(vname, al_cons(vname0, acc))
    );
  }
}

/// Check whether a type AST expression references any type name in `tset` (for recursive or forward-referenced types).
[[nodiscard]] AlVal xar_cpp_ty_refs_set_p(auto ty, auto tset) {
  if (al_is_null(tset)) {
    return nullptr;
  } else if (al_is_sym(ty)) {
    const auto [_isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    return al_has(tset, nm);
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    if (al_has(tset, hn)) {
      return true;
    } else if (al_equal(hn, "?") ||
      al_equal(hn, "tuple") ||
      al_equal(hn, "pair") ||
      al_equal(hn, "struct")) {
      return xar_cpp_ty_list_refs_set_p(al_tail(ty), tset);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Check whether any type expression in a list references a type in `tset`.
[[nodiscard]] AlVal xar_cpp_ty_list_refs_set_p(auto tys, auto tset) {
  if (!al_is_pair(tys)) {
    return nullptr;
  } else if (al_truthy(xar_cpp_ty_refs_set_p(al_head(tys), tset))) {
    return true;
  } else {
    return xar_cpp_ty_list_refs_set_p(al_tail(tys), tset);
  }
}

/// Collect into `acc` every type name from `cand-set` referenced directly (or inside `?`/`pair`/`tuple`) by `ty`.
[[nodiscard]] AlVal xar_cpp_collect_ty_refs(auto ty, auto cand_set, auto acc) {
  if (al_is_null(cand_set)) {
    return acc;
  } else if (al_is_sym(ty)) {
    const auto [_isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    if (al_has(cand_set, nm)) {
      return al_put(acc, nm, true);
    } else {
      return acc;
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    const auto a1 = al_if(al_has(cand_set, hn), [&]() { return al_put(acc, hn, true); }, [&]() { return acc; });
    return xar_cpp_collect_ty_list_refs(al_tail(ty), cand_set, a1);
  } else {
    return acc;
  }
}

/// Collect type references across a list of type expressions.
[[nodiscard]] AlVal xar_cpp_collect_ty_list_refs(auto tys, auto cand_set, auto acc) {
  if (!al_is_pair(tys)) {
    return acc;
  } else {
    return xar_cpp_collect_ty_list_refs(
      al_tail(tys),
      cand_set,
      xar_cpp_collect_ty_refs(al_head(tys), cand_set, acc)
    );
  }
}

/// Collect type references from a list of struct/variant field descriptors.
[[nodiscard]] AlVal xar_cpp_collect_fields_ty_refs(auto fields, auto cand_set, auto acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    const auto [_fs, has_ty, ty] = xar_split_typed_item(al_head(fields));
    return xar_cpp_collect_fields_ty_refs(
      al_tail(fields),
      cand_set,
      al_if(al_truthy(has_ty), [&]() { return xar_cpp_collect_ty_refs(ty, cand_set, acc); }, [&]() { return acc; })
    );
  }
}

/// Collect type references across all variants of a `(data ...)` / `(deftype ...)` form.
[[nodiscard]] AlVal xar_cpp_collect_variants_ty_refs(auto vs, auto cand_set, auto acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else {
    const auto v = al_head(vs);
    return xar_cpp_collect_variants_ty_refs(
      al_tail(vs),
      cand_set,
      al_if(al_is_pair(v), [&]() { return xar_cpp_collect_fields_ty_refs(al_tail(v), cand_set, acc); }, [&]() { return acc; })
    );
  }
}

/// Test whether any variant field in a `(data ...)` / `(deftype ...)` form references `tlow` (self-recursive ADT).
[[nodiscard]] AlVal xar_cpp_fields_ref_self_p(auto fields, auto tlow) {
  if (!al_is_pair(fields)) {
    return nullptr;
  } else {
    const auto [_fs, has_ty, ty] = xar_split_typed_item(al_head(fields));
    if (al_truthy(has_ty) && al_truthy(xar_cpp_ty_refs_set_p(ty, al_put(AlMap{}, tlow, true)))) {
      return true;
    } else {
      return xar_cpp_fields_ref_self_p(al_tail(fields), tlow);
    }
  }
}

/// Test whether any variant of an ADT is self-recursive.
[[nodiscard]] AlVal xar_cpp_data_is_self_rec_p(auto variants, auto tlow) {
  if (!al_is_pair(variants)) {
    return nullptr;
  } else {
    const auto v = al_head(variants);
    if (al_is_pair(v) && al_truthy(xar_cpp_fields_ref_self_p(al_tail(v), tlow))) {
      return true;
    } else {
      return xar_cpp_data_is_self_rec_p(al_tail(variants), tlow);
    }
  }
}

/// Collect variant type expressions (`Variant` or `Variant<A>`) for `using Name = std::variant<...>;`.
[[nodiscard]] AlVal xar_cpp_data_variant_types(auto variants, auto tname, auto tvars, auto cm, auto stbl, auto kw, auto single_same, auto acc) {
  if (al_is_null(variants)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(variants);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto vname0 = xar_cpp_decl_pascal(vraw, cm, stbl, kw);
    const auto vname = al_if(((!al_truthy(single_same)) && al_equal(vname0, tname)), [&]() { return al_cat(vname0, "Variant"); }, [&]() { return vname0; });
    const auto tuse = xar_cpp_fmt_tparams_use(tvars);
    return xar_cpp_data_variant_types(
      al_tail(variants),
      tname,
      tvars,
      cm,
      stbl,
      kw,
      single_same,
      al_cons(al_cat(vname, tuse), acc)
    );
  }
}

/// Emit forward `struct Variant;` declarations (with `= AlVal` defaults on first decl) for recursive or forward-referenced C++20 ADTs.
[[nodiscard]] AlVal xar_cpp_render_data_fwd_decls(auto variants, auto tname, auto tvars, auto cm, auto stbl, auto kw, auto single_same, auto acc) {
  if (al_is_null(variants)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto v = al_head(variants);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto vname0 = xar_cpp_decl_pascal(vraw, cm, stbl, kw);
    const auto vname = al_if(((!al_truthy(single_same)) && al_equal(vname0, tname)), [&]() { return al_cat(vname0, "Variant"); }, [&]() { return vname0; });
    const auto tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, true, nullptr);
    return xar_cpp_render_data_fwd_decls(
      al_tail(variants),
      tname,
      tvars,
      cm,
      stbl,
      kw,
      single_same,
      al_cons(al_cat(tdecl, "struct ", vname, ";\n"), acc)
    );
  }
}

/// Render each `(data ...)` / `(deftype ...)` ADT variant as a C++20 `struct` definition.
[[nodiscard]] AlVal xar_cpp_render_data_variants(auto variants, auto env, auto tname, auto tvars, auto tpset, auto stbl, auto kw, auto single_same, auto with_defs, auto box_set, auto acc) {
  if (al_is_null(variants)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto v = al_head(variants);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto vname0 = xar_cpp_decl_pascal(vraw, xar_env_curmod(env), stbl, kw);
    const auto vname = al_if(((!al_truthy(single_same)) && al_equal(vname0, tname)), [&]() { return al_cat(vname0, "Variant"); }, [&]() { return vname0; });
    const auto fields = al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; });
    const auto tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, with_defs, nullptr);
    const auto [fnames, _pnames, ftypes] = xar_cpp_prep_struct_fields(
      fields,
      env,
      stbl,
      kw,
      tpset,
      box_set,
      nullptr,
      nullptr,
      nullptr,
      AlMap{}
    );
    const auto vdef = al_if(al_is_null(fnames), [&]() { return al_cat(tdecl, "struct ", vname, " {};\n\n"); }, [&]() { return al_cat(tdecl, "struct ", vname, " {\n", xar_cpp_struct_field_lines(fnames, ftypes, nullptr), "};\n\n"); });
    return xar_cpp_render_data_variants(
      al_tail(variants),
      env,
      tname,
      tvars,
      tpset,
      stbl,
      kw,
      single_same,
      with_defs,
      box_set,
      al_cons(vdef, acc)
    );
  }
}

/// Render an algebraic `(data ...)` / `(deftype ...)` type as variant structs + `using Name = std::variant<...>;` (or `std::monostate` when empty).
[[nodiscard]] AlVal xar_cpp_render_data_env(auto form, auto env, auto stbl, auto fwd_types, auto box_set) {
  const auto [_tsym, tname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto kw = xar_env_kw(env);
  const auto cm = xar_env_curmod(env);
  const auto tlow = al_string_downcase(tname_raw);
  const auto tname = xar_cpp_decl_pascal(tname_raw, cm, stbl, kw);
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
            return al_equal(xar_cpp_decl_pascal(vraw, cm, stbl, kw), tname);
          }();
        }
      );
    }
  );
  const auto decl_names = xar_cpp_data_decl_names(vs, tname, cm, stbl, kw, single_same, nullptr);
  const auto was_fwd = ((!al_is_null(fwd_types)) && al_has(fwd_types, tlow));
  const auto [tvars, tpset] = xar_cpp_disambig_tparams(tparams, kw, env, stbl, decl_names);
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
  const auto tdecl_def = xar_cpp_fmt_tparams_decl_opts(tvars, true, nullptr);
  const auto is_rec = al_and(
    (!al_truthy(single_same)),
    [&]() -> AlVal {
      return al_and((!al_is_null(vs)), [&]() -> AlVal { return xar_cpp_data_is_self_rec_p(vs, tlow); });
    }
  );
  const auto vtypes = xar_cpp_data_variant_types(vs, tname, tvars, cm, stbl, kw, single_same, nullptr);
  const auto bset = al_put(al_if(al_is_null(box_set), [&]() { return AlMap{}; }, [&]() { return box_set; }), tlow, true);
  const auto alias_def = [&]() -> AlVal {
    if (al_truthy(single_same)) {
      return "";
    } else if (al_is_null(vtypes)) {
      return al_cat(tdecl_def, "using ", tname, " = std::monostate;\n\n");
    } else {
      return al_cat(tdecl_def, "using ", tname, " = std::variant<", al_string_join(vtypes, ", "), ">;\n\n");
    }
  }();
  if (al_truthy(was_fwd)) {
    return xar_cpp_render_data_variants(
      vs,
      env,
      tname,
      tvars,
      tpset,
      stbl_tp,
      kw,
      single_same,
      nullptr,
      bset,
      nullptr
    );
  } else if (al_truthy(is_rec)) {
    return al_cat(xar_cpp_render_data_fwd_decls(vs, tname, tvars, cm, stbl, kw, single_same, nullptr), alias_def, xar_cpp_render_data_variants(
      vs,
      env,
      tname,
      tvars,
      tpset,
      stbl_tp,
      kw,
      single_same,
      nullptr,
      bset,
      nullptr
    ));
  } else {
    return al_cat(xar_cpp_render_data_variants(
      vs,
      env,
      tname,
      tvars,
      tpset,
      stbl_tp,
      kw,
      single_same,
      true,
      bset,
      nullptr
    ), alias_def);
  }
}

/// Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a C++20 `using` alias.
[[nodiscard]] AlVal xar_cpp_render_type_alias_env(auto form, auto env, auto stbl) {
  const auto [_tsym, tname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto kw = xar_env_kw(env);
  const auto cname = xar_cpp_decl_pascal(tname_raw, xar_env_curmod(env), stbl, kw);
  const auto [tvars, tpset] = xar_cpp_disambig_tparams(tparams, kw, env, stbl, al_list(cname));
  const auto tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, true, nullptr);
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
  const auto rhs = xar_cpp_render_type_tp(al_head(al_tail(al_tail(form))), kw, env, stbl_tp, tpset);
  return al_cat(tdecl, "using ", cname, " = ", rhs, ";\n\n");
}

/// Render `(import ...)` forms as clean C++20 `// using ...` / `// namespace ...` comments.
[[nodiscard]] AlVal xar_cpp_render_import(auto args, auto kw) {
  if (al_is_null(args) || (!al_is_sym(al_head(args)))) {
    return "";
  } else {
    const auto mraw = al_str(al_head(args));
    const auto ns = xar_cpp_fmt_mod_path(mraw, kw);
    const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(args), nullptr, nullptr, nullptr, nullptr);
    if (al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))) {
      return al_cat("// using ", xar_cpp_sanitize_comment(
        al_cat(ns, "::{", al_string_join(xar_export_names(onlys, nullptr), ", "), "}"),
        nullptr
      ), "\n");
    } else if (al_truthy(has_al)) {
      return al_cat("// namespace ", xar_cpp_sanitize_comment(
        al_cat(xar_cpp_sanitize_ident(al_str(alias), kw), " = ", ns),
        nullptr
      ), "  (import ", xar_cpp_sanitize_comment(mraw, nullptr), ")\n");
    } else {
      return al_cat("// using namespace ", xar_cpp_sanitize_comment(ns, nullptr), "  (import ", xar_cpp_sanitize_comment(mraw, nullptr), ")\n");
    }
  }
}

/// Compute last-definition indices for value/type deduplication plus the set of raw value names defined in this scope.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_cpp_scope_last_defs(auto forms, auto idx, auto env, auto stbl, auto last_val, auto last_ty, auto all_tys, auto raw_vals) {
  if (al_is_null(forms)) {
    return std::make_tuple(last_val, last_ty, all_tys, raw_vals);
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_cpp_scope_last_defs(
        rem,
        al_fx_add(idx, int64_t{1}),
        env,
        stbl,
        last_val,
        last_ty,
        all_tys,
        raw_vals
      );
    } else {
      const auto hn = al_str(al_head(f));
      const auto flen = xar_proper_list_len(f);
      if (al_truthy(xar_cpp_is_fn_or_macro_p(f))) {
        const auto [fraw, _kt] = xar_cpp_fn_form_info(f);
        const auto cn = xar_cpp_fn_name_for(fraw, cm, kw);
        return xar_cpp_scope_last_defs(
          rem,
          al_fx_add(idx, int64_t{1}),
          env,
          stbl,
          al_put(last_val, cn, idx),
          last_ty,
          all_tys,
          al_put(raw_vals, fraw, true)
        );
      } else if (al_equal(hn, "defvar") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto raw = al_str(al_head(al_tail(f)));
        const auto vn = xar_cpp_sanitize_ident(raw, kw);
        return xar_cpp_scope_last_defs(
          rem,
          al_fx_add(idx, int64_t{1}),
          env,
          stbl,
          al_put(last_val, vn, idx),
          last_ty,
          all_tys,
          al_put(raw_vals, raw, true)
        );
      } else if ((al_truthy(xar_str_eq2(hn, "struct", "defstruct")) ||
          al_truthy(xar_str_eq2(hn, "data", "deftype")) ||
          al_equal(hn, "type") ||
          al_equal(hn, "newtype")) &&
        (flen >= int64_t{2}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_ts, traw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto cn = xar_cpp_decl_pascal(traw, cm, stbl, kw);
        const auto tlow = al_string_downcase(traw);
        return xar_cpp_scope_last_defs(
          rem,
          al_fx_add(idx, int64_t{1}),
          env,
          stbl,
          last_val,
          al_put(last_ty, cn, idx),
          al_if(al_equal(hn, "type"), [&]() { return all_tys; }, [&]() { return al_put(all_tys, tlow, true); }),
          raw_vals
        );
      } else {
        return xar_cpp_scope_last_defs(
          rem,
          al_fx_add(idx, int64_t{1}),
          env,
          stbl,
          last_val,
          last_ty,
          all_tys,
          raw_vals
        );
      }
    }
  }
}

/// Collect raw names of functions, macros, and `defvar`s directly defined inside a module body.
[[nodiscard]] AlVal xar_cpp_mod_local_vals(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_truthy(xar_cpp_is_fn_or_macro_p(f))) {
      const auto [fraw, _kt] = xar_cpp_fn_form_info(f);
      return xar_cpp_mod_local_vals(rem, al_put(acc, fraw, true));
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_eq(al_head(f), al_sym("defvar")) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xar_cpp_mod_local_vals(rem, al_put(acc, al_str(al_head(al_tail(f))), true));
    } else {
      return xar_cpp_mod_local_vals(rem, acc);
    }
  }
}

/// Check whether an expression references any symbol in `outer-vals` that is not shadowed by `local-vals`.
[[nodiscard]] AlVal xar_cpp_expr_refs_outer_p(auto expr, auto outer_vals, auto local_vals) {
  if (al_is_sym(expr)) {
    const auto s = al_str(expr);
    return (al_has(outer_vals, s) && (!(al_has(local_vals, s))));
  } else if (!al_is_pair(expr)) {
    return nullptr;
  } else if (al_is_sym(al_head(expr)) &&
    (al_eq(al_head(expr), al_sym("quote")) || al_eq(al_head(expr), al_sym("quasiquote")))) {
    return nullptr;
  } else {
    return al_or(
      xar_cpp_expr_refs_outer_p(al_head(expr), outer_vals, local_vals),
      [&]() -> AlVal {
        return xar_cpp_expr_refs_outer_p(al_tail(expr), outer_vals, local_vals);
      }
    );
  }
}

/// Check whether an inline `(module ...)` body references any enclosing-scope `def`/`defmacro`/`defvar`.
[[nodiscard]] AlVal xar_cpp_mod_refs_outer_p(auto mod_body, auto raw_vals) {
  if (al_len(al_map_keys(raw_vals)) == int64_t{0}) {
    return nullptr;
  } else {
    const auto lvals = xar_cpp_mod_local_vals(mod_body, AlMap{});
    return xar_cpp_expr_refs_outer_p(mod_body, raw_vals, lvals);
  }
}

/// Test whether a top-level/module form is a type declaration (`struct`/`defstruct`/`data`/`deftype`/`type`).
[[nodiscard]] AlVal xar_cpp_type_decl_form_p(auto f) {
  return al_and(
    al_is_pair(f),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(f)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto hn = al_str(al_head(f));
            const auto flen = xar_proper_list_len(f);
            return al_or(
              al_and(
                al_or(
                  xar_str_eq2(hn, "struct", "defstruct"),
                  [&]() -> AlVal {
                    return xar_str_eq2(hn, "data", "deftype");
                  }
                ),
                [&]() -> AlVal {
                  return ((flen >= int64_t{2}) &&
                    (al_is_sym(al_head(al_tail(f))) ||
                      (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f)))))));
                }
              ),
              [&]() -> AlVal {
                return ((al_equal(hn, "type") || al_equal(hn, "newtype")) &&
                  (flen >= int64_t{3}) &&
                  (al_is_sym(al_head(al_tail(f))) ||
                    (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f)))))));
              }
            );
          }();
        }
      );
    }
  );
}

/// Collect type references from an impl's member parameter and return annotations for C++20 forward decls.
[[nodiscard]] AlVal xar_cpp_impl_ty_refs_loop(auto ds, auto all_tys, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    const auto [params, has_ret, ret] = xar_def_sig_parts(al_head(ds));
    const auto a1 = xar_cpp_collect_fields_ty_refs(params, all_tys, acc);
    const auto a2 = al_if(al_truthy(has_ret), [&]() { return xar_cpp_collect_ty_refs(ret, all_tys, a1); }, [&]() { return a1; });
    return xar_cpp_impl_ty_refs_loop(al_tail(ds), all_tys, a2);
  }
}

/// Identify sibling `struct`/`data` types referenced before their definition (including top-level types
/// used in caller-side impl prototypes hoisted into an earlier module namespace) so they get forward decls.
[[nodiscard]] AlVal xar_cpp_find_fwd_types(auto forms, auto idx, auto last_ty, auto all_tys, auto defined, auto env, auto stbl, auto need_fwd) {
  if (al_is_null(forms)) {
    return need_fwd;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_equal(al_str(al_head(f)), "import")) {
      return xar_cpp_find_fwd_types(
        rem,
        al_fx_add(idx, int64_t{1}),
        last_ty,
        all_tys,
        defined,
        xar_cpp_env_apply_import(env, f, stbl),
        stbl,
        need_fwd
      );
    } else if (al_truthy(xar_impl_form_p(f))) {
      const auto [traw, ty] = xar_impl_hdr(f);
      const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
      const auto tmod = xar_trait_key_mod(tkey, stbl);
      const auto hoisted = ((al_is_null(cm) && (!al_is_null(tmod))) ||
        (al_equal(cm, tmod) && (!(al_is_null(xar_trait_form_of(tkey, stbl))))));
      const auto nf2 = [&]() -> AlVal {
        if (al_truthy(hoisted)) {
          const auto refs = xar_cpp_impl_ty_refs_loop(
            xar_impl_members(f),
            all_tys,
            xar_cpp_collect_ty_refs(ty, all_tys, AlMap{})
          );
          return xar_cpp_mark_undef_refs(al_map_keys(refs), AlMap{}, "", need_fwd);
        } else {
          return need_fwd;
        }
      }();
      return xar_cpp_find_fwd_types(
        rem,
        al_fx_add(idx, int64_t{1}),
        last_ty,
        all_tys,
        defined,
        env,
        stbl,
        nf2
      );
    } else if (!al_truthy(xar_cpp_type_decl_form_p(f))) {
      return xar_cpp_find_fwd_types(
        rem,
        al_fx_add(idx, int64_t{1}),
        last_ty,
        all_tys,
        defined,
        env,
        stbl,
        need_fwd
      );
    } else {
      const auto hn = al_str(al_head(f));
      const auto [_ts, traw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
      const auto cn = xar_cpp_decl_pascal(traw, cm, stbl, kw);
      const auto tlow = al_string_downcase(traw);
      if (!(al_equal(al_get(last_ty, cn), idx))) {
        return xar_cpp_find_fwd_types(
          rem,
          al_fx_add(idx, int64_t{1}),
          last_ty,
          all_tys,
          defined,
          env,
          stbl,
          need_fwd
        );
      } else {
        const auto refs = [&]() -> AlVal {
          if (al_truthy(xar_str_eq2(hn, "struct", "defstruct"))) {
            const auto fields = xar_struct_fields_ctx(f, stbl, AlMap{}, xar_env_to_mod_ctx(env));
            return xar_cpp_collect_fields_ty_refs(fields, all_tys, AlMap{});
          } else if (al_truthy(xar_str_eq2(hn, "data", "deftype"))) {
            return xar_cpp_collect_variants_ty_refs(al_tail(al_tail(f)), all_tys, AlMap{});
          } else if (al_equal(hn, "type") || al_equal(hn, "newtype")) {
            return xar_cpp_collect_ty_refs(al_head(al_tail(al_tail(f))), all_tys, AlMap{});
          } else {
            return AlMap{};
          }
        }();
        const auto nf2 = xar_cpp_mark_undef_refs(al_map_keys(refs), defined, tlow, need_fwd);
        return xar_cpp_find_fwd_types(
          rem,
          al_fx_add(idx, int64_t{1}),
          last_ty,
          all_tys,
          al_put(defined, tlow, true),
          env,
          stbl,
          nf2
        );
      }
    }
  }
}

/// Add any referenced type in `ks` that is neither already defined nor equal to `self-low` into `need-fwd`.
[[nodiscard]] AlVal xar_cpp_mark_undef_refs(auto ks, auto defined, auto self_low, auto need_fwd) {
  if (al_is_null(ks)) {
    return need_fwd;
  } else {
    const auto k = al_head(ks);
    return xar_cpp_mark_undef_refs(
      al_tail(ks),
      defined,
      self_low,
      al_if((al_equal(k, self_low) || al_has(defined, k)), [&]() { return need_fwd; }, [&]() { return al_put(need_fwd, k, true); })
    );
  }
}

/// Emit forward declarations (`struct B;` or variant structs + `using B = std::variant<...>;`) for sibling types referenced before definition.
[[nodiscard]] AlVal xar_cpp_emit_fwd_types_loop(auto forms, auto idx, auto last_ty, auto need_fwd, auto env, auto stbl, auto acc) {
  if (al_is_null(forms)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_cat(al_bytes_concat(al_reverse(acc)), "\n");
    }
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    if (!al_truthy(xar_cpp_type_decl_form_p(f))) {
      return xar_cpp_emit_fwd_types_loop(
        rem,
        al_fx_add(idx, int64_t{1}),
        last_ty,
        need_fwd,
        env,
        stbl,
        acc
      );
    } else {
      const auto hn = al_str(al_head(f));
      const auto [_ts, traw, tparams] = xar_split_type_hdr(al_head(al_tail(f)));
      const auto cn = xar_cpp_decl_pascal(traw, cm, stbl, kw);
      const auto tlow = al_string_downcase(traw);
      if ((!(al_equal(al_get(last_ty, cn), idx))) || (!(al_has(need_fwd, tlow)))) {
        return xar_cpp_emit_fwd_types_loop(
          rem,
          al_fx_add(idx, int64_t{1}),
          last_ty,
          need_fwd,
          env,
          stbl,
          acc
        );
      } else if (al_truthy(xar_str_eq2(hn, "struct", "defstruct"))) {
        const auto [tvars, _tpset] = xar_cpp_disambig_tparams(tparams, kw, env, stbl, al_list(cn));
        const auto tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, true, nullptr);
        return xar_cpp_emit_fwd_types_loop(
          rem,
          al_fx_add(idx, int64_t{1}),
          last_ty,
          need_fwd,
          env,
          stbl,
          al_cons(al_cat(tdecl, "struct ", cn, ";\n"), acc)
        );
      } else if (al_truthy(xar_str_eq2(hn, "data", "deftype"))) {
        const auto vs = al_tail(al_tail(f));
        const auto single_same = al_and(
          al_is_pair(vs),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_tail(vs)),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto v0 = al_head(vs);
                  const auto vraw = al_if(al_is_pair(v0), [&]() { return al_str(al_head(v0)); }, [&]() { return al_str(v0); });
                  return al_equal(xar_cpp_decl_pascal(vraw, cm, stbl, kw), cn);
                }();
              }
            );
          }
        );
        const auto decl_names = xar_cpp_data_decl_names(vs, cn, cm, stbl, kw, single_same, nullptr);
        const auto [tvars, _tpset] = xar_cpp_disambig_tparams(tparams, kw, env, stbl, decl_names);
        const auto tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, true, nullptr);
        const auto vtypes = xar_cpp_data_variant_types(vs, cn, tvars, cm, stbl, kw, single_same, nullptr);
        const auto vfwds = xar_cpp_render_data_fwd_decls(vs, cn, tvars, cm, stbl, kw, single_same, nullptr);
        const auto alias = [&]() -> AlVal {
          if (al_truthy(single_same)) {
            return "";
          } else if (al_is_null(vtypes)) {
            return al_cat(tdecl, "using ", cn, " = std::monostate;\n");
          } else {
            return al_cat(tdecl, "using ", cn, " = std::variant<", al_string_join(vtypes, ", "), ">;\n");
          }
        }();
        return xar_cpp_emit_fwd_types_loop(
          rem,
          al_fx_add(idx, int64_t{1}),
          last_ty,
          need_fwd,
          env,
          stbl,
          al_cons(al_cat(vfwds, alias), acc)
        );
      } else {
        return xar_cpp_emit_fwd_types_loop(
          rem,
          al_fx_add(idx, int64_t{1}),
          last_ty,
          need_fwd,
          env,
          stbl,
          acc
        );
      }
    }
  }
}

/// Partition `forms` into Pass 1 (exports, imports, types, and modules in source order) and Pass 2 (`def`/`defmacro`/`defvar`/split module values/exprs).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_cpp_partition_scope(auto forms, auto idx, auto raw_vals, auto p1, auto p2, auto split_mods) {
  if (al_is_null(forms)) {
    return std::make_tuple(al_reverse(p1), al_reverse(p2), split_mods);
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    const auto is_pair = (al_is_pair(f) && al_is_sym(al_head(f)));
    const auto hn = al_if(al_truthy(is_pair), [&]() { return al_str(al_head(f)); }, [&]() { return ""; });
    const auto flen = al_if(al_truthy(is_pair), [&]() { return xar_proper_list_len(f); }, [&]() { return int64_t{0}; });
    const auto is_mod = al_and(
      is_pair,
      [&]() -> AlVal {
        return (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f))));
      }
    );
    if (al_truthy(is_mod)) {
      if (al_truthy(xar_cpp_mod_refs_outer_p(al_tail(al_tail(f)), raw_vals))) {
        return xar_cpp_partition_scope(
          rem,
          al_fx_add(idx, int64_t{1}),
          raw_vals,
          al_cons(al_cons(idx, f), p1),
          al_cons(al_cons(idx, f), p2),
          al_put(split_mods, idx, true)
        );
      } else {
        return xar_cpp_partition_scope(
          rem,
          al_fx_add(idx, int64_t{1}),
          raw_vals,
          al_cons(al_cons(idx, f), p1),
          p2,
          split_mods
        );
      }
    } else if (al_truthy(xar_cpp_type_decl_form_p(f)) ||
      al_truthy(xar_trait_form_p(f)) ||
      (al_truthy(is_pair) &&
        (al_equal(hn, "import") ||
          al_equal(hn, "export") ||
          al_equal(hn, "extern-c") ||
          al_equal(hn, "export-c")))) {
      return xar_cpp_partition_scope(
        rem,
        al_fx_add(idx, int64_t{1}),
        raw_vals,
        al_cons(al_cons(idx, f), p1),
        p2,
        split_mods
      );
    } else {
      return xar_cpp_partition_scope(
        rem,
        al_fx_add(idx, int64_t{1}),
        raw_vals,
        p1,
        al_cons(al_cons(idx, f), p2),
        split_mods
      );
    }
  }
}

/// Build the set of `all-tys` minus `defined` (i.e. types in this scope not yet defined at the current Pass-1 point).
[[nodiscard]] AlVal xar_cpp_diff_sets(auto ks, auto defined, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xar_cpp_diff_sets(
      al_tail(ks),
      defined,
      al_if(al_has(defined, k), [&]() { return acc; }, [&]() { return al_put(acc, k, true); })
    );
  }
}

/// Render the Pass 1 (type/import/export) half of a split `(module ...)` and return saved state for its Pass 2 half.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_cpp_render_module_p1(auto form, auto env, auto stbl, auto annotate, auto docmap, auto doc_pfx) {
  const auto mname = al_str(al_head(al_tail(form)));
  const auto mlow = al_string_downcase(mname);
  const auto kw = xar_env_kw(env);
  const auto ns = xar_cpp_fmt_mod_path(mname, kw);
  const auto body = al_tail(al_tail(form));
  const auto menv0 = xar_env_with_mod(
    xar_env_with_used(xar_cpp_env_empty(stbl), xar_env_used(env)),
    mlow,
    AlMap{},
    AlMap{}
  );
  const auto menv = xar_cpp_env_seed_top_defs(body, menv0);
  const auto [last_val, last_ty, all_tys, raw_vals] = xar_cpp_scope_last_defs(
    body,
    int64_t{0},
    menv,
    stbl,
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{}
  );
  const auto [mp1, mp2, msplit] = xar_cpp_partition_scope(body, int64_t{0}, raw_vals, nullptr, nullptr, AlMap{});
  const auto need_fwd = xar_cpp_find_fwd_types(body, int64_t{0}, last_ty, all_tys, AlMap{}, menv, stbl, AlMap{});
  const auto type_fwds = xar_cpp_emit_fwd_types_loop(body, int64_t{0}, last_ty, need_fwd, menv, stbl, nullptr);
  const auto [menv1, mp1_str, msplit_st] = xar_cpp_render_pass1(
    mp1,
    last_ty,
    all_tys,
    need_fwd,
    AlMap{},
    msplit,
    AlMap{},
    stbl,
    annotate,
    menv,
    docmap,
    doc_pfx,
    nullptr
  );
  const auto p1_inner = al_cat(type_fwds, mp1_str);
  const auto p1_code = al_if((al_len(p1_inner) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat("namespace ", ns, " {\n\n", p1_inner, "}  // namespace ", ns, "\n\n"); });
  const auto state = std::vector<AlVal>{
    ns,
    body,
    menv1,
    last_val,
    mp2,
    msplit,
    msplit_st,
    doc_pfx,
    (al_len(p1_code) > int64_t{0}),
  };
  return std::make_tuple(p1_code, state);
}

/// Render Pass 1 forms (exports, imports, types, and modules in source order) before function forward decls.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_cpp_render_pass1(auto items, auto last_ty, auto all_tys, auto fwd_types, auto defined, auto split_mods, auto split_states, auto stbl, auto annotate, auto env, auto docmap, auto doc_pfx, auto acc) {
  if (al_is_null(items)) {
    return std::make_tuple(env, al_bytes_concat(al_reverse(acc)), split_states);
  } else {
    const auto item = al_head(items);
    const auto idx = al_head(item);
    const auto f = al_tail(item);
    const auto rem = al_tail(items);
    const auto hn = al_if((al_is_pair(f) && al_is_sym(al_head(f))), [&]() { return al_str(al_head(f)); }, [&]() { return ""; });
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    if (al_equal(hn, "import")) {
      const auto env2 = xar_cpp_env_apply_import(env, f, stbl);
      const auto code = xar_cpp_render_import(al_tail(f), kw);
      const auto next_is_imp = (al_is_pair(rem) &&
        al_is_pair(al_tail(al_head(rem))) &&
        al_is_sym(al_head(al_tail(al_head(rem)))) &&
        al_equal(al_str(al_head(al_tail(al_head(rem)))), "import"));
      const auto code2 = al_if(((!al_truthy(next_is_imp)) && (al_len(code) > int64_t{0})), [&]() { return al_cat(code, "\n"); }, [&]() { return code; });
      const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
      return xar_cpp_render_pass1(
        rem,
        last_ty,
        all_tys,
        fwd_types,
        defined,
        split_mods,
        split_states,
        stbl,
        annotate,
        env2,
        docmap,
        doc_pfx,
        al_cons(code2, al_cons(ann, acc))
      );
    } else if (al_equal(hn, "export")) {
      const auto code = al_cat("// export: ", xar_cpp_sanitize_comment(
        al_string_join(xar_export_names(al_tail(f), nullptr), ", "),
        nullptr
      ), "\n\n");
      const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
      return xar_cpp_render_pass1(
        rem,
        last_ty,
        all_tys,
        fwd_types,
        defined,
        split_mods,
        split_states,
        stbl,
        annotate,
        env,
        docmap,
        doc_pfx,
        al_cons(code, al_cons(ann, acc))
      );
    } else if (al_equal(hn, "extern-c")) {
      const auto code = xar_render_extern_c(f, env, "cpp");
      const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
      return xar_cpp_render_pass1(
        rem,
        last_ty,
        all_tys,
        fwd_types,
        defined,
        split_mods,
        split_states,
        stbl,
        annotate,
        env,
        docmap,
        doc_pfx,
        al_cons(code, al_cons(ann, acc))
      );
    } else if (al_equal(hn, "export-c")) {
      const auto code = xar_render_export_c(f, env, "cpp");
      const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
      return xar_cpp_render_pass1(
        rem,
        last_ty,
        all_tys,
        fwd_types,
        defined,
        split_mods,
        split_states,
        stbl,
        annotate,
        env,
        docmap,
        doc_pfx,
        al_cons(code, al_cons(ann, acc))
      );
    } else if (al_truthy(xar_trait_form_p(f))) {
      const auto code = xar_cpp_render_trait_env(f, env, stbl);
      const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
      const auto doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
      return xar_cpp_render_pass1(
        rem,
        last_ty,
        all_tys,
        fwd_types,
        defined,
        split_mods,
        split_states,
        stbl,
        annotate,
        env,
        docmap,
        doc_pfx,
        al_cons(code, al_cons(doc, al_cons(ann, acc)))
      );
    } else if (al_equal(hn, "module")) {
      const auto cpfx = al_if(al_equal(doc_pfx, "t:"), [&]() { return al_cat("m:", al_str(idx), ":"); }, [&]() { return ""; });
      if (al_has(split_mods, idx)) {
        const auto [p1_code, mstate] = xar_cpp_render_module_p1(f, env, stbl, annotate, docmap, cpfx);
        const auto ann = al_if((al_truthy(annotate) && (al_len(p1_code) > int64_t{0})), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
        const auto doc = al_if((al_len(p1_code) > int64_t{0}), [&]() { return xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx); }, [&]() { return ""; });
        const auto acc2 = al_if((al_len(p1_code) > int64_t{0}), [&]() { return al_cons(p1_code, al_cons(doc, al_cons(ann, acc))); }, [&]() { return acc; });
        return xar_cpp_render_pass1(
          rem,
          last_ty,
          all_tys,
          fwd_types,
          defined,
          split_mods,
          al_put(split_states, idx, mstate),
          stbl,
          annotate,
          env,
          docmap,
          doc_pfx,
          acc2
        );
      } else {
        const auto code = xar_cpp_render_module_env(f, env, stbl, annotate, docmap, cpfx);
        const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
        const auto doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
        return xar_cpp_render_pass1(
          rem,
          last_ty,
          all_tys,
          fwd_types,
          defined,
          split_mods,
          split_states,
          stbl,
          annotate,
          env,
          docmap,
          doc_pfx,
          al_cons(code, al_cons(doc, al_cons(ann, acc)))
        );
      }
    } else {
      const auto [_ts, traw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
      const auto cn = xar_cpp_decl_pascal(traw, cm, stbl, kw);
      const auto tlow = al_string_downcase(traw);
      if (!(al_equal(al_get(last_ty, cn), idx))) {
        return xar_cpp_render_pass1(
          rem,
          last_ty,
          all_tys,
          fwd_types,
          defined,
          split_mods,
          split_states,
          stbl,
          annotate,
          env,
          docmap,
          doc_pfx,
          acc
        );
      } else {
        const auto undef_set = xar_cpp_diff_sets(al_map_keys(all_tys), defined, AlMap{});
        const auto code = [&]() -> AlVal {
          if (al_truthy(xar_str_eq2(hn, "struct", "defstruct"))) {
            return xar_cpp_render_defstruct_env(f, env, stbl, fwd_types, undef_set);
          } else if (al_truthy(xar_str_eq2(hn, "data", "deftype"))) {
            return xar_cpp_render_data_env(f, env, stbl, fwd_types, undef_set);
          } else if (al_equal(hn, "newtype")) {
            return xar_t21a_render_cpp_decl(f, env, stbl);
          } else {
            return xar_cpp_render_type_alias_env(f, env, stbl);
          }
        }();
        const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
        const auto doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
        return xar_cpp_render_pass1(
          rem,
          last_ty,
          all_tys,
          fwd_types,
          al_put(defined, tlow, true),
          split_mods,
          split_states,
          stbl,
          annotate,
          env,
          docmap,
          doc_pfx,
          al_cons(code, al_cons(doc, al_cons(ann, acc)))
        );
      }
    }
  }
}

/// Add both bare symbol and trailing `/member` suffix into `acc` so cross-module references match split-module forward decls.
[[nodiscard]] AlVal xar_cpp_add_member_refs(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto s = al_head(ks);
    const auto sl = xar_last_slash_loop(s, int64_t{0}, al_len(s), int64_t{-1});
    const auto a1 = al_put(acc, s, true);
    const auto a2 = al_if(((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < al_len(s))), [&]() { return al_put(a1, al_sub(s, al_fx_add(sl, int64_t{1}), al_len(s)), true); }, [&]() { return a1; });
    return xar_cpp_add_member_refs(al_tail(ks), a2);
  }
}

/// Collect prototypes for functions inside a split module referenced by any earlier form in the enclosing scope.
[[nodiscard]] AlVal xar_cpp_collect_mod_needed_protos(auto body, auto idx, auto last_val, auto want_refs, auto menv, auto stbl, auto acc) {
  if (al_is_null(body)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto f = al_head(body);
    const auto kw = xar_env_kw(menv);
    const auto cm = xar_env_curmod(menv);
    const auto [fraw, ktag] = xar_cpp_fn_form_info(f);
    const auto is_surv = ((!al_is_null(fraw)) && al_equal(al_get(last_val, xar_cpp_fn_name_for(fraw, cm, kw)), idx));
    const auto proto = al_if((al_truthy(is_surv) && al_has(want_refs, fraw)), [&]() { return xar_cpp_render_defun_proto(f, ktag, menv, stbl); }, [&]() { return ""; });
    const auto acc2 = al_if((al_len(proto) > int64_t{0}), [&]() { return al_cons(proto, acc); }, [&]() { return acc; });
    return xar_cpp_collect_mod_needed_protos(
      al_tail(body),
      al_fx_add(idx, int64_t{1}),
      last_val,
      want_refs,
      menv,
      stbl,
      acc2
    );
  }
}

/// Emit `namespace M { protos... }` forward decls for split modules whose functions are referenced by earlier enclosing forms.
[[nodiscard]] AlVal xar_cpp_emit_split_mod_fwds(auto forms, auto idx, auto split_mods, auto split_states, auto seen_refs, auto stbl, auto acc) {
  if (al_is_null(forms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_has(split_mods, idx)) {
      const auto st = al_get(split_states, idx);
      const auto ns = al_at_c<0>(st);
      const auto body = al_at_c<1>(st);
      const auto menv1 = al_at_c<2>(st);
      const auto mlast_val = al_at_c<3>(st);
      const auto want = xar_cpp_add_member_refs(al_map_keys(seen_refs), AlMap{});
      const auto protos = xar_cpp_collect_mod_needed_protos(
        body,
        int64_t{0},
        mlast_val,
        want,
        menv1,
        stbl,
        nullptr
      );
      const auto blk = al_if((al_len(protos) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat("namespace ", ns, " {\n", protos, "}  // namespace ", ns, "\n\n"); });
      const auto seen2 = xar_cpp_collect_form_refs(f, seen_refs);
      return xar_cpp_emit_split_mod_fwds(
        rem,
        al_fx_add(idx, int64_t{1}),
        split_mods,
        split_states,
        seen2,
        stbl,
        al_if((al_len(blk) > int64_t{0}), [&]() { return al_cons(blk, acc); }, [&]() { return acc; })
      );
    } else {
      const auto skip = (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        (al_eq(al_head(f), al_sym("export")) || al_eq(al_head(f), al_sym("import"))));
      const auto seen2 = al_if(al_truthy(skip), [&]() { return seen_refs; }, [&]() { return xar_cpp_collect_form_refs(f, seen_refs); });
      return xar_cpp_emit_split_mod_fwds(
        rem,
        al_fx_add(idx, int64_t{1}),
        split_mods,
        split_states,
        seen2,
        stbl,
        acc
      );
    }
  }
}

/// Render the Pass 2 (value definitions, internal forward decls, and init blocks) half of a split `(module ...)`.
[[nodiscard]] AlVal xar_cpp_render_module_p2(auto mstate, auto stbl, auto annotate, auto docmap) {
  const auto ns = al_at_c<0>(mstate);
  const auto body = al_at_c<1>(mstate);
  const auto menv1 = al_at_c<2>(mstate);
  const auto mlast_val = al_at_c<3>(mstate);
  const auto mp2 = al_at_c<4>(mstate);
  const auto msplit = al_at_c<5>(mstate);
  const auto msplit_st = al_at_c<6>(mstate);
  const auto cpfx = al_at_c<7>(mstate);
  const auto [mfn_fwds, mfwd_set] = xar_cpp_collect_fwd_decls_loop(
    body,
    int64_t{0},
    mlast_val,
    nullptr,
    AlMap{},
    menv1,
    stbl,
    nullptr,
    AlMap{}
  );
  const auto msplit_fwds = al_if((al_len(al_map_keys(msplit)) == int64_t{0}), [&]() { return ""; }, [&]() { return xar_cpp_emit_split_mod_fwds(body, int64_t{0}, msplit, msplit_st, AlMap{}, stbl, nullptr); });
  const auto mp2_str = xar_cpp_render_pass2(
    mp2,
    mlast_val,
    msplit_st,
    al_put(stbl, "__cpp_fwd_fns", mfwd_set),
    annotate,
    menv1,
    docmap,
    cpfx,
    nullptr
  );
  const auto inner = al_cat(mfn_fwds, msplit_fwds, mp2_str);
  if (al_len(inner) == int64_t{0}) {
    return "";
  } else {
    return al_cat("namespace ", ns, " {\n\n", inner, "}  // namespace ", ns, "\n\n");
  }
}

/// Render Pass 2 forms (`def`/`defmacro`/`defvar`/split module values/top-level exprs) skipping shadowed redefinitions.
[[nodiscard]] AlVal xar_cpp_render_pass2(auto items, auto last_val, auto split_states, auto stbl, auto annotate, auto env, auto docmap, auto doc_pfx, auto acc) {
  if (al_is_null(items)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto item = al_head(items);
    const auto idx = al_head(item);
    const auto f = al_tail(item);
    const auto rem = al_tail(items);
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    if (al_truthy(xar_impl_form_p(f))) {
      const auto code = xar_cpp_render_impl_env(f, env, stbl);
      const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
      const auto doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
      return xar_cpp_render_pass2(
        rem,
        last_val,
        split_states,
        stbl,
        annotate,
        env,
        docmap,
        doc_pfx,
        al_cons(code, al_cons(doc, al_cons(ann, acc)))
      );
    } else if (al_truthy(xar_cpp_is_fn_or_macro_p(f))) {
      const auto [fraw, ktag] = xar_cpp_fn_form_info(f);
      const auto cn = xar_cpp_fn_name_for(fraw, cm, kw);
      if (!(al_equal(al_get(last_val, cn), idx))) {
        return xar_cpp_render_pass2(
          rem,
          last_val,
          split_states,
          stbl,
          annotate,
          env,
          docmap,
          doc_pfx,
          acc
        );
      } else {
        const auto code = xar_cpp_render_defun_env(f, ktag, env, stbl);
        const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
        const auto doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
        return xar_cpp_render_pass2(
          rem,
          last_val,
          split_states,
          stbl,
          annotate,
          env,
          docmap,
          doc_pfx,
          al_cons(code, al_cons(doc, al_cons(ann, acc)))
        );
      }
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_str(al_head(f)), "defvar") &&
      (xar_proper_list_len(f) >= int64_t{2}) &&
      al_is_sym(al_head(al_tail(f)))) {
      const auto vn = xar_cpp_sanitize_ident(al_str(al_head(al_tail(f))), kw);
      if (!(al_equal(al_get(last_val, vn), idx))) {
        return xar_cpp_render_pass2(
          rem,
          last_val,
          split_states,
          stbl,
          annotate,
          env,
          docmap,
          doc_pfx,
          acc
        );
      } else {
        const auto vval = al_if((xar_proper_list_len(f) >= int64_t{3}), [&]() { return xar_cpp_render_expr(al_head(al_tail(al_tail(f))), env, stbl); }, [&]() { return "nullptr"; });
        const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
        const auto doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
        return xar_cpp_render_pass2(
          rem,
          last_val,
          split_states,
          stbl,
          annotate,
          env,
          docmap,
          doc_pfx,
          al_cons(al_cat("inline auto ", vn, " = ", vval, ";\n\n"), al_cons(doc, al_cons(ann, acc)))
        );
      }
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_str(al_head(f)), "module") &&
      (xar_proper_list_len(f) >= int64_t{2}) &&
      al_is_sym(al_head(al_tail(f)))) {
      const auto mstate = al_if(al_is_null(split_states), [&]() { return nullptr; }, [&]() { return al_get(split_states, idx); });
      if (!al_is_null(mstate)) {
        const auto code = xar_cpp_render_module_p2(mstate, stbl, annotate, docmap);
        const auto had_p1 = al_at_c<8>(mstate);
        const auto ann = al_if((al_truthy(annotate) && (!al_truthy(had_p1)) && (al_len(code) > int64_t{0})), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
        const auto doc = al_if(((!al_truthy(had_p1)) && (al_len(code) > int64_t{0})), [&]() { return xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx); }, [&]() { return ""; });
        const auto acc2 = al_if((al_len(code) > int64_t{0}), [&]() { return al_cons(code, al_cons(doc, al_cons(ann, acc))); }, [&]() { return acc; });
        return xar_cpp_render_pass2(
          rem,
          last_val,
          split_states,
          stbl,
          annotate,
          env,
          docmap,
          doc_pfx,
          acc2
        );
      } else {
        const auto cpfx = al_if(al_equal(doc_pfx, "t:"), [&]() { return al_cat("m:", al_str(idx), ":"); }, [&]() { return ""; });
        const auto code = xar_cpp_render_module_env(f, env, stbl, annotate, docmap, cpfx);
        const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
        const auto doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
        return xar_cpp_render_pass2(
          rem,
          last_val,
          split_states,
          stbl,
          annotate,
          env,
          docmap,
          doc_pfx,
          al_cons(code, al_cons(doc, al_cons(ann, acc)))
        );
      }
    } else {
      const auto muts0 = xar_cpp_collect_muts(f, AlMap{});
      const auto muts = al_if((al_len(al_map_keys(muts0)) == int64_t{0}), [&]() { return nullptr; }, [&]() { return muts0; });
      const auto stbl_in = al_put(xar_cpp_stbl_in_fn(stbl), "__cpp_muts", muts);
      const auto code = al_cat("[[maybe_unused]] static const int xar_init_", al_str(idx), " = []() -> int {\n", xar_cpp_render_stmts(al_list(f), "void", int64_t{1}, env, stbl_in, nullptr, nullptr), "  return 0;\n}();\n\n");
      const auto ann = al_if(al_truthy(annotate), [&]() { return xar_cpp_annotate_line(f); }, [&]() { return ""; });
      return xar_cpp_render_pass2(
        rem,
        last_val,
        split_states,
        stbl,
        annotate,
        env,
        docmap,
        doc_pfx,
        al_cons(code, al_cons(ann, acc))
      );
    }
  }
}

/// Render a full C++20 scope (top-level or namespace): type forward decls -> Pass 1 types/imports/modules -> O(N) struct/fn/macro/split-mod forward decls -> Pass 2 defs/inits.
[[nodiscard]] AlVal xar_cpp_render_scope(auto forms, auto env, auto stbl, auto annotate, auto docmap, auto doc_pfx) {
  const auto [last_val, last_ty, all_tys, raw_vals] = xar_cpp_scope_last_defs(
    forms,
    int64_t{0},
    env,
    stbl,
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{}
  );
  const auto [p1, p2, split_mods] = xar_cpp_partition_scope(forms, int64_t{0}, raw_vals, nullptr, nullptr, AlMap{});
  const auto need_fwd = xar_cpp_find_fwd_types(forms, int64_t{0}, last_ty, all_tys, AlMap{}, env, stbl, AlMap{});
  const auto type_fwds = xar_cpp_emit_fwd_types_loop(forms, int64_t{0}, last_ty, need_fwd, env, stbl, nullptr);
  const auto [env1, p1_str, split_states] = xar_cpp_render_pass1(
    p1,
    last_ty,
    all_tys,
    need_fwd,
    AlMap{},
    split_mods,
    AlMap{},
    stbl,
    annotate,
    env,
    docmap,
    doc_pfx,
    nullptr
  );
  const auto t15_specs = xar_t15_cpp_collect_impl_decls(forms, env1, stbl, nullptr);
  const auto [fn_fwds0, fwd_set] = xar_cpp_collect_fwd_decls_loop(
    forms,
    int64_t{0},
    last_val,
    raw_vals,
    AlMap{},
    env1,
    stbl,
    nullptr,
    AlMap{}
  );
  const auto fn_fwds = al_if((al_len(fn_fwds0) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(xar_cpp_collect_struct_fwds_loop(forms, int64_t{0}, last_ty, env1, stbl, nullptr), fn_fwds0); });
  const auto split_fwds = [&]() -> AlVal {
    if (al_len(al_map_keys(split_mods)) == int64_t{0}) {
      return "";
    } else {
      return xar_cpp_emit_split_mod_fwds(
        forms,
        int64_t{0},
        split_mods,
        split_states,
        AlMap{},
        stbl,
        nullptr
      );
    }
  }();
  const auto p2_str = xar_cpp_render_pass2(
    p2,
    last_val,
    split_states,
    al_put(stbl, "__cpp_fwd_fns", fwd_set),
    annotate,
    env1,
    docmap,
    doc_pfx,
    nullptr
  );
  return al_cat(type_fwds, p1_str, t15_specs, fn_fwds, split_fwds, p2_str);
}

/// Render a `(module ...)` block as a C++20 `namespace mod::path { ... }  // namespace mod::path` block.
[[nodiscard]] AlVal xar_cpp_render_module_env(auto form, auto env, auto stbl, auto annotate, auto docmap, auto doc_pfx) {
  const auto mname = al_str(al_head(al_tail(form)));
  const auto mlow = al_string_downcase(mname);
  const auto kw = xar_env_kw(env);
  const auto ns = xar_cpp_fmt_mod_path(mname, kw);
  const auto body = al_tail(al_tail(form));
  const auto menv0 = xar_env_with_mod(
    xar_env_with_used(xar_cpp_env_empty(stbl), xar_env_used(env)),
    mlow,
    AlMap{},
    AlMap{}
  );
  const auto menv = xar_cpp_env_seed_top_defs(body, menv0);
  const auto bstr = xar_cpp_render_scope(body, menv, stbl, annotate, docmap, doc_pfx);
  return al_cat("namespace ", ns, " {\n\n", bstr, "}  // namespace ", ns, "\n\n");
}

