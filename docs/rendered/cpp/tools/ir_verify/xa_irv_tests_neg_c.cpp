// [Alien pure view (cpp) | 19 fns, 0 structs | 0 effectful]

#include <any>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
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

/// Negative suite group 32, suite entries 518-540 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_32() {
  return std::vector<AlVal>{
    xav_amir_neg_jtbl(
      "air-mir-neg-r30-h4-jtbl-call-clobber",
      "xfn_r30_506",
      int64_t{0},
      true,
      sexp(sexp("xjtbl_r30_d1", "xjta_r30_d1")),
      al_list(int64_t{0}, "xfn_r30_506"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{15}, int64_t{10}, "xjtbl_r30_d1"),
      al_list(int64_t{44}, int64_t{0}, int64_t{10}, int64_t{1}),
      al_list(int64_t{9}, "rt_val_to_raw_i64"),
      al_list(int64_t{60}, int64_t{0}),
      al_list(int64_t{0}, "xjta_r30_d1"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-r30-h4-jtbl-callr-clobber",
      "xfn_r30_507",
      int64_t{0},
      true,
      sexp(sexp("xjtbl_r30_d2", "xjta_r30_d2")),
      al_list(int64_t{0}, "xfn_r30_507"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{15}, int64_t{10}, "xjtbl_r30_d2"),
      al_list(int64_t{44}, int64_t{0}, int64_t{10}, int64_t{1}),
      al_list(int64_t{15}, int64_t{7}, "xfn_r30_507"),
      al_list(int64_t{59}, int64_t{7}),
      al_list(int64_t{60}, int64_t{0}),
      al_list(int64_t{0}, "xjta_r30_d2"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-r30-h4-jtbl-disp32",
      "xfn_r30_508",
      int64_t{0},
      true,
      sexp(sexp("xjtbl_r30_d3", "xjta_r30_d3")),
      al_list(int64_t{0}, "xfn_r30_508"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{15}, int64_t{10}, "xjtbl_r30_d3"),
      al_list(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}, int64_t{16384}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_r30_d3"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-r30-h4-lctbl-bypass-meta",
      "xfn_r30_509",
      int64_t{0},
      true,
      nullptr,
      al_list(int64_t{0}, "xfn_r30_509"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{15}, int64_t{10}, "foo.Lctbl_1"),
      al_list(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lctd_1"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r30-h4-lctbl-callr",
      "xfn_r30_510",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r30_510"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{15}, int64_t{10}, "foo.Lctbl_1"),
      al_list(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r30-h5-alloc-clo-call-clo",
      "xfn_r30_511",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r30_511"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{9}, "rt_alloc_clo"),
      al_list(int64_t{1}, int64_t{7}, int64_t{0}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{9}, "rt_call_clo"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r30-h5-alloc-clo-reload",
      "xfn_r30_512",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r30_512"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{9}, "rt_alloc_clo"),
      al_list(int64_t{2}, int64_t{11}, int64_t{0}, int64_t{4}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r30-h5-pal-spawn-thread",
      "xfn_r30_513",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r30_513"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{4}, int64_t{8}, int64_t{0}),
      al_list(int64_t{4}, int64_t{9}, int64_t{0}),
      al_list(int64_t{9}, "rt_pal_spawn_thread"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r30-h5-pal-thread-spawn",
      "xfn_r30_514",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r30_514"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{9}, "rt_pal_thread_spawn"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r30-h5-pal-thread-spawn-tc",
      "xfn_r30_515",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r30_515"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{4}, int64_t{8}, int64_t{0}),
      al_list(int64_t{9}, "rt_pal_thread_spawn_tc"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r30-h5-lrip-pal-spawn-thread",
      "xfn_r30_516",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r30_516"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_pal_spawn_thread"),
      al_list(int64_t{15}, int64_t{7}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{4}, int64_t{8}, int64_t{0}),
      al_list(int64_t{4}, int64_t{9}, int64_t{0}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r30-h6-dup-fn-lbl",
      "xfn_r30_517",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r30_517"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, "xfn_r30_517"),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-r30-h6-cross-fn-dup-entry", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_r30_518b",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r30_518b"),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_r30_518c",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r30_518c"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{9}, "xfn_r30_518b"),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_r30_518a",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r30_518a"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
            al_list(int64_t{0}, "xfn_r30_518b"),
            al_list(int64_t{4}, int64_t{6}, int64_t{7}),
            al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-r30-h6-dup-local-lbl",
      "xfn_r30_519",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r30_519"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{7}, int64_t{13}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{13}),
      al_list(int64_t{10}, int64_t{7}, int64_t{7}),
      al_list(int64_t{5}, "e", int64_t{12}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r30-m1-entry-add-off",
      "xfn_r30_520",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r30_520"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r30_520"),
      al_list(int64_t{11}, int64_t{11}, int64_t{40}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    al_cons("air-mir-neg-r31-m1-other-entry-add", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_r31_521",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r31_521"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{15}, int64_t{11}, "xfn_r31_521b"),
            al_list(int64_t{11}, int64_t{11}, int64_t{40}),
            al_list(int64_t{59}, int64_t{11}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_r31_521b",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r31_521b"),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{21}),
            al_list(int64_t{0}, int64_t{31}),
            al_list(int64_t{4}, int64_t{6}, int64_t{7}),
            al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-r31-m1-rt-routine-add",
      "xfn_r31_522",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_522"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_b_cons"),
      al_list(int64_t{11}, int64_t{11}, int64_t{40}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-data-label-add",
      "xfn_r31_523",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_523"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xstr_r31_523"),
      al_list(int64_t{11}, int64_t{11}, int64_t{4096}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-entry-lea-disp",
      "xfn_r31_524",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_524"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r31_524"),
      al_list(int64_t{14}, int64_t{10}, int64_t{11}, int64_t{40}),
      al_list(int64_t{59}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-entry-add-rr",
      "xfn_r31_525",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_525"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r31_525"),
      al_list(int64_t{4}, int64_t{10}, int64_t{40}),
      al_list(int64_t{23}, int64_t{11}, int64_t{10}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-entry-copy-add",
      "xfn_r31_526",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_526"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r31_526"),
      al_list(int64_t{1}, int64_t{10}, int64_t{11}),
      al_list(int64_t{11}, int64_t{10}, int64_t{40}),
      al_list(int64_t{59}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-entry-frame-spill",
      "xfn_r31_527",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_527"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r31_527"),
      al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{11}),
      al_list(int64_t{2}, int64_t{11}, int64_t{4}, int64_t{0}),
      al_list(int64_t{11}, int64_t{11}, int64_t{40}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-entry-xmm-roundtrip",
      "xfn_r31_528",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_528"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r31_528"),
      al_list(int64_t{79}, int64_t{1}, int64_t{11}),
      al_list(int64_t{80}, int64_t{11}, int64_t{1}),
      al_list(int64_t{11}, int64_t{11}, int64_t{40}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
  };
}

/// Negative suite group 33, suite entries 541-562 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_33() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-r31-m1-entry-push-pop",
      "xfn_r31_529",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_529"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r31_529"),
      al_list(int64_t{18}, int64_t{11}),
      al_list(int64_t{19}, int64_t{11}),
      al_list(int64_t{11}, int64_t{11}, int64_t{40}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-entry-add-tailguard",
      "xfn_r31_530",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_530"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r31_530"),
      al_list(int64_t{11}, int64_t{11}, int64_t{40}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{7}, "rt_tail_guard"),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-entry-cmov-add",
      "xfn_r31_531",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_531"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r31_531"),
      al_list(int64_t{4}, int64_t{10}, int64_t{0}),
      al_list(int64_t{10}, int64_t{7}, int64_t{0}),
      al_list(int64_t{76}, "e", int64_t{10}, int64_t{11}),
      al_list(int64_t{11}, int64_t{10}, int64_t{40}),
      al_list(int64_t{59}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-entry-join-add",
      "xfn_r31_532",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_532"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{10}, int64_t{7}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{20}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r31_532"),
      al_list(int64_t{7}, int64_t{21}),
      al_list(int64_t{0}, int64_t{20}),
      al_list(int64_t{4}, int64_t{11}, int64_t{0}),
      al_list(int64_t{0}, int64_t{21}),
      al_list(int64_t{11}, int64_t{11}, int64_t{40}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-static-wrong-tag",
      "xfn_r31_533",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_533"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xstr_r31_533"),
      al_list(int64_t{11}, int64_t{11}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r31-h3-tcb-lea360-load",
      "xfn_r31_534",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_534"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{0}),
      al_list(int64_t{14}, int64_t{1}, int64_t{1}, int64_t{360}),
      al_list(int64_t{2}, int64_t{11}, int64_t{1}, int64_t{0}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r31-h3-tcb360-partial",
      "xfn_r31_535",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_535"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{0}),
      al_list(int64_t{135}, int64_t{11}, int64_t{1}, int64_t{360}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r31-h3-gs368-callr",
      "xfn_r31_536",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_536"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{11}, int64_t{368}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r31-h3-tcb63392-add",
      "xfn_r31_537",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_537"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{0}),
      al_list(int64_t{11}, int64_t{1}, int64_t{63392}),
      al_list(int64_t{2}, int64_t{11}, int64_t{1}, int64_t{0}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_segs(
      "air-mir-neg-r31-h1-ctop-m8-partial",
      "xfn_r31_538",
      int64_t{0},
      true,
      al_list(
        al_list(int64_t{0}, "xfn_r31_538"),
        al_list(int64_t{18}, int64_t{5}),
        al_list(int64_t{1}, int64_t{5}, int64_t{4}),
        al_list(int64_t{20}, int64_t{0})
      ),
      xav_amir_catch_enter_seq(int64_t{12}, int64_t{9}, int64_t{11}),
      al_list(
        al_list(int64_t{70}, int64_t{1}, int64_t{208}),
        al_list(int64_t{135}, int64_t{11}, int64_t{1}, int64_t{-8}),
        al_list(int64_t{59}, int64_t{11})
      ),
      xav_amir_catch_exit_seq(),
      al_list(
        al_list(int64_t{1}, int64_t{4}, int64_t{5}),
        al_list(int64_t{19}, int64_t{5}),
        al_list(int64_t{21}),
        al_list(int64_t{0}, int64_t{12}),
        al_list(int64_t{4}, int64_t{6}, int64_t{7}),
        al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
        al_list(int64_t{9}, "rt_type_err")
      )
    ),
    xav_amir_neg_segs(
      "air-mir-neg-r31-h1-cslot-lea-m8",
      "xfn_r31_539",
      int64_t{0},
      true,
      al_list(
        al_list(int64_t{0}, "xfn_r31_539"),
        al_list(int64_t{18}, int64_t{5}),
        al_list(int64_t{1}, int64_t{5}, int64_t{4}),
        al_list(int64_t{20}, int64_t{0})
      ),
      xav_amir_catch_enter_seq(int64_t{12}, int64_t{9}, int64_t{11}),
      al_list(
        al_list(int64_t{70}, int64_t{1}, int64_t{208}),
        al_list(int64_t{10}, int64_t{1}, int64_t{0}),
        al_list(int64_t{5}, "e", int64_t{20}),
        al_list(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{32}),
        al_list(int64_t{14}, int64_t{8}, int64_t{2}, int64_t{-8}),
        al_list(int64_t{2}, int64_t{11}, int64_t{8}, int64_t{0}),
        al_list(int64_t{59}, int64_t{11}),
        al_list(int64_t{0}, int64_t{20})
      ),
      xav_amir_catch_exit_seq(),
      al_list(
        al_list(int64_t{4}, int64_t{0}, int64_t{7}),
        al_list(int64_t{1}, int64_t{4}, int64_t{5}),
        al_list(int64_t{19}, int64_t{5}),
        al_list(int64_t{21}),
        al_list(int64_t{0}, int64_t{12}),
        al_list(int64_t{4}, int64_t{6}, int64_t{7}),
        al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
        al_list(int64_t{9}, "rt_type_err")
      )
    ),
    xav_amir_neg(
      "air-mir-neg-r31-h2-rrip-entry-root",
      "xfn_r31_540",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r31_540"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, "xfn_r31_540"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-r31-h6-dup-numeric-cross-fn", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_r31_541a",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r31_541a"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{10}, int64_t{7}, int64_t{0}),
            al_list(int64_t{5}, "e", int64_t{12}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
            al_list(int64_t{0}, int64_t{12}),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_r31_541b",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r31_541b"),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{21}),
            al_list(int64_t{0}, int64_t{12}),
            al_list(int64_t{4}, int64_t{6}, int64_t{7}),
            al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-r31-h6-label-names-jtbl", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_r31_542a",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r31_542a"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{4}, int64_t{1}, int64_t{0}),
            al_list(int64_t{15}, int64_t{10}, "xjtbl_r31_542"),
            al_list(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, "xjta_r31_542"),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          ),
          sexp(sexp("xjtbl_r31_542", "xjta_r31_542"))
        ),
        al_list(
          "xfn_r31_542b",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r31_542b"),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{21}),
            al_list(int64_t{0}, "xjtbl_r31_542"),
            al_list(int64_t{47}, "xfn_r31_542b")
          )
        )
      )
    )),
    al_cons("air-mir-neg-r31-h6-dup-jtbl-meta", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_r31_543a",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r31_543a"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{4}, int64_t{1}, int64_t{0}),
            al_list(int64_t{15}, int64_t{10}, "xjtbl_r31_543"),
            al_list(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, "xjta_r31_543a"),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          ),
          sexp(sexp("xjtbl_r31_543", "xjta_r31_543a"))
        ),
        al_list(
          "xfn_r31_543b",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r31_543b"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{4}, int64_t{1}, int64_t{0}),
            al_list(int64_t{15}, int64_t{10}, "xjtbl_r31_543"),
            al_list(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, "xjta_r31_543b"),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          ),
          sexp(sexp("xjtbl_r31_543", "xjta_r31_543b"))
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-r31-h3-lrip-thr-start",
      "xfn_r31_544",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_544"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_thr_pthread_start"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r31-h3-call-actor-catch",
      "xfn_r31_545",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_545"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_actor_catch"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-entry-gs-fuel",
      "xfn_r31_546",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_546"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r31_546"),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{11}, int64_t{11}, int64_t{40}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r31-m1-entry-tcb-mv-marker",
      "xfn_r31_547",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_547"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r31_547"),
      al_list(int64_t{70}, int64_t{1}, int64_t{0}),
      al_list(int64_t{3}, int64_t{1}, int64_t{224}, int64_t{11}),
      al_list(int64_t{70}, int64_t{11}, int64_t{224}),
      al_list(int64_t{11}, int64_t{11}, int64_t{40}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r31-h6-define-rt-dot-label",
      "xfn_r31_548",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_548"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lm4b_ur_noar"),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r31-h6-define-start",
      "xfn_r31_549",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_549"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, "_start"),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r31-h5-lrip-start",
      "xfn_r31_550",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r31_550"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "_start"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 34, suite entries 563-587 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_34() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-r33-h1-repmovsb-rcx0-retaddr",
      "xfn_r33_551",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_551"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{6}, "xfn_r33_551"),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{54}),
      al_list(int64_t{11}, int64_t{6}, int64_t{40}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{59}, int64_t{6}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h1-repmovsb-rcx40-add",
      "xfn_r33_552",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_552"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{6}, "xfn_r33_552"),
      al_list(int64_t{4}, int64_t{1}, int64_t{40}),
      al_list(int64_t{54}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{59}, int64_t{6}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h1-repmovsq-tailguard",
      "xfn_r33_553",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_553"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{6}, "xfn_r33_553"),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{55}),
      al_list(int64_t{11}, int64_t{6}, int64_t{40}),
      al_list(int64_t{1}, int64_t{11}, int64_t{6}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{7}, "rt_tail_guard"),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h1-repmovsb-alloc-clo",
      "xfn_r33_554",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_554"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, "xfn_r33_554"),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{54}),
      al_list(int64_t{11}, int64_t{7}, int64_t{40}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{9}, "rt_alloc_clo"),
      al_list(int64_t{1}, int64_t{7}, int64_t{0}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{9}, "rt_call_clo"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h1-repmovsb-fxguard-r1",
      "xfn_r33_555",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r33_555"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{15}, int64_t{7}, "xfn_r33_555"),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{54}),
      al_list(int64_t{13}, int64_t{7}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{20}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{20}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_segs(
      "air-mir-neg-r33-h1-repmovsb-fxguard-deliver",
      "xfn_r33_556",
      int64_t{0},
      true,
      al_list(
        al_list(int64_t{0}, "xfn_r33_556"),
        al_list(int64_t{18}, int64_t{5}),
        al_list(int64_t{1}, int64_t{5}, int64_t{4}),
        al_list(int64_t{20}, int64_t{0})
      ),
      xav_amir_catch_enter_seq(int64_t{12}, int64_t{9}, int64_t{11}),
      al_list(
        al_list(int64_t{15}, int64_t{7}, "xfn_r33_556"),
        al_list(int64_t{4}, int64_t{1}, int64_t{0}),
        al_list(int64_t{54}),
        al_list(int64_t{13}, int64_t{7}, int64_t{7}),
        al_list(int64_t{5}, "ne", int64_t{20}),
        al_list(int64_t{7}, "rt_unwind_return"),
        al_list(int64_t{0}, int64_t{20})
      ),
      xav_amir_catch_exit_seq(),
      al_list(
        al_list(int64_t{4}, int64_t{0}, int64_t{7}),
        al_list(int64_t{1}, int64_t{4}, int64_t{5}),
        al_list(int64_t{19}, int64_t{5}),
        al_list(int64_t{21}),
        al_list(int64_t{0}, int64_t{12}),
        al_list(int64_t{1}, int64_t{11}, int64_t{0}),
        al_list(int64_t{11}, int64_t{11}, int64_t{40}),
        al_list(int64_t{1}, int64_t{0}, int64_t{5}),
        al_list(int64_t{59}, int64_t{11}),
        al_list(int64_t{9}, "rt_type_err")
      )
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h1-cmpxchg-keeps-rax-mark",
      "xfn_r33_557",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_557"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{0}, "xfn_r33_557"),
      al_list(int64_t{74}, int64_t{10}, int64_t{0}, int64_t{11}),
      al_list(int64_t{11}, int64_t{0}, int64_t{40}),
      al_list(int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h1-repmovsb-frame-spill",
      "xfn_r33_558",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_558"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{15}, int64_t{7}, "xfn_r33_558"),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{54}),
      al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{4}, int64_t{0}),
      al_list(int64_t{11}, int64_t{11}, int64_t{40}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h1-repmovsb-rcx-mark",
      "xfn_r33_559",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_559"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{7}, int64_t{0}),
      al_list(int64_t{15}, int64_t{1}, "xfn_r33_559"),
      al_list(int64_t{54}),
      al_list(int64_t{11}, int64_t{6}, int64_t{40}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{59}, int64_t{6}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h2-call-acr-ctx-switch",
      "xfn_r33_560",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_560"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_ctx_switch"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h2-call-acr-ctx-init-frame",
      "xfn_r33_561",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_561"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{6}, int64_t{12}),
      al_list(int64_t{9}, "rt_acr_ctx_init_frame"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h2-call-acr-ctx-trampoline",
      "xfn_r33_562",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_562"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_ctx_trampoline"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h2-call-acr-ctx-switch-sublabel",
      "xfn_r33_563",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_563"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_ctx_switch.gs_done"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h2-call-lib-run-init-on-tc",
      "xfn_r33_564",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_564"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_lib_run_init_on_tc"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h2-call-lib-enter",
      "xfn_r33_565",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_565"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_lib_enter"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h2-call-m4b-ur-arena-r15",
      "xfn_r33_566",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_566"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_m4b_ur_arena_r15"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h2-lrip-acr-ctx-switch",
      "xfn_r33_567",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_567"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_acr_ctx_switch"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h2-lrip-main",
      "xfn_r33_568",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_568"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "main"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h2-jmp-acr-ctx-init-frame",
      "xfn_r33_569",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_569"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{6}, int64_t{12}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{7}, "rt_acr_ctx_init_frame"),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-rrip-rt-code",
      "xfn_r33_570",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r33_570"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, "rt_b_cons"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-rrip-start",
      "xfn_r33_571",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r33_571"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, "_start"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-rrip-sa-main-tc",
      "xfn_r33_572",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_572"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{16}, int64_t{11}, "rt_sa_main_tc"),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{11}, int64_t{320}, int64_t{0}),
      al_list(int64_t{2}, int64_t{10}, int64_t{11}, int64_t{360}),
      al_list(int64_t{59}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-rrip-sa-main-sp-hi",
      "xfn_r33_573",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_573"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{16}, int64_t{11}, "rt_sa_main_sp_hi"),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{11}, int64_t{-8}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-ripr-rt-globals",
      "xfn_r33_574",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_574"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{17}, "rt_opt_sbworker", int64_t{0}),
      al_list(int64_t{17}, "rt_perm_ptr", int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-rrip-xstr-header",
      "xfn_r33_575",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r33_575"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, "xstr_0"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 35, suite entries 588-614 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_35() {
  return std::vector<AlVal>{
    xav_amir_neg_segs(
      "air-mir-neg-r33-h3-rrip-rt-code-deliver",
      "xfn_r33_576",
      int64_t{0},
      true,
      al_list(
        al_list(int64_t{0}, "xfn_r33_576"),
        al_list(int64_t{18}, int64_t{5}),
        al_list(int64_t{1}, int64_t{5}, int64_t{4}),
        al_list(int64_t{20}, int64_t{0})
      ),
      xav_amir_catch_enter_seq(int64_t{12}, int64_t{9}, int64_t{11}),
      al_list(
        al_list(int64_t{16}, int64_t{7}, "rt_b_cons"),
        al_list(int64_t{7}, "rt_unwind_return")
      ),
      xav_amir_catch_exit_seq(),
      al_list(
        al_list(int64_t{1}, int64_t{4}, int64_t{5}),
        al_list(int64_t{19}, int64_t{5}),
        al_list(int64_t{21}),
        al_list(int64_t{0}, int64_t{12}),
        al_list(int64_t{1}, int64_t{11}, int64_t{0}),
        al_list(int64_t{1}, int64_t{0}, int64_t{5}),
        al_list(int64_t{59}, int64_t{11}),
        al_list(int64_t{9}, "rt_type_err")
      )
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-rrip-rt-clo-header",
      "xfn_r33_577",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r33_577"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, "rt_clo_car"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-rrip-feature-flag-raw",
      "xfn_r33_578",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r33_578"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, "rt_has_fsgsbase"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-rrip-rt-dot-label",
      "xfn_r33_579",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r33_579"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, ".Lm4b_ur_noar"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-ripr-sa-main-tc",
      "xfn_r33_580",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_580"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{64}),
      al_list(int64_t{17}, "rt_sa_main_tc", int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h4-define-main",
      "xfn_r33_581",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_581"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, "main"),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h4-define-x64-cmain",
      "xfn_r33_582",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_582"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lx64_cmain_done"),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h4-define-jit-veneer",
      "xfn_r33_583",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_583"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Ljit_ven_0"),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h4-define-alien-lib-init",
      "xfn_r33_584",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_584"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, "alien_lib_init"),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h4-define-jtbl-in-text",
      "xfn_r33_585",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_585"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{15}, int64_t{10}, "xjtbl_r33_585"),
      al_list(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_r33_585"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, "xjtbl_r33_585"),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h4-define-xclo",
      "xfn_r33_586",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_586"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, "xclo_1"),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h4-define-xstr",
      "xfn_r33_587",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_587"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, "xstr_0"),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-store-lrip-rt-global",
      "xfn_r33_588",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_588"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_opt_sbworker"),
      al_list(int64_t{142}, int64_t{11}, int64_t{0}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-sib-store-lrip-rt-global",
      "xfn_r33_589",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_589"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{10}, "rt_sa_main_tc"),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{45}, int64_t{10}, int64_t{1}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h1-syscall-label-arg",
      "xfn_r33_590",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_590"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, "xfn_r33_590"),
      al_list(int64_t{4}, int64_t{0}, int64_t{9}),
      al_list(int64_t{4}, int64_t{6}, int64_t{4096}),
      al_list(int64_t{4}, int64_t{2}, int64_t{7}),
      al_list(int64_t{4}, int64_t{10}, int64_t{50}),
      al_list(int64_t{4}, int64_t{8}, int64_t{-1}),
      al_list(int64_t{4}, int64_t{9}, int64_t{0}),
      al_list(int64_t{53}),
      al_list(int64_t{11}, int64_t{0}, int64_t{40}),
      al_list(int64_t{59}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r33-h3-ripr-label-into-counter",
      "xfn_r33_591",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r33_591"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_r33_591"),
      al_list(int64_t{17}, "xpc_1_c", int64_t{11}),
      al_list(int64_t{16}, int64_t{10}, "xpc_1_c"),
      al_list(int64_t{11}, int64_t{10}, int64_t{40}),
      al_list(int64_t{59}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-lrip-sa-main-tc-load",
      "xfn_o2r35_592",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_592"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_sa_main_tc"),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{11}, int64_t{320}, int64_t{0}),
      al_list(int64_t{2}, int64_t{10}, int64_t{11}, int64_t{360}),
      al_list(int64_t{59}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-lrip-sa-main-sp-hi-load",
      "xfn_o2r35_593",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_593"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_sa_main_sp_hi"),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{11}, int64_t{-8}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-lrip-rt-code-load",
      "xfn_o2r35_594",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r35_594"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{15}, int64_t{0}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-load-fn-entry",
      "xfn_o2r35_595",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r35_595"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{15}, int64_t{0}, "xfn_o2r35_595"),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-load-xstr-header-root",
      "xfn_o2r35_596",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r35_596"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{15}, int64_t{0}, "xstr_0"),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-lrip-feature-flag",
      "xfn_o2r35_597",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r35_597"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{15}, int64_t{0}, "rt_has_fsgsbase"),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-lrip-prof-counter",
      "xfn_o2r35_598",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r35_598"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{15}, int64_t{0}, "xpc_0_c"),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_segs(
      "air-mir-neg-o2r35-h1-load-fn-entry-deliver",
      "xfn_o2r35_599",
      int64_t{0},
      true,
      al_list(
        al_list(int64_t{0}, "xfn_o2r35_599"),
        al_list(int64_t{18}, int64_t{5}),
        al_list(int64_t{1}, int64_t{5}, int64_t{4}),
        al_list(int64_t{20}, int64_t{0})
      ),
      xav_amir_catch_enter_seq(int64_t{12}, int64_t{9}, int64_t{11}),
      al_list(
        al_list(int64_t{15}, int64_t{7}, "xfn_o2r35_599"),
        al_list(int64_t{2}, int64_t{7}, int64_t{7}, int64_t{0}),
        al_list(int64_t{7}, "rt_unwind_return")
      ),
      xav_amir_catch_exit_seq(),
      al_list(
        al_list(int64_t{1}, int64_t{4}, int64_t{5}),
        al_list(int64_t{19}, int64_t{5}),
        al_list(int64_t{21}),
        al_list(int64_t{0}, int64_t{12}),
        al_list(int64_t{1}, int64_t{11}, int64_t{0}),
        al_list(int64_t{1}, int64_t{0}, int64_t{5}),
        al_list(int64_t{59}, int64_t{11}),
        al_list(int64_t{9}, "rt_type_err")
      )
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-load-rt-clo-code-callr",
      "xfn_o2r35_600",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_600"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_clo_car"),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{8}),
      al_list(int64_t{11}, int64_t{11}, int64_t{40}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-lrip-val-slot-disp",
      "xfn_o2r35_601",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_601"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_val_t"),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{64}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-xmm-load-fn-entry",
      "xfn_o2r35_602",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_602"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_o2r35_602"),
      al_list(int64_t{81}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{80}, int64_t{10}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 36, suite entries 615-645 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_36() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-sib-load-fn-entry-base",
      "xfn_o2r35_603",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_603"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_o2r35_603"),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{44}, int64_t{10}, int64_t{11}, int64_t{1}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-sib-load-fn-entry-index",
      "xfn_o2r35_604",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_604"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{11}, int64_t{0}),
      al_list(int64_t{15}, int64_t{1}, "xfn_o2r35_604"),
      al_list(int64_t{44}, int64_t{10}, int64_t{11}, int64_t{1}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-load32-fn-entry",
      "xfn_o2r35_605",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_605"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_o2r35_605"),
      al_list(int64_t{135}, int64_t{10}, int64_t{11}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-lrip-acr-global",
      "xfn_o2r35_606",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_606"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "acr_use_fsgsbase"),
      al_list(int64_t{2}, int64_t{10}, int64_t{11}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-lrip-xa-table",
      "xfn_o2r35_607",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_607"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xa_exports_table"),
      al_list(int64_t{2}, int64_t{10}, int64_t{11}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-callr-sa-main-tc",
      "xfn_o2r35_608",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_608"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_sa_main_tc"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-callr-xstr",
      "xfn_o2r35_609",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_609"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xstr_0"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-repmovs-rsi-fn-entry",
      "xfn_o2r35_610",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_610"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{7}, int64_t{0}),
      al_list(int64_t{15}, int64_t{6}, "xfn_o2r35_610"),
      al_list(int64_t{4}, int64_t{1}, int64_t{2}),
      al_list(int64_t{55}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-call-sa-main-tc",
      "xfn_o2r35_611",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_611"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_sa_main_tc"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-jmp-rt-clo-object",
      "xfn_o2r35_612",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_612"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{7}, "rt_clo_car")
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-call-data-table",
      "xfn_o2r35_613",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_613"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_d_bit32"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-lrip-rt-clo-name-code",
      "xfn_o2r35_614",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r35_614"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{15}, int64_t{0}, "rt_clo_name"),
      al_list(int64_t{11}, int64_t{0}, int64_t{4}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-store-xstr-raw-heap",
      "xfn_o2r35_615",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_615"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{15}, int64_t{11}, "xstr_0"),
      al_list(int64_t{3}, int64_t{0}, int64_t{7}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-alloc-clo-xstr",
      "xfn_o2r35_616",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_616"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, "xstr_0"),
      al_list(int64_t{4}, int64_t{6}, int64_t{8}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{9}, "rt_alloc_clo"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-xstr-wrong-tag",
      "xfn_o2r35_617",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r35_617"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{15}, int64_t{0}, "xstr_0"),
      al_list(int64_t{11}, int64_t{0}, int64_t{4}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-lrip-undefined-numeric",
      "xfn_o2r35_618",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_618"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, int64_t{99999}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-lrip-value-slot",
      "xfn_o2r35_619",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_619"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xsym_0"),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-store-fn-entry",
      "xfn_o2r35_620",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_620"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xfn_o2r35_620"),
      al_list(int64_t{142}, int64_t{11}, int64_t{0}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h1-xclo-copy-callr",
      "xfn_o2r35_621",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_621"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{1}, "xclo_1"),
      al_list(int64_t{1}, int64_t{11}, int64_t{1}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-spawn-tc-opts-local",
      "xfn_o2r35_622",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_622"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, int64_t{12}),
      al_list(int64_t{9}, "rt_pal_thread_spawn_tc_opts"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-spawn-tc-lib-local",
      "xfn_o2r35_623",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_623"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, int64_t{12}),
      al_list(int64_t{9}, "rt_pal_thread_spawn_tc_lib"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-lrip-spawn-tc-opts",
      "xfn_o2r35_624",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_624"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_pal_thread_spawn_tc_opts"),
      al_list(int64_t{15}, int64_t{7}, int64_t{12}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-jmp-spawn-tc-lib-local",
      "xfn_o2r35_625",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_625"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, int64_t{12}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{7}, "rt_pal_thread_spawn_tc_lib"),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-node-conn-loop",
      "xfn_o2r35_626",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_626"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_node_conn_loop"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-node-accept-loop",
      "xfn_o2r35_627",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_627"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_node_accept_loop"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-peer-watch-loop",
      "xfn_o2r35_628",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_628"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_peer_watch_loop"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-w2p-tcp-conn-loop",
      "xfn_o2r35_629",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_629"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_w2p_tcp_conn_loop"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-w2p-tcp-accept-loop",
      "xfn_o2r35_630",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_630"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_w2p_tcp_accept_loop"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-dio-worker-loop",
      "xfn_o2r35_631",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_631"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_dio_worker_loop"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-gc-scan-loop",
      "xfn_o2r35_632",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_632"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_w1s_gc_scan_minor_loop"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-par-fut-worker",
      "xfn_o2r35_633",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_633"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_par_fut_worker"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 37, suite entries 646-674 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_37() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-clear-tc-tcb",
      "xfn_o2r35_634",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_634"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{7}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_clear_tc"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-clear-tc-rsp",
      "xfn_o2r35_635",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_635"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{1}, int64_t{7}, int64_t{4}),
      al_list(int64_t{9}, "rt_acr_clear_tc"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-scrub-tc",
      "xfn_o2r35_636",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_636"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{7}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_scrub_tc"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-tc-snapshot",
      "xfn_o2r35_637",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_637"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{7}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_tc_snapshot"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-park-evac",
      "xfn_o2r35_638",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_638"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_park_evac"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-jmp-acr-park-restore",
      "xfn_o2r35_639",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_639"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{7}, "rt_acr_park_restore")
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-actor-finish",
      "xfn_o2r35_640",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_640"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_acr_actor_finish"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-w2s-jit-cli-exec",
      "xfn_o2r35_641",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_641"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_w2s_jit_cli_exec"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-w2s-jit-cli-cleanup",
      "xfn_o2r35_642",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_642"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_w2s_jit_cli_cleanup"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-clear-desc-rsp",
      "xfn_o2r35_643",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_643"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{1}, int64_t{7}, int64_t{4}),
      al_list(int64_t{9}, "rt_acr_clear_desc"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-scrub-qwords-rsp",
      "xfn_o2r35_644",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_644"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{1}, int64_t{7}, int64_t{4}),
      al_list(int64_t{4}, int64_t{6}, int64_t{16}),
      al_list(int64_t{9}, "rt_acr_scrub_qwords"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-lrip-acr-clear-tc",
      "xfn_o2r35_645",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_645"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_acr_clear_tc"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-h2-call-acr-signal-worker",
      "xfn_o2r35_646",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_646"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{1}, int64_t{7}, int64_t{4}),
      al_list(int64_t{9}, "rt_acr_signal_worker"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-l2-define-lswdr",
      "xfn_o2r35_647",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_647"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lswdr_0"),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-l2-define-lctbl",
      "xfn_o2r35_648",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_648"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lctbl_0"),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-fs-rdgsbase-tc-launder",
      "xfn_o2r35_649",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_649"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{177}, int64_t{11}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{11}, int64_t{320}, int64_t{0}),
      al_list(int64_t{2}, int64_t{10}, int64_t{11}, int64_t{360}),
      al_list(int64_t{59}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-fs-wrgsbase-any",
      "xfn_o2r35_650",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_650"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{10}, int64_t{4096}),
      al_list(int64_t{178}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-fs-wrgsbase-forged-tc",
      "xfn_o2r35_651",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_651"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{10}, int64_t{0}),
      al_list(int64_t{11}, int64_t{10}, int64_t{8704}),
      al_list(int64_t{178}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r35-fs-wrgsbase-same-tc",
      "xfn_o2r35_652",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r35_652"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{10}, int64_t{0}),
      al_list(int64_t{178}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h1-std-xjtbl-callr",
      "xfn_o2r37_653",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_653"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "std_xjtbl_1"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h1-std-xjtbl-jmpr",
      "xfn_o2r37_654",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_654"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "std_xjtbl_1"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{60}, int64_t{11})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h1-std-xjtbl-alloc-clo",
      "xfn_o2r37_655",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_655"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, "std_xjtbl_1"),
      al_list(int64_t{4}, int64_t{6}, int64_t{8}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{9}, "rt_alloc_clo"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h1-std-xjtbl-spawn-tc-opts",
      "xfn_o2r37_656",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_656"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{7}, "std_xjtbl_1"),
      al_list(int64_t{9}, "rt_pal_thread_spawn_tc_opts"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h1-std-xjtbl-heap-store",
      "xfn_o2r37_657",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_657"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{15}, int64_t{11}, "std_xjtbl_1"),
      al_list(int64_t{3}, int64_t{0}, int64_t{7}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h1-unit-xjtbl-callr",
      "xfn_o2r37_658",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_658"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "o1a2b3c4d_2_xjtbl_2"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-l2-std-xjtbl-dispatch",
      "xfn_o2r37_659",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_659"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{15}, int64_t{10}, "std_xjtbl_1"),
      al_list(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_o2r37_659"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{7}, int64_t{50}),
      al_list(int64_t{0}, "xjtd_o2r37_659"),
      al_list(int64_t{4}, int64_t{0}, int64_t{15}),
      al_list(int64_t{0}, int64_t{50}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-o2r37-l2-std-xjtbl-dispatch-meta",
      "xfn_o2r37_660",
      int64_t{0},
      true,
      sexp(sexp("xjtbl_o2r37_660", "xjta_o2r37_660", "xjtd_o2r37_660")),
      al_list(int64_t{0}, "xfn_o2r37_660"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{15}, int64_t{10}, "std_xjtbl_1"),
      al_list(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_o2r37_660"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{7}, int64_t{50}),
      al_list(int64_t{0}, "xjtd_o2r37_660"),
      al_list(int64_t{4}, int64_t{0}, int64_t{15}),
      al_list(int64_t{0}, int64_t{50}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h2-xclo-xfn-name-callr",
      "xfn_o2r37_661",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_661"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xclo:foo_xfn_1"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h2-std-xclo-xfn-name-callr",
      "xfn_o2r37_662",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_662"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "std_xclo:foo_xfn_1"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 38, suite entries 675-705 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_38() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-o2r37-h2-xclo-xstr-name-tag2",
      "xfn_o2r37_663",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r37_663"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{15}, int64_t{0}, "xclo:foo_xstr_1"),
      al_list(int64_t{11}, int64_t{0}, int64_t{2}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h2-rrip-xfn-colon-xsym",
      "xfn_o2r37_664",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r37_664"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, "xfn:foo_xsym_1"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h2-rrip-xfn-xbig",
      "xfn_o2r37_665",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r37_665"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, "xfn_foo_xbig_1"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h2-rrip-alien-xq",
      "xfn_o2r37_666",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r37_666"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, "alien_foo_xq_1"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h2-rrip-alien-bare-xq",
      "xfn_o2r37_667",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r37_667"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, "alien_xq_1"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-h2-rrip-std-xclo-xsym",
      "xfn_o2r37_668",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_o2r37_668"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{16}, int64_t{0}, "std_xclo:foo_xsym_1"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-l2-quad-sa-main-tc",
      "xfn_o2r37_669",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_669"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{7}, int64_t{30}),
      al_list(int64_t{0}, ".Ldat_o2r37_669"),
      al_list(int64_t{47}, "rt_sa_main_tc"),
      al_list(int64_t{0}, int64_t{30}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-l2-quad-value-slot",
      "xfn_o2r37_670",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_670"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{7}, int64_t{30}),
      al_list(int64_t{0}, ".Ldat_o2r37_670"),
      al_list(int64_t{47}, "xsym_0"),
      al_list(int64_t{0}, int64_t{30}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-l2-quad-acr-global",
      "xfn_o2r37_671",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_671"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{7}, int64_t{30}),
      al_list(int64_t{0}, ".Ldat_o2r37_671"),
      al_list(int64_t{47}, "acr_o2r37_global"),
      al_list(int64_t{0}, int64_t{30}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-o2r37-l2-quad-undefined-numeric",
      "xfn_o2r37_672",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_o2r37_672"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{7}, int64_t{30}),
      al_list(int64_t{0}, ".Ldat_o2r37_672"),
      al_list(int64_t{47}, int64_t{99999}),
      al_list(int64_t{0}, int64_t{30}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r16-strbuf-writable-raw-root",
      "xfn_r16w_673",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r16w_673"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{9}, "rt_w1d_strbuf_writable"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r16-in-nursery-raw-root",
      "xfn_r16w_674",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r16w_674"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{9}, "rt_w1d_in_nursery"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r16-ror64-count-64",
      "xfn_r16r_675",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r16r_675"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{183}, int64_t{0}, int64_t{64}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r16-win64-probe-op182",
      "xfn_r16r_676",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r16r_676"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{182}, int64_t{0}, int64_t{33}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w10-nhr-unsaved-r12",
      "xfn_w10_677",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w10_677"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870755}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{4}, int64_t{12}, int64_t{42}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w10-nhr-wrong-slot",
      "xfn_w10_678",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w10_678"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870800}),
      al_list(int64_t{12}, int64_t{4}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{4}, int64_t{12}, int64_t{42}),
      al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w10-nhr-dirty-r12-ret",
      "xfn_w10_679",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w10_679"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870755}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{4}, int64_t{12}, int64_t{42}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w10-nhr-dirty-r13-ret",
      "xfn_w10_680",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w10_680"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870755}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
      al_list(int64_t{4}, int64_t{13}, int64_t{99}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w10-nhr-alloc-call",
      "xfn_w10_681",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w10_681"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870755}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
      al_list(int64_t{4}, int64_t{12}, int64_t{42}),
      al_list(int64_t{9}, "rt_alloc"),
      al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-w10-nhr-user-call", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w10_682",
          int64_t{0},
          int64_t{32},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w10_682"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{1515870755}),
            al_list(int64_t{12}, int64_t{4}, int64_t{24}),
            al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
            al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
            al_list(int64_t{4}, int64_t{12}, int64_t{42}),
            al_list(int64_t{9}, "xfn_w10_alloc"),
            al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
            al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_w10_alloc",
          int64_t{1},
          int64_t{32},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w10_alloc"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{1}),
            al_list(int64_t{20}, int64_t{7}),
            al_list(int64_t{4}, int64_t{7}, int64_t{24}),
            al_list(int64_t{9}, "rt_alloc"),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-w10-nhr-trap-before-save",
      "xfn_w10_683",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w10_683"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870755}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{9}, "rt_err_type")
    ),
    xav_amir_neg(
      "air-mir-neg-s2-fence-kind-3",
      "xfn_s2_684",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_s2_684"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{186}, int64_t{3}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-s2-fence-kind-float",
      "xfn_s2_685",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_s2_685"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{186}, 1.5),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-s2-fence-extra-arg",
      "xfn_s2_686",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_s2_686"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{186}, int64_t{1}, int64_t{2}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-p1c-rmw-cmp-alu",
      "xfn_p1c_687",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_p1c_687"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{190}, int64_t{7}, int64_t{0}, int64_t{1}, int64_t{0}, int64_t{22}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-p1c-rmw-rsp-index",
      "xfn_p1c_688",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_p1c_688"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{190}, int64_t{7}, int64_t{4}, int64_t{1}, int64_t{0}, int64_t{26}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-p1c-tzcnt-arity",
      "xfn_p1c_689",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_p1c_689"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{189}, int64_t{0}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-p1c-rmw-float-alu",
      "xfn_p1c_690",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_p1c_690"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{190}, int64_t{7}, int64_t{0}, int64_t{1}, int64_t{0}, 23.5),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-t18f1-sse-sib-rsp-index",
      "xfn_t18f1_691",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_t18f1_691"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{196}, int64_t{0}, int64_t{7}, int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-t18f1-sse-sib-scale",
      "xfn_t18f1_692",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_t18f1_692"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{197}, int64_t{0}, int64_t{7}, int64_t{6}, int64_t{0}, int64_t{4}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-t18f1-sse-sib-arity",
      "xfn_t18f1_693",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_t18f1_693"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{196}, int64_t{0}, int64_t{7}, int64_t{6}, int64_t{0}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-t18f1-sse-sib-float-scale",
      "xfn_t18f1_694",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_t18f1_694"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{197}, int64_t{0}, int64_t{7}, int64_t{6}, int64_t{0}, 1.5),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-t18f1-sse-sib-handler-xmm",
      "xfn_t18f1_695",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_t18f1_695"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{208}),
      al_list(int64_t{10}, int64_t{1}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{9}),
      al_list(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{32}),
      al_list(int64_t{70}, int64_t{0}, int64_t{0}),
      al_list(int64_t{11}, int64_t{0}, int64_t{63392}),
      al_list(int64_t{22}, int64_t{2}, int64_t{0}),
      al_list(int64_t{5}, "ae", "rt_err_catch_depth"),
      al_list(int64_t{7}, int64_t{11}),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{11}, int64_t{2}, int64_t{8704}),
      al_list(int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{1}),
      al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}),
      al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}),
      al_list(int64_t{15}, int64_t{0}, int64_t{12}),
      al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{2}),
      al_list(int64_t{70}, int64_t{1}, int64_t{208}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{196}, int64_t{15}, int64_t{1}, int64_t{6}, int64_t{24}, int64_t{0}),
      al_list(int64_t{80}, int64_t{11}, int64_t{15}),
      al_list(int64_t{4}, int64_t{2}, int64_t{7}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{70}, int64_t{11}, int64_t{208}),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{0}, int64_t{8}, int64_t{6}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg(
      "air-mir-neg-t18f1-sse-sib-frame-xmm",
      "xfn_t18f1_696",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_t18f1_696"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{208}),
      al_list(int64_t{10}, int64_t{1}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{9}),
      al_list(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{32}),
      al_list(int64_t{70}, int64_t{0}, int64_t{0}),
      al_list(int64_t{11}, int64_t{0}, int64_t{63392}),
      al_list(int64_t{22}, int64_t{2}, int64_t{0}),
      al_list(int64_t{5}, "ae", "rt_err_catch_depth"),
      al_list(int64_t{7}, int64_t{11}),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{11}, int64_t{2}, int64_t{8704}),
      al_list(int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{1}),
      al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}),
      al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}),
      al_list(int64_t{15}, int64_t{0}, int64_t{12}),
      al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{2}),
      al_list(int64_t{70}, int64_t{1}, int64_t{208}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{196}, int64_t{15}, int64_t{1}, int64_t{6}, int64_t{8}, int64_t{0}),
      al_list(int64_t{80}, int64_t{10}, int64_t{15}),
      al_list(int64_t{3}, int64_t{10}, int64_t{8}, int64_t{6}),
      al_list(int64_t{70}, int64_t{11}, int64_t{208}),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{11}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{9}, "rt_type_err")
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-t18f1-sse-sib-jtbl-xmm",
      "xfn_t18f1_697",
      int64_t{0},
      true,
      sexp(sexp("xjtbl_697", "xjta_697")),
      al_list(int64_t{0}, "xfn_t18f1_697"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{15}, int64_t{10}, "xjtbl_697"),
      al_list(int64_t{196}, int64_t{0}, int64_t{10}, int64_t{1}, int64_t{0}, int64_t{0}),
      al_list(int64_t{80}, int64_t{11}, int64_t{0}),
      al_list(int64_t{4}, int64_t{10}, int64_t{7}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{10}, int64_t{1}, int64_t{1}),
      al_list(int64_t{5}, "ae", "rt_type_err"),
      al_list(int64_t{15}, int64_t{10}, "xjtbl_697"),
      al_list(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_697"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Group 39 of fault-injected AIR/MIR negative tests (R16 decoded-fixnum provenance).
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_39() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-r16-dec-nfx-src",
      "xfn_r16d_691",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r16d_691"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{10}, int64_t{7}),
      al_list(int64_t{36}, int64_t{10}, int64_t{3}),
      al_list(int64_t{1}, int64_t{7}, int64_t{10}),
      al_list(int64_t{37}, int64_t{7}, int64_t{6}),
      al_list(int64_t{1}, int64_t{3}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r16-dec-overwritten",
      "xfn_r16d_692",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r16d_692"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{36}, int64_t{10}, int64_t{3}),
      al_list(int64_t{1}, int64_t{7}, int64_t{10}),
      al_list(int64_t{11}, int64_t{7}, int64_t{1}),
      al_list(int64_t{37}, int64_t{7}, int64_t{6}),
      al_list(int64_t{1}, int64_t{3}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r16-dec-times-dec",
      "xfn_r16d_693",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r16d_693"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{36}, int64_t{10}, int64_t{3}),
      al_list(int64_t{1}, int64_t{7}, int64_t{10}),
      al_list(int64_t{37}, int64_t{7}, int64_t{10}),
      al_list(int64_t{1}, int64_t{3}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 40 (W7-4 x86-64 closure CFI: forged indirect targets, closures and laundering channels).
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_40() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-w7-jmpr-const",
      "xfn_w7c_1",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_1"),
      al_list(int64_t{4}, int64_t{11}, int64_t{4198400}),
      al_list(int64_t{60}, int64_t{11})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-callr-const",
      "xfn_w7c_2",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_2"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{11}, int64_t{4198400}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-callclo-const",
      "xfn_w7c_3",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_3"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4198404}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{9}, "rt_call_clo"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-tail-callclo-const",
      "xfn_w7c_4",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_4"),
      al_list(int64_t{4}, int64_t{7}, int64_t{4198404}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{7}, "rt_call_clo")
    ),
    xav_amir_neg(
      "air-mir-neg-w7-tailguard-const",
      "xfn_w7c_5",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_5"),
      al_list(int64_t{4}, int64_t{11}, int64_t{4198400}),
      al_list(int64_t{7}, "rt_tail_guard")
    ),
    xav_amir_neg(
      "air-mir-neg-w7-allocclo-const",
      "xfn_w7c_6",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_6"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4198400}),
      al_list(int64_t{4}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{1}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{9}, "rt_alloc_clo"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-entry-heap-launder",
      "xfn_w7c_7",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_7"),
      al_list(int64_t{15}, int64_t{11}, "xfn_w7c_7"),
      al_list(int64_t{3}, int64_t{12}, int64_t{0}, int64_t{11}),
      al_list(int64_t{2}, int64_t{11}, int64_t{12}, int64_t{0}),
      al_list(int64_t{11}, int64_t{11}, int64_t{5}),
      al_list(int64_t{60}, int64_t{11})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-funcall-argv0-alu",
      "xfn_w7c_8",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_w7c_8"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{11}, int64_t{7}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{4}, int64_t{7}, int64_t{1}),
      al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{9}, "rt_b_funcall"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-inline-fake-closure",
      "xfn_w7c_9",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_9"),
      al_list(int64_t{15}, int64_t{11}, "xfn_w7c_9"),
      al_list(int64_t{14}, int64_t{0}, int64_t{12}, int64_t{4}),
      al_list(int64_t{14}, int64_t{2}, int64_t{12}, int64_t{16}),
      al_list(int64_t{22}, int64_t{2}, int64_t{13}),
      al_list(int64_t{5}, "a", ".Lw7x"),
      al_list(int64_t{11}, int64_t{12}, int64_t{16}),
      al_list(int64_t{3}, int64_t{0}, int64_t{4}, int64_t{11}),
      al_list(int64_t{14}, int64_t{1}, int64_t{0}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{2}, int64_t{11}, int64_t{0}, int64_t{4}),
      al_list(int64_t{1}, int64_t{10}, int64_t{0}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-param-offset-closure",
      "xfn_w7c_10",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_10"),
      al_list(int64_t{23}, int64_t{7}, int64_t{6}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-env-not-guarded",
      "xfn_w7c_11",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_11"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{4}, int64_t{10}, int64_t{4198404}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-arity-word-target",
      "xfn_w7c_12",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_12"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{12}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-guard-then-clobber",
      "xfn_w7c_13",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_13"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{11}, int64_t{7}, int64_t{8}),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-codeword-across-call",
      "xfn_w7c_14",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_14"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-tag4-const-guard",
      "xfn_w7c_15",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_15"),
      al_list(int64_t{4}, int64_t{7}, int64_t{4198404}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-static-bytes-closure",
      "xfn_w7c_16",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_16"),
      al_list(int64_t{15}, int64_t{6}, "xstr_w7c_16"),
      al_list(int64_t{11}, int64_t{6}, int64_t{2}),
      al_list(int64_t{2}, int64_t{7}, int64_t{6}, int64_t{14}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-static-closure-offset",
      "xfn_w7c_17",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_17"),
      al_list(int64_t{15}, int64_t{7}, "xclo_w7c_17"),
      al_list(int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{11}, int64_t{7}, int64_t{64}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-frame-slot-launder",
      "xfn_w7c_18",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_w7c_18"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{11}, int64_t{7}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{2}, int64_t{6}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{2}, int64_t{11}, int64_t{6}, int64_t{4}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-push-pop-launder",
      "xfn_w7c_19",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_19"),
      al_list(int64_t{11}, int64_t{7}, int64_t{8}),
      al_list(int64_t{18}, int64_t{7}),
      al_list(int64_t{19}, int64_t{6}),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{2}, int64_t{11}, int64_t{6}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-tc-word-launder",
      "xfn_w7c_20",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_20"),
      al_list(int64_t{11}, int64_t{7}, int64_t{8}),
      al_list(int64_t{71}, int64_t{512}, int64_t{7}),
      al_list(int64_t{70}, int64_t{6}, int64_t{512}),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{2}, int64_t{11}, int64_t{6}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-xmm-launder",
      "xfn_w7c_21",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_21"),
      al_list(int64_t{11}, int64_t{7}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{7}),
      al_list(int64_t{80}, int64_t{6}, int64_t{0}),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{2}, int64_t{11}, int64_t{6}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-cmov-forged",
      "xfn_w7c_22",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_22"),
      al_list(int64_t{4}, int64_t{0}, int64_t{4198404}),
      al_list(int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{76}, "e", int64_t{7}, int64_t{0}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-merge-forged",
      "xfn_w7c_23",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_23"),
      al_list(int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lw7a"),
      al_list(int64_t{11}, int64_t{7}, int64_t{8}),
      al_list(int64_t{0}, ".Lw7a"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-slot-guard-then-store",
      "xfn_w7c_24",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_w7c_24"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{31}, int64_t{11}, int64_t{7}),
      al_list(int64_t{10}, int64_t{11}, int64_t{4}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{11}, int64_t{6}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{6}),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-slot-guard-forged",
      "xfn_w7c_25",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_w7c_25"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{11}, int64_t{7}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{31}, int64_t{11}, int64_t{7}),
      al_list(int64_t{10}, int64_t{11}, int64_t{4}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-apply-argv0-alu",
      "xfn_w7c_26",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_w7c_26"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{11}, int64_t{7}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{4}, int64_t{7}, int64_t{1}),
      al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{9}, "rt_b_apply"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-callr-funcall-label",
      "xfn_w7c_27",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_27"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "rt_b_funcall"),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-tailguard-apply-label",
      "xfn_w7c_28",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_28"),
      al_list(int64_t{15}, int64_t{11}, "rt_b_apply"),
      al_list(int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{7}, "rt_tail_guard")
    ),
    xav_amir_neg(
      "air-mir-neg-w7-tailguard-env-forged",
      "xfn_w7c_29",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_29"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{4}, int64_t{10}, int64_t{7}),
      al_list(int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{7}, "rt_tail_guard"),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-callr-tc-word",
      "xfn_w7c_30",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_30"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-abs-const-load",
      "xfn_w7c_47",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_47"),
      al_list(int64_t{4}, int64_t{0}, int64_t{4198400}),
      al_list(int64_t{2}, int64_t{7}, int64_t{0}, int64_t{0}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw7x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw7x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-xatry-forged-thunk",
      "xfn_w7c_48",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_48"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4198404}),
      al_list(int64_t{9}, "rt_b_xa_try"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-mapfold-forged-fn",
      "xfn_w7c_49",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_49"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{11}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{4}, int64_t{2}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_map_fold"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-pfold-forged-combine",
      "xfn_w7c_50",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_50"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{4198404}),
      al_list(int64_t{4}, int64_t{2}, int64_t{7}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_pfold"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 41 (W7-4 x86-64 sandbox fuel integrity: only the compiler fuel tick may write gs:[328]).
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_41() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-w7-fuel-imm-reset",
      "xfn_w7c_31",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_31"),
      al_list(int64_t{150}, int64_t{328}, int64_t{1000000}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-const-reset",
      "xfn_w7c_32",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_32"),
      al_list(int64_t{4}, int64_t{11}, int64_t{1000000}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-tcb-store",
      "xfn_w7c_33",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_33"),
      al_list(int64_t{70}, int64_t{11}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{1000000}),
      al_list(int64_t{3}, int64_t{11}, int64_t{328}, int64_t{1}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-tcb-xadd",
      "xfn_w7c_34",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_34"),
      al_list(int64_t{70}, int64_t{11}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{1000000}),
      al_list(int64_t{72}, int64_t{11}, int64_t{328}, int64_t{1}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-tcb-xchg",
      "xfn_w7c_35",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_35"),
      al_list(int64_t{70}, int64_t{11}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{1000000}),
      al_list(int64_t{73}, int64_t{11}, int64_t{328}, int64_t{1}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-tcb-byte",
      "xfn_w7c_36",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_36"),
      al_list(int64_t{70}, int64_t{11}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{127}),
      al_list(int64_t{39}, int64_t{11}, int64_t{335}, int64_t{1}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-tcb-imm",
      "xfn_w7c_37",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_37"),
      al_list(int64_t{70}, int64_t{11}, int64_t{0}),
      al_list(int64_t{142}, int64_t{11}, int64_t{328}, int64_t{1000000}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-increment",
      "xfn_w7c_38",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_38"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{11}, int64_t{11}, int64_t{1000}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-noop-store",
      "xfn_w7c_39",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_39"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-stale-across-call",
      "xfn_w7c_40",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_40"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{70}, int64_t{3}, int64_t{328}),
      al_list(int64_t{12}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_val_to_raw_i64"),
      al_list(int64_t{71}, int64_t{328}, int64_t{3}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-two-copies",
      "xfn_w7c_41",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_41"),
      al_list(int64_t{70}, int64_t{1}, int64_t{328}),
      al_list(int64_t{70}, int64_t{2}, int64_t{328}),
      al_list(int64_t{12}, int64_t{1}, int64_t{100}),
      al_list(int64_t{71}, int64_t{328}, int64_t{1}),
      al_list(int64_t{5}, "l", "rt_sandbox_fuel_err"),
      al_list(int64_t{12}, int64_t{2}, int64_t{1}),
      al_list(int64_t{71}, int64_t{328}, int64_t{2}),
      al_list(int64_t{5}, "l", "rt_sandbox_fuel_err"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-sub-zero",
      "xfn_w7c_42",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_42"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{12}, int64_t{11}, int64_t{0}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-sub-negative",
      "xfn_w7c_43",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_43"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{12}, int64_t{11}, int64_t{-5}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-sub-reg",
      "xfn_w7c_44",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_44"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{4}, int64_t{1}, int64_t{-1000}),
      al_list(int64_t{24}, int64_t{11}, int64_t{1}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-merge-forged",
      "xfn_w7c_45",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_45"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{10}, int64_t{7}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lw7a"),
      al_list(int64_t{4}, int64_t{11}, int64_t{99999}),
      al_list(int64_t{0}, ".Lw7a"),
      al_list(int64_t{12}, int64_t{11}, int64_t{1}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{5}, "l", "rt_sandbox_fuel_err"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-lea-dec",
      "xfn_w7c_46",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_46"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{-1}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-fd-loop-wrap",
      "xfn_w7c_55",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_55"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{0}, ".Lw7l"),
      al_list(int64_t{12}, int64_t{11}, int64_t{2147483647}),
      al_list(int64_t{10}, int64_t{7}, int64_t{0}),
      al_list(int64_t{5}, "ne", ".Lw7l"),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{5}, "l", "rt_sandbox_fuel_err"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-double-sub",
      "xfn_w7c_56",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_56"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{12}, int64_t{11}, int64_t{2147483647}),
      al_list(int64_t{12}, int64_t{11}, int64_t{2147483647}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{5}, "l", "rt_sandbox_fuel_err"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-store-no-trap",
      "xfn_w7c_57",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_57"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{12}, int64_t{11}, int64_t{2147483647}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-trap-flags-clobbered",
      "xfn_w7c_58",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_58"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{12}, int64_t{11}, int64_t{1}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{11}, int64_t{1}, int64_t{0}),
      al_list(int64_t{5}, "l", "rt_sandbox_fuel_err"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-trap-bogus-label",
      "xfn_w7c_59",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_59"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{12}, int64_t{11}, int64_t{1}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{5}, "l", ".Lw7n"),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lw7n"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-sub-not-adjacent",
      "xfn_w7c_60",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_60"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{12}, int64_t{11}, int64_t{1}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{5}, "l", "rt_sandbox_fuel_err"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w7-fuel-trap-not-jl",
      "xfn_w7c_61",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w7c_61"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{12}, int64_t{11}, int64_t{1}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{5}, "le", "rt_sandbox_fuel_err"),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 42 (W7-4 x86-64 closure environments and catch deliveries: a closure body is entered only with a guarded closure in r10).
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_42() {
  return std::vector<AlVal>{
    al_cons("air-mir-neg-w7-env-direct-tail", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w7c_51",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w7c_51"),
            al_list(int64_t{4}, int64_t{10}, int64_t{4198400}),
            al_list(int64_t{7}, "xfn_lam_w7c51")
          )
        ),
        al_list(
          "xfn_lam_w7c51",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_w7c51"),
            al_list(int64_t{2}, int64_t{7}, int64_t{10}, int64_t{36}),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw7e"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw7e"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w7-env-direct-call", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w7c_52",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w7c_52"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{11}, int64_t{10}, int64_t{64}),
            al_list(int64_t{9}, "xfn_lam_w7c52"),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_w7c52",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_w7c52"),
            al_list(int64_t{2}, int64_t{7}, int64_t{10}, int64_t{36}),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw7e"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw7e"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w7-env-tailguard-entry", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w7c_53",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w7c_53"),
            al_list(int64_t{4}, int64_t{10}, int64_t{4198400}),
            al_list(int64_t{15}, int64_t{11}, "xfn_lam_w7c53"),
            al_list(int64_t{4}, int64_t{0}, int64_t{1}),
            al_list(int64_t{7}, "rt_tail_guard")
          )
        ),
        al_list(
          "xfn_lam_w7c53",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_w7c53"),
            al_list(int64_t{2}, int64_t{7}, int64_t{10}, int64_t{36}),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw7e"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw7e"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w7-env-callr-entry", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w7c_54",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w7c_54"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{4}, int64_t{10}, int64_t{4198400}),
            al_list(int64_t{15}, int64_t{11}, "xfn_lam_w7c54"),
            al_list(int64_t{59}, int64_t{11}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_w7c54",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_w7c54"),
            al_list(int64_t{2}, int64_t{7}, int64_t{10}, int64_t{36}),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw7e"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw7e"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w7-unwind-call-forged", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w7c_62",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w7c_62"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{70}, int64_t{1}, int64_t{208}),
            al_list(int64_t{10}, int64_t{1}, int64_t{0}),
            al_list(int64_t{5}, "e", int64_t{9}),
            al_list(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{32}),
            al_list(int64_t{70}, int64_t{0}, int64_t{0}),
            al_list(int64_t{11}, int64_t{0}, int64_t{63392}),
            al_list(int64_t{22}, int64_t{2}, int64_t{0}),
            al_list(int64_t{5}, "ae", "rt_err_catch_depth"),
            al_list(int64_t{7}, int64_t{11}),
            al_list(int64_t{0}, int64_t{9}),
            al_list(int64_t{70}, int64_t{2}, int64_t{0}),
            al_list(int64_t{11}, int64_t{2}, int64_t{8704}),
            al_list(int64_t{0}, int64_t{11}),
            al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{1}),
            al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}),
            al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}),
            al_list(int64_t{15}, int64_t{0}, int64_t{12}),
            al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}),
            al_list(int64_t{71}, int64_t{208}, int64_t{2}),
            al_list(int64_t{23}, int64_t{7}, int64_t{6}),
            al_list(int64_t{9}, "rt_unwind_return"),
            al_list(int64_t{0}, int64_t{12}),
            al_list(int64_t{14}, int64_t{11}, int64_t{0}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw7h"),
            al_list(int64_t{4}, int64_t{1}, int64_t{0}),
            al_list(int64_t{4}, int64_t{2}, int64_t{0}),
            al_list(int64_t{4}, int64_t{9}, int64_t{0}),
            al_list(int64_t{1}, int64_t{10}, int64_t{0}),
            al_list(int64_t{2}, int64_t{11}, int64_t{0}, int64_t{4}),
            al_list(int64_t{59}, int64_t{11}),
            al_list(int64_t{0}, ".Lw7h"),
            al_list(int64_t{9}, "rt_type_err")
          )
        )
      )
    )),
  };
}

/// Negative suite group 43 (W8-1 x86-64 closure provenance and root entrypoints): an indirect closure transfer passes
/// the very closure its code word came from as the environment r10, a root entrypoint never reads r10, and a cold fuel
/// trap stub only calls or jumps to rt_sandbox_fuel_err.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_43() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-w8-mixed-jmpr",
      "xfn_w8c_1",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_1"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw8x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w8-mixed-callr",
      "xfn_w8c_2",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_2"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, ".Lw8x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w8-mixed-tailguard",
      "xfn_w8c_3",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_3"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{7}, "rt_tail_guard"),
      al_list(int64_t{0}, ".Lw8x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w8-env-swap-after-load",
      "xfn_w8c_4",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_4"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw8x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w8-stale-env-copy",
      "xfn_w8c_5",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_5"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{10}),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{2}, int64_t{11}, int64_t{1}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw8x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w8-cmov-env",
      "xfn_w8c_6",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_6"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{10}, int64_t{2}, int64_t{0}),
      al_list(int64_t{76}, "e", int64_t{10}, int64_t{6}),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw8x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w8-merge-env",
      "xfn_w8c_7",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_7"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{10}, int64_t{2}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lw8a"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{7}, ".Lw8b"),
      al_list(int64_t{0}, ".Lw8a"),
      al_list(int64_t{1}, int64_t{10}, int64_t{6}),
      al_list(int64_t{0}, ".Lw8b"),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw8x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w8-pop-env",
      "xfn_w8c_8",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_8"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{18}, int64_t{6}),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{19}, int64_t{10}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw8x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w8-lea-env",
      "xfn_w8c_9",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_9"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{14}, int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw8x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w8-root-reads-r10",
      "xfn_w8c_10",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_10"),
      al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-w8-root-forward", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w8c_11",
          int64_t{0},
          int64_t{80},
          true,
          al_list(al_list(int64_t{0}, "xfn_w8c_11"), al_list(int64_t{7}, "xfn_lam_w8c11"))
        ),
        al_list(
          "xfn_lam_w8c11",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_w8c11"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w8-root-top-init", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn___air_top_init",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn___air_top_init"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_w8c_12",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w8c_12"),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw8x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{7}, "xfn___air_top_init"),
            al_list(int64_t{0}, ".Lw8x"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-w8-root-callr-own-env",
      "xfn_w8c_13",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_13"),
      al_list(int64_t{1}, int64_t{7}, int64_t{10}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw8x"),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw8x"),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w8-fuel-stub-branch-back",
      "xfn_w8c_14",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_14"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{0}, ".Lw8l"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{12}, int64_t{11}, int64_t{1}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{5}, "l", ".Lsbf_w8"),
      al_list(int64_t{11}, int64_t{1}, int64_t{8}),
      al_list(int64_t{10}, int64_t{1}, int64_t{80}),
      al_list(int64_t{5}, "l", ".Lw8l"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lsbf_w8"),
      al_list(int64_t{7}, ".Lw8l")
    ),
    xav_amir_neg(
      "air-mir-neg-w8-fuel-stub-jcc-back",
      "xfn_w8c_15",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_15"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{0}, ".Lw8l"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{12}, int64_t{11}, int64_t{1}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{5}, "l", ".Lsbf_w8"),
      al_list(int64_t{11}, int64_t{1}, int64_t{8}),
      al_list(int64_t{10}, int64_t{1}, int64_t{80}),
      al_list(int64_t{5}, "l", ".Lw8l"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lsbf_w8"),
      al_list(int64_t{5}, "ne", ".Lw8l"),
      al_list(int64_t{9}, "rt_sandbox_fuel_err"),
      al_list(int64_t{75})
    ),
    xav_amir_neg(
      "air-mir-neg-w8-fuel-stub-label-chain",
      "xfn_w8c_16",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w8c_16"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{0}, ".Lw8l"),
      al_list(int64_t{70}, int64_t{11}, int64_t{328}),
      al_list(int64_t{12}, int64_t{11}, int64_t{1}),
      al_list(int64_t{71}, int64_t{328}, int64_t{11}),
      al_list(int64_t{5}, "l", ".Lsbf_w8"),
      al_list(int64_t{11}, int64_t{1}, int64_t{8}),
      al_list(int64_t{10}, int64_t{1}, int64_t{80}),
      al_list(int64_t{5}, "l", ".Lw8l"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lsbf_w8"),
      al_list(int64_t{0}, ".Lsbf2_w8"),
      al_list(int64_t{7}, ".Lw8l")
    ),
  };
}

/// Negative suite group 44 (W8-1 review R2): a self-recursive r10 reader is a CFI sink of its own, environment readers
/// need a verified producer (no dead lambda stub, reader-only cycle or named program entry), and malformed jump-table
/// metadata is still refused by the fused pre-pass.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_44() {
  return std::vector<AlVal>{
    al_cons("air-mir-neg-w8-self-recursive-env", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w8c_17",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w8c_17"),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw8x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw8x"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_w8c_17f",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w8c_17f"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{10}, int64_t{0}, int64_t{0}),
            al_list(int64_t{5}, "e", ".Lw8q"),
            al_list(int64_t{4}, int64_t{10}, int64_t{4198400}),
            al_list(int64_t{7}, "xfn_w8c_17f"),
            al_list(int64_t{0}, ".Lw8q"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w8-self-call-env", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w8c_23",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w8c_23"),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw8x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw8x"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_w8c_23f",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w8c_23f"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{10}, int64_t{0}, int64_t{0}),
            al_list(int64_t{5}, "e", ".Lw8q"),
            al_list(int64_t{4}, int64_t{10}, int64_t{4198400}),
            al_list(int64_t{9}, "xfn_w8c_23f"),
            al_list(int64_t{0}, ".Lw8q"),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w8-dead-lambda-stub", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w8c_18",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w8c_18"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_w8c18",
          int64_t{0},
          int64_t{80},
          true,
          al_list(al_list(int64_t{0}, "xfn_lam_w8c18"), al_list(int64_t{7}, "xfn_w8c_18"))
        )
      )
    )),
    al_cons("air-mir-neg-w8-mutual-recursion", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w8c_19a",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w8c_19a"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{15}, int64_t{1}, "xfn_w8c_19b"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_w8c_19b",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w8c_19b"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{15}, int64_t{1}, "xfn_w8c_19a"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w8-top-in-cycle", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn___air_top_init",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn___air_top_init"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{15}, int64_t{1}, "xfn_w8c_20b"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_w8c_20b",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w8c_20b"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{15}, int64_t{1}, "xfn___air_top_init"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_w8c_20",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w8c_20"),
            al_list(int64_t{15}, int64_t{0}, "xfn_w8c_20b"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w8-jtbls-not-list", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w8c_21",
          int64_t{0},
          int64_t{80},
          true,
          al_list(al_list(int64_t{0}, "xfn_w8c_21"), al_list(int64_t{21})),
          int64_t{5}
        )
      )
    )),
    al_cons("air-mir-neg-w8-jtbls-bad-entry", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w8c_22",
          int64_t{0},
          int64_t{80},
          true,
          al_list(al_list(int64_t{0}, "xfn_w8c_22"), al_list(int64_t{21})),
          al_list(al_list(int64_t{1}, int64_t{2}), al_list("xjtbl_w8", int64_t{3}))
        )
      )
    )),
  };
}

/// Negative suite group 45 (tail-call result typing: a raw `f64` or empty return cannot take the result of a
/// ret-guarded or tagged-val tail call, and direct and module-defined tailcall.rt callees must return the caller's types).
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_45() {
  return std::vector<AlVal>{
    al_cons("air-neg-tcclo-guard-raw-f64-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("f64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
          sexp(
            al_sym("tailcall.clo"),
            al_sym("c"),
            al_sym("x"),
            sexp(al_sym("attr"), al_sym("ret-guard"), "f64"),
            sexp(al_sym("attr"), al_sym("pure"), true)
          )
        )
      )
    )),
    al_cons("air-neg-tcclo-raw-f64-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("f64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
          sexp(
            al_sym("tailcall.clo"),
            al_sym("c"),
            al_sym("x"),
            sexp(al_sym("attr"), al_sym("pure"), true)
          )
        )
      )
    )),
    al_cons("air-neg-tcrt-funcall-raw-f64-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("f64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
          sexp(
            al_sym("tailcall.rt"),
            sexp(al_sym("sym"), al_sym("rt_b_funcall")),
            al_sym("c"),
            al_sym("x")
          )
        )
      )
    )),
    al_cons("air-neg-tcrt-apply-guard-raw-f64-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("f64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
          sexp(
            al_sym("tailcall.rt"),
            sexp(al_sym("sym"), al_sym("rt_b_apply")),
            al_sym("c"),
            al_sym("x"),
            sexp(al_sym("attr"), al_sym("ret-guard"), "f64")
          )
        )
      )
    )),
    al_cons("air-neg-tc-val-callee-raw-f64-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("g"),
        sexp(sexp(al_sym("y"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("y"), al_sym("val"))),
          sexp(al_sym("ret"), al_sym("y"))
        )
      ),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("f64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val"))),
          sexp(al_sym("tailcall"), sexp(al_sym("sym"), al_sym("g")), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-tc-raw-f64-callee-val-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("g"),
        sexp(sexp(al_sym("y"), al_sym("f64"))),
        al_sym("->"),
        sexp(al_sym("f64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("y"), al_sym("f64"))),
          sexp(al_sym("ret"), al_sym("y"))
        )
      ),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("f64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("f64"))),
          sexp(al_sym("tailcall"), sexp(al_sym("sym"), al_sym("g")), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-tcrt-module-raw-f64-callee-val-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("rt_raw_f64"),
        sexp(sexp(al_sym("y"), al_sym("f64"))),
        al_sym("->"),
        sexp(al_sym("f64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("y"), al_sym("f64"))),
          sexp(al_sym("ret"), al_sym("y"))
        )
      ),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("f64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("f64"))),
          sexp(al_sym("tailcall.rt"), sexp(al_sym("sym"), al_sym("rt_raw_f64")), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-tcrt-module-raw-i64-callee-f64-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("rt_raw_i64"),
        sexp(sexp(al_sym("y"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("y"), al_sym("i64"))),
          sexp(al_sym("ret"), al_sym("y"))
        )
      ),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("f64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          sexp(al_sym("tailcall.rt"), sexp(al_sym("sym"), al_sym("rt_raw_i64")), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-tcrt-module-val2-callee-val-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("rt_val2"),
        sexp(sexp(al_sym("y"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val"), al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("y"), al_sym("val"))),
          sexp(al_sym("ret"), al_sym("y"), al_sym("y"))
        )
      ),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val"))),
          sexp(al_sym("tailcall.rt"), sexp(al_sym("sym"), al_sym("rt_val2")), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-tcclo-void-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        nullptr,
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
          sexp(
            al_sym("tailcall.clo"),
            al_sym("c"),
            al_sym("x"),
            sexp(al_sym("attr"), al_sym("pure"), true)
          )
        )
      )
    )),
    al_cons("air-neg-tcrt-funcall-void-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        nullptr,
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
          sexp(
            al_sym("tailcall.rt"),
            sexp(al_sym("sym"), al_sym("rt_b_funcall")),
            al_sym("c"),
            al_sym("x")
          )
        )
      )
    )),
  };
}

/// Fail-closed MIR negative tests for u64 raw-return R1 separation and tagged-val argument provenance.
// local
[[nodiscard]] AlVal xav_air_neg_u64_cases() {
  return al_list(
    xav_amir_neg(
      "air-mir-neg-u64-unbox-raw-root",
      "xfn_u64w_674b",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_u64w_674b"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{9}, "rt_w1d_val_to_low_u64"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-u64-raw-to-val-arg",
      "xfn_u64w_674c",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_u64w_674c"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "rt_w1d_val_to_low_u64"),
      al_list(int64_t{1}, int64_t{7}, int64_t{0}),
      al_list(int64_t{9}, "rt_w1d_val_to_low_u64"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )
  );
}

/// Fail-closed MIR negative tests for rep movs, syscall rcx/r11 clobbers, mul/imul high rdx, CFI abs-imm stores, and lea amask tag bounds.
// local
[[nodiscard]] AlVal xav_air_neg_soundness_cases() {
  return al_list(
    xav_amir_neg(
      "air-mir-neg-rep-movsb-rsi-root",
      "xfn_snd_01",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_snd_01"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{6}, int64_t{4096}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8192}),
      al_list(int64_t{4}, int64_t{1}, int64_t{1}),
      al_list(int64_t{54}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{6}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-rep-movsq-rdi-root",
      "xfn_snd_02",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_snd_02"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{6}, int64_t{4096}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8192}),
      al_list(int64_t{4}, int64_t{1}, int64_t{1}),
      al_list(int64_t{55}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-syscall-rcx-root",
      "xfn_snd_03",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_snd_03"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{0}, int64_t{39}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{53}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{1}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-syscall-r11-root",
      "xfn_snd_04",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_snd_04"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{0}, int64_t{39}),
      al_list(int64_t{4}, int64_t{11}, int64_t{0}),
      al_list(int64_t{53}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-mul-r-rdx-root",
      "xfn_snd_05",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_snd_05"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{0}, int64_t{2305843009213693952LL}),
      al_list(int64_t{4}, int64_t{1}, int64_t{8}),
      al_list(int64_t{63}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{2}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-imul-r-rdx-root",
      "xfn_snd_06",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_snd_06"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{0}, int64_t{2305843009213693952LL}),
      al_list(int64_t{4}, int64_t{1}, int64_t{8}),
      al_list(int64_t{64}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{2}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-cfi-mi64-abs-imm",
      "xfn_snd_07",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_snd_07"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{4194304}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{0}),
      al_list(int64_t{1}, int64_t{11}, int64_t{1}),
      al_list(int64_t{31}, int64_t{11}, int64_t{7}),
      al_list(int64_t{10}, int64_t{11}, int64_t{4}),
      al_list(int64_t{5}, "ne", int64_t{1}),
      al_list(int64_t{1}, int64_t{10}, int64_t{1}),
      al_list(int64_t{2}, int64_t{11}, int64_t{1}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-cfi-gsi64-abs-imm",
      "xfn_snd_08",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_snd_08"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{150}, int64_t{512}, int64_t{4194304}),
      al_list(int64_t{70}, int64_t{0}, int64_t{512}),
      al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{0}),
      al_list(int64_t{1}, int64_t{11}, int64_t{1}),
      al_list(int64_t{31}, int64_t{11}, int64_t{7}),
      al_list(int64_t{10}, int64_t{11}, int64_t{4}),
      al_list(int64_t{5}, "ne", int64_t{1}),
      al_list(int64_t{1}, int64_t{10}, int64_t{1}),
      al_list(int64_t{2}, int64_t{11}, int64_t{1}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-lea-amask-tag7",
      "xfn_snd_09",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_snd_09"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{4}, int64_t{7}, int64_t{16}),
      al_list(int64_t{9}, "rt_alloc"),
      al_list(int64_t{14}, int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{1}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-lea-amask-neg1",
      "xfn_snd_10",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_snd_10"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{4}, int64_t{7}, int64_t{16}),
      al_list(int64_t{9}, "rt_alloc"),
      al_list(int64_t{14}, int64_t{1}, int64_t{0}, int64_t{-1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{1}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-guard-or-killed-slot",
      "xfn_snd_11",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_snd_11"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{2}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-64}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{6}),
      al_list(int64_t{1}, int64_t{0}, int64_t{2}),
      al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-64}),
      al_list(int64_t{25}, int64_t{0}, int64_t{11}),
      al_list(int64_t{13}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-64}),
      al_list(int64_t{24}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-fxret-nonfx-branch", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_snd_12_cal",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_snd_12_cal"),
            al_list(int64_t{10}, int64_t{7}, int64_t{0}),
            al_list(int64_t{5}, "e", int64_t{1}),
            al_list(int64_t{163}, int64_t{0}, int64_t{0}),
            al_list(int64_t{21}),
            al_list(int64_t{0}, int64_t{1}),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_snd_12",
          int64_t{2},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_snd_12"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{2}),
            al_list(int64_t{18}, int64_t{3}),
            al_list(int64_t{20}, int64_t{7}),
            al_list(int64_t{12}, int64_t{4}, int64_t{32}),
            al_list(int64_t{4}, int64_t{7}, int64_t{7}),
            al_list(int64_t{4}, int64_t{6}, int64_t{7}),
            al_list(int64_t{9}, "xfn_snd_12_cal"),
            al_list(int64_t{4}, int64_t{1}, int64_t{3}),
            al_list(int64_t{37}, int64_t{1}, int64_t{0}),
            al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
            al_list(int64_t{4}, int64_t{7}, int64_t{7}),
            al_list(int64_t{4}, int64_t{6}, int64_t{7}),
            al_list(int64_t{9}, "rt_b_cons"),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-fxret-nonfx-tail", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_snd_13_cal",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_snd_13_cal"),
            al_list(int64_t{10}, int64_t{7}, int64_t{0}),
            al_list(int64_t{5}, "e", int64_t{1}),
            al_list(int64_t{163}, int64_t{0}, int64_t{0}),
            al_list(int64_t{21}),
            al_list(int64_t{0}, int64_t{1}),
            al_list(int64_t{4}, int64_t{7}, int64_t{7}),
            al_list(int64_t{4}, int64_t{6}, int64_t{7}),
            al_list(int64_t{7}, "rt_b_cons")
          )
        ),
        al_list(
          "xfn_snd_13",
          int64_t{2},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_snd_13"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{2}),
            al_list(int64_t{18}, int64_t{3}),
            al_list(int64_t{20}, int64_t{7}),
            al_list(int64_t{12}, int64_t{4}, int64_t{32}),
            al_list(int64_t{4}, int64_t{7}, int64_t{7}),
            al_list(int64_t{4}, int64_t{6}, int64_t{7}),
            al_list(int64_t{9}, "xfn_snd_13_cal"),
            al_list(int64_t{4}, int64_t{1}, int64_t{3}),
            al_list(int64_t{37}, int64_t{1}, int64_t{0}),
            al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
            al_list(int64_t{4}, int64_t{7}, int64_t{7}),
            al_list(int64_t{4}, int64_t{6}, int64_t{7}),
            al_list(int64_t{9}, "rt_b_cons"),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-wrs-lrip",
      "xfn_snd_14",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_snd_14"),
      al_list(int64_t{15}, int64_t{11}, "rt_x64_wr_slow"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-and7-gap-clobber",
      "xfn_snd_15",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_snd_15"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{32}),
      al_list(int64_t{1}, int64_t{0}, int64_t{6}),
      al_list(int64_t{31}, int64_t{0}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{3}),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )
  );
}

/// Fail-closed AIR negative tests for `v.pack` and `v.packh` destination/type/lane typing rules.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_vpack_cases() {
  return std::vector<AlVal>{
    al_cons("air-neg-vpackh-wide4-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(
          sexp(al_sym("a"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
          sexp(al_sym("b"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
        ),
        al_sym("->"),
        sexp(sexp(al_sym("vec"), al_sym("f64"), int64_t{4})),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(
            sexp(al_sym("a"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
            sexp(al_sym("b"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4})),
            sexp(
              al_sym("v.packh"),
              sexp(al_sym("type"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4})),
              al_sym("a"),
              al_sym("b")
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-vpackh-scalar-ops", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("a"), al_sym("f64")), sexp(al_sym("b"), al_sym("f64"))),
        al_sym("->"),
        sexp(sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("a"), al_sym("f64")), sexp(al_sym("b"), al_sym("f64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
            sexp(
              al_sym("v.packh"),
              sexp(al_sym("type"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
              al_sym("a"),
              al_sym("b")
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-vpack-wide4-scalar-ops", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("a"), al_sym("f64")), sexp(al_sym("b"), al_sym("f64"))),
        al_sym("->"),
        sexp(sexp(al_sym("vec"), al_sym("f64"), int64_t{4})),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("a"), al_sym("f64")), sexp(al_sym("b"), al_sym("f64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4})),
            sexp(
              al_sym("v.pack"),
              sexp(al_sym("type"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4})),
              al_sym("a"),
              al_sym("b")
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-vpack-mixed-lanes", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(
          sexp(al_sym("a"), al_sym("f64")),
          sexp(al_sym("b"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
        ),
        al_sym("->"),
        sexp(sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(
            sexp(al_sym("a"), al_sym("f64")),
            sexp(al_sym("b"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
            sexp(
              al_sym("v.pack"),
              sexp(al_sym("type"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
              al_sym("a"),
              al_sym("b")
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-vpack-dst-mty-mismatch", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(
          sexp(al_sym("a"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
          sexp(al_sym("b"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
        ),
        al_sym("->"),
        sexp(sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(
            sexp(al_sym("a"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
            sexp(al_sym("b"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
            sexp(
              al_sym("v.pack"),
              sexp(al_sym("type"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4})),
              al_sym("a"),
              al_sym("b")
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-vpack-missing-lead-type", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("a"), al_sym("f64")), sexp(al_sym("b"), al_sym("f64"))),
        al_sym("->"),
        sexp(sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("a"), al_sym("f64")), sexp(al_sym("b"), al_sym("f64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2})),
            sexp(al_sym("v.pack"), al_sym("a"), al_sym("b"), al_sym("a"))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
  };
}

/// Expected rejection reasons for `xav-air-neg-soundness-cases` and `xav-air-neg-vpack-cases`.
[[nodiscard]] XaiStrPairList xav_air_neg_expected_soundness() {
  return al_list(
    al_cons("air-mir-neg-rep-movsb-rsi-root", "xfn_snd_01@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-rep-movsq-rdi-root", "xfn_snd_02@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-syscall-rcx-root", "xfn_snd_03@8: local code label escapes register file outside h.catch.enter handler slot"),
    al_cons("air-mir-neg-syscall-r11-root", "xfn_snd_04@11: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-mul-r-rdx-root", "xfn_snd_05@11: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-imul-r-rdx-root", "xfn_snd_06@11: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-cfi-mi64-abs-imm", "xfn_snd_07@14: unverified call-r target r11"),
    al_cons("air-mir-neg-cfi-gsi64-abs-imm", "xfn_snd_08@14: unverified call-r target r11"),
    al_cons("air-mir-neg-lea-amask-tag7", "xfn_snd_09@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-lea-amask-neg1", "xfn_snd_10@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-fx-guard-or-killed-slot", "xfn_snd_11@20: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-fxret-nonfx-branch", "xfn_snd_12@15: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-fxret-nonfx-tail", "xfn_snd_13@15: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-wrs-lrip", "xfn_snd_14@1: forbidden lea-rip of trap/unwind/non-local label: rt_x64_wr_slow"),
    al_cons("air-mir-neg-and7-gap-clobber", "xfn_snd_15@15: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-neg-vpackh-wide4-dst", "f/entry: v.packh needs a leading (type (vec f64 2|4))"),
    al_cons("air-neg-vpackh-scalar-ops", "f/entry: v.packh requires two (vec f64 2) operands"),
    al_cons("air-neg-vpack-wide4-scalar-ops", "f/entry: v.pack requires two (vec f64 2) operands"),
    al_cons("air-neg-vpack-mixed-lanes", "f/entry: v.pack (vec f64 2) requires two f64 or two (vec f64 2) operands"),
    al_cons("air-neg-vpack-dst-mty-mismatch", "f/entry: v.pack needs one destination matching its (type T)"),
    al_cons("air-neg-vpack-missing-lead-type", "f/entry: v.pack needs a leading (type (vec f64 2|4))")
  );
}

/// Return the built-in suite of fault-injected AIR-H/AIR-L (CFG, dominance, Rule P1) and lowered x86-64 MIR (R1-R4, laundering, jump-table) negative test cases.
[[nodiscard]] AlVal xav_air_negative_tests() {
  return xav_amir_cat_segs(
    al_list(
      xav_air_neg_group_01(),
      xav_air_neg_group_02(),
      xav_air_neg_group_03(),
      xav_air_neg_group_04(),
      xav_air_neg_group_05(),
      xav_air_neg_group_06(),
      xav_air_neg_group_07(),
      xav_air_neg_group_08(),
      xav_air_neg_group_09(),
      xav_air_neg_group_10(),
      xav_air_neg_group_11(),
      xav_air_neg_group_12(),
      xav_air_neg_group_13(),
      xav_air_neg_group_14(),
      xav_air_neg_group_15(),
      xav_air_neg_group_16(),
      xav_air_neg_group_17(),
      xav_air_neg_group_18(),
      xav_air_neg_group_19(),
      xav_air_neg_group_20(),
      xav_air_neg_group_21(),
      xav_air_neg_group_22(),
      xav_air_neg_group_23(),
      xav_air_neg_group_24(),
      xav_air_neg_group_25(),
      xav_air_neg_group_26(),
      xav_air_neg_group_27(),
      xav_air_neg_group_28(),
      xav_air_neg_group_29(),
      xav_air_neg_group_30(),
      xav_air_neg_group_31(),
      xav_air_neg_group_32(),
      xav_air_neg_group_33(),
      xav_air_neg_group_34(),
      xav_air_neg_group_35(),
      xav_air_neg_group_36(),
      xav_air_neg_group_37(),
      xav_air_neg_group_38(),
      xav_air_neg_group_39(),
      xav_air_neg_group_40(),
      xav_air_neg_group_41(),
      xav_air_neg_group_42(),
      xav_air_negative_tests_r2_03(),
      xav_air_negative_tests_r2_03_sib_xmm(),
      xav_air_negative_tests_r65_xmm(),
      xav_air_negative_tests_r65_xpc_tc(),
      xav_air_negative_tests_r67_tc(),
      xav_air_negative_tests_r69_w10_ror(),
      xav_air_negative_tests_r71_rmw_partial(),
      xav_air_negative_tests_r73_low1_low2(),
      xav_air_negative_tests_r75_low2(),
      xav_air_neg_group_43(),
      xav_air_neg_group_44(),
      xav_air_neg_group_45(),
      xav_air_neg_group_46(),
      xav_air_neg_group_47(),
      xav_air_negative_tests_r67_tc216(),
      xav_air_neg_group_48(),
      xav_air_neg_group_49(),
      xav_air_neg_group_50(),
      xav_air_neg_group_51(),
      xav_air_neg_u64_cases(),
      xav_air_neg_soundness_cases(),
      xav_air_neg_vpack_cases(),
      xav_air_neg_leaf_cases(),
      xav_air_neg_nilm_cases()
    ),
    nullptr
  );
}

