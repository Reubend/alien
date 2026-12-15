// [Alien pure view (cpp) | 60 fns, 0 structs | 0 effectful]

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
template <typename... Args> inline AlVal sexp(Args&&...) { return {}; }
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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

/// Map natural 8x8 index (0..63) to JPEG zigzag index (0..63) for the read-only FDCT table.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_n2z_one(auto nat) {
  const auto r = al_shr(nat, int64_t{3});
  const auto c = (nat & int64_t{7});
  const auto s = al_fx_add(r, c);
  if (s <= int64_t{7}) {
    const auto tri = al_shr(al_fx_mul(s, al_fx_add(s, int64_t{1})), int64_t{1});
    if ((s & int64_t{1}) == int64_t{0}) {
      return al_fx_add(tri, c);
    } else {
      return al_fx_add(tri, r);
    }
  } else {
    const auto s2 = al_fx_sub(int64_t{14}, s);
    const auto tri = al_fx_sub(int64_t{64}, al_shr(al_fx_mul(al_fx_add(s2, int64_t{1}), al_fx_add(s2, int64_t{2})), int64_t{1}));
    if ((s & int64_t{1}) == int64_t{0}) {
      return al_fx_add(tri, al_fx_sub(c, al_fx_sub(s, int64_t{7})));
    } else {
      return al_fx_add(tri, al_fx_sub(r, al_fx_sub(s, int64_t{7})));
    }
  }
}

/// Append 64-byte nat->zz table onto reversed accumulator acc (occupies bytes 1024..1087 of rt_d_w1r5_qrecip).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_n2z_loop(auto i, auto acc) {
  if (i >= int64_t{64}) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_w1r5_n2z_loop(
      al_fx_add(i, int64_t{1}),
      al_cons(xa_air_rt_w1r5_n2z_one(i), acc)
    );
  }
}

/// Build 256-entry LE u32 table of exact 24-bit reciprocals ((1 << 24) + q - 1) / q for q=1..255 (entry 0 = 0),
/// followed by 64-byte nat->zz lookup table at byte offset 1024.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_qrecip_loop(auto q, auto acc) {
  if (q >= int64_t{256}) {
    return xa_air_rt_w1r5_n2z_loop(int64_t{0}, acc);
  } else {
    const auto r = al_if((q == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_div(al_fx_add(int64_t{16777215}, q), q); });
    return xa_air_rt_w1r5_qrecip_loop(al_fx_add(q, int64_t{1}), xa_macho_push_u32(r, acc));
  }
}

/// Returns the 1088-byte read-only FDCT table (1024B 24-bit reciprocals + 64B nat->zz at offset 1024).
[[nodiscard]] AlVal xa_air_rt_w1r5_qrecip_bytes() {
  return xa_air_rt_w1r5_qrecip_loop(int64_t{0}, nullptr);
}

/// Clone an i64-vec (charging sandbox copy fuel when sb == 2) keeping dst GC-rooted across rt_alloc.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_clone_i64v_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_clone_i64v",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("dlen"), al_sym("i64")),
      sexp(al_sym("sb"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("total"),
          al_sym("i64"),
          sexp(
            al_sym("and"),
            sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("dlen"), int64_t{3}), int64_t{23}),
            int64_t{-8}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("shr"), al_sym("total"), int64_t{6})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("total"))),
          sexp(
            al_sym("dsrc"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{5})
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{8})),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dsrc"), int64_t{8})),
          sexp(al_sym("-"), al_sym("total"), int64_t{8})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("obj")),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("total"), int64_t{8}), int64_t{136})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
        )
      )
    )
  );
}

/// Hardware leaf stubs for all 5 R5 codec builtins (return 0 when not overridden by target SIMD leaf).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_hw_stubs() {
  return al_list(
    sexp(
      al_sym("routine"),
      "rt_r5_png_unfilter_hw",
      sexp(
        sexp(al_sym("fbm"), al_sym("i64")),
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("rp"), al_sym("i64")),
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("rb"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r5_media_ext_hw",
      sexp(
        sexp(al_sym("fbm"), al_sym("i64")),
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("rp"), al_sym("i64")),
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("rb"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-media-hw")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r5_inflate_hw",
      sexp(
        sexp(al_sym("fbm"), al_sym("i64")),
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("rp"), al_sym("i64")),
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("rb"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-media-hw")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r5_color_hw",
      sexp(
        sexp(al_sym("fbm"), al_sym("i64")),
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("rp"), al_sym("i64")),
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("rb"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-media-hw")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r5_jdec_hw",
      sexp(
        sexp(al_sym("fbm"), al_sym("i64")),
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("rp"), al_sym("i64")),
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("rb"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-media-hw")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r5_jenc_hw",
      sexp(
        sexp(al_sym("fbm"), al_sym("i64")),
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("rp"), al_sym("i64")),
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("rb"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-media-hw")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r5_vp8l_xform_hw",
      sexp(
        sexp(al_sym("opm"), al_sym("i64")),
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("px"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r5_idct8x8_hw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("stride4"), al_sym("i64")),
        sexp(al_sym("cp"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r5_fdct8x8_hw",
      sexp(
        sexp(al_sym("wsp"), al_sym("i64")),
        sexp(al_sym("coff"), al_sym("i64")),
        sexp(al_sym("sp"), al_sym("i64")),
        sexp(al_sym("stride"), al_sym("i64")),
        sexp(al_sym("qp"), al_sym("i64")),
        sexp(al_sym("rtab"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r5_vp8_lpf_hw",
      sexp(
        sexp(al_sym("mcm"), al_sym("i64")),
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("stride"), al_sym("i64")),
        sexp(al_sym("blh"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    )
  );
}

/// Portable exact scalar PNG row unfilter starting at byte index `start` (filter 0/1/5/6 never touch pp).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_png_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_png_unfilter_sw",
    sexp(
      sexp(al_sym("flt"), al_sym("i64")),
      sexp(al_sym("bpp"), al_sym("i64")),
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("rp"), al_sym("i64")),
      sexp(al_sym("pp"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64")),
      sexp(al_sym("start"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("i"), al_sym("i64"), al_sym("start"))),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("rb")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("x"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), al_sym("i"))
              )
            ),
            sexp(al_sym("r"), al_sym("i64"), al_sym("x"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("flt"), int64_t{1}),
              sexp(al_sym("=="), al_sym("flt"), int64_t{6})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("i"), al_sym("bpp")),
              sexp(
                al_sym("set!"),
                al_sym("r"),
                sexp(
                  al_sym("+"),
                  al_sym("x"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("-"), al_sym("i"), al_sym("bpp"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("flt"), int64_t{2}),
              sexp(
                al_sym("set!"),
                al_sym("r"),
                sexp(
                  al_sym("+"),
                  al_sym("x"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pp")), al_sym("i"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{3}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("lf"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">="), al_sym("i"), al_sym("bpp")),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("dp")),
                            sexp(al_sym("-"), al_sym("i"), al_sym("bpp"))
                          )
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("up"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pp")), al_sym("i"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("r"),
                    sexp(
                      al_sym("+"),
                      al_sym("x"),
                      sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("lf"), al_sym("up")), int64_t{1})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("flt"), int64_t{5}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("i"), al_sym("bpp")),
                    sexp(
                      al_sym("set!"),
                      al_sym("r"),
                      sexp(
                        al_sym("+"),
                        al_sym("x"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("dp")),
                              sexp(al_sym("-"), al_sym("i"), al_sym("bpp"))
                            )
                          ),
                          int64_t{1}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("flt"), int64_t{4}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("lf"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">="), al_sym("i"), al_sym("bpp")),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("dp")),
                                sexp(al_sym("-"), al_sym("i"), al_sym("bpp"))
                              )
                            ),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("up"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pp")), al_sym("i"))
                          )
                        ),
                        sexp(
                          al_sym("ul"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">="), al_sym("i"), al_sym("bpp")),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("pp")),
                                sexp(al_sym("-"), al_sym("i"), al_sym("bpp"))
                              )
                            ),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("p"),
                          al_sym("i64"),
                          sexp(al_sym("-"), sexp(al_sym("+"), al_sym("lf"), al_sym("up")), al_sym("ul"))
                        ),
                        sexp(al_sym("da"), al_sym("i64"), sexp(al_sym("-"), al_sym("p"), al_sym("lf"))),
                        sexp(
                          al_sym("pa"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("da"), int64_t{0}),
                            sexp(al_sym("-"), int64_t{0}, al_sym("da")),
                            al_sym("da")
                          )
                        ),
                        sexp(al_sym("db"), al_sym("i64"), sexp(al_sym("-"), al_sym("p"), al_sym("up"))),
                        sexp(
                          al_sym("pb"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("db"), int64_t{0}),
                            sexp(al_sym("-"), int64_t{0}, al_sym("db")),
                            al_sym("db")
                          )
                        ),
                        sexp(al_sym("dc"), al_sym("i64"), sexp(al_sym("-"), al_sym("p"), al_sym("ul"))),
                        sexp(
                          al_sym("pc"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("dc"), int64_t{0}),
                            sexp(al_sym("-"), int64_t{0}, al_sym("dc")),
                            al_sym("dc")
                          )
                        ),
                        sexp(
                          al_sym("pr"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("<="), al_sym("pa"), al_sym("pb")),
                              sexp(al_sym("<="), al_sym("pa"), al_sym("pc"))
                            ),
                            al_sym("lf"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("<="), al_sym("pb"), al_sym("pc")),
                              al_sym("up"),
                              al_sym("ul")
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("x"), al_sym("pr")))
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            al_sym("i"),
            sexp(al_sym("trunc"), al_sym("i8"), al_sym("r"))
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      )
    )
  );
}

/// Portable fallback for extended media ops flt 7..8 (pal8 RGB/RGBA LUT expand) and flt 12 (i32-vec -> u8-vec pack).
/// Returns 0 on success or -1 if flt 7 encountered a negative (out-of-range) LUT entry.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_media_ext_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_media_ext_sw",
    sexp(
      sexp(al_sym("flt"), al_sym("i64")),
      sexp(al_sym("bpp"), al_sym("i64")),
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("rp"), al_sym("i64")),
      sexp(al_sym("pp"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("bad"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("flt"), int64_t{7}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("rb")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("idx"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), al_sym("i"))
                )
              ),
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("pp")),
                    sexp(al_sym("shl"), al_sym("idx"), int64_t{2})
                  )
                )
              ),
              sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("*"), al_sym("i"), int64_t{3}))
            ),
            sexp(al_sym("set!"), al_sym("bad"), sexp(al_sym("or"), al_sym("bad"), al_sym("v"))),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              al_sym("o"),
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("v"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              sexp(al_sym("+"), al_sym("o"), int64_t{1}),
              sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("shr"), al_sym("v"), int64_t{8}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              sexp(al_sym("+"), al_sym("o"), int64_t{2}),
              sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("shr"), al_sym("v"), int64_t{16}))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("flt"), int64_t{8}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("rb")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("idx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), al_sym("i"))
                  )
                ),
                sexp(
                  al_sym("v"),
                  al_sym("i32"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("pp")),
                    sexp(al_sym("shl"), al_sym("idx"), int64_t{2})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("shl"), al_sym("i"), int64_t{2}),
                al_sym("v")
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("flt"), int64_t{12}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("bpp"), int64_t{0}),
                sexp(al_sym("=="), al_sym("bpp"), int64_t{3})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                  sexp(al_sym("i64->ptr"), al_sym("rp")),
                  sexp(al_sym("shl"), al_sym("rb"), int64_t{2})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("bpp"), int64_t{3}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{2047})),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym(">="), al_sym("j"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("e0"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i32"),
                                sexp(al_sym("i64->ptr"), al_sym("dp")),
                                sexp(al_sym("shl"), al_sym("j"), int64_t{2})
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym(">="), al_sym("e0"), int64_t{16777216}),
                            sexp(al_sym("<"), al_sym("e0"), int64_t{33554432})
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(sexp(al_sym("l0"), al_sym("i64"), sexp(al_sym("and"), al_sym("e0"), int64_t{15}))),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("<="), al_sym("l0"), int64_t{10}),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("e1"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i32"),
                                        sexp(al_sym("i64->ptr"), al_sym("dp")),
                                        sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("j"), al_sym("l0")), int64_t{2})
                                      )
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(
                                    al_sym("and"),
                                    sexp(al_sym(">="), al_sym("e1"), int64_t{16777216}),
                                    sexp(al_sym("<"), al_sym("e1"), int64_t{33554432})
                                  ),
                                  sexp(
                                    al_sym("let"),
                                    sexp(
                                      sexp(
                                        al_sym("tot"),
                                        al_sym("i64"),
                                        sexp(al_sym("+"), al_sym("l0"), sexp(al_sym("and"), al_sym("e1"), int64_t{15}))
                                      )
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("<="), al_sym("tot"), int64_t{11}),
                                      sexp(
                                        al_sym("let"),
                                        sexp(
                                          sexp(
                                            al_sym("v"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("or"),
                                              int64_t{33554432},
                                              sexp(
                                                al_sym("or"),
                                                sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("e1"), int64_t{65280}), int64_t{8}),
                                                sexp(al_sym("or"), sexp(al_sym("and"), al_sym("e0"), int64_t{65280}), al_sym("tot"))
                                              )
                                            )
                                          )
                                        ),
                                        sexp(
                                          al_sym("store"),
                                          al_sym("i32"),
                                          sexp(al_sym("i64->ptr"), al_sym("dp")),
                                          sexp(al_sym("shl"), al_sym("j"), int64_t{2}),
                                          sexp(al_sym("trunc"), al_sym("i32"), al_sym("v"))
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{1}))
                    )
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("rb")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("w"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("rp")),
                          sexp(al_sym("shl"), al_sym("i"), int64_t{2})
                        )
                      )
                    ),
                    sexp(al_sym("b0"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{255})),
                    sexp(
                      al_sym("g0"),
                      al_sym("i64"),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{8}), int64_t{255})
                    ),
                    sexp(
                      al_sym("r0"),
                      al_sym("i64"),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{16}), int64_t{255})
                    ),
                    sexp(
                      al_sym("a0"),
                      al_sym("i64"),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{24}), int64_t{255})
                    ),
                    sexp(
                      al_sym("b1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("bpp"), int64_t{2}),
                        sexp(al_sym("and"), sexp(al_sym("+"), al_sym("b0"), al_sym("g0")), int64_t{255}),
                        al_sym("b0")
                      )
                    ),
                    sexp(
                      al_sym("r1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("bpp"), int64_t{2}),
                        sexp(al_sym("and"), sexp(al_sym("+"), al_sym("r0"), al_sym("g0")), int64_t{255}),
                        al_sym("r0")
                      )
                    ),
                    sexp(
                      al_sym("px"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        al_sym("r1"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("shl"), al_sym("g0"), int64_t{8}),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("shl"), al_sym("b1"), int64_t{16}),
                            sexp(al_sym("shl"), al_sym("a0"), int64_t{24})
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    sexp(al_sym("shl"), al_sym("i"), int64_t{2}),
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("px"))
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("bad"), int64_t{0}),
          int64_t{-1},
          int64_t{0}
        )
      )
    )
  );
}

/// Checked extended media-pack dispatcher (flt 7=pal8 RGB24, 8=pal8 RGBA32, 12=i32-vec->u8-vec copy/swizzle/green).
/// Multi-row ft==0 pal8 RGB24 expander (flt=7 bpp=11): expands nrows rows in ONE call (replaces 630 Alien calls!).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_pal8_rows_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_pal8_rows",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff"), al_sym("i64")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff"), al_sym("i64")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("nrows"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("rlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
          sexp(al_sym("rstep"), al_sym("i64"), sexp(al_sym("+"), al_sym("rb"), int64_t{1})),
          sexp(al_sym("dstep"), al_sym("i64"), sexp(al_sym("*"), al_sym("rb"), int64_t{3}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("rb"), int64_t{1}),
            sexp(al_sym("u>"), al_sym("rb"), int64_t{65536}),
            sexp(al_sym("<"), al_sym("nrows"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("nrows"), int64_t{65536}),
            sexp(al_sym("<"), al_sym("plen"), int64_t{1024}),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(
              al_sym("u>"),
              sexp(al_sym("*"), al_sym("nrows"), al_sym("dstep")),
              sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))
            ),
            sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
            sexp(
              al_sym("u>"),
              sexp(al_sym("*"), al_sym("nrows"), al_sym("rstep")),
              sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))
            )
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("nrows"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("dst"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("nrows"), al_sym("rb")), int64_t{4})
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                  sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                al_sym("doff")
              )
            ),
            sexp(
              al_sym("rp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11}),
                al_sym("roff")
              )
            ),
            sexp(
              al_sym("pp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
            ),
            sexp(al_sym("use_hw"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("r"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("ok"), al_sym("i64"), int64_t{1})
          ),
          sexp(
            al_sym("impl"),
            sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("use_hw"), int64_t{1})
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{12}),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("use_hw"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("use_hw"), int64_t{1}),
              sexp(al_sym("<="), al_sym("nrows"), int64_t{65535})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("hd"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("impl"),
                sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                sexp(al_sym("windows"), sexp(al_sym("progn"))),
                sexp(
                  al_sym("aarch64"),
                  sexp(
                    al_sym("set!"),
                    al_sym("hd"),
                    sexp(
                      al_sym("call"),
                      "rt_r5_media_ext_hw",
                      sexp(al_sym("or"), int64_t{55}, sexp(al_sym("shl"), al_sym("nrows"), int64_t{12})),
                      al_sym("dp"),
                      al_sym("rp"),
                      al_sym("pp"),
                      al_sym("rb")
                    )
                  )
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("set!"),
                    al_sym("hd"),
                    sexp(
                      al_sym("call"),
                      "rt_r5_png_unfilter_hw",
                      sexp(al_sym("or"), int64_t{55}, sexp(al_sym("shl"), al_sym("nrows"), int64_t{12})),
                      al_sym("dp"),
                      al_sym("rp"),
                      al_sym("pp"),
                      al_sym("rb")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("hd"), al_sym("rb")),
                sexp(al_sym("ret"), al_sym("out")),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("call"),
                    "rt_b_u8_vec_make",
                    sexp(al_sym("i64->val"), int64_t{0}),
                    sexp(al_sym("i64->val"), int64_t{0})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("r"), al_sym("nrows")),
              sexp(al_sym("=="), al_sym("ok"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{0})
                ),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_media_ext_sw",
                    int64_t{7},
                    int64_t{3},
                    al_sym("dp"),
                    sexp(al_sym("+"), al_sym("rp"), int64_t{1}),
                    al_sym("pp"),
                    al_sym("rb")
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
              )
            ),
            sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("+"), al_sym("dp"), al_sym("dstep"))),
            sexp(al_sym("set!"), al_sym("rp"), sexp(al_sym("+"), al_sym("rp"), al_sym("rstep"))),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("call"),
                "rt_b_u8_vec_make",
                sexp(al_sym("i64->val"), int64_t{0}),
                sexp(al_sym("i64->val"), int64_t{0})
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Direct checked entrypoint for flt=7 bpp=11 multi-row pal8 expansion (tree-shakes independent of media_row).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_pal8_rows_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_pal8_rows_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("flt_v")),
              sexp(al_sym("val->i64"), al_sym("bpp_v"))
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("roff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("poff_v")),
                  sexp(al_sym("val->i64"), al_sym("rb_v"))
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3}),
            int64_t{7}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3}),
            int64_t{11}
          )
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_pal8_rows",
        al_sym("dst"),
        sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3}),
        al_sym("raw"),
        sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3}),
        al_sym("prev"),
        sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3}),
        sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3}),
        al_sym("affine")
      )
    )
  );
}

