// [Alien pure view (cpp) | 36 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] std::vector<AlVal> xav_pol_neg_l1_l2_cases();
[[nodiscard]] std::vector<AlVal> xav_pol_neg_t2_rmv_cases();
[[nodiscard]] std::vector<AlVal> xav_pol_neg_t2_wrs_zgrd_cases();
[[nodiscard]] std::vector<AlVal> xav_pol_neg_bsx_fpx_cases();
[[nodiscard]] std::vector<AlVal> xav_pol_pos_t2_wrs_zgrd_cases();
[[nodiscard]] std::vector<AlVal> xav_pol_pos_bsx_nz_prespill_cases();
[[nodiscard]] std::vector<AlVal> xav_pol_neg_bsx_nz_prespill_cases();
[[nodiscard]] std::vector<AlVal> xav_t2_pos_r1074_loop_phi_cases();
[[nodiscard]] std::vector<AlVal> xav_t2_neg_r1074_loop_phi_cases();
[[nodiscard]] std::vector<AlVal> xav_pol_pos_fx_flag_slot_cases();
[[nodiscard]] std::vector<AlVal> xav_pol_neg_fx_flag_slot_cases();
[[nodiscard]] std::vector<AlVal> xav_pol_pos_fxret_adr_cases();
[[nodiscard]] std::vector<AlVal> xav_pol_neg_fxret_adr_cases();

/// Negative security regressions attacking NHR r12/r13 dominance, fake mid-stream headers, trap/unwind calls while
/// r12/r13 borrowed, offset-0 saves, indirect rsp-aliased slot overwrites, and symbol shadowing.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_nhr_cases() {
  return std::vector<AlVal>{
    al_list(
      "s1-neg-nhr-unordered-write-after-pop",
      true,
      xav_pol_dump(
        "xfn_s1n23",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n23"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{42}),
          al_list(int64_t{21})
        )
      ),
      "unauthorized write to nursery pointer r12"
    ),
    al_list(
      "s1-neg-nhr-dead-block-live-read-r12",
      true,
      xav_pol_dump(
        "xfn_s1n24",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n24"),
          al_list(int64_t{1}, int64_t{0}, int64_t{12}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{90}),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21})
        )
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r12"
    ),
    al_list(
      "s1-neg-nhr-pre-init-read-r12",
      true,
      xav_pol_dump(
        "xfn_s1n25",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n25"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{1}, int64_t{0}, int64_t{12}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21})
        )
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r12"
    ),
    al_list(
      "s1-neg-nhr-setcc-leak-upper-r13",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n25b",
            int64_t{0},
            int64_t{112},
            nullptr,
            al_list(
              al_list(int64_t{0}, "xfn_s1n25b"),
              al_list(int64_t{70}, int64_t{11}, int64_t{504}),
              al_list(int64_t{22}, int64_t{4}, int64_t{11}),
              al_list(int64_t{5}, "be", "rt_sb_stack_err"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{28}, int64_t{7}, int64_t{7}),
              al_list(int64_t{140}, "e", int64_t{13}),
              al_list(int64_t{1}, int64_t{0}, int64_t{13}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r13"
    ),
    al_list(
      "s1-neg-nhr-setcc-cross-label-zext",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n25c",
            int64_t{0},
            int64_t{112},
            nullptr,
            al_list(
              al_list(int64_t{0}, "xfn_s1n25c"),
              al_list(int64_t{70}, int64_t{11}, int64_t{504}),
              al_list(int64_t{22}, int64_t{4}, int64_t{11}),
              al_list(int64_t{5}, "be", "rt_sb_stack_err"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{28}, int64_t{7}, int64_t{7}),
              al_list(int64_t{5}, "e", int64_t{90}),
              al_list(int64_t{140}, "e", int64_t{13}),
              al_list(int64_t{0}, int64_t{90}),
              al_list(int64_t{141}, int64_t{13}),
              al_list(int64_t{1}, int64_t{0}, int64_t{13}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r13"
    ),
    al_list(
      "s1-neg-nhr-branch-skipped-restore",
      true,
      xav_pol_dump(
        "xfn_s1n26",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n26"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{1}),
          al_list(int64_t{28}, int64_t{7}, int64_t{7}),
          al_list(int64_t{5}, "e", int64_t{80}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{80}),
          al_list(int64_t{21})
        )
      ),
      "R3 violation: ret with non-zero rsp=-8"
    ),
    al_list(
      "s1-neg-nhr-push-rax-pop-r12",
      true,
      xav_pol_dump(
        "xfn_s1n27",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n27"),
          al_list(int64_t{18}, int64_t{0}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21})
        )
      ),
      "unauthorized write to nursery pointer r12"
    ),
    al_list(
      "s1-neg-nhr-midstream-fake-header",
      true,
      xav_pol_dump(
        "xfn_s1n28",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n28"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{20}, int64_t{1515870755}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{1}),
          al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "unauthorized write to nursery pointer r12"
    ),
    al_list(
      "s1-neg-soffs-framed-offset0-save",
      true,
      xav_pol_dump(
        "xfn_s1n29",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n29"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{3}, int64_t{5}, int64_t{0}, int64_t{3}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "R3/R4 write overlaps protected frame header/retaddr"
    ),
    al_list(
      "s1-neg-soffs-unframed-offset0-save",
      true,
      xav_pol_dump(
        "xfn_s1n30",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n30"),
          al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{3}),
          al_list(int64_t{21})
        )
      ),
      "unframed write overlaps saved rbp/caller frame"
    ),
    al_list(
      "s1-neg-compact-r12-calls-unwind-sibling",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n31",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n31"),
              al_list(int64_t{18}, int64_t{12}),
              al_list(int64_t{4}, int64_t{12}, int64_t{9}),
              al_list(int64_t{9}, "xfn_s1n31_uw"),
              al_list(int64_t{19}, int64_t{12}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n31_uw",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n31_uw"),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{7}, "rt_unwind_return")
            )
          )
        )
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-framed-nhr-calls-b-error-sibling",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n32",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n32"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{4}, int64_t{12}, int64_t{9}),
              al_list(int64_t{9}, "xfn_s1n32_err"),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n32_err",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n32_err"),
              al_list(int64_t{4}, int64_t{7}, int64_t{0}),
              al_list(int64_t{4}, int64_t{6}, int64_t{0}),
              al_list(int64_t{7}, "rt_b_error")
            )
          )
        )
      ),
      "xfn_s1n32@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-compact-r12-tierA-calls-prim-oob",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n33",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n33"),
              al_list(int64_t{18}, int64_t{12}),
              al_list(int64_t{4}, int64_t{12}, int64_t{9}),
              al_list(int64_t{9}, "xfn_s1n33_oob"),
              al_list(int64_t{19}, int64_t{12}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n33_oob",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n33_oob"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{9}, "rt_prim_oob"),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      "R4 violation: trap-reaching call xfn_s1n33_oob while r12/r13 compact-saved"
    ),
    al_list(
      "s1-neg-compact-r12-direct-unwind-return",
      true,
      xav_pol_dump(
        "xfn_s1n34",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n34"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{9}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_unwind_return"),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21})
        )
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-compact-merge-r12-vs-rax",
      true,
      xav_pol_dump(
        "xfn_s1n35",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n35"),
          al_list(int64_t{28}, int64_t{7}, int64_t{7}),
          al_list(int64_t{5}, "e", int64_t{80}),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{7}, int64_t{81}),
          al_list(int64_t{0}, int64_t{80}),
          al_list(int64_t{18}, int64_t{0}),
          al_list(int64_t{0}, int64_t{81}),
          al_list(int64_t{19}, int64_t{0}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{90}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21})
        )
      ),
      "MIR saved-root slot offsets mismatch at merge"
    ),
    al_list(
      "s1-neg-compact-lea-rsp-overwrite-r12",
      true,
      xav_pol_dump(
        "xfn_s1n36",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n36"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{14}, int64_t{0}, int64_t{4}, int64_t{0}),
          al_list(int64_t{3}, int64_t{0}, int64_t{0}, int64_t{1}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21})
        )
      ),
      "R3/R4 write overwrites saved callee-saved register slot"
    ),
    al_list(
      "s1-neg-nhr-shadow-rt-symbol",
      true,
      xav_pol_dump(
        "rt_alloc",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "rt_alloc"),
          al_list(int64_t{4}, int64_t{0}, int64_t{1}),
          al_list(int64_t{21})
        )
      ),
      "forbidden rt_* label definition in user/std IR: rt_alloc"
    ),
    al_list(
      "s1-neg-nhr-jtbl-skipped-restore",
      true,
      xav_pol_jtbl_dump(
        "xfn_s1n38",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n38"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{1}),
          al_list(int64_t{31}, int64_t{7}, int64_t{1}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_s1n38"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{7}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_s1n38"),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_s1n38"),
          al_list(int64_t{21})
        ),
        sexp(sexp("xjtbl_s1n38", "xjta_s1n38", "xjtd_s1n38"))
      ),
      "R3 violation: ret with non-zero rsp=-8"
    ),
  };
}

/// S1 no-heap-regs read guard across CFG joins: an arm that skips the write or reloads the save slot reaches the
/// join holding the caller's heap register, so the read after the join must stay rejected (key 39 merges by OR).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_nhr_join_cases() {
  return std::vector<AlVal>{
    al_list(
      "s1-neg-nhr-join-skips-write-r13",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n25d",
            int64_t{0},
            int64_t{112},
            nullptr,
            al_list(
              al_list(int64_t{0}, "xfn_s1n25d"),
              al_list(int64_t{70}, int64_t{11}, int64_t{504}),
              al_list(int64_t{22}, int64_t{4}, int64_t{11}),
              al_list(int64_t{5}, "be", "rt_sb_stack_err"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{28}, int64_t{7}, int64_t{7}),
              al_list(int64_t{5}, "e", int64_t{91}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{91}),
              al_list(int64_t{4}, int64_t{13}, int64_t{2}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{92}),
              al_list(int64_t{1}, int64_t{0}, int64_t{13}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r13"
    ),
    al_list(
      "s1-neg-nhr-join-restored-r13",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n25e",
            int64_t{0},
            int64_t{112},
            nullptr,
            al_list(
              al_list(int64_t{0}, "xfn_s1n25e"),
              al_list(int64_t{70}, int64_t{11}, int64_t{504}),
              al_list(int64_t{22}, int64_t{4}, int64_t{11}),
              al_list(int64_t{5}, "be", "rt_sb_stack_err"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{28}, int64_t{7}, int64_t{7}),
              al_list(int64_t{4}, int64_t{13}, int64_t{2}),
              al_list(int64_t{5}, "e", int64_t{91}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{91}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{92}),
              al_list(int64_t{1}, int64_t{0}, int64_t{13}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r13"
    ),
    al_list(
      "s1-neg-nhr-join-skips-write-r12",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n25f",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n25f"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{28}, int64_t{7}, int64_t{7}),
              al_list(int64_t{5}, "e", int64_t{91}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{91}),
              al_list(int64_t{4}, int64_t{12}, int64_t{2}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{92}),
              al_list(int64_t{1}, int64_t{0}, int64_t{12}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r12"
    ),
    al_list(
      "s1-neg-nhr-join-restored-r12",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n25g",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n25g"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{28}, int64_t{7}, int64_t{7}),
              al_list(int64_t{4}, int64_t{12}, int64_t{2}),
              al_list(int64_t{5}, "e", int64_t{91}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{91}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{92}),
              al_list(int64_t{1}, int64_t{0}, int64_t{12}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r12"
    ),
  };
}

/// Framed unguarded 0x5A5A5A23 no-heap-regs fixture: saves r12 at [rbp-16] and r13 at [rbp-24] (rsp=-40, `body`
/// starts at index 7), runs `body`, then restores both registers and returns.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_nhr_fr_dump(std::string fname, std::vector<AlVal> body) {
  return xav_pol_dump(
    fname,
    int64_t{0},
    al_append(al_list(
      al_list(int64_t{0}, fname),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870755}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13})
    ), al_append(body, al_list(
      al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )))
  );
}

/// S1 no-heap-regs save-slot reads: a live r12/r13 save slot holds the caller's heap register, so every load that may
/// read it other than the exact `(2 12|13 5 <slot>)` restore is refused, whatever its base, width or register file,
/// and so is the two-function leak of the caller's r13 into a GC-root register.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_nhr_slot_cases() {
  const auto slot = "R4 violation: read of saved heap-register slot in no-heap-regs function";
  return std::vector<AlVal>{
    al_list(
      "s1-neg-nhr-slot-rsp-alias-join-r13",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n49",
            int64_t{0},
            int64_t{112},
            nullptr,
            al_list(
              al_list(int64_t{0}, "xfn_s1n49"),
              al_list(int64_t{70}, int64_t{11}, int64_t{504}),
              al_list(int64_t{22}, int64_t{4}, int64_t{11}),
              al_list(int64_t{5}, "be", "rt_sb_stack_err"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{28}, int64_t{7}, int64_t{7}),
              al_list(int64_t{4}, int64_t{13}, int64_t{2}),
              al_list(int64_t{5}, "e", int64_t{91}),
              al_list(int64_t{2}, int64_t{13}, int64_t{4}, int64_t{8}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{91}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{92}),
              al_list(int64_t{1}, int64_t{0}, int64_t{13}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      al_cat("xfn_s1n49@13: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-fp-copy-reload",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n50",
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{9}, int64_t{5}),
          al_list(int64_t{2}, int64_t{13}, int64_t{9}, int64_t{-24}),
          al_list(int64_t{1}, int64_t{0}, int64_t{13}),
        }
      ),
      al_cat("xfn_s1n50@8: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-lea-reload",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n51",
        std::vector<AlVal>{
          al_list(int64_t{14}, int64_t{9}, int64_t{5}, int64_t{-24}),
          al_list(int64_t{2}, int64_t{13}, int64_t{9}, int64_t{0}),
          al_list(int64_t{1}, int64_t{0}, int64_t{13}),
        }
      ),
      al_cat("xfn_s1n51@8: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-partial-mov32",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n52",
        std::vector<AlVal>{
          al_list(int64_t{135}, int64_t{13}, int64_t{5}, int64_t{-24}),
          al_list(int64_t{1}, int64_t{0}, int64_t{13}),
        }
      ),
      al_cat("xfn_s1n52@7: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-partial-movzx8",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n53",
        std::vector<AlVal>{
          al_list(int64_t{38}, int64_t{13}, int64_t{5}, int64_t{-24}),
          al_list(int64_t{1}, int64_t{0}, int64_t{13}),
        }
      ),
      al_cat("xfn_s1n53@7: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-partial-movsx16",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n54",
        std::vector<AlVal>{
          al_list(int64_t{143}, int64_t{13}, int64_t{5}, int64_t{-24}),
          al_list(int64_t{1}, int64_t{0}, int64_t{13}),
        }
      ),
      al_cat("xfn_s1n54@7: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-direct-read-rax",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n55",
        std::vector<AlVal>{al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-24})}
      ),
      al_cat("xfn_s1n55@7: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-xmm-roundtrip",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n56",
        std::vector<AlVal>{
          al_list(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{-24}),
          al_list(int64_t{80}, int64_t{13}, int64_t{0}),
          al_list(int64_t{1}, int64_t{0}, int64_t{13}),
        }
      ),
      al_cat("xfn_s1n56@7: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-unknown-offset-fp",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n57",
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{9}, int64_t{5}),
          al_list(int64_t{23}, int64_t{9}, int64_t{7}),
          al_list(int64_t{2}, int64_t{13}, int64_t{9}, int64_t{-24}),
          al_list(int64_t{1}, int64_t{0}, int64_t{13}),
        }
      ),
      "xfn_s1n57@9: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
    ),
    al_list(
      "s1-neg-nhr-slot-framed-sib",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n58",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{9}, int64_t{-3}),
          al_list(int64_t{44}, int64_t{13}, int64_t{5}, int64_t{9}),
          al_list(int64_t{1}, int64_t{0}, int64_t{13}),
        }
      ),
      "xfn_s1n58@8: R4 violation: SIB load through a frame register in no-heap-regs function"
    ),
    al_list(
      "s1-neg-nhr-slot-compact-sib",
      true,
      xav_pol_dump(
        "xfn_s1n59",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n59"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{4}, int64_t{9}, int64_t{0}),
          al_list(int64_t{44}, int64_t{0}, int64_t{4}, int64_t{9}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21})
        )
      ),
      "xfn_s1n59@3: R4 violation: SIB load through a frame register in no-heap-regs function"
    ),
    al_list(
      "s1-neg-nhr-slot-two-fn-gc-root",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n60",
            int64_t{2},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n60"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{2}),
              al_list(int64_t{18}, int64_t{3}),
              al_list(int64_t{20}, int64_t{7}),
              al_list(int64_t{12}, int64_t{4}, int64_t{64}),
              al_list(int64_t{9}, "xfn_s1n60_leak"),
              al_list(int64_t{1}, int64_t{3}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{4}, int64_t{6}, int64_t{7}),
              al_list(int64_t{9}, "rt_b_cons"),
              al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n60_leak",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n60_leak"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{2}, int64_t{13}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{0}, int64_t{13}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      al_cat("xfn_s1n60_leak@7: ", slot)
    ),
  };
}

