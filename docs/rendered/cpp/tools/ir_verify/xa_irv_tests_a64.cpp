// [Alien pure view (cpp) | 30 fns, 0 structs | 0 effectful]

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

/// Build a 5-element AArch64 MIR dump fixture (no jump-table metadata).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_dump(std::string fname, std::vector<AlVal> insts) {
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump"),
    "a64-test",
    nullptr,
    nullptr,
    al_list(al_list(fname, int64_t{0}, int64_t{32}, true, insts)),
  };
}

/// Build a two-function AArch64 MIR dump fixture (a verified sibling entry `xfn_w6sib` for tail-guard / closure targets).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_dump2(std::string fname, std::vector<AlVal> insts) {
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump"),
    "a64-test",
    nullptr,
    nullptr,
    al_list(
      al_list(fname, int64_t{0}, int64_t{32}, true, insts),
      al_list(
        "xfn_w6sib",
        int64_t{0},
        int64_t{32},
        true,
        sexp(sexp(al_sym("lbl"), "xfn_w6sib"), sexp(al_sym("ret")))
      )
    ),
  };
}

/// Build a 6-element AArch64 MIR dump fixture with explicit ordered jump-table metadata.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_jtbl_dump(std::string fname, std::vector<AlVal> insts, std::vector<AlVal> jtbls) {
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump"),
    "a64-test",
    nullptr,
    nullptr,
    al_list(al_list(fname, int64_t{0}, int64_t{32}, true, insts, jtbls)),
  };
}

/// Drive the shared ACR policy through the AArch64 verifier's direct call path.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_acr_call(std::string tgt) {
  return xav_a64_dump(
    "xfn_a64_acr_policy",
    al_append(sexp(
      sexp(al_sym("lbl"), "xfn_a64_acr_policy"),
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31})
    ), al_cons(al_list(al_sym("bl"), tgt), sexp(
      sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
      sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      sexp(al_sym("ret"))
    )))
  );
}

/// Check AArch64 label admission only. The shared policy test asserts the arity table separately.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_acr_pos(std::vector<std::pair<std::string, int64_t>> specs, std::vector<AlVal> acc) {
  if (al_list_empty(specs)) {
    return acc;
  } else {
    const auto tgt = al_head(al_head(specs));
    return xav_a64_acr_pos(
      al_tail(specs),
      al_cons(al_list(al_cat("a64-acr-public-", tgt), nullptr, xav_a64_acr_call(tgt)), acc)
    );
  }
}

/// Check that AArch64 cannot call the same internal labels rejected on x86-64.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_acr_neg(std::vector<std::string> targets, std::vector<AlVal> acc) {
  if (al_list_empty(targets)) {
    return acc;
  } else {
    const auto tgt = al_head(targets);
    return xav_a64_acr_neg(
      al_tail(targets),
      al_cons(al_list(
        al_cat("a64-acr-internal-", tgt),
        nullptr,
        xav_a64_acr_call(tgt),
        al_cat("non-user-callable runtime routine: ", tgt)
      ), acc)
    );
  }
}