/// Direct checked alpha-splice entrypoint for flt=12 bpp=4 (tree-shakes free of rt_r5_media_ext_hw on WebP-only builds).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_alpha_splice_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_alpha_splice_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("flt_v")),
              sexp(al_sym("val->i64"), al_sym("bpp_v"))
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("roff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("poff_v")),
                  sexp(al_sym("val->i64"), al_sym("rb_v"))
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("flt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3})
          ),
          sexp(
            al_sym("bpp"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
          ),
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("roff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
          ),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("flt"), int64_t{12}),
            sexp(al_sym("!="), al_sym("bpp"), int64_t{4}),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(al_sym("<"), al_sym("rb"), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(al_sym("tailcall"), "rt_err_type_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
              sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))),
              sexp(
                al_sym("u>"),
                al_sym("rb"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), int64_t{2})
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("dst"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("rb"), int64_t{4}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("dbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("rb"), int64_t{2})),
              sexp(
                al_sym("r_ov"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("rw")),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<"), al_sym("roff"), al_sym("doff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("roff")), al_sym("rb"))
                      ),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<="), al_sym("doff"), al_sym("roff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("roff"), al_sym("doff")), al_sym("dbytes"))
                      )
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("r_ov"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst"),
                  sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                  al_sym("doff")
                )
              ),
              sexp(
                al_sym("rp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11}),
                  al_sym("roff")
                )
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("rb")),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("i"), int64_t{2}), int64_t{3}),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), al_sym("i"))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Contract for flt 7: LUT entries are 32-bit LE RGB24 with bit 31 = 1 (negative s32) as OOB sentinel; on any OOB
/// entry both HW and SW return an empty 0-byte u8-vec sentinel (pure callers check len==0 without requiring !try).
/// Single-row media-pack core (flt 7/8/12, excluding flt=7 bpp=11 pal8_rows so JPEG/WebP drop pal8_rows).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_media_row_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_media_row_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{96}),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{32})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_alpha_splice_ext",
        al_sym("flt_v"),
        al_sym("bpp_v"),
        al_sym("dst"),
        al_sym("doff_v"),
        al_sym("raw"),
        al_sym("roff_v"),
        al_sym("prev"),
        al_sym("poff_v"),
        al_sym("rb_v"),
        al_sym("affine")
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("flt_v")),
              sexp(al_sym("val->i64"), al_sym("bpp_v"))
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("roff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("poff_v")),
                  sexp(al_sym("val->i64"), al_sym("rb_v"))
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("flt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3})
          ),
          sexp(
            al_sym("bpp"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
          ),
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("roff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
          ),
          sexp(
            al_sym("poff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
          ),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
          ),
          sexp(al_sym("rtg"), al_sym("i64"), sexp(al_sym("and"), al_sym("rw"), int64_t{7})),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("flt"), int64_t{7}),
              sexp(al_sym("!="), al_sym("flt"), int64_t{8}),
              sexp(al_sym("!="), al_sym("flt"), int64_t{12})
            ),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(al_sym("<"), al_sym("rb"), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("rlen"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("rbase"), al_sym("i64"), int64_t{11}),
            sexp(al_sym("rsh"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("dbpp"), al_sym("i64"), int64_t{4}),
            sexp(al_sym("use_p"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("flt"), int64_t{12}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                        int64_t{248}
                      ),
                      int64_t{184}
                    ),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                        int64_t{248}
                      ),
                      int64_t{248}
                    )
                  )
                ),
                sexp(al_sym("tailcall"), "rt_err_type_val")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u>"), al_sym("bpp"), int64_t{3}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{3}),
                    sexp(al_sym("<"), al_sym("rb"), int64_t{2048})
                  )
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{248}
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("rlen"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3}),
                    int64_t{2}
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("rlen"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
                )
              ),
              sexp(al_sym("set!"), al_sym("rsh"), int64_t{2}),
              sexp(al_sym("set!"), al_sym("dbpp"), int64_t{4})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("rtg"), int64_t{2}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                        int64_t{248}
                      ),
                      int64_t{248}
                    )
                  )
                ),
                sexp(al_sym("tailcall"), "rt_err_type_val")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("flt"), int64_t{7}),
                    sexp(al_sym("!="), al_sym("bpp"), int64_t{3})
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("flt"), int64_t{8}),
                    sexp(al_sym("!="), al_sym("bpp"), int64_t{4})
                  )
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("set!"),
                al_sym("rlen"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{6}),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("rbase"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                  int64_t{14},
                  int64_t{11}
                )
              ),
              sexp(al_sym("set!"), al_sym("dbpp"), al_sym("bpp")),
              sexp(al_sym("set!"), al_sym("use_p"), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
              sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))),
              sexp(
                al_sym("u>"),
                al_sym("rb"),
                sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), al_sym("dbpp"))
              ),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("use_p"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u>"), al_sym("poff"), al_sym("plen")),
                  sexp(al_sym("<"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")), int64_t{1024})
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("dst"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("rb"), int64_t{4}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("dbytes"), al_sym("i64"), sexp(al_sym("*"), al_sym("rb"), al_sym("dbpp"))),
              sexp(al_sym("rboff"), al_sym("i64"), sexp(al_sym("shl"), al_sym("roff"), al_sym("rsh"))),
              sexp(al_sym("rbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("rb"), al_sym("rsh"))),
              sexp(
                al_sym("p_ov"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("use_p"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("pw")),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<"), al_sym("poff"), al_sym("doff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("poff")), int64_t{1024})
                      ),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<="), al_sym("doff"), al_sym("poff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("poff"), al_sym("doff")), al_sym("dbytes"))
                      )
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("r_ov"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("rtg"), int64_t{5}),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("rw")),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<"), al_sym("rboff"), al_sym("doff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("rboff")), al_sym("rbytes"))
                      ),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<="), al_sym("doff"), al_sym("rboff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("rboff"), al_sym("doff")), al_sym("dbytes"))
                      )
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("p_ov"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("r_ov"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst"),
                  sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                  al_sym("doff")
                )
              ),
              sexp(
                al_sym("rp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), al_sym("rbase")),
                  sexp(al_sym("shl"), al_sym("roff"), al_sym("rsh"))
                )
              ),
              sexp(
                al_sym("pp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11}),
                  al_sym("poff")
                )
              ),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("impl"),
              sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
              sexp(al_sym("windows"), sexp(al_sym("progn"))),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("fbm"),
                        al_sym("i64"),
                        sexp(al_sym("or"), al_sym("flt"), sexp(al_sym("shl"), al_sym("bpp"), int64_t{4}))
                      ),
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_media_ext_hw",
                          al_sym("fbm"),
                          al_sym("dp"),
                          al_sym("rp"),
                          al_sym("pp"),
                          al_sym("rb")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("hd"), int64_t{0}),
                      sexp(
                        al_sym("tailcall"),
                        "rt_b_u8_vec_make",
                        sexp(al_sym("i64->val"), int64_t{0}),
                        sexp(al_sym("i64->val"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("hm"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                            int64_t{2},
                            int64_t{1}
                          )
                        ),
                        sexp(
                          al_sym("fbm"),
                          al_sym("i64"),
                          sexp(
                            al_sym("or"),
                            al_sym("flt"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("shl"), al_sym("bpp"), int64_t{4}),
                              sexp(al_sym("shl"), al_sym("hm"), int64_t{8})
                            )
                          )
                        ),
                        sexp(
                          al_sym("hd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_r5_png_unfilter_hw",
                            al_sym("fbm"),
                            al_sym("dp"),
                            al_sym("rp"),
                            al_sym("pp"),
                            al_sym("rb")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("hd"), int64_t{0}),
                        sexp(
                          al_sym("tailcall"),
                          "rt_b_u8_vec_make",
                          sexp(al_sym("i64->val"), int64_t{0}),
                          sexp(al_sym("i64->val"), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("done"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_media_ext_sw",
                    al_sym("flt"),
                    al_sym("bpp"),
                    al_sym("dp"),
                    al_sym("rp"),
                    al_sym("pp"),
                    al_sym("rb")
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_b_u8_vec_make",
                  sexp(al_sym("i64->val"), int64_t{0}),
                  sexp(al_sym("i64->val"), int64_t{0})
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// General media-ext dispatcher (routes flt=7 bpp=11 to pal8_rows_ext, else media_row_ext).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_media_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_media_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{56}),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{88})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_pal8_rows_ext",
        al_sym("flt_v"),
        al_sym("bpp_v"),
        al_sym("dst"),
        al_sym("doff_v"),
        al_sym("raw"),
        al_sym("roff_v"),
        al_sym("prev"),
        al_sym("poff_v"),
        al_sym("rb_v"),
        al_sym("affine")
      )
    ),
    sexp(
      al_sym("tailcall"),
      "rt_w1r5_media_row_ext",
      al_sym("flt_v"),
      al_sym("bpp_v"),
      al_sym("dst"),
      al_sym("doff_v"),
      al_sym("raw"),
      al_sym("roff_v"),
      al_sym("prev"),
      al_sym("poff_v"),
      al_sym("rb_v"),
      al_sym("affine")
    )
  );
}

/// Portable exact scalar YCbCr<->RGB/RGBA fallback for flt 9 (4:4:4 IJG/VP8), flt 10 (4:2:0 fancy h2v2 IJG),
/// and flt 11 (RGB24 pair -> Y0, Y1, h2v2 Cb, h2v2 Cr). Runs on [x0..x1) so AVX2 handles interior and SW handles edges.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_color_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_color_sw",
    sexp(
      sexp(al_sym("flt"), al_sym("i64")),
      sexp(al_sym("bpp"), al_sym("i64")),
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("rp"), al_sym("i64")),
      sexp(al_sym("pp"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64")),
      sexp(al_sym("x0"), al_sym("i64")),
      sexp(al_sym("x1"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("x"), al_sym("i64"), al_sym("x0"))),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("flt"), int64_t{9}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("x"), al_sym("x1")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("y"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), al_sym("x"))
                )
              ),
              sexp(
                al_sym("u"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pp")), al_sym("x"))
                )
              ),
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("pp")),
                    sexp(al_sym("+"), al_sym("rb"), al_sym("x"))
                  )
                )
              ),
              sexp(al_sym("r"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("g"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("b"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bpp"), int64_t{5}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ym"),
                    al_sym("i64"),
                    sexp(al_sym("shr"), sexp(al_sym("*"), int64_t{19077}, al_sym("y")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("r"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("sar"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("+"),
                          al_sym("ym"),
                          sexp(al_sym("shr"), sexp(al_sym("*"), int64_t{26149}, al_sym("v")), int64_t{8})
                        ),
                        int64_t{14234}
                      ),
                      int64_t{6}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("g"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("sar"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("-"),
                          sexp(
                            al_sym("-"),
                            al_sym("ym"),
                            sexp(al_sym("shr"), sexp(al_sym("*"), int64_t{6419}, al_sym("u")), int64_t{8})
                          ),
                          sexp(al_sym("shr"), sexp(al_sym("*"), int64_t{13320}, al_sym("v")), int64_t{8})
                        ),
                        int64_t{8708}
                      ),
                      int64_t{6}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("b"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("sar"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("+"),
                          al_sym("ym"),
                          sexp(al_sym("shr"), sexp(al_sym("*"), int64_t{33050}, al_sym("u")), int64_t{8})
                        ),
                        int64_t{17685}
                      ),
                      int64_t{6}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("du"), al_sym("i64"), sexp(al_sym("-"), al_sym("u"), int64_t{128})),
                  sexp(al_sym("dv"), al_sym("i64"), sexp(al_sym("-"), al_sym("v"), int64_t{128}))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("r"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      al_sym("y"),
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("+"), sexp(al_sym("*"), int64_t{91881}, al_sym("dv")), int64_t{32768}),
                        int64_t{16}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("g"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      al_sym("y"),
                      sexp(
                        al_sym("sar"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("*"), int64_t{-22554}, al_sym("du")),
                            sexp(al_sym("*"), int64_t{-46802}, al_sym("dv"))
                          ),
                          int64_t{32768}
                        ),
                        int64_t{16}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("b"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      al_sym("y"),
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("+"), sexp(al_sym("*"), int64_t{116130}, al_sym("du")), int64_t{32768}),
                        int64_t{16}
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bpp"), int64_t{3}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("*"), al_sym("x"), int64_t{3}))),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                  al_sym("o"),
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("r"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                  sexp(al_sym("+"), al_sym("o"), int64_t{1}),
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("g"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                  sexp(al_sym("+"), al_sym("o"), int64_t{2}),
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("b"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("shl"), al_sym("x"), int64_t{2}),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("or"),
                    al_sym("r"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("shl"), al_sym("g"), int64_t{8}),
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("b"), int64_t{16}), int64_t{-16777216})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("+"), al_sym("x"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("flt"), int64_t{10}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cw"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("rb"), int64_t{1}), int64_t{1})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("x"), al_sym("x1")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("y"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), al_sym("x"))
                    )
                  ),
                  sexp(al_sym("cx"), al_sym("i64"), sexp(al_sym("shr"), al_sym("x"), int64_t{1})),
                  sexp(al_sym("odd"), al_sym("i64"), sexp(al_sym("and"), al_sym("x"), int64_t{1})),
                  sexp(
                    al_sym("nx"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("odd"), int64_t{0}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("cx"), int64_t{0}),
                        sexp(al_sym("-"), al_sym("cx"), int64_t{1}),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), sexp(al_sym("+"), al_sym("cx"), int64_t{1}), al_sym("cw")),
                        sexp(al_sym("+"), al_sym("cx"), int64_t{1}),
                        al_sym("cx")
                      )
                    )
                  ),
                  sexp(
                    al_sym("cb0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pp")), al_sym("cx"))
                    )
                  ),
                  sexp(
                    al_sym("cb1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("pp")),
                        sexp(al_sym("+"), al_sym("cw"), al_sym("cx"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("cbn0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pp")), al_sym("nx"))
                    )
                  ),
                  sexp(
                    al_sym("cbn1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("pp")),
                        sexp(al_sym("+"), al_sym("cw"), al_sym("nx"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("bias"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("bpp"), int64_t{5}),
                      int64_t{8},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("odd"), int64_t{0}),
                        int64_t{8},
                        int64_t{7}
                      )
                    )
                  ),
                  sexp(
                    al_sym("u"),
                    al_sym("i64"),
                    sexp(
                      al_sym("shr"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("*"),
                            int64_t{3},
                            sexp(al_sym("+"), sexp(al_sym("*"), int64_t{3}, al_sym("cb0")), al_sym("cb1"))
                          ),
                          sexp(al_sym("+"), sexp(al_sym("*"), int64_t{3}, al_sym("cbn0")), al_sym("cbn1"))
                        ),
                        al_sym("bias")
                      ),
                      int64_t{4}
                    )
                  ),
                  sexp(
                    al_sym("cr0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("pp")),
                        sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("cw"), int64_t{1}), al_sym("cx"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("cr1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("pp")),
                        sexp(al_sym("+"), sexp(al_sym("*"), int64_t{3}, al_sym("cw")), al_sym("cx"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("crn0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("pp")),
                        sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("cw"), int64_t{1}), al_sym("nx"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("crn1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("pp")),
                        sexp(al_sym("+"), sexp(al_sym("*"), int64_t{3}, al_sym("cw")), al_sym("nx"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("v"),
                    al_sym("i64"),
                    sexp(
                      al_sym("shr"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("*"),
                            int64_t{3},
                            sexp(al_sym("+"), sexp(al_sym("*"), int64_t{3}, al_sym("cr0")), al_sym("cr1"))
                          ),
                          sexp(al_sym("+"), sexp(al_sym("*"), int64_t{3}, al_sym("crn0")), al_sym("crn1"))
                        ),
                        al_sym("bias")
                      ),
                      int64_t{4}
                    )
                  ),
                  sexp(al_sym("du"), al_sym("i64"), sexp(al_sym("-"), al_sym("u"), int64_t{128})),
                  sexp(al_sym("dv"), al_sym("i64"), sexp(al_sym("-"), al_sym("v"), int64_t{128})),
                  sexp(al_sym("r"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("g"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("b"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("bpp"), int64_t{5}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("y0"),
                        al_sym("i64"),
                        sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("y"), int64_t{19077}), int64_t{8})
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("r"),
                      sexp(
                        al_sym("call"),
                        "rt_w1r5_clamp255",
                        sexp(
                          al_sym("sar"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              al_sym("y0"),
                              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v"), int64_t{26149}), int64_t{8})
                            ),
                            int64_t{-14234}
                          ),
                          int64_t{6}
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("g"),
                      sexp(
                        al_sym("call"),
                        "rt_w1r5_clamp255",
                        sexp(
                          al_sym("sar"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("-"),
                              sexp(
                                al_sym("-"),
                                al_sym("y0"),
                                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("u"), int64_t{6419}), int64_t{8})
                              ),
                              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v"), int64_t{13320}), int64_t{8})
                            ),
                            int64_t{8708}
                          ),
                          int64_t{6}
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("b"),
                      sexp(
                        al_sym("call"),
                        "rt_w1r5_clamp255",
                        sexp(
                          al_sym("sar"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              al_sym("y0"),
                              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("u"), int64_t{33050}), int64_t{8})
                            ),
                            int64_t{-17685}
                          ),
                          int64_t{6}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("r"),
                      sexp(
                        al_sym("call"),
                        "rt_w1r5_clamp255",
                        sexp(
                          al_sym("+"),
                          al_sym("y"),
                          sexp(
                            al_sym("sar"),
                            sexp(al_sym("+"), sexp(al_sym("*"), int64_t{91881}, al_sym("dv")), int64_t{32768}),
                            int64_t{16}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("g"),
                      sexp(
                        al_sym("call"),
                        "rt_w1r5_clamp255",
                        sexp(
                          al_sym("+"),
                          al_sym("y"),
                          sexp(
                            al_sym("sar"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("*"), int64_t{-22554}, al_sym("du")),
                                sexp(al_sym("*"), int64_t{-46802}, al_sym("dv"))
                              ),
                              int64_t{32768}
                            ),
                            int64_t{16}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("b"),
                      sexp(
                        al_sym("call"),
                        "rt_w1r5_clamp255",
                        sexp(
                          al_sym("+"),
                          al_sym("y"),
                          sexp(
                            al_sym("sar"),
                            sexp(al_sym("+"), sexp(al_sym("*"), int64_t{116130}, al_sym("du")), int64_t{32768}),
                            int64_t{16}
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("bpp"), int64_t{3}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("*"), al_sym("x"), int64_t{3}))),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      al_sym("o"),
                      sexp(al_sym("trunc"), al_sym("i8"), al_sym("r"))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("o"), int64_t{1}),
                      sexp(al_sym("trunc"), al_sym("i8"), al_sym("g"))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("o"), int64_t{2}),
                      sexp(al_sym("trunc"), al_sym("i8"), al_sym("b"))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    sexp(al_sym("shl"), al_sym("x"), int64_t{2}),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("or"),
                        al_sym("r"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("shl"), al_sym("g"), int64_t{8}),
                          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("b"), int64_t{16}), int64_t{-16777216})
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("+"), al_sym("x"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("flt"), int64_t{11}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("shr"), al_sym("rb"), int64_t{1})),
                sexp(al_sym("cx"), al_sym("i64"), sexp(al_sym("shr"), al_sym("x0"), int64_t{1}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("cx"), al_sym("w2")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("px"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cx"), int64_t{1})),
                    sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("*"), al_sym("px"), int64_t{3})),
                    sexp(
                      al_sym("r00"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), al_sym("p0"))
                      )
                    ),
                    sexp(
                      al_sym("g00"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("rp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("b00"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("rp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{2})
                        )
                      )
                    ),
                    sexp(
                      al_sym("r01"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("rp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{3})
                        )
                      )
                    ),
                    sexp(
                      al_sym("g01"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("rp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{4})
                        )
                      )
                    ),
                    sexp(
                      al_sym("b01"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("rp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{5})
                        )
                      )
                    ),
                    sexp(
                      al_sym("r10"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pp")), al_sym("p0"))
                      )
                    ),
                    sexp(
                      al_sym("g10"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("b10"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{2})
                        )
                      )
                    ),
                    sexp(
                      al_sym("r11"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{3})
                        )
                      )
                    ),
                    sexp(
                      al_sym("g11"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{4})
                        )
                      )
                    ),
                    sexp(
                      al_sym("b11"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{5})
                        )
                      )
                    ),
                    sexp(
                      al_sym("cb00"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("*"), int64_t{-11059}, al_sym("r00")),
                              sexp(al_sym("*"), int64_t{-21709}, al_sym("g00"))
                            ),
                            sexp(al_sym("shl"), al_sym("b00"), int64_t{15})
                          ),
                          int64_t{8421375}
                        ),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("cb01"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("*"), int64_t{-11059}, al_sym("r01")),
                              sexp(al_sym("*"), int64_t{-21709}, al_sym("g01"))
                            ),
                            sexp(al_sym("shl"), al_sym("b01"), int64_t{15})
                          ),
                          int64_t{8421375}
                        ),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("cb10"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("*"), int64_t{-11059}, al_sym("r10")),
                              sexp(al_sym("*"), int64_t{-21709}, al_sym("g10"))
                            ),
                            sexp(al_sym("shl"), al_sym("b10"), int64_t{15})
                          ),
                          int64_t{8421375}
                        ),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("cb11"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("*"), int64_t{-11059}, al_sym("r11")),
                              sexp(al_sym("*"), int64_t{-21709}, al_sym("g11"))
                            ),
                            sexp(al_sym("shl"), al_sym("b11"), int64_t{15})
                          ),
                          int64_t{8421375}
                        ),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("cr00"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("shl"), al_sym("r00"), int64_t{15}),
                              sexp(al_sym("*"), int64_t{-27439}, al_sym("g00"))
                            ),
                            sexp(al_sym("*"), int64_t{-5329}, al_sym("b00"))
                          ),
                          int64_t{8421375}
                        ),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("cr01"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("shl"), al_sym("r01"), int64_t{15}),
                              sexp(al_sym("*"), int64_t{-27439}, al_sym("g01"))
                            ),
                            sexp(al_sym("*"), int64_t{-5329}, al_sym("b01"))
                          ),
                          int64_t{8421375}
                        ),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("cr10"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("shl"), al_sym("r10"), int64_t{15}),
                              sexp(al_sym("*"), int64_t{-27439}, al_sym("g10"))
                            ),
                            sexp(al_sym("*"), int64_t{-5329}, al_sym("b10"))
                          ),
                          int64_t{8421375}
                        ),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("cr11"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("shl"), al_sym("r11"), int64_t{15}),
                              sexp(al_sym("*"), int64_t{-27439}, al_sym("g11"))
                            ),
                            sexp(al_sym("*"), int64_t{-5329}, al_sym("b11"))
                          ),
                          int64_t{8421375}
                        ),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("bias"),
                      al_sym("i64"),
                      sexp(al_sym("+"), int64_t{1}, sexp(al_sym("and"), al_sym("cx"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    al_sym("px"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("*"), int64_t{19595}, al_sym("r00")),
                              sexp(al_sym("*"), int64_t{38470}, al_sym("g00"))
                            ),
                            sexp(al_sym("*"), int64_t{7471}, al_sym("b00"))
                          ),
                          int64_t{32768}
                        ),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    sexp(al_sym("+"), al_sym("px"), int64_t{1}),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("*"), int64_t{19595}, al_sym("r01")),
                              sexp(al_sym("*"), int64_t{38470}, al_sym("g01"))
                            ),
                            sexp(al_sym("*"), int64_t{7471}, al_sym("b01"))
                          ),
                          int64_t{32768}
                        ),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    sexp(al_sym("+"), al_sym("rb"), al_sym("px")),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("*"), int64_t{19595}, al_sym("r10")),
                              sexp(al_sym("*"), int64_t{38470}, al_sym("g10"))
                            ),
                            sexp(al_sym("*"), int64_t{7471}, al_sym("b10"))
                          ),
                          int64_t{32768}
                        ),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("rb"), al_sym("px")), int64_t{1}),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("*"), int64_t{19595}, al_sym("r11")),
                              sexp(al_sym("*"), int64_t{38470}, al_sym("g11"))
                            ),
                            sexp(al_sym("*"), int64_t{7471}, al_sym("b11"))
                          ),
                          int64_t{32768}
                        ),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("rb"), int64_t{1}), al_sym("cx")),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("+"), al_sym("cb00"), al_sym("cb01")),
                            sexp(al_sym("+"), al_sym("cb10"), al_sym("cb11"))
                          ),
                          al_sym("bias")
                        ),
                        int64_t{2}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("rb"), int64_t{1}), al_sym("w2")),
                      al_sym("cx")
                    ),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("+"), al_sym("cr00"), al_sym("cr01")),
                            sexp(al_sym("+"), al_sym("cr10"), al_sym("cr11"))
                          ),
                          al_sym("bias")
                        ),
                        int64_t{2}
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cx"), sexp(al_sym("+"), al_sym("cx"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("rb"), int64_t{1}), int64_t{1}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("lx"), al_sym("i64"), sexp(al_sym("-"), al_sym("rb"), int64_t{1})),
                    sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("*"), al_sym("lx"), int64_t{3})),
                    sexp(
                      al_sym("r0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), al_sym("p0"))
                      )
                    ),
                    sexp(
                      al_sym("g0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("rp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("b0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("rp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{2})
                        )
                      )
                    ),
                    sexp(
                      al_sym("r1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pp")), al_sym("p0"))
                      )
                    ),
                    sexp(
                      al_sym("g1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("b1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("+"), al_sym("p0"), int64_t{2})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    al_sym("lx"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("*"), int64_t{19595}, al_sym("r0")),
                              sexp(al_sym("*"), int64_t{38470}, al_sym("g0"))
                            ),
                            sexp(al_sym("*"), int64_t{7471}, al_sym("b0"))
                          ),
                          int64_t{32768}
                        ),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    sexp(al_sym("+"), al_sym("rb"), al_sym("lx")),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("*"), int64_t{19595}, al_sym("r1")),
                              sexp(al_sym("*"), int64_t{38470}, al_sym("g1"))
                            ),
                            sexp(al_sym("*"), int64_t{7471}, al_sym("b1"))
                          ),
                          int64_t{32768}
                        ),
                        int64_t{16}
                      )
                    )
                  )
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Portable 4:2:0 fancy RGB24 fallback for direct-strip pointers (cb0, cb1, cr0, cr1) over x in [x0 .. x1).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_color420_dir_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_color420_dir_sw",
    sexp(
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("yp"), al_sym("i64")),
      sexp(al_sym("cb0p"), al_sym("i64")),
      sexp(al_sym("cb1p"), al_sym("i64")),
      sexp(al_sym("cr0p"), al_sym("i64")),
      sexp(al_sym("cr1p"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64")),
      sexp(al_sym("x0"), al_sym("i64")),
      sexp(al_sym("x1"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("cw"),
          al_sym("i64"),
          sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("rb"), int64_t{1}), int64_t{1})
        ),
        sexp(al_sym("x"), al_sym("i64"), al_sym("x0"))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("x"), al_sym("x1")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("y"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("yp")), al_sym("x"))
              )
            ),
            sexp(al_sym("cx"), al_sym("i64"), sexp(al_sym("shr"), al_sym("x"), int64_t{1})),
            sexp(
              al_sym("nx"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("x"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("cx"), int64_t{0}),
                  sexp(al_sym("-"), al_sym("cx"), int64_t{1}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), sexp(al_sym("+"), al_sym("cx"), int64_t{1}), al_sym("cw")),
                  sexp(al_sym("+"), al_sym("cx"), int64_t{1}),
                  sexp(al_sym("-"), al_sym("cw"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("bias"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("x"), int64_t{1}), int64_t{0}),
                int64_t{8},
                int64_t{7}
              )
            ),
            sexp(
              al_sym("cb_c"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("cb0p")),
                      al_sym("cx")
                    )
                  ),
                  int64_t{3}
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("cb1p")),
                    al_sym("cx")
                  )
                )
              )
            ),
            sexp(
              al_sym("cb_n"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("cb0p")),
                      al_sym("nx")
                    )
                  ),
                  int64_t{3}
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("cb1p")),
                    al_sym("nx")
                  )
                )
              )
            ),
            sexp(
              al_sym("cb"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), sexp(al_sym("*"), al_sym("cb_c"), int64_t{3}), al_sym("cb_n")),
                    al_sym("bias")
                  ),
                  int64_t{4}
                ),
                int64_t{128}
              )
            ),
            sexp(
              al_sym("cr_c"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("cr0p")),
                      al_sym("cx")
                    )
                  ),
                  int64_t{3}
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("cr1p")),
                    al_sym("cx")
                  )
                )
              )
            ),
            sexp(
              al_sym("cr_n"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("cr0p")),
                      al_sym("nx")
                    )
                  ),
                  int64_t{3}
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("cr1p")),
                    al_sym("nx")
                  )
                )
              )
            ),
            sexp(
              al_sym("cr"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), sexp(al_sym("*"), al_sym("cr_c"), int64_t{3}), al_sym("cr_n")),
                    al_sym("bias")
                  ),
                  int64_t{4}
                ),
                int64_t{128}
              )
            ),
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1r5_clamp255",
                sexp(
                  al_sym("+"),
                  al_sym("y"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("+"), sexp(al_sym("*"), int64_t{91881}, al_sym("cr")), int64_t{32768}),
                    int64_t{16}
                  )
                )
              )
            ),
            sexp(
              al_sym("g"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1r5_clamp255",
                sexp(
                  al_sym("+"),
                  al_sym("y"),
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("*"), int64_t{-22554}, al_sym("cb")),
                        sexp(al_sym("*"), int64_t{-46802}, al_sym("cr"))
                      ),
                      int64_t{32768}
                    ),
                    int64_t{16}
                  )
                )
              )
            ),
            sexp(
              al_sym("b"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1r5_clamp255",
                sexp(
                  al_sym("+"),
                  al_sym("y"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("+"), sexp(al_sym("*"), int64_t{116130}, al_sym("cb")), int64_t{32768}),
                    int64_t{16}
                  )
                )
              )
            ),
            sexp(al_sym("do"), al_sym("i64"), sexp(al_sym("*"), al_sym("x"), int64_t{3}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            al_sym("do"),
            sexp(al_sym("trunc"), al_sym("i8"), al_sym("r"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            sexp(al_sym("+"), al_sym("do"), int64_t{1}),
            sexp(al_sym("trunc"), al_sym("i8"), al_sym("g"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            sexp(al_sym("+"), al_sym("do"), int64_t{2}),
            sexp(al_sym("trunc"), al_sym("i8"), al_sym("b"))
          ),
          sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("+"), al_sym("x"), int64_t{1}))
        )
      )
    ),
    sexp(al_sym("ret"))
  );
}

/// Portable SW helper for direct-strip VP8 fancy/nearest YUV420->RGBA8 (edge pixels x=0..1 and x=d2+2..rb-1, or full row on SW).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8_fancy_dir_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8_fancy_dir_sw",
    sexp(
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("yp"), al_sym("i64")),
      sexp(al_sym("u0p"), al_sym("i64")),
      sexp(al_sym("u1p"), al_sym("i64")),
      sexp(al_sym("v0p"), al_sym("i64")),
      sexp(al_sym("v1p"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64")),
      sexp(al_sym("x0"), al_sym("i64")),
      sexp(al_sym("x1"), al_sym("i64")),
      sexp(al_sym("nf"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("cw"),
          al_sym("i64"),
          sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("rb"), int64_t{1}), int64_t{1})
        ),
        sexp(al_sym("x"), al_sym("i64"), al_sym("x0"))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("x"), al_sym("x1")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("y"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("yp")), al_sym("x"))
              )
            ),
            sexp(al_sym("cx"), al_sym("i64"), sexp(al_sym("shr"), al_sym("x"), int64_t{1})),
            sexp(
              al_sym("u0"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("u0p")),
                  al_sym("cx")
                )
              )
            ),
            sexp(
              al_sym("v0"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("v0p")),
                  al_sym("cx")
                )
              )
            ),
            sexp(al_sym("u"), al_sym("i64"), al_sym("u0")),
            sexp(al_sym("v"), al_sym("i64"), al_sym("v0"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("nf"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("odd"), al_sym("i64"), sexp(al_sym("and"), al_sym("x"), int64_t{1})),
                sexp(
                  al_sym("nx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("odd"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("cx"), int64_t{0}),
                      sexp(al_sym("-"), al_sym("cx"), int64_t{1}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), sexp(al_sym("+"), al_sym("cx"), int64_t{1}), al_sym("cw")),
                      sexp(al_sym("+"), al_sym("cx"), int64_t{1}),
                      al_sym("cx")
                    )
                  )
                ),
                sexp(
                  al_sym("u1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("u1p")),
                      al_sym("cx")
                    )
                  )
                ),
                sexp(
                  al_sym("un0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("u0p")),
                      al_sym("nx")
                    )
                  )
                ),
                sexp(
                  al_sym("un1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("u1p")),
                      al_sym("nx")
                    )
                  )
                ),
                sexp(
                  al_sym("v1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("v1p")),
                      al_sym("cx")
                    )
                  )
                ),
                sexp(
                  al_sym("vn0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("v0p")),
                      al_sym("nx")
                    )
                  )
                ),
                sexp(
                  al_sym("vn1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("v1p")),
                      al_sym("nx")
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("u"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("*"),
                        int64_t{3},
                        sexp(al_sym("+"), sexp(al_sym("*"), int64_t{3}, al_sym("u0")), al_sym("u1"))
                      ),
                      sexp(al_sym("+"), sexp(al_sym("*"), int64_t{3}, al_sym("un0")), al_sym("un1"))
                    ),
                    int64_t{8}
                  ),
                  int64_t{4}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("*"),
                        int64_t{3},
                        sexp(al_sym("+"), sexp(al_sym("*"), int64_t{3}, al_sym("v0")), al_sym("v1"))
                      ),
                      sexp(al_sym("+"), sexp(al_sym("*"), int64_t{3}, al_sym("vn0")), al_sym("vn1"))
                    ),
                    int64_t{8}
                  ),
                  int64_t{4}
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ym"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("y"), int64_t{19077}), int64_t{8})
              ),
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1r5_clamp255",
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        al_sym("ym"),
                        sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v"), int64_t{26149}), int64_t{8})
                      ),
                      int64_t{-14234}
                    ),
                    int64_t{6}
                  )
                )
              ),
              sexp(
                al_sym("g"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1r5_clamp255",
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("-"),
                          al_sym("ym"),
                          sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("u"), int64_t{6419}), int64_t{8})
                        ),
                        sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v"), int64_t{13320}), int64_t{8})
                      ),
                      int64_t{8708}
                    ),
                    int64_t{6}
                  )
                )
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1r5_clamp255",
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        al_sym("ym"),
                        sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("u"), int64_t{33050}), int64_t{8})
                      ),
                      int64_t{-17685}
                    ),
                    int64_t{6}
                  )
                )
              ),
              sexp(al_sym("do"), al_sym("i64"), sexp(al_sym("shl"), al_sym("x"), int64_t{2}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              al_sym("do"),
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("r"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              sexp(al_sym("+"), al_sym("do"), int64_t{1}),
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("g"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              sexp(al_sym("+"), al_sym("do"), int64_t{2}),
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("b"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              sexp(al_sym("+"), al_sym("do"), int64_t{3}),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{255})
            )
          ),
          sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("+"), al_sym("x"), int64_t{1}))
        )
      )
    ),
    sexp(al_sym("ret"))
  );
}

/// Direct 16-row VP8 fancy/nearest YUV420->RGBA8 strip helper (flt=10 bpp=15): 68 calls vs 5,400 calls/frame!
/// roff = (y_st << 24) | (no_fancy << 18) | (has_top << 17) | (has_next << 16) | (rend << 8) | slot_idx; prev = 20*uv_st; poff = uv_st.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8_fancy_strip_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8_fancy_strip",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff"), al_sym("i64")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff"), al_sym("i64")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev"))),
        sexp(
          al_sym("dlen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
        ),
        sexp(
          al_sym("rlen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
        ),
        sexp(
          al_sym("plen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
        ),
        sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
        sexp(al_sym("slot"), al_sym("i64"), sexp(al_sym("and"), al_sym("roff"), int64_t{255})),
        sexp(
          al_sym("rend"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{8}), int64_t{255})
        ),
        sexp(
          al_sym("hnext"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{16}), int64_t{1})
        ),
        sexp(
          al_sym("htop"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{17}), int64_t{1})
        ),
        sexp(
          al_sym("nf"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{18}), int64_t{1})
        ),
        sexp(al_sym("yst"), al_sym("i64"), sexp(al_sym("shr"), al_sym("roff"), int64_t{24})),
        sexp(al_sym("uvst"), al_sym("i64"), al_sym("poff"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("rb"), int64_t{1}),
          sexp(al_sym(">"), al_sym("rb"), int64_t{16384}),
          sexp(al_sym("<"), al_sym("yst"), al_sym("rb")),
          sexp(al_sym(">"), al_sym("yst"), int64_t{32768}),
          sexp(
            al_sym("<"),
            al_sym("uvst"),
            sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("rb"), int64_t{1}), int64_t{1})
          ),
          sexp(al_sym(">"), al_sym("uvst"), int64_t{16384}),
          sexp(al_sym("<"), al_sym("slot"), int64_t{0}),
          sexp(al_sym(">"), al_sym("slot"), int64_t{1}),
          sexp(al_sym("<"), al_sym("rend"), int64_t{1}),
          sexp(al_sym(">"), al_sym("rend"), int64_t{16}),
          sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
          sexp(
            al_sym("u>"),
            sexp(al_sym("*"), al_sym("rend"), sexp(al_sym("shl"), al_sym("rb"), int64_t{2})),
            sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))
          ),
          sexp(
            al_sym("u>"),
            sexp(
              al_sym("*"),
              sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("slot"), int64_t{4}), al_sym("rend")),
              al_sym("yst")
            ),
            al_sym("rlen")
          ),
          sexp(al_sym("u>"), sexp(al_sym("*"), int64_t{20}, al_sym("uvst")), al_sym("plen"))
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(
            al_sym("+"),
            int64_t{1},
            sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("rend"), al_sym("rb")), int64_t{4})
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("in_p"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                  int64_t{1}
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
              al_sym("dst"),
              sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
            )
          ),
          sexp(
            al_sym("dp_b"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
              al_sym("doff")
            )
          ),
          sexp(
            al_sym("yp_b"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11}),
              sexp(al_sym("*"), sexp(al_sym("shl"), al_sym("slot"), int64_t{4}), al_sym("yst"))
            )
          ),
          sexp(
            al_sym("uv_b"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
          ),
          sexp(al_sym("v_off"), al_sym("i64"), sexp(al_sym("*"), int64_t{10}, al_sym("uvst"))),
          sexp(al_sym("use_avx"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("r"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
          sexp(al_sym("windows"), sexp(al_sym("progn"))),
          sexp(
            al_sym("aarch64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("use_avx"), int64_t{1})
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("use_avx"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("r"), al_sym("rend")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("dp_r"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("dp_b"),
                  sexp(al_sym("*"), al_sym("r"), sexp(al_sym("shl"), al_sym("rb"), int64_t{2}))
                )
              ),
              sexp(
                al_sym("yp_r"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("yp_b"), sexp(al_sym("*"), al_sym("r"), al_sym("yst")))
              ),
              sexp(al_sym("cy"), al_sym("i64"), sexp(al_sym("shr"), al_sym("r"), int64_t{1})),
              sexp(
                al_sym("u0p"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("uv_b"),
                  sexp(al_sym("*"), sexp(al_sym("+"), int64_t{1}, al_sym("cy")), al_sym("uvst"))
                )
              ),
              sexp(
                al_sym("dmode"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("nf"), int64_t{0}),
                  int64_t{3},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("r"), int64_t{1}), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym(">"), al_sym("r"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("htop"), int64_t{0})
                      ),
                      int64_t{2},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("<"), sexp(al_sym("+"), al_sym("r"), int64_t{1}), al_sym("rend")),
                        sexp(al_sym("!="), al_sym("hnext"), int64_t{0})
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("u1p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("dmode"), int64_t{1}),
                  sexp(al_sym("+"), al_sym("u0p"), al_sym("uvst")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("dmode"), int64_t{2}),
                    sexp(al_sym("-"), al_sym("u0p"), al_sym("uvst")),
                    al_sym("u0p")
                  )
                )
              ),
              sexp(al_sym("v0p"), al_sym("i64"), sexp(al_sym("+"), al_sym("u0p"), al_sym("v_off"))),
              sexp(al_sym("v1p"), al_sym("i64"), sexp(al_sym("+"), al_sym("u1p"), al_sym("v_off"))),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("use_avx"), int64_t{1}),
              sexp(
                al_sym("impl"),
                sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                sexp(al_sym("windows"), sexp(al_sym("progn"))),
                sexp(
                  al_sym("aarch64"),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("fbm"),
                        al_sym("i64"),
                        sexp(
                          al_sym("or"),
                          int64_t{10},
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("shl"), int64_t{15}, int64_t{4}),
                            sexp(
                              al_sym("or"),
                              int64_t{512},
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("shl"), al_sym("dmode"), int64_t{12}),
                                sexp(al_sym("shl"), al_sym("uvst"), int64_t{16})
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_color_hw",
                          al_sym("fbm"),
                          al_sym("dp_r"),
                          al_sym("yp_r"),
                          al_sym("u0p"),
                          al_sym("rb")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("fbm"),
                        al_sym("i64"),
                        sexp(
                          al_sym("or"),
                          int64_t{10},
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("shl"), int64_t{15}, int64_t{4}),
                            sexp(
                              al_sym("or"),
                              int64_t{512},
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("shl"), al_sym("dmode"), int64_t{12}),
                                sexp(al_sym("shl"), al_sym("uvst"), int64_t{16})
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_png_unfilter_hw",
                          al_sym("fbm"),
                          al_sym("dp_r"),
                          al_sym("yp_r"),
                          al_sym("u0p"),
                          al_sym("rb")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("done"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), sexp(al_sym("+"), al_sym("done"), int64_t{2}), al_sym("rb")),
                      sexp(al_sym("-"), al_sym("rb"), int64_t{2}),
                      al_sym("done")
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1r5_vp8_fancy_dir_sw",
                  al_sym("dp_r"),
                  al_sym("yp_r"),
                  al_sym("u0p"),
                  al_sym("u1p"),
                  al_sym("v0p"),
                  al_sym("v1p"),
                  al_sym("rb"),
                  int64_t{0},
                  int64_t{2},
                  al_sym("nf")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), sexp(al_sym("+"), al_sym("d2"), int64_t{2}), al_sym("rb")),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1r5_vp8_fancy_dir_sw",
                    al_sym("dp_r"),
                    al_sym("yp_r"),
                    al_sym("u0p"),
                    al_sym("u1p"),
                    al_sym("v0p"),
                    al_sym("v1p"),
                    al_sym("rb"),
                    sexp(al_sym("+"), al_sym("d2"), int64_t{2}),
                    al_sym("rb"),
                    al_sym("nf")
                  )
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1r5_vp8_fancy_dir_sw",
                al_sym("dp_r"),
                al_sym("yp_r"),
                al_sym("u0p"),
                al_sym("u1p"),
                al_sym("v0p"),
                al_sym("v1p"),
                al_sym("rb"),
                int64_t{0},
                al_sym("rb"),
                al_sym("nf")
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    )
  );
}

/// Direct 16-row 4:2:0 strip YCbCr->RGB24 helper (flt=10 bpp=11): ZERO pack-420-cpack copy!
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_color_strip420_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_color_strip420",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff"), al_sym("i64")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff"), al_sym("i64")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev"))),
        sexp(
          al_sym("dlen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
        ),
        sexp(
          al_sym("rlen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
        ),
        sexp(
          al_sym("plen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
        ),
        sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
        sexp(al_sym("r0"), al_sym("i64"), sexp(al_sym("and"), al_sym("roff"), int64_t{255})),
        sexp(
          al_sym("r1"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{8}), int64_t{255})
        ),
        sexp(
          al_sym("hprev"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{16}), int64_t{1})
        ),
        sexp(al_sym("pw_s"), al_sym("i64"), sexp(al_sym("shr"), al_sym("roff"), int64_t{24})),
        sexp(al_sym("cw_s"), al_sym("i64"), al_sym("poff")),
        sexp(al_sym("nr"), al_sym("i64"), sexp(al_sym("-"), al_sym("r1"), al_sym("r0")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("rb"), int64_t{1}),
          sexp(al_sym(">"), al_sym("rb"), int64_t{65536}),
          sexp(al_sym("<"), al_sym("pw_s"), al_sym("rb")),
          sexp(al_sym(">"), al_sym("pw_s"), int64_t{65536}),
          sexp(
            al_sym("<"),
            al_sym("cw_s"),
            sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("rb"), int64_t{1}), int64_t{1})
          ),
          sexp(al_sym(">"), al_sym("cw_s"), int64_t{32768}),
          sexp(al_sym("<"), al_sym("r0"), int64_t{0}),
          sexp(al_sym(">"), al_sym("r1"), int64_t{16}),
          sexp(al_sym("<"), al_sym("nr"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
          sexp(
            al_sym("u>"),
            sexp(al_sym("*"), al_sym("nr"), sexp(al_sym("*"), al_sym("rb"), int64_t{3})),
            sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))
          ),
          sexp(
            al_sym("u>"),
            sexp(
              al_sym("+"),
              sexp(al_sym("shl"), al_sym("pw_s"), int64_t{4}),
              sexp(al_sym("shl"), al_sym("cw_s"), int64_t{4})
            ),
            al_sym("rlen")
          ),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("hprev"), int64_t{0}),
            sexp(
              al_sym("u>"),
              sexp(al_sym("+"), al_sym("pw_s"), sexp(al_sym("shl"), al_sym("cw_s"), int64_t{1})),
              al_sym("plen")
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("nr"), int64_t{0}),
        sexp(al_sym("ret"), al_sym("dst"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(
            al_sym("+"),
            int64_t{1},
            sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("nr"), al_sym("rb")), int64_t{4})
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("in_p"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                  int64_t{1}
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
              al_sym("dst"),
              sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
            )
          ),
          sexp(
            al_sym("dp_b"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
              al_sym("doff")
            )
          ),
          sexp(
            al_sym("rp_b"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11})
          ),
          sexp(
            al_sym("cb_b"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("rp_b"), sexp(al_sym("shl"), al_sym("pw_s"), int64_t{4}))
          ),
          sexp(
            al_sym("cr_b"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("cb_b"), sexp(al_sym("shl"), al_sym("cw_s"), int64_t{3}))
          ),
          sexp(
            al_sym("pp_b"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
          ),
          sexp(al_sym("use_avx"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("r"), al_sym("i64"), al_sym("r0"))
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
          sexp(al_sym("windows"), sexp(al_sym("progn"))),
          sexp(
            al_sym("aarch64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("use_avx"), int64_t{1})
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("use_avx"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("r"), al_sym("r1")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("dp_r"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("dp_b"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("-"), al_sym("r"), al_sym("r0")),
                    sexp(al_sym("*"), al_sym("rb"), int64_t{3})
                  )
                )
              ),
              sexp(
                al_sym("yp_r"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("rp_b"), sexp(al_sym("*"), al_sym("r"), al_sym("pw_s")))
              ),
              sexp(al_sym("cy"), al_sym("i64"), sexp(al_sym("shr"), al_sym("r"), int64_t{1})),
              sexp(
                al_sym("cb0p"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("cb_b"), sexp(al_sym("*"), al_sym("cy"), al_sym("cw_s")))
              ),
              sexp(
                al_sym("cr0p"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("cr_b"), sexp(al_sym("*"), al_sym("cy"), al_sym("cw_s")))
              ),
              sexp(
                al_sym("is_r0p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("hprev"), int64_t{0})
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("dmode"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("is_r0p"), int64_t{0}),
                  int64_t{3},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("r"), int64_t{1}), int64_t{0}),
                    sexp(al_sym("if"), sexp(al_sym(">"), al_sym("r"), int64_t{0}), int64_t{2}, int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), sexp(al_sym("+"), al_sym("r"), int64_t{1}), al_sym("r1")),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("cb1p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("is_r0p"), int64_t{1}),
                  sexp(al_sym("+"), al_sym("pp_b"), al_sym("pw_s")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("dmode"), int64_t{1}),
                    sexp(al_sym("+"), al_sym("cb0p"), al_sym("cw_s")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("dmode"), int64_t{2}),
                      sexp(al_sym("-"), al_sym("cb0p"), al_sym("cw_s")),
                      al_sym("cb0p")
                    )
                  )
                )
              ),
              sexp(
                al_sym("cr1p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("is_r0p"), int64_t{1}),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("pp_b"), al_sym("pw_s")), al_sym("cw_s")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("dmode"), int64_t{1}),
                    sexp(al_sym("+"), al_sym("cr0p"), al_sym("cw_s")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("dmode"), int64_t{2}),
                      sexp(al_sym("-"), al_sym("cr0p"), al_sym("cw_s")),
                      al_sym("cr0p")
                    )
                  )
                )
              ),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("use_avx"), int64_t{1}),
                sexp(al_sym("<"), al_sym("dmode"), int64_t{3})
              ),
              sexp(
                al_sym("impl"),
                sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                sexp(al_sym("windows"), sexp(al_sym("progn"))),
                sexp(
                  al_sym("aarch64"),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("fbm"),
                        al_sym("i64"),
                        sexp(
                          al_sym("or"),
                          int64_t{10},
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("shl"), int64_t{11}, int64_t{4}),
                            sexp(
                              al_sym("or"),
                              int64_t{512},
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("shl"), al_sym("dmode"), int64_t{12}),
                                sexp(al_sym("shl"), al_sym("cw_s"), int64_t{16})
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_color_hw",
                          al_sym("fbm"),
                          al_sym("dp_r"),
                          al_sym("yp_r"),
                          al_sym("cb0p"),
                          al_sym("rb")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("fbm"),
                        al_sym("i64"),
                        sexp(
                          al_sym("or"),
                          int64_t{10},
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("shl"), int64_t{11}, int64_t{4}),
                            sexp(
                              al_sym("or"),
                              int64_t{512},
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("shl"), al_sym("dmode"), int64_t{12}),
                                sexp(al_sym("shl"), al_sym("cw_s"), int64_t{16})
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_png_unfilter_hw",
                          al_sym("fbm"),
                          al_sym("dp_r"),
                          al_sym("yp_r"),
                          al_sym("cb0p"),
                          al_sym("rb")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("done"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), sexp(al_sym("+"), al_sym("done"), int64_t{2}), al_sym("rb")),
                      sexp(al_sym("-"), al_sym("rb"), int64_t{2}),
                      al_sym("done")
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1r5_color420_dir_sw",
                  al_sym("dp_r"),
                  al_sym("yp_r"),
                  al_sym("cb0p"),
                  al_sym("cb1p"),
                  al_sym("cr0p"),
                  al_sym("cr1p"),
                  al_sym("rb"),
                  int64_t{0},
                  int64_t{2}
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), sexp(al_sym("+"), al_sym("d2"), int64_t{2}), al_sym("rb")),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1r5_color420_dir_sw",
                    al_sym("dp_r"),
                    al_sym("yp_r"),
                    al_sym("cb0p"),
                    al_sym("cb1p"),
                    al_sym("cr0p"),
                    al_sym("cr1p"),
                    al_sym("rb"),
                    sexp(al_sym("+"), al_sym("d2"), int64_t{2}),
                    al_sym("rb")
                  )
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1r5_color420_dir_sw",
                al_sym("dp_r"),
                al_sym("yp_r"),
                al_sym("cb0p"),
                al_sym("cb1p"),
                al_sym("cr0p"),
                al_sym("cr1p"),
                al_sym("rb"),
                int64_t{0},
                al_sym("rb")
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    )
  );
}