/// More S1 no-heap-regs save-slot and caller-frame reads: a slot reloaded into the other heap register, a slot read
/// after its restore, wide and misaligned overlaps, the caller's rbp in a compact frame, a SIB frame index, and callees
/// reading a borrowing caller's slots above their return address at known and unknown offsets or via their saved rbp.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_nhr_slot2_cases() {
  const auto slot = "R4 violation: read of saved heap-register slot in no-heap-regs function";
  const auto caller = "R4 violation: no-heap-regs function reads its caller's frame";
  return std::vector<AlVal>{
    al_list(
      "s1-neg-nhr-slot-cross-reg-reload",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n61",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-24}),
          al_list(int64_t{1}, int64_t{0}, int64_t{12}),
        }
      ),
      al_cat("xfn_s1n61@7: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-read-after-restore",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n62",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{12}, int64_t{1}),
          al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        }
      ),
      al_cat("xfn_s1n62@9: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-ymm-wide",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n63",
        std::vector<AlVal>{al_list(int64_t{106}, int64_t{0}, int64_t{5}, int64_t{-24})}
      ),
      al_cat("xfn_s1n63@7: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-misaligned",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n64",
        std::vector<AlVal>{al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-20})}
      ),
      al_cat("xfn_s1n64@7: ", slot)
    ),
    al_list(
      "s1-neg-nhr-slot-compact-caller-rbp",
      true,
      xav_pol_dump(
        "xfn_s1n65",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n65"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21})
        )
      ),
      "xfn_s1n65@2: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
    ),
    al_list(
      "s1-neg-nhr-slot-sib-frame-index",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1n66",
        std::vector<AlVal>{
          al_list(int64_t{14}, int64_t{9}, int64_t{5}, int64_t{-24}),
          al_list(int64_t{4}, int64_t{10}, int64_t{0}),
          al_list(int64_t{187}, int64_t{0}, int64_t{10}, int64_t{9}),
        }
      ),
      "xfn_s1n66@9: R4 violation: SIB load through a frame register in no-heap-regs function"
    ),
    al_list(
      "s1-neg-nhr-callee-reads-caller-slot",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n67",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n67"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{4}, int64_t{12}, int64_t{1}),
              al_list(int64_t{4}, int64_t{13}, int64_t{2}),
              al_list(int64_t{9}, "xfn_s1n67_leaf"),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n67_leaf",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n67_leaf"),
              al_list(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{24}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      al_cat("xfn_s1n67_leaf@1: ", caller)
    ),
    al_list(
      "s1-neg-nhr-framed-callee-reads-caller-slot",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n68",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n68"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{4}, int64_t{12}, int64_t{1}),
              al_list(int64_t{4}, int64_t{13}, int64_t{2}),
              al_list(int64_t{9}, "xfn_s1n68_g"),
              al_list(int64_t{1}, int64_t{13}, int64_t{0}),
              al_list(int64_t{1}, int64_t{0}, int64_t{13}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n68_g",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n68_g"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{32}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      al_cat("xfn_s1n68_g@7: ", caller)
    ),
    al_list(
      "s1-neg-nhr-leaf-reads-first-caller-word",
      true,
      xav_pol_dump(
        "xfn_s1n69",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n69"),
          al_list(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{8}),
          al_list(int64_t{21})
        )
      ),
      al_cat("xfn_s1n69@1: ", caller)
    ),
    al_list(
      "s1-neg-nhr-callee-unknown-offset-caller-slot",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n70",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n70"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{4}, int64_t{12}, int64_t{1}),
              al_list(int64_t{4}, int64_t{13}, int64_t{2}),
              al_list(int64_t{4}, int64_t{7}, int64_t{24}),
              al_list(int64_t{9}, "xfn_s1n70_leaf"),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n70_leaf",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n70_leaf"),
              al_list(int64_t{1}, int64_t{9}, int64_t{4}),
              al_list(int64_t{23}, int64_t{9}, int64_t{7}),
              al_list(int64_t{2}, int64_t{0}, int64_t{9}, int64_t{0}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      "xfn_s1n70_leaf@3: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
    ),
    al_list(
      "s1-neg-nhr-callee-sib-caller-slot",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n71",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n71"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{4}, int64_t{12}, int64_t{1}),
              al_list(int64_t{4}, int64_t{13}, int64_t{2}),
              al_list(int64_t{9}, "xfn_s1n71_leaf"),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n71_leaf",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n71_leaf"),
              al_list(int64_t{4}, int64_t{9}, int64_t{3}),
              al_list(int64_t{44}, int64_t{0}, int64_t{4}, int64_t{9}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      "xfn_s1n71_leaf@2: R4 violation: SIB load through a frame register in no-heap-regs function"
    ),
    al_list(
      "s1-neg-nhr-callee-saved-rbp-caller-slot",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n73",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n73"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{4}, int64_t{12}, int64_t{1}),
              al_list(int64_t{4}, int64_t{13}, int64_t{2}),
              al_list(int64_t{9}, "xfn_s1n73_g"),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n73_g",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n73_g"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{0}),
              al_list(int64_t{2}, int64_t{0}, int64_t{9}, int64_t{-16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          )
        )
      ),
      "xfn_s1n73_g@4: R4 violation: no-heap-regs function reads its saved rbp"
    ),
    al_list(
      "s1-neg-nhr-saved-rbp-rsp-alias",
      true,
      xav_pol_dump(
        "xfn_s1n74",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n74"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{2}, int64_t{9}, int64_t{4}, int64_t{8}),
          al_list(int64_t{2}, int64_t{0}, int64_t{9}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "xfn_s1n74@4: R4 violation: no-heap-regs function reads its saved rbp"
    ),
    al_list(
      "s1-neg-acr-actor-two-hop-gc-fn",
      true,
      xav_pol_dump(
        "xfn_s1n72",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1n72"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{70}, int64_t{1}, int64_t{122888}),
          al_list(int64_t{2}, int64_t{2}, int64_t{1}, int64_t{32}),
          al_list(int64_t{3}, int64_t{2}, int64_t{208}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      "xfn_s1n72@6: store through frame-derived address of unknown offset"
    ),
  };
}

/// Positive twins of S1-N49..S1-N74: with r12/r13 saved, a no-heap-regs function still spills and reloads its own
/// frame word through rbp, rsp and an rbp copy (GPR and XMM), loads through argument pointers (qword, movsd, SIB) and
/// borrows r12 again after its exact restore, and a leaf may still load its return address word or its own pushes.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_s1_nhr_slot_cases() {
  return std::vector<AlVal>{
    al_list(
      "s1-pos-nhr-own-spill-reload-while-saved",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1p8",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{13}, int64_t{2}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{13}),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{0}),
          al_list(int64_t{1}, int64_t{9}, int64_t{5}),
          al_list(int64_t{2}, int64_t{2}, int64_t{9}, int64_t{-32}),
          al_list(int64_t{95}, int64_t{0}, int64_t{4}, int64_t{0}),
        }
      )
    ),
    al_list(
      "s1-pos-nhr-arg-loads-while-saved",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1p9",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{8}),
          al_list(int64_t{95}, int64_t{1}, int64_t{7}, int64_t{16}),
          al_list(int64_t{44}, int64_t{2}, int64_t{7}, int64_t{6}),
        }
      )
    ),
    al_list(
      "s1-pos-nhr-reborrow-after-restore",
      true,
      xav_pol_nhr_fr_dump(
        "xfn_s1p10",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{12}, int64_t{1}),
          al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{12}, int64_t{3}),
          al_list(int64_t{1}, int64_t{0}, int64_t{12}),
        }
      )
    ),
    al_list(
      "s1-pos-nhr-leaf-reads-own-return-address",
      true,
      xav_pol_dump(
        "xfn_s1p11",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1p11"),
          al_list(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{0}),
          al_list(int64_t{4}, int64_t{1}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{8}),
          al_list(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-compact-reads-own-push-slot",
      true,
      xav_pol_dump(
        "xfn_s1p12",
        int64_t{0},
        al_list(
          al_list(int64_t{0}, "xfn_s1p12"),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{8}),
          al_list(int64_t{19}, int64_t{3}),
          al_list(int64_t{21})
        )
      )
    ),
  };
}

/// Framed unguarded 0x5A5A5A23 no-heap-regs fixture that saves and restores r12 at [rbp-16] and r13 at [rbp-24], then
/// tears its frame down (`mov rsp, rbp` at index 9, rsp=-8) and runs `tail`.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_nhr_td_dump(std::string fname, std::vector<AlVal> tail) {
  return xav_pol_dump(
    fname,
    int64_t{0},
    al_append(al_list(
      al_list(int64_t{0}, fname),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870755}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
      al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5})
    ), tail)
  );
}

/// Framed no-heap-regs fixture shaped like xa-be-x64-emit-v-extract-mem: xmm15 saved at [rsp], zeroed and staged at
/// [rbp-48] (`mid` starts at index 9; the bytes [rbp-32, rbp-24) above the vector were never written), then `mid`, the
/// xmm15 restore, `add rsp, 16` (which rewrites the flags) and the epilogue.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_nhr_lane_dump(std::string fname, std::vector<AlVal> mid) {
  return xav_pol_dump(
    fname,
    int64_t{0},
    al_append(al_list(
      al_list(int64_t{0}, fname),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{40}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{98}, int64_t{4}, int64_t{0}, int64_t{15}),
      al_list(int64_t{168}, int64_t{15}, int64_t{15}),
      al_list(int64_t{98}, int64_t{5}, int64_t{-48}, int64_t{15})
    ), al_append(mid, al_list(
      al_list(int64_t{97}, int64_t{15}, int64_t{4}, int64_t{0}),
      al_list(int64_t{11}, int64_t{4}, int64_t{16}),
      al_list(int64_t{1}, int64_t{0}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )))
  );
}

/// S1 no-heap-regs dead stack bytes (R170 HIGH-1): pop, add rsp and `mov rsp, rbp` free stack bytes that still hold a
/// caller's r12, r13 or rbp, so a function may load only bytes it wrote since it last allocated them, whatever reads them
/// (GPR, XMM, lock xadd / xchg / cmpxchg or pop) and on every path; here `push r13; pop r13; sub rsp, 8` re-exposes one.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_nhr_dead_cases() {
  const auto u = "R4 violation: read of stack bytes this frame has not written since allocating them";
  return std::vector<AlVal>{
    al_list(
      "s1-neg-nhr-dead-slot-mov",
      true,
      xav_pol_dump(
        "xfn_s1n75",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n75"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n75@4: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-slot-pop",
      true,
      xav_pol_dump(
        "xfn_s1n76",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n76"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{19}, int64_t{0}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n76@4: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-slot-xmm",
      true,
      xav_pol_dump(
        "xfn_s1n77",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n77"),
          sexp(int64_t{18}, int64_t{12}),
          sexp(int64_t{19}, int64_t{12}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{95}, int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(int64_t{80}, int64_t{0}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n77@4: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-slot-xadd",
      true,
      xav_pol_dump(
        "xfn_s1n78",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n78"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{72}, int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n78@5: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-slot-xchg",
      true,
      xav_pol_dump(
        "xfn_s1n79",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n79"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{73}, int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n79@5: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-slot-cmpxchg",
      true,
      xav_pol_dump(
        "xfn_s1n80",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n80"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{74}, int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n80@5: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-slot-byte-store",
      true,
      xav_pol_dump(
        "xfn_s1n81",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n81"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{39}, int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n81@6: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-slot-one-arm",
      true,
      xav_pol_dump(
        "xfn_s1n82",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n82"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", int64_t{91}),
          sexp(int64_t{7}, int64_t{92}),
          sexp(int64_t{0}, int64_t{91}),
          sexp(int64_t{142}, int64_t{4}, int64_t{0}, int64_t{8}),
          sexp(int64_t{0}, int64_t{92}),
          sexp(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n82@10: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-slot-crossed-arms",
      true,
      xav_pol_dump(
        "xfn_s1n98",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n98"),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", int64_t{91}),
          sexp(int64_t{142}, int64_t{4}, int64_t{0}, int64_t{8}),
          sexp(int64_t{7}, int64_t{92}),
          sexp(int64_t{0}, int64_t{91}),
          sexp(int64_t{142}, int64_t{4}, int64_t{8}, int64_t{8}),
          sexp(int64_t{0}, int64_t{92}),
          sexp(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{8}),
          sexp(int64_t{11}, int64_t{4}, int64_t{16}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n98@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-slot-two-fn-gc-root",
      true,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_s1n83",
            int64_t{2},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n83"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{2}),
              sexp(int64_t{18}, int64_t{3}),
              sexp(int64_t{20}, int64_t{7}),
              sexp(int64_t{12}, int64_t{4}, int64_t{64}),
              sexp(int64_t{9}, "xfn_s1n83_leak"),
              sexp(int64_t{1}, int64_t{3}, int64_t{0}),
              sexp(int64_t{4}, int64_t{7}, int64_t{7}),
              sexp(int64_t{4}, int64_t{6}, int64_t{7}),
              sexp(int64_t{9}, "rt_b_cons"),
              sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1n83_leak",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n83_leak"),
              sexp(int64_t{18}, int64_t{13}),
              sexp(int64_t{19}, int64_t{13}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
              sexp(int64_t{11}, int64_t{4}, int64_t{8}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      al_cat("xfn_s1n83_leak@4: ", u)
    ),
  };
}

/// More S1 dead stack bytes: a framed no-heap-regs frame torn down and re-allocated by sub rsp or by a fresh frame, the
/// caller's rbp reloaded after `push rbp; pop rbp` (alone, by pop, and in a three-function GC-root chain), a dead
/// callee's frame read below the caller's rsp, and near misses of the x64 lane idiom (xav-amir-us-shift-out-p).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_nhr_dead2_cases() {
  const auto u = "R4 violation: read of stack bytes this frame has not written since allocating them";
  const auto rbp_leak = sexp(
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{12}, int64_t{4}, int64_t{8}),
    sexp(int64_t{2}, int64_t{9}, int64_t{4}, int64_t{0}),
    sexp(int64_t{2}, int64_t{0}, int64_t{9}, int64_t{-16}),
    sexp(int64_t{11}, int64_t{4}, int64_t{8}),
    sexp(int64_t{21})
  );
  return std::vector<AlVal>{
    al_list(
      "s1-neg-nhr-teardown-sub-rsp",
      true,
      xav_pol_nhr_td_dump(
        "xfn_s1n84",
        sexp(
          sexp(int64_t{12}, int64_t{4}, int64_t{24}),
          sexp(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{24}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n84@11: ", u)
    ),
    al_list(
      "s1-neg-nhr-teardown-pop-rbp-sub-rsp",
      true,
      xav_pol_nhr_td_dump(
        "xfn_s1n85",
        sexp(
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{12}, int64_t{4}, int64_t{32}),
          sexp(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{32}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n85@12: ", u)
    ),
    al_list(
      "s1-neg-nhr-teardown-reframe",
      true,
      xav_pol_nhr_td_dump(
        "xfn_s1n86",
        sexp(
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{12}, int64_t{4}, int64_t{24}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-24}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n86@15: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-saved-rbp",
      true,
      xav_pol_dump("xfn_s1n87", int64_t{0}, al_cons(sexp(int64_t{0}, "xfn_s1n87"), rbp_leak)),
      al_cat("xfn_s1n87@4: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-saved-rbp-pop",
      true,
      xav_pol_dump(
        "xfn_s1n88",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n88"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{19}, int64_t{9}),
          sexp(int64_t{2}, int64_t{0}, int64_t{9}, int64_t{-16}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n88@4: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-saved-rbp-three-fn",
      true,
      xav_pol_fns_dump(
        al_list(
          sexp(
            "xfn_s1n89",
            int64_t{2},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n89"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{2}),
              sexp(int64_t{18}, int64_t{3}),
              sexp(int64_t{20}, int64_t{7}),
              sexp(int64_t{12}, int64_t{4}, int64_t{64}),
              sexp(int64_t{9}, "xfn_s1n89_mid"),
              sexp(int64_t{1}, int64_t{3}, int64_t{0}),
              sexp(int64_t{4}, int64_t{7}, int64_t{7}),
              sexp(int64_t{4}, int64_t{6}, int64_t{7}),
              sexp(int64_t{9}, "rt_b_cons"),
              sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1n89_mid",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n89_mid"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1515870755}),
              sexp(int64_t{12}, int64_t{4}, int64_t{24}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              sexp(int64_t{4}, int64_t{12}, int64_t{1}),
              sexp(int64_t{4}, int64_t{13}, int64_t{2}),
              sexp(int64_t{9}, "xfn_s1n89_leaf"),
              sexp(int64_t{1}, int64_t{13}, int64_t{0}),
              sexp(int64_t{1}, int64_t{0}, int64_t{13}),
              sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n89_leaf",
            int64_t{0},
            int64_t{80},
            true,
            al_cons(sexp(int64_t{0}, "xfn_s1n89_leaf"), rbp_leak)
          )
        )
      ),
      al_cat("xfn_s1n89_leaf@4: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-callee-frame",
      true,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_s1n90",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n90"),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_s1n90_g"),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
              sexp(int64_t{11}, int64_t{4}, int64_t{24}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1n90_g",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n90_g"),
              sexp(int64_t{18}, int64_t{13}),
              sexp(int64_t{19}, int64_t{13}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      al_cat("xfn_s1n90@4: ", u)
    ),
    al_list(
      "s1-neg-nhr-dead-callee-frame-pop",
      true,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_s1n91",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n91"),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_s1n91_g"),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{19}, int64_t{0}),
              sexp(int64_t{11}, int64_t{4}, int64_t{16}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1n91_g",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n91_g"),
              sexp(int64_t{18}, int64_t{13}),
              sexp(int64_t{19}, int64_t{13}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      al_cat("xfn_s1n91@4: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-no-shift",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n92",
        sexp(sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}))
      ),
      al_cat("xfn_s1n92@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-short-shift",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n93",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{34}, int64_t{11}, int64_t{24}),
          sexp(int64_t{36}, int64_t{11}, int64_t{24})
        )
      ),
      al_cat("xfn_s1n93@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-setc-cf",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n94",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{140}, "b", int64_t{0})
        )
      ),
      al_cat("xfn_s1n94@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-other-reg",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n95",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{34}, int64_t{9}, int64_t{32}),
          sexp(int64_t{36}, int64_t{9}, int64_t{32})
        )
      ),
      al_cat("xfn_s1n95@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-low-bytes",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n96",
        sexp(
          sexp(int64_t{142}, int64_t{5}, int64_t{-24}, int64_t{0}),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-28}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32})
        )
      ),
      al_cat("xfn_s1n96@10: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-label-between",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n97",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{0}, int64_t{99}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32})
        )
      ),
      al_cat("xfn_s1n97@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-sar-first",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n99",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32})
        )
      ),
      al_cat("xfn_s1n99@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-xmm-load",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n100",
        sexp(
          sexp(int64_t{95}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32})
        )
      ),
      al_cat("xfn_s1n100@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-label-after-shl",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n101",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{0}, int64_t{98}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32})
        )
      ),
      al_cat("xfn_s1n101@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-jo-after-sar",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n102",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32}),
          sexp(int64_t{5}, "o", int64_t{99}),
          sexp(int64_t{0}, int64_t{99})
        )
      ),
      al_cat("xfn_s1n102@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-cmov-after-shl",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n103",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{76}, "o", int64_t{0}, int64_t{11}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32})
        )
      ),
      al_cat("xfn_s1n103@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-jcc-before-cmp",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n104",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{5}, "o", int64_t{99}),
          sexp(int64_t{10}, int64_t{11}, int64_t{0}),
          sexp(int64_t{0}, int64_t{99}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32})
        )
      ),
      al_cat("xfn_s1n104@9: ", u)
    ),
    al_list(
      "s1-neg-nhr-lane-adc-before-cmp",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1n105",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{29}, int64_t{0}, int64_t{0}),
          sexp(int64_t{10}, int64_t{11}, int64_t{0}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32})
        )
      ),
      al_cat("xfn_s1n105@9: ", u)
    ),
  };
}

