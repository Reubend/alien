// [Alien pure view (cpp) | 53 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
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
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }

/// Flatten a list of Alien-S v2 form groups preserving declaration order.
// local
[[nodiscard]] AlVal xa_acr_rt_concat(auto groups) {
  return al_reverse(xa_air_rt_w2p_concat_rev(groups, nullptr));
}

/// Emit scheduler configuration, allocator state, and the pooled TC globals.
// local
[[nodiscard]] AlVal xa_acr_rt_data_config_ir(auto acc) {
  return xa_asm(
    acc,
    align8(),
    label("acr_inited"),
    quad_data(int64_t{0}),
    label("acr_sched_lock"),
    quad_data(int64_t{0}),
    label("acr_nworkers"),
    quad_data(int64_t{0}),
    label("acr_slice_budget"),
    quad_data(int64_t{2000}),
    label("acr_stack_bytes"),
    quad_data(int64_t{262144}),
    label("acr_max_frame"),
    quad_data(int64_t{0}),
    label("acr_guard_bytes"),
    quad_data(int64_t{36864}),
    label("acr_max_live"),
    quad_data(int64_t{100000}),
    label("acr_max_mbox"),
    quad_data(int64_t{1000000}),
    label("acr_workers_ptr"),
    quad_data(int64_t{0}),
    label("acr_tbl_lock"),
    quad_data(int64_t{0}),
    label("acr_tbl_ptr"),
    quad_data(int64_t{0}),
    label("acr_desc_lock"),
    quad_data(int64_t{0}),
    label("acr_desc_ptr"),
    quad_data(int64_t{0}),
    label("acr_desc_end"),
    quad_data(int64_t{0}),
    label("acr_desc_free"),
    quad_data(int64_t{0}),
    label("acr_rr_seed"),
    quad_data(int64_t{0}),
    label("acr_lib_thr_lock"),
    quad_data(int64_t{0}),
    label("acr_lib_thr_tab"),
    quad_data(int64_t{0}),
    label("acr_lib_thr_n"),
    quad_data(int64_t{0}),
    label("acr_lib_map_tab"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_main_lock"),
    quad_data(int64_t{0}),
    label("acr_main_act"),
    quad_data(int64_t{0}),
    label("acr_use_fsgsbase"),
    quad_data(int64_t{0}),
    label("acr_tc_pgsz"),
    quad_data(int64_t{0}),
    label("acr_pool_cap"),
    quad_data(int64_t{64}),
    label("acr_steal_enabled"),
    quad_data(int64_t{1}),
    label("acr_slab_enabled"),
    quad_data(int64_t{1}),
    label("acr_nursery_bytes"),
    quad_data(int64_t{16384}),
    label("acr_nursery_max"),
    quad_data(int64_t{0}),
    label("acr_slab_free"),
    quad_data(int64_t{0}),
    label("acr_slab_lock"),
    quad_data(int64_t{0}),
    label("acr_slab_cur"),
    quad_data(int64_t{0}),
    label("acr_slab_end"),
    quad_data(int64_t{0}),
    label("acr_sarg_lock"),
    quad_data(int64_t{0}),
    label("acr_sarg_free"),
    quad_data(int64_t{0}),
    label("acr_sarg_ptr"),
    quad_data(int64_t{0}),
    label("acr_sarg_end"),
    quad_data(int64_t{0}),
    label("acr_desc_batches"),
    quad_data(int64_t{0}),
    label("acr_sarg_batches"),
    quad_data(int64_t{0}),
    label("acr_slab_batches"),
    quad_data(int64_t{0}),
    label("acr_tcp_lock"),
    quad_data(int64_t{0}),
    label("acr_tcp_free"),
    quad_data(int64_t{0}),
    label("acr_tcp_cur"),
    quad_data(int64_t{0}),
    label("acr_tcp_batches"),
    quad_data(int64_t{0}),
    label("acr_tc_cache"),
    quad_data(int64_t{1024}),
    label("acr_tc_eff_cap"),
    quad_data(int64_t{1024}),
    label("acr_glane_any"),
    quad_data(int64_t{0})
  );
}

/// Emit the remaining shared state and counters in their original cache-line layout.
// local
[[nodiscard]] AlVal xa_acr_rt_data_shared_ir(auto acc) {
  return xa_asm(
    acc,
    label("acr_cblk_lock"),
    quad_data(int64_t{0}),
    label("acr_cblk_ptr"),
    quad_data(int64_t{0}),
    label("acr_cblk_end"),
    quad_data(int64_t{0}),
    label("acr_cblk_free"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_cblk_batches"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_msg_lock"),
    quad_data(int64_t{0}),
    label("acr_msg_head"),
    quad_data(int64_t{0}),
    label("acr_msg_cnt"),
    quad_data(int64_t{0}),
    label("acr_msg_cap"),
    quad_data(int64_t{0}),
    label("acr_msg_batches"),
    quad_data(int64_t{0}),
    label("acr_msg_gact"),
    quad_data(int64_t{0}),
    label("acr_msg_trim_act"),
    quad_data(int64_t{0}),
    label("acr_msg_trim_ns"),
    quad_data(int64_t{0}),
    label("acr_sim_seed"),
    quad_data(int64_t{0}),
    label("acr_sim_rng"),
    quad_data(int64_t{0}),
    label("acr_sim_started"),
    quad_data(int64_t{0}),
    label("acr_sim_tc_oom"),
    quad_data(int64_t{0}),
    label("acr_rmon_lock"),
    quad_data(int64_t{0}),
    label("acr_rmon_head"),
    quad_data(int64_t{0}),
    label("acr_rmon_next_ref"),
    quad_data(int64_t{1}),
    label("acr_next_ref"),
    quad_data(int64_t{1}),
    label("acr_rmon_fl_lock"),
    quad_data(int64_t{0}),
    label("acr_rmon_fl_head"),
    quad_data(int64_t{0}),
    label("acr_rwatch_lock"),
    quad_data(int64_t{0}),
    label("acr_rwatch_head"),
    quad_data(int64_t{0}),
    label("acr_rwatch_cnt"),
    quad_data(int64_t{0}),
    label("acr_rwatch_fl_lock"),
    quad_data(int64_t{0}),
    label("acr_rwatch_fl_head"),
    quad_data(int64_t{0}),
    label("acr_conn_fl_lock"),
    quad_data(int64_t{0}),
    label("acr_conn_fl_head"),
    quad_data(int64_t{0}),
    label("acr_sym_ok"),
    quad_data(int64_t{0}),
    label("acr_sym_down"),
    quad_data(int64_t{0}),
    label("acr_sym_normal"),
    quad_data(int64_t{0}),
    label("acr_sym_error"),
    quad_data(int64_t{0}),
    label("acr_mv_pin_budget"),
    quad_data(int64_t{4096}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_tc_attached"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_live_actors"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_slab_cold_pages"),
    quad_data(int64_t{0}),
    label("acr_slab_warm_count"),
    quad_data(int64_t{0}),
    label("acr_reactor_wshards"),
    quad_data(int64_t{0}),
    label("acr_reactor_nwshards"),
    quad_data(int64_t{0}),
    label("acr_idle_sleepers"),
    quad_data(int64_t{0}),
    label("acr_idle_nappers"),
    quad_data(int64_t{0}),
    label("acr_idle_spinner"),
    quad_data(int64_t{0}),
    label("acr_lib_stopping"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_cap_lock"),
    quad_data(int64_t{0}),
    label("acr_cap_free"),
    quad_data(int64_t{0}),
    label("acr_cap_cnt"),
    quad_data(int64_t{0}),
    label("acr_old_pool_lock"),
    quad_data(int64_t{0}),
    label("acr_old_pool_free"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_old_pool_cnt"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_old_pool_cap"),
    quad_data(int64_t{0}),
    label("acr_old_pool_bytes"),
    quad_data(int64_t{0}),
    label("acr_old_pool_hits"),
    quad_data(int64_t{0}),
    label("acr_old_pool_misses"),
    quad_data(int64_t{0}),
    label("acr_old_pool_dnz"),
    quad_data(int64_t{0}),
    label("acr_old_bkt_act"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_old_bkt_seen"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_old_bkt_ns"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_nur_grown"),
    quad_data(int64_t{0}),
    label("acr_nur_budget"),
    quad_data(int64_t{0}),
    label("acr_wake_stats"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_vdso_clock_fn"),
    quad_data(int64_t{0}),
    label("acr_vdso_clock_clo"),
    quad_data(int64_t{8224}),
    quad_data(int64_t{0}),
    quad_data(int64_t{2}),
    quad_data(int64_t{0})
  );
}

/// Emit the Wave 12D parked-image template arena and class hints and native main's fan-in lane state.
// local
[[nodiscard]] AlVal xa_acr_rt_data_w12d_ir(auto acc) {
  return xa_asm(
    acc,
    label("acr_stpl_lock"),
    quad_data(int64_t{0}),
    label("acr_stpl_ptr"),
    quad_data(int64_t{0}),
    label("acr_stpl_end"),
    quad_data(int64_t{0}),
    label("acr_stpl_bytes"),
    quad_data(int64_t{0}),
    label("acr_dimg_hints"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_mlane_head"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_mlane_free"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_mlane_ovf"),
    quad_data(int64_t{0}),
    label("acr_mlane_pfirst"),
    quad_data(int64_t{0}),
    label("acr_mlane_pcur"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0})
  );
}

/// Emit forward x86-64 .data IR, ending with the apply-list and actor builtin closures.
[[nodiscard]] AlVal xa_acr_rt_data_ir() {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_acr_rt_data_config_ir(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_acr_rt_data_shared_ir(_x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_acr_rt_data_w12d_ir(_x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_acr_links_data_ir(_x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_acr_rt_data_sleep_ir(_x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_rt_data_bclo("acr_apply_list_clo", "rt_acr_apply_list_entry", int64_t{0}, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_rt_data_bclo("rt_acr_clo_self", "rt_acr_self", int64_t{0}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_rt_data_bclo("rt_acr_clo_spawn", "rt_acr_spawn", int64_t{2}, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_rt_data_bclo("rt_acr_clo_send", "rt_acr_send", int64_t{2}, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_rt_data_bclo("rt_acr_clo_recv", "rt_acr_recv", int64_t{0}, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_rt_data_bclo("rt_acr_clo_recv_timeout", "rt_acr_recv_timeout", int64_t{1}, _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_rt_data_bclo(
      "rt_acr_clo_recv_mbox_raw",
      "rt_acr_recv_mbox_raw",
      int64_t{1},
      _x_th_12
    );
    return xa_rt_data_bclo("rt_acr_clo_monitor", "rt_acr_monitor", int64_t{1}, _x_th_13);
  }());
}

/// Return the exact list of static .data labels defined by xa-acr-rt-data-ir.
[[nodiscard]] AlVal xa_acr_rt_data_labels() {
  return xa_append_fast(
    xa_acr_links_data_labels(),
    al_list(
      "acr_inited",
      "acr_sched_lock",
      "acr_nworkers",
      "acr_slice_budget",
      "acr_stack_bytes",
      "acr_max_frame",
      "acr_guard_bytes",
      "acr_max_live",
      "acr_max_mbox",
      "acr_workers_ptr",
      "acr_tbl_lock",
      "acr_tbl_ptr",
      "acr_desc_lock",
      "acr_desc_ptr",
      "acr_desc_end",
      "acr_desc_free",
      "acr_live_actors",
      "acr_rr_seed",
      "acr_main_lock",
      "acr_main_act",
      "acr_lib_thr_lock",
      "acr_lib_thr_tab",
      "acr_lib_thr_n",
      "acr_lib_map_tab",
      "acr_lib_stopping",
      "acr_use_fsgsbase",
      "acr_tc_pgsz",
      "acr_pool_cap",
      "acr_steal_enabled",
      "acr_slab_enabled",
      "acr_nursery_bytes",
      "acr_nursery_max",
      "acr_slab_free",
      "acr_slab_lock",
      "acr_slab_cur",
      "acr_slab_end",
      "acr_slab_cold_pages",
      "acr_slab_warm_count",
      "acr_reactor_wshards",
      "acr_reactor_nwshards",
      "acr_sarg_lock",
      "acr_sarg_free",
      "acr_sarg_ptr",
      "acr_sarg_end",
      "acr_desc_batches",
      "acr_sarg_batches",
      "acr_slab_batches",
      "acr_tcp_lock",
      "acr_tcp_free",
      "acr_tcp_cur",
      "acr_tcp_batches",
      "acr_tc_attached",
      "acr_tc_cache",
      "acr_tc_eff_cap",
      "acr_glane_any",
      "acr_cblk_lock",
      "acr_cblk_ptr",
      "acr_cblk_end",
      "acr_cblk_free",
      "acr_cblk_batches",
      "acr_msg_lock",
      "acr_msg_head",
      "acr_msg_cnt",
      "acr_msg_cap",
      "acr_msg_batches",
      "acr_msg_gact",
      "acr_msg_trim_act",
      "acr_msg_trim_ns",
      "acr_sim_seed",
      "acr_sim_rng",
      "acr_sim_started",
      "acr_sim_tc_oom",
      "acr_idle_sleepers",
      "acr_idle_nappers",
      "acr_sleep_bits",
      "acr_idle_spinner",
      "acr_rmon_lock",
      "acr_rmon_head",
      "acr_rmon_next_ref",
      "acr_next_ref",
      "acr_rmon_fl_lock",
      "acr_rmon_fl_head",
      "acr_rwatch_lock",
      "acr_rwatch_head",
      "acr_rwatch_cnt",
      "acr_rwatch_fl_lock",
      "acr_rwatch_fl_head",
      "acr_conn_fl_lock",
      "acr_conn_fl_head",
      "acr_sym_ok",
      "acr_sym_down",
      "acr_sym_normal",
      "acr_sym_error",
      "acr_mv_pin_budget",
      "acr_cap_lock",
      "acr_cap_free",
      "acr_cap_cnt",
      "acr_old_pool_lock",
      "acr_old_pool_free",
      "acr_old_pool_cnt",
      "acr_old_pool_cap",
      "acr_old_pool_bytes",
      "acr_old_pool_hits",
      "acr_old_pool_misses",
      "acr_old_pool_dnz",
      "acr_old_bkt_act",
      "acr_old_bkt_seen",
      "acr_old_bkt_ns",
      "acr_nur_grown",
      "acr_nur_budget",
      "acr_wake_stats",
      "acr_vdso_clock_fn",
      "acr_vdso_clock_clo",
      "acr_stpl_lock",
      "acr_stpl_ptr",
      "acr_stpl_end",
      "acr_stpl_bytes",
      "acr_dimg_hints",
      "acr_mlane_head",
      "acr_mlane_free",
      "acr_mlane_ovf",
      "acr_mlane_pfirst",
      "acr_mlane_pcur",
      "acr_apply_list_clo",
      "rt_acr_clo_self",
      "rt_acr_clo_spawn",
      "rt_acr_clo_send",
      "rt_acr_clo_recv",
      "rt_acr_clo_recv_timeout",
      "rt_acr_clo_recv_mbox_raw",
      "rt_acr_clo_monitor"
    )
  );
}

/// Return the exact quad-label relocation targets referenced by xa-acr-rt-data-ir.
[[nodiscard]] AlVal xa_acr_rt_reloc_targets() {
  return al_list(
    "rt_acr_self",
    "rt_acr_spawn",
    "rt_acr_send",
    "rt_acr_recv",
    "rt_acr_recv_timeout",
    "rt_acr_recv_mbox_raw",
    "rt_acr_monitor",
    "rt_acr_apply_list_entry"
  );
}

/// Subtract one reduction directly in GS-relative memory without clobbering a register.
// local
[[nodiscard]] AlVal xa_acr_x64_decrement_reds(auto acc) {
  return xa_op1(
    "ascii",
    al_bytes_concat(al_list(
      al_bytes_u32(int64_t{746801253}),
      al_bytes_byte(int64_t{37}),
      al_bytes_u32(int64_t{122880}),
      al_bytes_byte(int64_t{1})
    )),
    acc
  );
}

/// Emit the three-instruction poll, preserving the signed <= 0 slow-path check.
[[nodiscard]] AlVal xa_acr_x64_poll_ir() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_acr_poll"),
    xa_acr_x64_decrement_reds,
    jcc("le", "rt_acr_poll_slow"),
    ret()
  ));
}

/// Subtract one reduction from the r15-pinned TC (tc-r15 x86-64 Android) without touching %gs or a register.
// local
[[nodiscard]] AlVal xa_acr_x64_decrement_reds_r15(auto acc) {
  return xa_op1(
    "ascii",
    al_bytes_concat(al_list(
      al_bytes_byte(int64_t{73}),
      al_bytes_byte(int64_t{131}),
      al_bytes_byte(int64_t{175}),
      al_bytes_u32(int64_t{122880}),
      al_bytes_byte(int64_t{1})
    )),
    acc
  );
}

/// Emit the tc-r15 poll fast path (x86-64 Android), with the same signed <= 0 slow-path check.
// local
[[nodiscard]] AlVal xa_acr_x64_poll_ir_r15() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_acr_poll"),
    xa_acr_x64_decrement_reds_r15,
    jcc("le", "rt_acr_poll_slow"),
    ret()
  ));
}

/// Drop a lookup/owner reference; only the last reference takes the freelist lock.
// local
[[nodiscard]] AlVal xa_acr_x64_desc_release_ir() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_acr_desc_release"),
    mov_ri(int64_t{0}, int64_t{-1}),
    lock_xadd_mr(int64_t{7}, int64_t{208}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("e", "rt_acr_desc_recycle"),
    ret()
  ));
}

/// Raw Linux mremap (x86-64 syscall 25; the SysV 4th argument moves from rcx to r10) for the page-table moves of
/// linear packed-vector sends (rt_acr_mv_detach / rt_acr_mv_adopt), and madvise (28) for their copy fallback.
// local
[[nodiscard]] AlVal xa_acr_x64_mremap_ir() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_acr_sys_mremap"),
    mov_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{25}),
    syscall(),
    ret(),
    label("rt_acr_madvise"),
    mov_ri(int64_t{0}, int64_t{28}),
    syscall(),
    ret()
  ));
}

/// Prepend n zero qwords at [rdi+off..] using 16-byte SSE2 movdqu-mx stores of xmm0 (and rax for an odd tail).
// local
[[nodiscard]] AlVal xa_acr_x64_zero_qwords(auto off, auto n, auto acc) {
  if (n >= int64_t{2}) {
    return xa_acr_x64_zero_qwords(
      al_fx_add(off, int64_t{16}),
      al_fx_sub(n, int64_t{2}),
      xa_op3("movdqu-mx", int64_t{7}, off, int64_t{0}, acc)
    );
  } else if (n == int64_t{1}) {
    return xa_op3("mov-mr", int64_t{7}, off, int64_t{0}, acc);
  } else {
    return acc;
  }
}

/// Clear a retired descriptor (32 qwords) or the five control/root regions of an off-stack TC (as xa-acr-a64-clear-ir
/// does) with straight-line 16-byte SSE2 stores of a zeroed xmm0 (and one trailing 8-byte rax store for TC+69792).
// local
[[nodiscard]] AlVal xa_acr_x64_clear_ir() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_acr_clear_desc"),
    pxor_xx(int64_t{0}, int64_t{0}),
    xa_acr_x64_zero_qwords(int64_t{0}, int64_t{32}),
    ret(),
    label("rt_acr_clear_tc"),
    pxor_xx(int64_t{0}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{0}),
    xa_acr_x64_zero_qwords(int64_t{0}, int64_t{64}),
    xa_acr_x64_zero_qwords(int64_t{63392}, int64_t{4}),
    xa_acr_x64_zero_qwords(int64_t{65472}, int64_t{8}),
    xa_acr_x64_zero_qwords(int64_t{69632}, int64_t{21}),
    xa_acr_x64_zero_qwords(int64_t{122880}, int64_t{16}),
    ret()
  ));
}

/// Combine the context switch, scheduler fast paths, and the off-stack reset helper.
[[nodiscard]] AlVal xa_acr_rt_asm_ir() {
  return xa_acr_rt_concat(
    al_list(
      xa_acr_x64_switch_ir(),
      xa_acr_x64_trampoline_ir(),
      xa_acr_x64_init_frame_ir(),
      xa_acr_x64_poll_ir(),
      xa_acr_x64_desc_release_ir(),
      xa_acr_x64_clear_ir(),
      xa_acr_x64_mremap_ir()
    )
  );
}

/// Combine the tc-r15 (x86-64 Android) context switch and poll with the shared x86-64 ACR stubs: zero %gs access,
/// FSGSBASE or arch_prctl.
[[nodiscard]] AlVal xa_acr_rt_asm_ir_r15() {
  return xa_acr_rt_concat(
    al_list(
      xa_acr_x64_switch_ir_r15(),
      xa_acr_x64_trampoline_ir(),
      xa_acr_x64_init_frame_ir(),
      xa_acr_x64_poll_ir_r15(),
      xa_acr_x64_desc_release_ir(),
      xa_acr_x64_clear_ir(),
      xa_acr_x64_mremap_ir()
    )
  );
}