/// Direct 16-row RGB24->Y420 strip helper (flt=11 bpp=11): ZERO temp alloc, ZERO u8-vec-copy!
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_color_strip_rgb420_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_color_strip_rgb420",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("pw_s"), al_sym("i64")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff"), al_sym("i64")),
      sexp(al_sym("row_b"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(
          al_sym("dlen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
        ),
        sexp(
          al_sym("rlen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
        ),
        sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("rb"), int64_t{8}),
          sexp(al_sym(">"), al_sym("rb"), int64_t{65536}),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rb"), int64_t{7}), int64_t{0}),
          sexp(al_sym("!="), al_sym("pw_s"), al_sym("rb")),
          sexp(al_sym("<"), al_sym("row_b"), sexp(al_sym("*"), al_sym("rb"), int64_t{3})),
          sexp(al_sym(">"), al_sym("row_b"), int64_t{262144}),
          sexp(al_sym("u>"), sexp(al_sym("*"), al_sym("pw_s"), int64_t{24}), al_sym("dlen")),
          sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
          sexp(
            al_sym("u>"),
            sexp(al_sym("*"), int64_t{16}, al_sym("row_b")),
            sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(
            al_sym("+"),
            int64_t{1},
            sexp(al_sym("shr"), sexp(al_sym("*"), int64_t{16}, al_sym("rb")), int64_t{4})
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("in_p"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                  int64_t{1}
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
              al_sym("dst"),
              sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
            )
          ),
          sexp(
            al_sym("dp_b"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
          ),
          sexp(
            al_sym("rp_b"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11}),
              al_sym("roff")
            )
          ),
          sexp(al_sym("cw_s"), al_sym("i64"), sexp(al_sym("shr"), al_sym("pw_s"), int64_t{1})),
          sexp(al_sym("use_avx"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("cr"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
          sexp(al_sym("windows"), sexp(al_sym("progn"))),
          sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("use_avx"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("cr"), int64_t{8}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("y0p"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("dp_b"),
                  sexp(al_sym("*"), sexp(al_sym("shl"), al_sym("cr"), int64_t{1}), al_sym("pw_s"))
                )
              ),
              sexp(
                al_sym("s0p"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("rp_b"),
                  sexp(al_sym("*"), sexp(al_sym("shl"), al_sym("cr"), int64_t{1}), al_sym("row_b"))
                )
              ),
              sexp(al_sym("s1p"), al_sym("i64"), sexp(al_sym("+"), al_sym("s0p"), al_sym("row_b"))),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("use_avx"), int64_t{1}),
              sexp(
                al_sym("impl"),
                sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                sexp(al_sym("windows"), sexp(al_sym("progn"))),
                sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("fbm"),
                        al_sym("i64"),
                        sexp(
                          al_sym("or"),
                          int64_t{11},
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("shl"), int64_t{11}, int64_t{4}),
                            sexp(
                              al_sym("or"),
                              int64_t{512},
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("shl"), al_sym("cr"), int64_t{12}),
                                sexp(al_sym("shl"), al_sym("pw_s"), int64_t{16})
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_png_unfilter_hw",
                          al_sym("fbm"),
                          al_sym("y0p"),
                          al_sym("s0p"),
                          al_sym("s1p"),
                          al_sym("rb")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("done"), al_sym("rb")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("y1p"), al_sym("i64"), sexp(al_sym("+"), al_sym("y0p"), al_sym("pw_s"))),
                  sexp(
                    al_sym("cbp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), al_sym("dp_b"), sexp(al_sym("shl"), al_sym("pw_s"), int64_t{4})),
                      sexp(al_sym("*"), al_sym("cr"), al_sym("cw_s"))
                    )
                  ),
                  sexp(
                    al_sym("crp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("cbp"), sexp(al_sym("shl"), al_sym("pw_s"), int64_t{2}))
                  ),
                  sexp(al_sym("x"), al_sym("i64"), al_sym("done"))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("x"), al_sym("rb")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("so0"), al_sym("i64"), sexp(al_sym("*"), al_sym("x"), int64_t{3})),
                      sexp(al_sym("so1"), al_sym("i64"), sexp(al_sym("+"), al_sym("so0"), int64_t{3})),
                      sexp(
                        al_sym("r00"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s0p")),
                            al_sym("so0")
                          )
                        )
                      ),
                      sexp(
                        al_sym("g00"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s0p")),
                            sexp(al_sym("+"), al_sym("so0"), int64_t{1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("b00"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s0p")),
                            sexp(al_sym("+"), al_sym("so0"), int64_t{2})
                          )
                        )
                      ),
                      sexp(
                        al_sym("r01"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s0p")),
                            al_sym("so1")
                          )
                        )
                      ),
                      sexp(
                        al_sym("g01"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s0p")),
                            sexp(al_sym("+"), al_sym("so1"), int64_t{1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("b01"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s0p")),
                            sexp(al_sym("+"), al_sym("so1"), int64_t{2})
                          )
                        )
                      ),
                      sexp(
                        al_sym("r10"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s1p")),
                            al_sym("so0")
                          )
                        )
                      ),
                      sexp(
                        al_sym("g10"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s1p")),
                            sexp(al_sym("+"), al_sym("so0"), int64_t{1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("b10"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s1p")),
                            sexp(al_sym("+"), al_sym("so0"), int64_t{2})
                          )
                        )
                      ),
                      sexp(
                        al_sym("r11"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s1p")),
                            al_sym("so1")
                          )
                        )
                      ),
                      sexp(
                        al_sym("g11"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s1p")),
                            sexp(al_sym("+"), al_sym("so1"), int64_t{1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("b11"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("s1p")),
                            sexp(al_sym("+"), al_sym("so1"), int64_t{2})
                          )
                        )
                      ),
                      sexp(
                        al_sym("cb00"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("*"), int64_t{-11059}, al_sym("r00")),
                                sexp(al_sym("*"), int64_t{-21709}, al_sym("g00"))
                              ),
                              sexp(al_sym("shl"), al_sym("b00"), int64_t{15})
                            ),
                            int64_t{8421375}
                          ),
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("cb01"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("*"), int64_t{-11059}, al_sym("r01")),
                                sexp(al_sym("*"), int64_t{-21709}, al_sym("g01"))
                              ),
                              sexp(al_sym("shl"), al_sym("b01"), int64_t{15})
                            ),
                            int64_t{8421375}
                          ),
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("cb10"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("*"), int64_t{-11059}, al_sym("r10")),
                                sexp(al_sym("*"), int64_t{-21709}, al_sym("g10"))
                              ),
                              sexp(al_sym("shl"), al_sym("b10"), int64_t{15})
                            ),
                            int64_t{8421375}
                          ),
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("cb11"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("*"), int64_t{-11059}, al_sym("r11")),
                                sexp(al_sym("*"), int64_t{-21709}, al_sym("g11"))
                              ),
                              sexp(al_sym("shl"), al_sym("b11"), int64_t{15})
                            ),
                            int64_t{8421375}
                          ),
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("cr00"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("shl"), al_sym("r00"), int64_t{15}),
                                sexp(al_sym("*"), int64_t{-27439}, al_sym("g00"))
                              ),
                              sexp(al_sym("*"), int64_t{-5329}, al_sym("b00"))
                            ),
                            int64_t{8421375}
                          ),
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("cr01"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("shl"), al_sym("r01"), int64_t{15}),
                                sexp(al_sym("*"), int64_t{-27439}, al_sym("g01"))
                              ),
                              sexp(al_sym("*"), int64_t{-5329}, al_sym("b01"))
                            ),
                            int64_t{8421375}
                          ),
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("cr10"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("shl"), al_sym("r10"), int64_t{15}),
                                sexp(al_sym("*"), int64_t{-27439}, al_sym("g10"))
                              ),
                              sexp(al_sym("*"), int64_t{-5329}, al_sym("b10"))
                            ),
                            int64_t{8421375}
                          ),
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("cr11"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("shl"), al_sym("r11"), int64_t{15}),
                                sexp(al_sym("*"), int64_t{-27439}, al_sym("g11"))
                              ),
                              sexp(al_sym("*"), int64_t{-5329}, al_sym("b11"))
                            ),
                            int64_t{8421375}
                          ),
                          int64_t{16}
                        )
                      ),
                      sexp(al_sym("cx"), al_sym("i64"), sexp(al_sym("shr"), al_sym("x"), int64_t{1})),
                      sexp(
                        al_sym("bias"),
                        al_sym("i64"),
                        sexp(al_sym("+"), int64_t{1}, sexp(al_sym("and"), al_sym("cx"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("y0p")),
                      al_sym("x"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i8"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("*"), int64_t{19595}, al_sym("r00")),
                                sexp(al_sym("*"), int64_t{38470}, al_sym("g00"))
                              ),
                              sexp(al_sym("*"), int64_t{7471}, al_sym("b00"))
                            ),
                            int64_t{32768}
                          ),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("y0p")),
                      sexp(al_sym("+"), al_sym("x"), int64_t{1}),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i8"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("*"), int64_t{19595}, al_sym("r01")),
                                sexp(al_sym("*"), int64_t{38470}, al_sym("g01"))
                              ),
                              sexp(al_sym("*"), int64_t{7471}, al_sym("b01"))
                            ),
                            int64_t{32768}
                          ),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("y1p")),
                      al_sym("x"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i8"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("*"), int64_t{19595}, al_sym("r10")),
                                sexp(al_sym("*"), int64_t{38470}, al_sym("g10"))
                              ),
                              sexp(al_sym("*"), int64_t{7471}, al_sym("b10"))
                            ),
                            int64_t{32768}
                          ),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("y1p")),
                      sexp(al_sym("+"), al_sym("x"), int64_t{1}),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i8"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("*"), int64_t{19595}, al_sym("r11")),
                                sexp(al_sym("*"), int64_t{38470}, al_sym("g11"))
                              ),
                              sexp(al_sym("*"), int64_t{7471}, al_sym("b11"))
                            ),
                            int64_t{32768}
                          ),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("cbp")),
                      al_sym("cx"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i8"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("cb00"), al_sym("cb01")), al_sym("cb10")),
                              al_sym("cb11")
                            ),
                            al_sym("bias")
                          ),
                          int64_t{2}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("crp")),
                      al_sym("cx"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i8"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("cr00"), al_sym("cr01")), al_sym("cr10")),
                              al_sym("cr11")
                            ),
                            al_sym("bias")
                          ),
                          int64_t{2}
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("+"), al_sym("x"), int64_t{2}))
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("cr"), sexp(al_sym("+"), al_sym("cr"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    )
  );
}

/// Direct checked strip color entrypoints (each tree-shakes independently per codec).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_color_strip_ext_routine(auto rname, auto target, auto want_flt, auto want_bpp, auto pass_prev_p) {
  return al_quasiquote(sexp(
    al_sym("routine"),
    al_unquote(rname),
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("rw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("flt_v")),
              sexp(al_sym("val->i64"), al_sym("bpp_v"))
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("roff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("poff_v")),
                  sexp(al_sym("val->i64"), al_sym("rb_v"))
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3}),
            al_unquote(want_flt)
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3}),
            al_unquote(want_bpp)
          )
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      al_unquote([&]() -> AlVal {
        if (al_truthy(pass_prev_p)) {
          return al_quasiquote(sexp(
            al_sym("tailcall"),
            al_unquote(target),
            al_sym("dst"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3}),
            al_sym("raw"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3}),
            al_sym("prev"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3}),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3}),
            al_sym("affine")
          ));
        } else {
          return al_quasiquote(sexp(
            al_sym("tailcall"),
            al_unquote(target),
            al_sym("dst"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3}),
            al_sym("raw"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3}),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3}),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3}),
            al_sym("affine")
          ));
        }
      }())
    )
  ));
}

/// Checked row-only extended color kernel (flt 9/10/11, bpp 3/4/5; zero references to strip420/vp8_fancy/rgb420).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_color_row_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_color_row_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("rw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("flt_v")),
              sexp(al_sym("val->i64"), al_sym("bpp_v"))
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("roff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("poff_v")),
                  sexp(al_sym("val->i64"), al_sym("rb_v"))
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("flt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3})
          ),
          sexp(
            al_sym("bpp"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
          ),
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("roff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
          ),
          sexp(
            al_sym("poff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
          ),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("rlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("rb"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
            sexp(al_sym("u>"), al_sym("poff"), al_sym("plen"))
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("dreq"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("rreq"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("preq"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("flt"), int64_t{9}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("bpp"), int64_t{3}),
                  sexp(al_sym("!="), al_sym("bpp"), int64_t{4}),
                  sexp(al_sym("!="), al_sym("bpp"), int64_t{5})
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("db"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("bpp"), int64_t{3}),
                      int64_t{3},
                      int64_t{4}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("u>"),
                      al_sym("rb"),
                      sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), al_sym("db"))
                    ),
                    sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))),
                    sexp(
                      al_sym("u>"),
                      al_sym("rb"),
                      sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")), int64_t{1})
                    )
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(al_sym("set!"), al_sym("dreq"), sexp(al_sym("*"), al_sym("rb"), al_sym("db"))),
                sexp(al_sym("set!"), al_sym("rreq"), al_sym("rb")),
                sexp(al_sym("set!"), al_sym("preq"), sexp(al_sym("shl"), al_sym("rb"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("flt"), int64_t{10}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("bpp"), int64_t{3}),
                    sexp(al_sym("!="), al_sym("bpp"), int64_t{4}),
                    sexp(al_sym("!="), al_sym("bpp"), int64_t{5})
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("cw"),
                      al_sym("i64"),
                      sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("rb"), int64_t{1}), int64_t{1})
                    ),
                    sexp(
                      al_sym("db"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("bpp"), int64_t{3}),
                        int64_t{3},
                        int64_t{4}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("u>"),
                        al_sym("rb"),
                        sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), al_sym("db"))
                      ),
                      sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))),
                      sexp(
                        al_sym("u>"),
                        al_sym("cw"),
                        sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")), int64_t{2})
                      )
                    ),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  ),
                  sexp(al_sym("set!"), al_sym("dreq"), sexp(al_sym("*"), al_sym("rb"), al_sym("db"))),
                  sexp(al_sym("set!"), al_sym("rreq"), al_sym("rb")),
                  sexp(al_sym("set!"), al_sym("preq"), sexp(al_sym("shl"), al_sym("cw"), int64_t{2}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{11}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("bpp"), int64_t{3}),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("shr"), al_sym("rb"), int64_t{1}))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("u>"),
                          al_sym("rb"),
                          sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff")), int64_t{3})
                        ),
                        sexp(
                          al_sym("u>"),
                          al_sym("rb"),
                          sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")), int64_t{3})
                        ),
                        sexp(
                          al_sym("u>"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("shl"), al_sym("rb"), int64_t{1}),
                            sexp(al_sym("shl"), al_sym("w2"), int64_t{1})
                          ),
                          sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))
                        )
                      ),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("dreq"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("shl"), al_sym("rb"), int64_t{1}),
                        sexp(al_sym("shl"), al_sym("w2"), int64_t{1})
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("rreq"), sexp(al_sym("*"), al_sym("rb"), int64_t{3})),
                    sexp(al_sym("set!"), al_sym("preq"), sexp(al_sym("*"), al_sym("rb"), int64_t{3}))
                  )
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("dst"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("rb"), int64_t{4}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("r_ov"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("rw")),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<"), al_sym("roff"), al_sym("doff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("roff")), al_sym("rreq"))
                      ),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<="), al_sym("doff"), al_sym("roff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("roff"), al_sym("doff")), al_sym("dreq"))
                      )
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("p_ov"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("pw")),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<"), al_sym("poff"), al_sym("doff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("poff")), al_sym("preq"))
                      ),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<="), al_sym("doff"), al_sym("poff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("poff"), al_sym("doff")), al_sym("dreq"))
                      )
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("r_ov"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("p_ov"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst"),
                  sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                  al_sym("doff")
                )
              ),
              sexp(
                al_sym("rp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11}),
                  al_sym("roff")
                )
              ),
              sexp(
                al_sym("pp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11}),
                  al_sym("poff")
                )
              ),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("impl"),
              sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
              sexp(al_sym("windows"), sexp(al_sym("progn"))),
              sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("fbm"),
                          al_sym("i64"),
                          sexp(
                            al_sym("or"),
                            al_sym("flt"),
                            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("bpp"), int64_t{4}), int64_t{512})
                          )
                        ),
                        sexp(
                          al_sym("hd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_r5_png_unfilter_hw",
                            al_sym("fbm"),
                            al_sym("dp"),
                            al_sym("rp"),
                            al_sym("pp"),
                            al_sym("rb")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{10}),
                sexp(al_sym(">"), al_sym("done"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), sexp(al_sym("+"), al_sym("done"), int64_t{2}), al_sym("rb")),
                      sexp(al_sym("-"), al_sym("rb"), int64_t{2}),
                      al_sym("done")
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1r5_color_sw",
                  al_sym("flt"),
                  al_sym("bpp"),
                  al_sym("dp"),
                  al_sym("rp"),
                  al_sym("pp"),
                  al_sym("rb"),
                  int64_t{0},
                  int64_t{2}
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), sexp(al_sym("+"), al_sym("d2"), int64_t{2}), al_sym("rb")),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1r5_color_sw",
                    al_sym("flt"),
                    al_sym("bpp"),
                    al_sym("dp"),
                    al_sym("rp"),
                    al_sym("pp"),
                    al_sym("rb"),
                    sexp(al_sym("+"), al_sym("d2"), int64_t{2}),
                    al_sym("rb")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("done"), al_sym("rb")),
                sexp(
                  al_sym("call-void"),
                  "rt_w1r5_color_sw",
                  al_sym("flt"),
                  al_sym("bpp"),
                  al_sym("dp"),
                  al_sym("rp"),
                  al_sym("pp"),
                  al_sym("rb"),
                  al_sym("done"),
                  al_sym("rb")
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// General color dispatcher (routes strip modes to their specialized *_ext routines, else color_row_ext).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_color_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_color_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{80}),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{88})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_color_strip420_ext",
        al_sym("flt_v"),
        al_sym("bpp_v"),
        al_sym("dst"),
        al_sym("doff_v"),
        al_sym("raw"),
        al_sym("roff_v"),
        al_sym("prev"),
        al_sym("poff_v"),
        al_sym("rb_v"),
        al_sym("affine")
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{80}),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{120})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_vp8_fancy_strip_ext",
        al_sym("flt_v"),
        al_sym("bpp_v"),
        al_sym("dst"),
        al_sym("doff_v"),
        al_sym("raw"),
        al_sym("roff_v"),
        al_sym("prev"),
        al_sym("poff_v"),
        al_sym("rb_v"),
        al_sym("affine")
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{88}),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{88})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_color_strip_rgb420_ext",
        al_sym("flt_v"),
        al_sym("bpp_v"),
        al_sym("dst"),
        al_sym("doff_v"),
        al_sym("raw"),
        al_sym("roff_v"),
        al_sym("prev"),
        al_sym("poff_v"),
        al_sym("rb_v"),
        al_sym("affine")
      )
    ),
    sexp(
      al_sym("tailcall"),
      "rt_w1r5_color_row_ext",
      al_sym("flt_v"),
      al_sym("bpp_v"),
      al_sym("dst"),
      al_sym("doff_v"),
      al_sym("raw"),
      al_sym("roff_v"),
      al_sym("prev"),
      al_sym("poff_v"),
      al_sym("rb_v"),
      al_sym("affine")
    )
  );
}

/// Checked DEFLATE fast-inflate entrypoint (flt 13): validates bounds/aliasing, clamps lim_bits/olen_lim, and calls HW.
/// State layout at dst[out_cap..out_cap+40): five i64 words [bp, olen, lim_bits, olen_lim, ran_hw].
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_inflate_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_inflate_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rtg"), al_sym("i64"), sexp(al_sym("and"), al_sym("rw"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("rtg"), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_err_type_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("flt_v")),
                sexp(al_sym("val->i64"), al_sym("bpp_v"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("doff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("roff_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("poff_v")),
                    sexp(al_sym("val->i64"), al_sym("rb_v"))
                  )
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("bpp"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
            ),
            sexp(
              al_sym("ocap"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
            ),
            sexp(
              al_sym("send"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
            ),
            sexp(
              al_sym("poff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
            ),
            sexp(
              al_sym("rb"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
            ),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
            ),
            sexp(
              al_sym("plen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
            ),
            sexp(
              al_sym("rlen"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{6}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
              )
            ),
            sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("bpp"), int64_t{0}),
              sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("ocap"), al_sym("dlen")),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dlen"), al_sym("ocap")), int64_t{40}),
              sexp(al_sym("u>"), al_sym("send"), al_sym("rlen")),
              sexp(al_sym("u>"), al_sym("poff"), al_sym("plen")),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")), int64_t{16384})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("ocap"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
                      sexp(al_sym("!="), al_sym("dw"), al_sym("rw"))
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst"),
                  sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
              ),
              sexp(
                al_sym("rp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("val->i64"), al_sym("raw")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                    int64_t{14},
                    int64_t{11}
                  )
                )
              ),
              sexp(
                al_sym("pp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11}),
                  al_sym("poff")
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              sexp(al_sym("+"), al_sym("ocap"), int64_t{32}),
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("send"), int64_t{8}),
                sexp(al_sym(">="), al_sym("ocap"), int64_t{288})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("bp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      al_sym("ocap")
                    )
                  ),
                  sexp(
                    al_sym("olen"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("ocap"), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("lb0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("ocap"), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("ol0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("ocap"), int64_t{24})
                    )
                  ),
                  sexp(
                    al_sym("mlb"),
                    al_sym("i64"),
                    sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("send"), int64_t{8}), int64_t{3})
                  ),
                  sexp(al_sym("mol"), al_sym("i64"), sexp(al_sym("-"), al_sym("ocap"), int64_t{288})),
                  sexp(
                    al_sym("lb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("lb0"), al_sym("mlb")),
                      al_sym("mlb"),
                      al_sym("lb0")
                    )
                  ),
                  sexp(
                    al_sym("ol"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("ol0"), al_sym("mol")),
                      al_sym("mol"),
                      al_sym("ol0")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("bp"), int64_t{0}),
                    sexp(al_sym(">="), al_sym("olen"), int64_t{0}),
                    sexp(al_sym(">="), al_sym("lb"), int64_t{0}),
                    sexp(al_sym(">="), al_sym("ol"), int64_t{0}),
                    sexp(al_sym("<="), al_sym("bp"), al_sym("lb")),
                    sexp(al_sym("<="), al_sym("olen"), al_sym("ol"))
                  ),
                  sexp(
                    al_sym("impl"),
                    sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                    sexp(al_sym("windows"), sexp(al_sym("progn"))),
                    sexp(
                      al_sym("aarch64"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("dp")),
                            sexp(al_sym("+"), al_sym("ocap"), int64_t{16}),
                            al_sym("lb")
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("dp")),
                            sexp(al_sym("+"), al_sym("ocap"), int64_t{24}),
                            al_sym("ol")
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("hd"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("call"),
                                  "rt_r5_inflate_hw",
                                  int64_t{13},
                                  al_sym("dp"),
                                  al_sym("rp"),
                                  al_sym("pp"),
                                  al_sym("ocap")
                                )
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("dp")),
                              sexp(al_sym("+"), al_sym("ocap"), int64_t{32}),
                              al_sym("hd")
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("portable"),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("dp")),
                              sexp(al_sym("+"), al_sym("ocap"), int64_t{16}),
                              al_sym("lb")
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("dp")),
                              sexp(al_sym("+"), al_sym("ocap"), int64_t{24}),
                              al_sym("ol")
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("hd"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_r5_png_unfilter_hw",
                                    int64_t{13},
                                    al_sym("dp"),
                                    al_sym("rp"),
                                    al_sym("pp"),
                                    al_sym("ocap")
                                  )
                                )
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("dp")),
                                sexp(al_sym("+"), al_sym("ocap"), int64_t{32}),
                                al_sym("hd")
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Checked JPEG SWAR token bitstream emitter entrypoint (flt 14): emits toks[soff..soff+n) via 4 KiB htab into out.
/// Writes emitted token count to out[56..59] (0 when HW unavailable or buffer needs growth); preserves all invariants.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_jpeg_emit_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_jpeg_emit_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rtg"), al_sym("i64"), sexp(al_sym("and"), al_sym("rw"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{184}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_err_type_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("flt_v")),
                sexp(al_sym("val->i64"), al_sym("bpp_v"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("doff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("roff_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("poff_v")),
                    sexp(al_sym("val->i64"), al_sym("rb_v"))
                  )
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("bpp"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
            ),
            sexp(
              al_sym("doff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
            ),
            sexp(
              al_sym("roff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
            ),
            sexp(
              al_sym("poff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
            ),
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
            ),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
            ),
            sexp(
              al_sym("rlen"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{248}
                ),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3}),
                  int64_t{2}
                ),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
              )
            ),
            sexp(
              al_sym("plen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
            ),
            sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("bpp"), int64_t{0}),
              sexp(al_sym("!="), al_sym("doff"), int64_t{0}),
              sexp(al_sym("<"), al_sym("dlen"), int64_t{64}),
              sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
              sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))),
              sexp(al_sym("u>"), al_sym("poff"), al_sym("plen")),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")), int64_t{4096})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("cnt"), int64_t{4}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                    sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst"),
                  sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
              ),
              sexp(
                al_sym("rp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11}),
                  sexp(al_sym("shl"), al_sym("roff"), int64_t{2})
                )
              ),
              sexp(
                al_sym("pp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11}),
                  al_sym("poff")
                )
              ),
              sexp(
                al_sym("pos"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{0})
                )
              ),
              sexp(
                al_sym("cap"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{4})
                )
              ),
              sexp(
                al_sym("bc"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{20})
                )
              ),
              sexp(
                al_sym("err"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{24})
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              int64_t{56},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("hok"), al_sym("i64"), int64_t{1}),
                sexp(al_sym("hi"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("hi"), int64_t{1024}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("u>"),
                    sexp(
                      al_sym("shr"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("shl"), al_sym("hi"), int64_t{2})
                        )
                      ),
                      int64_t{16}
                    ),
                    int64_t{16}
                  ),
                  sexp(al_sym("set!"), al_sym("hok"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("hi"), sexp(al_sym("+"), al_sym("hi"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("hok"), int64_t{1}),
                  sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("err"), int64_t{0}),
                  sexp(al_sym("<="), al_sym("cap"), al_sym("dlen")),
                  sexp(al_sym(">="), al_sym("pos"), int64_t{64}),
                  sexp(al_sym("<="), al_sym("pos"), al_sym("cap")),
                  sexp(al_sym(">="), sexp(al_sym("-"), al_sym("cap"), al_sym("pos")), int64_t{16}),
                  sexp(al_sym("<="), al_sym("bc"), int64_t{31})
                ),
                sexp(
                  al_sym("impl"),
                  sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                  sexp(al_sym("windows"), sexp(al_sym("progn"))),
                  sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                        sexp(
                          al_sym("call-void"),
                          "rt_r5_png_unfilter_hw",
                          int64_t{14},
                          al_sym("dp"),
                          al_sym("rp"),
                          al_sym("pp"),
                          al_sym("cnt")
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Checked fused 1-pass MCU-row AVX2 FDCT + Quant + Direct Huffman encoder entrypoint (flt 15).
/// mode (bpp): 0=Gray8 (n 8x8 blocks), 1=Y420 (n MCUs = 6*n blocks). Validates all quant/zz tables once per row.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_jpeg_enc_row_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_jpeg_enc_row_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw_v"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rtag"), al_sym("i64"), sexp(al_sym("and"), al_sym("rw"), int64_t{7})),
          sexp(
            al_sym("rstr"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("rtag"), int64_t{2}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-2}),
                    int64_t{248}
                  ),
                  int64_t{16}
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("rstr"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("rtag"), int64_t{5}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("rw"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw_v"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("pw_v")),
                  int64_t{-5}
                ),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw_v"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("flt_v")),
                sexp(al_sym("val->i64"), al_sym("bpp_v"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("doff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("roff_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("poff_v")),
                    sexp(al_sym("val->i64"), al_sym("rb_v"))
                  )
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("mode"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
            ),
            sexp(
              al_sym("stride"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
            ),
            sexp(
              al_sym("roff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
            ),
            sexp(
              al_sym("poff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
            ),
            sexp(
              al_sym("nmcu"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
            ),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
            ),
            sexp(
              al_sym("rlen"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rstr"), int64_t{0}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{6}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
              )
            ),
            sexp(
              al_sym("plen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pw_v")),
                int64_t{3}
              )
            ),
            sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("mode"), int64_t{0}),
                sexp(al_sym("!="), al_sym("mode"), int64_t{1}),
                sexp(al_sym("!="), al_sym("mode"), int64_t{4}),
                sexp(al_sym("!="), al_sym("mode"), int64_t{5}),
                sexp(al_sym("!="), al_sym("mode"), int64_t{11}),
                sexp(al_sym("!="), al_sym("mode"), int64_t{15})
              ),
              sexp(al_sym("<"), al_sym("dlen"), int64_t{64}),
              sexp(al_sym("<"), al_sym("nmcu"), int64_t{0}),
              sexp(al_sym("<"), al_sym("stride"), int64_t{8}),
              sexp(al_sym(">"), al_sym("stride"), int64_t{1048576}),
              sexp(al_sym("<"), al_sym("roff"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
              sexp(al_sym("<"), al_sym("poff"), int64_t{0}),
              sexp(al_sym(">"), al_sym("poff"), int64_t{4096}),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("poff"), int64_t{0}),
                sexp(al_sym("!="), al_sym("mode"), int64_t{0}),
                sexp(al_sym("!="), al_sym("mode"), int64_t{11})
              ),
              sexp(al_sym("<"), al_sym("plen"), int64_t{6144})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nrows"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("poff"), int64_t{0}),
                  al_sym("poff"),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{8}), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u>"), al_sym("nmcu"), sexp(al_sym("udiv"), al_sym("stride"), int64_t{48})),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("-"), al_sym("rlen"), al_sym("roff")),
                    sexp(al_sym("*"), al_sym("nrows"), sexp(al_sym("shl"), al_sym("stride"), int64_t{4}))
                  )
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mode"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u>"), al_sym("nmcu"), sexp(al_sym("shr"), al_sym("stride"), int64_t{3})),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("-"), al_sym("rlen"), al_sym("roff")),
                      sexp(al_sym("*"), al_sym("nrows"), sexp(al_sym("shl"), al_sym("stride"), int64_t{3}))
                    )
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("stride"), int64_t{1}), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("nmcu"), sexp(al_sym("shr"), al_sym("stride"), int64_t{4})),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("-"), al_sym("rlen"), al_sym("roff")),
                      sexp(al_sym("*"), al_sym("stride"), int64_t{24})
                    )
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(
                  al_sym("+"),
                  int64_t{1},
                  sexp(
                    al_sym("*"),
                    al_sym("nrows"),
                    sexp(
                      al_sym("*"),
                      al_sym("nmcu"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{1}), int64_t{0}),
                        int64_t{12},
                        int64_t{2}
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("in_p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                      sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                      sexp(al_sym("!="), al_sym("dw"), al_sym("pw_v")),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                        int64_t{1}
                      )
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("out"),
                  al_sym("val"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                    al_sym("dst"),
                    sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                  )
                ),
                sexp(
                  al_sym("dp"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
                ),
                sexp(
                  al_sym("rp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("val->i64"), al_sym("raw")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("rstr"), int64_t{0}),
                        int64_t{14},
                        int64_t{11}
                      )
                    ),
                    al_sym("roff")
                  )
                ),
                sexp(
                  al_sym("pp"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
                ),
                sexp(
                  al_sym("pos"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("cap"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("bc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{20})
                  )
                ),
                sexp(
                  al_sym("err"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{24})
                  )
                ),
                sexp(
                  al_sym("is_opt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{4}), int64_t{0}),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("min_pos"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("is_opt"), int64_t{0}),
                    int64_t{4160},
                    int64_t{64}
                  )
                ),
                sexp(
                  al_sym("min_rsv"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("is_opt"), int64_t{0}),
                    int64_t{1600},
                    int64_t{3072}
                  )
                ),
                sexp(
                  al_sym("row_step"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{8}), int64_t{0}),
                    sexp(al_sym("shl"), al_sym("stride"), int64_t{4}),
                    sexp(al_sym("shl"), al_sym("stride"), int64_t{3})
                  )
                ),
                sexp(al_sym("ok"), al_sym("i64"), int64_t{1}),
                sexp(al_sym("k"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                int64_t{56},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                int64_t{60},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("k"), int64_t{64}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("zz"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("+"), int64_t{1536}, al_sym("k"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("nz"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("+"), int64_t{1600}, al_sym("k"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym(">"), al_sym("zz"), int64_t{63}),
                      sexp(al_sym(">"), al_sym("nz"), int64_t{63})
                    ),
                    sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                  )
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("is_opt"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("plen"), int64_t{18432}),
                  sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("k"), int64_t{0}),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), int64_t{1024}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("u>"),
                          sexp(
                            al_sym("shr"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i32"),
                                sexp(al_sym("i64->ptr"), al_sym("pp")),
                                sexp(al_sym("+"), int64_t{2048}, sexp(al_sym("shl"), al_sym("k"), int64_t{2}))
                              )
                            ),
                            int64_t{16}
                          ),
                          int64_t{16}
                        ),
                        sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), int64_t{0}),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), int64_t{2048}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("u>"),
                          sexp(
                            al_sym("shr"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i32"),
                                sexp(al_sym("i64->ptr"), al_sym("pp")),
                                sexp(al_sym("+"), int64_t{6144}, sexp(al_sym("shl"), al_sym("k"), int64_t{2}))
                              )
                            ),
                            int64_t{16}
                          ),
                          int64_t{10}
                        ),
                        sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), int64_t{0}),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), int64_t{512}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("u>"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                              sexp(al_sym("+"), int64_t{14340}, sexp(al_sym("shl"), al_sym("k"), int64_t{3}))
                            )
                          ),
                          int64_t{26}
                        ),
                        sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), int64_t{0}),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), int64_t{32}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("u>"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                              sexp(al_sym("+"), int64_t{1796}, sexp(al_sym("shl"), al_sym("k"), int64_t{3}))
                            )
                          ),
                          int64_t{27}
                        ),
                        sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("ok"), int64_t{1}),
                  sexp(al_sym(">"), al_sym("nmcu"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("err"), int64_t{0}),
                  sexp(al_sym("<="), al_sym("cap"), al_sym("dlen")),
                  sexp(al_sym(">="), al_sym("pos"), al_sym("min_pos")),
                  sexp(al_sym("<="), al_sym("pos"), al_sym("cap")),
                  sexp(al_sym(">="), sexp(al_sym("-"), al_sym("cap"), al_sym("pos")), al_sym("min_rsv")),
                  sexp(al_sym("<="), al_sym("bc"), int64_t{31})
                ),
                sexp(
                  al_sym("impl"),
                  sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                  sexp(al_sym("windows"), sexp(al_sym("progn"))),
                  sexp(
                    al_sym("aarch64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                          sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                          sexp(al_sym("=="), al_sym("mode"), int64_t{11})
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("fbm"),
                            al_sym("i64"),
                            sexp(
                              al_sym("or"),
                              int64_t{15},
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("shl"), al_sym("mode"), int64_t{4}),
                                sexp(al_sym("shl"), al_sym("stride"), int64_t{16})
                              )
                            )
                          ),
                          sexp(al_sym("ry"), al_sym("i64"), int64_t{0})
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("ry"), al_sym("nrows")),
                          sexp(
                            al_sym("store"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("dp")),
                            int64_t{56},
                            sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("cp"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{0})
                                )
                              ),
                              sexp(
                                al_sym("ce"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{24})
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("!="), al_sym("ce"), int64_t{0}),
                                sexp(al_sym("<"), sexp(al_sym("-"), al_sym("cap"), al_sym("cp")), al_sym("min_rsv"))
                              ),
                              sexp(al_sym("break"))
                            )
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_r5_jenc_hw",
                            al_sym("fbm"),
                            al_sym("dp"),
                            sexp(al_sym("+"), al_sym("rp"), sexp(al_sym("*"), al_sym("ry"), al_sym("row_step"))),
                            al_sym("pp"),
                            al_sym("nmcu")
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(
                                al_sym("!="),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{24})
                                ),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("<"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{56})
                                ),
                                al_sym("nmcu")
                              )
                            ),
                            sexp(al_sym("break"))
                          ),
                          sexp(al_sym("set!"), al_sym("ry"), sexp(al_sym("+"), al_sym("ry"), int64_t{1}))
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("dp")),
                          int64_t{60},
                          sexp(al_sym("trunc"), al_sym("i32"), al_sym("ry"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("fbm"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                int64_t{15},
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("shl"), al_sym("mode"), int64_t{4}),
                                  sexp(al_sym("shl"), al_sym("stride"), int64_t{16})
                                )
                              )
                            ),
                            sexp(al_sym("ry"), al_sym("i64"), int64_t{0})
                          ),
                          sexp(
                            al_sym("while"),
                            sexp(al_sym("<"), al_sym("ry"), al_sym("nrows")),
                            sexp(
                              al_sym("store"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("dp")),
                              int64_t{56},
                              sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("cp"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{0})
                                  )
                                ),
                                sexp(
                                  al_sym("ce"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{24})
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("!="), al_sym("ce"), int64_t{0}),
                                  sexp(al_sym("<"), sexp(al_sym("-"), al_sym("cap"), al_sym("cp")), al_sym("min_rsv"))
                                ),
                                sexp(al_sym("break"))
                              )
                            ),
                            sexp(
                              al_sym("call-void"),
                              "rt_r5_png_unfilter_hw",
                              al_sym("fbm"),
                              al_sym("dp"),
                              sexp(al_sym("+"), al_sym("rp"), sexp(al_sym("*"), al_sym("ry"), al_sym("row_step"))),
                              al_sym("pp"),
                              al_sym("nmcu")
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("or"),
                                sexp(
                                  al_sym("!="),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{24})
                                  ),
                                  int64_t{0}
                                ),
                                sexp(
                                  al_sym("<"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{56})
                                  ),
                                  al_sym("nmcu")
                                )
                              ),
                              sexp(al_sym("break"))
                            ),
                            sexp(al_sym("set!"), al_sym("ry"), sexp(al_sym("+"), al_sym("ry"), int64_t{1}))
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("dp")),
                            int64_t{60},
                            sexp(al_sym("trunc"), al_sym("i32"), al_sym("ry"))
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    )
  );
}