/// Positive twins of S1-N75..S1-N97: a no-heap-regs function may read stack bytes it rewrote since allocating them (a
/// qword imm, both arms of a join, two dwords, the byte it stored, a 16-byte XMM store) or its own push, and the x64
/// v.extract-mem lane idiom may load past the staged vector when its shl discards every unwritten byte and the flags
/// are rewritten before anything reads them.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_s1_nhr_dead_cases() {
  return std::vector<AlVal>{
    al_list(
      "s1-pos-nhr-dead-slot-rewritten",
      true,
      xav_pol_dump(
        "xfn_s1p13",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1p13"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{142}, int64_t{4}, int64_t{0}, int64_t{8}),
          sexp(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{8}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-dead-slot-both-arms",
      true,
      xav_pol_dump(
        "xfn_s1p14",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1p14"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", int64_t{91}),
          sexp(int64_t{142}, int64_t{4}, int64_t{0}, int64_t{8}),
          sexp(int64_t{7}, int64_t{92}),
          sexp(int64_t{0}, int64_t{91}),
          sexp(int64_t{142}, int64_t{4}, int64_t{0}, int64_t{16}),
          sexp(int64_t{0}, int64_t{92}),
          sexp(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{8}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-dead-slot-two-dwords",
      true,
      xav_pol_dump(
        "xfn_s1p15",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1p15"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{136}, int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{136}, int64_t{4}, int64_t{4}, int64_t{0}),
          sexp(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-dead-slot-byte-roundtrip",
      true,
      xav_pol_dump(
        "xfn_s1p16",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1p16"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{39}, int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{38}, int64_t{1}, int64_t{4}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-dead-slot-xmm-store",
      true,
      xav_pol_dump(
        "xfn_s1p17",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1p17"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{98}, int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{8}),
          sexp(int64_t{11}, int64_t{4}, int64_t{16}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-teardown-rewritten",
      true,
      xav_pol_nhr_td_dump(
        "xfn_s1p18",
        sexp(
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{8}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-dead-slot-push-pop",
      true,
      xav_pol_dump(
        "xfn_s1p19",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1p19"),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{18}, int64_t{7}),
          sexp(int64_t{19}, int64_t{1}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{18}, int64_t{7}),
          sexp(int64_t{19}, int64_t{1}),
          sexp(int64_t{4}, int64_t{0}, int64_t{8}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-lane-i32",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1p20",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-lane-i16",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1p21",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-34}),
          sexp(int64_t{34}, int64_t{11}, int64_t{48}),
          sexp(int64_t{36}, int64_t{11}, int64_t{48})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-lane-u8",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1p22",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-33}),
          sexp(int64_t{34}, int64_t{11}, int64_t{56}),
          sexp(int64_t{35}, int64_t{11}, int64_t{56})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-lane-cmp-rewrites-flags",
      true,
      xav_pol_nhr_lane_dump(
        "xfn_s1p23",
        sexp(
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-36}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{1}, int64_t{9}, int64_t{11}),
          sexp(int64_t{10}, int64_t{9}, int64_t{0}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32})
        )
      )
    ),
  };
}

/// Neon-Rev R189 scope seals: a framed `0x5A5A5A__` push-i binds r12/r13 to its frame only in a mir-nhr function (a
/// header elsewhere, or an invalid sentinel, is refused, never a slot count), and EVERY function may load only stack
/// bytes it wrote since allocating them, never through a SIB or unknown-offset frame address nor above its return
/// address, so no caller harvests a mir-nhr callee's dead r12/r13 save and no callee reads its caller's dead bytes.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_nhr_scope_cases() {
  const auto u = "R4 violation: read of stack bytes this frame has not written since allocating them";
  const auto h = "R4 violation: no-heap-regs frame header push-i ";
  const auto o = " outside no-heap-regs function";
  return std::vector<AlVal>{
    al_list(
      "s1-neg-nhr-hdr-pre-prologue",
      true,
      xav_pol_dump(
        "xfn_s1n106",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n106"),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1515870722}),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{13}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{0}),
          sexp(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{16}),
          sexp(int64_t{1}, int64_t{6}, int64_t{13}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_s1n106@7: R4 violation: read of saved heap-register slot in no-heap-regs function"
    ),
    al_list(
      "s1-neg-nhr-hdr-push-pop-prefix",
      true,
      xav_pol_dump(
        "xfn_s1n119",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n119"),
          sexp(int64_t{18}, int64_t{3}),
          sexp(int64_t{19}, int64_t{3}),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1515870722}),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{13}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{0}),
          sexp(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{16}),
          sexp(int64_t{1}, int64_t{6}, int64_t{13}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_s1n119@8: R4 violation: read of saved heap-register slot in no-heap-regs function"
    ),
    al_list(
      "s1-neg-nhr-hdr-rsp-prefix",
      true,
      xav_pol_dump(
        "xfn_s1n120",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n120"),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{11}, int64_t{4}, int64_t{8}),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1515870722}),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{13}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{0}),
          sexp(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{16}),
          sexp(int64_t{1}, int64_t{6}, int64_t{13}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_s1n120@8: R4 violation: read of saved heap-register slot in no-heap-regs function"
    ),
    al_list(
      "s1-neg-nhr-hdr-cold-bridge",
      true,
      xav_pol_dump(
        "xfn_s1n121",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n121"),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "ne", int64_t{92}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, int64_t{92}),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1515870722}),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{13}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{0}),
          sexp(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{16}),
          sexp(int64_t{1}, int64_t{6}, int64_t{13}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_s1n121@11: R4 violation: read of saved heap-register slot in no-heap-regs function"
    ),
    al_list(
      "s1-neg-nhr-hdr-gc-reframe",
      true,
      xav_pol_dump(
        "xfn_s1n107",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n107"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1515870722}),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{13}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{13}, int64_t{0}, int64_t{7}),
          sexp(int64_t{5}, "ne", int64_t{1}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          sexp(int64_t{4}, int64_t{7}, int64_t{0}),
          sexp(int64_t{4}, int64_t{6}, int64_t{0}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, int64_t{1}),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n107@3: ", h, "1515870722", o)
    ),
    al_list(
      "s1-neg-nhr-hdr-gc-function",
      true,
      xav_pol_dump(
        "xfn_s1n108",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_s1n108"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1515870755}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n108@3: ", h, "1515870755", o)
    ),
    al_list(
      "s1-neg-nhr-hdr-invalid-sentinel",
      true,
      xav_pol_dump(
        "xfn_s1n109",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n109"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1515870754}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_s1n109@3: R4 violation: malformed no-heap-regs frame header push-i 1515870754"
    ),
    al_list(
      "s1-neg-prologue-count-gc-skips",
      true,
      xav_pol_dump(
        "xfn_s1n118",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_s1n118"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{65536}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{7}, int64_t{0}),
          sexp(int64_t{4}, int64_t{6}, int64_t{0}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          sexp(int64_t{4}, int64_t{7}, int64_t{0}),
          sexp(int64_t{4}, int64_t{6}, int64_t{0}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_s1n118@3: prologue push-i 65536 is no GC slot count (the GC scans only counts below 65536)"
    ),
    al_list(
      "s1-neg-dead-callee-r12-gc-caller",
      true,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_s1n110_g",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n110_g"),
              sexp(int64_t{18}, int64_t{12}),
              sexp(int64_t{19}, int64_t{12}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1n110",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n110"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{4}, int64_t{0}, int64_t{0}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
              sexp(int64_t{9}, "xfn_s1n110_g"),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
              sexp(int64_t{4}, int64_t{1}, int64_t{3735928559LL}),
              sexp(int64_t{3}, int64_t{0}, int64_t{0}, int64_t{1}),
              sexp(int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(int64_t{4}, int64_t{6}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_cons"),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      al_cat("xfn_s1n110@9: ", u)
    ),
    al_list(
      "s1-neg-dead-callee-r13-reframe-root",
      true,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_s1n111_g",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n111_g"),
              sexp(int64_t{18}, int64_t{13}),
              sexp(int64_t{19}, int64_t{13}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1n111",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n111"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{4}, int64_t{0}, int64_t{0}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
              sexp(int64_t{9}, "xfn_s1n111_g"),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{5}),
              sexp(int64_t{12}, int64_t{4}, int64_t{48}),
              sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-40}),
              sexp(int64_t{13}, int64_t{0}, int64_t{7}),
              sexp(int64_t{5}, "ne", int64_t{1}),
              sexp(int64_t{4}, int64_t{1}, int64_t{0}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{1}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{1}),
              sexp(int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(int64_t{4}, int64_t{6}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_cons"),
              sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21}),
              sexp(int64_t{0}, int64_t{1}),
              sexp(int64_t{4}, int64_t{0}, int64_t{0}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      al_cat("xfn_s1n111@14: ", u)
    ),
    al_list(
      "s1-neg-dead-callee-r13-unframed",
      true,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_s1n112_g",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n112_g"),
              sexp(int64_t{18}, int64_t{13}),
              sexp(int64_t{19}, int64_t{13}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1n112",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n112"),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_s1n112_g"),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
              sexp(int64_t{11}, int64_t{4}, int64_t{24}),
              sexp(int64_t{21}),
              sexp(int64_t{20}, int64_t{1})
            )
          )
        )
      ),
      al_cat("xfn_s1n112@4: ", u)
    ),
    al_list(
      "s1-neg-dead-callee-sib-rsp",
      true,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_s1n113_g",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n113_g"),
              sexp(int64_t{18}, int64_t{13}),
              sexp(int64_t{19}, int64_t{13}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1n113",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n113"),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_s1n113_g"),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{4}, int64_t{1}, int64_t{0}),
              sexp(int64_t{187}, int64_t{0}, int64_t{4}, int64_t{1}),
              sexp(int64_t{4}, int64_t{0}, int64_t{0}),
              sexp(int64_t{11}, int64_t{4}, int64_t{24}),
              sexp(int64_t{21}),
              sexp(int64_t{20}, int64_t{1})
            )
          )
        )
      ),
      "xfn_s1n113@5: R4 violation: SIB load through a frame register"
    ),
    al_list(
      "s1-neg-dead-callee-unknown-offset",
      true,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_s1n114_g",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n114_g"),
              sexp(int64_t{18}, int64_t{12}),
              sexp(int64_t{19}, int64_t{12}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1n114",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n114"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{4}, int64_t{0}, int64_t{0}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
              sexp(int64_t{9}, "xfn_s1n114_g"),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{4}, int64_t{1}, int64_t{0}),
              sexp(int64_t{14}, int64_t{9}, int64_t{4}, int64_t{0}),
              sexp(int64_t{23}, int64_t{9}, int64_t{1}),
              sexp(int64_t{2}, int64_t{0}, int64_t{9}, int64_t{0}),
              sexp(int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(int64_t{4}, int64_t{6}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_cons"),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      "xfn_s1n114@12: R4 violation: load through a frame address of unknown offset"
    ),
    al_list(
      "s1-neg-dead-callee-read-by-next-callee",
      true,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_s1n115",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n115"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{4}, int64_t{0}, int64_t{0}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
              sexp(int64_t{9}, "xfn_s1n115_g"),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{9}, "xfn_s1n115_c"),
              sexp(int64_t{11}, int64_t{4}, int64_t{16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1n115_g",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n115_g"),
              sexp(int64_t{18}, int64_t{13}),
              sexp(int64_t{19}, int64_t{13}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1n115_c",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1n115_c"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{4}, int64_t{0}, int64_t{0}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
              sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
              sexp(int64_t{4}, int64_t{0}, int64_t{0}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      "xfn_s1n115_c@7: R4 violation: load from the caller's frame above the return address"
    ),
    al_list(
      "s1-neg-nhr-hdr-dead-code-no-authority",
      true,
      xav_pol_dump(
        "xfn_s1n116",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n116"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{12}, int64_t{1}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, int64_t{90}),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1515870755}),
          sexp(int64_t{21})
        )
      ),
      "xfn_s1n116@5: unauthorized write to nursery pointer r12"
    ),
    al_list(
      "s1-neg-unframed-load-through-rbp",
      true,
      xav_pol_dump(
        "xfn_s1n117",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n117"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{21}),
          sexp(int64_t{20}, int64_t{1})
        )
      ),
      "xfn_s1n117@1: R4 violation: load through a frame address of unknown offset"
    ),
  };
}

/// No-heap-regs frame (header 0x5A5A5A56: r12 slot [rbp-40], r13 slot [rbp-48]) staging a 16-byte vector at [rbp-64],
/// running `mid`, then restoring both slots: the x64 v.extract-mem lane load `(2 11 5 -52)` reads lane 3 and the low
/// dword of the live r13 slot.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_nhr_lane_slot_dump(std::string fname, std::vector<AlVal> mid) {
  return xav_pol_dump(
    fname,
    int64_t{0},
    al_append(al_append(al_list(
      al_list(int64_t{0}, fname),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870806}),
      al_list(int64_t{12}, int64_t{4}, int64_t{56}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{12}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{13}),
      al_list(int64_t{98}, int64_t{5}, int64_t{-64}, int64_t{15})
    ), mid), al_list(
      al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-48}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ))
  );
}

/// Lane over-reads into a live r12/r13 save slot: admitted only when the next `shl` discards every slot byte and no
/// flag reader sees the bit it shifts out (xav-amir-nhr-slot-lane-err), as for unwritten bytes.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_nhr_lane_slot_cases() {
  const auto m = "@8: R4 violation: read of saved heap-register slot in no-heap-regs function";
  return std::vector<AlVal>{
    al_list(
      "s1-neg-nhr-lane-slot-no-shift",
      true,
      xav_pol_nhr_lane_slot_dump(
        "xfn_s1n122",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-52}),
          al_list(int64_t{4}, int64_t{11}, int64_t{0}),
        }
      ),
      al_cat("xfn_s1n122", m)
    ),
    al_list(
      "s1-neg-nhr-lane-slot-short-shift",
      true,
      xav_pol_nhr_lane_slot_dump(
        "xfn_s1n123",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-52}),
          al_list(int64_t{34}, int64_t{11}, int64_t{16}),
          al_list(int64_t{36}, int64_t{11}, int64_t{16}),
          al_list(int64_t{4}, int64_t{0}, int64_t{0}),
          al_list(int64_t{23}, int64_t{0}, int64_t{11}),
        }
      ),
      al_cat("xfn_s1n123", m)
    ),
    al_list(
      "s1-neg-nhr-lane-slot-cf-read",
      true,
      xav_pol_nhr_lane_slot_dump(
        "xfn_s1n124",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-52}),
          al_list(int64_t{34}, int64_t{11}, int64_t{32}),
          al_list(int64_t{5}, "b", int64_t{99}),
          al_list(int64_t{36}, int64_t{11}, int64_t{32}),
          al_list(int64_t{4}, int64_t{0}, int64_t{0}),
          al_list(int64_t{23}, int64_t{0}, int64_t{11}),
          al_list(int64_t{0}, int64_t{99}),
        }
      ),
      al_cat("xfn_s1n124", m)
    ),
  };
}

/// Positive twins: a GC-capable function reads its return address word and its own spill, and a borrowing caller calls
/// mir-nhr callees whose header prologue sits after a hoisted early exit or on a cold path (xav-amir-nhr-pro-hdr).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_s1_nhr_scope_cases() {
  return std::vector<AlVal>{
    al_list(
      "s1-pos-gc-reads-return-address",
      true,
      xav_pol_dump(
        "xfn_s1p24",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_s1p24"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          sexp(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
          sexp(int64_t{4}, int64_t{1}, int64_t{0}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-gc-reads-own-spill",
      true,
      xav_pol_dump(
        "xfn_s1p25",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_s1p25"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          sexp(int64_t{4}, int64_t{1}, int64_t{5}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
          sexp(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{-24}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-nhr-hdr-after-early-exit",
      true,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_s1p26",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1p26"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1515870752}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              sexp(int64_t{4}, int64_t{12}, int64_t{5}),
              sexp(int64_t{9}, "xfn_s1p26_g"),
              sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1p26_g",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1p26_g"),
              sexp(int64_t{28}, int64_t{7}, int64_t{7}),
              sexp(int64_t{5}, "e", int64_t{91}),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1515870752}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              sexp(int64_t{4}, int64_t{12}, int64_t{1}),
              sexp(int64_t{1}, int64_t{0}, int64_t{12}),
              sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21}),
              sexp(int64_t{0}, int64_t{91}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{21})
            )
          )
        )
      )
    ),
    al_list(
      "s1-pos-nhr-lane-slot-shifted-out",
      true,
      xav_pol_nhr_lane_slot_dump(
        "xfn_s1p28",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-52}),
          al_list(int64_t{34}, int64_t{11}, int64_t{32}),
          al_list(int64_t{36}, int64_t{11}, int64_t{32}),
          al_list(int64_t{4}, int64_t{0}, int64_t{0}),
          al_list(int64_t{23}, int64_t{0}, int64_t{11}),
        }
      )
    ),
    al_list(
      "s1-pos-nhr-hdr-on-cold-path",
      true,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_s1p27",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1p27"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1515870752}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              sexp(int64_t{4}, int64_t{12}, int64_t{5}),
              sexp(int64_t{9}, "xfn_s1p27_g"),
              sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_s1p27_g",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_s1p27_g"),
              sexp(int64_t{28}, int64_t{7}, int64_t{7}),
              sexp(int64_t{5}, "ne", int64_t{92}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{21}),
              sexp(int64_t{0}, int64_t{92}),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1515870752}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              sexp(int64_t{4}, int64_t{12}, int64_t{3}),
              sexp(int64_t{1}, int64_t{0}, int64_t{12}),
              sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      )
    ),
  };
}

/// Every case of `cases` twice, its strict flag ignored: in Tier A, and as `<name>-strict` in Tier B (--strict-unpriv).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_both_tiers(std::vector<AlVal> cases, std::vector<AlVal> acc) {
  if (al_list_empty(cases)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cases);
    return xav_pol_both_tiers(
      al_tail(cases),
      al_cons(al_list(
        al_cat(al_nth(int64_t{0}, c), "-strict"),
        true,
        al_nth(int64_t{2}, c),
        al_nth(int64_t{3}, c)
      ), al_cons(al_list(al_nth(int64_t{0}, c), nullptr, al_nth(int64_t{2}, c), al_nth(int64_t{3}, c)), acc))
    );
  }
}

/// Body of function `fname` whose balanced `sub rsp; ...; add rsp` prefix (the shape of nhr-pos-shrink-prefix-moves-rsp)
/// plants a `0x5A5A5A23` header and forged r12/r13 words at [entry-16..entry-32), the frame's `[rbp-8]`, `[rbp-16]` and
/// `[rbp-24]` once `push rbp; mov rbp, rsp` runs, followed by `tail`.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_fphdr_plant_insts(std::string fname, std::vector<AlVal> tail) {
  return al_append(al_list(
    al_list(int64_t{0}, fname),
    al_list(int64_t{12}, int64_t{4}, int64_t{32}),
    al_list(int64_t{4}, int64_t{0}, int64_t{3735928559LL}),
    al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{0}),
    al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{0}),
    al_list(int64_t{4}, int64_t{0}, int64_t{1515870755}),
    al_list(int64_t{3}, int64_t{4}, int64_t{16}, int64_t{0}),
    al_list(int64_t{11}, int64_t{4}, int64_t{32}),
    al_list(int64_t{18}, int64_t{5}),
    al_list(int64_t{1}, int64_t{5}, int64_t{4})
  ), tail);
}

/// Neon-Rev R225 CRIT-1 seals: rt_restore_heap_regs reloads r12/r13 as the `[rbp-8]` word of every frame on the rbp
/// chain names, so no trap may be reached while rbp names this frame but `[rbp-8]` holds a word earlier code left
/// there: after `mov rbp, rsp` until the prologue push-i writes it (Way A plants the word before `push rbp`, Way B
/// between `push rbp` and `mov rbp, rsp`) only a call of a trap, whose return address overwrites the word, may run,
/// and after `mov rsp, rbp` frees it nothing may until `pop rbp` (xav-amir-fp-hdr-err).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_nhr_fphdr_cases() {
  const auto v = " R4 violation: call/trap ";
  const auto bh = " before the prologue push-i writes the frame header [rbp-8]";
  const auto ah = " after mov rsp, rbp freed the frame header [rbp-8] that rbp still names";
  return xav_pol_both_tiers(std::vector<AlVal>{
    al_list(
      "s1-neg-fphdr-way-a-jmp-trap",
      nullptr,
      xav_pol_dump(
        "xfn_s1n125",
        int64_t{0},
        xav_pol_fphdr_plant_insts("xfn_s1n125", sexp(sexp(int64_t{7}, "rt_err_type")))
      ),
      al_cat("xfn_s1n125@10:", v, "rt_err_type", bh)
    ),
    al_list(
      "s1-neg-fphdr-way-a-jcc-trap-gc",
      nullptr,
      xav_pol_dump(
        "xfn_s1n126",
        int64_t{1},
        xav_pol_fphdr_plant_insts(
          "xfn_s1n126",
          sexp(
            sexp(int64_t{10}, int64_t{7}, int64_t{0}),
            sexp(int64_t{5}, "ne", "rt_err_type"),
            sexp(int64_t{20}, int64_t{1}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21})
          )
        )
      ),
      al_cat("xfn_s1n126@11:", v, "rt_err_type", bh)
    ),
    al_list(
      "s1-neg-fphdr-way-a-call-trapping-callee",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_s1n128",
            int64_t{0},
            int64_t{80},
            true,
            xav_pol_fphdr_plant_insts(
              "xfn_s1n128",
              sexp(
                sexp(int64_t{9}, "xfn_s1n128_t"),
                sexp(int64_t{20}, int64_t{0}),
                sexp(int64_t{4}, int64_t{0}, int64_t{7}),
                sexp(int64_t{1}, int64_t{4}, int64_t{5}),
                sexp(int64_t{19}, int64_t{5}),
                sexp(int64_t{21})
              )
            )
          ),
          sexp(
            "xfn_s1n128_t",
            int64_t{0},
            int64_t{80},
            true,
            sexp(sexp(int64_t{0}, "xfn_s1n128_t"), sexp(int64_t{7}, "rt_err_type"))
          )
        )
      ),
      al_cat("xfn_s1n128@10:", v, "xfn_s1n128_t", bh)
    ),
    al_list(
      "s1-neg-fphdr-way-b-jmp-trap",
      nullptr,
      xav_pol_dump(
        "xfn_s1n129",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n129"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{20}, int64_t{1515870755}),
          sexp(int64_t{4}, int64_t{0}, int64_t{3735928559LL}),
          sexp(int64_t{18}, int64_t{0}),
          sexp(int64_t{18}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{24}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{7}, "rt_err_type")
        )
      ),
      al_cat("xfn_s1n129@8:", v, "rt_err_type", bh)
    ),
    al_list(
      "s1-neg-r387-compact-post-push-sguard",
      nullptr,
      xav_pol_dump(
        "xfn_r387n1",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_r387n1"),
          sexp(int64_t{18}, int64_t{12}),
          sexp(int64_t{70}, int64_t{11}, int64_t{504}),
          sexp(int64_t{22}, int64_t{4}, int64_t{11}),
          sexp(int64_t{5}, "be", "rt_sb_stack_err"),
          sexp(int64_t{4}, int64_t{12}, int64_t{9}),
          sexp(int64_t{1}, int64_t{0}, int64_t{12}),
          sexp(int64_t{19}, int64_t{12}),
          sexp(int64_t{21})
        )
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-r387-compact-backedge-entry-sguard",
      nullptr,
      xav_pol_dump(
        "xfn_r387n2",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_r387n2"),
          sexp(int64_t{70}, int64_t{11}, int64_t{504}),
          sexp(int64_t{22}, int64_t{4}, int64_t{11}),
          sexp(int64_t{5}, "be", "rt_sb_stack_err"),
          sexp(int64_t{18}, int64_t{12}),
          sexp(int64_t{4}, int64_t{12}, int64_t{9}),
          sexp(int64_t{10}, int64_t{7}, int64_t{0}),
          sexp(int64_t{5}, "ne", "xfn_r387n2"),
          sexp(int64_t{1}, int64_t{0}, int64_t{12}),
          sexp(int64_t{19}, int64_t{12}),
          sexp(int64_t{21})
        )
      ),
      "MIR stack depth mismatch at merge"
    ),
    al_list(
      "s1-neg-r387-compact-calls-entry-sguard-callee",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_r387n3",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_r387n3"),
              sexp(int64_t{18}, int64_t{12}),
              sexp(int64_t{4}, int64_t{12}, int64_t{9}),
              sexp(int64_t{9}, "xfn_r387n3_c"),
              sexp(int64_t{19}, int64_t{12}),
              sexp(int64_t{21})
            )
          ),
          al_list(
            "xfn_r387n3_c",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_r387n3_c"),
              sexp(int64_t{70}, int64_t{11}, int64_t{504}),
              sexp(int64_t{22}, int64_t{4}, int64_t{11}),
              sexp(int64_t{5}, "be", "rt_sb_stack_err"),
              sexp(int64_t{18}, int64_t{12}),
              sexp(int64_t{4}, int64_t{12}, int64_t{9}),
              sexp(int64_t{1}, int64_t{0}, int64_t{12}),
              sexp(int64_t{19}, int64_t{12}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-r387-compact-selfrec-entry-sguard",
      nullptr,
      xav_pol_dump(
        "xfn_r387n4",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_r387n4"),
          sexp(int64_t{70}, int64_t{11}, int64_t{504}),
          sexp(int64_t{22}, int64_t{4}, int64_t{11}),
          sexp(int64_t{5}, "be", "rt_sb_stack_err"),
          sexp(int64_t{18}, int64_t{12}),
          sexp(int64_t{4}, int64_t{12}, int64_t{9}),
          sexp(int64_t{9}, "xfn_r387n4"),
          sexp(int64_t{1}, int64_t{0}, int64_t{12}),
          sexp(int64_t{19}, int64_t{12}),
          sexp(int64_t{21})
        )
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-fphdr-way-b-jcc-trap-gc",
      nullptr,
      xav_pol_dump(
        "xfn_s1n130",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_s1n130"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{20}, int64_t{1515870755}),
          sexp(int64_t{4}, int64_t{0}, int64_t{3735928559LL}),
          sexp(int64_t{18}, int64_t{0}),
          sexp(int64_t{18}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{24}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{10}, int64_t{7}, int64_t{0}),
          sexp(int64_t{5}, "ne", "rt_err_type"),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n130@9:", v, "rt_err_type", bh)
    ),
    al_list(
      "s1-neg-fphdr-epilogue-jmp-trap",
      nullptr,
      xav_pol_dump(
        "xfn_s1n132",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n132"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{20}, int64_t{1515870755}),
          sexp(int64_t{4}, int64_t{0}, int64_t{3735928559LL}),
          sexp(int64_t{18}, int64_t{0}),
          sexp(int64_t{18}, int64_t{0}),
          sexp(int64_t{7}, "rt_err_type")
        )
      ),
      al_cat("xfn_s1n132@9:", v, "rt_err_type", ah)
    ),
    al_list(
      "s1-neg-fphdr-epilogue-call-trap-gc",
      nullptr,
      xav_pol_dump(
        "xfn_s1n133",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_s1n133"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{20}, int64_t{1515870755}),
          sexp(int64_t{4}, int64_t{0}, int64_t{3735928559LL}),
          sexp(int64_t{18}, int64_t{0}),
          sexp(int64_t{18}, int64_t{0}),
          sexp(int64_t{9}, "rt_err_type")
        )
      ),
      al_cat("xfn_s1n133@12:", v, "rt_err_type", ah)
    ),
    al_list(
      "s1-neg-fphdr-epilogue-sub-store-jcc",
      nullptr,
      xav_pol_dump(
        "xfn_s1n134",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n134"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{12}, int64_t{4}, int64_t{24}),
          sexp(int64_t{4}, int64_t{0}, int64_t{1515870755}),
          sexp(int64_t{3}, int64_t{4}, int64_t{16}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{3735928559LL}),
          sexp(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{0}),
          sexp(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{10}, int64_t{7}, int64_t{0}),
          sexp(int64_t{5}, "ne", "rt_err_type"),
          sexp(int64_t{11}, int64_t{4}, int64_t{24}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n134@12:", v, "rt_err_type", ah)
    ),
    al_list(
      "s1-neg-fphdr-epilogue-reframe-trap",
      nullptr,
      xav_pol_dump(
        "xfn_s1n135",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n135"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{20}, int64_t{1515870755}),
          sexp(int64_t{4}, int64_t{0}, int64_t{3735928559LL}),
          sexp(int64_t{18}, int64_t{0}),
          sexp(int64_t{18}, int64_t{0}),
          sexp(int64_t{11}, int64_t{4}, int64_t{24}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{7}, "rt_err_type")
        )
      ),
      al_cat("xfn_s1n135@11:", v, "rt_err_type", bh)
    ),
    al_list(
      "s1-neg-fphdr-epilogue-join-trap",
      nullptr,
      xav_pol_dump(
        "xfn_s1n136",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1n136"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{13}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "ne", int64_t{96}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{0}, int64_t{96}),
          sexp(int64_t{13}, int64_t{6}, int64_t{7}),
          sexp(int64_t{5}, "ne", "rt_err_type"),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      al_cat("xfn_s1n136@10:", v, "rt_err_type", ah)
    ),
  }, {});
}