/// Declare handwritten ASM root signatures checked by xa-acr-check-asm-calls.
[[nodiscard]] AlVal xa_acr_rt_asm_roots() {
  return al_list(
    al_list("rt_acr_ctx_switch", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_ctx_init_frame", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_poll", nullptr, nullptr),
    al_list("rt_acr_desc_release", al_list("i64"), nullptr),
    al_list("rt_acr_clear_tc", al_list("i64"), nullptr),
    al_list("rt_acr_clear_desc", al_list("i64"), nullptr),
    al_list("rt_acr_sys_mremap", al_list("i64", "i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_madvise", al_list("i64", "i64", "i64"), al_list("i64"))
  );
}

/// Return any stock runtime routines referenced directly from handwritten ASM IR.
[[nodiscard]] AlVal xa_acr_rt_stock_asm_refs() {
  return nullptr;
}

/// Return static AIR (data ...) forms for ACR env keys, symbols, and diagnostics.
// local
[[nodiscard]] AlVal xa_acr_rt_data_forms() {
  return al_quasiquote(sexp(
    sexp(al_sym("data"), "acr_d_env_workers", "raw", "ALIEN_ACR_WORKERS="),
    sexp(al_sym("data"), "acr_d_env_budget", "raw", "ALIEN_ACR_BUDGET="),
    sexp(al_sym("data"), "acr_d_env_stack_kb", "raw", "ALIEN_ACR_STACK_KB="),
    sexp(al_sym("data"), "acr_d_env_max_live", "raw", "ALIEN_ACR_MAX_LIVE="),
    sexp(al_sym("data"), "acr_d_env_max_mbox", "raw", "ALIEN_ACR_MAX_MBOX="),
    sexp(al_sym("data"), "acr_d_env_fsgsbase", "raw", "ALIEN_ACR_FSGSBASE="),
    sexp(al_sym("data"), "acr_d_env_pool_cap", "raw", "ALIEN_ACR_POOL_CAP="),
    sexp(al_sym("data"), "acr_d_env_work_steal", "raw", "ALIEN_ACR_WORK_STEAL="),
    sexp(al_sym("data"), "acr_d_env_slab", "raw", "ALIEN_ACR_SLAB="),
    sexp(al_sym("data"), "acr_d_env_guard_pages", "raw", "ALIEN_ACR_GUARD_PAGES="),
    sexp(al_sym("data"), "acr_d_env_nursery_kb", "raw", "ALIEN_ACR_NURSERY_KB="),
    sexp(al_sym("data"), "acr_d_env_nursery_max", "raw", "ALIEN_ACR_NURSERY_MAX="),
    sexp(al_sym("data"), "acr_d_env_sim_seed", "raw", "ALIEN_ACR_SIM_SEED="),
    sexp(al_sym("data"), "acr_d_env_sim_tc_oom", "raw", "ALIEN_ACR_SIM_TC_OOM="),
    sexp(al_sym("data"), "acr_d_env_tc_cache", "raw", "ALIEN_ACR_TC_CACHE="),
    sexp(al_sym("data"), "acr_d_env_msg_pool_cap", "raw", "ALIEN_ACR_MSG_POOL_CAP="),
    sexp(al_sym("data"), "acr_d_env_old_pool_cap", "raw", "ALIEN_ACR_OLD_POOL_CAP="),
    sexp(al_sym("data"), "acr_d_env_no_vdso", "raw", "ALIEN_ACR_NO_VDSO="),
    sexp(al_sym("data"), "acr_d_env_wake_stats", "raw", "ALIEN_ACR_WAKE_STATS="),
    sexp(
      al_sym("data"),
      "acr_d_wake_stat_names",
      "raw",
      al_unquote(al_cat("ACR-WAKE-STAT direct_ok  \nACR-WAKE-STAT direct_pair\nACR-WAKE-STAT direct_root\nACR-WAKE-STAT fallback_gc\n", "ACR-WAKE-STAT delta_img  \nACR-WAKE-STAT delta_wake \nACR-WAKE-STAT lane_push  \n"))
    ),
    sexp(al_sym("data"), "acr_d_auxv_path", "raw", "/proc/self/auxv"),
    sexp(al_sym("data"), "acr_d_vdso_sym_x64", "raw", "__vdso_clock_gettime"),
    sexp(al_sym("data"), "acr_d_vdso_sym_a64", "raw", "__kernel_clock_gettime"),
    sexp(
      al_sym("data"),
      "acr_d_down_normal",
      "raw",
      sexp(
        int64_t{5},
        int64_t{4},
        int64_t{4},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{100},
        int64_t{111},
        int64_t{119},
        int64_t{110},
        int64_t{5},
        int64_t{8},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{5},
        int64_t{4},
        int64_t{6},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{110},
        int64_t{111},
        int64_t{114},
        int64_t{109},
        int64_t{97},
        int64_t{108}
      )
    ),
    sexp(
      al_sym("data"),
      "acr_d_down_error",
      "raw",
      sexp(
        int64_t{5},
        int64_t{4},
        int64_t{4},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{100},
        int64_t{111},
        int64_t{119},
        int64_t{110},
        int64_t{5},
        int64_t{8},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{5},
        int64_t{4},
        int64_t{5},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{101},
        int64_t{114},
        int64_t{114},
        int64_t{111},
        int64_t{114},
        int64_t{0}
      )
    ),
    sexp(al_sym("data"), "acr_d_sym_ok", "string", "ok"),
    sexp(al_sym("data"), "acr_d_sym_err", "string", "err"),
    sexp(al_sym("data"), "acr_d_sym_down", "string", "down"),
    sexp(al_sym("data"), "acr_d_sym_normal", "string", "normal"),
    sexp(al_sym("data"), "acr_d_sym_error", "string", "error"),
    sexp(al_sym("data"), "acr_d_sym_noproc", "string", "noproc"),
    sexp(al_sym("data"), "acr_d_msg_not_pid", "string", "Expected pid\n"),
    sexp(
      al_sym("data"),
      "acr_d_msg_sched_err",
      "string",
      "ACR scheduler initialization error\n"
    ),
    sexp(al_sym("data"), "acr_d_msg_spawn_err", "string", "ACR actor spawn error\n"),
    sexp(al_sym("data"), "acr_d_spawn_list", "string", "spawn: expected proper list, got "),
    sexp(
      al_sym("data"),
      "acr_d_msg_max_live",
      "string",
      "ACR max live actors limit exceeded\n"
    ),
    sexp(al_sym("data"), "acr_d_msg_cap_err", "string", "ACR actor capture copy error\n"),
    sexp(
      al_sym("data"),
      "acr_d_msg_net_err",
      "string",
      "Remote actor send is not supported in ACR mode\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_msg_not_actor",
      "string",
      "Actor operation called from non-actor native thread\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_msg_id_ovf",
      "string",
      "ACR local actor ID space exhausted\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_msg_ref_ovf",
      "string",
      "ACR request reference space exhausted\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_msg_mbox_full",
      "string",
      "ACR actor mailbox capacity exceeded\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_msg_mv_timeout",
      "string",
      "recv-i64-vec/recv-f64-vec: timed out waiting for a packed vector\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_msg_mv_kind",
      "string",
      "recv-i64-vec/recv-f64-vec: message is not the expected packed vector\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_msg_mv_remap",
      "string",
      "ACR linear send: heap pages could not be restored after a failed remap"
    ),
    sexp(al_sym("data"), "acr_d_msg_unser", "string", "Unserializable message value\n"),
    sexp(al_sym("data"), "acr_d_err_pfx", "string", "Error: "),
    sexp(al_sym("data"), "acr_d_nl", "string", "\n")
  ));
}

/// Emit minor-GC block transfer helper used by rt_acr_park_evac.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_park_gc_move() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_park_gc_move",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("cns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("nsz0"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("dlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("g0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tc")),
              int64_t{144}
            )
          ),
          sexp(
            al_sym("g1"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tc")),
              int64_t{152}
            )
          ),
          sexp(
            al_sym("g2"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tc")),
              int64_t{160}
            )
          ),
          sexp(
            al_sym("g3"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tc")),
              int64_t{168}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{40},
          al_sym("dst")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{56},
          al_sym("dst")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{48},
          sexp(al_sym("+"), al_sym("dst"), al_sym("dlen"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{16},
          al_sym("src")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{24},
          sexp(al_sym("+"), al_sym("src"), al_sym("slen"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{32},
          al_sym("slen")
        ),
        sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("src"), al_sym("slen"))),
        sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("src"), al_sym("slen"))),
        sexp(al_sym("call-void"), "rt_gc_entry"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("written"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{56}),
                al_sym("dst")
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{16},
            al_sym("cns")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{24},
            sexp(al_sym("+"), al_sym("cns"), al_sym("nsz"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{32},
            al_sym("nsz0")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{40},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{48},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{56},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{144},
            al_sym("g0")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{152},
            al_sym("g1")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{160},
            al_sym("g2")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{168},
            al_sym("g3")
          ),
          sexp(al_sym("ret"), al_sym("written"))
        )
      )
    )
  );
}

/// Emit nursery resizing for exhausted and cleanly parked slab actors.
// local
[[nodiscard]] AlVal xa_acr_rt_nursery_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_nursery_grow",
      sexp(
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("size"), al_sym("i64")),
        sexp(al_sym("want"), al_sym("i64")),
        sexp(al_sym("surv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("policy"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_max")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("policy"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("policy")),
              al_sym("policy")
            )
          ),
          sexp(
            al_sym("base_size"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_bytes")),
              int64_t{0}
            )
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tc")),
                int64_t{122904}
              ),
              int64_t{0}
            ),
            sexp(al_sym("=="), al_sym("ns"), int64_t{0}),
            sexp(al_sym("u<"), al_sym("size"), al_sym("base_size")),
            sexp(al_sym("u>="), al_sym("size"), al_sym("cap")),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("want"), int64_t{0}),
              sexp(
                al_sym("u<"),
                sexp(al_sym("tc-load"), al_sym("gc-bytes-alloc")),
                sexp(al_sym("shl"), al_sym("size"), int64_t{2})
              )
            ),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
              sexp(al_sym("!="), al_sym("sb"), int64_t{3})
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tc")),
                int64_t{122896}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("need2"), al_sym("i64"), sexp(al_sym("shl"), al_sym("want"), int64_t{1})),
            sexp(al_sym("target"), al_sym("i64"), sexp(al_sym("shl"), al_sym("size"), int64_t{1}))
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<"), al_sym("target"), al_sym("need2")),
              sexp(al_sym("u<"), al_sym("target"), al_sym("cap"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("target"),
              sexp(al_sym("shl"), al_sym("target"), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("target"), al_sym("cap")),
            sexp(al_sym("set!"), al_sym("target"), al_sym("cap"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("act"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{122888}
                )
              ),
              sexp(
                al_sym("stk"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("act"), int64_t{0}),
                  int64_t{0},
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{40}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("stk"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cns"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      al_sym("stk"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{48}
                      )
                    ),
                    int64_t{3456}
                  )
                ),
                sexp(
                  al_sym("held"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ns"), al_sym("cns")),
                    int64_t{0},
                    al_sym("size")
                  )
                ),
                sexp(
                  al_sym("next"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("policy"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("want"), int64_t{0}),
                      sexp(al_sym("call"), "rt_acr_nursery_auto_want", al_sym("target"), al_sym("held")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), al_sym("target"), int64_t{65536}),
                        sexp(
                          al_sym("call"),
                          "rt_acr_nursery_auto",
                          al_sym("target"),
                          al_sym("held"),
                          al_sym("surv"),
                          al_sym("size")
                        ),
                        al_sym("target")
                      )
                    ),
                    al_sym("target")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("size"), al_sym("next")),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("mem"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_acr_nur_alloc", al_sym("next"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<="), al_sym("mem"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("mem"), int64_t{-4096})
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ns"), al_sym("cns")),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_madvise_inward",
                    al_sym("ns"),
                    sexp(al_sym("+"), al_sym("ns"), al_sym("size"))
                  ),
                  sexp(al_sym("call-void"), "rt_acr_nur_free", al_sym("ns"), al_sym("size"))
                ),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_grown")),
                  int64_t{0},
                  sexp(al_sym("-"), al_sym("next"), al_sym("held"))
                ),
                sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("mem")),
                sexp(
                  al_sym("tc-store"),
                  al_sym("nursery-end"),
                  sexp(al_sym("+"), al_sym("mem"), al_sym("next"))
                ),
                sexp(al_sym("tc-store"), al_sym("nursery-size"), al_sym("next")),
                sexp(al_sym("ret"), al_sym("mem"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_nursery_auto_want",
      sexp(sexp(al_sym("target"), al_sym("i64")), sexp(al_sym("held"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("live"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("grown"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_grown")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("bud"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_budget")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("u<="),
              sexp(al_sym("*"), al_sym("live"), al_sym("target")),
              int64_t{4194304}
            ),
            sexp(
              al_sym("<="),
              sexp(al_sym("+"), sexp(al_sym("-"), al_sym("grown"), al_sym("held")), al_sym("target")),
              al_sym("bud")
            )
          ),
          sexp(al_sym("ret"), al_sym("target"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>"), al_sym("target"), int64_t{65536}),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<="), sexp(al_sym("*"), al_sym("live"), int64_t{65536}), int64_t{4194304}),
              sexp(
                al_sym("<="),
                sexp(al_sym("+"), sexp(al_sym("-"), al_sym("grown"), al_sym("held")), int64_t{65536}),
                al_sym("bud")
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{65536})
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_nursery_auto",
      sexp(
        sexp(al_sym("target"), al_sym("i64")),
        sexp(al_sym("held"), al_sym("i64")),
        sexp(al_sym("surv"), al_sym("i64")),
        sexp(al_sym("size"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("u<="),
          sexp(
            al_sym("*"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
              int64_t{0}
            ),
            al_sym("target")
          ),
          int64_t{4194304}
        ),
        sexp(al_sym("ret"), al_sym("target"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<"), sexp(al_sym("shl"), al_sym("surv"), int64_t{4}), al_sym("size")),
        sexp(al_sym("ret"), int64_t{65536})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("need"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_grown")),
                  int64_t{0}
                ),
                al_sym("held")
              ),
              al_sym("target")
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("<="),
              al_sym("need"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_budget")),
                int64_t{0}
              )
            ),
            al_sym("target"),
            int64_t{65536}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_nursery_unspill",
      sexp(sexp(al_sym("cns"), al_sym("i64")), sexp(al_sym("base_size"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("ns"), int64_t{0}),
            sexp(al_sym("=="), al_sym("ns"), al_sym("cns"))
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("hp-get")), al_sym("ns")),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("remset-count")), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tc")),
              int64_t{122904},
              int64_t{1}
            ),
            sexp(al_sym("call-void"), "rt_gc_entry"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tc")),
              int64_t{122904},
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("ns"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("ns"), al_sym("cns")),
            sexp(al_sym("!="), sexp(al_sym("hp-get")), al_sym("ns")),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("remset-count")), int64_t{0})
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("gsz"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size")))),
          sexp(al_sym("call-void"), "rt_acr_nur_free", al_sym("ns"), al_sym("gsz")),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_grown")),
            int64_t{0},
            sexp(al_sym("-"), int64_t{0}, al_sym("gsz"))
          )
        ),
        sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("cns")),
        sexp(
          al_sym("tc-store"),
          al_sym("nursery-end"),
          sexp(al_sym("+"), al_sym("cns"), al_sym("base_size"))
        ),
        sexp(al_sym("tc-store"), al_sym("nursery-size"), al_sym("base_size")),
        sexp(al_sym("hp-set"), al_sym("cns")),
        sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("cns"), al_sym("base_size")))
      )
    )
  );
}

/// Emit ACR old-gen slab pool idle trimmer and its per-bucket hysteresis; listed with the pool itself in
/// xa-acr-rt-core-routines.
[[nodiscard]] AlVal xa_acr_rt_old_pool_maint() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_old_keep_floor",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pcap"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_pool_cap")),
              int64_t{0}
            )
          ),
          sexp(al_sym("cap"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_old_pool_cap"))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("pcap"), int64_t{16}),
            int64_t{0},
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("cap"), int64_t{1048576}),
              int64_t{0},
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("cap"), int64_t{4194304}),
                int64_t{1048576},
                int64_t{4194304}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_old_pool_trim_idle",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("wseq_s"), al_sym("i64")),
        sexp(al_sym("dl"), al_sym("i64")),
        sexp(al_sym("epfd"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("keep_b"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_old_keep_floor")),
          sexp(al_sym("ba"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_old_pool_bytes")),
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_old_pool_lock")),
          sexp(al_sym("now"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("done"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("keep_b"), int64_t{0}),
            sexp(
              al_sym("<="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ba")),
                int64_t{0}
              ),
              al_sym("keep_b")
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("keep_b"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("now"), sexp(al_sym("call"), "rt_acr_now_ns"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("w"), int64_t{0}),
            sexp(al_sym("=="), al_sym("keep_b"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("b"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("b"), int64_t{6}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("mslot"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48}),
                      sexp(al_sym("+"), int64_t{127792}, sexp(al_sym("shl"), al_sym("b"), int64_t{4}))
                    )
                  ),
                  sexp(al_sym("sz"), al_sym("i64"), sexp(al_sym("shl"), int64_t{65536}, al_sym("b")))
                ),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("call"),
                        "rt_acr_slab_reclaim_yield",
                        al_sym("w"),
                        al_sym("wseq_s"),
                        al_sym("dl"),
                        al_sym("epfd")
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("mslot")),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("nx"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("mslot")),
                      int64_t{0},
                      al_sym("nx")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("mslot")),
                      int64_t{8},
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("mslot")),
                          int64_t{8}
                        ),
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ba")),
                      int64_t{0},
                      sexp(al_sym("-"), int64_t{0}, al_sym("sz"))
                    ),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("hd"), al_sym("sz"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym(">"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ba")),
              int64_t{0}
            ),
            al_sym("keep_b")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("w"), int64_t{0}),
              sexp(al_sym(">="), al_sym("done"), int64_t{16})
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("w"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_acr_slab_reclaim_yield",
                  al_sym("w"),
                  al_sym("wseq_s"),
                  al_sym("dl"),
                  al_sym("epfd")
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("b"), al_sym("i64"), int64_t{5}),
              sexp(al_sym("popped"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">="), al_sym("b"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("sz"), al_sym("i64"), sexp(al_sym("shl"), int64_t{65536}, al_sym("b"))),
                  sexp(
                    al_sym("fp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("sym-addr"), "acr_old_pool_free"),
                      sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                    )
                  ),
                  sexp(
                    al_sym("cp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("sym-addr"), "acr_old_pool_cnt"),
                      sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                    )
                  ),
                  sexp(al_sym("batch"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("n"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("fp")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("keep_b"), int64_t{0}),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("call"), "rt_acr_old_bkt_idle", al_sym("b"), al_sym("now")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("xchg"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("lk")),
                          int64_t{0},
                          int64_t{1}
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk"))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("cur_b"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("ba")),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("cur"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
                        ),
                        sexp(
                          al_sym("cnt"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("w"), int64_t{0}),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("w")),
                              int64_t{32}
                            ),
                            al_sym("wseq_s")
                          )
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym(">"), al_sym("cur_b"), al_sym("keep_b")),
                            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                            sexp(al_sym("<"), al_sym("n"), int64_t{4})
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("nx"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("cur")),
                              int64_t{0},
                              al_sym("batch")
                            ),
                            sexp(al_sym("set!"), al_sym("batch"), al_sym("cur")),
                            sexp(al_sym("set!"), al_sym("cur"), al_sym("nx")),
                            sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1})),
                            sexp(al_sym("set!"), al_sym("cur_b"), sexp(al_sym("-"), al_sym("cur_b"), al_sym("sz"))),
                            sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("fp")),
                        int64_t{0},
                        al_sym("cur")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cp")),
                        int64_t{0},
                        al_sym("cnt")
                      )
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("lk")),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ba")),
                          int64_t{0},
                          sexp(al_sym("-"), int64_t{0}, sexp(al_sym("*"), al_sym("n"), al_sym("sz")))
                        ),
                        sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("+"), al_sym("done"), al_sym("n"))),
                        sexp(al_sym("set!"), al_sym("popped"), sexp(al_sym("+"), al_sym("popped"), al_sym("n"))),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("!="), al_sym("batch"), int64_t{0}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("nx"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("batch")),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("batch"), al_sym("sz")),
                            sexp(al_sym("set!"), al_sym("batch"), al_sym("nx"))
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("-"), al_sym("b"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("popped"), int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_old_bkt_idle",
      sexp(sexp(al_sym("b"), al_sym("i64")), sexp(al_sym("now"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("b"), int64_t{3})),
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("sym-addr"), "acr_old_bkt_act"), al_sym("o"))
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sp"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("sym-addr"), "acr_old_bkt_seen"), al_sym("o"))
          ),
          sexp(
            al_sym("tp"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("sym-addr"), "acr_old_bkt_ns"), al_sym("o"))
          ),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tp")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("now"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("ts"), int64_t{0}),
            sexp(
              al_sym("!="),
              al_sym("act"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp")),
              int64_t{0},
              al_sym("act")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tp")),
              int64_t{0},
              al_sym("now")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym(">="),
              sexp(al_sym("-"), al_sym("now"), al_sym("ts")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("u>"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_bytes")),
                    int64_t{0}
                  ),
                  sexp(al_sym("call"), "rt_acr_old_warm_cap")
                ),
                int64_t{10000000},
                int64_t{250000000}
              )
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_old_warm_cap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("nw"), int64_t{4}),
            int64_t{33554432},
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nw"), int64_t{64}),
              int64_t{536870912},
              sexp(al_sym("shl"), al_sym("nw"), int64_t{23})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_old_trim_due",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("keep_b"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_old_keep_floor")),
          sexp(
            al_sym("bytes"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_bytes")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("keep_b"), int64_t{0}),
            sexp(al_sym("<="), al_sym("bytes"), al_sym("keep_b"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("b"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("ts"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("b"), int64_t{6}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("sym-addr"), "acr_old_bkt_ns"),
                        sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                      )
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("bt"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("sym-addr"), "acr_old_pool_cnt"),
                          sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                        )
                      ),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("ts"), int64_t{0}),
                    sexp(al_sym("<"), al_sym("bt"), al_sym("ts"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("ts"), al_sym("bt"))
              )
            ),
            sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ts"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
              sexp(
                al_sym("due"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("ts"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("bytes"), sexp(al_sym("call"), "rt_acr_old_warm_cap")),
                    int64_t{11000000},
                    int64_t{251000000}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("now"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("due"), al_sym("now")),
                al_sym("due"),
                sexp(al_sym("+"), al_sym("now"), int64_t{10000000})
              )
            )
          )
        )
      )
    )
  );
}