/// Checked fused Baseline 4:2:0 JPEG Huffman + pure-VEX AVX2 IDCT MCU-row decoder (flt 16).
/// Writes Y(16*pw) | Cb(8*cw) | Cr(8*cw) directly into dst[doff..] and updates 64B state at dst[poff..poff+64).
/// Rolls back cleanly to exact MCU boundary on markers, EOF, invalid codes, or |c|>1023 so Alien fallback is bit-exact.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_jpeg_dec_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_jpeg_dec_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw_v"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw_v"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pw_v")),
                int64_t{-5}
              ),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw_v"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rtg"), al_sym("i64"), sexp(al_sym("and"), al_sym("rw"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("rtg"), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_err_type_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("flt_v")),
                sexp(al_sym("val->i64"), al_sym("bpp_v"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("doff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("roff_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("poff_v")),
                    sexp(al_sym("val->i64"), al_sym("rb_v"))
                  )
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("mode"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
            ),
            sexp(
              al_sym("pw"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
            ),
            sexp(
              al_sym("send"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
            ),
            sexp(
              al_sym("st_off"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
            ),
            sexp(
              al_sym("nmcu"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
            ),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
            ),
            sexp(
              al_sym("plen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pw_v")),
                int64_t{3}
              )
            ),
            sexp(
              al_sym("rlen"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{6}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
              )
            ),
            sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("mode"), int64_t{3}),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("sh"), al_sym("i64"), sexp(al_sym("-"), int64_t{4}, al_sym("mode"))),
              sexp(al_sym("ms"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, al_sym("sh"))),
              sexp(
                al_sym("min_st"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                  sexp(al_sym("*"), al_sym("pw"), int64_t{24}),
                  sexp(al_sym("*"), al_sym("pw"), sexp(al_sym("*"), int64_t{3}, al_sym("ms")))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("pw"), al_sym("ms")),
                sexp(al_sym(">"), al_sym("pw"), int64_t{1048576}),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), al_sym("pw"), sexp(al_sym("-"), al_sym("ms"), int64_t{1})),
                  int64_t{0}
                ),
                sexp(al_sym("<"), al_sym("nmcu"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("nmcu"), sexp(al_sym("shr"), al_sym("pw"), al_sym("sh"))),
                sexp(al_sym("u>"), al_sym("send"), al_sym("rlen")),
                sexp(al_sym("u>"), al_sym("st_off"), al_sym("dlen")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dlen"), al_sym("st_off")), int64_t{64}),
                sexp(al_sym("<"), al_sym("st_off"), al_sym("min_st")),
                sexp(al_sym("<"), al_sym("plen"), int64_t{19456})
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("*"), al_sym("nmcu"), int64_t{12}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("!="), al_sym("dw"), al_sym("pw_v")),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
                      sexp(al_sym("!="), al_sym("dw"), al_sym("rw"))
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst"),
                  sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
              ),
              sexp(
                al_sym("rp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("val->i64"), al_sym("raw")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                    int64_t{14},
                    int64_t{11}
                  )
                )
              ),
              sexp(
                al_sym("pp"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
              ),
              sexp(
                al_sym("pos"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                  al_sym("st_off")
                )
              ),
              sexp(
                al_sym("bc"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                  sexp(al_sym("+"), al_sym("st_off"), int64_t{16})
                )
              ),
              sexp(al_sym("ok"), al_sym("i64"), int64_t{1}),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              sexp(al_sym("+"), al_sym("st_off"), int64_t{48}),
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              sexp(al_sym("+"), al_sym("st_off"), int64_t{56}),
              int64_t{0}
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), int64_t{128}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bo"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("+"), int64_t{16384}, sexp(al_sym("shl"), al_sym("k"), int64_t{2}))
                        )
                      ),
                      int64_t{65535}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym(">"), al_sym("bo"), int64_t{126}),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("bo"), int64_t{1}), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("ok"), int64_t{1}),
                sexp(al_sym(">"), al_sym("nmcu"), int64_t{0}),
                sexp(al_sym(">="), al_sym("pos"), int64_t{0}),
                sexp(al_sym("<="), al_sym("pos"), al_sym("send")),
                sexp(al_sym(">="), al_sym("bc"), int64_t{0}),
                sexp(al_sym("<="), al_sym("bc"), int64_t{63})
              ),
              sexp(
                al_sym("impl"),
                sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                sexp(al_sym("windows"), sexp(al_sym("progn"))),
                sexp(
                  al_sym("aarch64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("dp")),
                        sexp(al_sym("+"), al_sym("st_off"), int64_t{56}),
                        al_sym("send")
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("fbm"),
                            al_sym("i64"),
                            sexp(
                              al_sym("or"),
                              int64_t{15},
                              sexp(
                                al_sym("or"),
                                int64_t{32},
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("shl"), al_sym("mode"), int64_t{12}),
                                  sexp(
                                    al_sym("or"),
                                    sexp(al_sym("shl"), al_sym("pw"), int64_t{16}),
                                    sexp(al_sym("shl"), al_sym("nmcu"), int64_t{40})
                                  )
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_r5_jdec_hw",
                          al_sym("fbm"),
                          al_sym("dp"),
                          al_sym("rp"),
                          al_sym("pp"),
                          al_sym("st_off")
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("dp")),
                          sexp(al_sym("+"), al_sym("st_off"), int64_t{56}),
                          al_sym("send")
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("fbm"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                int64_t{15},
                                sexp(
                                  al_sym("or"),
                                  int64_t{32},
                                  sexp(
                                    al_sym("or"),
                                    sexp(al_sym("shl"), al_sym("mode"), int64_t{12}),
                                    sexp(
                                      al_sym("or"),
                                      sexp(al_sym("shl"), al_sym("pw"), int64_t{16}),
                                      sexp(al_sym("shl"), al_sym("nmcu"), int64_t{40})
                                    )
                                  )
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_r5_png_unfilter_hw",
                            al_sym("fbm"),
                            al_sym("dp"),
                            al_sym("rp"),
                            al_sym("pp"),
                            al_sym("st_off")
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Checked R5 VP8L whole-image zero-copy pixel-stream decoder entrypoint (flt=17):
/// dst=pix_u8 (!u8-vec, pixels|cc|80B state at doff), raw=s (str), roff=send, prev=all_vtabs (u8-vec), poff=vtabs_off.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8l_dec_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8l_dec_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("bpp_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("doff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("roff_v")),
                  sexp(al_sym("val->i64"), al_sym("poff_v"))
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("st_off"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("send"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
          ),
          sexp(
            al_sym("vtabs_off"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("rlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{6})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("dlen"), int64_t{80}),
            sexp(al_sym("u>"), al_sym("st_off"), sexp(al_sym("-"), al_sym("dlen"), int64_t{80})),
            sexp(al_sym("<"), al_sym("send"), int64_t{16}),
            sexp(al_sym("u>"), al_sym("send"), al_sym("rlen")),
            sexp(al_sym("u>"), al_sym("send"), int64_t{134217728}),
            sexp(al_sym("<"), al_sym("plen"), int64_t{128}),
            sexp(al_sym("u>"), al_sym("vtabs_off"), al_sym("plen"))
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{32})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
            ),
            sexp(
              al_sym("rp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{14})
            ),
            sexp(
              al_sym("pp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
            ),
            sexp(
              al_sym("p0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                al_sym("st_off")
              )
            ),
            sexp(
              al_sym("i0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("st_off"), int64_t{8})
              )
            ),
            sexp(
              al_sym("x0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("st_off"), int64_t{16})
              )
            ),
            sexp(
              al_sym("y0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("st_off"), int64_t{24})
              )
            ),
            sexp(
              al_sym("n0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("st_off"), int64_t{32})
              )
            ),
            sexp(
              al_sym("cb0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("st_off"), int64_t{40})
              )
            ),
            sexp(
              al_sym("w0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("st_off"), int64_t{48})
              )
            ),
            sexp(
              al_sym("sh0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("st_off"), int64_t{56})
              )
            ),
            sexp(
              al_sym("str0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("st_off"), int64_t{64})
              )
            ),
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("pp")),
                  int64_t{120}
                )
              )
            ),
            sexp(
              al_sym("moff"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("pp")),
                  int64_t{124}
                )
              )
            ),
            sexp(
              al_sym("cc_sz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("cb0"), int64_t{0}),
                sexp(al_sym("shl"), int64_t{1}, al_sym("cb0")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            sexp(al_sym("+"), al_sym("st_off"), int64_t{72}),
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("cnt"), int64_t{1}),
              sexp(al_sym("u>"), al_sym("cnt"), int64_t{512}),
              sexp(al_sym("u>"), al_sym("cb0"), int64_t{11}),
              sexp(al_sym("u>"), al_sym("n0"), int64_t{16777216}),
              sexp(al_sym("<"), al_sym("w0"), int64_t{1}),
              sexp(al_sym("u>"), al_sym("w0"), int64_t{16384}),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("sh0"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("sh0"), int64_t{2}),
                  sexp(al_sym("u>"), al_sym("sh0"), int64_t{9})
                )
              ),
              sexp(
                al_sym("u>"),
                sexp(al_sym("+"), al_sym("n0"), al_sym("cc_sz")),
                sexp(al_sym("shr"), al_sym("st_off"), int64_t{2})
              ),
              sexp(al_sym("u>"), al_sym("i0"), al_sym("n0")),
              sexp(al_sym("u>="), al_sym("x0"), al_sym("w0")),
              sexp(al_sym("<"), al_sym("y0"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("y0"), sexp(al_sym("udiv"), al_sym("n0"), al_sym("w0"))),
              sexp(
                al_sym("!="),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("y0"), al_sym("w0")), al_sym("x0")),
                al_sym("i0")
              ),
              sexp(al_sym("<"), al_sym("p0"), int64_t{0}),
              sexp(
                al_sym("u>"),
                al_sym("p0"),
                sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("send"), int64_t{16}), int64_t{3})
              ),
              sexp(
                al_sym("!="),
                al_sym("moff"),
                sexp(al_sym("+"), int64_t{128}, sexp(al_sym("shl"), al_sym("cnt"), int64_t{3}))
              ),
              sexp(al_sym("u>"), al_sym("moff"), al_sym("vtabs_off")),
              sexp(
                al_sym("u>"),
                sexp(al_sym("*"), al_sym("cnt"), int64_t{20480}),
                sexp(al_sym("-"), al_sym("plen"), al_sym("vtabs_off"))
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("sh0"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("h0"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("n0"), al_sym("w0"))),
                sexp(
                  al_sym("ew"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("+"),
                      al_sym("w0"),
                      sexp(al_sym("-"), sexp(al_sym("shl"), int64_t{1}, al_sym("sh0")), int64_t{1})
                    ),
                    al_sym("sh0")
                  )
                ),
                sexp(
                  al_sym("eh"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("+"),
                      al_sym("h0"),
                      sexp(al_sym("-"), sexp(al_sym("shl"), int64_t{1}, al_sym("sh0")), int64_t{1})
                    ),
                    al_sym("sh0")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("str0"), al_sym("ew")),
                  sexp(al_sym("!="), sexp(al_sym("*"), al_sym("h0"), al_sym("w0")), al_sym("n0")),
                  sexp(
                    al_sym("u>"),
                    sexp(al_sym("shl"), sexp(al_sym("*"), al_sym("ew"), al_sym("eh")), int64_t{2}),
                    sexp(al_sym("-"), al_sym("vtabs_off"), al_sym("moff"))
                  )
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            )
          ),
          sexp(
            al_sym("impl"),
            sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("sec_off"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("vtabs_off"), sexp(al_sym("*"), al_sym("cnt"), int64_t{20480}))
                      ),
                      sexp(
                        al_sym("sec_len"),
                        al_sym("i64"),
                        sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("plen"), al_sym("sec_off")), int64_t{2})
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("st_off"), int64_t{72}),
                      sexp(
                        al_sym("or"),
                        al_sym("vtabs_off"),
                        sexp(al_sym("shl"), al_sym("sec_len"), int64_t{32})
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("fbm"),
                          al_sym("i64"),
                          sexp(
                            al_sym("or"),
                            int64_t{15},
                            sexp(al_sym("or"), int64_t{48}, sexp(al_sym("shl"), al_sym("send"), int64_t{8}))
                          )
                        )
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_r5_png_unfilter_hw",
                        al_sym("fbm"),
                        al_sym("dp"),
                        al_sym("rp"),
                        al_sym("pp"),
                        al_sym("st_off")
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Checked in-place VP8L inverse transform on !u8-vec (flt=18, bpp=op 0..14): reuses rt_r5_vp8l_xform_hw directly.
/// dst=!u8-vec (4B/px), doff=px_off, prev=u8-vec or i32-vec (4B/px), poff=px_off, rb=px_count.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8l_xform_u8_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8l_xform_u8_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rtg"), al_sym("i64"), sexp(al_sym("and"), al_sym("rw"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{184}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_err_type_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("bpp_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("doff_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("roff_v")),
                    sexp(al_sym("val->i64"), al_sym("rb_v"))
                  )
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("op"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
            ),
            sexp(
              al_sym("doff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
            ),
            sexp(
              al_sym("poff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
            ),
            sexp(
              al_sym("px"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
            ),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3}),
                int64_t{2}
              )
            ),
            sexp(
              al_sym("plen"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{248}
                ),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3}),
                  int64_t{2}
                ),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
              )
            ),
            sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("op"), int64_t{14}),
              sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
              sexp(al_sym("u>"), al_sym("px"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
              sexp(al_sym("u>"), al_sym("poff"), al_sym("plen"))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("px"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("dst"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rd_l"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{1}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{5}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{6}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{7}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{10}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{11}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{12}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{13})
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(al_sym("pspan"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("rd_l"), int64_t{0}),
                sexp(al_sym("<"), al_sym("doff"), int64_t{1})
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{14}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("poff"), al_sym("plen")),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(al_sym("set!"), al_sym("pspan"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{4}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{6})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("px"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff"))),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  ),
                  sexp(al_sym("set!"), al_sym("pspan"), al_sym("px"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{7}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{8}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{11}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{12}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{13})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("u>="), al_sym("poff"), al_sym("plen")),
                        sexp(
                          al_sym("u>"),
                          al_sym("px"),
                          sexp(al_sym("-"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")), int64_t{1})
                        )
                      ),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    ),
                    sexp(al_sym("set!"), al_sym("pspan"), sexp(al_sym("+"), al_sym("px"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("op"), int64_t{3}),
                      sexp(al_sym("=="), al_sym("op"), int64_t{5}),
                      sexp(al_sym("=="), al_sym("op"), int64_t{9}),
                      sexp(al_sym("=="), al_sym("op"), int64_t{10})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("<"), al_sym("plen"), int64_t{2}),
                          sexp(al_sym("u>"), al_sym("poff"), sexp(al_sym("-"), al_sym("plen"), int64_t{2})),
                          sexp(
                            al_sym("u>"),
                            al_sym("px"),
                            sexp(al_sym("-"), sexp(al_sym("-"), al_sym("plen"), int64_t{2}), al_sym("poff"))
                          )
                        ),
                        sexp(al_sym("tailcall"), "rt_prim_oob_val")
                      ),
                      sexp(al_sym("set!"), al_sym("pspan"), sexp(al_sym("+"), al_sym("px"), int64_t{2}))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("px"), int64_t{4}))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("p_ov"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">"), al_sym("pspan"), int64_t{0}),
                      sexp(al_sym("=="), al_sym("dw"), al_sym("rw")),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u<"), al_sym("poff"), al_sym("doff")),
                          sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("poff")), al_sym("pspan"))
                        ),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u<="), al_sym("doff"), al_sym("poff")),
                          sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("poff"), al_sym("doff")), al_sym("px"))
                        )
                      )
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("in_p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                      sexp(al_sym("=="), al_sym("p_ov"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                        int64_t{1}
                      )
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("out"),
                  al_sym("val"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                    al_sym("dst"),
                    sexp(
                      al_sym("call"),
                      "rt_w1f_clone_u8v",
                      al_sym("dst"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3}),
                      al_sym("sb")
                    )
                  )
                ),
                sexp(
                  al_sym("dp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                    sexp(al_sym("shl"), al_sym("doff"), int64_t{2})
                  )
                ),
                sexp(
                  al_sym("pp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11}),
                    sexp(al_sym("shl"), al_sym("poff"), int64_t{2})
                  )
                ),
                sexp(al_sym("done"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("impl"),
                sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                sexp(al_sym("windows"), sexp(al_sym("progn"))),
                sexp(
                  al_sym("aarch64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("hd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_r5_vp8l_xform_hw",
                            sexp(al_sym("or"), al_sym("op"), int64_t{256}),
                            al_sym("dp"),
                            al_sym("pp"),
                            al_sym("px")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("hm"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                              int64_t{2},
                              int64_t{1}
                            )
                          ),
                          sexp(
                            al_sym("hd"),
                            al_sym("i64"),
                            sexp(
                              al_sym("call"),
                              "rt_r5_vp8l_xform_hw",
                              sexp(al_sym("or"), al_sym("op"), sexp(al_sym("shl"), al_sym("hm"), int64_t{8})),
                              al_sym("dp"),
                              al_sym("pp"),
                              al_sym("px")
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                          sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("done"), al_sym("px")),
                sexp(
                  al_sym("call-void"),
                  "rt_w1r5_vp8l_xform_sw",
                  al_sym("op"),
                  sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("shl"), al_sym("done"), int64_t{2})),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{14}),
                    al_sym("pp"),
                    sexp(al_sym("+"), al_sym("pp"), sexp(al_sym("shl"), al_sym("done"), int64_t{2}))
                  ),
                  sexp(al_sym("-"), al_sym("px"), al_sym("done"))
                )
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    )
  );
}