/// Positive AArch64 MIR fixtures `(name strict-also-p dump)`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-pos-frameless-leaf",
      true,
      xav_a64_dump(
        "xfn_a64p1",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64p1"),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{8}),
          sexp(al_sym("dmb-ish")),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-framed-cs-call",
      true,
      xav_a64_dump(
        "xfn_a64p2",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64p2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
          sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-jtbl-cmp-cs",
      true,
      xav_a64_jtbl_dump(
        "xfn_a64p3",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64p3"),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "cs", "xjtd_p3"),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_p3"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_p3"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), "xjtd_p3"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{15}, int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_p3", "xjta_p3", "xjtd_p3"))
      )
    ),
    al_list(
      "a64-pos-jtbl-and-bm",
      true,
      xav_a64_jtbl_dump(
        "xfn_a64p4",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64p4"),
          sexp(al_sym("and-bm"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{1}),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_p4"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{1}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_p4"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), "xjtd_p4"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{15}, int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_p4", "xjta_p4", "xjtd_p4", "xjtd_p4", "xjtd_p4"))
      )
    ),
    al_list(
      "a64-pos-heap-bump-alloc",
      true,
      xav_a64_dump(
        "xfn_a64p5",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64p5"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("add-i"), int64_t{16}, int64_t{27}, int64_t{24}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Lslow"),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{27}),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("b"), ".Ldone"),
          sexp(al_sym("lbl"), ".Lslow"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{24}, int64_t{0}),
          sexp(al_sym("bl"), "rt_alloc"),
          sexp(al_sym("lbl"), ".Ldone"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-verified-clo-blr",
      true,
      xav_a64_dump(
        "xfn_a64p6",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64p6"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lslow"),
          sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
          sexp(al_sym("blr"), int64_t{16}),
          sexp(al_sym("b"), ".Ldone"),
          sexp(al_sym("lbl"), ".Lslow"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("lbl"), ".Ldone"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-strict-pure-clo",
      true,
      xav_a64_dump(
        "xfn_a64p7",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64p7"),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "rt_clo_car", int64_t{4}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-tierA-ffi",
      nullptr,
      xav_a64_dump(
        "xfn_a64p8",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64p8"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("bl"), "rt_ffi_read_u8"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-strict-u64-helpers",
      true,
      xav_a64_dump(
        "xfn_a64p9",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64p9"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("bl"), "rt_w1d_val_to_low_u64"),
          sexp(al_sym("bl"), "rt_w1d_u64_to_val"),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "rt_clo_u64_add", int64_t{4}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
  };
}

/// Negative AArch64 MIR fixtures group 1: privileged/system ops, standalone brk, x18, and unvalidated br/blr.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_priv_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-priv-svc",
      nullptr,
      xav_a64_dump(
        "xfn_a64n1",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n1"),
          sexp(al_sym("movz"), int64_t{8}, int64_t{93}, int64_t{0}),
          sexp(al_sym("svc"), int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden privileged/system instruction: svc"
    ),
    al_list(
      "a64-neg-priv-hvc",
      true,
      xav_a64_dump(
        "xfn_a64n2",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n2"),
          sexp(al_sym("hvc"), int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden privileged/system instruction under --strict-unpriv: hvc"
    ),
    al_list(
      "a64-neg-priv-smc",
      true,
      xav_a64_dump(
        "xfn_a64n3",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n3"),
          sexp(al_sym("smc"), int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden privileged/system instruction under --strict-unpriv: smc"
    ),
    al_list(
      "a64-neg-priv-msr-tpidr",
      nullptr,
      xav_a64_dump(
        "xfn_a64n4",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n4"),
          sexp(al_sym("msr-tpidr"), int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden privileged/system instruction: msr-tpidr"
    ),
    al_list(
      "a64-neg-priv-mrs-tpidr",
      nullptr,
      xav_a64_dump(
        "xfn_a64n5",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n5"),
          sexp(al_sym("mrs-tpidr"), int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden privileged/system instruction: mrs-tpidr"
    ),
    al_list(
      "a64-neg-priv-dc-cvau",
      nullptr,
      xav_a64_dump(
        "xfn_a64n6",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n6"),
          sexp(al_sym("dc-cvau"), int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden privileged/system instruction: dc-cvau"
    ),
    al_list(
      "a64-neg-standalone-brk",
      nullptr,
      xav_a64_dump(
        "xfn_a64n7",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n7"),
          sexp(al_sym("brk"), int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden standalone brk"
    ),
    al_list(
      "a64-neg-write-x18",
      nullptr,
      xav_a64_dump(
        "xfn_a64n8",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n8"),
          sexp(al_sym("movz"), int64_t{18}, int64_t{1}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden write to platform register x18"
    ),
    al_list(
      "a64-neg-unvalidated-br",
      nullptr,
      xav_a64_dump(
        "xfn_a64n9",
        sexp(sexp(al_sym("lbl"), "xfn_a64n9"), sexp(al_sym("br"), int64_t{0}))
      ),
      "unvalidated indirect branch br x0"
    ),
    al_list(
      "a64-neg-unvalidated-blr",
      nullptr,
      xav_a64_dump(
        "xfn_a64n10",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n10"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("blr"), int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unvalidated indirect call blr x0"
    ),
    al_list(
      "a64-neg-d4a-mrs-disallowed-sysreg",
      nullptr,
      xav_a64_dump(
        "xfn_a64n11",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n11"),
          sexp(al_sym("mrs-sysreg"), int64_t{0}, int64_t{16512}),
          sexp(al_sym("ret"))
        )
      ),
      "disallowed mrs-sysreg encoding: 16512"
    ),
    al_list(
      "a64-neg-d4a-msr-readonly-sysreg",
      nullptr,
      xav_a64_dump(
        "xfn_a64n12",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n12"),
          sexp(al_sym("msr-sysreg"), int64_t{0}, int64_t{22816}),
          sexp(al_sym("ret"))
        )
      ),
      "disallowed msr-sysreg encoding: 22816"
    ),
    al_list(
      "a64-neg-d4a-msr-from-x28",
      nullptr,
      xav_a64_dump(
        "xfn_a64n13",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n13"),
          sexp(al_sym("msr-sysreg"), int64_t{28}, int64_t{24345}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden msr-sysreg from x28"
    ),
  };
}

/// Negative AArch64 MIR fixtures group 2: stack alignment, frame pairing, below-SP writes, x29/x30 & callee-saved.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_frame_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-unaligned-sp",
      nullptr,
      xav_a64_dump(
        "xfn_a64n11",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n11"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{8}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unaligned stack pointer sp"
    ),
    al_list(
      "a64-neg-write-below-sp",
      nullptr,
      xav_a64_dump(
        "xfn_a64n12",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n12"),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{31}, int64_t{-8}),
          sexp(al_sym("ret"))
        )
      ),
      "write below stack pointer sp"
    ),
    al_list(
      "a64-neg-x29-clobber-saved-lr",
      nullptr,
      xav_a64_dump(
        "xfn_a64n13",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n13"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{8}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "overwrites saved x29/x30"
    ),
    al_list(
      "a64-neg-x29-below-sp",
      nullptr,
      xav_a64_dump(
        "xfn_a64n14",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n14"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "write below stack pointer sp"
    ),
    al_list(
      "a64-neg-corrupt-x29",
      nullptr,
      xav_a64_dump(
        "xfn_a64n15",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n15"),
          sexp(al_sym("movz"), int64_t{29}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "corrupted frame pointer x29"
    ),
    al_list(
      "a64-neg-corrupt-x30",
      nullptr,
      xav_a64_dump(
        "xfn_a64n16",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n16"),
          sexp(al_sym("movz"), int64_t{30}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "corrupted link register x30"
    ),
    al_list(
      "a64-neg-unbalanced-ret",
      nullptr,
      xav_a64_dump(
        "xfn_a64n17",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n17"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("ret"))
        )
      ),
      "unbalanced x29/x30 frame"
    ),
    al_list(
      "a64-neg-call-unsaved-x30",
      nullptr,
      xav_a64_dump(
        "xfn_a64n18",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n18"),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ret"))
        )
      ),
      "clobbers unsaved link register x30"
    ),
    al_list(
      "a64-neg-unrestored-x19",
      nullptr,
      xav_a64_dump(
        "xfn_a64n19",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n19"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{19}, int64_t{42}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register"
    ),
  };
}

/// Negative AArch64 MIR fixtures group 3: heap/TC integrity (x26/x27/x28), Tier A/B call policy, and branches/jtbls.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_policy_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-clobber-x28",
      nullptr,
      xav_a64_dump(
        "xfn_a64n20",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n20"),
          sexp(al_sym("movz"), int64_t{28}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden modification of TC register x28"
    ),
    al_list(
      "a64-neg-private-tc-store",
      nullptr,
      xav_a64_dump(
        "xfn_a64n21",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n21"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{28}, int64_t{504}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden write to private TC slot [x28 + 504]"
    ),
    al_list(
      "a64-neg-clobber-x26",
      nullptr,
      xav_a64_dump(
        "xfn_a64n22",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n22"),
          sexp(al_sym("movz"), int64_t{26}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden modification of heap-limit register x26"
    ),
    al_list(
      "a64-neg-corrupt-x27",
      nullptr,
      xav_a64_dump(
        "xfn_a64n23",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n23"),
          sexp(al_sym("movz"), int64_t{27}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-unaligned-x27",
      nullptr,
      xav_a64_dump(
        "xfn_a64n24",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n24"),
          sexp(al_sym("add-i"), int64_t{27}, int64_t{27}, int64_t{3}),
          sexp(al_sym("ret"))
        )
      ),
      "unaligned or non-positive heap pointer bump on x27"
    ),
    al_list(
      "a64-neg-unguarded-x27-mov",
      nullptr,
      xav_a64_dump(
        "xfn_a64n25",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n25"),
          sexp(al_sym("add-i"), int64_t{16}, int64_t{27}, int64_t{24}),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("ret"))
        )
      ),
      "corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-call-rt-pal",
      nullptr,
      xav_a64_dump(
        "xfn_a64n26",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n26"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("bl"), "rt_pal_mprotect"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "non-user-callable runtime routine: rt_pal_mprotect"
    ),
    al_list(
      "a64-neg-call-rt-gc-run",
      nullptr,
      xav_a64_dump(
        "xfn_a64n27",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n27"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("bl"), "rt_gc_run"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "non-user-callable runtime routine: rt_gc_run"
    ),
    al_list(
      "a64-neg-strict-write-file",
      true,
      xav_a64_dump(
        "xfn_a64n28",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n28"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_write_file"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden effectful runtime routine under --strict-unpriv: rt_b_write_file"
    ),
    al_list(
      "a64-neg-strict-ffi",
      true,
      xav_a64_dump(
        "xfn_a64n29",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n29"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("bl"), "rt_ffi_read_u8"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_read_u8"
    ),
    al_list(
      "a64-neg-strict-clo-write",
      true,
      xav_a64_dump(
        "xfn_a64n30",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n30"),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "rt_clo_write_file", int64_t{4}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden adr-lbl of effectful builtin closure under --strict-unpriv: rt_clo_write_file"
    ),
    al_list(
      "a64-neg-strict-cross-unit",
      true,
      xav_a64_dump(
        "xfn_a64n31",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n31"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("bl"), "xfn_external_unverified"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden cross-unit call/jump under --strict-unpriv: xfn_external_unverified"
    ),
    al_list(
      "a64-neg-undef-local-br",
      nullptr,
      xav_a64_dump(
        "xfn_a64n32",
        sexp(sexp(al_sym("lbl"), "xfn_a64n32"), sexp(al_sym("b"), ".Lmissing_target"))
      ),
      "branch to undefined local label: .Lmissing_target"
    ),
    al_list(
      "a64-neg-jtbl-oob",
      nullptr,
      xav_a64_jtbl_dump(
        "xfn_a64n33",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n33"),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{3}),
          sexp(al_sym("bcond"), "cs", "xjtd_n33"),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_n33"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_n33"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), "xjtd_n33"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{15}, int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_n33", "xjta_n33", "xjtd_n33"))
      ),
      "exceeds table span 2"
    ),
    al_list(
      "a64-neg-jtbl-signed-ge",
      nullptr,
      xav_a64_jtbl_dump(
        "xfn_a64n34",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n34"),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ge", "xjtd_n34"),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_n34"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_n34"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), "xjtd_n34"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{15}, int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_n34", "xjta_n34", "xjtd_n34"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "a64-neg-jtbl-nometa",
      nullptr,
      xav_a64_dump(
        "xfn_a64n35",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n35"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_n35"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_n35"),
          sexp(al_sym("ret"))
        )
      ),
      "missing jump-table metadata for xjtbl_n35"
    ),
    al_list(
      "a64-neg-fp-copy-clobber-lr",
      nullptr,
      xav_a64_dump(
        "xfn_a64n36",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n36"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("add-i"), int64_t{17}, int64_t{29}, int64_t{8}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "overwrites saved x29/x30"
    ),
    al_list(
      "a64-neg-fp-copy-below-sp",
      nullptr,
      xav_a64_dump(
        "xfn_a64n37",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n37"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("sub-i"), int64_t{17}, int64_t{29}, int64_t{512}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "write below stack pointer sp"
    ),
    al_list(
      "a64-neg-tc-copy-private-store",
      nullptr,
      xav_a64_dump(
        "xfn_a64n38",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n38"),
          sexp(al_sym("add-i"), int64_t{17}, int64_t{28}, int64_t{504}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden write to private TC slot [x28 + 504]"
    ),
    al_list(
      "a64-neg-adr-str-rt-global",
      nullptr,
      xav_a64_dump(
        "xfn_a64n39",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64n39"),
          sexp(al_sym("adr-str-x"), int64_t{0}, int64_t{17}, "rt_sa_main_tc"),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden adr-str-x to non-global/counter label: rt_sa_main_tc"
    ),
  };
}

/// Negative AArch64 MIR fixtures group 4: adversarial red-team hardening (C1-C4, H1-H3, M1-M4).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_hardening_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-c1-stp-pre-x28",
      nullptr,
      xav_a64_dump(
        "xfn_a64c1a",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64c1a"),
          sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{28}, int64_t{8}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden stp-pre writeback on non-sp base x28"
    ),
    al_list(
      "a64-neg-c1-ldp-post-x28",
      nullptr,
      xav_a64_dump(
        "xfn_a64c1b",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64c1b"),
          sexp(al_sym("ldp-post"), int64_t{0}, int64_t{1}, int64_t{28}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden ldp-post writeback on non-sp base x28"
    ),
    al_list(
      "a64-neg-c2-launder-orr-x28",
      nullptr,
      xav_a64_dump(
        "xfn_a64c2a",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64c2a"),
          sexp(al_sym("orr-r"), int64_t{0}, int64_t{31}, int64_t{28}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{504}),
          sexp(al_sym("ret"))
        )
      ),
      "store through unknown-offset frame/TC pointer x0"
    ),
    al_list(
      "a64-neg-c2-launder-add-lsl-x28",
      nullptr,
      xav_a64_dump(
        "xfn_a64c2b",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64c2b"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("add-r-lsl"), int64_t{0}, int64_t{28}, int64_t{1}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{504}),
          sexp(al_sym("ret"))
        )
      ),
      "store through unknown-offset frame/TC pointer x0"
    ),
    al_list(
      "a64-neg-c2-launder-csel-x29",
      nullptr,
      xav_a64_dump(
        "xfn_a64c2c",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64c2c"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("csel"), int64_t{0}, int64_t{29}, int64_t{1}, "eq"),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{0}, int64_t{8}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "store through unknown-offset frame/TC pointer x0"
    ),
    al_list(
      "a64-neg-c2-launder-fmov-x28",
      nullptr,
      xav_a64_dump(
        "xfn_a64c2d",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64c2d"),
          sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{28}),
          sexp(al_sym("fmov-xd"), int64_t{1}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{1}, int64_t{504}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden move of TC/frame/stack pointer into FP/SIMD"
    ),
    al_list(
      "a64-neg-c2-escape-x28-mem",
      nullptr,
      xav_a64_dump(
        "xfn_a64c2e",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64c2e"),
          sexp(al_sym("str-x"), int64_t{28}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ),
    al_list(
      "a64-neg-c2-tc-base-reload",
      nullptr,
      xav_a64_dump(
        "xfn_a64c2f",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64c2f"),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{28}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{504}),
          sexp(al_sym("ret"))
        )
      ),
      "store through unknown-offset frame/TC pointer x0"
    ),
    al_list(
      "a64-neg-c3-unframed-sp-alias",
      nullptr,
      xav_a64_dump(
        "xfn_a64c3",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64c3"),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{0}, int64_t{-16}),
          sexp(al_sym("ret"))
        )
      ),
      "write below stack pointer sp"
    ),
    al_list(
      "a64-neg-c4-onesided-ptr-merge",
      nullptr,
      xav_a64_dump(
        "xfn_a64c4",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64c4"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lc4_b"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("b"), ".Lc4_m"),
          sexp(al_sym("lbl"), ".Lc4_b"),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{28}),
          sexp(al_sym("lbl"), ".Lc4_m"),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{0}, int64_t{504}),
          sexp(al_sym("ret"))
        )
      ),
      "store through unknown-offset frame/TC pointer x0"
    ),
    al_list(
      "a64-neg-h1-sp-clobber-saved-fp",
      nullptr,
      xav_a64_dump(
        "xfn_a64h1a",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64h1a"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "overwrites saved x29/x30 or caller frame"
    ),
    al_list(
      "a64-neg-h1-sp-clobber-cs-save",
      nullptr,
      xav_a64_dump(
        "xfn_a64h1b",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64h1b"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("movz"), int64_t{19}, int64_t{99}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register"
    ),
    al_list(
      "a64-neg-h2-unk-x2-store",
      nullptr,
      xav_a64_dump(
        "xfn_a64h2",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64h2"),
          sexp(al_sym("orr-r"), int64_t{2}, int64_t{31}, int64_t{28}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "store through unknown-offset frame/TC pointer x2"
    ),
    al_list(
      "a64-neg-h3-flag-sp-escape",
      nullptr,
      xav_a64_dump(
        "xfn_a64h3a",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64h3a"),
          sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{9}, ".Lh3a"),
          sexp(al_sym("ldr-x"), int64_t{29}, int64_t{9}, int64_t{8}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Lh3a"),
          sexp(al_sym("ret"))
        )
      ),
      "corrupted frame pointer x29"
    ),
    al_list(
      "a64-neg-h3-fake-unwind-tail",
      nullptr,
      xav_a64_dump(
        "xfn_a64h3b",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64h3b"),
          sexp(al_sym("ldr-x"), int64_t{29}, int64_t{9}, int64_t{8}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
          sexp(al_sym("br"), int64_t{16})
        )
      ),
      "catch unwind tail without verified non-null catch-top in x9"
    ),
    al_list(
      "a64-neg-m1-unchecked-x27-bump",
      nullptr,
      xav_a64_dump(
        "xfn_a64m1",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64m1"),
          sexp(al_sym("add-i"), int64_t{27}, int64_t{27}, int64_t{16}),
          sexp(al_sym("ret"))
        )
      ),
      "unchecked heap pointer bump on x27 without x26 limit proof"
    ),
    al_list(
      "a64-neg-m3-paciasp",
      nullptr,
      xav_a64_dump(
        "xfn_a64m3a",
        sexp(sexp(al_sym("lbl"), "xfn_a64m3a"), sexp(al_sym("paciasp")), sexp(al_sym("ret")))
      ),
      "forbidden privileged/system instruction: paciasp"
    ),
    al_list(
      "a64-neg-m3-autiasp",
      nullptr,
      xav_a64_dump(
        "xfn_a64m3b",
        sexp(sexp(al_sym("lbl"), "xfn_a64m3b"), sexp(al_sym("autiasp")), sexp(al_sym("ret")))
      ),
      "forbidden privileged/system instruction: autiasp"
    ),
    al_list(
      "a64-neg-m3-bti",
      nullptr,
      xav_a64_dump(
        "xfn_a64m3c",
        sexp(sexp(al_sym("lbl"), "xfn_a64m3c"), sexp(al_sym("bti")), sexp(al_sym("ret")))
      ),
      "forbidden privileged/system instruction: bti"
    ),
    al_list(
      "a64-neg-m3-retaa",
      nullptr,
      xav_a64_dump(
        "xfn_a64m3d",
        sexp(sexp(al_sym("lbl"), "xfn_a64m3d"), sexp(al_sym("retaa")))
      ),
      "forbidden privileged/system instruction: retaa"
    ),
    al_list(
      "a64-neg-m3-braa",
      nullptr,
      xav_a64_dump(
        "xfn_a64m3e",
        sexp(sexp(al_sym("lbl"), "xfn_a64m3e"), sexp(al_sym("braa"), int64_t{0}, int64_t{1}))
      ),
      "forbidden privileged/system instruction: braa"
    ),
    al_list(
      "a64-neg-m3-dc-zva",
      nullptr,
      xav_a64_dump(
        "xfn_a64m3f",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64m3f"),
          sexp(al_sym("dc-zva"), int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden privileged/system instruction: dc-zva"
    ),
    al_list(
      "a64-neg-m3-dc-civac",
      true,
      xav_a64_dump(
        "xfn_a64m3g",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64m3g"),
          sexp(al_sym("dc-civac"), int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden privileged/system instruction under --strict-unpriv: dc-civac"
    ),
    al_list(
      "a64-neg-m3-mrs-cntvct",
      nullptr,
      xav_a64_dump(
        "xfn_a64m3h",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64m3h"),
          sexp(al_sym("mrs-cntvct"), int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden privileged/system instruction: mrs-cntvct"
    ),
    al_list(
      "a64-neg-m3-sys",
      nullptr,
      xav_a64_dump(
        "xfn_a64m3i",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64m3i"),
          sexp(al_sym("sys"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden privileged/system instruction: sys"
    ),
    al_list(
      "a64-neg-m4-and-bm-sp",
      nullptr,
      xav_a64_dump(
        "xfn_a64m4",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64m4"),
          sexp(al_sym("and-bm"), int64_t{31}, int64_t{0}, int64_t{0}, int64_t{3}),
          sexp(al_sym("ret"))
        )
      ),
      "invalid logical bitmask operand (rd=31 writes sp)"
    ),
    al_list(
      "a64-neg-tc-wide-stp-spill",
      nullptr,
      xav_a64_dump(
        "xfn_a64tw",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64tw"),
          sexp(al_sym("stp-q-off"), int64_t{0}, int64_t{1}, int64_t{28}, int64_t{16}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden write to private TC slot [x28 + 256]"
    ),
    al_list(
      "a64-neg-clo-self-clobber-and",
      nullptr,
      xav_a64_dump(
        "xfn_a64csc",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64csc"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lbad"),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
          sexp(al_sym("blr"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lbad"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unvalidated indirect call blr x16"
    ),
  };
}

/// Negative AArch64 MIR fixtures group 5: Round-2 adversarial fixes (A-1..A-3, B-H1, B-H2).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_round2_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-a1-crec-merge-launder",
      nullptr,
      xav_a64_dump(
        "xfn_a64a1",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64a1"),
          sexp(al_sym("cbz"), int64_t{1}, ".La1_b"),
          sexp(al_sym("movz"), int64_t{17}, int64_t{8704}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{2}, int64_t{28}, int64_t{17}),
          sexp(al_sym("b"), ".La1_m"),
          sexp(al_sym("lbl"), ".La1_b"),
          sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
          sexp(al_sym("lbl"), ".La1_m"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "unverified catch record field store at [x28 + 8704]"
    ),
    al_list(
      "a64-neg-a2-adr-str-escape-x28",
      nullptr,
      xav_a64_dump(
        "xfn_a64a2",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64a2"),
          sexp(al_sym("adr-str-x"), int64_t{28}, int64_t{17}, "xglb_leak"),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden adr-str-x escaping TC/frame/stack pointer"
    ),
    al_list(
      "a64-neg-a3-casal-clobber-x28",
      nullptr,
      xav_a64_dump(
        "xfn_a64a3a",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64a3a"),
          sexp(al_sym("casal-x"), int64_t{28}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden modification of TC register x28"
    ),
    al_list(
      "a64-neg-a3-casal-clobber-x19",
      nullptr,
      xav_a64_dump(
        "xfn_a64a3c",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64a3c"),
          sexp(al_sym("casal-x"), int64_t{19}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register"
    ),
    al_list(
      "a64-neg-a3-casal-escape-x28",
      nullptr,
      xav_a64_dump(
        "xfn_a64a3b",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64a3b"),
          sexp(al_sym("casal-x"), int64_t{0}, int64_t{28}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ),
    al_list(
      "a64-neg-bh1-stale-hp-pre",
      nullptr,
      xav_a64_dump(
        "xfn_a64bh1",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64bh1"),
          sexp(al_sym("add-i"), int64_t{16}, int64_t{27}, int64_t{2048}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Lbh1_s"),
          sexp(al_sym("add-i"), int64_t{27}, int64_t{27}, int64_t{2048}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Lbh1_s"),
          sexp(al_sym("add-i"), int64_t{27}, int64_t{27}, int64_t{2048}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Lbh1_s"),
          sexp(al_sym("ret"))
        )
      ),
      "unchecked heap pointer bump on x27 without x26 limit proof"
    ),
    al_list(
      "a64-neg-bh2-clobber-saved-x9",
      nullptr,
      xav_a64_dump(
        "xfn_a64bh2",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64bh2"),
          sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{9}, ".Lbh2_z"),
          sexp(al_sym("stp-pre"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("ldp-post"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ldr-x"), int64_t{29}, int64_t{9}, int64_t{8}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lbh2_z"),
          sexp(al_sym("ret"))
        )
      ),
      "ldp-post reloads x29/x30 from an unverified stack slot"
    ),
  };
}

/// Negative AArch64 MIR fixtures group 6 (B4 red-team, part 1): the B4-1 ldp-post x29/x30 reload and B4-3 catch
/// record head fixes, then LSE/exclusive/indexed stores, TC span edges, sp arithmetic and frame pairing shapes.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_b4_cases_a() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-b4-ldp-post-x30",
      nullptr,
      xav_a64_dump(
        "xfn_b4n1",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n1"),
          sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("ldp-post"), int64_t{1}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "ldp-post reloads x29/x30 from an unverified stack slot"
    ),
    al_list(
      "a64-neg-b4-ldp-post-x29",
      nullptr,
      xav_a64_dump(
        "xfn_b4n2",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n2"),
          sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{2}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "ldp-post reloads x29/x30 from an unverified stack slot"
    ),
    al_list(
      "a64-neg-b4-ldp-post-9-30-unverified",
      nullptr,
      xav_a64_dump(
        "xfn_b4n3",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n3"),
          sexp(al_sym("stp-pre"), int64_t{9}, int64_t{0}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("ldp-post"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "ldp-post reloads x29/x30 from an unverified stack slot"
    ),
    al_list(
      "a64-neg-b4-fps-unframed-clobber-lr",
      true,
      xav_a64_dump(
        "xfn_b4r1",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4r1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{8}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "store overwrites saved x29/x30 or caller frame"
    ),
    al_list(
      "a64-neg-b4-forge-initial-frame-handler",
      true,
      xav_a64_dump(
        "xfn_b4r2",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4r2"),
          sexp(al_sym("add-i12"), int64_t{1}, int64_t{28}, int64_t{2}),
          sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{512}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{1}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{9}, ".Lb4r2"),
          sexp(al_sym("ldr-x"), int64_t{29}, int64_t{9}, int64_t{8}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lb4r2"),
          sexp(al_sym("ret"))
        )
      ),
      "unverified catch record field store at [x28 + 8728]"
    ),
    al_list(
      "a64-neg-b4-catch-top-integer",
      true,
      xav_a64_dump(
        "xfn_b4r3",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4r3"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{4660}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ret"))
        )
      ),
      "catch top [x28 + 208] set to an unverified catch record"
    ),
    al_list(
      "a64-neg-b4-catch-top-str-w-212",
      true,
      xav_a64_dump(
        "xfn_b4r6",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4r6"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{4660}, int64_t{0}),
          sexp(al_sym("str-w"), int64_t{0}, int64_t{28}, int64_t{212}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden write to private TC slot [x28 + 212]"
    ),
    al_list(
      "a64-neg-b4-catch-top-str-b-209",
      true,
      xav_a64_dump(
        "xfn_b4r7",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4r7"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{52}, int64_t{0}),
          sexp(al_sym("str-b"), int64_t{0}, int64_t{28}, int64_t{209}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden write to private TC slot [x28 + 209]"
    ),
    al_list(
      "a64-neg-b4-catch-top-stur-204",
      true,
      xav_a64_dump(
        "xfn_b4r8",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4r8"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{52}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{28}, int64_t{204}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden write to private TC slot [x28 + 204]"
    ),
    al_list(
      "a64-neg-b4-crec-handler-integer",
      true,
      xav_a64_dump(
        "xfn_b4r4",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4r4"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
          sexp(al_sym("add-i"), int64_t{10}, int64_t{9}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{12}, int64_t{63392}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{11}, int64_t{28}, int64_t{12}),
          sexp(al_sym("cmp-r"), int64_t{10}, int64_t{11}),
          sexp(al_sym("bcond"), "cs", ".Lb4r4"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{4660}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{9}, int64_t{10}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{29}, int64_t{10}, int64_t{8}),
          sexp(al_sym("mov-rr"), int64_t{12}, int64_t{31}),
          sexp(al_sym("str-x"), int64_t{12}, int64_t{10}, int64_t{16}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{10}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{10}, int64_t{28}, int64_t{208}),
          sexp(al_sym("lbl"), ".Lb4r4"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "catch record field store outside the verified catch-enter sequence"
    ),
    al_list(
      "a64-neg-b4-stp-head-wrong-field",
      true,
      xav_a64_dump(
        "xfn_b4r5",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4r5"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("add-i12"), int64_t{2}, int64_t{28}, int64_t{2}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{528}),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unverified catch record field store at [x28 + 8720]"
    ),
    al_list(
      "a64-neg-b4-crec-stp-head-plain",
      true,
      xav_a64_dump(
        "xfn_b4n4",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n4"),
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{12}, int64_t{63392}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{11}, int64_t{28}, int64_t{12}),
          sexp(al_sym("cmp-r"), int64_t{2}, int64_t{11}),
          sexp(al_sym("bcond"), "cs", ".Lf"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{5}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{0}, int64_t{29}, int64_t{2}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lf"),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ),
    al_list(
      "a64-neg-b4-crec-stp-head-not-fp",
      true,
      xav_a64_dump(
        "xfn_b4n5",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n5"),
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{12}, int64_t{63392}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{11}, int64_t{28}, int64_t{12}),
          sexp(al_sym("cmp-r"), int64_t{2}, int64_t{11}),
          sexp(al_sym("bcond"), "cs", ".Lf"),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{1}),
          sexp(al_sym("lbl"), ".Lf"),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ),
    al_list(
      "a64-neg-b4-stlxr-x28",
      nullptr,
      xav_a64_dump(
        "xfn_b4n6",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n6"),
          sexp(al_sym("stlxr-x"), int64_t{1}, int64_t{0}, int64_t{28}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden indexed/atomic store through frame/stack/TC base x28"
    ),
    al_list(
      "a64-neg-b4-ldaddal-sp",
      nullptr,
      xav_a64_dump(
        "xfn_b4n7",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n7"),
          sexp(al_sym("ldaddal-x"), int64_t{0}, int64_t{1}, int64_t{31}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden indexed/atomic store through frame/stack/TC base x31"
    ),
    al_list(
      "a64-neg-b4-swpal-x29",
      nullptr,
      xav_a64_dump(
        "xfn_b4n8",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n8"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("swpal-x"), int64_t{0}, int64_t{1}, int64_t{29}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden indexed/atomic store through frame/stack/TC base x29"
    ),
    al_list(
      "a64-neg-b4-str-rx-sp",
      nullptr,
      xav_a64_dump(
        "xfn_b4n9",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n9"),
          sexp(al_sym("str-rx"), int64_t{0}, int64_t{31}, int64_t{1}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden indexed/atomic store through frame/stack/TC base x31"
    ),
    al_list(
      "a64-neg-b4-stur-neg-tc",
      nullptr,
      xav_a64_dump(
        "xfn_b4n10",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n10"),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{28}, int64_t{-8}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden write to private TC slot [x28 + -8]"
    ),
    al_list(
      "a64-neg-b4-tc-pair-span",
      nullptr,
      xav_a64_dump(
        "xfn_b4n11",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n11"),
          sexp(al_sym("stp-off"), int64_t{0}, int64_t{1}, int64_t{28}, int64_t{32}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden write to private TC slot [x28 + 256]"
    ),
    al_list(
      "a64-neg-b4-sp-add-ext-dyn",
      nullptr,
      xav_a64_dump(
        "xfn_b4n12",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n12"),
          sexp(al_sym("add-ext"), int64_t{31}, int64_t{31}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "unknown dynamic sp adjustment"
    ),
    al_list(
      "a64-neg-b4-sp-mov-rr",
      nullptr,
      xav_a64_dump(
        "xfn_b4n13",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n13"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "untracked modification of sp"
    ),
    al_list(
      "a64-neg-b4-sp-from-gpr",
      nullptr,
      xav_a64_dump(
        "xfn_b4n14",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n14"),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        )
      ),
      "sp set from non-sp base register"
    ),
    al_list(
      "a64-neg-b4-sp-unaligned-sub12",
      nullptr,
      xav_a64_dump(
        "xfn_b4n15",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n15"),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{24}),
          sexp(al_sym("ret"))
        )
      ),
      "unaligned stack pointer sp (-24)"
    ),
    al_list(
      "a64-neg-b4-sp-raise-unframed",
      nullptr,
      xav_a64_dump(
        "xfn_b4n16",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n16"),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ret"))
        )
      ),
      "stack pointer sp raised above frame base"
    ),
    al_list(
      "a64-neg-b4-stp-pre-positive",
      nullptr,
      xav_a64_dump(
        "xfn_b4n17",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n17"),
          sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unbalanced or out-of-frame stp-pre on sp"
    ),
    al_list(
      "a64-neg-b4-ldp-post-above-entry",
      nullptr,
      xav_a64_dump(
        "xfn_b4n18",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n18"),
          sexp(al_sym("ldp-post"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unbalanced ldp-post on sp"
    ),
    al_list(
      "a64-neg-b4-x30-adr",
      nullptr,
      xav_a64_dump(
        "xfn_b4n19",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n19"),
          sexp(al_sym("adr-lbl"), int64_t{30}, ".Lx"),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ret"))
        )
      ),
      "corrupted link register x30"
    ),
    al_list(
      "a64-neg-b4-x29-ldp-off",
      nullptr,
      xav_a64_dump(
        "xfn_b4n20",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n20"),
          sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("ldp-off"), int64_t{29}, int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("ldp-post"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "corrupted frame pointer x29"
    ),
    al_list(
      "a64-neg-b4-x25-ldp-post",
      nullptr,
      xav_a64_dump(
        "xfn_b4n21",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n21"),
          sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("ldp-post"), int64_t{25}, int64_t{0}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register"
    ),
    al_list(
      "a64-neg-b4-cs-wrong-slot",
      nullptr,
      xav_a64_dump(
        "xfn_b4n22",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n22"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("movz"), int64_t{19}, int64_t{1}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register"
    ),
    al_list(
      "a64-neg-b4-blr-frameless",
      nullptr,
      xav_a64_dump(
        "xfn_b4n23",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n23"),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
          sexp(al_sym("blr"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ret"))
        )
      ),
      "call clobbers unsaved link register x30"
    ),
    al_list(
      "a64-neg-b4-x18-ldp-off",
      nullptr,
      xav_a64_dump(
        "xfn_b4n24",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n24"),
          sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("ldp-off"), int64_t{18}, int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("ldp-post"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden write to platform register x18"
    ),
  };
}

/// Negative AArch64 MIR fixtures group 7 (B4 red-team, part 2): reserved registers, provenance laundering into FP and
/// global stores, call/branch policy, operand shapes, and the B4-2 and-bm0 jump-table bound fix with table edges.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_b4_cases_b() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-b4-x28-ldaddal-rt",
      nullptr,
      xav_a64_dump(
        "xfn_b4n25",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n25"),
          sexp(al_sym("ldaddal-x"), int64_t{0}, int64_t{28}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden modification of TC register x28"
    ),
    al_list(
      "a64-neg-b4-x26-csel",
      nullptr,
      xav_a64_dump(
        "xfn_b4n26",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n26"),
          sexp(al_sym("csel"), int64_t{26}, int64_t{0}, int64_t{1}, "eq"),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden modification of heap-limit register x26"
    ),
    al_list(
      "a64-neg-b4-x27-bump-12",
      nullptr,
      xav_a64_dump(
        "xfn_b4n27",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n27"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{12}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{27}, int64_t{27}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "unchecked heap pointer bump on x27 without x26 limit proof"
    ),
    al_list(
      "a64-neg-b4-x27-ld-wrong-tc",
      nullptr,
      xav_a64_dump(
        "xfn_b4n28",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n28"),
          sexp(al_sym("ldr-x"), int64_t{27}, int64_t{28}, int64_t{8}),
          sexp(al_sym("ret"))
        )
      ),
      "corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-b4-adr-str-code",
      nullptr,
      xav_a64_dump(
        "xfn_b4n29",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n29"),
          sexp(al_sym("adr-str-x"), int64_t{0}, int64_t{17}, "xfn_b4n29"),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden adr-str-x to non-global/counter label: xfn_b4n"
    ),
    al_list(
      "a64-neg-b4-tc-add-r-unk",
      nullptr,
      xav_a64_dump(
        "xfn_b4n30",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n30"),
          sexp(al_sym("add-r"), int64_t{0}, int64_t{28}, int64_t{1}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{0}, int64_t{504}),
          sexp(al_sym("ret"))
        )
      ),
      "store through unknown-offset frame/TC pointer x0"
    ),
    al_list(
      "a64-neg-b4-fmov-sx-x28",
      nullptr,
      xav_a64_dump(
        "xfn_b4n31",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n31"),
          sexp(al_sym("fmov-sx"), int64_t{0}, int64_t{28}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden move of TC/frame/stack pointer into FP/SIMD register"
    ),
    al_list(
      "a64-neg-b4-scvtf-x29",
      nullptr,
      xav_a64_dump(
        "xfn_b4n32",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n32"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("scvtf-dx"), int64_t{0}, int64_t{29}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden move of TC/frame/stack pointer into FP/SIMD register"
    ),
    al_list(
      "a64-neg-b4-vdup-x28",
      nullptr,
      xav_a64_dump(
        "xfn_b4n33",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n33"),
          sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{0}, int64_t{28}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden move of TC/frame/stack pointer into FP/SIMD register"
    ),
    al_list(
      "a64-neg-b4-bl-data",
      nullptr,
      xav_a64_dump(
        "xfn_b4n34",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n34"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("bl"), "xstr_1"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden transfer to data/closure label: xstr_1"
    ),
    al_list(
      "a64-neg-b4-b-rt-gc",
      nullptr,
      xav_a64_dump(
        "xfn_b4n35",
        sexp(sexp(al_sym("lbl"), "xfn_b4n35"), sexp(al_sym("b"), "rt_gc_run"))
      ),
      "non-user-callable runtime routine: rt_gc_run"
    ),
    al_list(
      "a64-neg-b4-tail-framed",
      nullptr,
      xav_a64_dump(
        "xfn_b4n36",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n36"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("b"), "xfn:other")
        )
      ),
      "tail branch to xfn:other with unbalanced x29/x30 frame still active"
    ),
    al_list(
      "a64-neg-b4-nested-frame",
      nullptr,
      xav_a64_dump(
        "xfn_b4n37",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n37"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("ret"))
        )
      ),
      "nested stp-pre x29/x30 while frame is active"
    ),
    al_list(
      "a64-neg-b4-cond-fall-off",
      nullptr,
      xav_a64_dump(
        "xfn_b4n38",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n38"),
          sexp(al_sym("cbz"), int64_t{0}, ".Lx"),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lx")
        )
      ),
      "conditional branch falls off end of function"
    ),
    al_list(
      "a64-neg-b4-unknown-op",
      nullptr,
      xav_a64_dump(
        "xfn_b4n39",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n39"),
          sexp(al_sym("frobnicate"), int64_t{1}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unknown or disallowed AArch64 opcode: frobnicate"
    ),
    al_list(
      "a64-neg-b4-ldp-post-same-reg",
      nullptr,
      xav_a64_dump(
        "xfn_b4n40",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n40"),
          sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("ldp-post"), int64_t{0}, int64_t{0}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "invalid ldp-post operand"
    ),
    al_list(
      "a64-neg-b4-stlxr-status-alias",
      nullptr,
      xav_a64_dump(
        "xfn_b4n41",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n41"),
          sexp(al_sym("stlxr-x"), int64_t{1}, int64_t{1}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "invalid stlxr operand"
    ),
    al_list(
      "a64-neg-b4-orr-bm0-sp",
      nullptr,
      xav_a64_dump(
        "xfn_b4n42",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n42"),
          sexp(al_sym("orr-bm0"), int64_t{31}, int64_t{0}, int64_t{0}, int64_t{3}),
          sexp(al_sym("ret"))
        )
      ),
      "invalid logical bitmask operand (rd=31 writes sp)"
    ),
    al_list(
      "a64-neg-b4-cbz-xzr",
      nullptr,
      xav_a64_dump(
        "xfn_b4n43",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n43"),
          sexp(al_sym("cbz"), int64_t{31}, ".Lx"),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ret"))
        )
      ),
      "invalid cbz/cbnz operand"
    ),
    al_list(
      "a64-neg-b4-no-entry-label",
      nullptr,
      xav_a64_dump("xfn_b4n44", sexp(sexp(al_sym("lbl"), "xfn_other"), sexp(al_sym("ret")))),
      "AArch64 function must start with (lbl"
    ),
    al_list(
      "a64-neg-b4-add-ext-sp-unaligned",
      nullptr,
      xav_a64_dump(
        "xfn_b4n45",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n45"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{24}, int64_t{0}),
          sexp(al_sym("sub-ext"), int64_t{31}, int64_t{31}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "unaligned or out-of-range sp ext adjustment"
    ),
    al_list(
      "a64-neg-b4-stp-pre-out-of-frame",
      nullptr,
      xav_a64_dump(
        "xfn_b4n46",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n46"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "unbalanced or out-of-frame stp-pre on sp"
    ),
    al_list(
      "a64-neg-b4-tc-ffi-slot-strict",
      true,
      xav_a64_dump(
        "xfn_b4n47",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n47"),
          sexp(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{17}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{384}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden write to private TC slot [x28 + 70016]"
    ),
    al_list(
      "a64-neg-b4-x27-ld-ffi-strict",
      true,
      xav_a64_dump(
        "xfn_b4n48",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4n48"),
          sexp(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{17}),
          sexp(al_sym("ldr-x"), int64_t{27}, int64_t{17}, int64_t{384}),
          sexp(al_sym("ret"))
        )
      ),
      "corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-b4-jtbl-and-bm0",
      nullptr,
      xav_a64_jtbl_dump(
        "xfn_b4j1",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4j1"),
          sexp(al_sym("and-bm0"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{1}),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_b4j1"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{1}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_b4j1"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), "xjtd_b4j1"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{15}, int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_b4j1", "xjta_b4j1", "xjtd_b4j1", "xjtd_b4j1", "xjtd_b4j1"))
      ),
      "index x1 not proven in [0, 4)"
    ),
    al_list(
      "a64-neg-b4-jtbl-hi-span",
      nullptr,
      xav_a64_jtbl_dump(
        "xfn_b4j2",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4j2"),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{3}),
          sexp(al_sym("bcond"), "hi", "xjtd_b4j2"),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_b4j2"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_b4j2"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), "xjtd_b4j2"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{15}, int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_b4j2", "xjta_b4j2", "xjtd_b4j2", "xjtd_b4j2"))
      ),
      "bound 4 exceeds table span 3"
    ),
    al_list(
      "a64-neg-b4-jtbl-idx-is-base",
      nullptr,
      xav_a64_jtbl_dump(
        "xfn_b4j3",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4j3"),
          sexp(al_sym("and-bm"), int64_t{16}, int64_t{0}, int64_t{0}, int64_t{1}),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_b4j3"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{16}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_b4j3"),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3"))
      ),
      "unvalidated indirect branch br x16"
    ),
    al_list(
      "a64-neg-b4-jtbl-unscaled",
      nullptr,
      xav_a64_jtbl_dump(
        "xfn_b4j4",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4j4"),
          sexp(al_sym("and-bm"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{1}),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_b4j4"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{1}, int64_t{0}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_b4j4"),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4"))
      ),
      "unvalidated indirect branch br x16"
    ),
    al_list(
      "a64-neg-b4-jtbl-nonlocal-slot",
      nullptr,
      xav_a64_jtbl_dump(
        "xfn_b4j5",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4j5"),
          sexp(al_sym("and-bm"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_b4j5"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{1}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_b4j5"),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_b4j5", "xjta_b4j5", "xfn_other"))
      ),
      "target xfn_other is not a local label"
    ),
    al_list(
      "a64-neg-b4-jtbl-cbz-other-reg",
      nullptr,
      xav_a64_jtbl_dump(
        "xfn_b4j6",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4j6"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb4j6"),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Lb4j6"),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_b4j6"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_b4j6"),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_b4j6", "xjta_b4j6"))
      ),
      "index x0 not proven in [0, 1)"
    ),
  };
}

/// B4 positive fixtures: the real h.catch.enter record head written as one {previous top, x29} pair (rejected as a
/// pointer escape before B4-3; it returns nil, as a TC address left in x0 is a refused result) and the verified
/// catch-top spill `stp-pre 9 30` / `ldp-post 9 30` around a call.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_b4_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-pos-b4-catch-enter-pair",
      true,
      xav_a64_dump(
        "xfn_b4p1",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4p1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb4p1i"),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{32}),
          sexp(al_sym("add-i12"), int64_t{0}, int64_t{28}, int64_t{15}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1952}),
          sexp(al_sym("cmp-r"), int64_t{2}, int64_t{0}),
          sexp(al_sym("bcond"), "cs", ".Lb4p1f"),
          sexp(al_sym("b"), ".Lb4p1g"),
          sexp(al_sym("lbl"), ".Lb4p1i"),
          sexp(al_sym("add-i12"), int64_t{2}, int64_t{28}, int64_t{2}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{512}),
          sexp(al_sym("lbl"), ".Lb4p1g"),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{16}),
          sexp(al_sym("adr-lbl"), int64_t{0}, ".Lb4p1h"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
          sexp(al_sym("lbl"), ".Lb4p1h"),
          sexp(al_sym("lbl"), ".Lb4p1f"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-b4-catch-top-spill",
      true,
      xav_a64_dump(
        "xfn_b4p2",
        sexp(
          sexp(al_sym("lbl"), "xfn_b4p2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{9}, "rt_unwind_return"),
          sexp(al_sym("stp-pre"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldp-post"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
  };
}

/// Build a framed function that runs `pre`, tag-4 guards x0, copies it into x9 and calls its code word with `blr`
/// (the W6 closure-provenance fixtures vary only how x0 is produced).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_w6_clo_call(std::string fname, std::vector<AlVal> pre) {
  return xav_a64_dump(
    fname,
    al_append(al_list(
      al_list(al_sym("lbl"), fname),
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32})
    ), al_append(pre, sexp(
      sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
      sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
      sexp(al_sym("bcond"), "ne", ".Lx"),
      sexp(al_sym("ldur-x"), int64_t{17}, int64_t{0}, int64_t{12}),
      sexp(al_sym("cmp-i"), int64_t{17}, int64_t{1}),
      sexp(al_sym("bcond"), "ne", ".Lx"),
      sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
      sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
      sexp(al_sym("blr"), int64_t{16}),
      sexp(al_sym("lbl"), ".Lx"),
      sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
      sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      sexp(al_sym("ret"))
    )))
  );
}

/// Build a frameless function that runs `pre`, then tail-calls rt_tail_guard (guard code 1 in x11).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_w6_tail_guard(std::string fname, std::vector<AlVal> pre) {
  return xav_a64_dump2(
    fname,
    al_append(al_list(al_list(al_sym("lbl"), fname)), al_append(pre, sexp(
      sexp(al_sym("movz"), int64_t{11}, int64_t{1}, int64_t{0}),
      sexp(al_sym("b"), "rt_tail_guard")
    )))
  );
}

/// Negative W6 fixtures (A7 closure provenance, part 1): forged values reaching the tag-4 guard through constants,
/// label addresses, ALU results, merges, FP moves, own stack slots, thread-context words and static data loads.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_w6_a7_cases_a() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-w6-a7-data-label-blr",
      true,
      xav_a64_dump(
        "xfn_t",
        sexp(
          sexp(al_sym("lbl"), "xfn_t"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{4}),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
          sexp(al_sym("blr"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-movz-movk-blr",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a2",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{4096}, int64_t{1})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-data-label-br",
      true,
      xav_a64_dump(
        "xfn_w6a3",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6a3"),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{4}),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ret"))
        )
      ),
      "unvalidated indirect branch br x16"
    ),
    al_list(
      "a64-neg-w6-a7-movz-movk-br",
      true,
      xav_a64_dump(
        "xfn_w6a4",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6a4"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ret"))
        )
      ),
      "unvalidated indirect branch br x16"
    ),
    al_list(
      "a64-neg-w6-a7-alu-param",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a5",
        sexp(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{4}))
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-local-label",
      nullptr,
      xav_a64_w6_clo_call(
        "xfn_w6a6",
        sexp(sexp(al_sym("adr-lbl-add"), int64_t{0}, ".Lx", int64_t{4}))
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-fn-entry",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a7",
        sexp(sexp(al_sym("adr-lbl-add"), int64_t{0}, "xfn_w6a7", int64_t{4}))
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-stack-launder",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a8",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-stack-uninit",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a9",
        sexp(sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}))
      ),
      "read of unwritten stack bytes"
    ),
    al_list(
      "a64-neg-w6-a7-stack-partial",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a10",
        sexp(
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("stur-w"), int64_t{1}, int64_t{29}, int64_t{-12}),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-stack-released",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a11",
        sexp(
          sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("ldp-post"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{31}, int64_t{-16})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-tc-extra-arg",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a12",
        sexp(
          sexp(al_sym("movz"), int64_t{1}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{1}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{28}, int64_t{512}),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{28}, int64_t{512})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-tc-mv-root",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a13",
        sexp(
          sexp(al_sym("movz"), int64_t{1}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{1}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{28}, int64_t{240}),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{28}, int64_t{240})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-tc-partial",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a14",
        sexp(
          sexp(al_sym("str-w"), int64_t{1}, int64_t{28}, int64_t{512}),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{28}, int64_t{512})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-merge",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a15",
        sexp(
          sexp(al_sym("cbz"), int64_t{1}, ".La"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("lbl"), ".La")
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-csel",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a16",
        sexp(
          sexp(al_sym("movz"), int64_t{2}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("csel"), int64_t{0}, int64_t{0}, int64_t{2}, "eq")
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-fmov-launder",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a17",
        sexp(
          sexp(al_sym("movz"), int64_t{1}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{1}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{1}),
          sexp(al_sym("fmov-xd"), int64_t{0}, int64_t{0})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-static-str-load",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a18",
        sexp(
          sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{1}, int64_t{6})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-static-pool-load",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a19",
        sexp(
          sexp(al_sym("adr-lbl"), int64_t{1}, "xba_dfk_1"),
          sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{1}, int64_t{0})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-partial-load",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a20",
        sexp(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{1}, int64_t{0}))
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-x27-launder",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a21",
        sexp(
          sexp(al_sym("movz"), int64_t{1}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{1}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{27}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{27}, int64_t{0})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-unk-ptr-load",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a22",
        sexp(
          sexp(al_sym("orr-r"), int64_t{2}, int64_t{31}, int64_t{28}),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{2}, int64_t{512})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-a7-movz-tag4",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6a23",
        sexp(sexp(al_sym("movz"), int64_t{0}, int64_t{4100}, int64_t{0}))
      ),
      "unvalidated indirect call blr x16"
    ),
  };
}

/// Negative W6 fixtures (A7 closure provenance, part 2): the closure environment x9 and the runtime sinks that call a
/// register-supplied closure or code address (rt_call_clo*, rt_b_funcall / rt_b_apply argv[0], rt_tail_guard x10,
/// rt_alloc_clo code pointer).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_w6_a7_cases_b() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-w6-a7-x9-env-blr",
      true,
      xav_a64_dump(
        "xfn_w6b1",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("adr-lbl-add"), int64_t{9}, "xstr_7", int64_t{4}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
          sexp(al_sym("blr"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "closure call blr x16 without a guarded closure environment in x9"
    ),
    al_list(
      "a64-neg-w6-a7-x9-env-br",
      true,
      xav_a64_dump(
        "xfn_w6b2",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b2"),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("movz"), int64_t{9}, int64_t{4}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ret"))
        )
      ),
      "closure tail br x16 without a guarded closure environment in x9"
    ),
    al_list(
      "a64-neg-w6-a7-x9-env-clobbered",
      true,
      xav_a64_dump(
        "xfn_w6b3",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{0}, int64_t{4}),
          sexp(al_sym("blr"), int64_t{16}),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "closure call blr x16 without a guarded closure environment in x9"
    ),
    al_list(
      "a64-neg-w6-a7-call-clo-forged",
      true,
      xav_a64_dump(
        "xfn_w6b4",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b4"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("bl"), "rt_call_clo"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "closure dispatcher rt_call_clo called with an unverified closure value in x0"
    ),
    al_list(
      "a64-neg-w6-a7-call-clo-data-label",
      nullptr,
      xav_a64_dump(
        "xfn_w6b5",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b5"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{4}),
          sexp(al_sym("bl"), "rt_call_clo"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "closure dispatcher rt_call_clo called with an unverified closure value in x0"
    ),
    al_list(
      "a64-neg-w6-a7-funcall-argv-forged",
      true,
      xav_a64_dump(
        "xfn_w6b6",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b6"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("sub-i"), int64_t{1}, int64_t{29}, int64_t{16}),
          sexp(al_sym("bl"), "rt_b_funcall"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "closure dispatcher rt_b_funcall called with an unverified closure value in argv[0]"
    ),
    al_list(
      "a64-neg-w6-a7-apply-argv-unknown",
      true,
      xav_a64_dump(
        "xfn_w6b7",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b7"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_apply"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "closure dispatcher rt_b_apply called with an unverified closure value in argv[0]"
    ),
    al_list(
      "a64-neg-w6-a7-tail-guard-int",
      true,
      xav_a64_w6_tail_guard(
        "xfn_w6b8",
        sexp(sexp(al_sym("movz"), int64_t{10}, int64_t{4096}, int64_t{0}))
      ),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ),
    al_list(
      "a64-neg-w6-a7-tail-guard-cond",
      true,
      xav_a64_dump(
        "xfn_w6b9",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b9"),
          sexp(al_sym("movz"), int64_t{10}, int64_t{4096}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{11}, int64_t{1}, int64_t{0}),
          sexp(al_sym("cbz"), int64_t{0}, "rt_tail_guard"),
          sexp(al_sym("ret"))
        )
      ),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ),
    al_list(
      "a64-neg-w6-a7-tail-guard-disp",
      true,
      xav_a64_w6_tail_guard(
        "xfn_w6b10",
        sexp(
          sexp(al_sym("adr-lbl"), int64_t{10}, "rt_call_clo"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{4096}, int64_t{1})
        )
      ),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ),
    al_list(
      "a64-neg-w6-a7-tail-guard-trap",
      nullptr,
      xav_a64_w6_tail_guard(
        "xfn_w6b11",
        sexp(sexp(al_sym("adr-lbl"), int64_t{10}, "rt_unwind_return"))
      ),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ),
    al_list(
      "a64-neg-w6-a7-tail-guard-self",
      nullptr,
      xav_a64_w6_tail_guard(
        "xfn_w6b12",
        sexp(sexp(al_sym("adr-lbl"), int64_t{10}, "rt_tail_guard"))
      ),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ),
    al_list(
      "a64-neg-w6-a7-tail-guard-no-env",
      true,
      xav_a64_w6_tail_guard(
        "xfn_w6b13",
        sexp(
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", "rt_err_notfn"),
          sexp(al_sym("ldur-x"), int64_t{10}, int64_t{0}, int64_t{4})
        )
      ),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ),
    al_list(
      "a64-neg-w6-a7-alloc-clo-int",
      true,
      xav_a64_dump(
        "xfn_w6b14",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b14"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{4096}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_alloc_clo"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "rt_alloc_clo code pointer x0 is not a verified function entry"
    ),
    al_list(
      "a64-neg-w6-a7-alloc-clo-disp",
      true,
      xav_a64_dump(
        "xfn_w6b15",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b15"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl"), int64_t{0}, "rt_b_funcall"),
          sexp(al_sym("bl"), "rt_alloc_clo"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "rt_alloc_clo code pointer x0 is not a verified function entry"
    ),
    al_list(
      "a64-neg-w6-a7-alloc-clo-data",
      true,
      xav_a64_dump(
        "xfn_w6b16",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b16"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl"), int64_t{0}, "xstr_7"),
          sexp(al_sym("bl"), "rt_alloc_clo"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "rt_alloc_clo code pointer x0 is not a verified function entry"
    ),
    al_list(
      "a64-neg-w6-a7-alloc-clo-entry-plus",
      true,
      xav_a64_dump2(
        "xfn_w6b17",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6b17"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl"), int64_t{0}, "xfn_w6sib"),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{4}),
          sexp(al_sym("bl"), "rt_alloc_clo"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "rt_alloc_clo code pointer x0 is not a verified function entry"
    ),
  };
}

/// Negative W6 fixtures (A6): unsaved writes of the callee-saved FP/SIMD registers d8..d15 (scalar, load, NEON lane and
/// vector destinations), wrong-slot / partial / overwritten restores, and tail exits with a dirty register.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_w6_a6_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-w6-a6-fmov-dx-d8",
      true,
      xav_a64_dump(
        "xfn_t",
        sexp(
          sexp(al_sym("lbl"), "xfn_t"),
          sexp(al_sym("fmov-dx"), int64_t{8}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=128"
    ),
    al_list(
      "a64-neg-w6-a6-fadd-d8",
      true,
      xav_a64_dump(
        "xfn_t",
        sexp(
          sexp(al_sym("lbl"), "xfn_t"),
          sexp(al_sym("fadd-d"), int64_t{8}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=128"
    ),
    al_list(
      "a64-neg-w6-a6-ldr-q8",
      true,
      xav_a64_dump(
        "xfn_t",
        sexp(
          sexp(al_sym("lbl"), "xfn_t"),
          sexp(al_sym("ldr-q"), int64_t{8}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=128"
    ),
    al_list(
      "a64-neg-w6-a6-movi0-d8",
      true,
      xav_a64_dump(
        "xfn_t",
        sexp(
          sexp(al_sym("lbl"), "xfn_t"),
          sexp(al_sym("v-movi0"), int64_t{8}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=128"
    ),
    al_list(
      "a64-neg-w6-a6-dup-elt-d15",
      true,
      xav_a64_dump(
        "xfn_w6c5",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c5"),
          sexp(al_sym("v-dup-elt"), al_sym("s4"), int64_t{15}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=16384"
    ),
    al_list(
      "a64-neg-w6-a6-v-add-d9",
      true,
      xav_a64_dump(
        "xfn_w6c6",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c6"),
          sexp(al_sym("v-add"), al_sym("s4"), int64_t{9}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=256"
    ),
    al_list(
      "a64-neg-w6-a6-scvtf-d12",
      true,
      xav_a64_dump(
        "xfn_w6c7",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c7"),
          sexp(al_sym("scvtf-dx"), int64_t{12}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=2048"
    ),
    al_list(
      "a64-neg-w6-a6-fmadd-d13",
      true,
      xav_a64_dump(
        "xfn_w6c8",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c8"),
          sexp(al_sym("fmadd-d"), int64_t{13}, int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=4096"
    ),
    al_list(
      "a64-neg-w6-a6-ldp-d-unsaved",
      true,
      xav_a64_dump(
        "xfn_w6c9",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c9"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stp-off"), int64_t{0}, int64_t{1}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("ldp-d-off"), int64_t{10}, int64_t{11}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=1536"
    ),
    al_list(
      "a64-neg-w6-a6-wrong-slot",
      true,
      xav_a64_dump(
        "xfn_w6c10",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c10"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stur-d"), int64_t{8}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("fmov-dx"), int64_t{8}, int64_t{0}),
          sexp(al_sym("ldur-d"), int64_t{8}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=128"
    ),
    al_list(
      "a64-neg-w6-a6-partial-restore",
      true,
      xav_a64_dump(
        "xfn_w6c11",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c11"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stur-d"), int64_t{8}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("fmov-dx"), int64_t{8}, int64_t{0}),
          sexp(al_sym("ldur-s"), int64_t{8}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=128"
    ),
    al_list(
      "a64-neg-w6-a6-save-overwritten",
      true,
      xav_a64_dump(
        "xfn_w6c12",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c12"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stur-d"), int64_t{8}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("fmov-dx"), int64_t{8}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldur-d"), int64_t{8}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=128"
    ),
    al_list(
      "a64-neg-w6-a6-dirty-save",
      true,
      xav_a64_dump(
        "xfn_w6c13",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c13"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("fmov-dx"), int64_t{8}, int64_t{0}),
          sexp(al_sym("stur-d"), int64_t{8}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldur-d"), int64_t{8}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=128"
    ),
    al_list(
      "a64-neg-w6-a6-gpr-restore-keeps-fp",
      true,
      xav_a64_dump(
        "xfn_w6c14",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c14"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("movz"), int64_t{19}, int64_t{1}, int64_t{0}),
          sexp(al_sym("fmov-dx"), int64_t{8}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=128"
    ),
    al_list(
      "a64-neg-w6-a6-q-save-clobbered",
      true,
      xav_a64_dump(
        "xfn_w6c15",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c15"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("stur-q"), int64_t{8}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("v-add"), al_sym("s4"), int64_t{8}, int64_t{0}, int64_t{1}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("ldur-q"), int64_t{8}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "unrestored callee-saved register(s) mask=128"
    ),
    al_list(
      "a64-neg-w6-a6-tail-dirty",
      nullptr,
      xav_a64_dump(
        "xfn_w6c16",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c16"),
          sexp(al_sym("fmov-dd"), int64_t{8}, int64_t{0}),
          sexp(al_sym("b"), "xfn:other")
        )
      ),
      "tail branch to xfn:other with unrestored callee-saved register(s) mask=128"
    ),
    al_list(
      "a64-neg-w6-a6-cond-tail-dirty",
      nullptr,
      xav_a64_dump(
        "xfn_w6c17",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6c17"),
          sexp(al_sym("fsqrt-d"), int64_t{14}, int64_t{0}),
          sexp(al_sym("cbz"), int64_t{0}, "xfn:other"),
          sexp(al_sym("fmov-dd"), int64_t{14}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "conditional tail branch to xfn:other with unrestored callee-saved register(s) mask=8192"
    ),
  };
}

/// Negative W6 fixtures (A8 fused unwind tail, bonus red team): the fused `ldp-off 29 16 9 1` tail needs a verified
/// catch top, runtime cells and code labels are not loadable by `adr-ldr-x`, and nothing may be stored through a static
/// label address (jump tables, static closures, code and literals live in the writable image).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_w6_b_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-w6-a8-fused-tail-unverified",
      true,
      xav_a64_dump(
        "xfn_w6d1",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d1"),
          sexp(al_sym("ldp-off"), int64_t{29}, int64_t{16}, int64_t{9}, int64_t{1}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
          sexp(al_sym("br"), int64_t{16})
        )
      ),
      "catch unwind tail without verified non-null catch-top in x9"
    ),
    al_list(
      "a64-neg-w6-a8-fused-not-tail",
      true,
      xav_a64_dump(
        "xfn_w6d2",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d2"),
          sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{9}, "rt_unwind_return"),
          sexp(al_sym("ldp-off"), int64_t{29}, int64_t{16}, int64_t{9}, int64_t{1}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
          sexp(al_sym("ret"))
        )
      ),
      "corrupted frame pointer x29"
    ),
    al_list(
      "a64-neg-w6-adr-ldr-main-tc",
      true,
      xav_a64_dump(
        "xfn_w6d3",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d3"),
          sexp(al_sym("adr-ldr-x"), int64_t{0}, "rt_sa_main_tc"),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{504}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden adr-ldr-x of runtime cell: rt_sa_main_tc"
    ),
    al_list(
      "a64-neg-w6-adr-lbl-main-tc",
      nullptr,
      xav_a64_dump(
        "xfn_w6d4",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d4"),
          sexp(al_sym("adr-lbl"), int64_t{0}, "rt_sa_main_tc"),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{504}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden adr-lbl of runtime data or internal label: rt_sa_main_tc"
    ),
    al_list(
      "a64-neg-w6-adr-lbl-rt-internal",
      nullptr,
      xav_a64_dump(
        "xfn_w6d5",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d5"),
          sexp(al_sym("adr-lbl"), int64_t{0}, "rt_gc_run"),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden adr-lbl of runtime data or internal label: rt_gc_run"
    ),
    al_list(
      "a64-neg-w6-adr-ldr-jtbl",
      nullptr,
      xav_a64_dump(
        "xfn_w6d6",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d6"),
          sexp(al_sym("adr-ldr-x"), int64_t{0}, "xjtbl_w6"),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden adr-ldr-x of code or jump-table label: xjtbl_w6"
    ),
    al_list(
      "a64-neg-w6-adr-ldr-fn-entry",
      nullptr,
      xav_a64_dump(
        "xfn_w6d7",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d7"),
          sexp(al_sym("adr-ldr-x"), int64_t{0}, "xfn_w6d7"),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden adr-ldr-x of code or jump-table label: xfn_w6d7"
    ),
    al_list(
      "a64-neg-w6-adr-ldr-local",
      nullptr,
      xav_a64_dump(
        "xfn_w6d8",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d8"),
          sexp(al_sym("adr-ldr-x"), int64_t{0}, ".Lx"),
          sexp(al_sym("lbl"), ".Lx"),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden adr-ldr-x of code or jump-table label: .Lx"
    ),
    al_list(
      "a64-neg-w6-jtbl-overwrite",
      true,
      xav_a64_jtbl_dump(
        "xfn_w6d9",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d9"),
          sexp(al_sym("adr-lbl"), int64_t{1}, "xjtbl_w6d9"),
          sexp(al_sym("movz"), int64_t{2}, int64_t{4096}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_w6d9"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_w6d9"),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_w6d9", "xjta_w6d9"))
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-w6-static-clo-overwrite",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6d10",
        sexp(
          sexp(al_sym("adr-lbl"), int64_t{1}, "xclo_w6"),
          sexp(al_sym("movz"), int64_t{2}, int64_t{4096}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{1}, int64_t{8}),
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xclo_w6", int64_t{4})
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-w6-code-overwrite",
      true,
      xav_a64_dump(
        "xfn_w6d11",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d11"),
          sexp(al_sym("adr-lbl"), int64_t{0}, "xfn_w6d11"),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x0"
    ),
    al_list(
      "a64-neg-w6-static-derived-store",
      true,
      xav_a64_dump(
        "xfn_w6d12",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d12"),
          sexp(al_sym("adr-lbl-add"), int64_t{1}, "xclo_w6", int64_t{4}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{4}),
          sexp(al_sym("stp-off"), int64_t{3}, int64_t{4}, int64_t{2}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-w6-literal-store",
      true,
      xav_a64_dump(
        "xfn_w6d13",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d13"),
          sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
          sexp(al_sym("str-b"), int64_t{0}, int64_t{1}, int64_t{14}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-w6-static-atomic",
      true,
      xav_a64_dump(
        "xfn_w6d14",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d14"),
          sexp(al_sym("adr-lbl"), int64_t{2}, "xjtbl_w6"),
          sexp(al_sym("ldaddal-x"), int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-w6-static-loaded-base",
      true,
      xav_a64_dump(
        "xfn_w6d15",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6d15"),
          sexp(al_sym("adr-lbl"), int64_t{1}, "xjtbl_w6"),
          sexp(al_sym("ldr-x"), int64_t{2}, int64_t{1}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
  };
}

/// Build a real-shaped catch function: a 144-byte frame saving x19..x25 and d8..d15, the compiler catch-enter sequence
/// installing handler `.Lh`, the protected code `mid`, the record pop, and a handler running `hnd` before restoring every
/// callee-saved register and joining the epilogue.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_w6_catch_fn(std::string fname, std::vector<AlVal> mid, std::vector<AlVal> hnd) {
  return xav_a64_dump(
    fname,
    al_append(al_list(al_list(al_sym("lbl"), fname)), al_append(sexp(
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{144}),
      sexp(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
      sexp(al_sym("stp-off"), int64_t{22}, int64_t{21}, int64_t{29}, int64_t{-5}),
      sexp(al_sym("stp-off"), int64_t{24}, int64_t{23}, int64_t{29}, int64_t{-7}),
      sexp(al_sym("stur-x"), int64_t{25}, int64_t{29}, int64_t{-72}),
      sexp(al_sym("stp-d-off"), int64_t{9}, int64_t{8}, int64_t{29}, int64_t{-11}),
      sexp(al_sym("stp-d-off"), int64_t{11}, int64_t{10}, int64_t{29}, int64_t{-13}),
      sexp(al_sym("stp-d-off"), int64_t{13}, int64_t{12}, int64_t{29}, int64_t{-15}),
      sexp(al_sym("stp-d-off"), int64_t{15}, int64_t{14}, int64_t{29}, int64_t{-17}),
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
      sexp(al_sym("cbz"), int64_t{1}, ".Li"),
      sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{32}),
      sexp(al_sym("add-i12"), int64_t{0}, int64_t{28}, int64_t{15}),
      sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1952}),
      sexp(al_sym("cmp-r"), int64_t{2}, int64_t{0}),
      sexp(al_sym("bcond"), "cs", ".Lf"),
      sexp(al_sym("b"), ".Lg"),
      sexp(al_sym("lbl"), ".Li"),
      sexp(al_sym("add-i12"), int64_t{2}, int64_t{28}, int64_t{2}),
      sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{512}),
      sexp(al_sym("lbl"), ".Lg"),
      sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
      sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{16}),
      sexp(al_sym("adr-lbl"), int64_t{0}, ".Lh"),
      sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{24}),
      sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208})
    ), al_append(mid, al_append(sexp(
      sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{208}),
      sexp(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{0}),
      sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
      sexp(al_sym("b"), ".Lj"),
      sexp(al_sym("lbl"), ".Lh")
    ), al_append(hnd, sexp(
      sexp(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
      sexp(al_sym("ldp-off"), int64_t{22}, int64_t{21}, int64_t{29}, int64_t{-5}),
      sexp(al_sym("ldp-off"), int64_t{24}, int64_t{23}, int64_t{29}, int64_t{-7}),
      sexp(al_sym("ldur-x"), int64_t{25}, int64_t{29}, int64_t{-72}),
      sexp(al_sym("ldp-d-off"), int64_t{9}, int64_t{8}, int64_t{29}, int64_t{-11}),
      sexp(al_sym("ldp-d-off"), int64_t{11}, int64_t{10}, int64_t{29}, int64_t{-13}),
      sexp(al_sym("ldp-d-off"), int64_t{13}, int64_t{12}, int64_t{29}, int64_t{-15}),
      sexp(al_sym("ldp-d-off"), int64_t{15}, int64_t{14}, int64_t{29}, int64_t{-17}),
      sexp(al_sym("lbl"), ".Lj"),
      sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
      sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), ".Lf"),
      sexp(al_sym("bl"), "rt_err_catch_depth"),
      sexp(al_sym("brk"), int64_t{0})
    ))))))
  );
}

/// Build a small framed function that installs a catch record with handler `.Lh` and then runs `tail-insts`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_w6_install_then(std::string fname, std::vector<AlVal> tail_insts) {
  return xav_a64_dump(
    fname,
    al_append(al_list(al_list(al_sym("lbl"), fname)), al_append(sexp(
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
      sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{32}),
      sexp(al_sym("add-i12"), int64_t{0}, int64_t{28}, int64_t{15}),
      sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1952}),
      sexp(al_sym("cmp-r"), int64_t{2}, int64_t{0}),
      sexp(al_sym("bcond"), "cs", ".Lh"),
      sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
      sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{16}),
      sexp(al_sym("adr-lbl"), int64_t{0}, ".Lh"),
      sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{24}),
      sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208})
    ), al_append(tail_insts, sexp(
      sexp(al_sym("lbl"), ".Lh"),
      sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
      sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      sexp(al_sym("ret"))
    ))))
  );
}

/// Negative W6 fixtures (catch handlers, bonus red team): a handler block entered only by the unwinder is verified with
/// the unwind-entry state, record fields change only through the exact catch-enter sequence, an installed record pins
/// the frame (no ret, tail exit or inline unwind tail), and every potential throw needs a known handler stack.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_w6_catch_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-w6-handler-x18",
      true,
      xav_a64_w6_catch_fn(
        "xfn_w6e1",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(sexp(al_sym("movz"), int64_t{18}, int64_t{0}, int64_t{0}))
      ),
      "forbidden write to platform register x18"
    ),
    al_list(
      "a64-neg-w6-handler-private-tc",
      true,
      xav_a64_w6_catch_fn(
        "xfn_w6e2",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(sexp(al_sym("str-x"), int64_t{0}, int64_t{28}, int64_t{504}))
      ),
      "forbidden write to private TC slot [x28 + 504]"
    ),
    al_list(
      "a64-neg-w6-handler-below-sp",
      true,
      xav_a64_w6_catch_fn(
        "xfn_w6e3",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(sexp(al_sym("stur-x"), int64_t{0}, int64_t{31}, int64_t{-16}))
      ),
      "write below stack pointer sp"
    ),
    al_list(
      "a64-neg-w6-handler-save-overwritten",
      true,
      xav_a64_w6_catch_fn(
        "xfn_w6e4",
        sexp(
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("bl"), "rt_b_car")
        ),
        {}
      ),
      "ret with unrestored callee-saved register(s) mask=1"
    ),
    al_list(
      "a64-neg-w6-handler-rewritten",
      true,
      xav_a64_w6_catch_fn(
        "xfn_w6e5",
        sexp(
          sexp(al_sym("add-i12"), int64_t{3}, int64_t{28}, int64_t{2}),
          sexp(al_sym("add-i"), int64_t{3}, int64_t{3}, int64_t{512}),
          sexp(al_sym("adr-lbl"), int64_t{0}, ".Lj"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{3}, int64_t{24}),
          sexp(al_sym("bl"), "rt_b_car")
        ),
        {}
      ),
      "catch record field store outside the verified catch-enter sequence"
    ),
    al_list(
      "a64-neg-w6-record-sp-rewritten",
      true,
      xav_a64_w6_catch_fn(
        "xfn_w6e6",
        sexp(
          sexp(al_sym("sub-i"), int64_t{0}, int64_t{31}, int64_t{16}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{16}),
          sexp(al_sym("bl"), "rt_b_car")
        ),
        {}
      ),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ),
    al_list(
      "a64-neg-w6-throw-above-record-sp",
      true,
      xav_a64_w6_catch_fn(
        "xfn_w6e7",
        sexp(
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16})
        ),
        {}
      ),
      "potential throw outside the frame of its installed catch record"
    ),
    al_list(
      "a64-neg-w6-handler-stack-unknown",
      true,
      xav_a64_w6_catch_fn(
        "xfn_w6e8",
        sexp(
          sexp(al_sym("ldr-x"), int64_t{5}, int64_t{28}, int64_t{208}),
          sexp(al_sym("str-x"), int64_t{5}, int64_t{28}, int64_t{208}),
          sexp(al_sym("bl"), "rt_b_car")
        ),
        {}
      ),
      "potential throw with an unknown catch handler stack"
    ),
    al_list(
      "a64-neg-w6-ret-record-installed",
      true,
      xav_a64_w6_install_then(
        "xfn_w6e9",
        sexp(
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "ret with own catch record still installed"
    ),
    al_list(
      "a64-neg-w6-tail-record-installed",
      nullptr,
      xav_a64_w6_install_then(
        "xfn_w6e10",
        sexp(
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("b"), "xfn:other")
        )
      ),
      "tail branch to xfn:other with own catch record still installed"
    ),
    al_list(
      "a64-neg-w6-unwind-tail-record-installed",
      true,
      xav_a64_w6_install_then(
        "xfn_w6e11",
        sexp(
          sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{9}, "rt_unwind_return"),
          sexp(al_sym("ldr-x"), int64_t{29}, int64_t{9}, int64_t{8}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
          sexp(al_sym("br"), int64_t{16})
        )
      ),
      "catch unwind tail with own catch record still installed"
    ),
    al_list(
      "a64-neg-w6-handler-stack-merge",
      true,
      xav_a64_w6_install_then(
        "xfn_w6e12",
        sexp(
          sexp(al_sym("cbz"), int64_t{3}, ".Lm"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
          sexp(al_sym("lbl"), ".Lm"),
          sexp(al_sym("nop"))
        )
      ),
      "catch handler stack mismatch at CFG merge"
    ),
    al_list(
      "a64-neg-w6-catch-enter-reordered",
      true,
      xav_a64_dump(
        "xfn_w6e13",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6e13"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{32}),
          sexp(al_sym("add-i12"), int64_t{0}, int64_t{28}, int64_t{15}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1952}),
          sexp(al_sym("cmp-r"), int64_t{2}, int64_t{0}),
          sexp(al_sym("bcond"), "cs", ".Lh"),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("adr-lbl"), int64_t{3}, ".Lh"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{16}),
          sexp(al_sym("str-x"), int64_t{3}, int64_t{2}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208}),
          sexp(al_sym("lbl"), ".Lh"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "catch record field store outside the verified catch-enter sequence"
    ),
    al_list(
      "a64-neg-w6-catch-enter-frameless",
      true,
      xav_a64_dump(
        "xfn_w6e14",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6e14"),
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{32}),
          sexp(al_sym("add-i12"), int64_t{0}, int64_t{28}, int64_t{15}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1952}),
          sexp(al_sym("cmp-r"), int64_t{2}, int64_t{0}),
          sexp(al_sym("bcond"), "cs", ".Lh"),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{16}),
          sexp(al_sym("adr-lbl"), int64_t{0}, ".Lh"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
          sexp(al_sym("lbl"), ".Lh"),
          sexp(al_sym("ret"))
        )
      ),
      "catch record installed outside an active x29 frame"
    ),
    al_list(
      "a64-neg-w6-paired-catch-enter-alias",
      true,
      xav_a64_dump(
        "xfn_w6e15",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6e15"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{32}),
          sexp(al_sym("add-i12"), int64_t{0}, int64_t{28}, int64_t{15}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1952}),
          sexp(al_sym("cmp-r"), int64_t{2}, int64_t{0}),
          sexp(al_sym("bcond"), "cs", ".Lh"),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("adr-lbl"), int64_t{0}, ".Lh"),
          sexp(al_sym("stp-off"), int64_t{0}, int64_t{0}, int64_t{2}, int64_t{2}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208}),
          sexp(al_sym("lbl"), ".Lh"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "catch record field store outside the verified catch-enter sequence"
    ),
  };
}

/// Build a framed function (32-byte locals) running `body`; used by the review fixtures.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_w6_framed(std::string fname, std::vector<AlVal> body) {
  return xav_a64_dump(
    fname,
    al_append(al_list(
      al_list(al_sym("lbl"), fname),
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32})
    ), al_append(body, sexp(
      sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
      sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      sexp(al_sym("ret"))
    )))
  );
}

/// Negative W6 fixtures (independent review of the W6 hardening): register-offset index operands, static-address taint
/// laundered through stack/TC words or FP registers, and catch records re-installed while live or built from a stale top.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_w6_review_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-w6-rv-ldr-rx-frame-index",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6f1",
        sexp(
          sexp(al_sym("movz"), int64_t{2}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{65520}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{1}, int64_t{65535}, int64_t{1}),
          sexp(al_sym("movk"), int64_t{1}, int64_t{65535}, int64_t{2}),
          sexp(al_sym("movk"), int64_t{1}, int64_t{65535}, int64_t{3}),
          sexp(al_sym("ldr-rx"), int64_t{0}, int64_t{1}, int64_t{29}, int64_t{0})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-rv-ldr-rx-tc-index",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6f2",
        sexp(
          sexp(al_sym("movz"), int64_t{2}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{512}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{512}, int64_t{0}),
          sexp(al_sym("ldr-rx"), int64_t{0}, int64_t{1}, int64_t{28}, int64_t{0})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-rv-ldr-rx-static-index",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6f3",
        sexp(
          sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{6}, int64_t{0}),
          sexp(al_sym("ldr-rx"), int64_t{0}, int64_t{2}, int64_t{1}, int64_t{0})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-rv-str-rx-frame-index",
      true,
      xav_a64_w6_framed(
        "xfn_w6f4",
        sexp(
          sexp(al_sym("movz"), int64_t{1}, int64_t{40}, int64_t{0}),
          sexp(al_sym("str-rx"), int64_t{0}, int64_t{1}, int64_t{29}, int64_t{0})
        )
      ),
      "forbidden indexed store with frame/stack/TC index x29"
    ),
    al_list(
      "a64-neg-w6-rv-str-rx-tc-index",
      true,
      xav_a64_dump(
        "xfn_w6f5",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6f5"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{504}, int64_t{0}),
          sexp(al_sym("str-rx"), int64_t{0}, int64_t{1}, int64_t{28}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden indexed store with frame/stack/TC index x28"
    ),
    al_list(
      "a64-neg-w6-rv-str-rx-stack-index",
      true,
      xav_a64_w6_framed(
        "xfn_w6f6",
        sexp(
          sexp(al_sym("mov-rr"), int64_t{2}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{48}, int64_t{0}),
          sexp(al_sym("str-rw"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{0})
        )
      ),
      "forbidden indexed store with frame/stack/TC index x2"
    ),
    al_list(
      "a64-neg-w6-rv-str-rx-static-index",
      true,
      xav_a64_dump(
        "xfn_w6f7",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6f7"),
          sexp(al_sym("adr-lbl"), int64_t{1}, "xjtbl_w6"),
          sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-rx"), int64_t{0}, int64_t{2}, int64_t{1}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
    al_list(
      "a64-neg-w6-rv-sa-stack-spill",
      true,
      xav_a64_w6_framed(
        "xfn_w6f8",
        sexp(
          sexp(al_sym("adr-lbl"), int64_t{1}, "xjtbl_w6"),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldur-x"), int64_t{2}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0})
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-w6-rv-sa-tc-spill",
      true,
      xav_a64_dump(
        "xfn_w6f9",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6f9"),
          sexp(al_sym("adr-lbl"), int64_t{1}, "xjtbl_w6"),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{28}, int64_t{512}),
          sexp(al_sym("ldr-x"), int64_t{2}, int64_t{28}, int64_t{512}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-w6-rv-sa-partial-spill",
      true,
      xav_a64_w6_framed(
        "xfn_w6f10",
        sexp(
          sexp(al_sym("adr-lbl"), int64_t{1}, "xjtbl_w6"),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("stur-w"), int64_t{3}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldur-x"), int64_t{2}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0})
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-w6-rv-sa-below-sp",
      true,
      xav_a64_w6_framed(
        "xfn_w6f11",
        sexp(
          sexp(al_sym("stp-pre"), int64_t{3}, int64_t{4}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("ldp-post"), int64_t{3}, int64_t{4}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ldur-x"), int64_t{2}, int64_t{31}, int64_t{-16}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0})
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-w6-rv-sa-fmov",
      true,
      xav_a64_dump(
        "xfn_w6f12",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6f12"),
          sexp(al_sym("adr-lbl"), int64_t{1}, "xjtbl_w6"),
          sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{1}),
          sexp(al_sym("fmov-xd"), int64_t{2}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-w6-rv-sa-scvtf",
      true,
      xav_a64_dump(
        "xfn_w6f13",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6f13"),
          sexp(al_sym("adr-lbl"), int64_t{1}, "xclo_w6"),
          sexp(al_sym("scvtf-dx"), int64_t{0}, int64_t{1}),
          sexp(al_sym("fadd-d"), int64_t{3}, int64_t{0}, int64_t{4}),
          sexp(al_sym("fcvtzs-xd"), int64_t{2}, int64_t{3}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-w6-rv-sa-fp-reload",
      true,
      xav_a64_w6_framed(
        "xfn_w6f14",
        sexp(
          sexp(al_sym("adr-lbl"), int64_t{1}, "xjtbl_w6"),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldur-d"), int64_t{0}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("fmov-xd"), int64_t{2}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0})
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-w6-rv-sa-fp-spill",
      true,
      xav_a64_w6_framed(
        "xfn_w6f21",
        sexp(
          sexp(al_sym("adr-lbl"), int64_t{1}, "xjtbl_w6"),
          sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{1}),
          sexp(al_sym("stur-d"), int64_t{0}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldur-x"), int64_t{2}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0})
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-w6-rv-sa-neon-lane",
      true,
      xav_a64_dump(
        "xfn_w6f22",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6f22"),
          sexp(al_sym("adr-lbl"), int64_t{1}, "xjtbl_w6"),
          sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{0}, int64_t{1}),
          sexp(al_sym("v-umov-d"), int64_t{2}, int64_t{0}, int64_t{1}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "forbidden store through static code/data label address x2"
    ),
    al_list(
      "a64-neg-w6-rv-sa-spill-static-load",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6f15",
        sexp(
          sexp(al_sym("adr-lbl-add"), int64_t{1}, "xstr_7", int64_t{2}),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldur-x"), int64_t{2}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{2}, int64_t{6})
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-w6-rv-reinstall-initial-frame",
      true,
      xav_a64_w6_framed(
        "xfn_w6f16",
        sexp(
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{1}, ".Li"),
          sexp(al_sym("b"), ".Lo"),
          sexp(al_sym("lbl"), ".Li"),
          sexp(al_sym("add-i12"), int64_t{2}, int64_t{28}, int64_t{2}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{512}),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{16}),
          sexp(al_sym("adr-lbl"), int64_t{0}, ".Lo"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldr-x"), int64_t{5}, int64_t{28}, int64_t{208}),
          sexp(al_sym("add-i12"), int64_t{3}, int64_t{28}, int64_t{2}),
          sexp(al_sym("add-i"), int64_t{3}, int64_t{3}, int64_t{512}),
          sexp(al_sym("stp-off"), int64_t{5}, int64_t{29}, int64_t{3}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{3}, int64_t{16}),
          sexp(al_sym("adr-lbl"), int64_t{0}, ".Lo"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{3}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{3}, int64_t{28}, int64_t{208}),
          sexp(al_sym("lbl"), ".Lo")
        )
      ),
      "TC initial catch frame installed while the catch top may be non-null"
    ),
    al_list(
      "a64-neg-w6-rv-reinstall-record",
      true,
      xav_a64_w6_install_then(
        "xfn_w6f17",
        sexp(
          sexp(al_sym("ldr-x"), int64_t{5}, int64_t{28}, int64_t{208}),
          sexp(al_sym("stp-off"), int64_t{5}, int64_t{29}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{16}),
          sexp(al_sym("adr-lbl"), int64_t{0}, ".Lh"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208})
        )
      ),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ),
    al_list(
      "a64-neg-w6-rv-record-stale-top",
      true,
      xav_a64_w6_install_then(
        "xfn_w6f18",
        sexp(
          sexp(al_sym("add-i"), int64_t{3}, int64_t{1}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{12}, int64_t{63392}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{11}, int64_t{28}, int64_t{12}),
          sexp(al_sym("cmp-r"), int64_t{3}, int64_t{11}),
          sexp(al_sym("bcond"), "cs", "rt_err_catch_depth"),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{3}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{3}, int64_t{16}),
          sexp(al_sym("adr-lbl"), int64_t{0}, ".Lh"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{3}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{3}, int64_t{28}, int64_t{208})
        )
      ),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ),
    al_list(
      "a64-neg-w6-rv-record-from-link",
      true,
      xav_a64_w6_framed(
        "xfn_w6f19",
        sexp(
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldr-x"), int64_t{4}, int64_t{1}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{4}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{12}, int64_t{63392}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{11}, int64_t{28}, int64_t{12}),
          sexp(al_sym("cmp-r"), int64_t{2}, int64_t{11}),
          sexp(al_sym("bcond"), "cs", ".Lo"),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{16}),
          sexp(al_sym("adr-lbl"), int64_t{0}, ".Lo"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208}),
          sexp(al_sym("lbl"), ".Lo")
        )
      ),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ),
    al_list(
      "a64-neg-w6-rv-initial-frame-after-call",
      true,
      xav_a64_w6_framed(
        "xfn_w6f20",
        sexp(
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{1}, ".Li"),
          sexp(al_sym("b"), ".Lo"),
          sexp(al_sym("lbl"), ".Li"),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("add-i12"), int64_t{2}, int64_t{28}, int64_t{2}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{512}),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{16}),
          sexp(al_sym("adr-lbl"), int64_t{0}, ".Lo"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{2}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208}),
          sexp(al_sym("lbl"), ".Lo")
        )
      ),
      "TC initial catch frame installed while the catch top may be non-null"
    ),
    al_list(
      "a64-neg-w6-rv-unwind-sa-gpr",
      true,
      xav_a64_w6_catch_fn(
        "xfn_w6f21",
        sexp(
          sexp(al_sym("adr-lbl"), int64_t{19}, "xjtbl_w6"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_error")
        ),
        sexp(sexp(al_sym("str-x"), int64_t{0}, int64_t{19}, int64_t{0}))
      ),
      "forbidden store through static code/data label address x19"
    ),
    al_list(
      "a64-neg-w6-rv-unwind-sa-fp",
      true,
      xav_a64_w6_catch_fn(
        "xfn_w6f22",
        sexp(
          sexp(al_sym("adr-lbl"), int64_t{0}, "xjtbl_w6"),
          sexp(al_sym("fmov-dx"), int64_t{8}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_error")
        ),
        sexp(
          sexp(al_sym("fmov-xd"), int64_t{1}, int64_t{8}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{1}, int64_t{0})
        )
      ),
      "forbidden store through static code/data label address x1"
    ),
  };
}

/// Positive W6 fixtures: real closure provenance shapes (spill/reload across a call, static closure, csel with nil,
/// TC extra argument, verified rt_tail_guard / rt_alloc_clo / rt_b_funcall uses), d8..d15 save/restore, and the
/// fused multi-value catch-return unwind tail (A8).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_w6_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-pos-w6-a7-spill-reload",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6p1",
        sexp(
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
        )
      )
    ),
    al_list(
      "a64-pos-w6-a7-static-clo",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6p2",
        sexp(sexp(al_sym("adr-lbl-add"), int64_t{0}, "xclo_w6p2", int64_t{4}))
      )
    ),
    al_list(
      "a64-pos-w6-a7-csel-nil",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6p3",
        sexp(
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("csel"), int64_t{0}, int64_t{0}, int64_t{16}, "gt")
        )
      )
    ),
    al_list(
      "a64-pos-w6-a7-tc-extra-arg",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6p4",
        sexp(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{28}, int64_t{512}))
      )
    ),
    al_list(
      "a64-pos-w6-a7-call-result",
      true,
      xav_a64_w6_clo_call("xfn_w6p5", sexp(sexp(al_sym("bl"), "rt_b_car")))
    ),
    al_list(
      "a64-pos-w6-a7-tail-guard-entry",
      true,
      xav_a64_w6_tail_guard(
        "xfn_w6p6",
        sexp(sexp(al_sym("adr-lbl"), int64_t{10}, "xfn_w6sib"))
      )
    ),
    al_list(
      "a64-pos-w6-a7-tail-guard-clo",
      true,
      xav_a64_w6_tail_guard(
        "xfn_w6p7",
        sexp(
          sexp(al_sym("and-bm"), int64_t{17}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{17}, int64_t{4}),
          sexp(al_sym("bcond"), "ne", "rt_err_notfn"),
          sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
          sexp(al_sym("ldur-x"), int64_t{10}, int64_t{9}, int64_t{4})
        )
      )
    ),
    al_list(
      "a64-pos-w6-a7-alloc-clo",
      true,
      xav_a64_dump2(
        "xfn_w6p8",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6p8"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("adr-lbl"), int64_t{0}, "xfn_w6sib"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_alloc_clo"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-w6-a7-funcall-argv",
      true,
      xav_a64_dump(
        "xfn_w6p9",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6p9"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("sub-i"), int64_t{1}, int64_t{29}, int64_t{16}),
          sexp(al_sym("bl"), "rt_b_funcall"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-w6-a6-pair-save-restore",
      true,
      xav_a64_dump(
        "xfn_w6p10",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6p10"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("stp-d-off"), int64_t{9}, int64_t{8}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("fmov-dx"), int64_t{8}, int64_t{0}),
          sexp(al_sym("fadd-d"), int64_t{9}, int64_t{8}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldp-d-off"), int64_t{9}, int64_t{8}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-w6-a6-q-save-restore",
      true,
      xav_a64_dump(
        "xfn_w6p11",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6p11"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("str-q"), int64_t{8}, int64_t{31}, int64_t{0}),
          sexp(al_sym("v-add"), al_sym("s4"), int64_t{8}, int64_t{0}, int64_t{1}),
          sexp(al_sym("v-dup-elt"), al_sym("s4"), int64_t{8}, int64_t{8}, int64_t{0}),
          sexp(al_sym("ldr-q"), int64_t{8}, int64_t{31}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-w6-rv-literal-spill-across-call",
      true,
      xav_a64_w6_framed(
        "xfn_w6p15",
        sexp(
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons")
        )
      )
    ),
    al_list(
      "a64-pos-w6-rv-ldr-rx-heap",
      true,
      xav_a64_w6_clo_call(
        "xfn_w6p16",
        sexp(sexp(al_sym("ldr-rx"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{1}))
      )
    ),
    al_list(
      "a64-pos-w6-rv-static-f64-scvtf",
      true,
      xav_a64_w6_framed(
        "xfn_w6p18",
        sexp(
          sexp(al_sym("adr-lbl-add"), int64_t{0}, "xba_df64_1", int64_t{5}),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Lz"),
          sexp(al_sym("sbfm"), int64_t{0}, int64_t{0}, int64_t{3}, int64_t{63}),
          sexp(al_sym("scvtf-dx"), int64_t{0}, int64_t{0}),
          sexp(al_sym("fmov-dd"), int64_t{1}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lz")
        )
      )
    ),
    al_list(
      "a64-pos-w6-rv-str-rx-heap",
      true,
      xav_a64_dump(
        "xfn_w6p17",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6p17"),
          sexp(al_sym("str-rx"), int64_t{3}, int64_t{1}, int64_t{2}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-w6-catch-fn-call",
      true,
      xav_a64_w6_catch_fn("xfn_w6p13", sexp(sexp(al_sym("bl"), "rt_b_car")), {})
    ),
    al_list(
      "a64-pos-w6-catch-fn-throw",
      true,
      xav_a64_w6_catch_fn(
        "xfn_w6p14",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_error")
        ),
        {}
      )
    ),
    al_list(
      "a64-pos-w6-a8-fused-mv-catch-ret",
      true,
      xav_a64_dump(
        "xfn_w6p12",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6p12"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{9}, "rt_unwind_return"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{8}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldp-off"), int64_t{29}, int64_t{16}, int64_t{9}, int64_t{1}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}),
          sexp(al_sym("br"), int64_t{16})
        )
      )
    ),
    al_list(
      "a64-pos-w6-catch-enter-paired-5",
      true,
      xav_a64_dump(
        "xfn_w6p19",
        sexp(
          sexp(al_sym("lbl"), "xfn_w6p19"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{144}),
          sexp(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
          sexp(al_sym("stp-off"), int64_t{22}, int64_t{21}, int64_t{29}, int64_t{-5}),
          sexp(al_sym("stp-off"), int64_t{24}, int64_t{23}, int64_t{29}, int64_t{-7}),
          sexp(al_sym("stur-x"), int64_t{25}, int64_t{29}, int64_t{-72}),
          sexp(al_sym("stp-d-off"), int64_t{9}, int64_t{8}, int64_t{29}, int64_t{-11}),
          sexp(al_sym("stp-d-off"), int64_t{11}, int64_t{10}, int64_t{29}, int64_t{-13}),
          sexp(al_sym("stp-d-off"), int64_t{13}, int64_t{12}, int64_t{29}, int64_t{-15}),
          sexp(al_sym("stp-d-off"), int64_t{15}, int64_t{14}, int64_t{29}, int64_t{-17}),
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}),
          sexp(al_sym("cbz"), int64_t{1}, ".Lz"),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{32}),
          sexp(al_sym("add-i12"), int64_t{0}, int64_t{28}, int64_t{15}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1952}),
          sexp(al_sym("cmp-r"), int64_t{2}, int64_t{0}),
          sexp(al_sym("bcond"), "cs", "rt_err_catch_depth"),
          sexp(al_sym("b"), ".Lg"),
          sexp(al_sym("lbl"), ".Lz"),
          sexp(al_sym("add-i12"), int64_t{2}, int64_t{28}, int64_t{2}),
          sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{512}),
          sexp(al_sym("lbl"), ".Lg"),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          sexp(al_sym("adr-lbl"), int64_t{16}, ".Lh"),
          sexp(al_sym("stp-off"), int64_t{0}, int64_t{16}, int64_t{2}, int64_t{2}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{208}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
          sexp(al_sym("b"), ".Ld"),
          sexp(al_sym("lbl"), ".Lh"),
          sexp(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
          sexp(al_sym("ldp-off"), int64_t{22}, int64_t{21}, int64_t{29}, int64_t{-5}),
          sexp(al_sym("ldp-off"), int64_t{24}, int64_t{23}, int64_t{29}, int64_t{-7}),
          sexp(al_sym("ldur-x"), int64_t{25}, int64_t{29}, int64_t{-72}),
          sexp(al_sym("ldp-d-off"), int64_t{9}, int64_t{8}, int64_t{29}, int64_t{-11}),
          sexp(al_sym("ldp-d-off"), int64_t{11}, int64_t{10}, int64_t{29}, int64_t{-13}),
          sexp(al_sym("ldp-d-off"), int64_t{13}, int64_t{12}, int64_t{29}, int64_t{-15}),
          sexp(al_sym("ldp-d-off"), int64_t{15}, int64_t{14}, int64_t{29}, int64_t{-17}),
          sexp(al_sym("lbl"), ".Ld"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-vec-sub-bitwise-ishld",
      true,
      xav_a64_dump(
        "xfn_w7p1",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7p1"),
          sexp(al_sym("v-sub"), al_sym("d2"), int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(al_sym("v-fsub"), al_sym("d2"), int64_t{3}, int64_t{0}, int64_t{1}),
          sexp(al_sym("v-fsub"), al_sym("s4"), int64_t{4}, int64_t{2}, int64_t{3}),
          sexp(al_sym("v-and"), al_sym("b16"), int64_t{5}, int64_t{0}, int64_t{1}),
          sexp(al_sym("v-eor"), al_sym("b16"), int64_t{6}, int64_t{5}, int64_t{2}),
          sexp(al_sym("v-eor"), int64_t{7}, int64_t{6}, int64_t{3}),
          sexp(al_sym("dmb-ishld")),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-vec-sub-d8-save-restore",
      true,
      xav_a64_dump(
        "xfn_w7p2",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7p2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("str-q"), int64_t{8}, int64_t{31}, int64_t{0}),
          sexp(al_sym("v-fsub"), al_sym("d2"), int64_t{8}, int64_t{0}, int64_t{1}),
          sexp(al_sym("v-eor"), int64_t{8}, int64_t{8}, int64_t{2}),
          sexp(al_sym("ldr-q"), int64_t{8}, int64_t{31}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-cmp-ne-fallthrough-staged-err",
      true,
      xav_a64_dump(
        "xfn_a64_ne_ub1",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64_ne_ub1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{1}),
          sexp(al_sym("bcond"), "ne", ".Lskip"),
          sexp(al_sym("sub-i"), int64_t{1}, int64_t{29}, int64_t{16}),
          sexp(al_sym("bl"), "rt_b_error"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
  };
}

/// Negative AArch64 MIR fixtures for v-sub/v-fsub/v-and/v-eor operand validation, d8..d15 saves, and fsa-m taint.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_vec_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-v-fsub-bad-arr",
      nullptr,
      xav_a64_dump(
        "xfn_w7n1",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7n1"),
          sexp(al_sym("v-fsub"), al_sym("b16"), int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "invalid NEON 3-reg"
    ),
    al_list(
      "a64-neg-v-and-bad-arr",
      nullptr,
      xav_a64_dump(
        "xfn_w7n2",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7n2"),
          sexp(al_sym("v-and"), al_sym("s4"), int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "invalid NEON 3-reg"
    ),
    al_list(
      "a64-neg-v-eor-bad-arr",
      nullptr,
      xav_a64_dump(
        "xfn_w7n3",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7n3"),
          sexp(al_sym("v-eor"), al_sym("d2"), int64_t{0}, int64_t{1}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "invalid NEON v-eor"
    ),
    al_list(
      "a64-neg-v-eor-4arg-bad-reg",
      nullptr,
      xav_a64_dump(
        "xfn_w7n4",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7n4"),
          sexp(al_sym("v-eor"), int64_t{32}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "invalid NEON v-eor"
    ),
    al_list(
      "a64-neg-v-sub-bad-reg",
      nullptr,
      xav_a64_dump(
        "xfn_w7n5",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7n5"),
          sexp(al_sym("v-sub"), al_sym("d2"), int64_t{32}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "invalid NEON 3-reg"
    ),
    al_list(
      "a64-neg-v-fsub-d8-clobber",
      nullptr,
      xav_a64_dump(
        "xfn_w7n6",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7n6"),
          sexp(al_sym("v-fsub"), al_sym("d2"), int64_t{8}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "callee-saved"
    ),
    al_list(
      "a64-neg-v-sub-d9-clobber",
      nullptr,
      xav_a64_dump(
        "xfn_w7n7",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7n7"),
          sexp(al_sym("v-sub"), al_sym("s4"), int64_t{9}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "callee-saved"
    ),
    al_list(
      "a64-neg-v-and-d10-clobber",
      nullptr,
      xav_a64_dump(
        "xfn_w7n8",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7n8"),
          sexp(al_sym("v-and"), al_sym("b16"), int64_t{10}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "callee-saved"
    ),
    al_list(
      "a64-neg-v-eor-5arg-d11-clobber",
      nullptr,
      xav_a64_dump(
        "xfn_w7n9",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7n9"),
          sexp(al_sym("v-eor"), al_sym("b16"), int64_t{11}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "callee-saved"
    ),
    al_list(
      "a64-neg-v-eor-4arg-d12-clobber",
      nullptr,
      xav_a64_dump(
        "xfn_w7n10",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7n10"),
          sexp(al_sym("v-eor"), int64_t{12}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      "callee-saved"
    ),
    al_list(
      "a64-neg-v-eor-4arg-fsa-launder",
      nullptr,
      xav_a64_dump(
        "xfn_w7n11",
        sexp(
          sexp(al_sym("lbl"), "xfn_w7n11"),
          sexp(al_sym("adr-lbl"), int64_t{0}, "xglb_secret"),
          sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{0}),
          sexp(al_sym("v-eor"), int64_t{1}, int64_t{0}, int64_t{2}),
          sexp(al_sym("fmov-xd"), int64_t{3}, int64_t{1}),
          sexp(al_sym("str-x"), int64_t{4}, int64_t{3}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "static code/data label"
    ),
  };
}

/// Positive AArch64 fixtures for R1074: jump-table `mov-rr` copy `ubnd`, GC stack-slot in-place `and-bm` tag-tests,
/// and callee-saved `x19` `k48` discriminant propagation across `bl`.
[[nodiscard]] std::vector<AlVal> xav_a64_pos_r1074_cases() {
  const auto sink = sexp(
    sexp(al_sym("lbl"), "xfn_r1074s"),
    sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
    sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
    sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
    sexp(al_sym("ret"))
  );
  const auto hlp = sexp(
    sexp(al_sym("lbl"), "xfn_r1074h"),
    sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
    sexp(al_sym("ret"))
  );
  return std::vector<AlVal>{
    al_list(
      "a64-pos-r1074-jtbl-mov-rr-copy-ubnd",
      nullptr,
      xav_a64_jtbl_dump(
        "xfn_r1074jp",
        sexp(
          sexp(al_sym("lbl"), "xfn_r1074jp"),
          sexp(al_sym("sbfm"), int64_t{16}, int64_t{0}, int64_t{3}, int64_t{63}),
          sexp(al_sym("mov-rr"), int64_t{17}, int64_t{16}),
          sexp(al_sym("cmp-i"), int64_t{16}, int64_t{2}),
          sexp(al_sym("bcond"), "cs", "xjtd_r1074"),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_r1074"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{17}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_r1074"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), "xjtd_r1074"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{15}, int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_r1074", "xjta_r1074", "xjtd_r1074"))
      )
    ),
    al_list(
      "a64-pos-r1074-gc-slot-andbm-cbnz",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r1074gp1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r1074gp1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ldur-x"), int64_t{6}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("and-bm"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cbnz"), int64_t{6}, ".Lno"),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ubfm"), int64_t{2}, int64_t{0}, int64_t{62}, int64_t{61}),
          sexp(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lno"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r1074-gc-slot-andbm-cmp-bne",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r1074gp2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r1074gp2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ldur-x"), int64_t{6}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("and-bm"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{6}, int64_t{0}),
          sexp(al_sym("bcond"), "ne", ".Lno"),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ubfm"), int64_t{2}, int64_t{0}, int64_t{62}, int64_t{61}),
          sexp(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lno"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-pos-r1074-sa-find-k48-x19-bl",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r1074kp",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r1074kp"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_r1074kg"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_r1074s"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r1074kg",
            int64_t{1},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r1074kg"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lok"),
              sexp(al_sym("movz"), int64_t{19}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{19}, int64_t{341}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_r1074h"),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{19}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_r1074h", int64_t{0}, int64_t{32}, true, hlp),
          al_list("xfn_r1074s", int64_t{0}, int64_t{32}, true, sink)
        )
      )
    ),
  };
}

/// Negative AArch64 fixtures for R1074: clobbered/OOB `mov-rr` jump-table copies, clobbered stack-slot/NZCV tag-tests,
/// and caller-saved `x9` or non-GC-safe `x19` `k48` across `bl`.
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r1074_cases() {
  const auto sink = sexp(
    sexp(al_sym("lbl"), "xfn_r1074sn"),
    sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
    sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{-2}),
    sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
    sexp(al_sym("ret"))
  );
  const auto hlp = sexp(
    sexp(al_sym("lbl"), "xfn_r1074hn"),
    sexp(al_sym("adr-lbl-add"), int64_t{0}, "xstr_7", int64_t{2}),
    sexp(al_sym("ret"))
  );
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r1074-jtbl-mov-rr-clob",
      nullptr,
      xav_a64_jtbl_dump(
        "xfn_r1074jn1",
        sexp(
          sexp(al_sym("lbl"), "xfn_r1074jn1"),
          sexp(al_sym("sbfm"), int64_t{16}, int64_t{0}, int64_t{3}, int64_t{63}),
          sexp(al_sym("mov-rr"), int64_t{17}, int64_t{16}),
          sexp(al_sym("add-i"), int64_t{17}, int64_t{17}, int64_t{1}),
          sexp(al_sym("cmp-i"), int64_t{16}, int64_t{2}),
          sexp(al_sym("bcond"), "cs", "xjtd_r1074n1"),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_r1074n1"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{17}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_r1074n1"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), "xjtd_r1074n1"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{15}, int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_r1074n1", "xjta_r1074n1", "xjtd_r1074n1"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "a64-neg-r1074-jtbl-mov-rr-oob",
      nullptr,
      xav_a64_jtbl_dump(
        "xfn_r1074jn2",
        sexp(
          sexp(al_sym("lbl"), "xfn_r1074jn2"),
          sexp(al_sym("sbfm"), int64_t{16}, int64_t{0}, int64_t{3}, int64_t{63}),
          sexp(al_sym("mov-rr"), int64_t{17}, int64_t{16}),
          sexp(al_sym("cmp-i"), int64_t{16}, int64_t{3}),
          sexp(al_sym("bcond"), "cs", "xjtd_r1074n2"),
          sexp(al_sym("adr-lbl"), int64_t{16}, "xjtbl_r1074n2"),
          sexp(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{17}, int64_t{1}),
          sexp(al_sym("br"), int64_t{16}),
          sexp(al_sym("lbl"), "xjta_r1074n2"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), "xjtd_r1074n2"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{15}, int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("xjtbl_r1074n2", "xjta_r1074n2", "xjtd_r1074n2"))
      ),
      "exceeds table span 2"
    ),
    al_list(
      "a64-neg-r1074-gc-slot-andbm-clob-slot",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r1074gn1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r1074gn1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ldur-x"), int64_t{6}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("and-bm"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{2}),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("cbnz"), int64_t{6}, ".Lno"),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ubfm"), int64_t{2}, int64_t{0}, int64_t{62}, int64_t{61}),
          sexp(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lno"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation"
    ),
    al_list(
      "a64-neg-r1074-gc-slot-andbm-clob-flags",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r1074gn2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r1074gn2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ldur-x"), int64_t{6}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("and-bm"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{6}, int64_t{0}),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
          sexp(al_sym("bcond"), "ne", ".Lno"),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ubfm"), int64_t{2}, int64_t{0}, int64_t{62}, int64_t{61}),
          sexp(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lno"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation"
    ),
    al_list(
      "a64-neg-r1074-sa-find-k48-x9-bl",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r1074kn1",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r1074kn1"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_r1074kg1"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_r1074sn"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r1074kg1",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r1074kg1"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lok"),
              sexp(al_sym("movz"), int64_t{9}, int64_t{12104}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{9}, int64_t{341}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_r1074hn"),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_r1074hn", int64_t{0}, int64_t{32}, true, hlp),
          al_list("xfn_r1074sn", int64_t{0}, int64_t{32}, true, sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)"
    ),
    al_list(
      "a64-neg-r1074-sa-find-k48-x19-tag1-bl",
      true,
      al_list(
        al_sym("xa-air-a64-mir-dump"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(
          al_list(
            "xfn_r1074kn2",
            int64_t{0},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r1074kn2"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("bl"), "xfn_r1074kg2"),
              sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
              sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
              sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
              sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{16}, int64_t{341}, int64_t{1}),
              sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
              sexp(al_sym("bcond"), "ne", ".Lskip"),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_r1074sn"),
              sexp(al_sym("lbl"), ".Lskip"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list(
            "xfn_r1074kg2",
            int64_t{1},
            int64_t{32},
            true,
            sexp(
              sexp(al_sym("lbl"), "xfn_r1074kg2"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
              sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
              sexp(al_sym("cbz"), int64_t{0}, ".Lok"),
              sexp(al_sym("movz"), int64_t{19}, int64_t{12105}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{19}, int64_t{341}, int64_t{1}),
              sexp(al_sym("bl"), "xfn_r1074hn"),
              sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
              sexp(al_sym("mov-rr"), int64_t{0}, int64_t{19}),
              sexp(al_sym("b"), ".Ltm"),
              sexp(al_sym("lbl"), ".Lok"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{12096}, int64_t{0}),
              sexp(al_sym("movk"), int64_t{0}, int64_t{341}, int64_t{1}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("lbl"), ".Ltm"),
              sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
              sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
              sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            )
          ),
          al_list("xfn_r1074hn", int64_t{0}, int64_t{32}, true, hlp),
          al_list("xfn_r1074sn", int64_t{0}, int64_t{32}, true, sink)
        )
      ),
      "forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)"
    ),
  };
}