/// Emit the no-TC shutdown drain of the old-gen slab pool (for --acr --lib 0-byte teardown).
[[nodiscard]] AlVal xa_acr_rt_old_pool_drain() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_old_pool_drain",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("lp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_old_pool_lock")),
          sexp(al_sym("fbase"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_old_pool_free")),
          sexp(al_sym("cbase"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_old_pool_cnt")),
          sexp(
            al_sym("hds"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
          ),
          sexp(al_sym("b"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("xchg"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("lp")),
              int64_t{0},
              int64_t{1}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("lp")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("spin-hint"))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("b"), int64_t{6}),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("hds")),
            al_sym("b"),
            int64_t{8},
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("fbase"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("fbase"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
            ),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("cbase"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
            ),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("sym-addr"), "acr_old_bkt_seen"),
                sexp(al_sym("shl"), al_sym("b"), int64_t{3})
              )
            ),
            int64_t{0},
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "acr_old_bkt_act"),
                  sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                )
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("sym-addr"), "acr_old_bkt_ns"),
                sexp(al_sym("shl"), al_sym("b"), int64_t{3})
              )
            ),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_bytes")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_cap")),
          int64_t{0},
          int64_t{-1}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_hits")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_misses")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("lp")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("set!"), al_sym("b"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("b"), int64_t{6}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("hds")),
                  al_sym("b"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(al_sym("sz"), al_sym("i64"), sexp(al_sym("shl"), int64_t{65536}, al_sym("b")))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nx"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                  )
                ),
                sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("cur"), al_sym("sz")),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nx"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Emit heap evacuation before a receiver detaches its parked stack.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_park_evac() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_park_snap_bytes",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nnz0"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_snap_nnz", al_sym("tc"))
          ),
          sexp(
            al_sym("sc_drop"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122944})),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122952})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("b0"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  int64_t{16},
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("+"), sexp(al_sym("-"), al_sym("nnz0"), al_sym("sc_drop")), int64_t{2}),
                    int64_t{3}
                  )
                ),
                int64_t{15}
              ),
              int64_t{-16}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("b0"), int64_t{32}),
            int64_t{32},
            al_sym("b0")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_park_evac",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{248}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_enabled")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_attached")),
              int64_t{0}
            ),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("stk"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{40}
              )
            ),
            sexp(
              al_sym("ssz"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{48}
              )
            ),
            sexp(
              al_sym("top"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("stk"), al_sym("ssz")), int64_t{2560})
            ),
            sexp(al_sym("cns"), al_sym("i64"), sexp(al_sym("+"), al_sym("top"), int64_t{896})),
            sexp(
              al_sym("nsz"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_bytes")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("stk"), int64_t{0}),
              sexp(al_sym("=="), al_sym("tc"), sexp(al_sym("+"), al_sym("stk"), al_sym("ssz")))
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{168}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{192}
                ),
                int64_t{2}
              )
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("call"), "rt_acr_tc_clean", al_sym("tc")), int64_t{0}),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{120}
                ),
                sexp(al_sym("+"), al_sym("cns"), al_sym("nsz"))
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{136}
                ),
                int64_t{512}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{64}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{96}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{280}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{480}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{344}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{352}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{360}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{376}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{384}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{392}
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sv"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122920})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), al_sym("sv"), al_sym("stk")),
                sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("sv"), int64_t{48}), al_sym("top"))
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{0}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{8}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{16}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{24}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{32}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{40}),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("nursery-start")), al_sym("cns")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_grown")),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_budget")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("ret"))
              ),
              sexp(al_sym("call-void"), "rt_acr_nursery_unspill", al_sym("cns"), al_sym("nsz"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("nursery-start")), al_sym("cns")),
              sexp(
                al_sym("!="),
                sexp(al_sym("tc-load"), al_sym("nursery-end")),
                sexp(al_sym("+"), al_sym("cns"), al_sym("nsz"))
              )
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("used"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("hp-get")), al_sym("cns"))
              ),
              sexp(al_sym("fpv"), al_sym("i64"), sexp(al_sym("fp-get"))),
              sexp(
                al_sym("os"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{40})
              ),
              sexp(
                al_sym("remcnt"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{128}
                )
              ),
              sexp(
                al_sym("nsz0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{32})
              ),
              sexp(
                al_sym("sw_sz"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  int64_t{144},
                  int64_t{40}
                )
              ),
              sexp(
                al_sym("tmp"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1024}))
              ),
              sexp(al_sym("hlen"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("used"), int64_t{0}),
                sexp(al_sym(">"), al_sym("used"), al_sym("nsz")),
                sexp(al_sym("u<="), al_sym("fpv"), al_sym("stk")),
                sexp(al_sym("u>="), al_sym("fpv"), al_sym("top"))
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym(">"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), int64_t{96}, sexp(al_sym("-"), al_sym("top"), al_sym("fpv"))),
                  al_sym("sw_sz")
                ),
                int64_t{2048}
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("os"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_acr_nursery_direct_p",
                    al_sym("tc"),
                    al_sym("cns"),
                    al_sym("used")
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("os"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym(">"), al_sym("used"), int64_t{1024}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("tc")),
                      int64_t{104}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("tc")),
                      int64_t{112}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("!="), al_sym("remcnt"), int64_t{0})
                ),
                sexp(al_sym("ret"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("u>"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{56}),
                    al_sym("used")
                  ),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{48})
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym(">"), al_sym("used"), int64_t{0}),
                sexp(al_sym("!="), al_sym("remcnt"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{122904},
                    int64_t{1}
                  ),
                  sexp(al_sym("call-void"), "rt_gc_entry"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{122904},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("g0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tc")),
                        int64_t{144}
                      )
                    ),
                    sexp(
                      al_sym("g1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tc")),
                        int64_t{152}
                      )
                    ),
                    sexp(
                      al_sym("g2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tc")),
                        int64_t{160}
                      )
                    ),
                    sexp(
                      al_sym("g3"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tc")),
                        int64_t{168}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{40},
                    al_sym("tmp")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{56},
                    al_sym("tmp")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{48},
                    sexp(al_sym("+"), al_sym("tmp"), al_sym("used"))
                  ),
                  sexp(al_sym("call-void"), "rt_gc_entry"),
                  sexp(
                    al_sym("set!"),
                    al_sym("hlen"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{56}),
                      al_sym("tmp")
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{40},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{48},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{56},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{144},
                    al_sym("g0")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{152},
                    al_sym("g1")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{160},
                    al_sym("g2")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tc")),
                    int64_t{168},
                    al_sym("g3")
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("soff"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    int64_t{64},
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("hlen"), int64_t{15}), int64_t{-16})
                  )
                ),
                sexp(
                  al_sym("stk_est"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("top"), al_sym("fpv")), al_sym("sw_sz"))
                ),
                sexp(
                  al_sym("hkey"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("stk_est"), int64_t{16}), al_sym("hlen"))
                ),
                sexp(
                  al_sym("hc"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_acr_dimg_hint", al_sym("hkey"), int64_t{32})
                ),
                sexp(
                  al_sym("cls"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("hc"), int64_t{32}),
                    al_sym("hc"),
                    sexp(
                      al_sym("shr"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            al_sym("soff"),
                            sexp(al_sym("call"), "rt_acr_park_snap_bytes", al_sym("tc"))
                          ),
                          al_sym("stk_est")
                        ),
                        int64_t{1}
                      ),
                      int64_t{6}
                    )
                  )
                ),
                sexp(
                  al_sym("blk"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("cls"), int64_t{31}),
                    sexp(al_sym("call"), "rt_acr_cblk_alloc", al_sym("cls")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("blk"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("hlen"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("nb"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_acr_park_gc_move",
                            al_sym("tc"),
                            al_sym("cns"),
                            al_sym("nsz"),
                            al_sym("nsz0"),
                            al_sym("tmp"),
                            al_sym("hlen"),
                            al_sym("cns"),
                            al_sym("nsz")
                          )
                        )
                      ),
                      sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("cns"), al_sym("nb"))),
                      sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("cns"), al_sym("nsz")))
                    )
                  ),
                  sexp(al_sym("ret"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("hlen"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("hlen"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_park_gc_move",
                      al_sym("tc"),
                      al_sym("cns"),
                      al_sym("nsz"),
                      al_sym("nsz0"),
                      al_sym("tmp"),
                      al_sym("hlen"),
                      sexp(al_sym("+"), al_sym("blk"), int64_t{64}),
                      al_sym("hlen")
                    )
                  ),
                  sexp(al_sym("hp-set"), al_sym("cns")),
                  sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("cns"), al_sym("nsz")))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{0},
                al_sym("cls")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{8},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{16},
                al_sym("hlen")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{24},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{56},
                sexp(
                  al_sym("or"),
                  al_sym("hkey"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("hc"), int64_t{32}),
                    sexp(al_sym("shl"), int64_t{1}, int64_t{40}),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), sexp(al_sym("hp-get")), al_sym("cns")),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("tc")),
                      int64_t{128}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("blk")),
                  int64_t{24},
                  int64_t{2}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{248},
                al_sym("blk")
              )
            )
          )
        )
      )
    )
  );
}

/// Emit parked heap restoration and deadline clock helpers.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_park_restore() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_park_restore",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("act"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("blk"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{248}
              )
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("blk"), int64_t{0}), sexp(al_sym("ret"))),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hlen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("blk")),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("fl"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("blk")),
                  int64_t{24}
                )
              ),
              sexp(
                al_sym("ns"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{16})
              ),
              sexp(
                al_sym("ne"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{24})
              ),
              sexp(
                al_sym("nb"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("hlen"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("g0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("tc")),
                      int64_t{144}
                    )
                  ),
                  sexp(
                    al_sym("g1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("tc")),
                      int64_t{152}
                    )
                  ),
                  sexp(
                    al_sym("g2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("tc")),
                      int64_t{160}
                    )
                  ),
                  sexp(
                    al_sym("g3"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("tc")),
                      int64_t{168}
                    )
                  ),
                  sexp(
                    al_sym("nsz0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{32})
                  ),
                  sexp(al_sym("hb"), al_sym("i64"), sexp(al_sym("+"), al_sym("blk"), int64_t{64}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{40},
                  al_sym("ns")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{56},
                  al_sym("ns")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{48},
                  al_sym("ne")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{16},
                  al_sym("hb")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{24},
                  sexp(al_sym("+"), al_sym("hb"), al_sym("hlen"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{32},
                  al_sym("hlen")
                ),
                sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("hb"), al_sym("hlen"))),
                sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("hb"), al_sym("hlen"))),
                sexp(al_sym("call-void"), "rt_gc_entry"),
                sexp(
                  al_sym("set!"),
                  al_sym("nb"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{56})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{16},
                  al_sym("ns")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{24},
                  al_sym("ne")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{32},
                  al_sym("nsz0")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{40},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{48},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{56},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{144},
                  al_sym("g0")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{152},
                  al_sym("g1")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{160},
                  al_sym("g2")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tc")),
                  int64_t{168},
                  al_sym("g3")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym(">"), al_sym("hlen"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("hp-set"), al_sym("nb")),
                sexp(al_sym("hl-set"), al_sym("ne"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{248},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_acr_cblk_free", al_sym("blk"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_clock_now",
      sexp(sexp(al_sym("stc"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">"),
            al_sym("now"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126464})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126464})),
            int64_t{0},
            al_sym("now")
          )
        ),
        sexp(al_sym("ret"), al_sym("now"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dl_after",
      sexp(sexp(al_sym("now"), al_sym("i64")), sexp(al_sym("rel_ns"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("now"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym(">"),
          al_sym("rel_ns"),
          sexp(al_sym("-"), int64_t{9223372036854775807LL}, al_sym("now"))
        ),
        sexp(al_sym("ret"), int64_t{9223372036854775807LL})
      ),
      sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("now"), al_sym("rel_ns")))
    )
  );
}

/// Emit parked deadline queue and timer arming routines.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_park_timers() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_park_timer_locked",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("park_dl"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("park_dl"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{128},
            al_sym("park_dl")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{144}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("call"),
                "rt_acr_timer_insert_locked",
                al_sym("w"),
                al_sym("act"),
                al_sym("park_dl")
              )
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_timer_update_locked",
            al_sym("w"),
            al_sym("act"),
            al_sym("park_dl")
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      ),
      sexp(al_sym("call-void"), "rt_acr_timer_remove_locked", al_sym("w"), al_sym("act")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{128},
        int64_t{0}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("park_dl"), int64_t{-2}),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("stc"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126472})),
              int64_t{0}
            )
          ),
          sexp(al_sym("rel"), al_sym("i64"), sexp(al_sym("-"), int64_t{-2}, al_sym("park_dl"))),
          sexp(
            al_sym("tk"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{144})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("n"), int64_t{32}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dl"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_dl_after",
                  sexp(al_sym("call"), "rt_acr_clock_now", al_sym("stc")),
                  al_sym("rel")
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{128},
              al_sym("dl")
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("call"),
                "rt_acr_timer_insert_locked",
                al_sym("w"),
                al_sym("act"),
                al_sym("dl")
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("e"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("stc"), int64_t{126488}),
                sexp(al_sym("shl"), al_sym("n"), int64_t{5})
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{128},
            int64_t{-2}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126480})),
              int64_t{0},
              al_sym("tk")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("e")),
            int64_t{0},
            al_sym("act")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("e")),
            int64_t{8},
            sexp(al_sym("call"), "rt_acr_park_key", al_sym("act"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("e")),
            int64_t{16},
            al_sym("rel")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("e")),
            int64_t{24},
            al_sym("tk")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126472})),
            int64_t{0},
            sexp(al_sym("+"), al_sym("n"), int64_t{1})
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_park_key",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("shl"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("act")), int64_t{0}),
            int64_t{32}
          ),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{120}
            ),
            int64_t{4294967295LL}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_arm_pending_locked",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("stc"), al_sym("i64")),
        sexp(al_sym("tk"), al_sym("i64")),
        sexp(al_sym("all_p"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126472})),
              int64_t{0}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("kept"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("now"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("requeued"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("e"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("stc"), int64_t{126488}),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{5})
                )
              ),
              sexp(
                al_sym("act"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{16}
                  ),
                  int64_t{4}
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_acr_park_key", al_sym("act")),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8})
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("act")), int64_t{8}),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72})
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{128}
                  ),
                  int64_t{-2}
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{144}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("all_p"), int64_t{0}),
                  sexp(
                    al_sym(">="),
                    sexp(
                      al_sym("-"),
                      al_sym("tk"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("e"), int64_t{24})),
                        int64_t{0}
                      )
                    ),
                    int64_t{2}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("now"), int64_t{0}),
                    sexp(
                      al_sym("set!"),
                      al_sym("now"),
                      sexp(al_sym("call"), "rt_acr_clock_now", al_sym("stc"))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("dl"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_dl_after",
                          al_sym("now"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{16})
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{128},
                      al_sym("dl")
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("call"),
                          "rt_acr_timer_insert_locked",
                          al_sym("w"),
                          al_sym("act"),
                          al_sym("dl")
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{16},
                          int64_t{0}
                        ),
                        sexp(al_sym("fence")),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{128},
                          int64_t{0}
                        ),
                        sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("act")),
                        sexp(al_sym("set!"), al_sym("requeued"), int64_t{1})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ke"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), al_sym("stc"), int64_t{126488}),
                        sexp(al_sym("shl"), al_sym("kept"), int64_t{5})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("ke"), al_sym("e")),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ke")),
                        int64_t{0},
                        al_sym("act")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ke")),
                        int64_t{8},
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ke")),
                        int64_t{16},
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{16})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ke")),
                        int64_t{24},
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{24})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("kept"), sexp(al_sym("+"), al_sym("kept"), int64_t{1}))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126472})),
          int64_t{0},
          al_sym("kept")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("kept"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126480})),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126512})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("requeued"), al_sym("now"))
      )
    )
  );
}

/// Build the empty-mailbox park and timeout branch.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_mailbox_empty() {
  return sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("m"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("is_green"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_mlane_take_locked", al_sym("act")),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
            sexp(al_sym("continue"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("skip_lk"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("is_green"), int64_t{0}),
            sexp(al_sym("=="), al_sym("dl_ns"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_try_recv_handoff", al_sym("act")),
              int64_t{0}
            ),
            sexp(al_sym("continue"))
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("mlk")),
            int64_t{0},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dl_ns"), int64_t{0}),
        sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("now"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("is_green"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("dl_ns"), int64_t{-1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("stc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
                          ),
                          int64_t{0}
                        ),
                        int64_t{48}
                      )
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("is_green"), int64_t{2}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{128}
                    ),
                    int64_t{-1}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{128},
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("dl_ns"), int64_t{-1}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("is_green"), int64_t{2}),
                  sexp(
                    al_sym("set!"),
                    al_sym("dl_ns"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_dl_after",
                      sexp(al_sym("call"), "rt_acr_clock_now", al_sym("stc")),
                      sexp(al_sym("-"), int64_t{-2}, al_sym("dl_ns"))
                    )
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym(">="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126464})),
                        int64_t{0}
                      ),
                      al_sym("dl_ns")
                    ),
                    sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("now"),
                    sexp(al_sym("call"), "rt_acr_clock_now", al_sym("stc"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                      sexp(al_sym(">="), al_sym("now"), al_sym("dl_ns"))
                    ),
                    sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("dl_ns"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("now"), sexp(al_sym("call"), "rt_acr_now_ns")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("now"), al_sym("dl_ns"))
                ),
                sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("is_green"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122896})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("sched_rsp"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{40})
              ),
              sexp(
                al_sym("sched_tc"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym(">"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_attached")),
                  int64_t{0}
                ),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("call-void"), "rt_acr_park_evac")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122928})),
              int64_t{0},
              int64_t{6}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122936})),
              int64_t{0},
              al_sym("dl_ns")
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_ctx_switch",
              sexp(al_sym("+"), al_sym("act"), int64_t{24}),
              al_sym("sched_rsp"),
              al_sym("sched_tc")
            ),
            sexp(al_sym("call-void"), "rt_acr_finish_handoff"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{248}
                ),
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_acr_park_restore")
            ),
            sexp(al_sym("set!"), al_sym("tc0"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(al_sym("set!"), al_sym("is_green"), int64_t{2})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_sim_release"),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("sp"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("sp"), int64_t{4096}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{168}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_mlane_head")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_mlane_ovf")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("spin-hint")),
                sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("+"), al_sym("sp"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("sp"), int64_t{4096}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<"), al_sym("dl_ns"), int64_t{0}),
                      sexp(al_sym(">="), sexp(al_sym("-"), al_sym("dl_ns"), al_sym("now")), int64_t{50000000})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_msg_pool_trim_idle",
                        int64_t{0},
                        int64_t{0},
                        int64_t{0},
                        int64_t{-1}
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_old_pool_trim_idle",
                        int64_t{0},
                        int64_t{0},
                        int64_t{0},
                        int64_t{-1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("xchg"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{120},
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_mlane_head")),
                          int64_t{0}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_mlane_ovf")),
                          int64_t{0}
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("dl_ns"), int64_t{0}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("dl_ns"), al_sym("now"))),
                          sexp(
                            al_sym("sec"),
                            al_sym("i64"),
                            sexp(al_sym("udiv"), al_sym("rem"), int64_t{1000000000})
                          ),
                          sexp(
                            al_sym("nsec"),
                            al_sym("i64"),
                            sexp(al_sym("-"), al_sym("rem"), sexp(al_sym("*"), al_sym("sec"), int64_t{1000000000}))
                          ),
                          sexp(al_sym("tsp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ts_i")))
                        ),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("tsp"), int64_t{0}, al_sym("sec")),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("tsp"), int64_t{8}, al_sym("nsec")),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("futex"),
                          sexp(al_sym("+"), al_sym("act"), int64_t{152}),
                          int64_t{128},
                          al_sym("mseq"),
                          al_sym("ts_i"),
                          int64_t{0},
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("futex"),
                        sexp(al_sym("+"), al_sym("act"), int64_t{152}),
                        int64_t{128},
                        al_sym("mseq"),
                        int64_t{0},
                        int64_t{0},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{120},
                    int64_t{0}
                  )
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("continue"))
    )
  );
}