/// Progressive 4:2:0 interleaved DC First/Refine helper (flt 19 mode 3).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_jpeg_prog_dc_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_jpeg_prog_dc",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff"), al_sym("i64")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff"), al_sym("i64")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff"), al_sym("i64")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("rlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{6})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("dlen"), int64_t{64}),
            sexp(al_sym("u>"), al_sym("doff"), sexp(al_sym("-"), al_sym("dlen"), int64_t{64})),
            sexp(al_sym("<"), al_sym("roff"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
            sexp(al_sym("u>"), al_sym("roff"), int64_t{134217728}),
            sexp(al_sym("!="), al_sym("poff"), int64_t{0}),
            sexp(al_sym("<"), al_sym("plen"), int64_t{9216})
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{64})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
            ),
            sexp(
              al_sym("rp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{14})
            ),
            sexp(
              al_sym("pp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
            ),
            sexp(
              al_sym("pos0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                al_sym("doff")
              )
            ),
            sexp(
              al_sym("al0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("doff"), int64_t{16})
              )
            ),
            sexp(
              al_sym("gm"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("doff"), int64_t{24})
              )
            ),
            sexp(al_sym("mc"), al_sym("i64"), sexp(al_sym("and"), al_sym("gm"), int64_t{65535})),
            sexp(
              al_sym("mr"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("gm"), int64_t{16}), int64_t{65535})
            ),
            sexp(
              al_sym("bw0"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("gm"), int64_t{32}), int64_t{65535})
            ),
            sexp(
              al_sym("bw1"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("gm"), int64_t{48}), int64_t{65535})
            ),
            sexp(
              al_sym("off1"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("doff"), int64_t{32})
              )
            ),
            sexp(
              al_sym("off2"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("doff"), int64_t{40})
              )
            ),
            sexp(
              al_sym("ny_b"),
              al_sym("i64"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("*"), sexp(al_sym("*"), al_sym("mr"), int64_t{2}), al_sym("bw0")),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("nc_b"),
              al_sym("i64"),
              sexp(al_sym("shl"), sexp(al_sym("*"), al_sym("mr"), al_sym("bw1")), int64_t{1})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            sexp(al_sym("+"), al_sym("doff"), int64_t{56}),
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("pos0"), int64_t{0}),
              sexp(al_sym("<="), al_sym("pos0"), al_sym("roff")),
              sexp(al_sym(">="), al_sym("al0"), int64_t{0}),
              sexp(al_sym("<="), al_sym("al0"), int64_t{13}),
              sexp(al_sym(">="), al_sym("mc"), int64_t{1}),
              sexp(al_sym(">="), al_sym("mr"), int64_t{1}),
              sexp(al_sym(">="), al_sym("bw0"), sexp(al_sym("shl"), al_sym("mc"), int64_t{1})),
              sexp(al_sym(">="), al_sym("bw1"), al_sym("mc")),
              sexp(al_sym("u<="), al_sym("ny_b"), al_sym("off1")),
              sexp(al_sym("u<="), al_sym("off1"), al_sym("off2")),
              sexp(al_sym("u<="), al_sym("nc_b"), sexp(al_sym("-"), al_sym("off2"), al_sym("off1"))),
              sexp(al_sym("u<="), al_sym("off2"), al_sym("doff")),
              sexp(al_sym("u<="), al_sym("nc_b"), sexp(al_sym("-"), al_sym("doff"), al_sym("off2")))
            ),
            sexp(
              al_sym("impl"),
              sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
              sexp(al_sym("windows"), sexp(al_sym("progn"))),
              sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("dp")),
                        sexp(al_sym("+"), al_sym("doff"), int64_t{56}),
                        al_sym("roff")
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("fbm"),
                            al_sym("i64"),
                            sexp(al_sym("or"), int64_t{15}, sexp(al_sym("shl"), int64_t{9}, int64_t{4}))
                          )
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_r5_png_unfilter_hw",
                          al_sym("fbm"),
                          al_sym("dp"),
                          al_sym("rp"),
                          al_sym("pp"),
                          al_sym("doff")
                        )
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Progressive DC scatter helper (flt 19 mode 4): scatters s16[rb] from raw[roff..] into dst[0,128,...].
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_jpeg_prog_dc_sc_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_jpeg_prog_dc_sc",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff"), al_sym("i64")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff"), al_sym("i64")),
      sexp(al_sym("poff"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("rlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("doff"), int64_t{0}),
            sexp(al_sym("<"), al_sym("rb"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("rb"), int64_t{1048576}),
            sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
            sexp(
              al_sym("u>"),
              sexp(al_sym("shl"), al_sym("rb"), int64_t{1}),
              sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))
            ),
            sexp(al_sym("u>"), sexp(al_sym("shl"), al_sym("rb"), int64_t{7}), al_sym("dlen"))
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("rb"), int64_t{6}))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
            ),
            sexp(
              al_sym("rp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11}),
                al_sym("roff")
              )
            ),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("poff"), int64_t{0}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("rb")),
              sexp(
                al_sym("store"),
                al_sym("i16"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("shl"), al_sym("k"), int64_t{7}),
                sexp(
                  al_sym("load"),
                  al_sym("i16"),
                  sexp(al_sym("i64->ptr"), al_sym("rp")),
                  sexp(al_sym("shl"), al_sym("k"), int64_t{1})
                )
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("rb")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("k"), int64_t{7})),
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("dp")), al_sym("o"))
                    )
                  ),
                  sexp(
                    al_sym("add"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i16"),
                        sexp(al_sym("i64->ptr"), al_sym("rp")),
                        sexp(al_sym("shl"), al_sym("k"), int64_t{1})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("add"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i16"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    al_sym("o"),
                    sexp(al_sym("trunc"), al_sym("i16"), sexp(al_sym("or"), al_sym("cur"), al_sym("add")))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Progressive s16 dequant range checker helper (flt 19 mode 5): verifies -1024 <= c*q <= 1023 on all non-DC-only blocks in AVX2!
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_jpeg_prog_safe_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_jpeg_prog_safe",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("nblks"), al_sym("i64")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("rlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("dlen"), int64_t{8}),
            sexp(al_sym("<"), al_sym("plen"), int64_t{128}),
            sexp(al_sym("<"), al_sym("nblks"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("nblks"), int64_t{1048576}),
            sexp(al_sym("u>"), sexp(al_sym("shl"), al_sym("nblks"), int64_t{7}), al_sym("rlen"))
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("nblks"), int64_t{5}))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                  sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
            ),
            sexp(
              al_sym("rp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11})
            ),
            sexp(
              al_sym("pp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_r5_png_unfilter_hw",
                    sexp(al_sym("or"), int64_t{15}, sexp(al_sym("shl"), int64_t{10}, int64_t{4})),
                    al_sym("dp"),
                    al_sym("rp"),
                    al_sym("pp"),
                    al_sym("nblks")
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Checked R5 Progressive JPEG AC First (mode 0), AC Refine (mode 1), Strip IDCT (mode 2), DC (mode 3/4), SafeChk (mode 5) (flt 19).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_jpeg_prog_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_jpeg_prog_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("bpp_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("doff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("roff_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("poff_v")),
                    sexp(al_sym("val->i64"), al_sym("rb_v"))
                  )
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("mode"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
          ),
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("roff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
          ),
          sexp(
            al_sym("poff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
          ),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("mode"), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("mode"), int64_t{5}),
          sexp(
            al_sym("tailcall"),
            "rt_w1r5_jpeg_prog_safe",
            al_sym("dst"),
            al_sym("raw"),
            al_sym("prev"),
            al_sym("rb"),
            al_sym("affine")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("mode"), int64_t{3}),
          sexp(
            al_sym("tailcall"),
            "rt_w1r5_jpeg_prog_dc",
            al_sym("dst"),
            al_sym("doff"),
            al_sym("raw"),
            al_sym("roff"),
            al_sym("prev"),
            al_sym("poff"),
            al_sym("affine")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("mode"), int64_t{4}),
          sexp(
            al_sym("tailcall"),
            "rt_w1r5_jpeg_prog_dc_sc",
            al_sym("dst"),
            al_sym("doff"),
            al_sym("raw"),
            al_sym("roff"),
            al_sym("poff"),
            al_sym("rb"),
            al_sym("affine")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("rtg"), al_sym("i64"), sexp(al_sym("and"), al_sym("rw"), int64_t{7}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                      int64_t{248}
                    ),
                    int64_t{248}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                      int64_t{248}
                    ),
                    int64_t{184}
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_err_type_val")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("rbytes"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                        int64_t{248}
                      ),
                      int64_t{248}
                    ),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3}),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3}),
                      int64_t{2}
                    )
                  )
                ),
                sexp(al_sym("bw"), al_sym("i64"), al_sym("doff")),
                sexp(al_sym("by0"), al_sym("i64"), al_sym("roff")),
                sexp(al_sym("nrows"), al_sym("i64"), al_sym("rb")),
                sexp(al_sym("dst_off"), al_sym("i64"), al_sym("poff"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("bw"), int64_t{1}),
                  sexp(al_sym("u>"), al_sym("bw"), int64_t{4096}),
                  sexp(al_sym("<"), al_sym("nrows"), int64_t{1}),
                  sexp(al_sym("u>"), al_sym("nrows"), int64_t{4096}),
                  sexp(al_sym("<"), al_sym("by0"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("by0"), int64_t{65536}),
                  sexp(al_sym("<"), al_sym("plen"), int64_t{192}),
                  sexp(al_sym("<"), al_sym("dst_off"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("dst_off"), al_sym("dlen")),
                  sexp(
                    al_sym("u>"),
                    sexp(al_sym("*"), sexp(al_sym("*"), al_sym("bw"), al_sym("nrows")), int64_t{64}),
                    sexp(al_sym("-"), al_sym("dlen"), al_sym("dst_off"))
                  ),
                  sexp(
                    al_sym("u>"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("*"), sexp(al_sym("+"), al_sym("by0"), al_sym("nrows")), al_sym("bw")),
                      int64_t{128}
                    ),
                    al_sym("rbytes")
                  )
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("ok"), al_sym("i64"), int64_t{1})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), int64_t{64}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("u>"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pw"), int64_t{11})),
                          sexp(al_sym("+"), int64_t{128}, al_sym("k"))
                        )
                      ),
                      int64_t{63}
                    ),
                    sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(al_sym("+"), int64_t{1}, sexp(al_sym("*"), al_sym("bw"), al_sym("nrows")))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("in_p"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                        sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                        sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                          int64_t{1}
                        )
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("out"),
                    al_sym("val"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                      al_sym("dst"),
                      sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                    )
                  ),
                  sexp(
                    al_sym("dp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                      al_sym("dst_off")
                    )
                  ),
                  sexp(
                    al_sym("rp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11}),
                      sexp(al_sym("shl"), sexp(al_sym("*"), al_sym("by0"), al_sym("bw")), int64_t{7})
                    )
                  ),
                  sexp(
                    al_sym("pp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                  sexp(al_sym("windows"), sexp(al_sym("progn"))),
                  sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("fbm"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                int64_t{15},
                                sexp(al_sym("or"), int64_t{128}, sexp(al_sym("shl"), al_sym("bw"), int64_t{8}))
                              )
                            )
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_r5_png_unfilter_hw",
                            al_sym("fbm"),
                            al_sym("dp"),
                            al_sym("rp"),
                            al_sym("pp"),
                            al_sym("nrows")
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_err_type_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rlen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{6})
                ),
                sexp(al_sym("st_off"), al_sym("i64"), al_sym("doff")),
                sexp(al_sym("send"), al_sym("i64"), al_sym("roff"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("dlen"), int64_t{64}),
                  sexp(al_sym("u>"), al_sym("st_off"), sexp(al_sym("-"), al_sym("dlen"), int64_t{64})),
                  sexp(al_sym("<"), al_sym("send"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("send"), al_sym("rlen")),
                  sexp(al_sym("u>"), al_sym("send"), int64_t{134217728}),
                  sexp(al_sym("!="), al_sym("poff"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("plen"), int64_t{4608})
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{32})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("in_p"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                        sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                          int64_t{1}
                        )
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("out"),
                    al_sym("val"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                      al_sym("dst"),
                      sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                    )
                  ),
                  sexp(
                    al_sym("dp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
                  ),
                  sexp(
                    al_sym("rp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{14})
                  ),
                  sexp(
                    al_sym("pp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
                  ),
                  sexp(
                    al_sym("pos0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      al_sym("st_off")
                    )
                  ),
                  sexp(
                    al_sym("bc0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("st_off"), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("blk0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("st_off"), int64_t{24})
                    )
                  ),
                  sexp(
                    al_sym("nblks"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("st_off"), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("eb0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("st_off"), int64_t{40})
                    )
                  ),
                  sexp(
                    al_sym("prm"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("st_off"), int64_t{48})
                    )
                  ),
                  sexp(al_sym("ss"), al_sym("i64"), sexp(al_sym("and"), al_sym("prm"), int64_t{63})),
                  sexp(
                    al_sym("se"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("prm"), int64_t{8}), int64_t{63})
                  ),
                  sexp(
                    al_sym("al"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("prm"), int64_t{16}), int64_t{15})
                  ),
                  sexp(
                    al_sym("bw"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("prm"), int64_t{24}), int64_t{65535})
                  ),
                  sexp(
                    al_sym("cbw"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("prm"), int64_t{40}), int64_t{65535})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                  sexp(al_sym("+"), al_sym("st_off"), int64_t{56}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("pos0"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("pos0"), al_sym("send")),
                    sexp(al_sym("u>"), al_sym("bc0"), int64_t{63}),
                    sexp(al_sym("<"), al_sym("nblks"), int64_t{1}),
                    sexp(al_sym("u>"), al_sym("nblks"), int64_t{16777216}),
                    sexp(al_sym("<"), al_sym("blk0"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("blk0"), al_sym("nblks")),
                    sexp(al_sym("<"), al_sym("eb0"), int64_t{0}),
                    sexp(al_sym("<"), al_sym("ss"), int64_t{1}),
                    sexp(al_sym(">"), al_sym("ss"), al_sym("se")),
                    sexp(al_sym(">"), al_sym("se"), int64_t{63}),
                    sexp(al_sym(">"), al_sym("al"), int64_t{13}),
                    sexp(al_sym("<"), al_sym("bw"), int64_t{1}),
                    sexp(al_sym("<"), al_sym("cbw"), int64_t{1}),
                    sexp(al_sym(">"), al_sym("cbw"), al_sym("bw"))
                  ),
                  sexp(al_sym("ret"), al_sym("out"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("cbh"),
                      al_sym("i64"),
                      sexp(
                        al_sym("udiv"),
                        sexp(al_sym("+"), al_sym("nblks"), sexp(al_sym("-"), al_sym("cbw"), int64_t{1})),
                        al_sym("cbw")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("u>"),
                      sexp(al_sym("*"), al_sym("cbh"), al_sym("bw")),
                      sexp(al_sym("shr"), al_sym("st_off"), int64_t{7})
                    ),
                    sexp(al_sym("ret"), al_sym("out"))
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                  sexp(al_sym("windows"), sexp(al_sym("progn"))),
                  sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("fbm"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                int64_t{15},
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("shl"), sexp(al_sym("+"), int64_t{6}, al_sym("mode")), int64_t{4}),
                                  sexp(al_sym("shl"), al_sym("send"), int64_t{8})
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_r5_png_unfilter_hw",
                            al_sym("fbm"),
                            al_sym("dp"),
                            al_sym("rp"),
                            al_sym("pp"),
                            al_sym("st_off")
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            )
          )
        )
      )
    )
  );
}

/// Whole-plane (rb==0) or single-row sliding-window (rb==1 no-top, rb==2 has-top at slot 1) normal VP8 loop filter (flt=20 mode=7).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8_lpf_plane_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8_lpf_plane",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("is_y"), al_sym("i64")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("mbw"), al_sym("i64")),
      sexp(al_sym("mbh"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("rlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
          sexp(
            al_sym("paired"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("is_y"), int64_t{2}),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("uv_in_yuv"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("is_y"), int64_t{3}),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("is_y"), int64_t{1}),
              int64_t{16},
              int64_t{8}
            )
          ),
          sexp(al_sym("st"), al_sym("i64"), sexp(al_sym("*"), al_sym("mbw"), al_sym("sz"))),
          sexp(al_sym("s4"), al_sym("i64"), sexp(al_sym("shl"), al_sym("st"), int64_t{2})),
          sexp(
            al_sym("sl_mode"),
            al_sym("i64"),
            sexp(al_sym("if"), sexp(al_sym("!="), al_sym("rb"), int64_t{0}), int64_t{1}, int64_t{0})
          ),
          sexp(
            al_sym("rows"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("sl_mode"), int64_t{0}),
              int64_t{1},
              al_sym("mbh")
            )
          ),
          sexp(
            al_sym("base_off"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("uv_in_yuv"), int64_t{0}),
              sexp(al_sym("*"), int64_t{96}, al_sym("st")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("need_rows"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("paired"), int64_t{0}),
              int64_t{6},
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("sl_mode"), int64_t{0}),
                int64_t{2},
                al_sym("mbh")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("rb"), int64_t{2}),
            sexp(al_sym("u>"), al_sym("is_y"), int64_t{3}),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("paired"), int64_t{0}),
              sexp(al_sym("=="), al_sym("sl_mode"), int64_t{0})
            ),
            sexp(al_sym("<"), al_sym("mbw"), int64_t{1}),
            sexp(al_sym("u>"), al_sym("mbw"), int64_t{1024}),
            sexp(al_sym("<"), al_sym("rows"), int64_t{1}),
            sexp(al_sym("u>"), al_sym("rows"), int64_t{1024}),
            sexp(
              al_sym("u>"),
              sexp(al_sym("shl"), sexp(al_sym("*"), al_sym("mbw"), al_sym("rows")), int64_t{2}),
              al_sym("rlen")
            ),
            sexp(
              al_sym("u>"),
              sexp(
                al_sym("+"),
                al_sym("base_off"),
                sexp(al_sym("*"), sexp(al_sym("*"), al_sym("need_rows"), al_sym("sz")), al_sym("st"))
              ),
              al_sym("dlen")
            )
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), int64_t{1}, sexp(al_sym("*"), al_sym("mbw"), al_sym("rows")))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp_b"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                al_sym("base_off")
              )
            ),
            sexp(
              al_sym("mp_b"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11})
            ),
            sexp(al_sym("use_hw"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("pl_i"), al_sym("i64"), int64_t{0}),
            sexp(
              al_sym("n_pl"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("paired"), int64_t{0}),
                int64_t{2},
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("wasm32"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("use_hw"), int64_t{1})
              )
            ),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("use_hw"), int64_t{1})
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("use_hw"), int64_t{2}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{8}), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("use_hw"), int64_t{1})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("use_hw"), int64_t{0}),
            sexp(
              al_sym("impl"),
              sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
              sexp(al_sym("windows"), sexp(al_sym("progn"))),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("ft"),
                      al_sym("i64"),
                      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rb"), int64_t{2}), int64_t{1}, int64_t{0})
                    ),
                    sexp(
                      al_sym("base_p"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("sl_mode"), int64_t{0}),
                        sexp(al_sym("+"), al_sym("dp_b"), sexp(al_sym("*"), al_sym("sz"), al_sym("st"))),
                        al_sym("dp_b")
                      )
                    ),
                    sexp(
                      al_sym("cmd"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        int64_t{720896},
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("is_y"), int64_t{1}),
                              int64_t{1},
                              int64_t{0}
                            ),
                            int64_t{20}
                          ),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("shl"), al_sym("mbw"), int64_t{21}),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("shl"), al_sym("rows"), int64_t{32}),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("shl"), al_sym("ft"), int64_t{43}),
                                sexp(al_sym("shl"), al_sym("paired"), int64_t{44})
                              )
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_r5_vp8_lpf_hw",
                    al_sym("cmd"),
                    al_sym("base_p"),
                    al_sym("st"),
                    al_sym("mp_b")
                  ),
                  sexp(al_sym("ret"), al_sym("out"))
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("ft"),
                      al_sym("i64"),
                      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rb"), int64_t{2}), int64_t{1}, int64_t{0})
                    ),
                    sexp(
                      al_sym("base_p"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("sl_mode"), int64_t{0}),
                        sexp(al_sym("+"), al_sym("dp_b"), sexp(al_sym("*"), al_sym("sz"), al_sym("st"))),
                        al_sym("dp_b")
                      )
                    ),
                    sexp(
                      al_sym("cmd"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        int64_t{720896},
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("is_y"), int64_t{1}),
                              int64_t{1},
                              int64_t{0}
                            ),
                            int64_t{20}
                          ),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("shl"), al_sym("mbw"), int64_t{21}),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("shl"), al_sym("rows"), int64_t{32}),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("shl"), al_sym("ft"), int64_t{43}),
                                sexp(al_sym("shl"), al_sym("paired"), int64_t{44})
                              )
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_r5_vp8_lpf_hw",
                    al_sym("cmd"),
                    al_sym("base_p"),
                    al_sym("st"),
                    al_sym("mp_b")
                  ),
                  sexp(al_sym("ret"), al_sym("out"))
                )
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("pl_i"), al_sym("n_pl")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("mby"), al_sym("i64"), int64_t{0}),
                sexp(
                  al_sym("pl_off"),
                  al_sym("i64"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("*"), sexp(al_sym("*"), al_sym("pl_i"), int64_t{3}), al_sym("sz")),
                    al_sym("st")
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("mby"), al_sym("rows")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("mbx"), al_sym("i64"), int64_t{0}),
                    sexp(
                      al_sym("row_p"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), al_sym("dp_b"), al_sym("pl_off")),
                        sexp(
                          al_sym("*"),
                          sexp(
                            al_sym("*"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("sl_mode"), int64_t{0}),
                              int64_t{1},
                              al_sym("mby")
                            ),
                            al_sym("sz")
                          ),
                          al_sym("st")
                        )
                      )
                    ),
                    sexp(
                      al_sym("do_top"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("sl_mode"), int64_t{0}),
                        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rb"), int64_t{2}), int64_t{1}, int64_t{0}),
                        sexp(al_sym("if"), sexp(al_sym(">"), al_sym("mby"), int64_t{0}), int64_t{1}, int64_t{0})
                      )
                    ),
                    sexp(al_sym("hm"), al_sym("i64"), sexp(al_sym("shl"), al_sym("use_hw"), int64_t{12})),
                    sexp(al_sym("sc"), al_sym("i64"), sexp(al_sym("shl"), al_sym("sz"), int64_t{4}))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("mbx"), al_sym("mbw")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("mi"),
                          al_sym("i64"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), sexp(al_sym("*"), al_sym("mby"), al_sym("mbw")), al_sym("mbx")),
                            int64_t{2}
                          )
                        ),
                        sexp(
                          al_sym("lvl"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("mp_b")),
                              al_sym("mi")
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("lvl"), int64_t{0}),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(
                              al_sym("il"),
                              al_sym("i64"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i8"),
                                  sexp(al_sym("i64->ptr"), al_sym("mp_b")),
                                  sexp(al_sym("+"), al_sym("mi"), int64_t{1})
                                )
                              )
                            ),
                            sexp(
                              al_sym("hev"),
                              al_sym("i64"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i8"),
                                  sexp(al_sym("i64->ptr"), al_sym("mp_b")),
                                  sexp(al_sym("+"), al_sym("mi"), int64_t{2})
                                )
                              )
                            ),
                            sexp(
                              al_sym("sk"),
                              al_sym("i64"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i8"),
                                  sexp(al_sym("i64->ptr"), al_sym("mp_b")),
                                  sexp(al_sym("+"), al_sym("mi"), int64_t{3})
                                )
                              )
                            ),
                            sexp(
                              al_sym("blim"),
                              al_sym("i64"),
                              sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("lvl"), int64_t{1}), al_sym("il"))
                            ),
                            sexp(
                              al_sym("mb_blh"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("blim"), int64_t{4}), int64_t{16}),
                                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("il"), int64_t{8}), al_sym("hev"))
                              )
                            ),
                            sexp(
                              al_sym("in_blh"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("shl"), al_sym("blim"), int64_t{16}),
                                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("il"), int64_t{8}), al_sym("hev"))
                              )
                            ),
                            sexp(
                              al_sym("p"),
                              al_sym("i64"),
                              sexp(al_sym("+"), al_sym("row_p"), sexp(al_sym("*"), al_sym("mbx"), al_sym("sz")))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("use_hw"), int64_t{0}),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym(">"), al_sym("mbx"), int64_t{0}),
                                sexp(
                                  al_sym("call-void"),
                                  "rt_r5_vp8_lpf_hw",
                                  sexp(al_sym("or"), al_sym("hm"), sexp(al_sym("or"), int64_t{1}, al_sym("sc"))),
                                  al_sym("p"),
                                  al_sym("st"),
                                  al_sym("mb_blh")
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("sk"), int64_t{0}),
                                sexp(
                                  al_sym("progn"),
                                  sexp(
                                    al_sym("call-void"),
                                    "rt_r5_vp8_lpf_hw",
                                    sexp(al_sym("or"), al_sym("hm"), sexp(al_sym("or"), int64_t{3}, al_sym("sc"))),
                                    sexp(al_sym("+"), al_sym("p"), int64_t{4}),
                                    al_sym("st"),
                                    al_sym("in_blh")
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("sz"), int64_t{16}),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("call-void"),
                                        "rt_r5_vp8_lpf_hw",
                                        sexp(al_sym("or"), al_sym("hm"), sexp(al_sym("or"), int64_t{3}, al_sym("sc"))),
                                        sexp(al_sym("+"), al_sym("p"), int64_t{8}),
                                        al_sym("st"),
                                        al_sym("in_blh")
                                      ),
                                      sexp(
                                        al_sym("call-void"),
                                        "rt_r5_vp8_lpf_hw",
                                        sexp(al_sym("or"), al_sym("hm"), sexp(al_sym("or"), int64_t{3}, al_sym("sc"))),
                                        sexp(al_sym("+"), al_sym("p"), int64_t{12}),
                                        al_sym("st"),
                                        al_sym("in_blh")
                                      )
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("!="), al_sym("do_top"), int64_t{0}),
                                sexp(
                                  al_sym("call-void"),
                                  "rt_r5_vp8_lpf_hw",
                                  sexp(al_sym("or"), al_sym("hm"), sexp(al_sym("or"), int64_t{0}, al_sym("sc"))),
                                  al_sym("p"),
                                  al_sym("st"),
                                  al_sym("mb_blh")
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("sk"), int64_t{0}),
                                sexp(
                                  al_sym("progn"),
                                  sexp(
                                    al_sym("call-void"),
                                    "rt_r5_vp8_lpf_hw",
                                    sexp(al_sym("or"), al_sym("hm"), sexp(al_sym("or"), int64_t{2}, al_sym("sc"))),
                                    sexp(al_sym("+"), al_sym("p"), al_sym("s4")),
                                    al_sym("st"),
                                    al_sym("in_blh")
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("sz"), int64_t{16}),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("call-void"),
                                        "rt_r5_vp8_lpf_hw",
                                        sexp(al_sym("or"), al_sym("hm"), sexp(al_sym("or"), int64_t{2}, al_sym("sc"))),
                                        sexp(al_sym("+"), al_sym("p"), sexp(al_sym("shl"), al_sym("s4"), int64_t{1})),
                                        al_sym("st"),
                                        al_sym("in_blh")
                                      ),
                                      sexp(
                                        al_sym("call-void"),
                                        "rt_r5_vp8_lpf_hw",
                                        sexp(al_sym("or"), al_sym("hm"), sexp(al_sym("or"), int64_t{2}, al_sym("sc"))),
                                        sexp(al_sym("+"), al_sym("p"), sexp(al_sym("*"), int64_t{3}, al_sym("s4"))),
                                        al_sym("st"),
                                        al_sym("in_blh")
                                      )
                                    )
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym(">"), al_sym("mbx"), int64_t{0}),
                                sexp(
                                  al_sym("call-void"),
                                  "rt_w1r5_vp8_lpf_sw",
                                  int64_t{1},
                                  al_sym("p"),
                                  al_sym("st"),
                                  al_sym("sz"),
                                  al_sym("mb_blh")
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("sk"), int64_t{0}),
                                sexp(
                                  al_sym("progn"),
                                  sexp(
                                    al_sym("call-void"),
                                    "rt_w1r5_vp8_lpf_sw",
                                    int64_t{3},
                                    sexp(al_sym("+"), al_sym("p"), int64_t{4}),
                                    al_sym("st"),
                                    al_sym("sz"),
                                    al_sym("in_blh")
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("sz"), int64_t{16}),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("call-void"),
                                        "rt_w1r5_vp8_lpf_sw",
                                        int64_t{3},
                                        sexp(al_sym("+"), al_sym("p"), int64_t{8}),
                                        al_sym("st"),
                                        int64_t{16},
                                        al_sym("in_blh")
                                      ),
                                      sexp(
                                        al_sym("call-void"),
                                        "rt_w1r5_vp8_lpf_sw",
                                        int64_t{3},
                                        sexp(al_sym("+"), al_sym("p"), int64_t{12}),
                                        al_sym("st"),
                                        int64_t{16},
                                        al_sym("in_blh")
                                      )
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("!="), al_sym("do_top"), int64_t{0}),
                                sexp(
                                  al_sym("call-void"),
                                  "rt_w1r5_vp8_lpf_sw",
                                  int64_t{0},
                                  al_sym("p"),
                                  al_sym("st"),
                                  al_sym("sz"),
                                  al_sym("mb_blh")
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("sk"), int64_t{0}),
                                sexp(
                                  al_sym("progn"),
                                  sexp(
                                    al_sym("call-void"),
                                    "rt_w1r5_vp8_lpf_sw",
                                    int64_t{2},
                                    sexp(al_sym("+"), al_sym("p"), al_sym("s4")),
                                    al_sym("st"),
                                    al_sym("sz"),
                                    al_sym("in_blh")
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("sz"), int64_t{16}),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("call-void"),
                                        "rt_w1r5_vp8_lpf_sw",
                                        int64_t{2},
                                        sexp(al_sym("+"), al_sym("p"), sexp(al_sym("shl"), al_sym("s4"), int64_t{1})),
                                        al_sym("st"),
                                        int64_t{16},
                                        al_sym("in_blh")
                                      ),
                                      sexp(
                                        al_sym("call-void"),
                                        "rt_w1r5_vp8_lpf_sw",
                                        int64_t{2},
                                        sexp(al_sym("+"), al_sym("p"), sexp(al_sym("*"), int64_t{3}, al_sym("s4"))),
                                        al_sym("st"),
                                        int64_t{16},
                                        al_sym("in_blh")
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("mbx"), sexp(al_sym("+"), al_sym("mbx"), int64_t{1}))
                  )
                ),
                sexp(al_sym("set!"), al_sym("mby"), sexp(al_sym("+"), al_sym("mby"), int64_t{1}))
              )
            ),
            sexp(al_sym("set!"), al_sym("pl_i"), sexp(al_sym("+"), al_sym("pl_i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Whole-row VP8 Partition 0 intra-mode bool-decoder helper (flt=20 mode=8): writes meta[mb_w*20] directly into v8tab[1456..]!
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8_p0_row_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8_p0_row",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("p0_off"), al_sym("i64")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("send"), al_sym("i64")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("rlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{6})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("dlen"), int64_t{2440}),
            sexp(al_sym("<"), al_sym("p0_off"), int64_t{1456}),
            sexp(al_sym("u>"), al_sym("p0_off"), sexp(al_sym("-"), al_sym("dlen"), int64_t{984})),
            sexp(al_sym("<"), al_sym("send"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("send"), al_sym("rlen")),
            sexp(al_sym("u>"), al_sym("send"), int64_t{134217728})
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{64})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
            ),
            sexp(
              al_sym("rp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{14})
            ),
            sexp(
              al_sym("pos0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                al_sym("p0_off")
              )
            ),
            sexp(
              al_sym("rng0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("p0_off"), int64_t{16})
              )
            ),
            sexp(
              al_sym("bits0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("p0_off"), int64_t{24})
              )
            ),
            sexp(
              al_sym("mbw"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("p0_off"), int64_t{40})
              )
            ),
            sexp(al_sym("ok"), al_sym("i64"), int64_t{1}),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            sexp(al_sym("+"), al_sym("p0_off"), int64_t{56}),
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("pos0"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("pos0"), al_sym("send")),
              sexp(al_sym("<"), al_sym("rng0"), int64_t{128}),
              sexp(al_sym("u>"), al_sym("rng0"), int64_t{256}),
              sexp(al_sym("<"), al_sym("bits0"), int64_t{-8}),
              sexp(al_sym(">"), al_sym("bits0"), int64_t{52}),
              sexp(al_sym("<"), al_sym("mbw"), int64_t{1}),
              sexp(al_sym("u>"), al_sym("mbw"), int64_t{1024}),
              sexp(
                al_sym("u>"),
                sexp(al_sym("+"), int64_t{1456}, sexp(al_sym("*"), al_sym("mbw"), int64_t{20})),
                al_sym("p0_off")
              ),
              sexp(
                al_sym("u>"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("p0_off"), int64_t{984}),
                  sexp(al_sym("shl"), al_sym("mbw"), int64_t{2})
                ),
                al_sym("dlen")
              )
            ),
            sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{1}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("k"), int64_t{18}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("tv"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("dp")),
                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("p0_off"), int64_t{964}), al_sym("k"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<"), al_sym("tv"), int64_t{-9}),
                      sexp(al_sym(">"), al_sym("tv"), int64_t{8})
                    ),
                    sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                  )
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
              ),
              sexp(al_sym("set!"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("nt"), al_sym("i64"), sexp(al_sym("shl"), al_sym("mbw"), int64_t{2}))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("nt")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("u>"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("dp")),
                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("p0_off"), int64_t{984}), al_sym("k"))
                        )
                      ),
                      int64_t{9}
                    ),
                    sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{1}),
            sexp(
              al_sym("impl"),
              sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
              sexp(al_sym("windows"), sexp(al_sym("progn"))),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("fbm"),
                        al_sym("i64"),
                        sexp(al_sym("or"), int64_t{589824}, sexp(al_sym("shl"), al_sym("send"), int64_t{20}))
                      )
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_r5_vp8_lpf_hw",
                      al_sym("fbm"),
                      al_sym("dp"),
                      al_sym("rp"),
                      al_sym("p0_off")
                    )
                  )
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("fbm"),
                          al_sym("i64"),
                          sexp(al_sym("or"), int64_t{589824}, sexp(al_sym("shl"), al_sym("send"), int64_t{20}))
                        )
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_r5_vp8_lpf_hw",
                        al_sym("fbm"),
                        al_sym("dp"),
                        al_sym("rp"),
                        al_sym("p0_off")
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Checked R5 VP8 Lossy Macroblock Token Bool-Decoder (mode 0) + 4x4 IDCT Add (mode 1/2/3) + Row/Plane (mode 4..8) (flt 20).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("bpp_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("doff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("roff_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("poff_v")),
                    sexp(al_sym("val->i64"), al_sym("rb_v"))
                  )
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("mode"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
          ),
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("roff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
          ),
          sexp(
            al_sym("poff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
          ),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("mode"), int64_t{8}),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("mode"), int64_t{8}),
          sexp(
            al_sym("tailcall"),
            "rt_w1r5_vp8_p0_row",
            al_sym("dst"),
            al_sym("doff"),
            al_sym("raw"),
            al_sym("roff"),
            al_sym("affine")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("mode"), int64_t{7}),
          sexp(
            al_sym("tailcall"),
            "rt_w1r5_vp8_lpf_plane",
            al_sym("dst"),
            al_sym("doff"),
            al_sym("raw"),
            al_sym("roff"),
            al_sym("poff"),
            al_sym("rb"),
            al_sym("affine")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("mode"), int64_t{5}),
            sexp(al_sym("=="), al_sym("mode"), int64_t{6})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{248}
                )
              ),
              sexp(al_sym("tailcall"), "rt_err_type_val")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("rlen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
                ),
                sexp(al_sym("kind"), al_sym("i64"), sexp(al_sym("and"), al_sym("poff"), int64_t{3})),
                sexp(
                  al_sym("ht"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("poff"), int64_t{2}), int64_t{1})
                ),
                sexp(al_sym("mbw"), al_sym("i64"), sexp(al_sym("shr"), al_sym("poff"), int64_t{4})),
                sexp(al_sym("dn"), al_sym("i64"), al_sym("rb")),
                sexp(al_sym("stride"), al_sym("i64"), al_sym("roff")),
                sexp(
                  al_sym("pxh"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("kind"), int64_t{0}),
                    int64_t{16},
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("mbb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("+"), int64_t{71}, sexp(al_sym("shl"), al_sym("mbw"), int64_t{1})),
                    int64_t{-8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym(">"), al_sym("kind"), int64_t{2}),
                  sexp(al_sym("<"), al_sym("mbw"), int64_t{1}),
                  sexp(al_sym("u>"), al_sym("mbw"), int64_t{1024}),
                  sexp(al_sym("<"), al_sym("dn"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("dn"), al_sym("mbw")),
                  sexp(al_sym("<"), al_sym("stride"), sexp(al_sym("*"), al_sym("mbw"), al_sym("pxh"))),
                  sexp(al_sym("u>"), al_sym("stride"), int64_t{32767}),
                  sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ht"), int64_t{0}),
                    sexp(al_sym("u<"), al_sym("doff"), al_sym("stride"))
                  ),
                  sexp(
                    al_sym("u>"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("pxh"), int64_t{1}), al_sym("stride")),
                      sexp(al_sym("*"), al_sym("mbw"), al_sym("pxh"))
                    ),
                    sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))
                  ),
                  sexp(
                    al_sym("u>"),
                    sexp(al_sym("+"), int64_t{1456}, sexp(al_sym("*"), al_sym("mbw"), int64_t{20})),
                    al_sym("plen")
                  ),
                  sexp(
                    al_sym("u>"),
                    sexp(al_sym("+"), al_sym("mbb"), sexp(al_sym("*"), al_sym("dn"), int64_t{896})),
                    al_sym("rlen")
                  )
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("dn"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("dst"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(al_sym("+"), int64_t{1}, sexp(al_sym("*"), al_sym("dn"), int64_t{4}))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("in_p"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                        sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                        sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                          int64_t{1}
                        )
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("out"),
                    al_sym("val"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                      al_sym("dst"),
                      sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                    )
                  ),
                  sexp(
                    al_sym("dp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                      al_sym("doff")
                    )
                  ),
                  sexp(
                    al_sym("rp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11})
                  ),
                  sexp(
                    al_sym("pp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                  sexp(al_sym("windows"), sexp(al_sym("progn"))),
                  sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("arg"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                al_sym("kind"),
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("shl"), al_sym("ht"), int64_t{2}),
                                  sexp(
                                    al_sym("or"),
                                    sexp(al_sym("shl"), al_sym("mbw"), int64_t{4}),
                                    sexp(
                                      al_sym("or"),
                                      sexp(al_sym("shl"), al_sym("dn"), int64_t{16}),
                                      sexp(al_sym("shl"), al_sym("stride"), int64_t{28})
                                    )
                                  )
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_r5_vp8_lpf_hw",
                            sexp(al_sym("or"), int64_t{458752}, sexp(al_sym("shl"), al_sym("arg"), int64_t{19})),
                            al_sym("dp"),
                            al_sym("rp"),
                            al_sym("pp")
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
            sexp(al_sym("=="), al_sym("mode"), int64_t{4})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_err_type_val")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("rlen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{6})
                ),
                sexp(
                  al_sym("mbw0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                    al_sym("rb"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("st_off"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                    sexp(al_sym("*"), int64_t{1152}, al_sym("mbw0")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("lf_off"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), al_sym("st_off"), int64_t{96}),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("mbw0"), int64_t{1}), int64_t{7}),
                        int64_t{-8}
                      )
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("poff"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("roff"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
                  sexp(al_sym("u>"), al_sym("roff"), int64_t{134217728}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u>"), al_sym("doff"), int64_t{1}),
                      sexp(al_sym("<"), al_sym("mbw0"), int64_t{1}),
                      sexp(al_sym("u>"), al_sym("mbw0"), int64_t{1024}),
                      sexp(
                        al_sym("u>"),
                        sexp(al_sym("+"), al_sym("lf_off"), sexp(al_sym("shl"), al_sym("mbw0"), int64_t{2})),
                        al_sym("dlen")
                      ),
                      sexp(
                        al_sym("u>"),
                        sexp(al_sym("+"), int64_t{1456}, sexp(al_sym("*"), al_sym("mbw0"), int64_t{20})),
                        al_sym("plen")
                      )
                    ),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), al_sym("doff"), int64_t{0}),
                      sexp(al_sym("<"), al_sym("dlen"), int64_t{64}),
                      sexp(al_sym("<"), al_sym("plen"), int64_t{1456})
                    )
                  )
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{128})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("in_p"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                        sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                          int64_t{1}
                        )
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("out"),
                    al_sym("val"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                      al_sym("dst"),
                      sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                    )
                  ),
                  sexp(
                    al_sym("dp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
                  ),
                  sexp(al_sym("sp"), al_sym("i64"), sexp(al_sym("+"), al_sym("dp"), al_sym("st_off"))),
                  sexp(
                    al_sym("rp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{14})
                  ),
                  sexp(
                    al_sym("pp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11})
                  ),
                  sexp(
                    al_sym("pos0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
                  ),
                  sexp(
                    al_sym("rng0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{16})
                  ),
                  sexp(
                    al_sym("bits0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{24})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sp")),
                  int64_t{56},
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("ok"), al_sym("i64"), int64_t{1}),
                    sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<"), al_sym("pos0"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("pos0"), al_sym("roff")),
                      sexp(al_sym("<"), al_sym("rng0"), int64_t{128}),
                      sexp(al_sym("u>"), al_sym("rng0"), int64_t{256}),
                      sexp(al_sym("<"), al_sym("bits0"), int64_t{-8}),
                      sexp(al_sym(">"), al_sym("bits0"), int64_t{52})
                    ),
                    sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{4}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("mbw"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{32})
                        ),
                        sexp(
                          al_sym("mbb"),
                          al_sym("i64"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("+"), int64_t{71}, sexp(al_sym("shl"), al_sym("mbw"), int64_t{1})),
                            int64_t{-8}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("<"), al_sym("mbw"), int64_t{1}),
                          sexp(al_sym("u>"), al_sym("mbw"), int64_t{1024}),
                          sexp(
                            al_sym("u>"),
                            sexp(al_sym("+"), int64_t{1456}, sexp(al_sym("*"), al_sym("mbw"), int64_t{20})),
                            al_sym("plen")
                          ),
                          sexp(
                            al_sym("u>"),
                            sexp(al_sym("+"), al_sym("mbb"), sexp(al_sym("*"), al_sym("mbw"), int64_t{896})),
                            al_sym("dlen")
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                      )
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("k"), int64_t{16}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("u>"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                              sexp(al_sym("+"), int64_t{1312}, al_sym("k"))
                            )
                          ),
                          int64_t{15}
                        ),
                        sexp(
                          al_sym("u>"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                              sexp(al_sym("+"), int64_t{1328}, al_sym("k"))
                            )
                          ),
                          int64_t{231}
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  ),
                  sexp(al_sym("set!"), al_sym("k"), int64_t{0}),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("k"), int64_t{25}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("nzb"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                              sexp(al_sym("+"), int64_t{1344}, al_sym("k"))
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("u>"), sexp(al_sym("and"), al_sym("nzb"), int64_t{15}), int64_t{8}),
                          sexp(al_sym("u>"), sexp(al_sym("shr"), al_sym("nzb"), int64_t{4}), int64_t{8})
                        ),
                        sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ok"), int64_t{1}),
                    sexp(
                      al_sym("impl"),
                      sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                      sexp(al_sym("windows"), sexp(al_sym("progn"))),
                      sexp(
                        al_sym("aarch64"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                            sexp(
                              al_sym("!="),
                              sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                              int64_t{0}
                            )
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("fbm"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("or"),
                                  int64_t{65536},
                                  sexp(
                                    al_sym("or"),
                                    sexp(al_sym("shl"), al_sym("doff"), int64_t{20}),
                                    sexp(
                                      al_sym("or"),
                                      sexp(al_sym("shl"), al_sym("mbw0"), int64_t{21}),
                                      sexp(al_sym("shl"), al_sym("roff"), int64_t{32})
                                    )
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("call-void"),
                              "rt_r5_vp8_lpf_hw",
                              al_sym("fbm"),
                              al_sym("dp"),
                              al_sym("rp"),
                              al_sym("pp")
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("portable"),
                        sexp(
                          al_sym("let"),
                          sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("fbm"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("mode"), int64_t{4}),
                                    sexp(al_sym("or"), int64_t{327680}, sexp(al_sym("shl"), al_sym("roff"), int64_t{19})),
                                    sexp(
                                      al_sym("or"),
                                      int64_t{65536},
                                      sexp(
                                        al_sym("or"),
                                        sexp(al_sym("shl"), al_sym("doff"), int64_t{20}),
                                        sexp(
                                          al_sym("or"),
                                          sexp(al_sym("shl"), al_sym("mbw0"), int64_t{21}),
                                          sexp(al_sym("shl"), al_sym("roff"), int64_t{32})
                                        )
                                      )
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("call-void"),
                                "rt_r5_vp8_lpf_hw",
                                al_sym("fbm"),
                                al_sym("dp"),
                                al_sym("rp"),
                                al_sym("pp")
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{248}
                )
              ),
              sexp(al_sym("tailcall"), "rt_err_type_val")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("rlen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
                ),
                sexp(al_sym("stride"), al_sym("i64"), al_sym("roff")),
                sexp(
                  al_sym("hpx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                    int64_t{16},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                      int64_t{8},
                      int64_t{4}
                    )
                  )
                ),
                sexp(al_sym("wpx"), al_sym("i64"), al_sym("hpx"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("rlen"), int64_t{896}),
                  sexp(al_sym("u>"), al_sym("poff"), sexp(al_sym("-"), al_sym("rlen"), int64_t{896})),
                  sexp(al_sym("<"), al_sym("stride"), al_sym("wpx")),
                  sexp(al_sym("u>"), al_sym("stride"), int64_t{65536}),
                  sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
                  sexp(
                    al_sym("u>"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("hpx"), int64_t{1}), al_sym("stride")),
                      al_sym("wpx")
                    ),
                    sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("rb"), int64_t{16}),
                      sexp(al_sym("!="), al_sym("rb"), int64_t{20})
                    )
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{3}),
                    sexp(al_sym("u>"), al_sym("rb"), int64_t{23})
                  )
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{16})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("in_p"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                        sexp(al_sym("!="), al_sym("dw"), al_sym("rw")),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                          int64_t{1}
                        )
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("out"),
                    al_sym("val"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                      al_sym("dst"),
                      sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                    )
                  ),
                  sexp(
                    al_sym("dp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                      al_sym("doff")
                    )
                  ),
                  sexp(
                    al_sym("rp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{11}),
                      al_sym("poff")
                    )
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                  sexp(al_sym("windows"), sexp(al_sym("progn"))),
                  sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("fbm"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                int64_t{196608},
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("shl"), al_sym("mode"), int64_t{20}),
                                  sexp(
                                    al_sym("shl"),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                                      int64_t{0},
                                      al_sym("rb")
                                    ),
                                    int64_t{23}
                                  )
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_r5_vp8_lpf_hw",
                            al_sym("fbm"),
                            al_sym("dp"),
                            al_sym("rp"),
                            al_sym("stride")
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            )
          )
        )
      )
    )
  );
}