/// Neon-Rev R225 HIGH-1 seals: a flag-only cmp/test (op 10, 13, 22, 28) of r12 or r13 in a mir-nhr function steps
/// through xav-amir-nhr-read-err instead of the xav-amir-exec-blk fast path (xav-amir-nhr-flag-read-p).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_nhr_cmp_cases() {
  const auto r12 = " R4 violation: read of unsaved/uninitialized heap reg r12";
  const auto r13 = " R4 violation: read of unsaved/uninitialized heap reg r13";
  return xav_pol_both_tiers(
    std::vector<AlVal>{
      al_list(
        "s1-neg-nhr-cmp-test-r13-oracle",
        nullptr,
        xav_pol_fns_dump(
          sexp(
            sexp(
              "xfn_s1n137",
              int64_t{2},
              int64_t{80},
              true,
              sexp(
                sexp(int64_t{0}, "xfn_s1n137"),
                sexp(int64_t{18}, int64_t{5}),
                sexp(int64_t{1}, int64_t{5}, int64_t{4}),
                sexp(int64_t{20}, int64_t{2}),
                sexp(int64_t{12}, int64_t{4}, int64_t{24}),
                sexp(int64_t{4}, int64_t{0}, int64_t{7}),
                sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
                sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
                sexp(int64_t{9}, "xfn_s1n137_leak"),
                sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
                sexp(int64_t{4}, int64_t{7}, int64_t{7}),
                sexp(int64_t{4}, int64_t{6}, int64_t{7}),
                sexp(int64_t{9}, "rt_b_cons"),
                sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
                sexp(int64_t{1}, int64_t{4}, int64_t{5}),
                sexp(int64_t{19}, int64_t{5}),
                sexp(int64_t{21})
              )
            ),
            sexp(
              "xfn_s1n137_leak",
              int64_t{0},
              int64_t{80},
              true,
              sexp(
                sexp(int64_t{0}, "xfn_s1n137_leak"),
                sexp(int64_t{4}, int64_t{9}, int64_t{0}),
                sexp(int64_t{4}, int64_t{10}, int64_t{1}),
                sexp(int64_t{0}, int64_t{9500}),
                sexp(int64_t{28}, int64_t{13}, int64_t{10}),
                sexp(int64_t{5}, "e", int64_t{9501}),
                sexp(int64_t{25}, int64_t{9}, int64_t{10}),
                sexp(int64_t{0}, int64_t{9501}),
                sexp(int64_t{23}, int64_t{10}, int64_t{10}),
                sexp(int64_t{5}, "ne", int64_t{9500}),
                sexp(int64_t{1}, int64_t{0}, int64_t{9}),
                sexp(int64_t{13}, int64_t{0}, int64_t{7}),
                sexp(int64_t{5}, "ne", "rt_err_type"),
                sexp(int64_t{18}, int64_t{5}),
                sexp(int64_t{1}, int64_t{5}, int64_t{4}),
                sexp(int64_t{20}, int64_t{1515870722}),
                sexp(int64_t{12}, int64_t{4}, int64_t{8}),
                sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{13}),
                sexp(int64_t{4}, int64_t{13}, int64_t{0}),
                sexp(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-16}),
                sexp(int64_t{1}, int64_t{4}, int64_t{5}),
                sexp(int64_t{19}, int64_t{5}),
                sexp(int64_t{21})
              )
            )
          )
        ),
        al_cat("xfn_s1n137_leak@4:", r13)
      ),
      al_list(
        "s1-neg-nhr-cmp-r12-before-save-setcc",
        nullptr,
        xav_pol_dump(
          "xfn_s1n138",
          int64_t{0},
          sexp(
            sexp(int64_t{0}, "xfn_s1n138"),
            sexp(int64_t{18}, int64_t{5}),
            sexp(int64_t{1}, int64_t{5}, int64_t{4}),
            sexp(int64_t{20}, int64_t{1515870752}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{22}, int64_t{6}, int64_t{12}),
            sexp(int64_t{140}, "l", int64_t{0}),
            sexp(int64_t{141}, int64_t{0}),
            sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
            sexp(int64_t{4}, int64_t{12}, int64_t{1}),
            sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21})
          )
        ),
        al_cat("xfn_s1n138@5:", r12)
      ),
      al_list(
        "s1-neg-nhr-cmp-imm-r12-prefix",
        nullptr,
        xav_pol_dump(
          "xfn_s1n139",
          int64_t{0},
          sexp(
            sexp(int64_t{0}, "xfn_s1n139"),
            sexp(int64_t{10}, int64_t{12}, int64_t{0}),
            sexp(int64_t{5}, "ge", int64_t{9400}),
            sexp(int64_t{18}, int64_t{5}),
            sexp(int64_t{1}, int64_t{5}, int64_t{4}),
            sexp(int64_t{20}, int64_t{1515870752}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
            sexp(int64_t{4}, int64_t{12}, int64_t{1}),
            sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21}),
            sexp(int64_t{0}, int64_t{9400}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{21})
          )
        ),
        al_cat("xfn_s1n139@1:", r12)
      ),
      al_list(
        "s1-neg-nhr-test-imm-r13-saved-unwritten",
        nullptr,
        xav_pol_dump(
          "xfn_s1n140",
          int64_t{0},
          sexp(
            sexp(int64_t{0}, "xfn_s1n140"),
            sexp(int64_t{18}, int64_t{5}),
            sexp(int64_t{1}, int64_t{5}, int64_t{4}),
            sexp(int64_t{20}, int64_t{1515870722}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{13}),
            sexp(int64_t{13}, int64_t{13}, int64_t{1}),
            sexp(int64_t{5}, "e", int64_t{9401}),
            sexp(int64_t{4}, int64_t{13}, int64_t{1}),
            sexp(int64_t{0}, int64_t{9401}),
            sexp(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-16}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{21})
          )
        ),
        al_cat("xfn_s1n140@6:", r13)
      ),
      al_list(
        "s1-neg-nhr-cmp-r13-rsi-prefix",
        nullptr,
        xav_pol_dump(
          "xfn_s1n141",
          int64_t{0},
          sexp(
            sexp(int64_t{0}, "xfn_s1n141"),
            sexp(int64_t{22}, int64_t{13}, int64_t{6}),
            sexp(int64_t{5}, "ge", int64_t{9400}),
            sexp(int64_t{18}, int64_t{5}),
            sexp(int64_t{1}, int64_t{5}, int64_t{4}),
            sexp(int64_t{20}, int64_t{1515870722}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{13}),
            sexp(int64_t{4}, int64_t{13}, int64_t{1}),
            sexp(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-16}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21}),
            sexp(int64_t{0}, int64_t{9400}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{21})
          )
        ),
        al_cat("xfn_s1n141@1:", r13)
      ),
    },
    xav_pol_neg_l1_l2_cases()
  );
}

/// Build an unprivileged AIR-bound x86-64 MIR dump with one function `fname` and instruction list `insts`.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_air_bound_dump(std::string fname, std::vector<AlVal> insts) {
  return std::vector<AlVal>{
    al_sym("xa-air-mir-dump-v2"),
    "l2-neg",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(sexp(al_sym("a"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("b0"),
          sexp(sexp(al_sym("a"), al_sym("val"))),
          sexp(al_sym("ret"), al_sym("a"))
        )
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{0},
        int64_t{16},
        true,
        insts,
        nullptr,
        sexp(al_sym("ev"), int64_t{1})
      )
    ),
  };
}