/// Build the lock-free private mailbox batch pop (4 KiB immediate page or odd-tagged glane chain).
// local
[[nodiscard]] AlVal xa_acr_rt_abi_mailbox_pop_batch() {
  return al_quasiquote(sexp(
    al_sym("progn"),
    al_unquote(xa_acr_links_recv_pbatch_form(true)),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("sp"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{232}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("sp"), int64_t{0}),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("sp"), int64_t{1}), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("ri"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{24})
            ),
            sexp(
              al_sym("word"),
              al_sym("i64"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                al_sym("ri"),
                int64_t{8},
                int64_t{40}
              )
            ),
            sexp(al_sym("next_i"), al_sym("i64"), sexp(al_sym("+"), al_sym("ri"), int64_t{1})),
            sexp(al_sym("p_car"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("p_cdr"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("word"), int64_t{4}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("p_car"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sp")),
                  sexp(al_sym("+"), al_sym("ri"), int64_t{1}),
                  int64_t{8},
                  int64_t{40}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("p_cdr"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sp")),
                  sexp(al_sym("+"), al_sym("ri"), int64_t{2}),
                  int64_t{8},
                  int64_t{40}
                )
              ),
              sexp(al_sym("set!"), al_sym("next_i"), sexp(al_sym("+"), al_sym("ri"), int64_t{3}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("<"),
              al_sym("next_i"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{32})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{24},
                al_sym("next_i")
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{224},
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{224}
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{224},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{232},
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("sp"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("word"), int64_t{4}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("vc"),
                  al_sym("val"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("p_car"), int64_t{6}),
                    sexp(al_sym("true")),
                    sexp(al_sym("i64->val"), al_sym("p_car"))
                  )
                ),
                sexp(
                  al_sym("vd"),
                  al_sym("val"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("p_cdr"), int64_t{6}),
                    sexp(al_sym("true")),
                    sexp(al_sym("i64->val"), al_sym("p_cdr"))
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("vc"), al_sym("vd")),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("call"), "rt_acr_decode_local_down", al_sym("word")),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("word"), int64_t{6}),
              sexp(al_sym("true")),
              sexp(al_sym("i64->val"), al_sym("word"))
            ),
            int64_t{1}
          )
        )
      )
    )
  ));
}

/// Emit the non-parking wire-decode unwind helper for detached ACR mailbox nodes.
/// Allocating the 1-slot unwind entry in its own frame guarantees the slot lives on the current
/// stack even when rt_acr_recv_mbox_impl previously parked and relocated its green-actor stack.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_recv_decode_wire() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_recv_decode_wire",
      sexp(sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("slot"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(al_sym("tcr"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("slot")),
          int64_t{0},
          sexp(al_sym("or"), al_sym("m"), int64_t{1})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69656})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69664})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69672})),
          int64_t{0},
          al_sym("slot")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69680})),
          int64_t{0},
          int64_t{1}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69688})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("mv"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_wire_decode", al_sym("m")),
          sexp(al_sym("call"), "rt_w2p_pool_rec_clear"),
          sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("m")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tc1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69720})),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc1"))
            )
          ),
          sexp(al_sym("ret"), al_sym("mv"), al_sym("ok"))
        )
      )
    )
  );
}

/// Assemble the mailbox receive loop with its original lock and retry scopes.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_mailbox_recv() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_recv_mbox_impl",
      sexp(sexp(al_sym("dl_ns"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val"), al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("act0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{122888})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("is_green"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("act0"), int64_t{0}),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("act"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("act0"), int64_t{0}),
                al_sym("act0"),
                sexp(al_sym("call"), "rt_acr_current_actor")
              )
            ),
            sexp(
              al_sym("ts_i"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("is_green"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{192}
                  ),
                  int64_t{2}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_killed")),
                sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("is_green"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("hw"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{122960})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("word"), al_sym("i64"), sexp(al_sym("xor"), al_sym("hw"), int64_t{3}))),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{122960})),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{0}),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("word")), int64_t{1})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{2}),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("call"), "rt_acr_decode_local_down", al_sym("word")),
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("word"), int64_t{6}),
                        sexp(al_sym("true")),
                        sexp(al_sym("i64->val"), al_sym("word"))
                      ),
                      int64_t{1}
                    )
                  )
                )
              )
            ),
            al_unquote(xa_acr_rt_abi_mailbox_pop_batch()),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("is_green"), int64_t{0}),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("lw"), al_sym("i64")), sexp(al_sym("lok"), al_sym("i64"))),
                sexp(al_sym("call"), "rt_acr_mlane_pop", al_sym("act")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("lok"), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("lw"), int64_t{6}),
                      sexp(al_sym("true")),
                      sexp(al_sym("i64->val"), al_sym("lw"))
                    ),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64})),
                sexp(al_sym("m"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("mseq"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("skip_lk"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("is_green"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("dl_ns"), int64_t{0}),
                  sexp(
                    al_sym(">"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_attached")),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{200}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{72}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("shr"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{152}
                      ),
                      int64_t{48}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("set!"), al_sym("skip_lk"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("skip_lk"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("xchg"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mlk")),
                        int64_t{0},
                        int64_t{1}
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("inline_word"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{200}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("inline_word"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("word"),
                            al_sym("i64"),
                            sexp(al_sym("xor"), al_sym("inline_word"), int64_t{3})
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{200},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{168},
                          sexp(
                            al_sym("-"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("act")),
                              int64_t{168}
                            ),
                            int64_t{1}
                          )
                        ),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("mlk")),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{0}),
                          sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("word")), int64_t{1})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{2}),
                          sexp(
                            al_sym("ret"),
                            sexp(al_sym("call"), "rt_acr_decode_local_down", al_sym("word")),
                            int64_t{1}
                          )
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("word"), int64_t{6}),
                            sexp(al_sym("true")),
                            sexp(al_sym("i64->val"), al_sym("word"))
                          ),
                          int64_t{1}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("m"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{72}
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("detach"), al_sym("i64"), int64_t{1}),
                        sexp(
                          al_sym("immediate"),
                          al_sym("i64"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{16}),
                            sexp(al_sym("shl"), int64_t{1}, int64_t{59})
                          )
                        ),
                        sexp(al_sym("word"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("p_car"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("p_cdr"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{168},
                        sexp(
                          al_sym("-"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("act")),
                            int64_t{168}
                          ),
                          int64_t{1}
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("immediate"), int64_t{0}),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(
                              al_sym("ri"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{24})
                            ),
                            sexp(al_sym("next_i"), al_sym("i64"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("word"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("m")),
                              al_sym("ri"),
                              int64_t{8},
                              int64_t{40}
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("word"), int64_t{4}),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("set!"),
                                al_sym("p_car"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("m")),
                                  sexp(al_sym("+"), al_sym("ri"), int64_t{1}),
                                  int64_t{8},
                                  int64_t{40}
                                )
                              ),
                              sexp(
                                al_sym("set!"),
                                al_sym("p_cdr"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("m")),
                                  sexp(al_sym("+"), al_sym("ri"), int64_t{2}),
                                  int64_t{8},
                                  int64_t{40}
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("next_i"), sexp(al_sym("+"), al_sym("ri"), int64_t{3}))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("<"),
                              al_sym("next_i"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{32})
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("end"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{32})
                                ),
                                sexp(al_sym("j"), al_sym("i64"), al_sym("next_i")),
                                sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                              ),
                              sexp(
                                al_sym("while"),
                                sexp(al_sym("<"), al_sym("j"), al_sym("end")),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("j"),
                                  sexp(
                                    al_sym("+"),
                                    al_sym("j"),
                                    sexp(
                                      al_sym("if"),
                                      sexp(
                                        al_sym("=="),
                                        sexp(
                                          al_sym("loadx"),
                                          al_sym("i64"),
                                          sexp(al_sym("i64->ptr"), al_sym("m")),
                                          al_sym("j"),
                                          int64_t{8},
                                          int64_t{40}
                                        ),
                                        int64_t{4}
                                      ),
                                      int64_t{3},
                                      int64_t{1}
                                    )
                                  )
                                ),
                                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("act")),
                                int64_t{168},
                                sexp(
                                  al_sym("-"),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("act")),
                                    int64_t{168}
                                  ),
                                  al_sym("k")
                                )
                              ),
                              sexp(
                                al_sym("store-rel"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("act")),
                                int64_t{224},
                                al_sym("k")
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("m")),
                                int64_t{24},
                                al_sym("next_i")
                              ),
                              sexp(al_sym("set!"), al_sym("detach"), int64_t{2})
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("detach"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("nxt"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{0})
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("act")),
                            int64_t{72},
                            al_sym("nxt")
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("nxt"), int64_t{0}),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("act")),
                              int64_t{80},
                              int64_t{0}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("immediate"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store-rel"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("mlk")),
                            int64_t{0},
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("detach"), int64_t{2}),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("act")),
                              int64_t{232},
                              al_sym("m")
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("detach"), int64_t{1}),
                            sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("m"))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("word"), int64_t{4}),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("vc"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("p_car"), int64_t{6}),
                                    sexp(al_sym("true")),
                                    sexp(al_sym("i64->val"), al_sym("p_car"))
                                  )
                                ),
                                sexp(
                                  al_sym("vd"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("p_cdr"), int64_t{6}),
                                    sexp(al_sym("true")),
                                    sexp(al_sym("i64->val"), al_sym("p_cdr"))
                                  )
                                )
                              ),
                              sexp(
                                al_sym("ret"),
                                sexp(al_sym("call"), "rt_b_cons", al_sym("vc"), al_sym("vd")),
                                int64_t{1}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{2}),
                            sexp(
                              al_sym("ret"),
                              sexp(al_sym("call"), "rt_acr_decode_local_down", al_sym("word")),
                              int64_t{1}
                            )
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("word"), int64_t{6}),
                              sexp(al_sym("true")),
                              sexp(al_sym("i64->val"), al_sym("word"))
                            ),
                            int64_t{1}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("is_green"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("gh"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("act")),
                              int64_t{152}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("gh"), int64_t{48}), int64_t{0}),
                            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("gh"), int64_t{1}), int64_t{0})
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("c"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("xchg"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("act")),
                                  int64_t{152},
                                  int64_t{2}
                                )
                              )
                            ),
                            sexp(
                              al_sym("store-rel"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("mlk")),
                              int64_t{0},
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("shr"), al_sym("c"), int64_t{48})),
                                sexp(
                                  al_sym("f"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_acr_mlane_reverse",
                                    sexp(al_sym("and"), al_sym("c"), int64_t{281474976710652LL})
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("!="), al_sym("f"), int64_t{0}),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("word"),
                                      al_sym("i64"),
                                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("f")), int64_t{8})
                                    ),
                                    sexp(
                                      al_sym("nx"),
                                      al_sym("i64"),
                                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("f")), int64_t{0})
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("!="), al_sym("nx"), int64_t{0}),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("store-rel"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("act")),
                                        int64_t{224},
                                        sexp(al_sym("-"), al_sym("cnt"), int64_t{1})
                                      ),
                                      sexp(
                                        al_sym("store"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("act")),
                                        int64_t{232},
                                        sexp(al_sym("or"), al_sym("nx"), int64_t{1})
                                      )
                                    )
                                  ),
                                  sexp(al_sym("call-void"), "rt_acr_mlane_ret_one", al_sym("f")),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{0}),
                                    sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("word")), int64_t{1})
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{2}),
                                    sexp(
                                      al_sym("ret"),
                                      sexp(al_sym("call"), "rt_acr_decode_local_down", al_sym("word")),
                                      int64_t{1}
                                    )
                                  ),
                                  sexp(
                                    al_sym("ret"),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("=="), al_sym("word"), int64_t{6}),
                                      sexp(al_sym("true")),
                                      sexp(al_sym("i64->val"), al_sym("word"))
                                    ),
                                    int64_t{1}
                                  )
                                )
                              ),
                              sexp(al_sym("continue"))
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("mseq"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{152}
                        )
                      )
                    )
                  )
                )
              ),
              al_unquote(xa_acr_rt_abi_mailbox_empty()),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("mlk")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{16}),
                    sexp(al_sym("shl"), int64_t{1}, int64_t{57})
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("av"), al_sym("val"), sexp(al_sym("call"), "rt_acr_mv_adopt", al_sym("m")))),
                  sexp(al_sym("ret"), al_sym("av"), int64_t{1})
                )
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("mv"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
                sexp(al_sym("call"), "rt_acr_recv_decode_wire", al_sym("m")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                  sexp(al_sym("ret"), al_sym("mv"), int64_t{1})
                )
              )
            )
          ),
          sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
        )
      )
    )
  ));
}

/// Emit the current actor PID builtin.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_self() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_self",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_current_actor")),
          sexp(
            al_sym("nid"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("lid"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("act")), int64_t{0}),
              int64_t{4294967295LL}
            )
          ),
          sexp(
            al_sym("raw"),
            al_sym("i64"),
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("nid"), int64_t{32}), al_sym("lid"))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{0},
          int64_t{4168}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{8},
          al_sym("raw")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    )
  );
}

/// Emit a process-wide correlation reference allocator that saturates rather than recycling ids.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_make_ref() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_make_ref",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("word"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_next_ref")),
          sexp(
            al_sym("next"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("word")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), al_sym("next"), int64_t{1152921504606846975LL}),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
            sexp(
              al_sym("cas"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("word")),
              int64_t{0},
              al_sym("next"),
              sexp(al_sym("+"), al_sym("next"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              al_sym("ok"),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("next"), int64_t{3}))
              )
            ),
            sexp(al_sym("set!"), al_sym("next"), al_sym("old"))
          )
        ),
        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_ref_ovf")),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  );
}

/// Build descriptor initialization, publication, and failure cleanup.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_spawn_publish() {
  return sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("c_fn"), al_sym("val"), al_sym("fn_keep")),
      sexp(al_sym("cap_b"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("cap_bump"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("cap_e"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("slab"), int64_t{0}),
        sexp(al_sym("!="), al_sym("tc"), int64_t{0})
      ),
      sexp(
        al_sym("let-mv"),
        sexp(
          sexp(al_sym("cf"), al_sym("val")),
          sexp(al_sym("cb"), al_sym("i64")),
          sexp(al_sym("cbump"), al_sym("i64")),
          sexp(al_sym("ce"), al_sym("i64"))
        ),
        sexp(al_sym("call"), "rt_acr_copy_capture", al_sym("fn_keep"), al_sym("tc")),
        sexp(al_sym("set!"), al_sym("c_fn"), al_sym("cf")),
        sexp(al_sym("set!"), al_sym("cap_b"), al_sym("cb")),
        sexp(al_sym("set!"), al_sym("cap_bump"), al_sym("cbump")),
        sexp(al_sym("set!"), al_sym("cap_e"), al_sym("ce"))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("act"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("cap_b"), int64_t{0}),
            int64_t{0},
            sexp(al_sym("call"), "rt_acr_desc_alloc")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("act"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2p_sbin_release_all_tc", al_sym("tc"), int64_t{1}),
              sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc")),
              sexp(al_sym("call-void"), "rt_w1s_fut_weak_unmap_tab", al_sym("tc")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("slab"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_tc_put", al_sym("tc"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("cap_b"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_acr_cap_release",
              al_sym("cap_b"),
              sexp(al_sym("-"), al_sym("cap_e"), al_sym("cap_b"))
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_free_actor_region",
            al_sym("stk"),
            al_sym("tc"),
            al_sym("ns0"),
            al_sym("rb0"),
            al_sym("stk_bytes")
          ),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
            int64_t{0},
            int64_t{-1}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("amsg"), int64_t{15}),
            sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("amsg"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("cap_b"), int64_t{0}),
              sexp(al_sym("!="), al_sym("cap_b"), int64_t{-3})
            ),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_cap_err")),
            sexp(al_sym("call-void"), "rt_gc_oom")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("cap_b"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc")))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{40}, al_sym("cap_b")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{48}, al_sym("cap_e")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{56}, al_sym("cap_bump")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{64}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{72}, int64_t{0})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("amsg"), int64_t{15}),
        sexp(
          al_sym("set!"),
          al_sym("amsg"),
          sexp(al_sym("call"), "rt_acr_sarg_compact", al_sym("amsg"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act")))),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{0}, al_sym("lid")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{8}, al_sym("widx")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{16}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{32}, al_sym("tc")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{40}, al_sym("stk")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{48}, al_sym("stk_bytes")),
        sexp(al_sym("store-rel"), al_sym("i64"), al_sym("ap"), int64_t{88}, int64_t{1}),
        sexp(al_sym("store"), al_sym("val"), al_sym("ap"), int64_t{104}, al_sym("c_fn")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{112}, al_sym("amsg")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("amsg"), int64_t{0}),
            sexp(al_sym("u<="), al_sym("amsg"), int64_t{15})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{224}, al_sym("sw0")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{232}, al_sym("sw1"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("slab"), int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{24}, int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("srsp"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_init_tc",
                  al_sym("act"),
                  al_sym("w"),
                  al_sym("ns0"),
                  al_sym("rb0")
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{24},
              al_sym("srsp")
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
          sexp(al_sym("=="), al_sym("w"), al_sym("cur_w"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("old_cached"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                int64_t{104}
              )
            )
          ),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{208},
            int64_t{1}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
            int64_t{104},
            al_sym("act")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
            int64_t{112},
            al_sym("lid")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("old_cached"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("old_cached"))
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_acr_tbl_insert", al_sym("act")),
      sexp(
        al_sym("call-void"),
        "rt_acr_spawn_enqueue",
        al_sym("w"),
        al_sym("cur_w"),
        al_sym("act")
      ),
      sexp(al_sym("ret"), al_sym("pid_val"))
    )
  );
}

/// Emit worker-local live-actor credit reservation, cold reclaim, and sticky peer placement helpers for rt_acr_spawn.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_spawn_helpers() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_live_reclaim_all",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("warr"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors"))
          ),
          sexp(al_sym("tot"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("warr"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("nw")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("stc"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("k"), int64_t{192}))
                  ),
                  int64_t{48}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("stc"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tk"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xchg"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127592})),
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("tk"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      al_sym("lp"),
                      int64_t{0},
                      sexp(al_sym("-"), int64_t{0}, al_sym("tk"))
                    ),
                    sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), al_sym("tk")))
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("tot"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tc_c"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_cache")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("<="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("lp"), int64_t{0}),
                  sexp(al_sym("shr"), al_sym("tc_c"), int64_t{1})
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                    int64_t{0}
                  ),
                  al_sym("tc_c")
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                int64_t{0},
                al_sym("tc_c")
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("tot"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_live_take",
      sexp(sexp(al_sym("cur_w"), al_sym("i64")), sexp(al_sym("max_l"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{48}
                    ),
                    int64_t{127592}
                  )
                )
              ),
              sexp(
                al_sym("cr"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("cp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("cr"), int64_t{0}),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                sexp(
                  al_sym("cas"),
                  al_sym("i64"),
                  al_sym("cp"),
                  int64_t{0},
                  al_sym("cr"),
                  sexp(al_sym("-"), al_sym("cr"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  al_sym("ok"),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("v"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("lp"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("v"), al_sym("max_l")),
                        al_sym("v"),
                        sexp(al_sym("-"), al_sym("max_l"), int64_t{1})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cr"), al_sym("seen"))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cur0"),
                  al_sym("i64"),
                  sexp(al_sym("load-acq"), al_sym("i64"), al_sym("lp"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("cur0"), int64_t{256}),
                  sexp(al_sym(">="), al_sym("max_l"), int64_t{1024})
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("nw_l"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("guard"), al_sym("i64"), sexp(al_sym("*"), al_sym("nw_l"), int64_t{96})),
                    sexp(
                      al_sym("efl"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("nw_l"), int64_t{32}),
                        sexp(al_sym("shl"), al_sym("nw_l"), int64_t{1}),
                        int64_t{64}
                      )
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">"), al_sym("cur0"), int64_t{256}),
                      sexp(al_sym(">"), sexp(al_sym("-"), al_sym("max_l"), al_sym("cur0")), al_sym("guard")),
                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("cur0"), int64_t{32}), al_sym("max_l"))
                    ),
                    sexp(
                      al_sym("let-mv"),
                      sexp(sexp(al_sym("seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                      sexp(
                        al_sym("cas"),
                        al_sym("i64"),
                        al_sym("lp"),
                        int64_t{0},
                        al_sym("cur0"),
                        sexp(al_sym("+"), al_sym("cur0"), int64_t{32})
                      ),
                      sexp(
                        al_sym("if"),
                        al_sym("ok"),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("tc_c"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_cache")),
                                int64_t{0}
                              )
                            )
                          ),
                          sexp(al_sym("xadd"), al_sym("i64"), al_sym("cp"), int64_t{0}, int64_t{31}),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym(">"), al_sym("tc_c"), al_sym("efl")),
                              sexp(
                                al_sym(">"),
                                sexp(al_sym("+"), al_sym("cur0"), int64_t{32}),
                                sexp(al_sym("+"), al_sym("tc_c"), int64_t{128})
                              ),
                              sexp(
                                al_sym(">"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                                  int64_t{0}
                                ),
                                al_sym("efl")
                              )
                            ),
                            sexp(
                              al_sym("store-rel"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                              int64_t{0},
                              al_sym("efl")
                            )
                          ),
                          sexp(al_sym("ret"), al_sym("cur0"))
                        ),
                        sexp(al_sym("set!"), al_sym("cur0"), al_sym("seen"))
                      )
                    )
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
              al_sym("tc_c"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_cache")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("nw_s"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("efl"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nw_s"), int64_t{32}),
                sexp(al_sym("shl"), al_sym("nw_s"), int64_t{1}),
                int64_t{64}
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(al_sym("load-acq"), al_sym("i64"), al_sym("lp"), int64_t{0})
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("cur"), al_sym("max_l")),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                  sexp(
                    al_sym("cas"),
                    al_sym("i64"),
                    al_sym("lp"),
                    int64_t{0},
                    al_sym("cur"),
                    sexp(al_sym("+"), al_sym("cur"), int64_t{1})
                  ),
                  sexp(
                    al_sym("if"),
                    al_sym("ok"),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym(">"), al_sym("cur"), sexp(al_sym("+"), al_sym("tc_c"), int64_t{128})),
                          sexp(al_sym(">"), al_sym("tc_c"), al_sym("efl")),
                          sexp(
                            al_sym(">"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                              int64_t{0}
                            ),
                            al_sym("efl")
                          )
                        ),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                          int64_t{0},
                          al_sym("efl")
                        )
                      ),
                      sexp(al_sym("ret"), al_sym("cur"))
                    ),
                    sexp(al_sym("set!"), al_sym("cur"), al_sym("seen"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), sexp(al_sym("call"), "rt_acr_live_reclaim_all"), int64_t{0}),
                  sexp(
                    al_sym(">="),
                    sexp(al_sym("load-acq"), al_sym("i64"), al_sym("lp"), int64_t{0}),
                    al_sym("max_l")
                  )
                ),
                sexp(al_sym("ret"), int64_t{-1})
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{-1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_live_put",
      sexp(sexp(al_sym("stc"), al_sym("i64")), sexp(al_sym("flush_all"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127592}))
          ),
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("flush_all"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tk"),
                al_sym("i64"),
                sexp(al_sym("xchg"), al_sym("i64"), al_sym("cp"), int64_t{0}, int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("tk"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("prev_r"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      al_sym("lp"),
                      int64_t{0},
                      sexp(al_sym("-"), int64_t{0}, al_sym("tk"))
                    )
                  ),
                  sexp(
                    al_sym("tc_c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_cache")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("<="),
                      sexp(al_sym("-"), al_sym("prev_r"), al_sym("tk")),
                      sexp(al_sym("shr"), al_sym("tc_c"), int64_t{1})
                    ),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                        int64_t{0}
                      ),
                      al_sym("tc_c")
                    )
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                    int64_t{0},
                    al_sym("tc_c")
                  )
                )
              )
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("max_l"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_max_live")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("guard"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
                  int64_t{0}
                ),
                int64_t{96}
              )
            ),
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("lp"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("cp"), int64_t{0}),
                int64_t{0}
              ),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("cur"), int64_t{256}),
                sexp(al_sym("<="), sexp(al_sym("-"), al_sym("max_l"), al_sym("cur")), al_sym("guard"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("prev_r"),
                  al_sym("i64"),
                  sexp(al_sym("xadd"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{-1})
                ),
                sexp(
                  al_sym("tc_c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_cache")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("<="),
                    sexp(al_sym("-"), al_sym("prev_r"), int64_t{1}),
                    sexp(al_sym("shr"), al_sym("tc_c"), int64_t{1})
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                      int64_t{0}
                    ),
                    al_sym("tc_c")
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                  int64_t{0},
                  al_sym("tc_c")
                )
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cr"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("xadd"), al_sym("i64"), al_sym("cp"), int64_t{0}, int64_t{1}),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("max_l"), int64_t{1024}),
                sexp(
                  al_sym("<="),
                  sexp(
                    al_sym("-"),
                    al_sym("max_l"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("lp"), int64_t{0})
                  ),
                  al_sym("guard")
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tk"),
                    al_sym("i64"),
                    sexp(al_sym("xchg"), al_sym("i64"), al_sym("cp"), int64_t{0}, int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("tk"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("prev_r"),
                        al_sym("i64"),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          al_sym("lp"),
                          int64_t{0},
                          sexp(al_sym("-"), int64_t{0}, al_sym("tk"))
                        )
                      ),
                      sexp(
                        al_sym("tc_c"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_cache")),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("<="),
                          sexp(al_sym("-"), al_sym("prev_r"), al_sym("tk")),
                          sexp(al_sym("shr"), al_sym("tc_c"), int64_t{1})
                        ),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                            int64_t{0}
                          ),
                          al_sym("tc_c")
                        )
                      ),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                        int64_t{0},
                        al_sym("tc_c")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("cr"), int64_t{64}),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("_old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                  sexp(
                    al_sym("cas"),
                    al_sym("i64"),
                    al_sym("cp"),
                    int64_t{0},
                    al_sym("cr"),
                    sexp(al_sym("-"), al_sym("cr"), int64_t{32})
                  ),
                  sexp(
                    al_sym("if"),
                    al_sym("ok"),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("prev_r"),
                          al_sym("i64"),
                          sexp(al_sym("xadd"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{-32})
                        ),
                        sexp(
                          al_sym("tc_c"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_cache")),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("<="),
                            sexp(al_sym("-"), al_sym("prev_r"), int64_t{32}),
                            sexp(al_sym("shr"), al_sym("tc_c"), int64_t{1})
                          ),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                              int64_t{0}
                            ),
                            al_sym("tc_c")
                          )
                        ),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                          int64_t{0},
                          al_sym("tc_c")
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
  );
}