/// Checked PNG row unfilter core (flt 0..6 ONLY; zero references to JPEG/WebP/color/inflate extensions).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_png_core_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_png_core",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rtg"), al_sym("i64"), sexp(al_sym("and"), al_sym("rw"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("rtg"), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_err_type_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("flt_v")),
                sexp(al_sym("val->i64"), al_sym("bpp_v"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("doff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("roff_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("poff_v")),
                    sexp(al_sym("val->i64"), al_sym("rb_v"))
                  )
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("flt"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3})
            ),
            sexp(
              al_sym("bpp"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
            ),
            sexp(
              al_sym("doff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
            ),
            sexp(
              al_sym("roff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
            ),
            sexp(
              al_sym("poff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
            ),
            sexp(
              al_sym("rb"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
            ),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
            ),
            sexp(
              al_sym("plen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
            ),
            sexp(
              al_sym("rlen"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{6}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
              )
            ),
            sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
            sexp(
              al_sym("bpp_ok"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("bpp"), int64_t{1}),
                  sexp(al_sym("=="), al_sym("bpp"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("bpp"), int64_t{3}),
                  sexp(al_sym("=="), al_sym("bpp"), int64_t{4}),
                  sexp(al_sym("=="), al_sym("bpp"), int64_t{6}),
                  sexp(al_sym("=="), al_sym("bpp"), int64_t{8})
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("uprev"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("flt"), int64_t{2}),
                  sexp(al_sym("<="), al_sym("flt"), int64_t{4})
                ),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("flt"), int64_t{6}),
              sexp(al_sym("=="), al_sym("bpp_ok"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
              sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
              sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
              sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))),
              sexp(al_sym("u>"), al_sym("poff"), al_sym("plen")),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("uprev"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")))
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("dst"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("rb"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p_ov"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("uprev"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("pw")),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<"), al_sym("poff"), al_sym("doff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("poff")), al_sym("rb"))
                      ),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<="), al_sym("doff"), al_sym("poff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("poff"), al_sym("doff")), al_sym("rb"))
                      )
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("r_bwd"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("rtg"), int64_t{5}),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("rw")),
                    sexp(al_sym("u<"), al_sym("roff"), al_sym("doff")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("roff")), al_sym("rb"))
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("p_ov"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("r_bwd"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst"),
                  sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                  al_sym("doff")
                )
              ),
              sexp(
                al_sym("rp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), al_sym("raw")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                      int64_t{14},
                      int64_t{11}
                    )
                  ),
                  al_sym("roff")
                )
              ),
              sexp(
                al_sym("pp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11}),
                  al_sym("poff")
                )
              ),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("flt"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("dp"), al_sym("rp")),
                sexp(al_sym("set!"), al_sym("done"), al_sym("rb")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("val->i64"), al_sym("out")),
                      sexp(al_sym("val->i64"), al_sym("raw"))
                    ),
                    sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("doff"), al_sym("rb")), al_sym("roff")),
                    sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("roff"), al_sym("rb")), al_sym("doff"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("i64->ptr"), al_sym("rp")),
                      al_sym("rb")
                    ),
                    sexp(al_sym("set!"), al_sym("done"), al_sym("rb"))
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("disj"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("val->i64"), al_sym("out")),
                          sexp(al_sym("val->i64"), al_sym("raw"))
                        ),
                        sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("doff"), al_sym("rb")), al_sym("roff")),
                        sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("roff"), al_sym("rb")), al_sym("doff"))
                      ),
                      int64_t{4096},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("fb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      al_sym("flt"),
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("bpp"), int64_t{4}), al_sym("disj"))
                    )
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(
                    al_sym("wasm32"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("hd"),
                            al_sym("i64"),
                            sexp(
                              al_sym("call"),
                              "rt_r5_png_unfilter_hw",
                              sexp(al_sym("or"), al_sym("fb"), int64_t{256}),
                              al_sym("dp"),
                              al_sym("rp"),
                              al_sym("pp"),
                              al_sym("rb")
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                          sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                        )
                      )
                    )
                  ),
                  sexp(al_sym("windows"), sexp(al_sym("progn"))),
                  sexp(
                    al_sym("aarch64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("hd"),
                            al_sym("i64"),
                            sexp(
                              al_sym("call"),
                              "rt_r5_png_unfilter_hw",
                              sexp(al_sym("or"), al_sym("fb"), int64_t{256}),
                              al_sym("dp"),
                              al_sym("rp"),
                              al_sym("pp"),
                              al_sym("rb")
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                          sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(
                              al_sym("hm"),
                              al_sym("i64"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                                int64_t{2},
                                int64_t{1}
                              )
                            ),
                            sexp(
                              al_sym("hd"),
                              al_sym("i64"),
                              sexp(
                                al_sym("call"),
                                "rt_r5_png_unfilter_hw",
                                sexp(al_sym("or"), al_sym("fb"), sexp(al_sym("shl"), al_sym("hm"), int64_t{8})),
                                al_sym("dp"),
                                al_sym("rp"),
                                al_sym("pp"),
                                al_sym("rb")
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                            sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("done"), al_sym("rb")),
              sexp(
                al_sym("call-void"),
                "rt_w1r5_png_unfilter_sw",
                al_sym("flt"),
                al_sym("bpp"),
                al_sym("dp"),
                al_sym("rp"),
                al_sym("pp"),
                al_sym("rb"),
                al_sym("done")
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// General fallback R5 dispatcher (used only when flt is unknown at compile time or via `apply`).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_png_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_png_unfilter",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(
          al_sym("=="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("u>"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3}),
          int64_t{6}
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("f0"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("f0"), int64_t{13}),
          sexp(
            al_sym("tailcall"),
            "rt_w1r5_inflate_ext",
            al_sym("flt_v"),
            al_sym("bpp_v"),
            al_sym("dst"),
            al_sym("doff_v"),
            al_sym("raw"),
            al_sym("roff_v"),
            al_sym("prev"),
            al_sym("poff_v"),
            al_sym("rb_v"),
            al_sym("affine")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("f0"), int64_t{14}),
            sexp(
              al_sym("tailcall"),
              "rt_w1r5_jpeg_emit_ext",
              al_sym("flt_v"),
              al_sym("bpp_v"),
              al_sym("dst"),
              al_sym("doff_v"),
              al_sym("raw"),
              al_sym("roff_v"),
              al_sym("prev"),
              al_sym("poff_v"),
              al_sym("rb_v"),
              al_sym("affine")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("f0"), int64_t{15}),
              sexp(
                al_sym("tailcall"),
                "rt_w1r5_jpeg_enc_row_ext",
                al_sym("flt_v"),
                al_sym("bpp_v"),
                al_sym("dst"),
                al_sym("doff_v"),
                al_sym("raw"),
                al_sym("roff_v"),
                al_sym("prev"),
                al_sym("poff_v"),
                al_sym("rb_v"),
                al_sym("affine")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("f0"), int64_t{16}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1r5_jpeg_dec_ext",
                  al_sym("flt_v"),
                  al_sym("bpp_v"),
                  al_sym("dst"),
                  al_sym("doff_v"),
                  al_sym("raw"),
                  al_sym("roff_v"),
                  al_sym("prev"),
                  al_sym("poff_v"),
                  al_sym("rb_v"),
                  al_sym("affine")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("f0"), int64_t{17}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1r5_vp8l_dec_ext",
                    al_sym("flt_v"),
                    al_sym("bpp_v"),
                    al_sym("dst"),
                    al_sym("doff_v"),
                    al_sym("raw"),
                    al_sym("roff_v"),
                    al_sym("prev"),
                    al_sym("poff_v"),
                    al_sym("rb_v"),
                    al_sym("affine")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("f0"), int64_t{18}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1r5_vp8l_xform_u8_ext",
                      al_sym("flt_v"),
                      al_sym("bpp_v"),
                      al_sym("dst"),
                      al_sym("doff_v"),
                      al_sym("raw"),
                      al_sym("roff_v"),
                      al_sym("prev"),
                      al_sym("poff_v"),
                      al_sym("rb_v"),
                      al_sym("affine")
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("f0"), int64_t{19}),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1r5_jpeg_prog_ext",
                        al_sym("flt_v"),
                        al_sym("bpp_v"),
                        al_sym("dst"),
                        al_sym("doff_v"),
                        al_sym("raw"),
                        al_sym("roff_v"),
                        al_sym("prev"),
                        al_sym("poff_v"),
                        al_sym("rb_v"),
                        al_sym("affine")
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("f0"), int64_t{20}),
                        sexp(
                          al_sym("tailcall"),
                          "rt_w1r5_vp8_ext",
                          al_sym("flt_v"),
                          al_sym("bpp_v"),
                          al_sym("dst"),
                          al_sym("doff_v"),
                          al_sym("raw"),
                          al_sym("roff_v"),
                          al_sym("prev"),
                          al_sym("poff_v"),
                          al_sym("rb_v"),
                          al_sym("affine")
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym(">="), al_sym("f0"), int64_t{9}),
                            sexp(al_sym("<="), al_sym("f0"), int64_t{11})
                          ),
                          sexp(
                            al_sym("tailcall"),
                            "rt_w1r5_color_ext",
                            al_sym("flt_v"),
                            al_sym("bpp_v"),
                            al_sym("dst"),
                            al_sym("doff_v"),
                            al_sym("raw"),
                            al_sym("roff_v"),
                            al_sym("prev"),
                            al_sym("poff_v"),
                            al_sym("rb_v"),
                            al_sym("affine")
                          ),
                          sexp(
                            al_sym("tailcall"),
                            "rt_w1r5_media_ext",
                            al_sym("flt_v"),
                            al_sym("bpp_v"),
                            al_sym("dst"),
                            al_sym("doff_v"),
                            al_sym("raw"),
                            al_sym("roff_v"),
                            al_sym("prev"),
                            al_sym("poff_v"),
                            al_sym("rb_v"),
                            al_sym("affine")
                          )
                        )
                      )
                    )
                  )
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("tailcall"),
      "rt_w1r5_png_core",
      al_sym("flt_v"),
      al_sym("bpp_v"),
      al_sym("dst"),
      al_sym("doff_v"),
      al_sym("raw"),
      al_sym("roff_v"),
      al_sym("prev"),
      al_sym("poff_v"),
      al_sym("rb_v"),
      al_sym("affine")
    )
  );
}

/// Portable helper: byte-wise floor average of two packed u32 ARGB words.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8l_avg2_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8l_avg2",
    sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("+"),
        sexp(al_sym("and"), al_sym("a"), al_sym("b")),
        sexp(
          al_sym("and"),
          sexp(al_sym("shr"), sexp(al_sym("xor"), al_sym("a"), al_sym("b")), int64_t{1}),
          int64_t{2139062143}
        )
      )
    )
  );
}

/// Portable helper: byte-wise modular add of two packed u32 ARGB words.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8l_add_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8l_add",
    sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("and"),
        sexp(
          al_sym("xor"),
          sexp(
            al_sym("+"),
            sexp(al_sym("and"), al_sym("a"), int64_t{2139062143}),
            sexp(al_sym("and"), al_sym("b"), int64_t{2139062143})
          ),
          sexp(
            al_sym("and"),
            sexp(al_sym("xor"), al_sym("a"), al_sym("b")),
            int64_t{2155905152LL}
          )
        ),
        int64_t{4294967295LL}
      )
    )
  );
}

/// Portable helper: sum of absolute channel differences between two packed u32 ARGB words.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8l_sad_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8l_sad",
    sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("d0"),
          al_sym("i64"),
          sexp(
            al_sym("-"),
            sexp(al_sym("and"), al_sym("a"), int64_t{255}),
            sexp(al_sym("and"), al_sym("b"), int64_t{255})
          )
        ),
        sexp(
          al_sym("d1"),
          al_sym("i64"),
          sexp(
            al_sym("-"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("a"), int64_t{8}), int64_t{255}),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("b"), int64_t{8}), int64_t{255})
          )
        ),
        sexp(
          al_sym("d2"),
          al_sym("i64"),
          sexp(
            al_sym("-"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("a"), int64_t{16}), int64_t{255}),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("b"), int64_t{16}), int64_t{255})
          )
        ),
        sexp(
          al_sym("d3"),
          al_sym("i64"),
          sexp(
            al_sym("-"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("a"), int64_t{24}), int64_t{255}),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("b"), int64_t{24}), int64_t{255})
          )
        ),
        sexp(
          al_sym("s0"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("d0"), int64_t{0}),
            sexp(al_sym("-"), int64_t{0}, al_sym("d0")),
            al_sym("d0")
          )
        ),
        sexp(
          al_sym("s1"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("d1"), int64_t{0}),
            sexp(al_sym("-"), int64_t{0}, al_sym("d1")),
            al_sym("d1")
          )
        ),
        sexp(
          al_sym("s2"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("d2"), int64_t{0}),
            sexp(al_sym("-"), int64_t{0}, al_sym("d2")),
            al_sym("d2")
          )
        ),
        sexp(
          al_sym("s3"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("d3"), int64_t{0}),
            sexp(al_sym("-"), int64_t{0}, al_sym("d3")),
            al_sym("d3")
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("+"),
          sexp(al_sym("+"), al_sym("s0"), al_sym("s1")),
          sexp(al_sym("+"), al_sym("s2"), al_sym("s3"))
        )
      )
    )
  );
}

/// Portable helper: ClampAddSubtractFull (mode 12) or ClampAddSubtractHalf (mode 13) per channel.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8l_clamp_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8l_clamp",
    sexp(
      sexp(al_sym("mode"), al_sym("i64")),
      sexp(al_sym("l"), al_sym("i64")),
      sexp(al_sym("tp"), al_sym("i64")),
      sexp(al_sym("tl"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("out"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("sh"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("sh"), int64_t{32}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("lc"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("l"), al_sym("sh")), int64_t{255})
            ),
            sexp(
              al_sym("tc"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("tp"), al_sym("sh")), int64_t{255})
            ),
            sexp(
              al_sym("tlc"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("tl"), al_sym("sh")), int64_t{255})
            ),
            sexp(al_sym("v"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("mode"), int64_t{12}),
            sexp(
              al_sym("set!"),
              al_sym("v"),
              sexp(al_sym("-"), sexp(al_sym("+"), al_sym("lc"), al_sym("tc")), al_sym("tlc"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("av"),
                  al_sym("i64"),
                  sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("lc"), al_sym("tc")), int64_t{1})
                ),
                sexp(al_sym("df"), al_sym("i64"), sexp(al_sym("-"), al_sym("av"), al_sym("tlc"))),
                sexp(
                  al_sym("tr"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("df"), int64_t{0}),
                    sexp(
                      al_sym("-"),
                      int64_t{0},
                      sexp(al_sym("shr"), sexp(al_sym("-"), int64_t{0}, al_sym("df")), int64_t{1})
                    ),
                    sexp(al_sym("shr"), al_sym("df"), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("v"), sexp(al_sym("+"), al_sym("av"), al_sym("tr")))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("v"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("v"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("v"), int64_t{255}),
            sexp(al_sym("set!"), al_sym("v"), int64_t{255})
          ),
          sexp(
            al_sym("set!"),
            al_sym("out"),
            sexp(al_sym("or"), al_sym("out"), sexp(al_sym("shl"), al_sym("v"), al_sym("sh")))
          )
        ),
        sexp(al_sym("set!"), al_sym("sh"), sexp(al_sym("+"), al_sym("sh"), int64_t{8}))
      ),
      sexp(al_sym("ret"), al_sym("out"))
    )
  );
}

/// Portable exact scalar VP8L inverse transform (op 0..14) on live LE 0xAARRGGBB i32-vec payload.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8l_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8l_xform_sw",
    sexp(
      sexp(al_sym("op"), al_sym("i64")),
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("pp"), al_sym("i64")),
      sexp(al_sym("px"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("op"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("px")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{2})),
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                    al_sym("off")
                  )
                )
              ),
              sexp(
                al_sym("g"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{8}), int64_t{255})
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("and"), al_sym("w"), int64_t{255}), al_sym("g")),
                  int64_t{255}
                )
              ),
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{16}), int64_t{255}),
                    al_sym("g")
                  ),
                  int64_t{255}
                )
              ),
              sexp(
                al_sym("nw"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("and"), al_sym("w"), int64_t{4278255360LL}),
                  sexp(al_sym("or"), al_sym("b"), sexp(al_sym("shl"), al_sym("r"), int64_t{16}))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              al_sym("off"),
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("nw"))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{14}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{0})
                )
              ),
              sexp(
                al_sym("g2r"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("k"), int64_t{255}), int64_t{56}),
                  int64_t{56}
                )
              ),
              sexp(
                al_sym("g2b"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("k"), int64_t{8}), int64_t{255}),
                    int64_t{56}
                  ),
                  int64_t{56}
                )
              ),
              sexp(
                al_sym("r2b"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("k"), int64_t{16}), int64_t{255}),
                    int64_t{56}
                  ),
                  int64_t{56}
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("px")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{2})),
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("dp")),
                        al_sym("off")
                      )
                    )
                  ),
                  sexp(
                    al_sym("gs"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sar"),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{8}), int64_t{255}),
                        int64_t{56}
                      ),
                      int64_t{56}
                    )
                  ),
                  sexp(
                    al_sym("r"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{16}), int64_t{255}),
                        sexp(al_sym("sar"), sexp(al_sym("*"), al_sym("g2r"), al_sym("gs")), int64_t{5})
                      ),
                      int64_t{255}
                    )
                  ),
                  sexp(
                    al_sym("rs"),
                    al_sym("i64"),
                    sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("r"), int64_t{56}), int64_t{56})
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("and"), al_sym("w"), int64_t{255}),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("sar"), sexp(al_sym("*"), al_sym("g2b"), al_sym("gs")), int64_t{5}),
                          sexp(al_sym("sar"), sexp(al_sym("*"), al_sym("r2b"), al_sym("rs")), int64_t{5})
                        )
                      ),
                      int64_t{255}
                    )
                  ),
                  sexp(
                    al_sym("nw"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("and"), al_sym("w"), int64_t{4278255360LL}),
                      sexp(al_sym("or"), al_sym("b"), sexp(al_sym("shl"), al_sym("r"), int64_t{16}))
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                  al_sym("off"),
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("nw"))
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("px")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{2})),
                sexp(
                  al_sym("res"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      al_sym("off")
                    )
                  )
                ),
                sexp(al_sym("p"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("op"), int64_t{1}),
                sexp(
                  al_sym("set!"),
                  al_sym("p"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("-"), al_sym("off"), int64_t{4})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{2}),
                  sexp(
                    al_sym("set!"),
                    al_sym("p"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("pp")),
                        sexp(al_sym("+"), al_sym("off"), int64_t{4})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{3}),
                    sexp(
                      al_sym("set!"),
                      al_sym("p"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("pp")),
                          sexp(al_sym("+"), al_sym("off"), int64_t{8})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("op"), int64_t{4}),
                      sexp(
                        al_sym("set!"),
                        al_sym("p"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("pp")),
                            al_sym("off")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("op"), int64_t{5}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("l"),
                              al_sym("i64"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                                  sexp(al_sym("-"), al_sym("off"), int64_t{4})
                                )
                              )
                            ),
                            sexp(
                              al_sym("tp"),
                              al_sym("i64"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("pp")),
                                  sexp(al_sym("+"), al_sym("off"), int64_t{4})
                                )
                              )
                            ),
                            sexp(
                              al_sym("tr"),
                              al_sym("i64"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("pp")),
                                  sexp(al_sym("+"), al_sym("off"), int64_t{8})
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("p"),
                            sexp(
                              al_sym("call"),
                              "rt_w1r5_vp8l_avg2",
                              sexp(al_sym("call"), "rt_w1r5_vp8l_avg2", al_sym("l"), al_sym("tr")),
                              al_sym("tp")
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("op"), int64_t{6}),
                          sexp(
                            al_sym("set!"),
                            al_sym("p"),
                            sexp(
                              al_sym("call"),
                              "rt_w1r5_vp8l_avg2",
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                                  sexp(al_sym("-"), al_sym("off"), int64_t{4})
                                )
                              ),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("pp")),
                                  al_sym("off")
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("op"), int64_t{7}),
                            sexp(
                              al_sym("set!"),
                              al_sym("p"),
                              sexp(
                                al_sym("call"),
                                "rt_w1r5_vp8l_avg2",
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i32"),
                                    sexp(al_sym("i64->ptr"), al_sym("dp")),
                                    sexp(al_sym("-"), al_sym("off"), int64_t{4})
                                  )
                                ),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i32"),
                                    sexp(al_sym("i64->ptr"), al_sym("pp")),
                                    sexp(al_sym("+"), al_sym("off"), int64_t{4})
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("op"), int64_t{8}),
                              sexp(
                                al_sym("set!"),
                                al_sym("p"),
                                sexp(
                                  al_sym("call"),
                                  "rt_w1r5_vp8l_avg2",
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("load"),
                                      al_sym("i32"),
                                      sexp(al_sym("i64->ptr"), al_sym("pp")),
                                      al_sym("off")
                                    )
                                  ),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("load"),
                                      al_sym("i32"),
                                      sexp(al_sym("i64->ptr"), al_sym("pp")),
                                      sexp(al_sym("+"), al_sym("off"), int64_t{4})
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("op"), int64_t{9}),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("p"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_w1r5_vp8l_avg2",
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i32"),
                                        sexp(al_sym("i64->ptr"), al_sym("pp")),
                                        sexp(al_sym("+"), al_sym("off"), int64_t{4})
                                      )
                                    ),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i32"),
                                        sexp(al_sym("i64->ptr"), al_sym("pp")),
                                        sexp(al_sym("+"), al_sym("off"), int64_t{8})
                                      )
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("=="), al_sym("op"), int64_t{10}),
                                  sexp(
                                    al_sym("let"),
                                    sexp(
                                      sexp(
                                        al_sym("a1"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("call"),
                                          "rt_w1r5_vp8l_avg2",
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i32"),
                                              sexp(al_sym("i64->ptr"), al_sym("dp")),
                                              sexp(al_sym("-"), al_sym("off"), int64_t{4})
                                            )
                                          ),
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i32"),
                                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                                              al_sym("off")
                                            )
                                          )
                                        )
                                      ),
                                      sexp(
                                        al_sym("a2"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("call"),
                                          "rt_w1r5_vp8l_avg2",
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i32"),
                                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                                              sexp(al_sym("+"), al_sym("off"), int64_t{4})
                                            )
                                          ),
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i32"),
                                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                                              sexp(al_sym("+"), al_sym("off"), int64_t{8})
                                            )
                                          )
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("set!"),
                                      al_sym("p"),
                                      sexp(al_sym("call"), "rt_w1r5_vp8l_avg2", al_sym("a1"), al_sym("a2"))
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("op"), int64_t{11}),
                                    sexp(
                                      al_sym("let*"),
                                      sexp(
                                        sexp(
                                          al_sym("l"),
                                          al_sym("i64"),
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i32"),
                                              sexp(al_sym("i64->ptr"), al_sym("dp")),
                                              sexp(al_sym("-"), al_sym("off"), int64_t{4})
                                            )
                                          )
                                        ),
                                        sexp(
                                          al_sym("tl"),
                                          al_sym("i64"),
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i32"),
                                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                                              al_sym("off")
                                            )
                                          )
                                        ),
                                        sexp(
                                          al_sym("tp"),
                                          al_sym("i64"),
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i32"),
                                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                                              sexp(al_sym("+"), al_sym("off"), int64_t{4})
                                            )
                                          )
                                        ),
                                        sexp(
                                          al_sym("pl"),
                                          al_sym("i64"),
                                          sexp(al_sym("call"), "rt_w1r5_vp8l_sad", al_sym("tp"), al_sym("tl"))
                                        ),
                                        sexp(
                                          al_sym("pt"),
                                          al_sym("i64"),
                                          sexp(al_sym("call"), "rt_w1r5_vp8l_sad", al_sym("l"), al_sym("tl"))
                                        )
                                      ),
                                      sexp(
                                        al_sym("set!"),
                                        al_sym("p"),
                                        sexp(
                                          al_sym("if"),
                                          sexp(al_sym("<"), al_sym("pl"), al_sym("pt")),
                                          al_sym("l"),
                                          al_sym("tp")
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("let"),
                                      sexp(
                                        sexp(
                                          al_sym("l"),
                                          al_sym("i64"),
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i32"),
                                              sexp(al_sym("i64->ptr"), al_sym("dp")),
                                              sexp(al_sym("-"), al_sym("off"), int64_t{4})
                                            )
                                          )
                                        ),
                                        sexp(
                                          al_sym("tl"),
                                          al_sym("i64"),
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i32"),
                                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                                              al_sym("off")
                                            )
                                          )
                                        ),
                                        sexp(
                                          al_sym("tp"),
                                          al_sym("i64"),
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i32"),
                                              sexp(al_sym("i64->ptr"), al_sym("pp")),
                                              sexp(al_sym("+"), al_sym("off"), int64_t{4})
                                            )
                                          )
                                        )
                                      ),
                                      sexp(
                                        al_sym("set!"),
                                        al_sym("p"),
                                        sexp(
                                          al_sym("call"),
                                          "rt_w1r5_vp8l_clamp",
                                          al_sym("op"),
                                          al_sym("l"),
                                          al_sym("tp"),
                                          al_sym("tl")
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                al_sym("off"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("call"), "rt_w1r5_vp8l_add", al_sym("res"), al_sym("p"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      )
    )
  );
}