/// L1-Opus (x86-64 r12 nursery headroom) and L2-Opus (D4a privileged ops in unprivileged AIR-bound MIR in default mode).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_l1_l2_cases() {
  return al_append(xav_pol_both_tiers(
    std::vector<AlVal>{
      al_list(
        "l1-neg-x64-r12-del-limit-check",
        nullptr,
        xav_pol_dump(
          "xfn_l1n1",
          int64_t{0},
          sexp(
            sexp(int64_t{0}, "xfn_l1n1"),
            sexp(int64_t{18}, int64_t{5}),
            sexp(int64_t{1}, int64_t{5}, int64_t{4}),
            sexp(int64_t{20}, int64_t{0}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{1}, int64_t{0}, int64_t{12}),
            sexp(int64_t{11}, int64_t{12}, int64_t{16}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21})
          )
        ),
        "xfn_l1n1@6: unauthorized write to nursery pointer r12"
      ),
      al_list(
        "l1-neg-x64-r12-over-bump",
        nullptr,
        xav_pol_dump(
          "xfn_l1n2",
          int64_t{0},
          sexp(
            sexp(int64_t{0}, "xfn_l1n2"),
            sexp(int64_t{18}, int64_t{5}),
            sexp(int64_t{1}, int64_t{5}, int64_t{4}),
            sexp(int64_t{20}, int64_t{0}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{14}, int64_t{11}, int64_t{12}, int64_t{16}),
            sexp(int64_t{22}, int64_t{11}, int64_t{13}),
            sexp(int64_t{5}, "a", int64_t{9510}),
            sexp(int64_t{1}, int64_t{0}, int64_t{12}),
            sexp(int64_t{11}, int64_t{12}, int64_t{24}),
            sexp(int64_t{0}, int64_t{9510}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21})
          )
        ),
        "xfn_l1n2@9: unauthorized write to nursery pointer r12"
      ),
      al_list(
        "l1-neg-x64-r12-under-rt-alloc",
        nullptr,
        xav_pol_dump(
          "xfn_l1n3",
          int64_t{0},
          sexp(
            sexp(int64_t{0}, "xfn_l1n3"),
            sexp(int64_t{18}, int64_t{5}),
            sexp(int64_t{1}, int64_t{5}, int64_t{4}),
            sexp(int64_t{20}, int64_t{0}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{14}, int64_t{11}, int64_t{12}, int64_t{48}),
            sexp(int64_t{22}, int64_t{11}, int64_t{13}),
            sexp(int64_t{5}, "a", int64_t{9520}),
            sexp(int64_t{1}, int64_t{0}, int64_t{12}),
            sexp(int64_t{11}, int64_t{12}, int64_t{16}),
            sexp(int64_t{0}, int64_t{9521}),
            sexp(int64_t{1}, int64_t{0}, int64_t{12}),
            sexp(int64_t{11}, int64_t{12}, int64_t{32}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21}),
            sexp(int64_t{0}, int64_t{9520}),
            sexp(int64_t{4}, int64_t{7}, int64_t{24}),
            sexp(int64_t{9}, "rt_alloc"),
            sexp(int64_t{14}, int64_t{12}, int64_t{0}, int64_t{16}),
            sexp(int64_t{7}, int64_t{9521})
          )
        ),
        "xfn_l1n3@12: unauthorized write to nursery pointer r12"
      ),
      al_list(
        "l1-neg-x64-r12-under-rt-alloc-rewind",
        nullptr,
        xav_pol_dump(
          "xfn_l1n4",
          int64_t{0},
          sexp(
            sexp(int64_t{0}, "xfn_l1n4"),
            sexp(int64_t{18}, int64_t{5}),
            sexp(int64_t{1}, int64_t{5}, int64_t{4}),
            sexp(int64_t{20}, int64_t{0}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{4}, int64_t{7}, int64_t{16}),
            sexp(int64_t{9}, "rt_alloc"),
            sexp(int64_t{14}, int64_t{12}, int64_t{0}, int64_t{24}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21})
          )
        ),
        "xfn_l1n4@7: unauthorized write to nursery pointer r12"
      ),
      al_list(
        "l1-neg-x64-r12-mov-unchecked",
        nullptr,
        xav_pol_dump(
          "xfn_l1n5",
          int64_t{0},
          sexp(
            sexp(int64_t{0}, "xfn_l1n5"),
            sexp(int64_t{18}, int64_t{5}),
            sexp(int64_t{1}, int64_t{5}, int64_t{4}),
            sexp(int64_t{20}, int64_t{0}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{14}, int64_t{11}, int64_t{12}, int64_t{16}),
            sexp(int64_t{1}, int64_t{0}, int64_t{12}),
            sexp(int64_t{1}, int64_t{12}, int64_t{11}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21})
          )
        ),
        "xfn_l1n5@7: unauthorized write to nursery pointer r12"
      ),
      al_list(
        "l1-neg-x64-r12-large-rt-alloc-g2",
        nullptr,
        xav_pol_dump(
          "xfn_l1n6",
          int64_t{0},
          sexp(
            sexp(int64_t{0}, "xfn_l1n6"),
            sexp(int64_t{18}, int64_t{5}),
            sexp(int64_t{1}, int64_t{5}, int64_t{4}),
            sexp(int64_t{20}, int64_t{0}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{4}, int64_t{7}, int64_t{1048576}),
            sexp(int64_t{9}, "rt_alloc"),
            sexp(int64_t{14}, int64_t{12}, int64_t{0}, int64_t{8}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21})
          )
        ),
        "xfn_l1n6@7: unauthorized write to nursery pointer r12"
      ),
      al_list(
        "l1-neg-x64-r12-large-rt-alloc-g3",
        nullptr,
        xav_pol_dump(
          "xfn_l1n7",
          int64_t{0},
          sexp(
            sexp(int64_t{0}, "xfn_l1n7"),
            sexp(int64_t{18}, int64_t{5}),
            sexp(int64_t{1}, int64_t{5}, int64_t{4}),
            sexp(int64_t{20}, int64_t{0}),
            sexp(int64_t{12}, int64_t{4}, int64_t{8}),
            sexp(int64_t{4}, int64_t{7}, int64_t{1048576}),
            sexp(int64_t{9}, "rt_alloc"),
            sexp(int64_t{14}, int64_t{12}, int64_t{0}, int64_t{8}),
            sexp(int64_t{11}, int64_t{12}, int64_t{1048568}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{1}, int64_t{4}, int64_t{5}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21})
          )
        ),
        "xfn_l1n7@7: unauthorized write to nursery pointer r12"
      ),
    },
    {}
  ), al_append(al_list(
    al_list(
      "l2-neg-x64-unpriv-air-in",
      nullptr,
      xav_pol_air_bound_dump(
        "xfn_l2n1",
        sexp(
          sexp(int64_t{0}, "xfn_l2n1"),
          sexp(int64_t{227}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_l2n1@1: forbidden privileged ISA op in unprivileged AIR-bound MIR: 227"
    ),
    al_list(
      "l2-neg-x64-unpriv-air-wrmsr",
      nullptr,
      xav_pol_air_bound_dump(
        "xfn_l2n2",
        sexp(
          sexp(int64_t{0}, "xfn_l2n2"),
          sexp(int64_t{234}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_l2n2@1: forbidden privileged ISA op in unprivileged AIR-bound MIR: 234"
    ),
    al_list(
      "l2-neg-x64-unpriv-air-hlt-dead",
      nullptr,
      xav_pol_air_bound_dump(
        "xfn_l2n3",
        sexp(
          sexp(int64_t{0}, "xfn_l2n3"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21}),
          sexp(int64_t{237})
        )
      ),
      "xfn_l2n3@3: forbidden privileged ISA op in unprivileged AIR-bound MIR: 237"
    ),
    al_list(
      "t2-neg-x64-raw-mv-tail-rt",
      nullptr,
      sexp(
        al_sym("xa-air-mir-dump-v2"),
        "m4b",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "f_bad_mv",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-mv"))),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(al_sym("ret"), al_sym("x"), al_sym("y"))
            )
          ),
          sexp(
            al_sym("func"),
            "caller",
            sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(
                al_sym("="),
                sexp(sexp(al_sym("r0"), al_sym("val")), sexp(al_sym("r1"), al_sym("val"))),
                sexp(al_sym("call"), sexp(al_sym("sym"), al_sym("f_bad_mv")), al_sym("a"), al_sym("b")),
                sexp(
                  al_sym("attr"),
                  al_sym("abi"),
                  sexp(
                    sexp(al_sym("raw-mv")),
                    sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                    sexp(al_sym("rets"), al_sym("val"), al_sym("val"))
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("r1"))
            )
          )
        ),
        sexp(
          sexp(
            "xfn_f_bad_mv",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(sexp(int64_t{0}, "xfn_f_bad_mv"), sexp(int64_t{7}, "rt_add2")),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "f_bad_mv"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          sexp(
            "xfn_caller",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_caller"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_f_bad_mv"),
              sexp(int64_t{1}, int64_t{0}, int64_t{2}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "caller"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "xfn_caller@9: call-clobbered register passed in rax to <return>"
    ),
    al_list(
      "t2-neg-x64-raw-mv-tail-op8",
      nullptr,
      sexp(
        al_sym("xa-air-mir-dump-v2"),
        "m4b",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "f_sv",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(al_sym("block"), al_sym("entry"), nullptr, sexp(al_sym("ret"), al_sym("x")))
          ),
          sexp(
            al_sym("func"),
            "f_bad_mv",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-mv"))),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(al_sym("ret"), al_sym("x"), al_sym("y"))
            )
          ),
          sexp(
            al_sym("func"),
            "caller",
            sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(
                al_sym("="),
                sexp(sexp(al_sym("r0"), al_sym("val")), sexp(al_sym("r1"), al_sym("val"))),
                sexp(al_sym("call"), sexp(al_sym("sym"), al_sym("f_bad_mv")), al_sym("a"), al_sym("b")),
                sexp(
                  al_sym("attr"),
                  al_sym("abi"),
                  sexp(
                    sexp(al_sym("raw-mv")),
                    sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                    sexp(al_sym("rets"), al_sym("val"), al_sym("val"))
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("r1"))
            )
          )
        ),
        sexp(
          sexp(
            "xfn_f_sv",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_f_sv"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "rt_add2"),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "f_sv"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          sexp(
            "xfn_f_bad_mv",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(sexp(int64_t{0}, "xfn_f_bad_mv"), sexp(int64_t{8}, "xfn_f_sv")),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "f_bad_mv"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          sexp(
            "xfn_caller",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_caller"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_f_bad_mv"),
              sexp(int64_t{1}, int64_t{0}, int64_t{2}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "caller"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "xfn_caller@9: call-clobbered register passed in rax to <return>"
    )
  ), xav_pol_neg_t2_rmv_cases()));
}

/// Tier-2 x86-64 raw-mv indirect tail-jump (T05) and copied gs:[0] TC mv-count/mv-roots write negatives.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_t2_rmv_cases() {
  return al_append(al_list(
    al_list(
      "t2-neg-x64-raw-mv-tail-op60",
      nullptr,
      sexp(
        al_sym("xa-air-mir-dump-v2"),
        "m4b",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "f_bad_mv",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-mv"))),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(al_sym("ret"), al_sym("x"), al_sym("y"))
            )
          ),
          sexp(
            al_sym("func"),
            "sv",
            sexp(sexp(al_sym("a"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(al_sym("block"), al_sym("entry"), nullptr, sexp(al_sym("ret"), al_sym("a")))
          ),
          sexp(
            al_sym("func"),
            "caller",
            sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(
                al_sym("="),
                sexp(sexp(al_sym("r0"), al_sym("val")), sexp(al_sym("r1"), al_sym("val"))),
                sexp(al_sym("call"), sexp(al_sym("sym"), al_sym("f_bad_mv")), al_sym("a"), al_sym("b")),
                sexp(
                  al_sym("attr"),
                  al_sym("abi"),
                  sexp(
                    sexp(al_sym("raw-mv")),
                    sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                    sexp(al_sym("rets"), al_sym("val"), al_sym("val"))
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("r1"))
            )
          )
        ),
        sexp(
          sexp(
            "xfn_f_bad_mv",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_f_bad_mv"),
              sexp(int64_t{4}, int64_t{10}, int64_t{7}),
              sexp(int64_t{15}, int64_t{11}, "xfn_sv"),
              sexp(int64_t{60}, int64_t{11})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "f_bad_mv"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          sexp(
            "xfn_sv",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_sv"),
              sexp(int64_t{1}, int64_t{0}, int64_t{7}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "sv"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(al_sym("layout"), sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0})),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          sexp(
            "xfn_caller",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_caller"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_f_bad_mv"),
              sexp(int64_t{1}, int64_t{0}, int64_t{2}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "caller"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "xfn_caller@9: call-clobbered register passed in rax to <return>"
    ),
    al_list(
      "t2-neg-x64-raw-mv-tc216-gs0-copy",
      nullptr,
      sexp(
        al_sym("xa-air-mir-dump-v2"),
        "m4b",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "xfn_mv",
            sexp(sexp(al_sym("a"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), al_sym("closed-world"), al_sym("raw-mv")),
            sexp(
              al_sym("block"),
              al_sym("b0"),
              sexp(sexp(al_sym("a"), al_sym("val"))),
              sexp(al_sym("ret"), al_sym("a"), al_sym("a"))
            )
          )
        ),
        sexp(
          sexp(
            "xfn_mv",
            int64_t{0},
            int64_t{16},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_mv"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{70}, int64_t{1}, int64_t{0}),
              sexp(int64_t{3}, int64_t{1}, int64_t{216}, int64_t{0}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(al_sym("layout"), sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0})),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "xfn_mv@6: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
    ),
    al_list(
      "t2-neg-x64-raw-mv-tc240-gs0-copy",
      nullptr,
      sexp(
        al_sym("xa-air-mir-dump-v2"),
        "m4b",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "xfn_mv",
            sexp(sexp(al_sym("a"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), al_sym("closed-world"), al_sym("raw-mv")),
            sexp(
              al_sym("block"),
              al_sym("b0"),
              sexp(sexp(al_sym("a"), al_sym("val"))),
              sexp(al_sym("ret"), al_sym("a"), al_sym("a"))
            )
          )
        ),
        sexp(
          sexp(
            "xfn_mv",
            int64_t{0},
            int64_t{16},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_mv"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{16}),
              sexp(int64_t{70}, int64_t{1}, int64_t{0}),
              sexp(int64_t{3}, int64_t{1}, int64_t{240}, int64_t{0}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(al_sym("layout"), sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0})),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "xfn_mv@6: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
    )
  ), al_append(xav_pol_neg_bsx_fpx_cases(), al_append(xav_pol_neg_t2_wrs_zgrd_cases(), al_append(xav_t2_neg_r1074_loop_phi_cases(), al_append(xav_pol_neg_bsx_nz_prespill_cases(), al_append(xav_pol_neg_fx_flag_slot_cases(), xav_pol_neg_fxret_adr_cases()))))));
}

/// Negative controls for raw-mv `rt_x64_wr_slow`/`$f64` clobber seeding and `xav-zero-guard-shape` flag/cc bounds.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_t2_wrs_zgrd_cases() {
  return std::vector<AlVal>{
    al_list(
      "t2-neg-x64-raw-mv-wr-slow-clobbers-r11",
      nullptr,
      sexp(
        al_sym("xa-air-mir-dump-v2"),
        "m4b",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "f_wrs_bad",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-mv"))),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(al_sym("ret"), al_sym("x"), al_sym("y"))
            )
          ),
          sexp(
            al_sym("func"),
            "caller",
            sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(
                al_sym("="),
                sexp(sexp(al_sym("r0"), al_sym("val")), sexp(al_sym("r1"), al_sym("val"))),
                sexp(al_sym("call"), sexp(al_sym("sym"), al_sym("f_wrs_bad")), al_sym("a"), al_sym("b")),
                sexp(
                  al_sym("attr"),
                  al_sym("abi"),
                  sexp(
                    sexp(al_sym("raw-mv")),
                    sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                    sexp(al_sym("rets"), al_sym("val"), al_sym("val"))
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("r1"))
            )
          )
        ),
        sexp(
          sexp(
            "xfn_f_wrs_bad",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_f_wrs_bad"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{4}, int64_t{11}, int64_t{0}),
              sexp(int64_t{1}, int64_t{10}, int64_t{7}),
              sexp(int64_t{9}, "rt_x64_wr_slow"),
              sexp(int64_t{1}, int64_t{0}, int64_t{7}),
              sexp(int64_t{1}, int64_t{2}, int64_t{11}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "f_wrs_bad"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          sexp(
            "xfn_caller",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_caller"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_f_wrs_bad"),
              sexp(int64_t{1}, int64_t{0}, int64_t{2}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "caller"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "xfn_caller@9: call-clobbered register passed in rax to <return>"
    ),
    al_list(
      "t2-neg-x64-raw-mv-f64-clobbers-rax",
      nullptr,
      sexp(
        al_sym("xa-air-mir-dump-v2"),
        "m4b",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "f_dbl$f64",
            sexp(sexp(al_sym("x"), al_sym("f64"))),
            al_sym("->"),
            sexp(al_sym("f64")),
            sexp(al_sym("block"), al_sym("entry"), nullptr, sexp(al_sym("ret"), al_sym("x")))
          ),
          sexp(
            al_sym("func"),
            "caller",
            sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(
                al_sym("="),
                sexp(sexp(al_sym("r0"), al_sym("val")), sexp(al_sym("r1"), al_sym("val"))),
                sexp(al_sym("call"), sexp(al_sym("sym"), al_sym("f_rmv_f64")), al_sym("a"), al_sym("b")),
                sexp(
                  al_sym("attr"),
                  al_sym("abi"),
                  sexp(
                    sexp(al_sym("raw-mv")),
                    sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                    sexp(al_sym("rets"), al_sym("val"), al_sym("val"))
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("r1"))
            )
          ),
          sexp(
            al_sym("func"),
            "f_rmv_f64",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-mv"))),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(al_sym("ret"), al_sym("x"), al_sym("y"))
            )
          )
        ),
        sexp(
          sexp(
            "xfn_f_dbl$f64",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_f_dbl$f64"),
              sexp(int64_t{168}, int64_t{0}, int64_t{0}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "f_dbl$f64"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("f64")),
                  sexp(al_sym("rets"), al_sym("f64")),
                  al_sym("legacy")
                ),
                sexp(al_sym("layout"), sexp(int64_t{0}, al_sym("f64"), al_sym("fp"), al_sym("xmm0"))),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          sexp(
            "xfn_caller",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_caller"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_f_rmv_f64"),
              sexp(int64_t{1}, int64_t{0}, int64_t{2}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "caller"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          sexp(
            "xfn_f_rmv_f64",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_f_rmv_f64"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_f_dbl$f64"),
              sexp(int64_t{4}, int64_t{2}, int64_t{0}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "f_rmv_f64"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "xfn_caller@9: call-clobbered register passed in rax to <return>"
    ),
    al_list(
      "zgrd-neg-and-rr-ucomisd-clobbers-flags",
      nullptr,
      xav_pol_dump(
        "xfn_zgn1",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_zgn1"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{4}, int64_t{2}, int64_t{1}),
          sexp(int64_t{4}, int64_t{1}, int64_t{3}),
          sexp(int64_t{26}, int64_t{2}, int64_t{1}),
          sexp(int64_t{91}, int64_t{0}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9610}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, int64_t{9610}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{2}),
          sexp(int64_t{4}, int64_t{7}, int64_t{16}),
          sexp(int64_t{9}, "rt_alloc"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_zgn1@17: R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "zgrd-neg-setg-movzx-jge-wrong-cc",
      nullptr,
      xav_pol_dump(
        "xfn_zgn2",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_zgn2"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{1}, int64_t{1}, int64_t{7}),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{140}, "g", int64_t{1}),
          sexp(int64_t{141}, int64_t{1}),
          sexp(int64_t{5}, "ge", int64_t{9611}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, int64_t{9611}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{1}),
          sexp(int64_t{4}, int64_t{7}, int64_t{16}),
          sexp(int64_t{9}, "rt_alloc"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_zgn2@17: R1 violation: raw/uninit value live in GC-root slot"
    ),
  };
}

/// Negative regressions for bsf/bsr+cmove call-clobber hygiene and MIR-level FMA3/F16C (215/216/225/226) guards.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_bsx_fpx_cases() {
  const auto cal = al_list(
    "xfn_bsxc_h",
    int64_t{0},
    int64_t{0},
    true,
    sexp(
      sexp(int64_t{0}, "xfn_bsxc_h"),
      sexp(int64_t{4}, int64_t{0}, int64_t{7}),
      sexp(int64_t{21})
    )
  );
  return std::vector<AlVal>{
    al_list(
      "bsx-neg-clob-bsr-cmovne-rsi",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bsxc_n1",
            int64_t{0},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bsxc_n1"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_bsxc_h"),
              sexp(int64_t{4}, int64_t{7}, int64_t{24}),
              sexp(int64_t{4}, int64_t{11}, int64_t{127}),
              sexp(int64_t{139}, int64_t{6}, int64_t{7}),
              sexp(int64_t{76}, "ne", int64_t{6}, int64_t{11}),
              sexp(int64_t{34}, int64_t{6}, int64_t{3}),
              sexp(int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      ),
      "xfn_bsxc_n1@12: call-clobbered register passed in rsi to rt_b_vec_ref"
    ),
    al_list(
      "bsx-neg-clob-bsr-dead-src",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bsxc_n2",
            int64_t{0},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bsxc_n2"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_bsxc_h"),
              sexp(int64_t{4}, int64_t{11}, int64_t{127}),
              sexp(int64_t{139}, int64_t{6}, int64_t{2}),
              sexp(int64_t{76}, "e", int64_t{6}, int64_t{11}),
              sexp(int64_t{34}, int64_t{6}, int64_t{3}),
              sexp(int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      ),
      "xfn_bsxc_n2@11: call-clobbered register passed in rsi to rt_b_vec_ref"
    ),
    al_list(
      "bsx-neg-clob-bsr-dead-cmov-src",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bsxc_n3",
            int64_t{0},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bsxc_n3"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_bsxc_h"),
              sexp(int64_t{4}, int64_t{7}, int64_t{24}),
              sexp(int64_t{139}, int64_t{6}, int64_t{7}),
              sexp(int64_t{76}, "e", int64_t{6}, int64_t{1}),
              sexp(int64_t{34}, int64_t{6}, int64_t{3}),
              sexp(int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      ),
      "xfn_bsxc_n3@11: call-clobbered register passed in rsi to rt_b_vec_ref"
    ),
    al_list(
      "bsx-neg-clob-bsr-self-src",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bsxc_n4",
            int64_t{0},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bsxc_n4"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_bsxc_h"),
              sexp(int64_t{4}, int64_t{11}, int64_t{127}),
              sexp(int64_t{139}, int64_t{6}, int64_t{6}),
              sexp(int64_t{76}, "e", int64_t{6}, int64_t{11}),
              sexp(int64_t{34}, int64_t{6}, int64_t{3}),
              sexp(int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      ),
      "xfn_bsxc_n4@11: call-clobbered register passed in rsi to rt_b_vec_ref"
    ),
    al_list(
      "fpx-neg-unguarded-f16c",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n1",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n1"),
          sexp(int64_t{225}, int64_t{0}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n1@1: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "fpx-neg-unguarded-fma3",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n2",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n2"),
          sexp(int64_t{215}, int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n2@1: numeric SIMD opcode 215 requires proven rt_has_avx2_fma guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "fpx-neg-wrong-flag-fma-for-f16c",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n3",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n3"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_avx2_fma"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9201}),
          sexp(int64_t{225}, int64_t{0}, int64_t{0}),
          sexp(int64_t{0}, int64_t{9201}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n3@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "fpx-neg-wrong-flag-f16c-for-fma",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n4",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n4"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_f16c"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9202}),
          sexp(int64_t{215}, int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(int64_t{0}, int64_t{9202}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n4@4: numeric SIMD opcode 215 requires proven rt_has_avx2_fma guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "fpx-neg-inverted-branch-f16c",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n5",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n5"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_f16c"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "ne", int64_t{9203}),
          sexp(int64_t{225}, int64_t{0}, int64_t{0}),
          sexp(int64_t{0}, int64_t{9203}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n5@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "fpx-neg-clobbered-flags-f16c",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n6",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n6"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_f16c"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{11}, int64_t{2}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9204}),
          sexp(int64_t{225}, int64_t{0}, int64_t{0}),
          sexp(int64_t{0}, int64_t{9204}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n6@5: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "fpx-neg-join-bypass-f16c",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n7",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n7"),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", int64_t{9205}),
          sexp(int64_t{16}, int64_t{1}, "rt_has_f16c"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9206}),
          sexp(int64_t{0}, int64_t{9205}),
          sexp(int64_t{225}, int64_t{0}, int64_t{0}),
          sexp(int64_t{0}, int64_t{9206}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n7@7: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "fpx-neg-unreachable-f16c",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n8",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n8"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, int64_t{9207}),
          sexp(int64_t{225}, int64_t{0}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n8@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "fpx-neg-unguarded-sse41",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n9",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n9"),
          sexp(int64_t{262}, int64_t{0}, int64_t{1}, int64_t{9}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n9@1: numeric SIMD opcode 262 requires proven rt_has_sse41 guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "fpx-neg-wrong-flag-f16c-for-sse41",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n10",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n10"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_f16c"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9208}),
          sexp(int64_t{262}, int64_t{0}, int64_t{1}, int64_t{9}),
          sexp(int64_t{0}, int64_t{9208}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n10@4: numeric SIMD opcode 262 requires proven rt_has_sse41 guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "fpx-neg-wrong-flag-sse41-for-f16c",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n11",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n11"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_sse41"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9209}),
          sexp(int64_t{225}, int64_t{0}, int64_t{0}),
          sexp(int64_t{0}, int64_t{9209}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n11@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "wrslow-neg-raw-r10-gc-slot",
      true,
      xav_pol_dump(
        "xfn_wrs_n1",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_wrs_n1"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{10}, int64_t{4096}),
          sexp(int64_t{9}, "rt_x64_wr_slow"),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
          sexp(int64_t{4}, int64_t{7}, int64_t{7}),
          sexp(int64_t{4}, int64_t{6}, int64_t{7}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_wrs_n1@10: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
    ),
    al_list(
      "wrslow-neg-dead-r11-deref",
      true,
      xav_pol_dump(
        "xfn_wrs_n2",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_wrs_n2"),
          sexp(int64_t{4}, int64_t{10}, int64_t{4096}),
          sexp(int64_t{9}, "rt_x64_wr_slow"),
          sexp(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_wrs_n2@3: memory access through call-clobbered register r11"
    ),
    al_list(
      "wrslow-neg-tc-ptr-in-r10",
      true,
      xav_pol_dump(
        "xfn_wrs_n3",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_wrs_n3"),
          sexp(int64_t{70}, int64_t{10}, int64_t{0}),
          sexp(int64_t{9}, "rt_x64_wr_slow"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_wrs_n3@2: thread-context pointer passed in r10 to rt_x64_wr_slow"
    ),
    al_list(
      "wrslow-neg-frame-ptr-in-r10",
      true,
      xav_pol_dump(
        "xfn_wrs_n4",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_wrs_n4"),
          sexp(int64_t{1}, int64_t{10}, int64_t{4}),
          sexp(int64_t{9}, "rt_x64_wr_slow"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_wrs_n4@2: frame pointer passed in r10 to rt_x64_wr_slow"
    ),
    al_list(
      "wrslow-neg-forbid-lea-rip",
      true,
      xav_pol_dump(
        "xfn_wrs_n5",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_wrs_n5"),
          sexp(int64_t{15}, int64_t{0}, "rt_x64_wr_slow"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_wrs_n5@1: forbidden lea-rip of trap/unwind/non-local label: rt_x64_wr_slow"
    ),
    al_list(
      "wrslow-neg-forbid-jmp",
      true,
      xav_pol_dump(
        "xfn_wrs_n6",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_wrs_n6"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{4}, int64_t{10}, int64_t{4096}),
          sexp(int64_t{7}, "rt_x64_wr_slow")
        )
      ),
      "xfn_wrs_n6@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
    ),
    al_list(
      "wrslow-neg-forbid-jmp-short",
      true,
      xav_pol_dump(
        "xfn_wrs_n7",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_wrs_n7"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{4}, int64_t{10}, int64_t{4096}),
          sexp(int64_t{8}, "rt_x64_wr_slow")
        )
      ),
      "xfn_wrs_n7@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
    ),
    al_list(
      "wrslow-neg-forbid-jcc",
      true,
      xav_pol_dump(
        "xfn_wrs_n8",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_wrs_n8"),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", "rt_x64_wr_slow"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_wrs_n8@2: forbidden conditional branch to call-only runtime leaf: rt_x64_wr_slow"
    ),
    al_list(
      "wrslow-neg-forbid-quad-lbl",
      true,
      xav_pol_dump(
        "xfn_wrs_n9",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_wrs_n9"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21}),
          sexp(int64_t{47}, "rt_x64_wr_slow")
        )
      ),
      "xfn_wrs_n9@3: quad-label data word names a non-entry code label or forbidden runtime label: rt_x64_wr_slow"
    ),
    al_list(
      "wrslow-neg-tail-tc-escape",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_wrs_tc_cal",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_wrs_tc_cal"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
              sexp(int64_t{9}, "xfn_wrs_tc_lau"),
              sexp(int64_t{4}, int64_t{1}, int64_t{0}),
              sexp(int64_t{3}, int64_t{0}, int64_t{320}, int64_t{1}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{21})
            )
          ),
          al_list(
            "xfn_wrs_tc_lau",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_wrs_tc_lau"),
              sexp(int64_t{70}, int64_t{0}, int64_t{0}),
              sexp(int64_t{4}, int64_t{10}, int64_t{4096}),
              sexp(int64_t{7}, "rt_x64_wr_slow")
            )
          )
        )
      ),
      "xfn_wrs_tc_lau@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
    ),
    al_list(
      "wrslow-neg-tail-fp-launder",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_wrs_fp_cal",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_wrs_fp_cal"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_wrs_fp_lau"),
              sexp(int64_t{4}, int64_t{1}, int64_t{7}),
              sexp(int64_t{3}, int64_t{0}, int64_t{-64}, int64_t{1}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{21})
            )
          ),
          al_list(
            "xfn_wrs_fp_lau",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_wrs_fp_lau"),
              sexp(int64_t{1}, int64_t{0}, int64_t{4}),
              sexp(int64_t{4}, int64_t{10}, int64_t{4096}),
              sexp(int64_t{7}, "rt_x64_wr_slow")
            )
          )
        )
      ),
      "xfn_wrs_fp_lau@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
    ),
    al_list(
      "fpx-neg-unguarded-avx512-vpmullq",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n12",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n12"),
          sexp(int64_t{264}, int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n12@1: numeric SIMD opcode 264 requires proven rt_has_avx512vl_dq guard or byte-grounded CPU feature evidence"
    ),
    al_list(
      "fpx-neg-wrong-flag-avx2-for-avx512-vprolq",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_n13",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_n13"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_avx2_fma"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9210}),
          sexp(int64_t{265}, int64_t{0}, int64_t{1}, int64_t{31}),
          sexp(int64_t{0}, int64_t{9210}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_fpx_n13@4: numeric SIMD opcode 265 requires proven rt_has_avx512vl_dq guard or byte-grounded CPU feature evidence"
    ),
  };
}

/// Positive regressions for bsf/bsr+cmove call-clobber hygiene and MIR-level FMA3/F16C (215/216/225/226) guards.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_bsx_fpx_cases() {
  const auto cal = al_list(
    "xfn_bsxc_hp",
    int64_t{0},
    int64_t{0},
    true,
    sexp(
      sexp(int64_t{0}, "xfn_bsxc_hp"),
      sexp(int64_t{4}, int64_t{0}, int64_t{7}),
      sexp(int64_t{21})
    )
  );
  return std::vector<AlVal>{
    al_list(
      "bsx-pos-clob-bsr-cmove-rsi-vec-ref",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bsxc_p1",
            int64_t{0},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bsxc_p1"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_bsxc_hp"),
              sexp(int64_t{4}, int64_t{7}, int64_t{24}),
              sexp(int64_t{4}, int64_t{11}, int64_t{127}),
              sexp(int64_t{139}, int64_t{6}, int64_t{7}),
              sexp(int64_t{76}, "e", int64_t{6}, int64_t{11}),
              sexp(int64_t{34}, int64_t{6}, int64_t{3}),
              sexp(int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      )
    ),
    al_list(
      "bsx-pos-clob-bsf-cmove-rsi-vec-ref",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bsxc_p2",
            int64_t{0},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bsxc_p2"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_bsxc_hp"),
              sexp(int64_t{4}, int64_t{7}, int64_t{24}),
              sexp(int64_t{4}, int64_t{11}, int64_t{127}),
              sexp(int64_t{78}, int64_t{6}, int64_t{7}),
              sexp(int64_t{76}, "e", int64_t{6}, int64_t{11}),
              sexp(int64_t{34}, int64_t{6}, int64_t{3}),
              sexp(int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      )
    ),
    al_list(
      "fpx-pos-f16c-widen-guarded-je",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_p1",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_p1"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_f16c"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9101}),
          sexp(int64_t{225}, int64_t{0}, int64_t{0}),
          sexp(int64_t{0}, int64_t{9101}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "fpx-pos-f16c-narrow-guarded-je",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_p2",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_p2"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_f16c"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9102}),
          sexp(int64_t{226}, int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(int64_t{0}, int64_t{9102}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "fpx-pos-fma3-guarded-cmp0-jne",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_p3",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_p3"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_avx2_fma"),
          sexp(int64_t{10}, int64_t{1}, int64_t{0}),
          sexp(int64_t{5}, "ne", int64_t{9103}),
          sexp(int64_t{7}, int64_t{9104}),
          sexp(int64_t{0}, int64_t{9103}),
          sexp(int64_t{215}, int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(int64_t{0}, int64_t{9104}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "fpx-pos-sse41-roundsd-guarded-je",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_p4",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_p4"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_sse41"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9105}),
          sexp(int64_t{262}, int64_t{0}, int64_t{1}, int64_t{9}),
          sexp(int64_t{0}, int64_t{9105}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "wrslow-pos-frameless-preserves-rax",
      true,
      xav_pol_dump(
        "xfn_wrs_p1",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_wrs_p1"),
          sexp(int64_t{1}, int64_t{0}, int64_t{7}),
          sexp(int64_t{4}, int64_t{10}, int64_t{4096}),
          sexp(int64_t{9}, "rt_x64_wr_slow"),
          sexp(int64_t{28}, int64_t{10}, int64_t{10}),
          sexp(int64_t{5}, "e", int64_t{9210}),
          sexp(int64_t{0}, int64_t{9210}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "wrslow-pos-framed-preserves-gc-tagged",
      true,
      xav_pol_dump(
        "xfn_wrs_p2",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_wrs_p2"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{4}, int64_t{10}, int64_t{4096}),
          sexp(int64_t{9}, "rt_x64_wr_slow"),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          sexp(int64_t{4}, int64_t{7}, int64_t{7}),
          sexp(int64_t{4}, int64_t{6}, int64_t{7}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "fpx-pos-avx512-vpmullq-vprolq-guarded-je",
      nullptr,
      xav_pol_dump(
        "xfn_fpx_p5",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_fpx_p5"),
          sexp(int64_t{16}, int64_t{1}, "rt_has_avx512vl_dq"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{9106}),
          sexp(int64_t{264}, int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(int64_t{265}, int64_t{0}, int64_t{0}, int64_t{31}),
          sexp(int64_t{0}, int64_t{9106}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "avx2-pos-cmp-movemask-268-272",
      true,
      xav_pol_dump(
        "xfn_avxc_p1",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_avxc_p1"),
          sexp(int64_t{113}, int64_t{4}, int64_t{4}, int64_t{4}),
          sexp(int64_t{113}, int64_t{8}, int64_t{8}, int64_t{8}),
          sexp(int64_t{113}, int64_t{10}, int64_t{10}, int64_t{10}),
          sexp(int64_t{113}, int64_t{12}, int64_t{12}, int64_t{12}),
          sexp(int64_t{268}, int64_t{15}, int64_t{8}, int64_t{12}),
          sexp(int64_t{269}, int64_t{0}, int64_t{15}, int64_t{8}),
          sexp(int64_t{270}, int64_t{10}, int64_t{4}, int64_t{10}, int64_t{0}),
          sexp(int64_t{270}, int64_t{10}, int64_t{4}, int64_t{10}, int64_t{1}),
          sexp(int64_t{270}, int64_t{15}, int64_t{8}, int64_t{0}, int64_t{31}),
          sexp(int64_t{271}, int64_t{11}, int64_t{10}),
          sexp(int64_t{272}, int64_t{11}, int64_t{10}),
          sexp(int64_t{105}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      )
    ),
  };
}

/// Positive twins: a mir-nhr function compares its saved, fully written r12 in every cmp/test form, a GC function's
/// nursery compares keep the fast path, a trap while rbp still names the caller's frame (after `push rbp`) or after the
/// second prologue's push-i, a prologue path joining an epilogue path at `pop rbp`, and the compiler's trap frame
/// `push rbp; mov rbp, rsp; call trap`, whose return address fills `[rbp-8]` (over a planted word too), still verify.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_s1_nhr_fphdr_cases() {
  return al_append(al_list(
    al_list(
      "s1-pos-fphdr-leaf-trap-frame",
      true,
      xav_pol_dump(
        "xfn_s1p34",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1p34"),
          sexp(int64_t{13}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "ne", int64_t{97}),
          sexp(int64_t{1}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, int64_t{97}),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{9}, "rt_err_not_num"),
          sexp(int64_t{75})
        )
      )
    ),
    al_list(
      "s1-pos-fphdr-trap-call-overwrites-planted-word",
      true,
      xav_pol_dump(
        "xfn_s1p35",
        int64_t{0},
        xav_pol_fphdr_plant_insts(
          "xfn_s1p35",
          sexp(sexp(int64_t{9}, "rt_err_type"), sexp(int64_t{75}))
        )
      )
    ),
    al_list(
      "s1-pos-nhr-cmp-saved-written-r12",
      true,
      xav_pol_dump(
        "xfn_s1p29",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1p29"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1515870752}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
          sexp(int64_t{1}, int64_t{12}, int64_t{7}),
          sexp(int64_t{22}, int64_t{12}, int64_t{6}),
          sexp(int64_t{28}, int64_t{12}, int64_t{12}),
          sexp(int64_t{10}, int64_t{12}, int64_t{5}),
          sexp(int64_t{13}, int64_t{12}, int64_t{1}),
          sexp(int64_t{5}, "e", int64_t{93}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{0}, int64_t{93}),
          sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-gc-nursery-cmp-r12-r13",
      true,
      xav_pol_dump(
        "xfn_s1p30",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_s1p30"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          sexp(int64_t{22}, int64_t{12}, int64_t{13}),
          sexp(int64_t{28}, int64_t{13}, int64_t{13}),
          sexp(int64_t{10}, int64_t{13}, int64_t{0}),
          sexp(int64_t{13}, int64_t{12}, int64_t{7}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-fphdr-trap-after-push-rbp",
      true,
      xav_pol_dump(
        "xfn_s1p31",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1p31"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{13}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "ne", "rt_err_type"),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-fphdr-trap-after-reframe-push-i",
      true,
      xav_pol_dump(
        "xfn_s1p32",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1p32"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{13}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "ne", "rt_err_type"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-fphdr-epilogue-join-pop-rbp",
      true,
      xav_pol_dump(
        "xfn_s1p33",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_s1p33"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{13}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "ne", int64_t{96}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{0}, int64_t{96}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "l1-pos-x64-r12-batch-headroom",
      true,
      xav_pol_dump(
        "xfn_l1p1",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_l1p1"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{14}, int64_t{11}, int64_t{12}, int64_t{48}),
          sexp(int64_t{22}, int64_t{11}, int64_t{13}),
          sexp(int64_t{5}, "a", int64_t{9530}),
          sexp(int64_t{1}, int64_t{0}, int64_t{12}),
          sexp(int64_t{11}, int64_t{12}, int64_t{16}),
          sexp(int64_t{0}, int64_t{9531}),
          sexp(int64_t{1}, int64_t{0}, int64_t{12}),
          sexp(int64_t{11}, int64_t{12}, int64_t{32}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, int64_t{9530}),
          sexp(int64_t{4}, int64_t{7}, int64_t{48}),
          sexp(int64_t{9}, "rt_alloc"),
          sexp(int64_t{14}, int64_t{12}, int64_t{0}, int64_t{16}),
          sexp(int64_t{7}, int64_t{9531})
        )
      )
    ),
    al_list(
      "s1-pos-r387-compact-entry-sguard",
      nullptr,
      xav_pol_dump(
        "xfn_r387p1",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_r387p1"),
          sexp(int64_t{70}, int64_t{11}, int64_t{504}),
          sexp(int64_t{22}, int64_t{4}, int64_t{11}),
          sexp(int64_t{5}, "be", "rt_sb_stack_err"),
          sexp(int64_t{18}, int64_t{14}),
          sexp(int64_t{18}, int64_t{15}),
          sexp(int64_t{18}, int64_t{12}),
          sexp(int64_t{18}, int64_t{13}),
          sexp(int64_t{4}, int64_t{12}, int64_t{16}),
          sexp(int64_t{4}, int64_t{13}, int64_t{8}),
          sexp(int64_t{1}, int64_t{0}, int64_t{12}),
          sexp(int64_t{19}, int64_t{13}),
          sexp(int64_t{19}, int64_t{12}),
          sexp(int64_t{19}, int64_t{15}),
          sexp(int64_t{19}, int64_t{14}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "s1-pos-r387-framed-calls-compact-entry-sguard",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_r387p2_top",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_r387p2_top"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1515870755}),
              sexp(int64_t{12}, int64_t{4}, int64_t{24}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              sexp(int64_t{4}, int64_t{12}, int64_t{16}),
              sexp(int64_t{9}, "xfn_r387p2_leaf"),
              sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          al_list(
            "xfn_r387p2_leaf",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_r387p2_leaf"),
              sexp(int64_t{70}, int64_t{11}, int64_t{504}),
              sexp(int64_t{22}, int64_t{4}, int64_t{11}),
              sexp(int64_t{5}, "be", "rt_sb_stack_err"),
              sexp(int64_t{18}, int64_t{12}),
              sexp(int64_t{4}, int64_t{12}, int64_t{16}),
              sexp(int64_t{1}, int64_t{0}, int64_t{12}),
              sexp(int64_t{19}, int64_t{12}),
              sexp(int64_t{21})
            )
          )
        )
      )
    )
  ), al_append(xav_pol_pos_bsx_fpx_cases(), al_append(xav_pol_pos_t2_wrs_zgrd_cases(), al_append(xav_t2_pos_r1074_loop_phi_cases(), al_append(xav_pol_pos_bsx_nz_prespill_cases(), al_append(xav_pol_pos_fx_flag_slot_cases(), xav_pol_pos_fxret_adr_cases()))))));
}

/// Positive regressions for raw-mv `rt_x64_wr_slow`/`rax-only`/`cca-set`/`setcc+movzx` seeding, `rt_x64_wr_slow`
/// `aux.fx` preservation, and `xav-zero-guard-shape` (`and-rr` + pure XMM `pxor` + full x86-64 `setcc` cc-negation).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_t2_wrs_zgrd_cases() {
  return std::vector<AlVal>{
    al_list(
      "t2-pos-x64-raw-mv-wr-slow-gc-slot",
      nullptr,
      sexp(
        al_sym("xa-air-mir-dump-v2"),
        "m4b",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "f_wrs_mv",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-mv"))),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(al_sym("ret"), al_sym("x"), al_sym("y"), al_sym("x"))
            )
          ),
          sexp(
            al_sym("func"),
            "caller",
            sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(
                al_sym("="),
                sexp(
                  sexp(al_sym("r0"), al_sym("val")),
                  sexp(al_sym("r1"), al_sym("val")),
                  sexp(al_sym("r2"), al_sym("val"))
                ),
                sexp(al_sym("call"), sexp(al_sym("sym"), al_sym("f_wrs_mv")), al_sym("a"), al_sym("b")),
                sexp(
                  al_sym("attr"),
                  al_sym("abi"),
                  sexp(
                    sexp(al_sym("raw-mv")),
                    sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                    sexp(al_sym("rets"), al_sym("val"), al_sym("val"), al_sym("val"))
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("r2"))
            )
          )
        ),
        sexp(
          sexp(
            "xfn_f_wrs_mv",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_f_wrs_mv"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{1}, int64_t{0}, int64_t{7}),
              sexp(int64_t{1}, int64_t{10}, int64_t{7}),
              sexp(int64_t{9}, "rt_x64_wr_slow"),
              sexp(int64_t{28}, int64_t{10}, int64_t{10}),
              sexp(int64_t{140}, "e", int64_t{1}),
              sexp(int64_t{141}, int64_t{1}),
              sexp(int64_t{34}, int64_t{1}, int64_t{3}),
              sexp(int64_t{1}, int64_t{2}, int64_t{6}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "f_wrs_mv"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          sexp(
            "xfn_caller",
            int64_t{3},
            int64_t{48},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_caller"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{3}),
              sexp(int64_t{20}, int64_t{7}),
              sexp(int64_t{20}, int64_t{7}),
              sexp(int64_t{20}, int64_t{7}),
              sexp(int64_t{9}, "xfn_f_wrs_mv"),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{1}),
              sexp(int64_t{4}, int64_t{7}, int64_t{16}),
              sexp(int64_t{9}, "rt_alloc"),
              sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-32}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "caller"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      )
    ),
    al_list(
      "t2-pos-x64-raw-mv-rax-only-and-cca",
      nullptr,
      sexp(
        al_sym("xa-air-mir-dump-v2"),
        "m4b",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "f_rt_mv",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-mv"))),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(al_sym("ret"), al_sym("x"), al_sym("y"))
            )
          ),
          sexp(
            al_sym("func"),
            "caller",
            sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              nullptr,
              sexp(
                al_sym("="),
                sexp(sexp(al_sym("r0"), al_sym("val")), sexp(al_sym("r1"), al_sym("val"))),
                sexp(al_sym("call"), sexp(al_sym("sym"), al_sym("f_rt_mv")), al_sym("a"), al_sym("b")),
                sexp(
                  al_sym("attr"),
                  al_sym("abi"),
                  sexp(
                    sexp(al_sym("raw-mv")),
                    sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                    sexp(al_sym("rets"), al_sym("val"), al_sym("val"))
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("r1"))
            )
          )
        ),
        sexp(
          sexp(
            "xfn_f_rt_mv",
            int64_t{0},
            int64_t{0},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_f_rt_mv"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{1}, int64_t{8}, int64_t{6}),
              sexp(int64_t{9}, "rt_b_vec_len"),
              sexp(int64_t{9}, "rt_cmp"),
              sexp(int64_t{1}, int64_t{2}, int64_t{8}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "f_rt_mv"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          ),
          sexp(
            "xfn_caller",
            int64_t{1},
            int64_t{32},
            int64_t{0},
            sexp(
              sexp(int64_t{0}, "xfn_caller"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{20}, int64_t{7}),
              sexp(int64_t{9}, "xfn_f_rt_mv"),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{2}),
              sexp(int64_t{4}, int64_t{7}, int64_t{16}),
              sexp(int64_t{9}, "rt_alloc"),
              sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(al_sym("air-fn"), "caller"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val")),
                  al_sym("legacy")
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      )
    ),
    al_list(
      "wrs-pos-preserves-aux-fx",
      nullptr,
      xav_pol_dump(
        "xfn_wrsp1",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_wrsp1"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{4}, int64_t{8}, int64_t{16}),
          sexp(int64_t{1}, int64_t{10}, int64_t{7}),
          sexp(int64_t{9}, "rt_x64_wr_slow"),
          sexp(int64_t{4}, int64_t{1}, int64_t{3}),
          sexp(int64_t{37}, int64_t{8}, int64_t{1}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{8}),
          sexp(int64_t{4}, int64_t{7}, int64_t{16}),
          sexp(int64_t{9}, "rt_alloc"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "zgrd-pos-and-rr-pxor-je",
      nullptr,
      xav_pol_dump(
        "xfn_zgp1",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_zgp1"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{4}, int64_t{2}, int64_t{1}),
          sexp(int64_t{4}, int64_t{1}, int64_t{3}),
          sexp(int64_t{26}, int64_t{2}, int64_t{1}),
          sexp(int64_t{168}, int64_t{2}, int64_t{2}),
          sexp(int64_t{5}, "e", int64_t{9601}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, int64_t{9601}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{2}),
          sexp(int64_t{4}, int64_t{7}, int64_t{16}),
          sexp(int64_t{9}, "rt_alloc"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "zgrd-pos-setg-movzx-jle",
      nullptr,
      xav_pol_dump(
        "xfn_zgp2",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_zgp2"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{1}, int64_t{1}, int64_t{7}),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{140}, "g", int64_t{1}),
          sexp(int64_t{141}, int64_t{1}),
          sexp(int64_t{5}, "le", int64_t{9602}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, int64_t{9602}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{1}),
          sexp(int64_t{4}, int64_t{7}, int64_t{16}),
          sexp(int64_t{9}, "rt_alloc"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "fx-pos-and7-gap-intervening-op",
      nullptr,
      xav_pol_dump(
        "xfn_zgp3",
        int64_t{2},
        sexp(
          sexp(int64_t{0}, "xfn_zgp3"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{2}),
          sexp(int64_t{18}, int64_t{3}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{12}, int64_t{4}, int64_t{32}),
          sexp(int64_t{2}, int64_t{6}, int64_t{7}, int64_t{0}),
          sexp(int64_t{1}, int64_t{0}, int64_t{6}),
          sexp(int64_t{31}, int64_t{0}, int64_t{7}),
          sexp(int64_t{4}, int64_t{1}, int64_t{8}),
          sexp(int64_t{28}, int64_t{0}, int64_t{0}),
          sexp(int64_t{5}, "ne", int64_t{9603}),
          sexp(int64_t{14}, int64_t{2}, int64_t{6}, int64_t{-8}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
          sexp(int64_t{4}, int64_t{7}, int64_t{7}),
          sexp(int64_t{4}, int64_t{6}, int64_t{7}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{0}, int64_t{9603}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
  };
}

/// Positive regressions for pre-spill closure-guard alias preservation across GS/ALU/running-GC ops, NHR `bsf+cmove`
/// full-def on `r13`, must-nonzero `bsf`/`bsr` guards (`sar`/`xor` + `je`), and zero-polarity tag-7 fixnum implications.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_bsx_nz_prespill_cases() {
  const auto cal = al_list(
    "xfn_bnzp_h",
    int64_t{0},
    int64_t{0},
    true,
    sexp(
      sexp(int64_t{0}, "xfn_bnzp_h"),
      sexp(int64_t{4}, int64_t{0}, int64_t{7}),
      sexp(int64_t{21})
    )
  );
  return std::vector<AlVal>{
    al_list(
      "clo-pos-prespill-gs-imul-gcd",
      nullptr,
      xav_pol_dump(
        "xfn_bnp1",
        int64_t{2},
        sexp(
          sexp(int64_t{0}, "xfn_bnp1"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          sexp(int64_t{150}, int64_t{200}, int64_t{0}),
          sexp(int64_t{37}, int64_t{11}, int64_t{6}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-8}, int64_t{1}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-24}, int64_t{7}),
          sexp(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
          sexp(int64_t{13}, int64_t{11}, int64_t{7}),
          sexp(int64_t{5}, "ne", int64_t{9701}),
          sexp(int64_t{1}, int64_t{7}, int64_t{6}),
          sexp(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
          sexp(int64_t{59}, int64_t{11}),
          sexp(int64_t{0}, int64_t{9701}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
    al_list(
      "nhr-pos-r13-bsf-cmove",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bnp2",
            int64_t{0},
            int64_t{112},
            nullptr,
            sexp(
              sexp(int64_t{0}, "xfn_bnp2"),
              sexp(int64_t{70}, int64_t{11}, int64_t{504}),
              sexp(int64_t{22}, int64_t{4}, int64_t{11}),
              sexp(int64_t{5}, "be", "rt_sb_stack_err"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1515870755}),
              sexp(int64_t{12}, int64_t{4}, int64_t{24}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              sexp(int64_t{4}, int64_t{11}, int64_t{64}),
              sexp(int64_t{78}, int64_t{13}, int64_t{7}),
              sexp(int64_t{76}, "e", int64_t{13}, int64_t{11}),
              sexp(int64_t{1}, int64_t{0}, int64_t{13}),
              sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      )
    ),
    al_list(
      "bsx-pos-nz-sar-je-bsf",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bnp3",
            int64_t{0},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bnp3"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_bnzp_h"),
              sexp(int64_t{36}, int64_t{0}, int64_t{3}),
              sexp(int64_t{5}, "e", int64_t{9703}),
              sexp(int64_t{78}, int64_t{11}, int64_t{0}),
              sexp(int64_t{34}, int64_t{11}, int64_t{3}),
              sexp(int64_t{1}, int64_t{6}, int64_t{11}),
              sexp(int64_t{4}, int64_t{7}, int64_t{7}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{0}, int64_t{9703}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      )
    ),
    al_list(
      "bsx-pos-nz-xor-je-crossblk-bsr",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bnp4",
            int64_t{1},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bnp4"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{18}, int64_t{3}),
              sexp(int64_t{9}, "xfn_bnzp_h"),
              sexp(int64_t{27}, int64_t{0}, int64_t{3}),
              sexp(int64_t{5}, "e", int64_t{9704}),
              sexp(int64_t{10}, int64_t{3}, int64_t{0}),
              sexp(int64_t{5}, "e", int64_t{9704}),
              sexp(int64_t{139}, int64_t{11}, int64_t{0}),
              sexp(int64_t{33}, int64_t{11}, int64_t{63}),
              sexp(int64_t{34}, int64_t{11}, int64_t{3}),
              sexp(int64_t{1}, int64_t{6}, int64_t{11}),
              sexp(int64_t{1}, int64_t{7}, int64_t{3}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{0}, int64_t{9704}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      )
    ),
    al_list(
      "impl-pos-tag7-zero-polarity-and-zmask-union",
      nullptr,
      xav_pol_dump(
        "xfn_bnp5",
        int64_t{2},
        sexp(
          sexp(int64_t{0}, "xfn_bnp5"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{2}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{1}, int64_t{10}, int64_t{7}),
          sexp(int64_t{31}, int64_t{10}, int64_t{7}),
          sexp(int64_t{5}, "e", int64_t{9705}),
          sexp(int64_t{10}, int64_t{10}, int64_t{6}),
          sexp(int64_t{5}, "ne", int64_t{9706}),
          sexp(int64_t{0}, int64_t{9705}),
          sexp(int64_t{28}, int64_t{10}, int64_t{10}),
          sexp(int64_t{5}, "ne", int64_t{9706}),
          sexp(int64_t{24}, int64_t{10}, int64_t{7}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
          sexp(int64_t{4}, int64_t{8}, int64_t{3}),
          sexp(int64_t{37}, int64_t{8}, int64_t{7}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{8}),
          sexp(int64_t{4}, int64_t{7}, int64_t{16}),
          sexp(int64_t{9}, "rt_alloc"),
          sexp(int64_t{0}, int64_t{9706}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
  };
}

/// Negative regressions for `op 142` pre-spill overwrites, NHR `bsf` leaks, invalid nonzero guards, and tag-7 polarity/clobbers.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_bsx_nz_prespill_cases() {
  const auto cal = al_list(
    "xfn_bnzn_h",
    int64_t{0},
    int64_t{0},
    true,
    sexp(
      sexp(int64_t{0}, "xfn_bnzn_h"),
      sexp(int64_t{4}, int64_t{0}, int64_t{7}),
      sexp(int64_t{21})
    )
  );
  return std::vector<AlVal>{
    al_list(
      "clo-neg-prespill-imm142-overwrite",
      nullptr,
      xav_pol_dump(
        "xfn_bnn1",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_bnn1"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          sexp(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
          sexp(int64_t{13}, int64_t{11}, int64_t{7}),
          sexp(int64_t{5}, "ne", int64_t{9711}),
          sexp(int64_t{1}, int64_t{7}, int64_t{6}),
          sexp(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
          sexp(int64_t{59}, int64_t{11}),
          sexp(int64_t{0}, int64_t{9711}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_bnn1@13: unverified call-r target r11"
    ),
    al_list(
      "clo-neg-prespill-imm142-misaligned",
      nullptr,
      xav_pol_dump(
        "xfn_bnn2",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_bnn2"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-28}, int64_t{0}),
          sexp(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
          sexp(int64_t{13}, int64_t{11}, int64_t{7}),
          sexp(int64_t{5}, "ne", int64_t{9712}),
          sexp(int64_t{1}, int64_t{7}, int64_t{6}),
          sexp(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
          sexp(int64_t{59}, int64_t{11}),
          sexp(int64_t{0}, int64_t{9712}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_bnn2@14: unverified call-r target r11"
    ),
    al_list(
      "nhr-neg-r13-bsf-lone-read",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bnn3",
            int64_t{0},
            int64_t{112},
            nullptr,
            sexp(
              sexp(int64_t{0}, "xfn_bnn3"),
              sexp(int64_t{70}, int64_t{11}, int64_t{504}),
              sexp(int64_t{22}, int64_t{4}, int64_t{11}),
              sexp(int64_t{5}, "be", "rt_sb_stack_err"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1515870755}),
              sexp(int64_t{12}, int64_t{4}, int64_t{24}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              sexp(int64_t{78}, int64_t{13}, int64_t{7}),
              sexp(int64_t{1}, int64_t{0}, int64_t{13}),
              sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      "xfn_bnn3@11: R4 violation: read of unsaved/uninitialized heap reg r13"
    ),
    al_list(
      "nhr-neg-r13-bsf-cmovne",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bnn4",
            int64_t{0},
            int64_t{112},
            nullptr,
            sexp(
              sexp(int64_t{0}, "xfn_bnn4"),
              sexp(int64_t{70}, int64_t{11}, int64_t{504}),
              sexp(int64_t{22}, int64_t{4}, int64_t{11}),
              sexp(int64_t{5}, "be", "rt_sb_stack_err"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1515870755}),
              sexp(int64_t{12}, int64_t{4}, int64_t{24}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              sexp(int64_t{4}, int64_t{11}, int64_t{64}),
              sexp(int64_t{78}, int64_t{13}, int64_t{7}),
              sexp(int64_t{76}, "ne", int64_t{13}, int64_t{11}),
              sexp(int64_t{1}, int64_t{0}, int64_t{13}),
              sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      "xfn_bnn4@12: R4 violation: read of unsaved/uninitialized heap reg r13"
    ),
    al_list(
      "nhr-neg-r13-bsf-self-src",
      true,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bnn5",
            int64_t{0},
            int64_t{112},
            nullptr,
            sexp(
              sexp(int64_t{0}, "xfn_bnn5"),
              sexp(int64_t{70}, int64_t{11}, int64_t{504}),
              sexp(int64_t{22}, int64_t{4}, int64_t{11}),
              sexp(int64_t{5}, "be", "rt_sb_stack_err"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1515870755}),
              sexp(int64_t{12}, int64_t{4}, int64_t{24}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              sexp(int64_t{4}, int64_t{11}, int64_t{64}),
              sexp(int64_t{78}, int64_t{13}, int64_t{13}),
              sexp(int64_t{76}, "e", int64_t{13}, int64_t{11}),
              sexp(int64_t{1}, int64_t{0}, int64_t{13}),
              sexp(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      "xfn_bnn5@11: R4 violation: read of unsaved/uninitialized heap reg r13"
    ),
    al_list(
      "bsx-neg-nz-sar0-je-bsf",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bnn6",
            int64_t{0},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bnn6"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_bnzn_h"),
              sexp(int64_t{36}, int64_t{0}, int64_t{0}),
              sexp(int64_t{5}, "e", int64_t{9716}),
              sexp(int64_t{78}, int64_t{11}, int64_t{0}),
              sexp(int64_t{34}, int64_t{11}, int64_t{3}),
              sexp(int64_t{1}, int64_t{6}, int64_t{11}),
              sexp(int64_t{4}, int64_t{7}, int64_t{7}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{0}, int64_t{9716}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      ),
      "xfn_bnn6@12: call-clobbered register passed in rsi to rt_b_vec_ref"
    ),
    al_list(
      "bsx-neg-nz-cmp-nonzero-je-bsf",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bnn7",
            int64_t{0},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bnn7"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_bnzn_h"),
              sexp(int64_t{10}, int64_t{0}, int64_t{8}),
              sexp(int64_t{5}, "e", int64_t{9717}),
              sexp(int64_t{78}, int64_t{11}, int64_t{0}),
              sexp(int64_t{34}, int64_t{11}, int64_t{3}),
              sexp(int64_t{1}, int64_t{6}, int64_t{11}),
              sexp(int64_t{4}, int64_t{7}, int64_t{7}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{0}, int64_t{9717}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      ),
      "xfn_bnn7@12: call-clobbered register passed in rsi to rt_b_vec_ref"
    ),
    al_list(
      "bsx-neg-nz-join-drops-bsf",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bnn8",
            int64_t{1},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bnn8"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{18}, int64_t{3}),
              sexp(int64_t{9}, "xfn_bnzn_h"),
              sexp(int64_t{10}, int64_t{3}, int64_t{0}),
              sexp(int64_t{5}, "e", int64_t{9718}),
              sexp(int64_t{28}, int64_t{0}, int64_t{0}),
              sexp(int64_t{5}, "e", int64_t{9719}),
              sexp(int64_t{0}, int64_t{9718}),
              sexp(int64_t{78}, int64_t{11}, int64_t{0}),
              sexp(int64_t{34}, int64_t{11}, int64_t{3}),
              sexp(int64_t{1}, int64_t{6}, int64_t{11}),
              sexp(int64_t{1}, int64_t{7}, int64_t{3}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{0}, int64_t{9719}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      ),
      "xfn_bnn8@15: call-clobbered register passed in rsi to rt_b_vec_ref"
    ),
    al_list(
      "bsx-neg-nz-clobbered-between-bsf",
      nullptr,
      xav_pol_fns_dump(
        al_list(
          al_list(
            "xfn_bnn9",
            int64_t{1},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_bnn9"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{18}, int64_t{3}),
              sexp(int64_t{9}, "xfn_bnzn_h"),
              sexp(int64_t{27}, int64_t{0}, int64_t{3}),
              sexp(int64_t{5}, "e", int64_t{9720}),
              sexp(int64_t{1}, int64_t{0}, int64_t{3}),
              sexp(int64_t{78}, int64_t{11}, int64_t{0}),
              sexp(int64_t{34}, int64_t{11}, int64_t{3}),
              sexp(int64_t{1}, int64_t{6}, int64_t{11}),
              sexp(int64_t{1}, int64_t{7}, int64_t{3}),
              sexp(int64_t{9}, "rt_b_vec_ref"),
              sexp(int64_t{0}, int64_t{9720}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          cal
        )
      ),
      "xfn_bnn9@13: call-clobbered register passed in rsi to rt_b_vec_ref"
    ),
    al_list(
      "impl-neg-tag7-wrong-branch-jne",
      nullptr,
      xav_pol_dump(
        "xfn_bnn10",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_bnn10"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{1}, int64_t{10}, int64_t{7}),
          sexp(int64_t{31}, int64_t{10}, int64_t{7}),
          sexp(int64_t{5}, "e", int64_t{9720}),
          sexp(int64_t{10}, int64_t{10}, int64_t{6}),
          sexp(int64_t{5}, "ne", int64_t{9722}),
          sexp(int64_t{0}, int64_t{9720}),
          sexp(int64_t{28}, int64_t{10}, int64_t{10}),
          sexp(int64_t{5}, "ne", int64_t{9721}),
          sexp(int64_t{0}, int64_t{9722}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21}),
          sexp(int64_t{0}, int64_t{9721}),
          sexp(int64_t{4}, int64_t{8}, int64_t{3}),
          sexp(int64_t{37}, int64_t{8}, int64_t{7}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{8}),
          sexp(int64_t{4}, int64_t{7}, int64_t{16}),
          sexp(int64_t{9}, "rt_alloc"),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_bnn10@23: R1 violation: raw/uninit value live in GC-root slot at call rt_alloc"
    ),
    al_list(
      "impl-neg-tag7-witness-clobbered",
      nullptr,
      xav_pol_dump(
        "xfn_bnn11",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_bnn11"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{1}, int64_t{10}, int64_t{7}),
          sexp(int64_t{31}, int64_t{10}, int64_t{7}),
          sexp(int64_t{5}, "e", int64_t{9723}),
          sexp(int64_t{10}, int64_t{10}, int64_t{6}),
          sexp(int64_t{5}, "ne", int64_t{9724}),
          sexp(int64_t{0}, int64_t{9723}),
          sexp(int64_t{1}, int64_t{7}, int64_t{6}),
          sexp(int64_t{28}, int64_t{10}, int64_t{10}),
          sexp(int64_t{5}, "ne", int64_t{9724}),
          sexp(int64_t{4}, int64_t{8}, int64_t{3}),
          sexp(int64_t{37}, int64_t{8}, int64_t{7}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{8}),
          sexp(int64_t{4}, int64_t{7}, int64_t{16}),
          sexp(int64_t{9}, "rt_alloc"),
          sexp(int64_t{0}, int64_t{9724}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_bnn11@18: R1 violation: raw/uninit value live in GC-root slot at call rt_alloc"
    ),
    al_list(
      "avx2-neg-vcmppd-imm32",
      true,
      xav_pol_dump(
        "xfn_avxc_n1",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_avxc_n1"),
          sexp(int64_t{270}, int64_t{0}, int64_t{1}, int64_t{2}, int64_t{32}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_avxc_n1@1: invalid vcmppd operand in op 270"
    ),
    al_list(
      "avx2-neg-vcmppd-arity4",
      true,
      xav_pol_dump(
        "xfn_avxc_n2",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_avxc_n2"),
          sexp(int64_t{270}, int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_avxc_n2@1: invalid vcmppd operand in op 270"
    ),
    al_list(
      "avx2-neg-vpcmpgtb-badreg",
      true,
      xav_pol_dump(
        "xfn_avxc_n3",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_avxc_n3"),
          sexp(int64_t{268}, int64_t{16}, int64_t{1}, int64_t{2}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        )
      ),
      "xfn_avxc_n3@1: invalid VEX yyy operand in op 268"
    ),
    al_list(
      "avx2-neg-vmovmskpd-raw-root",
      true,
      xav_pol_dump(
        "xfn_avxc_n4",
        int64_t{1},
        sexp(
          sexp(int64_t{0}, "xfn_avxc_n4"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{1}),
          sexp(int64_t{12}, int64_t{4}, int64_t{8}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          sexp(int64_t{113}, int64_t{1}, int64_t{1}, int64_t{1}),
          sexp(int64_t{272}, int64_t{0}, int64_t{1}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_avxc_n4@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
    ),
    al_list(
      "avx2-neg-vmovmskps-r203-retaddr",
      true,
      xav_pol_dump(
        "xfn_avxc_n5",
        int64_t{2},
        sexp(
          sexp(int64_t{0}, "xfn_avxc_n5"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{2}),
          sexp(int64_t{18}, int64_t{3}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
          sexp(int64_t{79}, int64_t{0}, int64_t{0}),
          sexp(int64_t{271}, int64_t{1}, int64_t{0}),
          sexp(int64_t{34}, int64_t{1}, int64_t{3}),
          sexp(int64_t{1}, int64_t{3}, int64_t{1}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_avxc_n5@12: R1 violation: raw unboxed value in callee-saved GC root reg"
    ),
  };
}

/// Build an x86-64 Tier-2 `-v2` dump for loop-carried unique-call `(phi call:C#0 param:grad)` + per-phi heap-clean
/// epoch `pc:*`: `mode` is `'ok` (clean loop), `'no-upd` (backedge omits `mov rdi, rax`), `'hwrite` (heap store before
/// `l.load`), or `'two-calls` (two distinct call sites to callee in the loop).
// local
[[nodiscard]] std::vector<AlVal> xav_t2_r1074_loop_phi_dump(AlSym mode) {
  const auto f15 = sexp(
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64"),
    al_sym("f64")
  );
  const auto cparams = al_cons(al_sym("val"), al_append(f15, sexp(al_sym("f64"))));
  const auto cabi = al_list(
    sexp(al_sym("raw-f64-v2")),
    al_cons(al_sym("params"), cparams),
    sexp(al_sym("rets"), al_sym("val"))
  );
  const auto clayout = sexp(
    sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
    sexp(int64_t{1}, al_sym("f64"), al_sym("fp"), al_sym("xmm0")),
    sexp(int64_t{2}, al_sym("f64"), al_sym("fp"), al_sym("xmm1")),
    sexp(int64_t{3}, al_sym("f64"), al_sym("fp"), al_sym("xmm2")),
    sexp(int64_t{4}, al_sym("f64"), al_sym("fp"), al_sym("xmm3")),
    sexp(int64_t{5}, al_sym("f64"), al_sym("fp"), al_sym("xmm4")),
    sexp(int64_t{6}, al_sym("f64"), al_sym("fp"), al_sym("xmm5")),
    sexp(int64_t{7}, al_sym("f64"), al_sym("fp"), al_sym("xmm6")),
    sexp(int64_t{8}, al_sym("f64"), al_sym("fp"), al_sym("xmm7")),
    sexp(int64_t{9}, al_sym("f64"), al_sym("fp"), al_sym("xmm8")),
    sexp(int64_t{10}, al_sym("f64"), al_sym("fp"), al_sym("xmm9")),
    sexp(int64_t{11}, al_sym("f64"), al_sym("fp"), al_sym("xmm10")),
    sexp(int64_t{12}, al_sym("f64"), al_sym("fp"), al_sym("xmm11")),
    sexp(int64_t{13}, al_sym("f64"), al_sym("fp"), al_sym("xmm12")),
    sexp(int64_t{14}, al_sym("f64"), al_sym("fp"), al_sym("xmm13")),
    sexp(int64_t{15}, al_sym("f64"), al_sym("fp"), al_sym("xmm14")),
    sexp(int64_t{16}, al_sym("f64"), al_sym("tier2"), int64_t{0})
  );
  const auto air_cal = al_list(
    al_sym("func"),
    "f_lp",
    sexp(
      sexp(al_sym("g"), al_sym("val")),
      sexp(al_sym("a0"), al_sym("f64")),
      sexp(al_sym("a1"), al_sym("f64")),
      sexp(al_sym("a2"), al_sym("f64")),
      sexp(al_sym("a3"), al_sym("f64")),
      sexp(al_sym("a4"), al_sym("f64")),
      sexp(al_sym("a5"), al_sym("f64")),
      sexp(al_sym("a6"), al_sym("f64")),
      sexp(al_sym("a7"), al_sym("f64")),
      sexp(al_sym("a8"), al_sym("f64")),
      sexp(al_sym("a9"), al_sym("f64")),
      sexp(al_sym("a10"), al_sym("f64")),
      sexp(al_sym("a11"), al_sym("f64")),
      sexp(al_sym("a12"), al_sym("f64")),
      sexp(al_sym("a13"), al_sym("f64")),
      sexp(al_sym("a14"), al_sym("f64")),
      sexp(al_sym("s0"), al_sym("f64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-f64-v2"))),
    sexp(al_sym("block"), al_sym("entry"), nullptr, sexp(al_sym("ret"), al_sym("g")))
  );
  const auto air_loop = [&]() -> AlVal {
    if (al_eq(mode, al_sym("hwrite"))) {
      return al_list(
        al_sym("block"),
        al_sym("body"),
        sexp(sexp(al_sym("bp"), al_sym("val"))),
        sexp(
          al_sym("l.store"),
          sexp(al_sym("type"), al_sym("f64")),
          al_sym("bp"),
          sexp(al_sym("i"), int64_t{59}),
          al_sym("x")
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("lv"), al_sym("f64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("f64")),
            al_sym("bp"),
            sexp(al_sym("i"), int64_t{59})
          )
        ),
        al_list(
          al_sym("="),
          sexp(al_sym("r"), al_sym("val")),
          al_list(
            al_sym("call"),
            sexp(al_sym("sym"), al_sym("f_lp")),
            al_sym("bp"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("lv")
          ),
          al_list(al_sym("attr"), al_sym("abi"), cabi)
        ),
        sexp(al_sym("jump"), al_sym("body"), al_sym("r"))
      );
    } else if (al_eq(mode, al_sym("two-calls"))) {
      return al_list(
        al_sym("block"),
        al_sym("body"),
        sexp(sexp(al_sym("bp"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("lv"), al_sym("f64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("f64")),
            al_sym("bp"),
            sexp(al_sym("i"), int64_t{59})
          )
        ),
        al_list(
          al_sym("="),
          sexp(al_sym("r0"), al_sym("val")),
          al_list(
            al_sym("call"),
            sexp(al_sym("sym"), al_sym("f_lp")),
            al_sym("bp"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("lv")
          ),
          al_list(al_sym("attr"), al_sym("abi"), cabi)
        ),
        al_list(
          al_sym("="),
          sexp(al_sym("r"), al_sym("val")),
          al_list(
            al_sym("call"),
            sexp(al_sym("sym"), al_sym("f_lp")),
            al_sym("r0"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("lv")
          ),
          al_list(al_sym("attr"), al_sym("abi"), cabi)
        ),
        sexp(al_sym("jump"), al_sym("body"), al_sym("r"))
      );
    } else {
      return al_list(
        al_sym("block"),
        al_sym("body"),
        sexp(sexp(al_sym("bp"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("lv"), al_sym("f64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("f64")),
            al_sym("bp"),
            sexp(al_sym("i"), int64_t{59})
          )
        ),
        al_list(
          al_sym("="),
          sexp(al_sym("r"), al_sym("val")),
          al_list(
            al_sym("call"),
            sexp(al_sym("sym"), al_sym("f_lp")),
            al_sym("bp"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("x"),
            al_sym("lv")
          ),
          al_list(al_sym("attr"), al_sym("abi"), cabi)
        ),
        sexp(al_sym("jump"), al_sym("body"), al_sym("r"))
      );
    }
  }();
  const auto mir_cal = al_list(
    "xfn_f_lp",
    int64_t{0},
    int64_t{16},
    int64_t{0},
    sexp(
      sexp(int64_t{0}, "xfn_f_lp"),
      sexp(int64_t{18}, int64_t{5}),
      sexp(int64_t{1}, int64_t{5}, int64_t{4}),
      sexp(int64_t{20}, int64_t{0}),
      sexp(int64_t{12}, int64_t{4}, int64_t{8}),
      sexp(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{16}),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    ),
    nullptr,
    al_list(
      al_sym("ev"),
      int64_t{1},
      sexp(al_sym("air-fn"), "f_lp"),
      al_list(
        al_sym("tier2-v1"),
        al_list(
          al_sym("sig"),
          al_cons(al_sym("params"), cparams),
          sexp(al_sym("rets"), al_sym("val")),
          sexp(al_sym("raw-f64-v2"))
        ),
        al_cons(al_sym("layout"), clayout),
        int64_t{1},
        int64_t{0},
        sexp(
          al_sym("entry-copy"),
          int64_t{5},
          int64_t{6},
          sexp(int64_t{0}, "s0", int64_t{5}, int64_t{0})
        ),
        sexp(al_sym("calls"))
      )
    )
  );
  const auto mir_body = [&]() -> AlVal {
    if (al_eq(mode, al_sym("no-upd"))) {
      return sexp(
        sexp(int64_t{0}, "xfn_lp_drv"),
        sexp(int64_t{18}, int64_t{5}),
        sexp(int64_t{1}, int64_t{5}, int64_t{4}),
        sexp(int64_t{20}, int64_t{1}),
        sexp(int64_t{18}, int64_t{3}),
        sexp(int64_t{12}, int64_t{4}, int64_t{16}),
        sexp(int64_t{1}, int64_t{3}, int64_t{7}),
        sexp(int64_t{0}, int64_t{9801}),
        sexp(int64_t{95}, int64_t{1}, int64_t{7}, int64_t{59}),
        sexp(int64_t{96}, int64_t{4}, int64_t{0}, int64_t{1}),
        sexp(int64_t{9}, "xfn_f_lp"),
        sexp(int64_t{1}, int64_t{7}, int64_t{3}),
        sexp(int64_t{7}, int64_t{9801})
      );
    } else if (al_eq(mode, al_sym("hwrite"))) {
      return sexp(
        sexp(int64_t{0}, "xfn_lp_drv"),
        sexp(int64_t{18}, int64_t{5}),
        sexp(int64_t{1}, int64_t{5}, int64_t{4}),
        sexp(int64_t{20}, int64_t{0}),
        sexp(int64_t{12}, int64_t{4}, int64_t{24}),
        sexp(int64_t{0}, int64_t{9801}),
        sexp(int64_t{96}, int64_t{7}, int64_t{59}, int64_t{0}),
        sexp(int64_t{95}, int64_t{1}, int64_t{7}, int64_t{59}),
        sexp(int64_t{96}, int64_t{4}, int64_t{0}, int64_t{1}),
        sexp(int64_t{9}, "xfn_f_lp"),
        sexp(int64_t{1}, int64_t{7}, int64_t{0}),
        sexp(int64_t{7}, int64_t{9801})
      );
    } else if (al_eq(mode, al_sym("two-calls"))) {
      return sexp(
        sexp(int64_t{0}, "xfn_lp_drv"),
        sexp(int64_t{18}, int64_t{5}),
        sexp(int64_t{1}, int64_t{5}, int64_t{4}),
        sexp(int64_t{20}, int64_t{0}),
        sexp(int64_t{12}, int64_t{4}, int64_t{24}),
        sexp(int64_t{0}, int64_t{9801}),
        sexp(int64_t{95}, int64_t{1}, int64_t{7}, int64_t{59}),
        sexp(int64_t{96}, int64_t{4}, int64_t{0}, int64_t{1}),
        sexp(int64_t{9}, "xfn_f_lp"),
        sexp(int64_t{1}, int64_t{7}, int64_t{0}),
        sexp(int64_t{96}, int64_t{4}, int64_t{0}, int64_t{1}),
        sexp(int64_t{9}, "xfn_f_lp"),
        sexp(int64_t{1}, int64_t{7}, int64_t{0}),
        sexp(int64_t{7}, int64_t{9801})
      );
    } else {
      return sexp(
        sexp(int64_t{0}, "xfn_lp_drv"),
        sexp(int64_t{18}, int64_t{5}),
        sexp(int64_t{1}, int64_t{5}, int64_t{4}),
        sexp(int64_t{20}, int64_t{0}),
        sexp(int64_t{12}, int64_t{4}, int64_t{24}),
        sexp(int64_t{0}, int64_t{9801}),
        sexp(int64_t{95}, int64_t{1}, int64_t{7}, int64_t{59}),
        sexp(int64_t{96}, int64_t{4}, int64_t{0}, int64_t{1}),
        sexp(int64_t{9}, "xfn_f_lp"),
        sexp(int64_t{1}, int64_t{7}, int64_t{0}),
        sexp(int64_t{7}, int64_t{9801})
      );
    }
  }();
  const auto t2_calls = [&]() -> AlVal {
    if (al_eq(mode, al_sym("no-upd"))) {
      return sexp(sexp(int64_t{10}, "xfn_f_lp", int64_t{1}, sexp(int64_t{0}, "lv", int64_t{9})));
    } else if (al_eq(mode, al_sym("hwrite"))) {
      return sexp(sexp(int64_t{9}, "xfn_f_lp", int64_t{1}, sexp(int64_t{0}, "lv", int64_t{8})));
    } else if (al_eq(mode, al_sym("two-calls"))) {
      return sexp(
        sexp(int64_t{8}, "xfn_f_lp", int64_t{1}, sexp(int64_t{0}, "lv", int64_t{7})),
        sexp(int64_t{11}, "xfn_f_lp", int64_t{1}, sexp(int64_t{0}, "lv", int64_t{10}))
      );
    } else {
      return sexp(sexp(int64_t{8}, "xfn_f_lp", int64_t{1}, sexp(int64_t{0}, "lv", int64_t{7})));
    }
  }();
  return std::vector<AlVal>{
    al_sym("xa-air-mir-dump-v2"),
    "m4b",
    nullptr,
    al_list(
      al_sym("air-module"),
      "m",
      air_cal,
      al_list(
        al_sym("func"),
        "lp_drv",
        sexp(sexp(al_sym("grad"), al_sym("val")), sexp(al_sym("x"), al_sym("f64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("grad"), al_sym("val")), sexp(al_sym("x"), al_sym("f64"))),
          sexp(al_sym("jump"), al_sym("body"), al_sym("grad"))
        ),
        air_loop
      )
    ),
    al_list(
      mir_cal,
      al_list(
        "xfn_lp_drv",
        (al_eq(mode, al_sym("no-upd")) ? int64_t{1} : int64_t{0}),
        int64_t{32},
        int64_t{0},
        mir_body,
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          sexp(al_sym("air-fn"), "lp_drv"),
          al_list(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("f64")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("f64"), al_sym("fp"), al_sym("xmm0"))
            ),
            int64_t{0},
            int64_t{16},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            al_cons(al_sym("calls"), t2_calls)
          )
        )
      )
    ),
  };
}

/// Positive x86-64 Tier-2 loop-carried unique-call `(phi ...)` + `pc:*` fixture (R1074).
// local
[[nodiscard]] std::vector<AlVal> xav_t2_pos_r1074_loop_phi_cases() {
  return std::vector<AlVal>{
    al_list(
      "t2-pos-r1074-loop-phi-uniq-call",
      nullptr,
      xav_t2_r1074_loop_phi_dump(al_sym("ok"))
    ),
  };
}

/// Negative x86-64 Tier-2 loop-carried `(phi ...)` fixtures (R1074): missing backedge update, heap write before load,
/// and two calls to the same callee in one loop.
// local
[[nodiscard]] std::vector<AlVal> xav_t2_neg_r1074_loop_phi_cases() {
  return std::vector<AlVal>{
    al_list(
      "t2-neg-r1074-loop-phi-missing-backedge",
      nullptr,
      xav_t2_r1074_loop_phi_dump(al_sym("no-upd")),
      "Tier-2 out slot 0 stores token 'inst:8', expected '(load (phi call:f_lp#0 param:grad) 59)' for 'lv'"
    ),
    al_list(
      "t2-neg-r1074-loop-phi-heap-write-before-load",
      nullptr,
      xav_t2_r1074_loop_phi_dump(al_sym("hwrite")),
      "Tier-2 out slot 0 has unmodeled AIR value 'lv'"
    ),
    al_list(
      "t2-neg-r1074-loop-phi-two-calls-in-loop",
      nullptr,
      xav_t2_r1074_loop_phi_dump(al_sym("two-calls")),
      "Tier-2 out slot 0 has unmodeled AIR value 'lv'"
    ),
  };
}

/// Positive regression for `xav-fx-flag-slot-edge`: `mov rax, [rbp-56]; test al, 7; sete al; movzx rax, al;
/// [nil-init other slots]; test rax, rax; je fail` refines `[rbp-56]` (initially `'nfx`) as a proven fixnum on fallthrough.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_fx_flag_slot_cases() {
  return std::vector<AlVal>{
    al_list(
      "fx-flag-slot-pos-intervening-nil-store",
      nullptr,
      xav_pol_dump(
        "xfn_ffsp1",
        int64_t{2},
        sexp(
          sexp(int64_t{0}, "xfn_ffsp1"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{2}),
          sexp(int64_t{18}, int64_t{3}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{12}, int64_t{4}, int64_t{64}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-56}, int64_t{7}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
          sexp(int64_t{13}, int64_t{0}, int64_t{7}),
          sexp(int64_t{140}, "e", int64_t{0}),
          sexp(int64_t{141}, int64_t{0}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-48}, int64_t{7}),
          sexp(int64_t{28}, int64_t{0}, int64_t{0}),
          sexp(int64_t{5}, "e", int64_t{9730}),
          sexp(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
          sexp(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{8}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{0}, int64_t{9730}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
  };
}

/// Adversarial negative regressions for `xav-fx-flag-slot-edge`: intervening overwrite of the tested slot,
/// wrong `setne`+`je` polarity, and clobber of the materialized flag register must all reject with R1 violation.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_fx_flag_slot_cases() {
  return std::vector<AlVal>{
    al_list(
      "fx-flag-slot-neg-intervening-overwrite",
      nullptr,
      xav_pol_dump(
        "xfn_ffsn1",
        int64_t{2},
        sexp(
          sexp(int64_t{0}, "xfn_ffsn1"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{2}),
          sexp(int64_t{18}, int64_t{3}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{12}, int64_t{4}, int64_t{64}),
          sexp(int64_t{4}, int64_t{6}, int64_t{7}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{7}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
          sexp(int64_t{13}, int64_t{0}, int64_t{7}),
          sexp(int64_t{140}, "e", int64_t{0}),
          sexp(int64_t{141}, int64_t{0}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{6}),
          sexp(int64_t{28}, int64_t{0}, int64_t{0}),
          sexp(int64_t{5}, "e", int64_t{9731}),
          sexp(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
          sexp(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{8}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{0}, int64_t{9731}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "R1 violation"
    ),
    al_list(
      "fx-flag-slot-neg-wrong-polarity",
      nullptr,
      xav_pol_dump(
        "xfn_ffsn2",
        int64_t{2},
        sexp(
          sexp(int64_t{0}, "xfn_ffsn2"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{2}),
          sexp(int64_t{18}, int64_t{3}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{12}, int64_t{4}, int64_t{64}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-56}, int64_t{7}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
          sexp(int64_t{13}, int64_t{0}, int64_t{7}),
          sexp(int64_t{140}, "ne", int64_t{0}),
          sexp(int64_t{141}, int64_t{0}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-48}, int64_t{7}),
          sexp(int64_t{28}, int64_t{0}, int64_t{0}),
          sexp(int64_t{5}, "e", int64_t{9732}),
          sexp(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
          sexp(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{8}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{0}, int64_t{9732}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "R1 violation"
    ),
    al_list(
      "fx-flag-slot-neg-flag-clobbered",
      nullptr,
      xav_pol_dump(
        "xfn_ffsn3",
        int64_t{2},
        sexp(
          sexp(int64_t{0}, "xfn_ffsn3"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{2}),
          sexp(int64_t{18}, int64_t{3}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{12}, int64_t{4}, int64_t{64}),
          sexp(int64_t{142}, int64_t{5}, int64_t{-56}, int64_t{7}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
          sexp(int64_t{13}, int64_t{0}, int64_t{7}),
          sexp(int64_t{140}, "e", int64_t{0}),
          sexp(int64_t{141}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{1}),
          sexp(int64_t{28}, int64_t{0}, int64_t{0}),
          sexp(int64_t{5}, "e", int64_t{9733}),
          sexp(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
          sexp(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{8}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
          sexp(int64_t{9}, "rt_b_cons"),
          sexp(int64_t{0}, int64_t{9733}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "R1 violation"
    ),
  };
}

/// Positive controls for `xav-fxret-step-noncall` (`op 56/57/61/27` fixnum preservation) and R2-03 SIMD lane extraction
/// (`movdqu` + unaligned high-lane `mov` + `shl 32; sar 32` clearing `cd.adr` on clean raw SIMD spill slots).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_fxret_adr_cases() {
  return std::vector<AlVal>{
    al_list(
      "fxret-pos-op56-src-fixnum-and-neg-shl",
      nullptr,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_fxrp1_cal",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_fxrp1_cal"),
              sexp(int64_t{4}, int64_t{7}, int64_t{16}),
              sexp(int64_t{56}, int64_t{0}, int64_t{7}),
              sexp(int64_t{61}, int64_t{0}),
              sexp(int64_t{57}, int64_t{0}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_fxrp1_drv",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_fxrp1_drv"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{18}, int64_t{3}),
              sexp(int64_t{12}, int64_t{4}, int64_t{64}),
              sexp(int64_t{9}, "xfn_fxrp1_cal"),
              sexp(int64_t{4}, int64_t{11}, int64_t{1}),
              sexp(int64_t{26}, int64_t{0}, int64_t{11}),
              sexp(int64_t{1}, int64_t{3}, int64_t{0}),
              sexp(int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(int64_t{4}, int64_t{6}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_cons"),
              sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      )
    ),
    al_list(
      "r203-pos-simd-lane-shl-clears-adr",
      nullptr,
      xav_pol_dump(
        "xfn_simdl1",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_simdl1"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{12}, int64_t{4}, int64_t{40}),
          sexp(int64_t{168}, int64_t{0}, int64_t{0}),
          sexp(int64_t{98}, int64_t{5}, int64_t{-40}, int64_t{0}),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-28}),
          sexp(int64_t{34}, int64_t{11}, int64_t{32}),
          sexp(int64_t{36}, int64_t{11}, int64_t{32}),
          sexp(int64_t{28}, int64_t{11}, int64_t{11}),
          sexp(int64_t{34}, int64_t{11}, int64_t{3}),
          sexp(int64_t{1}, int64_t{0}, int64_t{11}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      )
    ),
  };
}

/// Adversarial negative regressions sealing `xav-fxret` soundness bypasses (`jne`/`je` self-fallthrough spoof,
/// inverted `op 56` `mov-rr32` operand) and interprocedural R2-03 address-provenance leaks across `ret` and `call`.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_fxret_adr_cases() {
  return std::vector<AlVal>{
    al_list(
      "fxret-neg-self-fallthrough-jne-spoof",
      nullptr,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_fxrn1_cal",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_fxrn1_cal"),
              sexp(int64_t{1}, int64_t{0}, int64_t{7}),
              sexp(int64_t{13}, int64_t{0}, int64_t{7}),
              sexp(int64_t{5}, "ne", int64_t{1}),
              sexp(int64_t{0}, int64_t{1}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_fxrn1_drv",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_fxrn1_drv"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{18}, int64_t{3}),
              sexp(int64_t{12}, int64_t{4}, int64_t{64}),
              sexp(int64_t{4}, int64_t{7}, int64_t{7}),
              sexp(int64_t{9}, "xfn_fxrn1_cal"),
              sexp(int64_t{4}, int64_t{11}, int64_t{1}),
              sexp(int64_t{26}, int64_t{0}, int64_t{11}),
              sexp(int64_t{1}, int64_t{3}, int64_t{0}),
              sexp(int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(int64_t{4}, int64_t{6}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_cons"),
              sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg"
    ),
    al_list(
      "fxret-neg-self-fallthrough-je-spoof",
      nullptr,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_fxrn2_cal",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_fxrn2_cal"),
              sexp(int64_t{1}, int64_t{0}, int64_t{7}),
              sexp(int64_t{13}, int64_t{0}, int64_t{7}),
              sexp(int64_t{5}, "e", int64_t{1}),
              sexp(int64_t{0}, int64_t{1}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_fxrn2_drv",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_fxrn2_drv"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{18}, int64_t{3}),
              sexp(int64_t{12}, int64_t{4}, int64_t{64}),
              sexp(int64_t{4}, int64_t{7}, int64_t{7}),
              sexp(int64_t{9}, "xfn_fxrn2_cal"),
              sexp(int64_t{4}, int64_t{11}, int64_t{1}),
              sexp(int64_t{26}, int64_t{0}, int64_t{11}),
              sexp(int64_t{1}, int64_t{3}, int64_t{0}),
              sexp(int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(int64_t{4}, int64_t{6}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_cons"),
              sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg"
    ),
    al_list(
      "fxret-neg-op56-movrr32-nonfix-src",
      nullptr,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_fxrn3_cal",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_fxrn3_cal"),
              sexp(int64_t{4}, int64_t{0}, int64_t{0}),
              sexp(int64_t{56}, int64_t{0}, int64_t{7}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_fxrn3_drv",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_fxrn3_drv"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{18}, int64_t{3}),
              sexp(int64_t{12}, int64_t{4}, int64_t{64}),
              sexp(int64_t{4}, int64_t{7}, int64_t{7}),
              sexp(int64_t{9}, "xfn_fxrn3_cal"),
              sexp(int64_t{4}, int64_t{11}, int64_t{1}),
              sexp(int64_t{26}, int64_t{0}, int64_t{11}),
              sexp(int64_t{1}, int64_t{3}, int64_t{0}),
              sexp(int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(int64_t{4}, int64_t{6}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_cons"),
              sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg"
    ),
    al_list(
      "r203-neg-ret-leaks-r12-alloc-ptr",
      nullptr,
      xav_pol_dump(
        "xfn_adrn1",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_adrn1"),
          sexp(int64_t{1}, int64_t{0}, int64_t{12}),
          sexp(int64_t{21})
        )
      ),
      "xfn_adrn1@2: address-derived or raw allocation pointer in rax passed to <return>"
    ),
    al_list(
      "r203-neg-ret-leaks-masked-retaddr",
      nullptr,
      xav_pol_dump(
        "xfn_adrn2",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_adrn2"),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{20}, int64_t{0}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
          sexp(int64_t{31}, int64_t{0}, int64_t{-8}),
          sexp(int64_t{1}, int64_t{4}, int64_t{5}),
          sexp(int64_t{19}, int64_t{5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_adrn2@8: address-derived or raw allocation pointer in rax passed to <return>"
    ),
    al_list(
      "r203-neg-ret-leaks-untag-hdr-ptr",
      nullptr,
      xav_pol_dump(
        "xfn_adrn3",
        int64_t{0},
        sexp(
          sexp(int64_t{0}, "xfn_adrn3"),
          sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{-5}),
          sexp(int64_t{21})
        )
      ),
      "xfn_adrn3@2: address-derived or raw allocation pointer in rax passed to <return>"
    ),
    al_list(
      "r203-neg-call-passes-r12-to-user-fn",
      nullptr,
      xav_pol_fns_dump(
        sexp(
          sexp(
            "xfn_adrn4_sink",
            int64_t{1},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_adrn4_sink"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{1}),
              sexp(int64_t{18}, int64_t{3}),
              sexp(int64_t{12}, int64_t{4}, int64_t{64}),
              sexp(int64_t{1}, int64_t{3}, int64_t{7}),
              sexp(int64_t{4}, int64_t{7}, int64_t{0}),
              sexp(int64_t{4}, int64_t{6}, int64_t{0}),
              sexp(int64_t{9}, "rt_b_cons"),
              sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
          sexp(
            "xfn_adrn4_drv",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_adrn4_drv"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{1}, int64_t{7}, int64_t{12}),
              sexp(int64_t{9}, "xfn_adrn4_sink"),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          )
        )
      ),
      "xfn_adrn4_drv@6: address-derived or raw allocation pointer in rdi passed to xfn_adrn4_sink"
    ),
  };
}