/// Emit sticky peer worker selection helper for deep green spawners (kept under 150 LOC per def-).
// local
[[nodiscard]] AlVal xa_acr_rt_abi_spawn_pick() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_spawn_pick_w",
      sexp(
        sexp(al_sym("cur_w"), al_sym("i64")),
        sexp(al_sym("nw"), al_sym("i64")),
        sexp(al_sym("warr"), al_sym("i64")),
        sexp(al_sym("my_idx"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("moff"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
              int64_t{152},
              int64_t{56}
            )
          ),
          sexp(al_sym("s"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("rp"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("rp"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{48}
                ),
                int64_t{127568}
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("st"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{0})
                ),
                sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("and"), al_sym("st"), int64_t{15})),
                sexp(
                  al_sym("sw"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("st"), int64_t{4}), int64_t{255})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("sw"), al_sym("nw")),
                  sexp(al_sym("!="), al_sym("sw"), al_sym("my_idx"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("rp")),
                    int64_t{0},
                    sexp(al_sym("-"), al_sym("st"), int64_t{1})
                  ),
                  sexp(al_sym("ret"), al_sym("sw"))
                )
              ),
              sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("shr"), al_sym("st"), int64_t{12}))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("s"),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_rr_seed")),
              int64_t{0},
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("p2"),
              al_sym("b1"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), al_sym("nw"), sexp(al_sym("-"), al_sym("nw"), int64_t{1})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("i1"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                al_sym("p2"),
                sexp(al_sym("and"), al_sym("s"), sexp(al_sym("-"), al_sym("nw"), int64_t{1})),
                sexp(al_sym("urem"), al_sym("s"), al_sym("nw"))
              )
            ),
            sexp(
              al_sym("h"),
              al_sym("i64"),
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("s"), int64_t{2654435761LL}), int64_t{16})
            ),
            sexp(
              al_sym("d"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(al_sym("urem"), al_sym("h"), sexp(al_sym("-"), al_sym("nw"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("i2"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                al_sym("p2"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), al_sym("i1"), al_sym("d")),
                  sexp(al_sym("-"), al_sym("nw"), int64_t{1})
                ),
                sexp(al_sym("urem"), sexp(al_sym("+"), al_sym("i1"), al_sym("d")), al_sym("nw"))
              )
            ),
            sexp(
              al_sym("l1"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("i1"), int64_t{192}))
                ),
                al_sym("moff")
              )
            ),
            sexp(
              al_sym("l2"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("i2"), int64_t{192}))
                ),
                al_sym("moff")
              )
            ),
            sexp(
              al_sym("pick0"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("l1"), al_sym("l2")),
                al_sym("i1"),
                al_sym("i2")
              )
            ),
            sexp(
              al_sym("pick"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("pick0"), al_sym("my_idx"))
                ),
                sexp(
                  al_sym("if"),
                  al_sym("p2"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("+"), al_sym("pick0"), int64_t{1}),
                    sexp(al_sym("-"), al_sym("nw"), int64_t{1})
                  ),
                  sexp(al_sym("urem"), sexp(al_sym("+"), al_sym("pick0"), int64_t{1}), al_sym("nw"))
                ),
                al_sym("pick0")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("rp"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("rp")),
              int64_t{0},
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("s"), int64_t{1}), int64_t{12}),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("pick"), int64_t{4}), int64_t{15})
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("pick"))
        )
      )
    )
  );
}

/// Assemble the actor spawn builtin with unchanged allocation and cleanup scopes.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_spawn() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_spawn",
      sexp(sexp(al_sym("fn"), al_sym("val")), sexp(al_sym("args"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
              int64_t{0}
            ),
            sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
          ),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_spawn_err")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fn")), int64_t{7}),
          int64_t{4}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_notfn"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("args")))),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{7}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_err_expects",
              sexp(al_sym("data"), "acr_d_spawn_list"),
              al_sym("cur")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_state")),
              int64_t{0}
            ),
            int64_t{2}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_ext_bytes_prescan_no_host",
            sexp(al_sym("val->i64"), al_sym("fn"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_ext_bytes_prescan_no_host",
            sexp(al_sym("val->i64"), al_sym("args"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_inited")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_acr_ensure_sched")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("fn_keep"), al_sym("val"), al_sym("fn")),
          sexp(al_sym("args_keep"), al_sym("val"), al_sym("args")),
          sexp(
            al_sym("live0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("lid"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("live0"), int64_t{256}),
              sexp(al_sym("call"), "rt_acr_alloc_lid"),
              sexp(al_sym("call"), "rt_w2p_alloc_local_id")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("lid"), int64_t{0}),
            sexp(al_sym("u>="), al_sym("lid"), int64_t{4294967295LL})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_id_ovf")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("nid"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("raw_pid"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), al_sym("nid"), int64_t{32}),
                sexp(al_sym("and"), al_sym("lid"), int64_t{4294967295LL})
              )
            ),
            sexp(al_sym("pid_p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("pid_p"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_gc_oom"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("pid_p")),
            int64_t{0},
            int64_t{4168}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("pid_p")),
            int64_t{8},
            al_sym("raw_pid")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("pid_val"),
                al_sym("val"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("pid_p"), int64_t{5}))
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(
                sexp(al_sym("stag"), al_sym("i64")),
                sexp(al_sym("sw0"), al_sym("i64")),
                sexp(al_sym("sw1"), al_sym("i64"))
              ),
              sexp(al_sym("call"), "rt_acr_sarg_try_inline", al_sym("args_keep")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("amsg"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("stag"), int64_t{0}),
                      al_sym("stag"),
                      sexp(al_sym("call"), "rt_acr_wire_encode", al_sym("args_keep"), int64_t{256})
                    )
                  ),
                  sexp(
                    al_sym("cur_w"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("max_l"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_max_live")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("prev_l"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<="), al_sym("live0"), int64_t{256}),
                    sexp(al_sym(">"), al_sym("max_l"), int64_t{384}),
                    sexp(
                      al_sym(">="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_cache")),
                        int64_t{0}
                      ),
                      int64_t{256}
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("prev_l"),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
                        int64_t{0},
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("prev_l"), al_sym("max_l")),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
                          int64_t{0},
                          int64_t{-1}
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("prev_l"),
                          sexp(al_sym("call"), "rt_acr_live_take", al_sym("cur_w"), al_sym("max_l"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("prev_l"),
                    sexp(al_sym("call"), "rt_acr_live_take", al_sym("cur_w"), al_sym("max_l"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("prev_l"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>"), al_sym("amsg"), int64_t{15}),
                      sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("amsg"))
                    ),
                    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_max_live")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("nw"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("warr"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("widx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          int64_t{72}
                        ),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("cdep_s"), al_sym("i64"), int64_t{0})),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("cl_ds0"), al_sym("i64"), int64_t{0})),
                        al_unquote(xa_acr_cl_owner_depth_form(al_sym("cur_w"), al_sym("cl_ds0"))),
                        sexp(
                          al_sym("set!"),
                          al_sym("cdep_s"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                              int64_t{152}
                            ),
                            al_sym("cl_ds0")
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">"), al_sym("nw"), int64_t{1}),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("cur_w"), int64_t{0}),
                          sexp(al_sym(">="), al_sym("cdep_s"), int64_t{64})
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("widx"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_spawn_pick_w",
                          al_sym("cur_w"),
                          al_sym("nw"),
                          al_sym("warr"),
                          al_sym("widx")
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("w"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("widx"), int64_t{192}))
                      ),
                      sexp(
                        al_sym("stk_bytes"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stack_bytes")),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("nur_bytes"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_bytes")),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("slab"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_enabled")),
                          int64_t{0}
                        )
                      ),
                      sexp(al_sym("stk"), al_sym("i64"), int64_t{0}),
                      sexp(al_sym("tc"), al_sym("i64"), int64_t{0}),
                      sexp(al_sym("ns0"), al_sym("i64"), int64_t{0}),
                      sexp(al_sym("rb0"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("slab"), int64_t{0}),
                        sexp(
                          al_sym(">"),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_pool_cap")),
                            int64_t{0}
                          ),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("pk"), al_sym("i64"), int64_t{0})),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("pk"), al_sym("nw")),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("pw"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("+"),
                                  al_sym("warr"),
                                  sexp(
                                    al_sym("*"),
                                    sexp(al_sym("urem"), sexp(al_sym("+"), al_sym("widx"), al_sym("pk")), al_sym("nw")),
                                    int64_t{192}
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym(">"),
                                sexp(
                                  al_sym("load-acq"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("pw")),
                                  int64_t{136}
                                ),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("let-mv"),
                                sexp(
                                  sexp(al_sym("ptc"), al_sym("i64")),
                                  sexp(al_sym("psb"), al_sym("i64")),
                                  sexp(al_sym("pns"), al_sym("i64")),
                                  sexp(al_sym("prb"), al_sym("i64"))
                                ),
                                sexp(al_sym("call"), "rt_acr_pool_pop", al_sym("pw"), al_sym("stk_bytes")),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("!="), al_sym("ptc"), int64_t{0}),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(al_sym("set!"), al_sym("tc"), al_sym("ptc")),
                                    sexp(al_sym("set!"), al_sym("stk"), al_sym("psb")),
                                    sexp(al_sym("set!"), al_sym("ns0"), al_sym("pns")),
                                    sexp(al_sym("set!"), al_sym("rb0"), al_sym("prb")),
                                    sexp(al_sym("break"))
                                  )
                                )
                              )
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("pk"), sexp(al_sym("+"), al_sym("pk"), int64_t{1}))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("slab"), int64_t{0}),
                          sexp(
                            al_sym("<="),
                            al_sym("prev_l"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                              int64_t{0}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("let-mv"),
                        sexp(
                          sexp(al_sym("astk"), al_sym("i64")),
                          sexp(al_sym("atc"), al_sym("i64")),
                          sexp(al_sym("ans"), al_sym("i64")),
                          sexp(al_sym("arb"), al_sym("i64"))
                        ),
                        sexp(al_sym("call"), "rt_acr_alloc_actor_region"),
                        sexp(al_sym("set!"), al_sym("stk"), al_sym("astk")),
                        sexp(al_sym("set!"), al_sym("tc"), al_sym("atc")),
                        sexp(al_sym("set!"), al_sym("ns0"), al_sym("ans")),
                        sexp(al_sym("set!"), al_sym("rb0"), al_sym("arb")),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("stk"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("xadd"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
                              int64_t{0},
                              int64_t{-1}
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("u>"), al_sym("amsg"), int64_t{15}),
                              sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("amsg"))
                            ),
                            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_spawn_err")),
                            sexp(al_sym("ret"), sexp(nullptr))
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("slab"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("ns0"), sexp(al_sym("+"), al_sym("tc"), int64_t{123008})),
                        sexp(
                          al_sym("set!"),
                          al_sym("rb0"),
                          sexp(al_sym("+"), al_sym("ns0"), al_sym("nur_bytes"))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("call"), "rt_acr_fn_needs_tc", al_sym("fn_keep")),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("tc"), sexp(al_sym("call"), "rt_acr_tc_fresh")),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("call-void"),
                                "rt_acr_free_actor_region",
                                al_sym("stk"),
                                int64_t{0},
                                al_sym("ns0"),
                                al_sym("rb0"),
                                al_sym("stk_bytes")
                              ),
                              sexp(
                                al_sym("xadd"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
                                int64_t{0},
                                int64_t{-1}
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("u>"), al_sym("amsg"), int64_t{15}),
                                sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("amsg"))
                              ),
                              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_spawn_err")),
                              sexp(al_sym("ret"), sexp(nullptr))
                            )
                          )
                        )
                      )
                    ),
                    al_unquote(xa_acr_rt_abi_spawn_publish())
                  )
                )
              )
            )
          )
        )
      )
    )
  ));
}