/// Checked VP8L inverse transform entrypoint: validates tags, wrap-free bounds, aliasing, fuel, and dispatches HW.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8l_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8l_xform",
    sexp(
      sexp(al_sym("op_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("px_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{184}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{184}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("op_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("poff_v")),
                sexp(al_sym("val->i64"), al_sym("px_v"))
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("op"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("op_v")), int64_t{3})
          ),
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("poff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
          ),
          sexp(
            al_sym("px"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("px_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("op"), int64_t{14}),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(al_sym("u>"), al_sym("px"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
            sexp(al_sym("u>"), al_sym("poff"), al_sym("plen"))
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("px"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("dst"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rd_l"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{1}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{5}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{6}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{7}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{10}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{11}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{12}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{13})
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(al_sym("pspan"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("rd_l"), int64_t{0}),
              sexp(al_sym("<"), al_sym("doff"), int64_t{1})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("op"), int64_t{14}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("poff"), al_sym("plen")),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(al_sym("set!"), al_sym("pspan"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("op"), int64_t{4}),
                sexp(al_sym("=="), al_sym("op"), int64_t{6})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("px"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff"))),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(al_sym("set!"), al_sym("pspan"), al_sym("px"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{7}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{8}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{11}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{12}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{13})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u>="), al_sym("poff"), al_sym("plen")),
                      sexp(
                        al_sym("u>"),
                        al_sym("px"),
                        sexp(al_sym("-"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")), int64_t{1})
                      )
                    ),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  ),
                  sexp(al_sym("set!"), al_sym("pspan"), sexp(al_sym("+"), al_sym("px"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{3}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{5}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{9}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{10})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("<"), al_sym("plen"), int64_t{2}),
                        sexp(al_sym("u>"), al_sym("poff"), sexp(al_sym("-"), al_sym("plen"), int64_t{2})),
                        sexp(
                          al_sym("u>"),
                          al_sym("px"),
                          sexp(al_sym("-"), sexp(al_sym("-"), al_sym("plen"), int64_t{2}), al_sym("poff"))
                        )
                      ),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    ),
                    sexp(al_sym("set!"), al_sym("pspan"), sexp(al_sym("+"), al_sym("px"), int64_t{2}))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("px"), int64_t{4}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p_ov"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("pspan"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("pw")),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<"), al_sym("poff"), al_sym("doff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("poff")), al_sym("pspan"))
                      ),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<="), al_sym("doff"), al_sym("poff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("poff"), al_sym("doff")), al_sym("px"))
                      )
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("p_ov"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst"),
                  sexp(al_sym("call"), "rt_w1f_clone_i32v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                  sexp(al_sym("shl"), al_sym("doff"), int64_t{2})
                )
              ),
              sexp(
                al_sym("pp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11}),
                  sexp(al_sym("shl"), al_sym("poff"), int64_t{2})
                )
              ),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("wasm32"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_vp8l_xform_hw",
                          sexp(al_sym("or"), al_sym("op"), int64_t{256}),
                          al_sym("dp"),
                          al_sym("pp"),
                          al_sym("px")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                )
              ),
              sexp(al_sym("windows"), sexp(al_sym("progn"))),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_vp8l_xform_hw",
                          sexp(al_sym("or"), al_sym("op"), int64_t{256}),
                          al_sym("dp"),
                          al_sym("pp"),
                          al_sym("px")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("hm"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                            int64_t{2},
                            int64_t{1}
                          )
                        ),
                        sexp(
                          al_sym("hd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_r5_vp8l_xform_hw",
                            sexp(al_sym("or"), al_sym("op"), sexp(al_sym("shl"), al_sym("hm"), int64_t{8})),
                            al_sym("dp"),
                            al_sym("pp"),
                            al_sym("px")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("done"), al_sym("px")),
              sexp(
                al_sym("call-void"),
                "rt_w1r5_vp8l_xform_sw",
                al_sym("op"),
                sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("shl"), al_sym("done"), int64_t{2})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{14}),
                  al_sym("pp"),
                  sexp(al_sym("+"), al_sym("pp"), sexp(al_sym("shl"), al_sym("done"), int64_t{2}))
                ),
                sexp(al_sym("-"), al_sym("px"), al_sym("done"))
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Helper: clamp a signed i64 sample to [0, 255].
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_clamp255_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_clamp255",
    sexp(sexp(al_sym("v"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("v"), int64_t{0}),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">"), al_sym("v"), int64_t{255}),
      sexp(al_sym("ret"), int64_t{255})
    ),
    sexp(al_sym("ret"), al_sym("v"))
  );
}

/// Exact 64-bit scalar Loeffler 8x8 IDCT (Pass 1 cols into stack scratch, Pass 2 rows into packed i32 dst).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_idct_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_idct8x8_sw",
    sexp(
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("stride4"), al_sym("i64")),
      sexp(al_sym("cp"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("ws"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{512})),
        sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("r"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("c"), int64_t{8}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("shl"), al_sym("c"), int64_t{3})),
            sexp(
              al_sym("d0"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), al_sym("b"))
            ),
            sexp(
              al_sym("d1"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                sexp(al_sym("+"), al_sym("b"), int64_t{64})
              )
            ),
            sexp(
              al_sym("d2"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                sexp(al_sym("+"), al_sym("b"), int64_t{128})
              )
            ),
            sexp(
              al_sym("d3"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                sexp(al_sym("+"), al_sym("b"), int64_t{192})
              )
            ),
            sexp(
              al_sym("d4"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                sexp(al_sym("+"), al_sym("b"), int64_t{256})
              )
            ),
            sexp(
              al_sym("d5"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                sexp(al_sym("+"), al_sym("b"), int64_t{320})
              )
            ),
            sexp(
              al_sym("d6"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                sexp(al_sym("+"), al_sym("b"), int64_t{384})
              )
            ),
            sexp(
              al_sym("d7"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                sexp(al_sym("+"), al_sym("b"), int64_t{448})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("or"), al_sym("d1"), al_sym("d2")),
                  sexp(al_sym("or"), al_sym("d3"), al_sym("d4"))
                ),
                sexp(al_sym("or"), sexp(al_sym("or"), al_sym("d5"), al_sym("d6")), al_sym("d7"))
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("dc"), al_sym("i64"), sexp(al_sym("shl"), al_sym("d0"), int64_t{2}))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ws"), al_sym("b"), al_sym("dc")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{64}),
                al_sym("dc")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{128}),
                al_sym("dc")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{192}),
                al_sym("dc")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{256}),
                al_sym("dc")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{320}),
                al_sym("dc")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{384}),
                al_sym("dc")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{448}),
                al_sym("dc")
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("z1"),
                  al_sym("i64"),
                  sexp(al_sym("*"), sexp(al_sym("+"), al_sym("d2"), al_sym("d6")), int64_t{4433})
                ),
                sexp(
                  al_sym("tmp2"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("z1"), sexp(al_sym("*"), al_sym("d6"), int64_t{-15137}))
                ),
                sexp(
                  al_sym("tmp3"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("z1"), sexp(al_sym("*"), al_sym("d2"), int64_t{6270}))
                ),
                sexp(
                  al_sym("tmp0"),
                  al_sym("i64"),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("d0"), al_sym("d4")), int64_t{13})
                ),
                sexp(
                  al_sym("tmp1"),
                  al_sym("i64"),
                  sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("d0"), al_sym("d4")), int64_t{13})
                ),
                sexp(al_sym("t10"), al_sym("i64"), sexp(al_sym("+"), al_sym("tmp0"), al_sym("tmp3"))),
                sexp(al_sym("t13"), al_sym("i64"), sexp(al_sym("-"), al_sym("tmp0"), al_sym("tmp3"))),
                sexp(al_sym("t11"), al_sym("i64"), sexp(al_sym("+"), al_sym("tmp1"), al_sym("tmp2"))),
                sexp(al_sym("t12"), al_sym("i64"), sexp(al_sym("-"), al_sym("tmp1"), al_sym("tmp2"))),
                sexp(al_sym("oz1"), al_sym("i64"), sexp(al_sym("+"), al_sym("d7"), al_sym("d1"))),
                sexp(al_sym("oz2"), al_sym("i64"), sexp(al_sym("+"), al_sym("d5"), al_sym("d3"))),
                sexp(al_sym("oz3"), al_sym("i64"), sexp(al_sym("+"), al_sym("d7"), al_sym("d3"))),
                sexp(al_sym("oz4"), al_sym("i64"), sexp(al_sym("+"), al_sym("d5"), al_sym("d1"))),
                sexp(
                  al_sym("oz5"),
                  al_sym("i64"),
                  sexp(al_sym("*"), sexp(al_sym("+"), al_sym("oz3"), al_sym("oz4")), int64_t{9633})
                ),
                sexp(al_sym("mz1"), al_sym("i64"), sexp(al_sym("*"), al_sym("oz1"), int64_t{-7373})),
                sexp(al_sym("mz2"), al_sym("i64"), sexp(al_sym("*"), al_sym("oz2"), int64_t{-20995})),
                sexp(
                  al_sym("mz3"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("oz3"), int64_t{-16069}), al_sym("oz5"))
                ),
                sexp(
                  al_sym("mz4"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("oz4"), int64_t{-3196}), al_sym("oz5"))
                ),
                sexp(
                  al_sym("s0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), al_sym("d7"), int64_t{2446}),
                    sexp(al_sym("+"), al_sym("mz1"), al_sym("mz3"))
                  )
                ),
                sexp(
                  al_sym("s1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), al_sym("d5"), int64_t{16819}),
                    sexp(al_sym("+"), al_sym("mz2"), al_sym("mz4"))
                  )
                ),
                sexp(
                  al_sym("s2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), al_sym("d3"), int64_t{25172}),
                    sexp(al_sym("+"), al_sym("mz2"), al_sym("mz3"))
                  )
                ),
                sexp(
                  al_sym("s3"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), al_sym("d1"), int64_t{12299}),
                    sexp(al_sym("+"), al_sym("mz1"), al_sym("mz4"))
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                al_sym("b"),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("t10"), al_sym("s3")), int64_t{1024}),
                  int64_t{11}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{64}),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("t11"), al_sym("s2")), int64_t{1024}),
                  int64_t{11}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{128}),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("t12"), al_sym("s1")), int64_t{1024}),
                  int64_t{11}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{192}),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("t13"), al_sym("s0")), int64_t{1024}),
                  int64_t{11}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{256}),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("t13"), al_sym("s0")), int64_t{1024}),
                  int64_t{11}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{320}),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("t12"), al_sym("s1")), int64_t{1024}),
                  int64_t{11}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{384}),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("t11"), al_sym("s2")), int64_t{1024}),
                  int64_t{11}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("b"), int64_t{448}),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("t10"), al_sym("s3")), int64_t{1024}),
                  int64_t{11}
                )
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("r"), int64_t{8}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("rb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("r"), int64_t{6})),
            sexp(
              al_sym("doff"),
              al_sym("i64"),
              sexp(al_sym("shl"), sexp(al_sym("*"), al_sym("r"), al_sym("stride4")), int64_t{2})
            ),
            sexp(
              al_sym("w0"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ws"), al_sym("rb"))
            ),
            sexp(
              al_sym("w1"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("rb"), int64_t{8})
              )
            ),
            sexp(
              al_sym("w2"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("rb"), int64_t{16})
              )
            ),
            sexp(
              al_sym("w3"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("rb"), int64_t{24})
              )
            ),
            sexp(
              al_sym("w4"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("rb"), int64_t{32})
              )
            ),
            sexp(
              al_sym("w5"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("rb"), int64_t{40})
              )
            ),
            sexp(
              al_sym("w6"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("rb"), int64_t{48})
              )
            ),
            sexp(
              al_sym("w7"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("ws"),
                sexp(al_sym("+"), al_sym("rb"), int64_t{56})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("or"), al_sym("w1"), al_sym("w2")),
                  sexp(al_sym("or"), al_sym("w3"), al_sym("w4"))
                ),
                sexp(al_sym("or"), sexp(al_sym("or"), al_sym("w5"), al_sym("w6")), al_sym("w7"))
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("v"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      int64_t{128},
                      sexp(al_sym("sar"), sexp(al_sym("+"), al_sym("w0"), int64_t{16}), int64_t{5})
                    )
                  )
                ),
                sexp(
                  al_sym("pw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    al_sym("v"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("shl"), al_sym("v"), int64_t{8}),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shl"), al_sym("v"), int64_t{16}),
                        sexp(al_sym("shl"), al_sym("v"), int64_t{24})
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                al_sym("doff"),
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("pw"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("doff"), int64_t{4}),
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("pw"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("z1"),
                  al_sym("i64"),
                  sexp(al_sym("*"), sexp(al_sym("+"), al_sym("w2"), al_sym("w6")), int64_t{4433})
                ),
                sexp(
                  al_sym("tmp2"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("z1"), sexp(al_sym("*"), al_sym("w6"), int64_t{-15137}))
                ),
                sexp(
                  al_sym("tmp3"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("z1"), sexp(al_sym("*"), al_sym("w2"), int64_t{6270}))
                ),
                sexp(
                  al_sym("tmp0"),
                  al_sym("i64"),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("w0"), al_sym("w4")), int64_t{13})
                ),
                sexp(
                  al_sym("tmp1"),
                  al_sym("i64"),
                  sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("w0"), al_sym("w4")), int64_t{13})
                ),
                sexp(al_sym("t10"), al_sym("i64"), sexp(al_sym("+"), al_sym("tmp0"), al_sym("tmp3"))),
                sexp(al_sym("t13"), al_sym("i64"), sexp(al_sym("-"), al_sym("tmp0"), al_sym("tmp3"))),
                sexp(al_sym("t11"), al_sym("i64"), sexp(al_sym("+"), al_sym("tmp1"), al_sym("tmp2"))),
                sexp(al_sym("t12"), al_sym("i64"), sexp(al_sym("-"), al_sym("tmp1"), al_sym("tmp2"))),
                sexp(al_sym("oz1"), al_sym("i64"), sexp(al_sym("+"), al_sym("w7"), al_sym("w1"))),
                sexp(al_sym("oz2"), al_sym("i64"), sexp(al_sym("+"), al_sym("w5"), al_sym("w3"))),
                sexp(al_sym("oz3"), al_sym("i64"), sexp(al_sym("+"), al_sym("w7"), al_sym("w3"))),
                sexp(al_sym("oz4"), al_sym("i64"), sexp(al_sym("+"), al_sym("w5"), al_sym("w1"))),
                sexp(
                  al_sym("oz5"),
                  al_sym("i64"),
                  sexp(al_sym("*"), sexp(al_sym("+"), al_sym("oz3"), al_sym("oz4")), int64_t{9633})
                ),
                sexp(al_sym("mz1"), al_sym("i64"), sexp(al_sym("*"), al_sym("oz1"), int64_t{-7373})),
                sexp(al_sym("mz2"), al_sym("i64"), sexp(al_sym("*"), al_sym("oz2"), int64_t{-20995})),
                sexp(
                  al_sym("mz3"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("oz3"), int64_t{-16069}), al_sym("oz5"))
                ),
                sexp(
                  al_sym("mz4"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("oz4"), int64_t{-3196}), al_sym("oz5"))
                ),
                sexp(
                  al_sym("s0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), al_sym("w7"), int64_t{2446}),
                    sexp(al_sym("+"), al_sym("mz1"), al_sym("mz3"))
                  )
                ),
                sexp(
                  al_sym("s1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), al_sym("w5"), int64_t{16819}),
                    sexp(al_sym("+"), al_sym("mz2"), al_sym("mz4"))
                  )
                ),
                sexp(
                  al_sym("s2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), al_sym("w3"), int64_t{25172}),
                    sexp(al_sym("+"), al_sym("mz2"), al_sym("mz3"))
                  )
                ),
                sexp(
                  al_sym("s3"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), al_sym("w1"), int64_t{12299}),
                    sexp(al_sym("+"), al_sym("mz1"), al_sym("mz4"))
                  )
                ),
                sexp(
                  al_sym("p0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      int64_t{128},
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("t10"), al_sym("s3")), int64_t{131072}),
                        int64_t{18}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("p1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      int64_t{128},
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("t11"), al_sym("s2")), int64_t{131072}),
                        int64_t{18}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("p2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      int64_t{128},
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("t12"), al_sym("s1")), int64_t{131072}),
                        int64_t{18}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("p3"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      int64_t{128},
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("t13"), al_sym("s0")), int64_t{131072}),
                        int64_t{18}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("p4"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      int64_t{128},
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("+"), sexp(al_sym("-"), al_sym("t13"), al_sym("s0")), int64_t{131072}),
                        int64_t{18}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("p5"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      int64_t{128},
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("+"), sexp(al_sym("-"), al_sym("t12"), al_sym("s1")), int64_t{131072}),
                        int64_t{18}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("p6"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      int64_t{128},
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("+"), sexp(al_sym("-"), al_sym("t11"), al_sym("s2")), int64_t{131072}),
                        int64_t{18}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("p7"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp255",
                    sexp(
                      al_sym("+"),
                      int64_t{128},
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("+"), sexp(al_sym("-"), al_sym("t10"), al_sym("s3")), int64_t{131072}),
                        int64_t{18}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("pw0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    al_sym("p0"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("shl"), al_sym("p1"), int64_t{8}),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shl"), al_sym("p2"), int64_t{16}),
                        sexp(al_sym("shl"), al_sym("p3"), int64_t{24})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("pw1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    al_sym("p4"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("shl"), al_sym("p5"), int64_t{8}),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shl"), al_sym("p6"), int64_t{16}),
                        sexp(al_sym("shl"), al_sym("p7"), int64_t{24})
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                al_sym("doff"),
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("pw0"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("doff"), int64_t{4}),
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("pw1"))
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
      )
    )
  );
}

/// Checked JPEG 8x8 IDCT entrypoint: validates tags (i64-vec=136), bounds, [-2147483647,2147483647] domain, fuel.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_idct_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_idct8x8",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("stride4_v"), al_sym("val")),
      sexp(al_sym("coeffs"), al_sym("val")),
      sexp(al_sym("coff_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("coeffs")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{184}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("cw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("stride4_v")),
                sexp(al_sym("val->i64"), al_sym("coff_v"))
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("stride4"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("stride4_v")), int64_t{3})
          ),
          sexp(
            al_sym("coff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("coff_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("clen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(al_sym("<"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), int64_t{2}),
            sexp(al_sym("<"), al_sym("stride4"), int64_t{2}),
            sexp(
              al_sym("u>"),
              al_sym("stride4"),
              sexp(
                al_sym("udiv"),
                sexp(al_sym("-"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), int64_t{2}),
                int64_t{7}
              )
            ),
            sexp(al_sym("u>"), al_sym("coff"), al_sym("clen")),
            sexp(al_sym("<"), sexp(al_sym("-"), al_sym("clen"), al_sym("coff")), int64_t{64})
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{8})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_i32v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                sexp(al_sym("shl"), al_sym("doff"), int64_t{2})
              )
            ),
            sexp(
              al_sym("cp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("coeffs")), int64_t{11}),
                sexp(al_sym("shl"), al_sym("coff"), int64_t{3})
              )
            ),
            sexp(al_sym("done"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("wasm32"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hd"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_r5_idct8x8_hw",
                        al_sym("dp"),
                        al_sym("stride4"),
                        al_sym("cp"),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                  )
                )
              )
            ),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hd"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_r5_idct8x8_hw",
                        al_sym("dp"),
                        al_sym("stride4"),
                        al_sym("cp"),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                  )
                )
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("hm"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                          int64_t{2},
                          int64_t{1}
                        )
                      ),
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_idct8x8_hw",
                          al_sym("dp"),
                          al_sym("stride4"),
                          al_sym("cp"),
                          al_sym("hm")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("done"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("k"), int64_t{64}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("cv"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cp")),
                        sexp(al_sym("shl"), al_sym("k"), int64_t{3})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<"), al_sym("cv"), int64_t{-2147483647}),
                      sexp(al_sym(">"), al_sym("cv"), int64_t{2147483647})
                    ),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  )
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1r5_idct8x8_sw",
                al_sym("dp"),
                al_sym("stride4"),
                al_sym("cp")
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Helper: quantize one Pass-2 FDCT value v with raw quantizer q in 1..255 using exact 24-bit reciprocal table.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_quant1_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_quant1",
    sexp(
      sexp(al_sym("v"), al_sym("i64")),
      sexp(al_sym("q"), al_sym("i64")),
      sexp(al_sym("rtab"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("shl"), al_sym("q"), int64_t{2})),
        sexp(
          al_sym("rec"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("rtab")),
              sexp(al_sym("shl"), al_sym("q"), int64_t{2})
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("v"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("shr"),
            sexp(
              al_sym("*"),
              sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("v"), al_sym("h")), int64_t{3}),
              al_sym("rec")
            ),
            int64_t{24}
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("-"),
            int64_t{0},
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("+"), sexp(al_sym("-"), int64_t{0}, al_sym("v")), al_sym("h")),
                  int64_t{3}
                ),
                al_sym("rec")
              ),
              int64_t{24}
            )
          )
        )
      )
    )
  );
}

/// Helper: map natural index (0..63) to JPEG zigzag index (0..63).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_nat_to_zz_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_nat_to_zz",
    sexp(sexp(al_sym("nat"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nat"), int64_t{3})),
        sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("and"), al_sym("nat"), int64_t{7})),
        sexp(
          al_sym("s"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("shr"), al_sym("nat"), int64_t{3}),
            sexp(al_sym("and"), al_sym("nat"), int64_t{7})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("s"), int64_t{7}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tri"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("*"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), int64_t{1})),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("s"), int64_t{1}), int64_t{0}),
              sexp(al_sym("+"), al_sym("tri"), al_sym("c")),
              sexp(al_sym("+"), al_sym("tri"), al_sym("r"))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("-"), int64_t{14}, al_sym("s"))),
            sexp(
              al_sym("tri"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                int64_t{64},
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("+"), al_sym("s2"), int64_t{1}),
                    sexp(al_sym("+"), al_sym("s2"), int64_t{2})
                  ),
                  int64_t{1}
                )
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("s"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("+"),
                al_sym("tri"),
                sexp(al_sym("-"), al_sym("c"), sexp(al_sym("-"), al_sym("s"), int64_t{7}))
              ),
              sexp(
                al_sym("+"),
                al_sym("tri"),
                sexp(al_sym("-"), al_sym("r"), sexp(al_sym("-"), al_sym("s"), int64_t{7}))
              )
            )
          )
        )
      )
    )
  );
}

/// Portable exact scalar JPEG 8x8 FDCT + quantization + zigzag store using private stack scratch.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_fdct_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_fdct8x8_sw",
    sexp(
      sexp(al_sym("wsp"), al_sym("i64")),
      sexp(al_sym("coff"), al_sym("i64")),
      sexp(al_sym("sp"), al_sym("i64")),
      sexp(al_sym("stride"), al_sym("i64")),
      sexp(al_sym("qp"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("scr"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{512})),
        sexp(al_sym("r"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("c"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("r"), int64_t{8}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("rp"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("*"), al_sym("r"), al_sym("stride")))
            ),
            sexp(
              al_sym("d0"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{0})
                ),
                int64_t{128}
              )
            ),
            sexp(
              al_sym("d1"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{1})
                ),
                int64_t{128}
              )
            ),
            sexp(
              al_sym("d2"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{2})
                ),
                int64_t{128}
              )
            ),
            sexp(
              al_sym("d3"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{3})
                ),
                int64_t{128}
              )
            ),
            sexp(
              al_sym("d4"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{4})
                ),
                int64_t{128}
              )
            ),
            sexp(
              al_sym("d5"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{5})
                ),
                int64_t{128}
              )
            ),
            sexp(
              al_sym("d6"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{6})
                ),
                int64_t{128}
              )
            ),
            sexp(
              al_sym("d7"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{7})
                ),
                int64_t{128}
              )
            ),
            sexp(al_sym("t0"), al_sym("i64"), sexp(al_sym("+"), al_sym("d0"), al_sym("d7"))),
            sexp(al_sym("t7"), al_sym("i64"), sexp(al_sym("-"), al_sym("d0"), al_sym("d7"))),
            sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("+"), al_sym("d1"), al_sym("d6"))),
            sexp(al_sym("t6"), al_sym("i64"), sexp(al_sym("-"), al_sym("d1"), al_sym("d6"))),
            sexp(al_sym("t2"), al_sym("i64"), sexp(al_sym("+"), al_sym("d2"), al_sym("d5"))),
            sexp(al_sym("t5"), al_sym("i64"), sexp(al_sym("-"), al_sym("d2"), al_sym("d5"))),
            sexp(al_sym("t3"), al_sym("i64"), sexp(al_sym("+"), al_sym("d3"), al_sym("d4"))),
            sexp(al_sym("t4"), al_sym("i64"), sexp(al_sym("-"), al_sym("d3"), al_sym("d4"))),
            sexp(al_sym("t10"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), al_sym("t3"))),
            sexp(al_sym("t13"), al_sym("i64"), sexp(al_sym("-"), al_sym("t0"), al_sym("t3"))),
            sexp(al_sym("t11"), al_sym("i64"), sexp(al_sym("+"), al_sym("t1"), al_sym("t2"))),
            sexp(al_sym("t12"), al_sym("i64"), sexp(al_sym("-"), al_sym("t1"), al_sym("t2"))),
            sexp(
              al_sym("ez1"),
              al_sym("i64"),
              sexp(al_sym("*"), sexp(al_sym("+"), al_sym("t12"), al_sym("t13")), int64_t{4433})
            ),
            sexp(al_sym("oz1"), al_sym("i64"), sexp(al_sym("+"), al_sym("t4"), al_sym("t7"))),
            sexp(al_sym("oz2"), al_sym("i64"), sexp(al_sym("+"), al_sym("t5"), al_sym("t6"))),
            sexp(al_sym("oz3"), al_sym("i64"), sexp(al_sym("+"), al_sym("t4"), al_sym("t6"))),
            sexp(al_sym("oz4"), al_sym("i64"), sexp(al_sym("+"), al_sym("t5"), al_sym("t7"))),
            sexp(
              al_sym("oz5"),
              al_sym("i64"),
              sexp(al_sym("*"), sexp(al_sym("+"), al_sym("oz3"), al_sym("oz4")), int64_t{9633})
            ),
            sexp(al_sym("mz1"), al_sym("i64"), sexp(al_sym("*"), al_sym("oz1"), int64_t{-7373})),
            sexp(al_sym("mz2"), al_sym("i64"), sexp(al_sym("*"), al_sym("oz2"), int64_t{-20995})),
            sexp(
              al_sym("mz3"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("*"), al_sym("oz3"), int64_t{-16069}), al_sym("oz5"))
            ),
            sexp(
              al_sym("mz4"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("*"), al_sym("oz4"), int64_t{-3196}), al_sym("oz5"))
            ),
            sexp(al_sym("rb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("r"), int64_t{6}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("scr"),
            al_sym("rb"),
            sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("t10"), al_sym("t11")), int64_t{2})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("scr"),
            sexp(al_sym("+"), al_sym("rb"), int64_t{32}),
            sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("t10"), al_sym("t11")), int64_t{2})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("scr"),
            sexp(al_sym("+"), al_sym("rb"), int64_t{16}),
            sexp(
              al_sym("sar"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("ez1"), sexp(al_sym("*"), al_sym("t13"), int64_t{6270})),
                int64_t{1024}
              ),
              int64_t{11}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("scr"),
            sexp(al_sym("+"), al_sym("rb"), int64_t{48}),
            sexp(
              al_sym("sar"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("ez1"), sexp(al_sym("*"), al_sym("t12"), int64_t{-15137})),
                int64_t{1024}
              ),
              int64_t{11}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("scr"),
            sexp(al_sym("+"), al_sym("rb"), int64_t{56}),
            sexp(
              al_sym("sar"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("*"), al_sym("t4"), int64_t{2446}),
                  sexp(al_sym("+"), al_sym("mz1"), al_sym("mz3"))
                ),
                int64_t{1024}
              ),
              int64_t{11}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("scr"),
            sexp(al_sym("+"), al_sym("rb"), int64_t{40}),
            sexp(
              al_sym("sar"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("*"), al_sym("t5"), int64_t{16819}),
                  sexp(al_sym("+"), al_sym("mz2"), al_sym("mz4"))
                ),
                int64_t{1024}
              ),
              int64_t{11}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("scr"),
            sexp(al_sym("+"), al_sym("rb"), int64_t{24}),
            sexp(
              al_sym("sar"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("*"), al_sym("t6"), int64_t{25172}),
                  sexp(al_sym("+"), al_sym("mz2"), al_sym("mz3"))
                ),
                int64_t{1024}
              ),
              int64_t{11}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("scr"),
            sexp(al_sym("+"), al_sym("rb"), int64_t{8}),
            sexp(
              al_sym("sar"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("*"), al_sym("t7"), int64_t{12299}),
                  sexp(al_sym("+"), al_sym("mz1"), al_sym("mz4"))
                ),
                int64_t{1024}
              ),
              int64_t{11}
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lnz"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("outp"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("wsp"), sexp(al_sym("shl"), al_sym("coff"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("c"), int64_t{8}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("c"), int64_t{3})),
              sexp(
                al_sym("d0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("scr"), al_sym("cb"))
              ),
              sexp(
                al_sym("d1"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("scr"),
                  sexp(al_sym("+"), al_sym("cb"), int64_t{64})
                )
              ),
              sexp(
                al_sym("d2"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("scr"),
                  sexp(al_sym("+"), al_sym("cb"), int64_t{128})
                )
              ),
              sexp(
                al_sym("d3"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("scr"),
                  sexp(al_sym("+"), al_sym("cb"), int64_t{192})
                )
              ),
              sexp(
                al_sym("d4"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("scr"),
                  sexp(al_sym("+"), al_sym("cb"), int64_t{256})
                )
              ),
              sexp(
                al_sym("d5"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("scr"),
                  sexp(al_sym("+"), al_sym("cb"), int64_t{320})
                )
              ),
              sexp(
                al_sym("d6"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("scr"),
                  sexp(al_sym("+"), al_sym("cb"), int64_t{384})
                )
              ),
              sexp(
                al_sym("d7"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("scr"),
                  sexp(al_sym("+"), al_sym("cb"), int64_t{448})
                )
              ),
              sexp(al_sym("t0"), al_sym("i64"), sexp(al_sym("+"), al_sym("d0"), al_sym("d7"))),
              sexp(al_sym("t7"), al_sym("i64"), sexp(al_sym("-"), al_sym("d0"), al_sym("d7"))),
              sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("+"), al_sym("d1"), al_sym("d6"))),
              sexp(al_sym("t6"), al_sym("i64"), sexp(al_sym("-"), al_sym("d1"), al_sym("d6"))),
              sexp(al_sym("t2"), al_sym("i64"), sexp(al_sym("+"), al_sym("d2"), al_sym("d5"))),
              sexp(al_sym("t5"), al_sym("i64"), sexp(al_sym("-"), al_sym("d2"), al_sym("d5"))),
              sexp(al_sym("t3"), al_sym("i64"), sexp(al_sym("+"), al_sym("d3"), al_sym("d4"))),
              sexp(al_sym("t4"), al_sym("i64"), sexp(al_sym("-"), al_sym("d3"), al_sym("d4"))),
              sexp(al_sym("t10"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), al_sym("t3"))),
              sexp(al_sym("t13"), al_sym("i64"), sexp(al_sym("-"), al_sym("t0"), al_sym("t3"))),
              sexp(al_sym("t11"), al_sym("i64"), sexp(al_sym("+"), al_sym("t1"), al_sym("t2"))),
              sexp(al_sym("t12"), al_sym("i64"), sexp(al_sym("-"), al_sym("t1"), al_sym("t2"))),
              sexp(
                al_sym("ez1"),
                al_sym("i64"),
                sexp(al_sym("*"), sexp(al_sym("+"), al_sym("t12"), al_sym("t13")), int64_t{4433})
              ),
              sexp(al_sym("oz1"), al_sym("i64"), sexp(al_sym("+"), al_sym("t4"), al_sym("t7"))),
              sexp(al_sym("oz2"), al_sym("i64"), sexp(al_sym("+"), al_sym("t5"), al_sym("t6"))),
              sexp(al_sym("oz3"), al_sym("i64"), sexp(al_sym("+"), al_sym("t4"), al_sym("t6"))),
              sexp(al_sym("oz4"), al_sym("i64"), sexp(al_sym("+"), al_sym("t5"), al_sym("t7"))),
              sexp(
                al_sym("oz5"),
                al_sym("i64"),
                sexp(al_sym("*"), sexp(al_sym("+"), al_sym("oz3"), al_sym("oz4")), int64_t{9633})
              ),
              sexp(al_sym("mz1"), al_sym("i64"), sexp(al_sym("*"), al_sym("oz1"), int64_t{-7373})),
              sexp(al_sym("mz2"), al_sym("i64"), sexp(al_sym("*"), al_sym("oz2"), int64_t{-20995})),
              sexp(
                al_sym("mz3"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("oz3"), int64_t{-16069}), al_sym("oz5"))
              ),
              sexp(
                al_sym("mz4"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("oz4"), int64_t{-3196}), al_sym("oz5"))
              ),
              sexp(
                al_sym("y0"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("t10"), al_sym("t11")), int64_t{2}),
                  int64_t{2}
                )
              ),
              sexp(
                al_sym("y4"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("t10"), al_sym("t11")), int64_t{2}),
                  int64_t{2}
                )
              ),
              sexp(
                al_sym("y2"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("ez1"), sexp(al_sym("*"), al_sym("t13"), int64_t{6270})),
                    int64_t{16384}
                  ),
                  int64_t{15}
                )
              ),
              sexp(
                al_sym("y6"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("ez1"), sexp(al_sym("*"), al_sym("t12"), int64_t{-15137})),
                    int64_t{16384}
                  ),
                  int64_t{15}
                )
              ),
              sexp(
                al_sym("y7"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), al_sym("t4"), int64_t{2446}),
                      sexp(al_sym("+"), al_sym("mz1"), al_sym("mz3"))
                    ),
                    int64_t{16384}
                  ),
                  int64_t{15}
                )
              ),
              sexp(
                al_sym("y5"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), al_sym("t5"), int64_t{16819}),
                      sexp(al_sym("+"), al_sym("mz2"), al_sym("mz4"))
                    ),
                    int64_t{16384}
                  ),
                  int64_t{15}
                )
              ),
              sexp(
                al_sym("y3"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), al_sym("t6"), int64_t{25172}),
                      sexp(al_sym("+"), al_sym("mz2"), al_sym("mz3"))
                    ),
                    int64_t{16384}
                  ),
                  int64_t{15}
                )
              ),
              sexp(
                al_sym("y1"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), al_sym("t7"), int64_t{12299}),
                      sexp(al_sym("+"), al_sym("mz1"), al_sym("mz4"))
                    ),
                    int64_t{16384}
                  ),
                  int64_t{15}
                )
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("scr"), al_sym("cb"), al_sym("y0")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scr"),
              sexp(al_sym("+"), al_sym("cb"), int64_t{64}),
              al_sym("y1")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scr"),
              sexp(al_sym("+"), al_sym("cb"), int64_t{128}),
              al_sym("y2")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scr"),
              sexp(al_sym("+"), al_sym("cb"), int64_t{192}),
              al_sym("y3")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scr"),
              sexp(al_sym("+"), al_sym("cb"), int64_t{256}),
              al_sym("y4")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scr"),
              sexp(al_sym("+"), al_sym("cb"), int64_t{320}),
              al_sym("y5")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scr"),
              sexp(al_sym("+"), al_sym("cb"), int64_t{384}),
              al_sym("y6")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scr"),
              sexp(al_sym("+"), al_sym("cb"), int64_t{448}),
              al_sym("y7")
            )
          ),
          sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("nat"), al_sym("i64"), int64_t{0}),
            sexp(
              al_sym("rtab"),
              al_sym("i64"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1r5_qrecip"))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("nat"), int64_t{64}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("v"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("scr"),
                    sexp(al_sym("shl"), al_sym("nat"), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("q"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("qp")),
                    sexp(al_sym("shl"), al_sym("nat"), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("qv"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1r5_quant1", al_sym("v"), al_sym("q"), al_sym("rtab"))
                ),
                sexp(
                  al_sym("zz"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1r5_nat_to_zz", al_sym("nat"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("outp")),
                sexp(al_sym("shl"), al_sym("zz"), int64_t{3}),
                al_sym("qv")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("qv"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("zz"), al_sym("lnz"))
                ),
                sexp(al_sym("set!"), al_sym("lnz"), al_sym("zz"))
              )
            ),
            sexp(al_sym("set!"), al_sym("nat"), sexp(al_sym("+"), al_sym("nat"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("wsp")),
          int64_t{0},
          al_sym("lnz")
        )
      )
    )
  );
}