/// Emit local and remote actor message delivery.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_send() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_send",
      sexp(sexp(al_sym("pid"), al_sym("val")), sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pid")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{72}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_not_pid")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("raw_pid"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("dst_node"),
              al_sym("i64"),
              sexp(al_sym("shr"), al_sym("raw_pid"), int64_t{32})
            ),
            sexp(
              al_sym("dst_local"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("raw_pid"), int64_t{4294967295LL})
            ),
            sexp(al_sym("cur_tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(
              al_sym("cur_act"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122888})),
                int64_t{0}
              )
            ),
            sexp(al_sym("mw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("msg")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("cur_act"), int64_t{0}),
              sexp(al_sym("=="), al_sym("dst_node"), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mw"), int64_t{7}), int64_t{0}),
              sexp(al_sym("!="), al_sym("dst_local"), int64_t{1})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cw0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122896})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("ac0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122944})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("ac0_ok"),
                  al_sym("b1"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ac0"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122952})),
                        int64_t{0}
                      ),
                      al_sym("dst_local")
                    ),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ac0")),
                        int64_t{88}
                      ),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("wc0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("not"), al_sym("ac0_ok")),
                      sexp(al_sym("!="), al_sym("cw0"), int64_t{0})
                    ),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cw0")),
                      int64_t{104}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("hit"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    al_sym("ac0_ok"),
                    al_sym("ac0"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("wc0"), int64_t{0}),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cw0")),
                            int64_t{112}
                          ),
                          al_sym("dst_local")
                        ),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("wc0")),
                            int64_t{88}
                          ),
                          int64_t{0}
                        )
                      ),
                      al_sym("wc0"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_deliver_imm_fast",
                        al_sym("hit"),
                        al_sym("mw"),
                        al_sym("cw0")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("d0"), int64_t{-2}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_gc_oom"),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("d0"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_mbox_full")),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("msg"))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cur_act"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_w2p_enter_multicore")
              ),
              sexp(al_sym("call"), "rt_acr_current_actor")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("dst_node"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                al_sym("dst_node"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("acr-no-node"),
                  sexp(
                    al_sym("call-void"),
                    "rt_fatal_str",
                    sexp(al_sym("data"), "acr_d_node_msg_no_peer")
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("tailcall"),
                    "rt_acr_node_send_remote",
                    al_sym("raw_pid"),
                    al_sym("dst_node"),
                    al_sym("msg")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("pair_buf"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              ),
              sexp(al_sym("imm"), al_sym("i64"), int64_t{1}),
              sexp(al_sym("enc"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mw"), int64_t{7}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("enc"), al_sym("mw")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("true_w"), al_sym("i64"), sexp(al_sym("val->i64"), sexp(al_sym("true"))))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mw"), int64_t{7}), int64_t{3}),
                    sexp(al_sym("=="), al_sym("mw"), int64_t{7}),
                    sexp(al_sym("=="), al_sym("mw"), al_sym("true_w"))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("enc"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("mw"), al_sym("true_w")),
                      int64_t{6},
                      al_sym("mw")
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("imm"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mw"), int64_t{7}), int64_t{1}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("cw"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("mw"), int64_t{1})),
                              int64_t{8}
                            )
                          ),
                          sexp(
                            al_sym("dw"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("mw"), int64_t{1})),
                              int64_t{16}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cw"), int64_t{7}), int64_t{0}),
                              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cw"), int64_t{7}), int64_t{3}),
                              sexp(al_sym("=="), al_sym("cw"), int64_t{7}),
                              sexp(al_sym("=="), al_sym("cw"), al_sym("true_w"))
                            ),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{0}),
                              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{3}),
                              sexp(al_sym("=="), al_sym("dw"), int64_t{7}),
                              sexp(al_sym("=="), al_sym("dw"), al_sym("true_w"))
                            )
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("pair_buf")),
                              int64_t{0},
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("cw"), al_sym("true_w")),
                                int64_t{6},
                                al_sym("cw")
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("pair_buf")),
                              int64_t{8},
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("dw"), al_sym("true_w")),
                                int64_t{6},
                                al_sym("dw")
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("imm"), int64_t{2}),
                            sexp(al_sym("set!"), al_sym("enc"), al_sym("pair_buf"))
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("imm"), int64_t{0}),
                      sexp(
                        al_sym("set!"),
                        al_sym("enc"),
                        sexp(al_sym("call"), "rt_acr_wire_encode", al_sym("msg"), int64_t{256})
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("is_main"),
                  al_sym("b1"),
                  sexp(al_sym("=="), al_sym("dst_local"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("not"), al_sym("is_main")),
                  sexp(al_sym("!="), al_sym("cur_act"), int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ac0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122944})),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("ac0"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122952})),
                          int64_t{0}
                        ),
                        al_sym("dst_local")
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ac0")),
                          int64_t{88}
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("d0"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("imm"), int64_t{1}),
                            sexp(
                              al_sym("call"),
                              "rt_acr_deliver_imm_fast",
                              al_sym("ac0"),
                              al_sym("enc"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122896})),
                                int64_t{0}
                              )
                            ),
                            sexp(al_sym("call"), "rt_acr_deliver_msg", al_sym("ac0"), al_sym("enc"), al_sym("imm"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("<="), al_sym("d0"), int64_t{0}),
                          sexp(al_sym("=="), al_sym("imm"), int64_t{0})
                        ),
                        sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("enc"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("d0"), int64_t{-2}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("call-void"), "rt_gc_oom"),
                          sexp(al_sym("ret"), sexp(nullptr))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("d0"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_mbox_full")),
                          sexp(al_sym("ret"), sexp(nullptr))
                        )
                      ),
                      sexp(al_sym("ret"), al_sym("msg"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("cur_w"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("not"), al_sym("is_main")),
                        sexp(al_sym("!="), al_sym("cur_act"), int64_t{0})
                      ),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122896})),
                        int64_t{0}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("wc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        int64_t{104}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("wc_hit"),
                    al_sym("b1"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("wc"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          int64_t{112}
                        ),
                        al_sym("dst_local")
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("wc")),
                          int64_t{88}
                        ),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("stc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                        sexp(al_sym("not"), al_sym("wc_hit"))
                      ),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        int64_t{48}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("sc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("stc"), int64_t{0}),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127536})),
                        int64_t{0}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("sc_hit"),
                    al_sym("b1"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("sc"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127544})),
                          int64_t{0}
                        ),
                        al_sym("dst_local")
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("sc")),
                          int64_t{88}
                        ),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("cache_hit"),
                    al_sym("b1"),
                    sexp(al_sym("or"), al_sym("wc_hit"), al_sym("sc_hit"))
                  ),
                  sexp(
                    al_sym("act"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      al_sym("is_main"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_main_act")),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("if"),
                        al_sym("wc_hit"),
                        al_sym("wc"),
                        sexp(
                          al_sym("if"),
                          al_sym("sc_hit"),
                          al_sym("sc"),
                          sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("dst_local"))
                        )
                      )
                    )
                  ),
                  sexp(al_sym("dres"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      al_sym("is_main"),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("=="), al_sym("imm"), int64_t{1}),
                            sexp(al_sym("!="), al_sym("cur_act"), int64_t{0})
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("dres"),
                            sexp(al_sym("call"), "rt_acr_mlane_push", al_sym("act"), al_sym("enc"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("dres"), int64_t{0}),
                          sexp(
                            al_sym("set!"),
                            al_sym("dres"),
                            sexp(al_sym("call"), "rt_acr_deliver_msg", al_sym("act"), al_sym("enc"), al_sym("imm"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("dres"),
                        sexp(al_sym("call"), "rt_acr_deliver_msg", al_sym("act"), al_sym("enc"), al_sym("imm"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("not"), al_sym("is_main")),
                        sexp(al_sym("not"), al_sym("cache_hit"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122944})),
                              int64_t{0}
                            ),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym(">"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_attached")),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("lmp"),
                              al_sym("i64"),
                              sexp(
                                al_sym("+"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                                  int64_t{48}
                                ),
                                int64_t{127584}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("lmp")), int64_t{0}),
                              al_sym("dst_local")
                            ),
                            sexp(
                              al_sym("call-void"),
                              "rt_acr_wsc_set",
                              al_sym("cur_w"),
                              al_sym("act"),
                              al_sym("dst_local")
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("lmp")),
                                int64_t{0},
                                al_sym("dst_local")
                              ),
                              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("cur_act"), int64_t{0}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("old_ac"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122944})),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122944})),
                              int64_t{0},
                              al_sym("act")
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122952})),
                              int64_t{0},
                              al_sym("dst_local")
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("old_ac"), int64_t{0}),
                              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("old_ac"))
                            )
                          ),
                          sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act"))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<="), al_sym("dres"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("imm"), int64_t{0})
                  ),
                  sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("enc"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("dres"), int64_t{-2}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_gc_oom"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("dres"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_mbox_full")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(al_sym("ret"), al_sym("msg"))
              )
            )
          )
        )
      )
    )
  );
}

/// Emit packed-vector detachment and page-move accounting.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_move_detach() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_mv_detach",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("mw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("msg")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mw"), int64_t{7}), int64_t{5}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("mw"), int64_t{5})),
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
            ),
            sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{255})),
            sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("sub"), int64_t{136}),
                sexp(al_sym("!="), al_sym("sub"), int64_t{56})
              ),
              sexp(al_sym("u<"), al_sym("totb"), int64_t{65536}),
              sexp(al_sym("u>"), al_sym("totb"), int64_t{268435472}),
              sexp(
                al_sym("!="),
                al_sym("totb"),
                sexp(
                  al_sym("+"),
                  int64_t{16},
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8}),
                    int64_t{3}
                  )
                )
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
              sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("not"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                    sexp(al_sym("u>="), al_sym("obj"), al_sym("ns")),
                    sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("obj"), al_sym("totb")), al_sym("ne"))
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                    sexp(al_sym("u>="), al_sym("obj"), al_sym("os")),
                    sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("obj"), al_sym("totb")), al_sym("ob"))
                  )
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("obj"), int64_t{16399}), int64_t{-16384}),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("obj"), int64_t{4111}), int64_t{-4096})
                )
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("obj"), al_sym("totb")), int64_t{-16384}),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("obj"), al_sym("totb")), int64_t{-4096})
                )
              ),
              sexp(al_sym("len"), al_sym("i64"), sexp(al_sym("-"), al_sym("b"), al_sym("a"))),
              sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("-"), al_sym("a"), al_sym("obj"))),
              sexp(
                al_sym("tl"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("+"), al_sym("obj"), al_sym("totb")), al_sym("b"))
              ),
              sexp(
                al_sym("tok"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w2p_msg_alloc",
                  sexp(al_sym("+"), int64_t{40}, sexp(al_sym("+"), al_sym("h"), al_sym("tl")))
                )
              ),
              sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
              sexp(
                al_sym("pinned"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                    sexp(al_sym("u>="), al_sym("obj"), al_sym("os")),
                    sexp(
                      al_sym("u<="),
                      sexp(al_sym("+"), al_sym("obj"), al_sym("totb")),
                      sexp(al_sym("tc-load"), al_sym("old-bump"))
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("old-alt-start")), int64_t{1}),
                      int64_t{0}
                    )
                  ),
                  int64_t{0},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tok"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pg"), al_sym("i64"), int64_t{-1})),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("x86-64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("call"), "rt_acr_pagesz"), int64_t{4096}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("call"), "rt_acr_mv_pin_ok", al_sym("pinned")),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("pg"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_sys_mremap",
                          al_sym("a"),
                          al_sym("len"),
                          al_sym("len"),
                          int64_t{5},
                          int64_t{0}
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("portable"), sexp(al_sym("set!"), al_sym("pg"), int64_t{-1}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("pg"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("pg"), int64_t{-4096}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pg"), int64_t{4095}), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("pg"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      al_sym("len"),
                      int64_t{3},
                      int64_t{34},
                      int64_t{-1},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<="), al_sym("pg"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("pg"), int64_t{-4096})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("tok")),
                      sexp(al_sym("ret"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), al_sym("pg")),
                    sexp(al_sym("i64->ptr"), al_sym("a")),
                    al_sym("len")
                  ),
                  sexp(al_sym("call-void"), "rt_acr_madvise_inward", al_sym("a"), al_sym("b"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                    sexp(al_sym("u>="), al_sym("obj"), al_sym("os")),
                    sexp(
                      al_sym("u<="),
                      sexp(al_sym("+"), al_sym("obj"), al_sym("totb")),
                      sexp(al_sym("tc-load"), al_sym("old-bump"))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{184})
                    ),
                    int64_t{0},
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tok"), int64_t{64})),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                al_sym("h")
              ),
              sexp(
                al_sym("memcpy"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tok"), int64_t{64}), al_sym("h"))
                ),
                sexp(al_sym("i64->ptr"), al_sym("b")),
                al_sym("tl")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                int64_t{0},
                sexp(al_sym("or"), int64_t{4096}, al_sym("sub"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                int64_t{8},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                int64_t{16},
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("totb"), int64_t{16}), int64_t{8}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tok")),
                int64_t{16},
                sexp(al_sym("shl"), int64_t{1}, int64_t{57})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tok")),
                int64_t{24},
                al_sym("pg")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tok")),
                int64_t{32},
                al_sym("len")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tok")),
                int64_t{40},
                al_sym("h")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tok")),
                int64_t{48},
                al_sym("tl")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tok")),
                int64_t{56},
                al_sym("totb")
              ),
              sexp(al_sym("ret"), al_sym("tok"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_mv_drop",
      sexp(sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pg"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{24})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("pg"), int64_t{0}),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("pg"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{32})
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_w2p_msg_free", al_sym("m"))
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_mv_pin_ok",
      sexp(sexp(al_sym("pinned"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("pinned"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("<="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_mv_pin_budget")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">"),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_mv_pin_budget")),
              int64_t{0},
              int64_t{-1}
            ),
            int64_t{0}
          ),
          int64_t{1},
          int64_t{0}
        )
      )
    )
  );
}

/// Emit the old-generation allocation path for adopting packed vectors.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_move_old_space() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_mv_old_bump",
      sexp(sexp(al_sym("sz0"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("sz0"), int64_t{536870912}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("sz0"), int64_t{0}),
              int64_t{8},
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("sz0"), int64_t{7}), int64_t{-8})
            )
          ),
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("sz"), al_sym("mcap"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("os"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("alt_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
              sexp(al_sym("alt_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("alt_s"), int64_t{1}), int64_t{0}),
              sexp(al_sym("call-void"), "rt_w1s_ring_leave", int64_t{0}, int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("alt_s"),
                    sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
                  ),
                  sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
                  sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("isz"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_old_init_sz",
                    al_sym("sz"),
                    sexp(al_sym("tc-load"), al_sym("nursery-size"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_w1s_old_try_init", al_sym("isz")),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
            sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("ob"), al_sym("sz")), al_sym("oe")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                sexp(al_sym("os1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(
                  al_sym("used_n"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                      sexp(al_sym("u>="), al_sym("cur_hp"), al_sym("ns"))
                    ),
                    sexp(al_sym("-"), al_sym("cur_hp"), al_sym("ns")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("old_used"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("ob"), al_sym("os1")),
                    sexp(al_sym("-"), al_sym("ob"), al_sym("os1")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("need0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("old_used"), al_sym("used_n")), al_sym("sz")),
                    int64_t{4096}
                  )
                ),
                sexp(
                  al_sym("min_sz"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need0"), int64_t{4095}), int64_t{-4096})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("min_sz"), int64_t{4294967296LL}),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("old-alt-start")), int64_t{1}),
                    int64_t{0}
                  ),
                  sexp(al_sym("u>"), al_sym("min_sz"), int64_t{1073741824})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pm"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("mmap"),
                        int64_t{0},
                        al_sym("min_sz"),
                        int64_t{3},
                        int64_t{34},
                        int64_t{-1},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<="), al_sym("pm"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("pm"), int64_t{-4096})
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("pm"), al_sym("min_sz"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{320})),
                    int64_t{0}
                  ),
                  int64_t{2}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
                    sexp(
                      al_sym("sbhp"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("cur_hp"), al_sym("sbhp")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("used"), al_sym("i64"), sexp(al_sym("-"), al_sym("cur_hp"), al_sym("sbhp"))),
                        sexp(
                          al_sym("mlft"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), al_sym("used"), al_sym("mlft")),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                            int64_t{0},
                            int64_t{0}
                          ),
                          sexp(al_sym("ret"), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                        int64_t{0},
                        sexp(al_sym("-"), al_sym("mlft"), al_sym("used"))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                        int64_t{0},
                        al_sym("cur_hp")
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("orig_hl"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("orig_hl"), int64_t{0}),
                      sexp(al_sym("hl-set"), al_sym("orig_hl"))
                    )
                  )
                )
              ),
              sexp(al_sym("tc-store"), al_sym("is-major"), al_sym("sz")),
              sexp(al_sym("call-void"), "rt_gc_entry"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{320})),
                    int64_t{0}
                  ),
                  int64_t{2}
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("nhp"), al_sym("i64"), sexp(al_sym("hp-get"))),
                    sexp(al_sym("nhl"), al_sym("i64"), sexp(al_sym("hl-get"))),
                    sexp(
                      al_sym("mlft2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("avail2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>="), al_sym("nhl"), al_sym("nhp")),
                        sexp(al_sym("-"), al_sym("nhl"), al_sym("nhp")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                    int64_t{0},
                    al_sym("nhl")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                    int64_t{0},
                    al_sym("nhp")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
                    int64_t{0},
                    al_sym("nhp")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("mlft2"), al_sym("avail2")),
                    sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("nhp"), al_sym("mlft2")))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ob"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
              sexp(al_sym("set!"), al_sym("oe"), sexp(al_sym("tc-load"), al_sym("old-end"))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("old-start")), int64_t{0}),
                  sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("ob"), al_sym("sz")), al_sym("oe"))
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("tc-store"),
            al_sym("old-bump"),
            sexp(al_sym("+"), al_sym("ob"), al_sym("sz"))
          ),
          sexp(
            al_sym("tc-store"),
            al_sym("gc-bytes-alloc"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-bytes-alloc")), al_sym("sz"))
          ),
          sexp(al_sym("ret"), al_sym("ob"))
        )
      )
    )
  );
}

/// Emit packed-vector adoption and linear send.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_move_adopt() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_mv_adopt",
      sexp(sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("pg"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{24})
          ),
          sexp(
            al_sym("len"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{32})
          ),
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{40})
          ),
          sexp(
            al_sym("tl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{48})
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{56})
          ),
          sexp(
            al_sym("al"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("totb"), int64_t{4194304}),
              int64_t{2097152},
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                int64_t{16384},
                int64_t{4096}
              )
            )
          ),
          sexp(al_sym("sz"), al_sym("i64"), sexp(al_sym("+"), al_sym("totb"), al_sym("al")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
          int64_t{0},
          al_sym("pg")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
          int64_t{0},
          al_sym("len")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65504})),
          int64_t{0},
          al_sym("m")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65512})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{8})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_mv_old_bump", al_sym("sz"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65504})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65512})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("p"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_mv_drop", al_sym("m")),
              sexp(al_sym("call-void"), "rt_gc_oom"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("q2"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("p"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("pg"), al_sym("h")), al_sym("p")),
                    sexp(al_sym("-"), al_sym("al"), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("+"), al_sym("q2"), al_sym("h"))),
              sexp(al_sym("gap"), al_sym("i64"), sexp(al_sym("-"), al_sym("q2"), al_sym("p"))),
              sexp(
                al_sym("tail"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("+"), al_sym("p"), al_sym("sz")),
                  sexp(al_sym("+"), al_sym("q2"), al_sym("totb"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("gap"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gap"), int64_t{8}), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tail"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("q2"), al_sym("totb"))),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("tail"), int64_t{8}), int64_t{16})
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("psz"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_pagesz")),
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("psz"), int64_t{0}),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("or"), al_sym("dst"), al_sym("len")),
                          sexp(al_sym("-"), al_sym("psz"), int64_t{1})
                        ),
                        int64_t{0}
                      )
                    ),
                    int64_t{-22},
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("call"),
                          "rt_acr_mv_pin_ok",
                          sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("old-alt-start")), int64_t{1})
                        ),
                        int64_t{0}
                      ),
                      int64_t{-22},
                      sexp(
                        al_sym("call"),
                        "rt_acr_sys_mremap",
                        al_sym("pg"),
                        al_sym("len"),
                        al_sym("len"),
                        int64_t{3},
                        al_sym("dst")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rc"), al_sym("dst")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{184})),
                    int64_t{0},
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("m")),
                    int64_t{24},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("rc"), int64_t{-22}),
                      sexp(al_sym("!="), al_sym("rc"), int64_t{-1}),
                      sexp(al_sym("!="), al_sym("rc"), int64_t{-38}),
                      sexp(al_sym("!="), al_sym("rc"), int64_t{-13})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("rr"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sys"),
                            al_sym("mmap"),
                            al_sym("dst"),
                            al_sym("len"),
                            int64_t{3},
                            int64_t{1048610},
                            int64_t{-1},
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{184})),
                        int64_t{0},
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("rr"), al_sym("dst")),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym(">"), al_sym("rr"), int64_t{0}),
                              sexp(al_sym("u<="), al_sym("rr"), int64_t{-4096})
                            ),
                            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("rr"), al_sym("len"))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("old-alt-start")), int64_t{1}),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("call-void"),
                              "rt_w1s_ring_leave",
                              sexp(al_sym("tc-load"), al_sym("old-start")),
                              sexp(al_sym("tc-load"), al_sym("old-end"))
                            )
                          ),
                          sexp(al_sym("call-void"), "rt_acr_mv_drop", al_sym("m")),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("=="), al_sym("rc"), int64_t{-12}),
                              sexp(al_sym("=="), al_sym("rr"), int64_t{-12})
                            ),
                            sexp(al_sym("call-void"), "rt_gc_oom"),
                            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_mv_remap"))
                          ),
                          sexp(al_sym("ret"), sexp(nullptr))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), al_sym("dst")),
                    sexp(al_sym("i64->ptr"), al_sym("pg")),
                    al_sym("len")
                  )
                )
              )
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("q2")),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{64})),
              al_sym("h")
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), al_sym("len"))),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{64}), al_sym("h"))
              ),
              al_sym("tl")
            ),
            sexp(al_sym("call-void"), "rt_acr_mv_drop", al_sym("m")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("q2"), int64_t{5}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_send_move",
      sexp(sexp(al_sym("pid"), al_sym("val")), sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pid")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{72}
            )
          ),
          sexp(al_sym("tailcall"), "rt_acr_send", al_sym("pid"), al_sym("msg"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("raw_pid"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("dst_node"),
              al_sym("i64"),
              sexp(al_sym("shr"), al_sym("raw_pid"), int64_t{32})
            ),
            sexp(
              al_sym("my_node"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("dst_node"), al_sym("my_node")),
              sexp(al_sym("!="), al_sym("dst_node"), int64_t{0})
            ),
            sexp(al_sym("tailcall"), "rt_acr_send", al_sym("pid"), al_sym("msg"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_w2p_enter_multicore")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("tc-load"), al_sym("base"))),
                int64_t{122888}
              ),
              int64_t{0}
            ),
            sexp(al_sym("call"), "rt_acr_current_actor")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tok"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_mv_detach", al_sym("msg"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tok"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_acr_send", al_sym("pid"), al_sym("msg"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("dst_local"),
                  al_sym("i64"),
                  sexp(al_sym("and"), al_sym("raw_pid"), int64_t{4294967295LL})
                ),
                sexp(
                  al_sym("is_main"),
                  al_sym("b1"),
                  sexp(al_sym("=="), al_sym("dst_local"), int64_t{1})
                ),
                sexp(
                  al_sym("act"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    al_sym("is_main"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_main_act")),
                      int64_t{0}
                    ),
                    sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("dst_local"))
                  )
                ),
                sexp(al_sym("dres"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("dres"),
                    sexp(al_sym("call"), "rt_acr_deliver_msg", al_sym("act"), al_sym("tok"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("not"), al_sym("is_main")),
                    sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("dres"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_mv_drop", al_sym("tok"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("dres"), int64_t{-2}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_gc_oom"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("dres"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_mbox_full")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(al_sym("ret"), al_sym("msg"))
            )
          )
        )
      )
    )
  );
}

/// Emit packed-vector receive wrappers and the plain receive fast path.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_recv() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_recv_vec_kind",
      sexp(sexp(al_sym("ms"), al_sym("val")), sexp(al_sym("sub"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ms"))),
          sexp(al_sym("v"), al_sym("val"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("wm"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("v"), sexp(al_sym("call"), "rt_acr_recv")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("r"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_acr_recv_timeout", al_sym("ms"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("r")), int64_t{7}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_mv_timeout")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("v"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("r")), int64_t{1})
                ),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("vw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("vw"), int64_t{7}), int64_t{5}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("vw"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{255}
                ),
                al_sym("sub")
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_mv_kind")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_recv_i64_vec",
      sexp(sexp(al_sym("ms"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("tailcall"), "rt_acr_recv_vec_kind", al_sym("ms"), int64_t{136})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_recv_f64_vec",
      sexp(sexp(al_sym("ms"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("tailcall"), "rt_acr_recv_vec_kind", al_sym("ms"), int64_t{56})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_recv_slow",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("mv"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_acr_recv_mbox_impl", int64_t{-1}),
        sexp(al_sym("ret"), al_sym("mv"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_recv_pbatch",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122888})
              ),
              int64_t{0}
            )
          )
        ),
        al_unquote(xa_acr_links_recv_pbatch_form(nullptr)),
        sexp(al_sym("tailcall"), "rt_acr_recv_slow")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_recv",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("impl"),
          sexp(al_sym("acr-no-recv-stash"), sexp(al_sym("progn"))),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("chk_st"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("impl"),
                sexp(al_sym("acr-open-stash"), sexp(al_sym("set!"), al_sym("chk_st"), int64_t{1})),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("set!"),
                    al_sym("chk_st"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122968})),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("chk_st"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("st"), al_sym("val"), sexp(al_sym("tc-load"), al_sym("root-stash")))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{7}),
                      int64_t{1}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("hd"),
                          al_sym("val"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{1})
                            ),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("tl"),
                          al_sym("val"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{1})
                            ),
                            int64_t{16}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("hd")), int64_t{7}),
                          int64_t{1}
                        ),
                        sexp(al_sym("tailcall"), "rt_w2p_err_type_val")
                      ),
                      sexp(al_sym("tc-store"), al_sym("root-stash"), al_sym("tl")),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hd")), int64_t{1})
                          ),
                          int64_t{8}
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
          al_sym("let"),
          sexp(
            sexp(
              al_sym("act"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("act"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{192}
                ),
                int64_t{2}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("hw"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122960})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("word"), al_sym("i64"), sexp(al_sym("xor"), al_sym("hw"), int64_t{3}))),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122960})),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{0}),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("word")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{2}),
                      sexp(al_sym("ret"), sexp(al_sym("call"), "rt_acr_decode_local_down", al_sym("word")))
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("word"), int64_t{6}),
                        sexp(al_sym("true")),
                        sexp(al_sym("i64->val"), al_sym("word"))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{232}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("tailcall"), "rt_acr_recv_pbatch")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_attached")),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64}))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("xchg"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mlk")),
                        int64_t{0},
                        int64_t{1}
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{192}
                      ),
                      int64_t{2}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mlk")),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(al_sym("tailcall"), "rt_acr_recv_slow")
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("iw"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{200}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("iw"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("word"), al_sym("i64"), sexp(al_sym("xor"), al_sym("iw"), int64_t{3}))),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{200},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{168},
                          sexp(
                            al_sym("-"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("act")),
                              int64_t{168}
                            ),
                            int64_t{1}
                          )
                        ),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("mlk")),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{0}),
                          sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("word")))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word"), int64_t{7}), int64_t{2}),
                          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_acr_decode_local_down", al_sym("word")))
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("word"), int64_t{6}),
                            sexp(al_sym("true")),
                            sexp(al_sym("i64->val"), al_sym("word"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_glane_any")),
                          int64_t{0}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{152}
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mlk")),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(al_sym("tailcall"), "rt_acr_recv_slow")
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{72}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("w"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122896})),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("!="), al_sym("w"), int64_t{0}),
                          sexp(
                            al_sym("<"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{120}),
                            int64_t{64}
                          ),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("w")),
                              int64_t{80}
                            ),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("next"),
                              al_sym("i64"),
                              sexp(
                                al_sym("xchg"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("w")),
                                int64_t{80},
                                int64_t{0}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("next"), int64_t{0}),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("nsp"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("next")),
                                    int64_t{24}
                                  )
                                ),
                                sexp(
                                  al_sym("ntc"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("next")),
                                    int64_t{32}
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("!="), al_sym("nsp"), int64_t{0}),
                                  sexp(al_sym("!="), al_sym("ntc"), int64_t{0})
                                ),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("streak"),
                                      al_sym("i64"),
                                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{120})
                                    )
                                  ),
                                  sexp(
                                    al_sym("store-rel"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("act")),
                                    int64_t{16},
                                    int64_t{4}
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{122896})),
                                    int64_t{0},
                                    al_sym("w")
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("next")),
                                    int64_t{16},
                                    int64_t{1}
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{122912})),
                                    int64_t{0},
                                    int64_t{0}
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{122928})),
                                    int64_t{0},
                                    int64_t{0}
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(
                                      al_sym("=="),
                                      sexp(
                                        al_sym("load-acq"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("next")),
                                        int64_t{192}
                                      ),
                                      int64_t{2}
                                    ),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{122880})),
                                      int64_t{0},
                                      int64_t{0}
                                    )
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("w")),
                                    int64_t{88},
                                    al_sym("next")
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("w")),
                                    int64_t{96},
                                    al_sym("act")
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("w")),
                                    int64_t{120},
                                    sexp(al_sym("+"), al_sym("streak"), int64_t{1})
                                  ),
                                  sexp(
                                    al_sym("call-void"),
                                    "rt_acr_ctx_switch",
                                    sexp(al_sym("+"), al_sym("act"), int64_t{24}),
                                    al_sym("nsp"),
                                    al_sym("ntc")
                                  ),
                                  sexp(
                                    al_sym("let*"),
                                    sexp(
                                      sexp(al_sym("tc2"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                                      sexp(
                                        al_sym("w2"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("load"),
                                          al_sym("i64"),
                                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc2"), int64_t{122896})),
                                          int64_t{0}
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("!="), al_sym("w2"), int64_t{0}),
                                      sexp(
                                        al_sym("let"),
                                        sexp(
                                          sexp(
                                            al_sym("prev"),
                                            al_sym("i64"),
                                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w2")), int64_t{96})
                                          )
                                        ),
                                        sexp(
                                          al_sym("if"),
                                          sexp(al_sym("!="), al_sym("prev"), int64_t{0}),
                                          sexp(
                                            al_sym("progn"),
                                            sexp(
                                              al_sym("store"),
                                              al_sym("i64"),
                                              sexp(al_sym("i64->ptr"), al_sym("w2")),
                                              int64_t{96},
                                              int64_t{0}
                                            ),
                                            sexp(
                                              al_sym("store-rel"),
                                              al_sym("i64"),
                                              sexp(al_sym("i64->ptr"), al_sym("prev")),
                                              int64_t{64},
                                              int64_t{0}
                                            )
                                          )
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(
                                        al_sym("!="),
                                        sexp(
                                          al_sym("load-acq"),
                                          al_sym("i64"),
                                          sexp(al_sym("i64->ptr"), al_sym("act")),
                                          int64_t{192}
                                        ),
                                        int64_t{2}
                                      ),
                                      sexp(
                                        al_sym("let"),
                                        sexp(
                                          sexp(
                                            al_sym("hw2"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i64"),
                                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc2"), int64_t{122960})),
                                              int64_t{0}
                                            )
                                          )
                                        ),
                                        sexp(
                                          al_sym("if"),
                                          sexp(al_sym("!="), al_sym("hw2"), int64_t{0}),
                                          sexp(
                                            al_sym("let"),
                                            sexp(sexp(al_sym("word2"), al_sym("i64"), sexp(al_sym("xor"), al_sym("hw2"), int64_t{3}))),
                                            sexp(
                                              al_sym("store-rel"),
                                              al_sym("i64"),
                                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc2"), int64_t{122960})),
                                              int64_t{0},
                                              int64_t{0}
                                            ),
                                            sexp(
                                              al_sym("if"),
                                              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word2"), int64_t{7}), int64_t{0}),
                                              sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("word2")))
                                            ),
                                            sexp(
                                              al_sym("if"),
                                              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("word2"), int64_t{7}), int64_t{2}),
                                              sexp(al_sym("ret"), sexp(al_sym("call"), "rt_acr_decode_local_down", al_sym("word2")))
                                            ),
                                            sexp(
                                              al_sym("ret"),
                                              sexp(
                                                al_sym("if"),
                                                sexp(al_sym("=="), al_sym("word2"), int64_t{6}),
                                                sexp(al_sym("true")),
                                                sexp(al_sym("i64->val"), al_sym("word2"))
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  ),
                                  sexp(al_sym("tailcall"), "rt_acr_recv_slow")
                                ),
                                sexp(
                                  al_sym("store-rel"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("w")),
                                  int64_t{80},
                                  al_sym("next")
                                )
                              )
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("mlk")),
                    int64_t{0},
                    int64_t{0}
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_acr_recv_slow")
      )
    )
  ));
}

/// Emit timed receive and raw mailbox receive entrypoints.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_recv_timeout() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_recv_timeout",
      sexp(sexp(al_sym("ms"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ms")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("acr-no-recv-stash"), sexp(al_sym("progn"))),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("chk_st"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("impl"),
                sexp(al_sym("acr-open-stash"), sexp(al_sym("set!"), al_sym("chk_st"), int64_t{1})),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("set!"),
                    al_sym("chk_st"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122968})
                      ),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("chk_st"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("st"), al_sym("val"), sexp(al_sym("tc-load"), al_sym("root-stash")))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{7}),
                      int64_t{1}
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("env"),
                          al_sym("val"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{1})
                            ),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("tl"),
                          al_sym("val"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{1})
                            ),
                            int64_t{16}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("env")), int64_t{7}),
                          int64_t{1}
                        ),
                        sexp(al_sym("tailcall"), "rt_w2p_err_type_val")
                      ),
                      sexp(al_sym("tc-store"), al_sym("root-stash"), al_sym("tl")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("hd"),
                            al_sym("val"),
                            sexp(
                              al_sym("load"),
                              al_sym("val"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("env")), int64_t{1})
                              ),
                              int64_t{8}
                            )
                          ),
                          sexp(
                            al_sym("ok_s"),
                            al_sym("val"),
                            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_ok"))
                          )
                        ),
                        sexp(al_sym("ret"), sexp(al_sym("call"), "rt_b_cons", al_sym("ok_s"), al_sym("hd")))
                      )
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wm"), int64_t{3})),
            sexp(
              al_sym("mc"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("m"), int64_t{4611686018427LL}),
                int64_t{4611686018427LL},
                al_sym("m")
              )
            ),
            sexp(al_sym("dl"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("m"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122888})
                  ),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("set!"),
                al_sym("dl"),
                sexp(al_sym("-"), int64_t{-2}, sexp(al_sym("*"), al_sym("mc"), int64_t{1000000}))
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("mv0"), al_sym("val")), sexp(al_sym("ok0"), al_sym("i64"))),
                sexp(al_sym("call"), "rt_acr_recv_mbox_impl", int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("ok0"), int64_t{0}),
                  sexp(al_sym("tailcall"), "rt_acr_ok_cons", al_sym("mv0"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("now"), int64_t{0}),
                    sexp(
                      al_sym("set!"),
                      al_sym("dl"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_dl_after",
                        al_sym("now"),
                        sexp(al_sym("*"), al_sym("mc"), int64_t{1000000})
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("mv"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_acr_recv_mbox_impl", al_sym("dl")),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(al_sym("tailcall"), "rt_acr_ok_cons", al_sym("mv"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_ok_cons",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("msg_keep"), al_sym("val"), al_sym("msg")),
          sexp(
            al_sym("ok_w"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sym_ok")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ok_w"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("ok_w"),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_ok"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ok_w"), int64_t{7}), int64_t{3}),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sym_ok")),
                int64_t{0},
                al_sym("ok_w")
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("call"),
            "rt_b_cons",
            sexp(al_sym("i64->val"), al_sym("ok_w")),
            al_sym("msg_keep")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_recv_deadline",
      sexp(sexp(al_sym("ms"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ms")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wm"), int64_t{7}),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wm"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("m"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mc"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("m"), int64_t{1000000000}),
                  int64_t{1000000000},
                  al_sym("m")
                )
              ),
              sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("now"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("dl"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("now"), sexp(al_sym("*"), al_sym("mc"), int64_t{1000000}))
                ),
                sexp(al_sym("mx"), al_sym("i64"), int64_t{1152921504606846975LL})
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>"), al_sym("dl"), al_sym("mx")),
                      al_sym("mx"),
                      al_sym("dl")
                    ),
                    int64_t{3}
                  )
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_recv_mbox_raw",
      sexp(sexp(al_sym("dl"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dl")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wd"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("mv"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
          sexp(
            al_sym("call"),
            "rt_acr_recv_mbox_impl",
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("wd"), int64_t{0}),
              int64_t{-1},
              sexp(al_sym("sar"), al_sym("wd"), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(al_sym("tailcall"), "rt_acr_ok_cons", al_sym("mv"))
        )
      )
    )
  );
}

/// Emit local and remote actor monitoring.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_monitor() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_monitor",
      sexp(sexp(al_sym("pid"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pid")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{72}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_not_pid")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_w2p_enter_multicore")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(
              al_sym("self_act0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{122888})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("self_act"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("self_act0"), int64_t{0}),
                al_sym("self_act0"),
                sexp(al_sym("call"), "rt_acr_current_actor")
              )
            ),
            sexp(
              al_sym("raw_pid"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pid")), int64_t{5})
                ),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("dst_node"),
              al_sym("i64"),
              sexp(al_sym("shr"), al_sym("raw_pid"), int64_t{32})
            ),
            sexp(
              al_sym("dst_local"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("raw_pid"), int64_t{4294967295LL})
            ),
            sexp(
              al_sym("my_node"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("dst_node"), al_sym("my_node")),
              sexp(al_sym("=="), al_sym("dst_node"), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("cur_w"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{122896})),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("cached"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        int64_t{104}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("cache_hit"),
                    al_sym("b1"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("cached"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          int64_t{112}
                        ),
                        al_sym("dst_local")
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cached")),
                          int64_t{88}
                        ),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("target"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      al_sym("cache_hit"),
                      al_sym("cached"),
                      sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("dst_local"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("target"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("target"), int64_t{64})),
                      sexp(
                        al_sym("wid"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("self_act")),
                          int64_t{0}
                        )
                      ),
                      sexp(al_sym("spill"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("target")),
                          int64_t{88}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("target")),
                            int64_t{240}
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("target")),
                            int64_t{240},
                            al_sym("wid")
                          ),
                          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("not"), al_sym("cache_hit")),
                            sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target"))
                          ),
                          sexp(al_sym("ret"), sexp(al_sym("true")))
                        ),
                        sexp(al_sym("set!"), al_sym("spill"), int64_t{1})
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("spill"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("mn"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_mon_alloc"))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("mn"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("not"), al_sym("cache_hit")),
                              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target"))
                            ),
                            sexp(al_sym("call-void"), "rt_gc_oom"),
                            sexp(al_sym("ret"), sexp(nullptr))
                          )
                        ),
                        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("target")),
                              int64_t{88}
                            ),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("mn")),
                              int64_t{0},
                              al_sym("wid")
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("mn")),
                              int64_t{8},
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("target")),
                                int64_t{96}
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("target")),
                              int64_t{96},
                              al_sym("mn")
                            ),
                            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("not"), al_sym("cache_hit")),
                              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target"))
                            ),
                            sexp(al_sym("ret"), sexp(al_sym("true")))
                          )
                        ),
                        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
                        sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("mn"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("not"), al_sym("cache_hit")),
                      sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("pid_keep"), al_sym("val"), al_sym("pid")),
                  sexp(
                    al_sym("np"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_noproc"))
                  ),
                  sexp(
                    al_sym("dn"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_down"))
                  ),
                  sexp(
                    al_sym("tail1"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("np"), sexp(nullptr))
                  ),
                  sexp(
                    al_sym("tail2"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("pid_keep"), al_sym("tail1"))
                  ),
                  sexp(
                    al_sym("msg_val"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("dn"), al_sym("tail2"))
                  ),
                  sexp(
                    al_sym("enc"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_acr_wire_encode", al_sym("msg_val"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<="),
                    sexp(
                      al_sym("call"),
                      "rt_acr_deliver_msg",
                      al_sym("self_act"),
                      al_sym("enc"),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("enc"))
                ),
                sexp(al_sym("ret"), sexp(al_sym("true")))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ref"),
                al_sym("i64"),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_rmon_next_ref")),
                  int64_t{0},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("acr-no-node"),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_deliver_rmon_down",
                  al_sym("self_act"),
                  al_sym("ref"),
                  al_sym("raw_pid"),
                  int64_t{3}
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("my_lid"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("self_act")),
                          int64_t{0}
                        ),
                        int64_t{4294967295LL}
                      )
                    ),
                    sexp(
                      al_sym("peer"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w2p_peer_lookup", al_sym("dst_node"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("peer"), int64_t{0}),
                      sexp(
                        al_sym("<"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("peer")),
                          int64_t{8}
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_deliver_rmon_down",
                        al_sym("self_act"),
                        al_sym("ref"),
                        al_sym("raw_pid"),
                        int64_t{3}
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("ref"), int64_t{3}))
                      )
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_acr_reactor_ensure"),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("rc"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_node_send_mon_req",
                          al_sym("raw_pid"),
                          al_sym("dst_node"),
                          al_sym("peer"),
                          al_sym("my_node"),
                          al_sym("my_lid"),
                          al_sym("ref")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_gc_oom"),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_deliver_rmon_down",
                        al_sym("self_act"),
                        al_sym("ref"),
                        al_sym("raw_pid"),
                        int64_t{3}
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("ref"), int64_t{3}))
            )
          )
        )
      )
    )
  );
}

/// Return Alien-S v2 routines implementing the 7 ACR actor ABI entries and mailbox recv engine.
// local
[[nodiscard]] AlVal xa_acr_rt_abi_routines() {
  return al_quasiquote(sexp(
    al_unquote_splice(xa_acr_rt_abi_park_gc_move()),
    al_unquote_splice(xa_acr_rt_abi_park_evac()),
    al_unquote_splice(xa_acr_rt_abi_park_restore()),
    al_unquote_splice(xa_acr_rt_abi_park_timers()),
    al_unquote_splice(xa_acr_rt_abi_recv_decode_wire()),
    al_unquote_splice(xa_acr_rt_abi_mailbox_recv()),
    al_unquote_splice(xa_acr_rt_abi_self()),
    al_unquote_splice(xa_acr_rt_abi_make_ref()),
    al_unquote_splice(xa_acr_rt_abi_spawn_helpers()),
    al_unquote_splice(xa_acr_rt_abi_spawn_pick()),
    al_unquote_splice(xa_acr_rt_abi_spawn()),
    al_unquote_splice(xa_acr_rt_abi_send()),
    al_unquote_splice(xa_acr_rt_abi_move_detach()),
    al_unquote_splice(xa_acr_rt_abi_move_old_space()),
    al_unquote_splice(xa_acr_rt_abi_move_adopt()),
    al_unquote_splice(xa_acr_rt_abi_recv()),
    al_unquote_splice(xa_acr_rt_abi_recv_timeout()),
    al_unquote_splice(xa_acr_rt_abi_monitor())
  ));
}

/// Wrap the exit-signal cancellation site, which can only have work once the reactor is reachable.
/// Each pending cell is a singleton visit task or nil to join two rebuilt children.
// local
[[nodiscard]] AlVal xa_acr_rt_gate_cancel(auto pending, auto done, auto hits) {
  if (al_is_null(pending)) {
    if (hits == int64_t{1}) {
      return al_head(done);
    } else {
      throw std::runtime_error(al_str("ACR force-exit reactor hook changed"));
    }
  } else {
    const auto task = al_head(pending);
    const auto rest = al_tail(pending);
    const auto x = al_head(task);
    if (al_is_null(task)) {
      return xa_acr_rt_gate_cancel(
        rest,
        al_cons(al_cons(al_head(al_tail(done)), al_head(done)), al_tail(al_tail(done))),
        hits
      );
    } else if (al_equal(x, sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("marked"), int64_t{0}),
      sexp(al_sym("call-void"), "rt_acr_reactor_cancel_actor", al_sym("target"))
    ))) {
      return xa_acr_rt_gate_cancel(
        rest,
        al_cons(al_list(
          al_sym("impl"),
          sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
          al_list(al_sym("portable"), x)
        ), done),
        al_fx_add(hits, int64_t{1})
      );
    } else if (al_is_pair(x)) {
      return xa_acr_rt_gate_cancel(
        al_cons(al_list(al_head(x)), al_cons(al_list(al_tail(x)), al_cons(nullptr, rest))),
        done,
        hits
      );
    } else {
      return xa_acr_rt_gate_cancel(rest, al_cons(x, done), hits);
    }
  }
}