/// Portable scalar range validation for 64-entry JPEG quantization table (1 <= q[0..63] <= 255).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_fdct_chkq_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_fdct_chkq_sw",
    sexp(sexp(al_sym("qp0"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("qacc"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("k"), int64_t{512}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("q0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("qp0")),
                al_sym("k")
              )
            ),
            sexp(
              al_sym("q1"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("qp0")),
                sexp(al_sym("+"), al_sym("k"), int64_t{8})
              )
            ),
            sexp(
              al_sym("q2"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("qp0")),
                sexp(al_sym("+"), al_sym("k"), int64_t{16})
              )
            ),
            sexp(
              al_sym("q3"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("qp0")),
                sexp(al_sym("+"), al_sym("k"), int64_t{24})
              )
            ),
            sexp(
              al_sym("m0"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("-"), al_sym("q0"), int64_t{1}),
                sexp(al_sym("-"), int64_t{255}, al_sym("q0"))
              )
            ),
            sexp(
              al_sym("m1"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("-"), al_sym("q1"), int64_t{1}),
                sexp(al_sym("-"), int64_t{255}, al_sym("q1"))
              )
            ),
            sexp(
              al_sym("m2"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("-"), al_sym("q2"), int64_t{1}),
                sexp(al_sym("-"), int64_t{255}, al_sym("q2"))
              )
            ),
            sexp(
              al_sym("m3"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("-"), al_sym("q3"), int64_t{1}),
                sexp(al_sym("-"), int64_t{255}, al_sym("q3"))
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("qacc"),
            sexp(
              al_sym("or"),
              al_sym("qacc"),
              sexp(
                al_sym("or"),
                sexp(al_sym("or"), al_sym("m0"), al_sym("m1")),
                sexp(al_sym("or"), al_sym("m2"), al_sym("m3"))
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{32}))
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("qacc"), int64_t{0}),
          int64_t{-1},
          int64_t{0}
        )
      )
    )
  );
}

/// Checked JPEG 8x8 FDCT entrypoint: validates tags (i64-vec=136), bounds, q in 1..255, aliasing, fuel.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_fdct_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_fdct8x8",
    sexp(
      sexp(al_sym("ws"), al_sym("val")),
      sexp(al_sym("coff_v"), al_sym("val")),
      sexp(al_sym("src"), al_sym("val")),
      sexp(al_sym("soff_v"), al_sym("val")),
      sexp(al_sym("stride_v"), al_sym("val")),
      sexp(al_sym("quant"), al_sym("val")),
      sexp(al_sym("qoff_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("ww"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ws"))),
        sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src"))),
        sexp(al_sym("qw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("quant")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ww"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ww")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("ww"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("qw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("qw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("qw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("coff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("soff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("stride_v")),
                  sexp(al_sym("val->i64"), al_sym("qoff_v"))
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("coff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("coff_v")), int64_t{3})
          ),
          sexp(
            al_sym("soff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("soff_v")), int64_t{3})
          ),
          sexp(
            al_sym("stride"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("stride_v")), int64_t{3})
          ),
          sexp(
            al_sym("qoff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("qoff_v")), int64_t{3})
          ),
          sexp(
            al_sym("wlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ww")), int64_t{3})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{3})
          ),
          sexp(
            al_sym("qlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("qw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("wlen"), int64_t{1}),
            sexp(al_sym("<"), al_sym("coff"), int64_t{1}),
            sexp(al_sym("u>"), al_sym("coff"), al_sym("wlen")),
            sexp(al_sym("<"), sexp(al_sym("-"), al_sym("wlen"), al_sym("coff")), int64_t{64}),
            sexp(al_sym("u>"), al_sym("soff"), al_sym("slen")),
            sexp(al_sym("<"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff")), int64_t{8}),
            sexp(al_sym("<"), al_sym("stride"), int64_t{8}),
            sexp(
              al_sym("u>"),
              al_sym("stride"),
              sexp(
                al_sym("udiv"),
                sexp(al_sym("-"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff")), int64_t{8}),
                int64_t{7}
              )
            ),
            sexp(al_sym("u>"), al_sym("qoff"), al_sym("qlen")),
            sexp(al_sym("<"), sexp(al_sym("-"), al_sym("qlen"), al_sym("qoff")), int64_t{64})
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{8})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("fl0"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags")),
            sexp(al_sym("avx_q"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl0"), int64_t{4}), int64_t{0}),
                  sexp(al_sym(">="), al_sym("coff"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("coff"), int64_t{4294967296LL})
                ),
                sexp(al_sym("set!"), al_sym("avx_q"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("avx_q"), int64_t{0}),
              sexp(
                al_sym("<"),
                sexp(
                  al_sym("call"),
                  "rt_w1r5_fdct_chkq_sw",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("qw"), int64_t{11}),
                    sexp(al_sym("shl"), al_sym("qoff"), int64_t{3})
                  )
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("q_ov"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("ww"), al_sym("qw")),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("qoff"), int64_t{0}),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<"), al_sym("qoff"), al_sym("coff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("coff"), al_sym("qoff")), int64_t{64})
                      ),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<="), al_sym("coff"), al_sym("qoff")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("qoff"), al_sym("coff")), int64_t{64})
                      )
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("q_ov"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("ww"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("ws"),
                  sexp(al_sym("call"), "rt_w1f_clone_i64v", al_sym("ws"), al_sym("wlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("wsp"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
              ),
              sexp(
                al_sym("sp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{11}),
                  al_sym("soff")
                )
              ),
              sexp(
                al_sym("qp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("quant")), int64_t{11}),
                  sexp(al_sym("shl"), al_sym("qoff"), int64_t{3})
                )
              ),
              sexp(
                al_sym("rtab"),
                al_sym("i64"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1r5_qrecip"))
              ),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("wasm32"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl0"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_fdct8x8_hw",
                          al_sym("wsp"),
                          al_sym("coff"),
                          al_sym("sp"),
                          al_sym("stride"),
                          al_sym("qp"),
                          al_sym("rtab")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                )
              ),
              sexp(al_sym("windows"), sexp(al_sym("progn"))),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl0"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_fdct8x8_hw",
                          al_sym("wsp"),
                          al_sym("coff"),
                          al_sym("sp"),
                          al_sym("stride"),
                          al_sym("qp"),
                          al_sym("rtab")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl0"), int64_t{12}), int64_t{0}),
                    sexp(al_sym(">="), al_sym("coff"), int64_t{0}),
                    sexp(al_sym("<"), al_sym("coff"), int64_t{4294967296LL})
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("coff_m"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl0"), int64_t{4}), int64_t{0}),
                          sexp(al_sym("or"), al_sym("coff"), int64_t{4294967296LL}),
                          al_sym("coff")
                        )
                      ),
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_fdct8x8_hw",
                          al_sym("wsp"),
                          al_sym("coff_m"),
                          al_sym("sp"),
                          al_sym("stride"),
                          al_sym("qp"),
                          al_sym("rtab")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("done"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("avx_q"), int64_t{0}),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("call"), "rt_w1r5_fdct_chkq_sw", al_sym("qp")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1r5_fdct8x8_sw",
                  al_sym("wsp"),
                  al_sym("coff"),
                  al_sym("sp"),
                  al_sym("stride"),
                  al_sym("qp")
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Helper: clamp signed i64 to [-128, 127].
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_clamp_s8_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_clamp_s8",
    sexp(sexp(al_sym("v"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("v"), int64_t{-128}),
      sexp(al_sym("ret"), int64_t{-128})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">"), al_sym("v"), int64_t{127}),
      sexp(al_sym("ret"), int64_t{127})
    ),
    sexp(al_sym("ret"), al_sym("v"))
  );
}

/// Helper: absolute difference |a - b|.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_adiff_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_adiff",
    sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("a"), al_sym("b")),
        sexp(al_sym("-"), al_sym("a"), al_sym("b")),
        sexp(al_sym("-"), al_sym("b"), al_sym("a"))
      )
    )
  );
}

/// Helper: filter one 8-tap VP8 normal edge line at base `p` with tap step `step` (writes ONLY modified taps).
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8_lpf_line_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8_lpf_line",
    sexp(
      sexp(al_sym("is_mb"), al_sym("i64")),
      sexp(al_sym("p"), al_sym("i64")),
      sexp(al_sym("step"), al_sym("i64")),
      sexp(al_sym("thresh2"), al_sym("i64")),
      sexp(al_sym("lim"), al_sym("i64")),
      sexp(al_sym("hev"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("step"), al_sym("step"))),
        sexp(al_sym("s3"), al_sym("i64"), sexp(al_sym("+"), al_sym("s2"), al_sym("step"))),
        sexp(al_sym("s4"), al_sym("i64"), sexp(al_sym("+"), al_sym("s2"), al_sym("s2"))),
        sexp(
          al_sym("p0"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("p"), al_sym("step"))),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("q0"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
          )
        ),
        sexp(
          al_sym("p1"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("p"), al_sym("s2"))),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("q1"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("step"))),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("p2"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("p"), al_sym("s3"))),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("q2"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("s2"))),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("p3"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("p"), al_sym("s4"))),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("q3"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("s3"))),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("dq0"), al_sym("i64"), sexp(al_sym("-"), al_sym("q0"), al_sym("p0"))),
        sexp(al_sym("dp1"), al_sym("i64"), sexp(al_sym("-"), al_sym("p1"), al_sym("q1"))),
        sexp(
          al_sym("adq0"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_w1r5_adiff", al_sym("q0"), al_sym("p0"))
        ),
        sexp(
          al_sym("adp1"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_w1r5_adiff", al_sym("p1"), al_sym("q1"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym(">"),
          sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("adq0"), int64_t{2}), al_sym("adp1")),
          al_sym("thresh2")
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym(">"),
            sexp(al_sym("call"), "rt_w1r5_adiff", al_sym("p1"), al_sym("p0")),
            al_sym("lim")
          ),
          sexp(
            al_sym(">"),
            sexp(al_sym("call"), "rt_w1r5_adiff", al_sym("q1"), al_sym("q0")),
            al_sym("lim")
          ),
          sexp(
            al_sym(">"),
            sexp(al_sym("call"), "rt_w1r5_adiff", al_sym("p2"), al_sym("p1")),
            al_sym("lim")
          ),
          sexp(
            al_sym(">"),
            sexp(al_sym("call"), "rt_w1r5_adiff", al_sym("q2"), al_sym("q1")),
            al_sym("lim")
          ),
          sexp(
            al_sym(">"),
            sexp(al_sym("call"), "rt_w1r5_adiff", al_sym("p3"), al_sym("p2")),
            al_sym("lim")
          ),
          sexp(
            al_sym(">"),
            sexp(al_sym("call"), "rt_w1r5_adiff", al_sym("q3"), al_sym("q2")),
            al_sym("lim")
          )
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("is_hev"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym(">"),
                  sexp(al_sym("call"), "rt_w1r5_adiff", al_sym("p1"), al_sym("p0")),
                  al_sym("hev")
                ),
                sexp(
                  al_sym(">"),
                  sexp(al_sym("call"), "rt_w1r5_adiff", al_sym("q1"), al_sym("q0")),
                  al_sym("hev")
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("is_hev"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1r5_clamp_s8",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), int64_t{3}, al_sym("dq0")),
                    sexp(al_sym("call"), "rt_w1r5_clamp_s8", al_sym("dp1"))
                  )
                )
              ),
              sexp(
                al_sym("a1"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("call"), "rt_w1r5_clamp_s8", sexp(al_sym("+"), al_sym("a"), int64_t{4})),
                  int64_t{3}
                )
              ),
              sexp(
                al_sym("a2"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("call"), "rt_w1r5_clamp_s8", sexp(al_sym("+"), al_sym("a"), int64_t{3})),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("p"), al_sym("step"))),
              int64_t{0},
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("+"), al_sym("p0"), al_sym("a2")))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{0},
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("-"), al_sym("q0"), al_sym("a1")))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("is_mb"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("a"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1r5_clamp_s8",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), int64_t{3}, al_sym("dq0")),
                      sexp(al_sym("call"), "rt_w1r5_clamp_s8", al_sym("dp1"))
                    )
                  )
                ),
                sexp(
                  al_sym("a1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("+"), sexp(al_sym("*"), int64_t{27}, al_sym("a")), int64_t{63}),
                    int64_t{7}
                  )
                ),
                sexp(
                  al_sym("a2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("+"), sexp(al_sym("*"), int64_t{18}, al_sym("a")), int64_t{63}),
                    int64_t{7}
                  )
                ),
                sexp(
                  al_sym("a3"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("+"), sexp(al_sym("*"), int64_t{9}, al_sym("a")), int64_t{63}),
                    int64_t{7}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("p"), al_sym("s3"))),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("+"), al_sym("p2"), al_sym("a3")))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("p"), al_sym("s2"))),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("+"), al_sym("p1"), al_sym("a2")))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("p"), al_sym("step"))),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("+"), al_sym("p0"), al_sym("a1")))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("-"), al_sym("q0"), al_sym("a1")))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("step"))),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("-"), al_sym("q1"), al_sym("a2")))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("s2"))),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("-"), al_sym("q2"), al_sym("a3")))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("fw"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1r5_clamp_s8", sexp(al_sym("*"), int64_t{3}, al_sym("dq0")))
                ),
                sexp(
                  al_sym("a1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("call"), "rt_w1r5_clamp_s8", sexp(al_sym("+"), al_sym("fw"), int64_t{4})),
                    int64_t{3}
                  )
                ),
                sexp(
                  al_sym("a2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("call"), "rt_w1r5_clamp_s8", sexp(al_sym("+"), al_sym("fw"), int64_t{3})),
                    int64_t{3}
                  )
                ),
                sexp(
                  al_sym("a3"),
                  al_sym("i64"),
                  sexp(al_sym("sar"), sexp(al_sym("+"), al_sym("a1"), int64_t{1}), int64_t{1})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("p"), al_sym("s2"))),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("+"), al_sym("p1"), al_sym("a3")))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("p"), al_sym("step"))),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("+"), al_sym("p0"), al_sym("a2")))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("-"), al_sym("q0"), al_sym("a1")))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("step"))),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(al_sym("call"), "rt_w1r5_clamp255", sexp(al_sym("-"), al_sym("q1"), al_sym("a3")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Portable exact scalar VP8 normal loop filter across `count` (8 or 16) lines.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8_lpf_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8_lpf_sw",
    sexp(
      sexp(al_sym("mode"), al_sym("i64")),
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("stride"), al_sym("i64")),
      sexp(al_sym("cnt"), al_sym("i64")),
      sexp(al_sym("blh"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("is_mb"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("mode"), int64_t{2}),
            int64_t{1},
            int64_t{0}
          )
        ),
        sexp(al_sym("is_v"), al_sym("i64"), sexp(al_sym("and"), al_sym("mode"), int64_t{1})),
        sexp(
          al_sym("tap_step"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("is_v"), int64_t{0}),
            int64_t{1},
            al_sym("stride")
          )
        ),
        sexp(
          al_sym("line_step"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("is_v"), int64_t{0}),
            al_sym("stride"),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("blim"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("blh"), int64_t{16}), int64_t{255})
        ),
        sexp(
          al_sym("thresh2"),
          al_sym("i64"),
          sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("blim"), int64_t{1}), int64_t{1})
        ),
        sexp(
          al_sym("lim"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("blh"), int64_t{8}), int64_t{255})
        ),
        sexp(al_sym("hev"), al_sym("i64"), sexp(al_sym("and"), al_sym("blh"), int64_t{255})),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
        sexp(
          al_sym("call-void"),
          "rt_w1r5_vp8_lpf_line",
          al_sym("is_mb"),
          sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("*"), al_sym("i"), al_sym("line_step"))),
          al_sym("tap_step"),
          al_sym("thresh2"),
          al_sym("lim"),
          al_sym("hev")
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      )
    )
  );
}

/// Checked VP8 normal loop filter entrypoint: validates tags, H/V row-local column bounds, fuel, and dispatches HW.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_vp8_lpf_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_vp8_lpf",
    sexp(
      sexp(al_sym("mode_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("stride_v"), al_sym("val")),
      sexp(al_sym("cnt_v"), al_sym("val")),
      sexp(al_sym("blh_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst")))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("mode_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("stride_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("cnt_v")),
                  sexp(al_sym("val->i64"), al_sym("blh_v"))
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("mode"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mode_v")), int64_t{3})
          ),
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("stride"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("stride_v")), int64_t{3})
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
          ),
          sexp(
            al_sym("blh"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("blh_v")), int64_t{3})
          ),
          sexp(
            al_sym("blim"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("blh"), int64_t{16}), int64_t{255})
          ),
          sexp(
            al_sym("lim"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("blh"), int64_t{8}), int64_t{255})
          ),
          sexp(al_sym("hev"), al_sym("i64"), sexp(al_sym("and"), al_sym("blh"), int64_t{255})),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("mode"), int64_t{3}),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("cnt"), int64_t{8}),
              sexp(al_sym("!="), al_sym("cnt"), int64_t{16})
            ),
            sexp(al_sym("u>"), al_sym("blim"), int64_t{193}),
            sexp(al_sym("u>"), al_sym("lim"), int64_t{63}),
            sexp(al_sym("u>"), al_sym("hev"), int64_t{2}),
            sexp(
              al_sym("!="),
              al_sym("blh"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), al_sym("blim"), int64_t{16}),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("lim"), int64_t{8}), al_sym("hev"))
              )
            ),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen"))
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mode"), int64_t{1}), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("stride"), al_sym("cnt")),
              sexp(al_sym("u>"), al_sym("stride"), sexp(al_sym("shr"), al_sym("dlen"), int64_t{2})),
              sexp(al_sym("u<"), al_sym("doff"), sexp(al_sym("shl"), al_sym("stride"), int64_t{2})),
              sexp(al_sym("<"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), al_sym("cnt")),
              sexp(
                al_sym("u>"),
                sexp(al_sym("*"), int64_t{3}, al_sym("stride")),
                sexp(al_sym("-"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), al_sym("cnt"))
              ),
              sexp(
                al_sym("u>"),
                sexp(al_sym("urem"), al_sym("doff"), al_sym("stride")),
                sexp(al_sym("-"), al_sym("stride"), al_sym("cnt"))
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("dlen"), int64_t{8}),
                sexp(al_sym("<"), al_sym("stride"), int64_t{8}),
                sexp(
                  al_sym("u>"),
                  al_sym("stride"),
                  sexp(
                    al_sym("udiv"),
                    sexp(al_sym("-"), al_sym("dlen"), int64_t{4}),
                    sexp(al_sym("-"), al_sym("cnt"), int64_t{1})
                  )
                ),
                sexp(al_sym("<"), al_sym("doff"), int64_t{4}),
                sexp(al_sym("<"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), int64_t{4}),
                sexp(
                  al_sym("u>"),
                  sexp(al_sym("*"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}), al_sym("stride")),
                  sexp(al_sym("-"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), int64_t{4})
                )
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("col"),
                  al_sym("i64"),
                  sexp(al_sym("urem"), al_sym("doff"), al_sym("stride"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("col"), int64_t{4}),
                  sexp(al_sym("u>"), al_sym("col"), sexp(al_sym("-"), al_sym("stride"), int64_t{4}))
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{4})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                al_sym("doff")
              )
            ),
            sexp(al_sym("done"), al_sym("i64"), int64_t{0}),
            sexp(
              al_sym("mc"),
              al_sym("i64"),
              sexp(al_sym("or"), al_sym("mode"), sexp(al_sym("shl"), al_sym("cnt"), int64_t{4}))
            )
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("wasm32"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hd"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_r5_vp8_lpf_hw",
                        sexp(al_sym("or"), al_sym("mc"), int64_t{4096}),
                        al_sym("dp"),
                        al_sym("stride"),
                        al_sym("blh")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                  )
                )
              )
            ),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hd"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_r5_vp8_lpf_hw",
                        sexp(al_sym("or"), al_sym("mc"), int64_t{4096}),
                        al_sym("dp"),
                        al_sym("stride"),
                        al_sym("blh")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                  )
                )
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("hm"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                          int64_t{2},
                          int64_t{1}
                        )
                      ),
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_r5_vp8_lpf_hw",
                          sexp(al_sym("or"), al_sym("mc"), sexp(al_sym("shl"), al_sym("hm"), int64_t{12})),
                          al_sym("dp"),
                          al_sym("stride"),
                          al_sym("blh")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("done"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_w1r5_vp8_lpf_sw",
              al_sym("mode"),
              al_sym("dp"),
              al_sym("stride"),
              al_sym("cnt"),
              al_sym("blh")
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Build one shared/affine pair of 9-arg R5 codec entrypoints tailcalling `target` with affine 0 or 1.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_mk_pair(auto sfx, auto target) {
  return al_list(
    al_quasiquote(sexp(
      al_sym("routine"),
      al_unquote(al_cat("rt_b_r5_", sfx)),
      sexp(
        sexp(al_sym("flt"), al_sym("val")),
        sexp(al_sym("bpp"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("raw"), al_sym("val")),
        sexp(al_sym("roff"), al_sym("val")),
        sexp(al_sym("prev"), al_sym("val")),
        sexp(al_sym("poff"), al_sym("val")),
        sexp(al_sym("rb"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        al_unquote(target),
        al_sym("flt"),
        al_sym("bpp"),
        al_sym("dst"),
        al_sym("doff"),
        al_sym("raw"),
        al_sym("roff"),
        al_sym("prev"),
        al_sym("poff"),
        al_sym("rb"),
        int64_t{0}
      )
    )),
    al_quasiquote(sexp(
      al_sym("routine"),
      al_unquote(al_cat("rt_fbip_r5_", sfx)),
      sexp(
        sexp(al_sym("flt"), al_sym("val")),
        sexp(al_sym("bpp"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("raw"), al_sym("val")),
        sexp(al_sym("roff"), al_sym("val")),
        sexp(al_sym("prev"), al_sym("val")),
        sexp(al_sym("poff"), al_sym("val")),
        sexp(al_sym("rb"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        al_unquote(target),
        al_sym("flt"),
        al_sym("bpp"),
        al_sym("dst"),
        al_sym("doff"),
        al_sym("raw"),
        al_sym("roff"),
        al_sym("prev"),
        al_sym("poff"),
        al_sym("rb"),
        int64_t{1}
      )
    ))
  );
}

/// Build all per-codec specialized R5 entrypoints for automatic dead-code tree-shaking.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_split_entries(auto specs, auto acc) {
  if (al_is_null(specs)) {
    return acc;
  } else {
    return xa_air_rt_w1r5_split_entries(
      al_tail(specs),
      al_append(xa_air_rt_w1r5_mk_pair(al_head(al_head(specs)), al_tail(al_head(specs))), acc)
    );
  }
}

/// Shared and affine FBIP entrypoints for all 5 R5 codec builtins plus per-codec tree-shaken entrypoints.
// local
[[nodiscard]] AlVal xa_air_rt_w1r5_entries() {
  return al_append(xa_air_rt_w1r5_split_entries(
    sexp(
      al_cons("png_core", "rt_w1r5_png_core"),
      al_cons("pal8_rows", "rt_w1r5_pal8_rows_ext"),
      al_cons("alpha_splice", "rt_w1r5_alpha_splice_ext"),
      al_cons("media_row", "rt_w1r5_media_row_ext"),
      al_cons("media_ext", "rt_w1r5_media_ext"),
      al_cons("color_row", "rt_w1r5_color_row_ext"),
      al_cons("color_strip420", "rt_w1r5_color_strip420_ext"),
      al_cons("vp8_fancy_strip", "rt_w1r5_vp8_fancy_strip_ext"),
      al_cons("color_strip_rgb420", "rt_w1r5_color_strip_rgb420_ext"),
      al_cons("color_ext", "rt_w1r5_color_ext"),
      al_cons("inflate_ext", "rt_w1r5_inflate_ext"),
      al_cons("jpeg_emit_ext", "rt_w1r5_jpeg_emit_ext"),
      al_cons("jpeg_enc_row_ext", "rt_w1r5_jpeg_enc_row_ext"),
      al_cons("jpeg_dec_ext", "rt_w1r5_jpeg_dec_ext"),
      al_cons("vp8l_dec_ext", "rt_w1r5_vp8l_dec_ext"),
      al_cons("vp8l_xform_u8_ext", "rt_w1r5_vp8l_xform_u8_ext"),
      al_cons("jpeg_prog_ext", "rt_w1r5_jpeg_prog_ext"),
      al_cons("vp8_ext", "rt_w1r5_vp8_ext")
    ),
    nullptr
  ), sexp(
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_png_unfilter_row",
      sexp(
        sexp(al_sym("flt"), al_sym("val")),
        sexp(al_sym("bpp"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("raw"), al_sym("val")),
        sexp(al_sym("roff"), al_sym("val")),
        sexp(al_sym("prev"), al_sym("val")),
        sexp(al_sym("poff"), al_sym("val")),
        sexp(al_sym("rb"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_png_unfilter",
        al_sym("flt"),
        al_sym("bpp"),
        al_sym("dst"),
        al_sym("doff"),
        al_sym("raw"),
        al_sym("roff"),
        al_sym("prev"),
        al_sym("poff"),
        al_sym("rb"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_u8_vec_png_unfilter_row",
      sexp(
        sexp(al_sym("flt"), al_sym("val")),
        sexp(al_sym("bpp"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("raw"), al_sym("val")),
        sexp(al_sym("roff"), al_sym("val")),
        sexp(al_sym("prev"), al_sym("val")),
        sexp(al_sym("poff"), al_sym("val")),
        sexp(al_sym("rb"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_png_unfilter",
        al_sym("flt"),
        al_sym("bpp"),
        al_sym("dst"),
        al_sym("doff"),
        al_sym("raw"),
        al_sym("roff"),
        al_sym("prev"),
        al_sym("poff"),
        al_sym("rb"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_vp8l_xform",
      sexp(
        sexp(al_sym("op"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("prev"), al_sym("val")),
        sexp(al_sym("poff"), al_sym("val")),
        sexp(al_sym("px"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_vp8l_xform",
        al_sym("op"),
        al_sym("dst"),
        al_sym("doff"),
        al_sym("prev"),
        al_sym("poff"),
        al_sym("px"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_i32_vec_vp8l_xform",
      sexp(
        sexp(al_sym("op"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("prev"), al_sym("val")),
        sexp(al_sym("poff"), al_sym("val")),
        sexp(al_sym("px"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_vp8l_xform",
        al_sym("op"),
        al_sym("dst"),
        al_sym("doff"),
        al_sym("prev"),
        al_sym("poff"),
        al_sym("px"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_jpeg_idct8x8",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("stride4"), al_sym("val")),
        sexp(al_sym("coeffs"), al_sym("val")),
        sexp(al_sym("coff"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_idct8x8",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("stride4"),
        al_sym("coeffs"),
        al_sym("coff"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_i32_vec_jpeg_idct8x8",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("stride4"), al_sym("val")),
        sexp(al_sym("coeffs"), al_sym("val")),
        sexp(al_sym("coff"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_idct8x8",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("stride4"),
        al_sym("coeffs"),
        al_sym("coff"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_jpeg_fdct8x8",
      sexp(
        sexp(al_sym("ws"), al_sym("val")),
        sexp(al_sym("coff"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("stride"), al_sym("val")),
        sexp(al_sym("quant"), al_sym("val")),
        sexp(al_sym("qoff"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_fdct8x8",
        al_sym("ws"),
        al_sym("coff"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("stride"),
        al_sym("quant"),
        al_sym("qoff"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_i64_vec_jpeg_fdct8x8",
      sexp(
        sexp(al_sym("ws"), al_sym("val")),
        sexp(al_sym("coff"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("stride"), al_sym("val")),
        sexp(al_sym("quant"), al_sym("val")),
        sexp(al_sym("qoff"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_fdct8x8",
        al_sym("ws"),
        al_sym("coff"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("stride"),
        al_sym("quant"),
        al_sym("qoff"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_vp8_lpf",
      sexp(
        sexp(al_sym("mode"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("stride"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val")),
        sexp(al_sym("blh"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_vp8_lpf",
        al_sym("mode"),
        al_sym("dst"),
        al_sym("doff"),
        al_sym("stride"),
        al_sym("cnt"),
        al_sym("blh"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_u8_vec_vp8_lpf",
      sexp(
        sexp(al_sym("mode"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("stride"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val")),
        sexp(al_sym("blh"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1r5_vp8_lpf",
        al_sym("mode"),
        al_sym("dst"),
        al_sym("doff"),
        al_sym("stride"),
        al_sym("cnt"),
        al_sym("blh"),
        int64_t{1}
      )
    )
  ));
}

/// Assemble all Wave 13 R5 runtime routines into one flat list appended to xa-air-rt-w1f-routines.
[[nodiscard]] AlVal xa_air_rt_w1r5_routines() {
  return al_append(al_list(xa_air_rt_w1r5_clone_i64v_routine()), al_append(xa_air_rt_w1r5_hw_stubs(), al_append(al_list(
    xa_air_rt_w1r5_png_sw_routine(),
    xa_air_rt_w1r5_media_ext_sw_routine(),
    xa_air_rt_w1r5_pal8_rows_routine(),
    xa_air_rt_w1r5_pal8_rows_ext_routine(),
    xa_air_rt_w1r5_alpha_splice_ext_routine(),
    xa_air_rt_w1r5_media_row_ext_routine(),
    xa_air_rt_w1r5_media_ext_routine(),
    xa_air_rt_w1r5_color_sw_routine(),
    xa_air_rt_w1r5_color420_dir_sw_routine(),
    xa_air_rt_w1r5_color_strip420_routine(),
    xa_air_rt_w1r5_vp8_fancy_dir_sw_routine(),
    xa_air_rt_w1r5_vp8_fancy_strip_routine(),
    xa_air_rt_w1r5_color_strip_rgb420_routine(),
    xa_air_rt_w1r5_color_strip_ext_routine(
      "rt_w1r5_color_strip420_ext",
      "rt_w1r5_color_strip420",
      int64_t{10},
      int64_t{11},
      true
    ),
    xa_air_rt_w1r5_color_strip_ext_routine(
      "rt_w1r5_vp8_fancy_strip_ext",
      "rt_w1r5_vp8_fancy_strip",
      int64_t{10},
      int64_t{15},
      true
    ),
    xa_air_rt_w1r5_color_strip_ext_routine(
      "rt_w1r5_color_strip_rgb420_ext",
      "rt_w1r5_color_strip_rgb420",
      int64_t{11},
      int64_t{11},
      nullptr
    ),
    xa_air_rt_w1r5_color_row_ext_routine(),
    xa_air_rt_w1r5_color_ext_routine(),
    xa_air_rt_w1r5_inflate_ext_routine(),
    xa_air_rt_w1r5_jpeg_emit_ext_routine(),
    xa_air_rt_w1r5_jpeg_enc_row_ext_routine(),
    xa_air_rt_w1r5_jpeg_dec_ext_routine(),
    xa_air_rt_w1r5_vp8l_dec_ext_routine(),
    xa_air_rt_w1r5_vp8l_xform_u8_routine(),
    xa_air_rt_w1r5_jpeg_prog_dc_routine(),
    xa_air_rt_w1r5_jpeg_prog_dc_sc_routine(),
    xa_air_rt_w1r5_jpeg_prog_safe_routine(),
    xa_air_rt_w1r5_jpeg_prog_ext_routine(),
    xa_air_rt_w1r5_vp8_lpf_plane_routine(),
    xa_air_rt_w1r5_vp8_p0_row_routine(),
    xa_air_rt_w1r5_vp8_ext_routine(),
    xa_air_rt_w1r5_png_core_routine(),
    xa_air_rt_w1r5_png_routine(),
    xa_air_rt_w1r5_vp8l_avg2_routine(),
    xa_air_rt_w1r5_vp8l_add_routine(),
    xa_air_rt_w1r5_vp8l_sad_routine(),
    xa_air_rt_w1r5_vp8l_clamp_routine(),
    xa_air_rt_w1r5_vp8l_sw_routine(),
    xa_air_rt_w1r5_vp8l_routine(),
    xa_air_rt_w1r5_clamp255_routine(),
    xa_air_rt_w1r5_idct_sw_routine(),
    xa_air_rt_w1r5_idct_routine(),
    xa_air_rt_w1r5_quant1_routine(),
    xa_air_rt_w1r5_nat_to_zz_routine(),
    xa_air_rt_w1r5_fdct_sw_routine(),
    xa_air_rt_w1r5_fdct_chkq_sw_routine(),
    xa_air_rt_w1r5_fdct_routine(),
    xa_air_rt_w1r5_clamp_s8_routine(),
    xa_air_rt_w1r5_adiff_routine(),
    xa_air_rt_w1r5_vp8_lpf_line_routine(),
    xa_air_rt_w1r5_vp8_lpf_sw_routine(),
    xa_air_rt_w1r5_vp8_lpf_routine()
  ), xa_air_rt_w1r5_entries())));
}