/// Preserve the demonitor header and capability check; without a transport no remote registration can exist.
// local
[[nodiscard]] AlVal xa_acr_rt_gate_demonitor(auto xs, auto n, auto head) {
  if (n == int64_t{0}) {
    return xa_rev_prepend(
      head,
      al_list(
        al_list(
          al_sym("impl"),
          sexp(al_sym("acr-no-node"), sexp(al_sym("ret"), sexp(al_sym("true")))),
          al_cons(al_sym("portable"), xs)
        )
      )
    );
  } else {
    return xa_acr_rt_gate_demonitor(
      al_tail(xs),
      al_fx_sub(n, int64_t{1}),
      al_cons(al_head(xs), head)
    );
  }
}

/// Attach compile-time gates to the two passive observers supplied by the supervision runtime.
// local
[[nodiscard]] AlVal xa_acr_rt_gate_links(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    const auto nm = xa_air_rt_routine_name(f);
    return xa_acr_rt_gate_links(
      al_tail(fs),
      al_cons([&]() -> AlVal {
        if (al_equal(nm, "rt_acr_otp_force_exit")) {
          return xa_acr_rt_gate_cancel(al_list(al_list(f)), nullptr, int64_t{0});
        } else if (al_equal(nm, "rt_acr_demonitor")) {
          if (al_equal(al_nth(int64_t{5}, f), sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}))) {
            return xa_acr_rt_gate_demonitor(f, int64_t{6}, nullptr);
          } else {
            throw std::runtime_error(al_str("ACR demonitor capability guard changed"));
          }
        } else {
          return f;
        }
      }(), acc)
    );
  }
}

/// Return the complete list of trusted Alien-S v2 (data ...) and (routine ...) forms for the ACR runtime.
[[nodiscard]] AlVal xa_acr_rt_forms() {
  return xa_acr_rt_concat(
    al_list(
      xa_acr_rt_data_forms(),
      xa_acr_links_data_forms(),
      xa_acr_rt_core_routines(),
      xa_acr_rt_sched_routines(),
      xa_acr_rt_abi_routines(),
      xa_acr_rt_nursery_routines(),
      xa_acr_rt_gate_links(xa_acr_links_routines(), nullptr),
      al_list(xa_air_rt_w1s_rt_gc_run_form_for(true))
    )
  );
}

/// Return signature allowlist entries for fresh-TC, capture-pool, old-gen slab pool, and Linux vDSO helpers.
// local
[[nodiscard]] AlVal xa_acr_rt_expected_sigs_w9b() {
  return al_list(
    al_list("rt_acr_tc_bump", al_list("i64"), al_list("i64")),
    al_list("rt_acr_tc_get_ex", nullptr, al_list("i64", "i64")),
    al_list("rt_acr_tc_alloc_ex", nullptr, al_list("i64", "i64")),
    al_list("rt_acr_cap_pgz", nullptr, al_list("i64")),
    al_list("rt_acr_cap_alloc", nullptr, al_list("i64")),
    al_list("rt_acr_cap_release", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_cap_reclaim_idle", al_list("i64", "i64", "i64"), nullptr),
    al_list(
      "rt_acr_cap_copy_one_small",
      al_list("i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_copy_capture",
      al_list("val", "i64"),
      al_list("val", "i64", "i64", "i64")
    ),
    al_list("rt_acr_old_bucket", al_list("i64"), al_list("i64")),
    al_list("rt_acr_old_soft_end", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_old_pool_reserve", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_old_pool_cap", nullptr, al_list("i64")),
    al_list("rt_acr_old_alloc", al_list("i64"), al_list("i64")),
    al_list("rt_acr_old_dn_zero", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_old_zero", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_old_free", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_old_keep_floor", nullptr, al_list("i64")),
    al_list("rt_acr_old_pool_trim_idle", al_list("i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_old_bkt_idle", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_old_warm_cap", nullptr, al_list("i64")),
    al_list("rt_acr_old_trim_due", nullptr, al_list("i64")),
    al_list("rt_acr_old_pool_drain", nullptr, nullptr),
    al_list("rt_acr_gc_run", nullptr, nullptr),
    al_list("rt_acr_nursery_grow", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_nursery_auto_want", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_nursery_auto", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_nursery_unspill", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_auxv_ehdr", nullptr, al_list("i64")),
    al_list("rt_acr_vdso_cstr_eq", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_vdso_gnu_nsyms", al_list("i64"), al_list("i64")),
    al_list("rt_acr_vdso_lookup", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_vdso_init", nullptr, nullptr),
    al_list("rt_acr_now_ns", nullptr, al_list("i64")),
    al_list("rt_acr_sys_time_ns", nullptr, al_list("val")),
    al_list("rt_acr_wall_sec", nullptr, al_list("i64")),
    al_list("rt_acr_sys_wall_seconds", nullptr, al_list("val"))
  );
}

/// Return signature allowlist entries for the zero-GC stack-detached wake restore and its ALIEN_ACR_WAKE_STATS counters.
// local
[[nodiscard]] AlVal xa_acr_rt_expected_sigs_wake() {
  return al_list(
    al_list("rt_acr_rebase_range", al_list("i64", "i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_count_range", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_rebase_pairs", al_list("i64", "i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_park_heap_direct", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_wake_stats_probe", nullptr, al_list("i64")),
    al_list("rt_acr_wake_stat", al_list("i64"), nullptr),
    al_list("rt_acr_wake_stat_fb", nullptr, nullptr),
    al_list("rt_acr_wake_stat_ok", al_list("i64", "i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_wake_stat_k", al_list("i64"), nullptr),
    al_list("rt_acr_stpl_alloc", al_list("i64"), al_list("i64")),
    al_list("rt_acr_stpl_fill", al_list("i64", "i64", "i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_stpl_new", al_list("i64", "i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_dimg_pack", al_list("i64", "i64", "i64", "i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_dimg_unpack",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_dimg_try",
      al_list("i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_dimg_store",
      al_list("i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_dimg_scan",
      al_list("i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_dimg_free_slot", al_list("i64"), al_list("i64")),
    al_list("rt_acr_dimg_restore", al_list("i64", "i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_dimg_word", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_dimg_hint", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_park_snap_bytes", al_list("i64"), al_list("i64")),
    al_list("rt_acr_dimg_learn", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_mlane_node", nullptr, al_list("i64")),
    al_list("rt_acr_mlane_free_chain", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_mlane_push", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_mbox_append_imm_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_mlane_append_chain", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_mlane_reverse", al_list("i64"), al_list("i64")),
    al_list("rt_acr_mlane_spill_locked", al_list("i64"), al_list("i64")),
    al_list("rt_acr_mlane_take_locked", al_list("i64"), al_list("i64")),
    al_list("rt_acr_mlane_pop", al_list("i64"), al_list("i64", "i64")),
    al_list("rt_acr_live_reclaim_all", nullptr, al_list("i64")),
    al_list("rt_acr_live_take", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_live_put", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_spawn_pick_w", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_recv_decode_wire", al_list("i64"), al_list("val", "i64"))
  );
}

/// Return the exact signature allowlist matching every (routine ...) in xa-acr-rt-forms.
[[nodiscard]] AlVal xa_acr_rt_expected_sigs() {
  return xa_append_fast(
    xa_append_fast(
      xa_append_fast(xa_acr_rt_expected_sigs_w9b(), xa_acr_rt_expected_sigs_wake()),
      al_list(
        al_list(
          "rt_acr_parse_env_u64",
          al_list("i64", "i64", "i64", "i64", "i64"),
          al_list("i64")
        ),
        al_list("rt_acr_parse_sim_seed", nullptr, al_list("i64")),
        al_list("rt_acr_sim_rand", nullptr, al_list("i64")),
        al_list("rt_acr_scrub_qwords", al_list("i64", "i64"), nullptr),
        al_list("rt_acr_scrub_tc", al_list("i64"), nullptr),
        al_list("rt_acr_tc_ffi_release", al_list("i64"), nullptr),
        al_list("rt_acr_slab_cold_push_locked", al_list("i64"), nullptr),
        al_list("rt_acr_slab_cold_pop_locked", nullptr, al_list("i64")),
        al_list("rt_acr_alloc_actor_region", nullptr, al_list("i64", "i64", "i64", "i64")),
        al_list("rt_acr_free_actor_region", al_list("i64", "i64", "i64", "i64", "i64"), nullptr),
        al_list("rt_acr_slab_warm_add_locked", al_list("i64"), nullptr),
        al_list("rt_acr_slab_detach_excess", al_list("i64", "i64", "i64"), al_list("i64")),
        al_list(
          "rt_acr_slab_reclaim_yield",
          al_list("i64", "i64", "i64", "i64"),
          al_list("i64")
        ),
        al_list("rt_acr_slab_reclaim_idle", al_list("i64", "i64", "i64"), nullptr),
        al_list("rt_acr_tc_get", nullptr, al_list("i64")),
        al_list("rt_acr_tc_alloc", nullptr, al_list("i64")),
        al_list("rt_acr_madvise_pages", al_list("i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_pagesz", nullptr, al_list("i64")),
        al_list("rt_acr_madvise_inward", al_list("i64", "i64"), al_list("i64")),
        al_list("rt_acr_tc_drop_cold_pages", al_list("i64"), nullptr),
        al_list("rt_acr_tc_put", al_list("i64"), nullptr),
        al_list("rt_acr_tc_fresh", nullptr, al_list("i64")),
        al_list("rt_acr_fn_needs_tc", al_list("val"), al_list("i64")),
        al_list("rt_acr_tc_clean", al_list("i64"), al_list("i64")),
        al_list("rt_acr_tc_snapshot", al_list("i64", "i64", "i64"), nullptr),
        al_list("rt_acr_cblk_alloc", al_list("i64"), al_list("i64")),
        al_list("rt_acr_cblk_pop_free", al_list("i64"), al_list("i64")),
        al_list("rt_acr_cblk_shrink", al_list("i64", "i64", "i64", "i64"), nullptr),
        al_list("rt_acr_cblk_free", al_list("i64"), nullptr),
        al_list("rt_acr_msg_mag", al_list("i64"), al_list("i64")),
        al_list("rt_acr_msg_node_init", al_list("i64", "i64"), al_list("i64")),
        al_list("rt_acr_msg_refill", al_list("i64", "i64"), al_list("i64")),
        al_list("rt_acr_msg_spill", al_list("i64", "i64", "i64"), nullptr),
        al_list("rt_acr_msg_alloc", nullptr, al_list("i64")),
        al_list("rt_acr_msg_alloc_fresh", al_list("i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_msg_free", al_list("i64"), nullptr),
        al_list("rt_acr_msg_pool_drain", nullptr, nullptr),
        al_list("rt_acr_msg_trim_ready", nullptr, al_list("i64")),
        al_list("rt_acr_msg_trim_due", nullptr, al_list("i64")),
        al_list("rt_acr_msg_trim_detach", al_list("i64"), al_list("i64")),
        al_list("rt_acr_msg_pool_trim_idle", al_list("i64", "i64", "i64", "i64"), nullptr),
        al_list("rt_acr_wire_encode", al_list("val", "i64"), al_list("i64")),
        al_list("rt_acr_nz_range", al_list("i64", "i64"), al_list("i64")),
        al_list("rt_acr_snap_nnz", al_list("i64"), al_list("i64")),
        al_list(
          "rt_acr_spk_pack",
          al_list("i64", "i64", "i64", "i64", "i64", "i64"),
          al_list("i64")
        ),
        al_list("rt_acr_spk_unpack", al_list("i64", "i64", "i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_snap_sparse", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_stk_detach", al_list("i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_snap_word", al_list("i64", "i64"), al_list("i64")),
        al_list("rt_acr_stk_drop", al_list("i64"), nullptr),
        al_list("rt_acr_stk_attach", al_list("i64"), al_list("i64")),
        al_list("rt_acr_glob_pop", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_sarg_try_inline", al_list("val"), al_list("i64", "i64", "i64")),
        al_list("rt_acr_sarg_compact", al_list("i64"), al_list("i64")),
        al_list("rt_acr_sarg_free", al_list("i64"), nullptr),
        al_list("rt_acr_mag_slot", al_list("i64"), al_list("i64")),
        al_list("rt_acr_mag_pop", al_list("i64", "i64", "i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_mag_push", al_list("i64", "i64", "i64", "i64", "i64", "i64"), nullptr),
        al_list("rt_acr_desc_alloc", nullptr, al_list("i64")),
        al_list("rt_acr_desc_recycle", al_list("i64"), nullptr),
        al_list("rt_acr_tbl_ensure", nullptr, al_list("i64")),
        al_list("rt_acr_tbl_insert", al_list("i64"), nullptr),
        al_list("rt_acr_tbl_lookup", al_list("i64"), al_list("i64")),
        al_list("rt_acr_tbl_alive_lf", al_list("i64"), al_list("i64")),
        al_list("rt_acr_tbl_unlink", al_list("i64"), nullptr),
        al_list("rt_acr_theap_up", al_list("i64", "i64", "i64", "i64"), nullptr),
        al_list("rt_acr_theap_down", al_list("i64", "i64", "i64", "i64"), nullptr),
        al_list("rt_acr_theap_delete", al_list("i64", "i64"), nullptr),
        al_list("rt_acr_timer_insert_locked", al_list("i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_timer_update_locked", al_list("i64", "i64", "i64"), nullptr),
        al_list("rt_acr_timer_remove_locked", al_list("i64", "i64"), nullptr),
        al_list("rt_acr_runq_push_locked", al_list("i64", "i64"), nullptr),
        al_list("rt_acr_runq_dec_locked", al_list("i64", "i64"), nullptr),
        al_list("rt_acr_pop_ready", al_list("i64"), al_list("i64")),
        al_list("rt_acr_wake_sleeping_peer", al_list("i64"), nullptr),
        al_list("rt_acr_wake_sleeping_peer_io", al_list("i64"), nullptr),
        al_list("rt_acr_sleep_bit", al_list("i64", "i64"), nullptr),
        al_list("rt_acr_signal_sleeping_peer", al_list("i64"), nullptr),
        al_list("rt_acr_peer_runnext_locked", al_list("i64"), al_list("i64")),
        al_list("rt_acr_rn_tag", al_list("i64"), al_list("i64")),
        al_list("rt_acr_try_steal", al_list("i64", "i64"), al_list("i64")),
        al_list("rt_acr_no_thp_main", nullptr, nullptr),
        al_list("rt_acr_ensure_main", nullptr, al_list("i64")),
        al_list("rt_acr_current_actor", nullptr, al_list("i64")),
        al_list("rt_acr_claim_worker_wake_ex", al_list("i64"), al_list("i64")),
        al_list("rt_acr_claim_worker_wake", al_list("i64"), al_list("i64")),
        al_list("rt_acr_reactor_shard_has_waiters", al_list("i64"), al_list("i64")),
        al_list("rt_acr_reactor_kick_worker", al_list("i64"), nullptr),
        al_list("rt_acr_signal_worker", al_list("i64", "i64"), nullptr),
        al_list(
          "rt_acr_wake_local_io",
          al_list("i64", "i64", "i64", "i64", "i64"),
          al_list("i64")
        ),
        al_list("rt_acr_wake_batch_on_worker", al_list("i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_pool_pop", al_list("i64", "i64"), al_list("i64", "i64", "i64", "i64")),
        al_list("rt_acr_init_tc", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_deliver_msg", al_list("i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_finish_handoff", nullptr, nullptr),
        al_list("rt_acr_try_recv_handoff", al_list("i64"), al_list("i64")),
        al_list("rt_acr_decode_local_down", al_list("i64"), al_list("val")),
        al_list("rt_acr_deliver_local_down", al_list("i64", "i64", "i64", "i64"), nullptr),
        al_list("rt_acr_reap_actor", al_list("i64", "i64", "i64"), nullptr),
        al_list("rt_acr_slot_oom", al_list("i64", "i64"), nullptr),
        al_list("rt_acr_worker_entry", al_list("i64"), nullptr),
        al_list("rt_acr_sim_release", nullptr, nullptr),
        al_list("rt_acr_park_wait_io", al_list("i64"), nullptr),
        al_list("rt_acr_wake_from_io", al_list("i64"), nullptr),
        al_list("rt_acr_probe_fsgsbase", nullptr, al_list("i64")),
        al_list("rt_acr_probe_pagesz", nullptr, al_list("i64")),
        al_list("rt_acr_auxv_pagesz", nullptr, al_list("i64")),
        al_list("rt_acr_ensure_sched", nullptr, nullptr),
        al_list("rt_acr_reclaim_heap_keep_rb", al_list("i64"), nullptr),
        al_list("rt_acr_actor_catch", al_list("val"), nullptr),
        al_list("rt_acr_apply_list_entry", nullptr, al_list("val")),
        al_list("rt_acr_actor_entry", nullptr, nullptr),
        al_list("rt_acr_actor_finish", al_list("i64"), nullptr),
        al_list("rt_acr_poll_slow", nullptr, nullptr),
        al_list(
          "rt_acr_park_gc_move",
          al_list("i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"),
          al_list("i64")
        ),
        al_list("rt_acr_park_evac", nullptr, nullptr),
        al_list("rt_acr_park_restore", nullptr, nullptr),
        al_list("rt_acr_clock_now", al_list("i64"), al_list("i64")),
        al_list("rt_acr_dl_after", al_list("i64", "i64"), al_list("i64")),
        al_list("rt_acr_park_timer_locked", al_list("i64", "i64", "i64"), al_list("i64")),
        al_list("rt_acr_park_key", al_list("i64"), al_list("i64")),
        al_list(
          "rt_acr_arm_pending_locked",
          al_list("i64", "i64", "i64", "i64"),
          al_list("i64", "i64")
        ),
        al_list("rt_acr_recv_mbox_impl", al_list("i64"), al_list("val", "i64")),
        al_list("rt_acr_self", nullptr, al_list("val")),
        al_list("rt_acr_make_ref", nullptr, al_list("val")),
        al_list("rt_acr_spawn", al_list("val", "val"), al_list("val")),
        al_list("rt_acr_send", al_list("val", "val"), al_list("val")),
        al_list("rt_acr_mv_detach", al_list("val"), al_list("i64")),
        al_list("rt_acr_mv_drop", al_list("i64"), nullptr),
        al_list("rt_acr_mv_pin_ok", al_list("i64"), al_list("i64")),
        al_list("rt_acr_mv_old_bump", al_list("i64"), al_list("i64")),
        al_list("rt_acr_mv_adopt", al_list("i64"), al_list("val")),
        al_list("rt_acr_send_move", al_list("val", "val"), al_list("val")),
        al_list("rt_acr_recv_vec_kind", al_list("val", "i64"), al_list("val")),
        al_list("rt_acr_recv_i64_vec", al_list("val"), al_list("val")),
        al_list("rt_acr_recv_f64_vec", al_list("val"), al_list("val")),
        al_list("rt_acr_recv_slow", nullptr, al_list("val")),
        al_list("rt_acr_recv_pbatch", nullptr, al_list("val")),
        al_list("rt_acr_recv", nullptr, al_list("val")),
        al_list("rt_acr_recv_timeout", al_list("val"), al_list("val")),
        al_list("rt_acr_ok_cons", al_list("val"), al_list("val")),
        al_list("rt_acr_recv_deadline", al_list("val"), al_list("val")),
        al_list("rt_acr_recv_mbox_raw", al_list("val"), al_list("val")),
        al_list("rt_acr_monitor", al_list("val"), al_list("val"))
      )
    ),
    xa_acr_links_expected_sigs()
  );
}

/// Extend fn-lbl-map with first-class ACR builtin closure mappings (__acr_b_*).
[[nodiscard]] AlVal xa_acr_rt_bclo_fn_lbls(auto fn_lbl_map) {
  [[maybe_unused]] const auto _x_th_1 = fn_lbl_map;
  [[maybe_unused]] const auto _x_th_2 = xa_sb_put(
    "__acr_b_self",
    al_list("rt_acr_self", "rt_acr_clo_self", int64_t{0}),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_sb_put(
    "__acr_b_spawn",
    al_list("rt_acr_spawn", "rt_acr_clo_spawn", int64_t{2}),
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_sb_put(
    "__acr_b_send",
    al_list("rt_acr_send", "rt_acr_clo_send", int64_t{2}),
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xa_sb_put(
    "__acr_b_recv",
    al_list("rt_acr_recv", "rt_acr_clo_recv", int64_t{0}),
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xa_sb_put(
    "__acr_b_recv_timeout",
    al_list("rt_acr_recv_timeout", "rt_acr_clo_recv_timeout", int64_t{1}),
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = xa_sb_put(
    "__acr_b_recv_mbox_raw",
    al_list("rt_acr_recv_mbox_raw", "rt_acr_clo_recv_mbox_raw", int64_t{1}),
    _x_th_6
  );
  return xa_sb_put(
    "__acr_b_monitor",
    al_list("rt_acr_monitor", "rt_acr_clo_monitor", int64_t{1}),
    _x_th_7
  );
}

