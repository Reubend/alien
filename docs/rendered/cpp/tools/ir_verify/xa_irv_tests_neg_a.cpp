// [Alien pure view (cpp) | 43 fns, 0 structs | 0 effectful]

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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

/// Helper for AIR negative MIR cases carrying explicit 6th-element jump-table target metadata.
// macro
[[nodiscard]] AlVal xav_amir_neg_jtbl(auto name, auto fn_lbl, auto meta_ngc, auto noguard, auto jtbls, const std::vector<AlVal>& insts) {
  return al_quasiquote(sexp(
    al_sym("cons"),
    al_unquote(name),
    sexp(
      al_sym("list"),
      sexp(al_sym("quote"), al_sym("xa-air-mir-dump")),
      "neg",
      nullptr,
      nullptr,
      sexp(
        al_sym("list"),
        sexp(
          al_sym("list"),
          al_unquote(fn_lbl),
          al_unquote(meta_ngc),
          int64_t{80},
          al_unquote(noguard),
          sexp(al_sym("list"), al_unquote_splice(insts)),
          al_unquote(jtbls)
        )
      )
    )
  ));
}

/// Helper for AIR negative MIR cases assembled from instruction segments (lists of instructions, such as
/// xav-amir-catch-enter-seq), concatenated in order into one function like xav-amir-neg.
// macro
[[nodiscard]] AlVal xav_amir_neg_segs(auto name, auto fn_lbl, auto meta_ngc, auto noguard, const std::vector<AlVal>& segs) {
  return al_quasiquote(sexp(
    al_sym("cons"),
    al_unquote(name),
    sexp(
      al_sym("list"),
      sexp(al_sym("quote"), al_sym("xa-air-mir-dump")),
      "neg",
      nullptr,
      nullptr,
      sexp(
        al_sym("list"),
        sexp(
          al_sym("list"),
          al_unquote(fn_lbl),
          al_unquote(meta_ngc),
          int64_t{80},
          al_unquote(noguard),
          sexp(
            al_sym("xav-amir-cat-segs"),
            sexp(al_sym("list"), al_unquote_splice(segs)),
            nullptr
          )
        )
      )
    )
  ));
}

/// Concatenate the instruction lists `segs` in order (onto the reversed prefix `acc`).
[[nodiscard]] std::vector<AlVal> xav_amir_cat_segs(std::vector<AlVal> segs, std::vector<AlVal> acc) {
  if (al_list_empty(segs)) {
    return al_reverse(acc);
  } else {
    return xav_amir_cat_segs(al_tail(segs), xav_rev_append(al_head(segs), acc));
  }
}

/// The compiled h.catch.enter sequence through rax/rcx/rdx: test gs:[208], take `ctop + 32` on a non-empty chain
/// (depth-checked against gs:[0] + 63392) or gs:[0] + 8704 on an empty one, fill the record with the handler local
/// label `h` and install it; `l1` and `l2` name its two internal local labels.
[[nodiscard]] std::vector<AlVal> xav_amir_catch_enter_seq(auto h, auto l1, auto l2) {
  return std::vector<AlVal>{
    al_list(int64_t{70}, int64_t{1}, int64_t{208}),
    al_list(int64_t{10}, int64_t{1}, int64_t{0}),
    al_list(int64_t{5}, "e", l1),
    al_list(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{32}),
    al_list(int64_t{70}, int64_t{0}, int64_t{0}),
    al_list(int64_t{11}, int64_t{0}, int64_t{63392}),
    al_list(int64_t{22}, int64_t{2}, int64_t{0}),
    al_list(int64_t{5}, "ae", "rt_err_catch_depth"),
    al_list(int64_t{7}, l2),
    al_list(int64_t{0}, l1),
    al_list(int64_t{70}, int64_t{2}, int64_t{0}),
    al_list(int64_t{11}, int64_t{2}, int64_t{8704}),
    al_list(int64_t{0}, l2),
    al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{1}),
    al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}),
    al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}),
    al_list(int64_t{15}, int64_t{0}, h),
    al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}),
    al_list(int64_t{71}, int64_t{208}, int64_t{2}),
  };
}

/// The compiled h.catch.exit sequence: gs:[208] := the innermost record's prev link.
[[nodiscard]] std::vector<AlVal> xav_amir_catch_exit_seq() {
  return std::vector<AlVal>{
    al_list(int64_t{70}, int64_t{11}, int64_t{208}),
    al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{0}),
    al_list(int64_t{71}, int64_t{208}, int64_t{11}),
  };
}

/// The compiled multi-value h.catch-ret unwind tail delivering `k` values (xav-amir-catch-ret-tail-p).
[[nodiscard]] std::vector<AlVal> xav_amir_catch_ret_tail_seq(auto k) {
  return std::vector<AlVal>{
    al_list(int64_t{4}, int64_t{11}, k),
    al_list(int64_t{71}, int64_t{216}, int64_t{11}),
    al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{16}),
    al_list(int64_t{71}, int64_t{224}, int64_t{10}),
    al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{0}),
    al_list(int64_t{71}, int64_t{208}, int64_t{10}),
    al_list(int64_t{2}, int64_t{5}, int64_t{9}, int64_t{8}),
    al_list(int64_t{2}, int64_t{4}, int64_t{9}, int64_t{16}),
    al_list(int64_t{2}, int64_t{11}, int64_t{9}, int64_t{24}),
    al_list(int64_t{1}, int64_t{0}, int64_t{7}),
    al_list(int64_t{60}, int64_t{11}),
  };
}

/// The compiled multi-value h.catch-ret arena-unwind block (xav-amir-catch-arena-unwind-p).
[[nodiscard]] std::vector<AlVal> xav_amir_catch_arena_seq() {
  return std::vector<AlVal>{
    al_list(int64_t{18}, int64_t{7}),
    al_list(int64_t{18}, int64_t{2}),
    al_list(int64_t{18}, int64_t{1}),
    al_list(int64_t{18}, int64_t{8}),
    al_list(int64_t{18}, int64_t{9}),
    al_list(int64_t{1}, int64_t{10}, int64_t{4}),
    al_list(int64_t{31}, int64_t{4}, int64_t{-16}),
    al_list(int64_t{18}, int64_t{10}),
    al_list(int64_t{12}, int64_t{4}, int64_t{8}),
    al_list(int64_t{2}, int64_t{7}, int64_t{9}, int64_t{8}),
    al_list(int64_t{1}, int64_t{6}, int64_t{9}),
    al_list(int64_t{9}, "rt_arena_unwind_to"),
    al_list(int64_t{11}, int64_t{4}, int64_t{8}),
    al_list(int64_t{19}, int64_t{10}),
    al_list(int64_t{1}, int64_t{4}, int64_t{10}),
    al_list(int64_t{19}, int64_t{9}),
    al_list(int64_t{19}, int64_t{8}),
    al_list(int64_t{19}, int64_t{1}),
    al_list(int64_t{19}, int64_t{2}),
    al_list(int64_t{19}, int64_t{7}),
  };
}

/// Negative suite group 01, suite entries 1-13 (section A: AIR-H/AIR-L CFG, SSA dominance and Rule P1 fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_01() {
  return std::vector<AlVal>{
    al_cons("air-neg-missing-term", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("v0"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          )
        )
      )
    )),
    al_cons("air-neg-mid-block-term", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("ret"), al_sym("x")),
          sexp(
            al_sym("="),
            sexp(al_sym("v0"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-bad-jump-target", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("jump"), al_sym("nonexistent_blk"))
        )
      )
    )),
    al_cons("air-neg-bad-br-target", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("b1")),
            sexp(al_sym("l.eq"), sexp(al_sym("i"), int64_t{1}), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("br"), al_sym("c"), al_sym("ok_blk"), al_sym("missing_else"))
        ),
        sexp(al_sym("block"), al_sym("ok_blk"), nullptr, sexp(al_sym("ret"), al_sym("x")))
      )
    )),
    al_cons("air-neg-bad-block-arity", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("jump"), al_sym("join"), al_sym("x"), al_sym("x"))
        ),
        sexp(
          al_sym("block"),
          al_sym("join"),
          sexp(sexp(al_sym("y"), al_sym("val"))),
          sexp(al_sym("ret"), al_sym("y"))
        )
      )
    )),
    al_cons("air-neg-dup-ssa-def", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("v0"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("v0"), al_sym("i64")),
            sexp(al_sym("l.add"), al_sym("v0"), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-undef-ssa-use", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("v0"), al_sym("i64")),
            sexp(al_sym("l.add"), al_sym("ghost_var"), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-non-dom-use", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("b1")),
            sexp(al_sym("l.eq"), sexp(al_sym("i"), int64_t{1}), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("br"), al_sym("c"), al_sym("left"), al_sym("right"))
        ),
        sexp(
          al_sym("block"),
          al_sym("left"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("lv"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(al_sym("jump"), al_sym("merge"))
        ),
        sexp(al_sym("block"), al_sym("right"), nullptr, sexp(al_sym("jump"), al_sym("merge"))),
        sexp(
          al_sym("block"),
          al_sym("merge"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("bad"), al_sym("i64")),
            sexp(al_sym("l.add"), al_sym("lv"), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-p1-ptr-across-safepoint", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-p1-untagged-alloc", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("p"), al_sym("ptr")),
            sexp(al_sym("l.alloc"), sexp(al_sym("i"), int64_t{24}), sexp(al_sym("i"), int64_t{0}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-p1-ptr-passed-to-call", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(al_sym("call.rt"), sexp(al_sym("sym"), al_sym("rt_b_print")), al_sym("p"))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-p1-ptr-tailcall", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(al_sym("tailcall.rt"), sexp(al_sym("sym"), al_sym("rt_b_print")), al_sym("p"))
        )
      )
    )),
    al_cons("air-neg-p1-lying-callee-attrs", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("g"),
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("val")),
            sexp(al_sym("h.cons"), al_sym("x"), al_sym("x"))
          ),
          sexp(al_sym("ret"), al_sym("c"))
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(al_sym("call"), sexp(al_sym("sym"), al_sym("g")), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
  };
}

/// Negative suite group 02, suite entries 14-34 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_02() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-fallthrough-eof",
      "xfn_aneg12",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_aneg12"),
      al_list(int64_t{4}, int64_t{0}, int64_t{8})
    ),
    xav_amir_neg(
      "air-mir-neg-bad-jmp-target",
      "xfn_aneg13",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_aneg13"),
      al_list(int64_t{7}, int64_t{9999}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-missing-guard",
      "xfn_aneg14",
      int64_t{0},
      nullptr,
      al_list(int64_t{0}, "xfn_aneg14"),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-stack-merge",
      "xfn_aneg15",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_aneg15"),
      al_list(int64_t{10}, int64_t{7}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{1}),
      al_list(int64_t{18}, int64_t{0}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r1-raw-gc-slot",
      "xfn_aneg16",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg16"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{92}, int64_t{0}, int64_t{7}),
      al_list(int64_t{93}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r1-raw-root-reg",
      "xfn_aneg17",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_aneg17"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{140}, "e", int64_t{3}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r2-float-in-gc",
      "xfn_aneg18",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg18"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{92}, int64_t{0}, int64_t{7}),
      al_list(int64_t{96}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r3-dirty-rbx",
      "xfn_aneg19",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_aneg19"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{3}, int64_t{16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r3-write-retaddr",
      "xfn_aneg20",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_aneg20"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{8}, int64_t{0}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r4-unframed-gc",
      "xfn_aneg21",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_aneg21"),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r4-nslots-oob",
      "xfn_aneg22",
      int64_t{40},
      true,
      al_list(int64_t{0}, "xfn_aneg22"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{40}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-launder-shr8-sub8",
      "xfn_aneg23",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg23"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-launder-nil-imul",
      "xfn_aneg24",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg24"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{4}, int64_t{11}, int64_t{2}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-launder-or-fx-nil",
      "xfn_aneg24b",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg24b"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{25}, int64_t{0}, int64_t{1}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-launder-lea-fx-disp",
      "xfn_aneg24c",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg24c"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{14}, int64_t{0}, int64_t{0}, int64_t{3}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-jtbl-clobber-spoof",
      "xfn_aneg25",
      int64_t{1},
      true,
      sexp(sexp("xjtbl_0", "xjta_0")),
      al_list(int64_t{0}, "xfn_aneg25"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xjtbl_0"),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{4}, int64_t{11}, int64_t{12345}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_0"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-guard-self-fallthrough",
      "xfn_aneg26",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg26"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(int64_t{31}, int64_t{11}, int64_t{7}),
      al_list(int64_t{28}, int64_t{11}, int64_t{11}),
      al_list(int64_t{5}, "ne", int64_t{1}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{4}, int64_t{11}, int64_t{2}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r1-atomic-gc-slot",
      "xfn_aneg27",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg27"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{72}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-hdr-mask-rbp-launder",
      "xfn_aneg28",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg28"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-1}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-nongc-call-clobbers-r12b",
      "xfn_aneg29",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg29"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{14}, int64_t{10}, int64_t{12}, int64_t{16}),
      al_list(int64_t{9}, "rt_b_equal"),
      al_list(int64_t{1}, int64_t{12}, int64_t{10}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-nongc-call-clobbers-amask",
      "xfn_aneg30",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg30"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{10}, int64_t{12}),
      al_list(int64_t{9}, "rt_b_equal"),
      al_list(int64_t{11}, int64_t{10}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{10}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 03, suite entries 35-53 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_03() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-call-clobbered-rcx-gc-slot",
      "xfn_aneg31",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg31"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-lea-neg-r12-rewind",
      "xfn_aneg32",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg32"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{14}, int64_t{10}, int64_t{12}, int64_t{-4096}),
      al_list(int64_t{14}, int64_t{12}, int64_t{10}, int64_t{8}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r5-8-add-rsp-smash",
      "xfn_aneg33",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg33"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{11}, int64_t{4}, int64_t{88}),
      al_list(int64_t{20}, int64_t{999999}),
      al_list(int64_t{12}, int64_t{4}, int64_t{80}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r5-9-corrupt-gc-ptr",
      "xfn_aneg34",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg34"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{11}, int64_t{0}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r5-9-codeptr-gc",
      "xfn_aneg35",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg35"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{15}, int64_t{0}, "xfn_aneg35"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-rev-h1-epilogue-add-rsp-rbp",
      "xfn_aneg36",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_aneg36"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{18}, int64_t{0}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-rev-h1-preframe-pop-rbp",
      "xfn_aneg37",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_aneg37"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{19}, int64_t{0}),
      al_list(int64_t{18}, int64_t{0}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-rev-h3-and-ri-tag-forge",
      "xfn_aneg38",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg38"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{31}, int64_t{0}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-rev-h3-not-r-tag-forge",
      "xfn_aneg39",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg39"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{62}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-rev-h3-neg-nil-tag-forge",
      "xfn_aneg40",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg40"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{61}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-rev-h3-lea-sib-nil-forge",
      "xfn_aneg41",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg41"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{148}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-rev-m2-xstr-code-lbl",
      "xfn_aneg42",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg42"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{0}, "xstr_mir_code"),
      al_list(int64_t{15}, int64_t{0}, "xstr_mir_code"),
      al_list(int64_t{11}, int64_t{0}, int64_t{2}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-count-covers-uninit",
      "xfn_aneg43",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg43"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-8}, int64_t{4}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-count-covers-stale",
      "xfn_aneg44",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg44"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{142}, int64_t{5}, int64_t{-8}, int64_t{4}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-count-below-roots",
      "xfn_aneg45",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg45"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-8}, int64_t{2}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-live-slot-uncounted",
      "xfn_aneg46",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg46"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-read-never-written",
      "xfn_aneg47",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg47"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-merge-raw-in-scanned-slot",
      "xfn_aneg48",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg48"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-40}, int64_t{7}),
      al_list(int64_t{10}, int64_t{7}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{1}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-8}, int64_t{4}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-staged-outside-window",
      "xfn_aneg49",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg49"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-40}, int64_t{7}),
      al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{4}, int64_t{7}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_list"),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 04, suite entries 54-68 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_04() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-gcd-count-above-limit",
      "xfn_aneg50",
      int64_t{60},
      true,
      al_list(int64_t{0}, "xfn_aneg50"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{512}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-8}, int64_t{55}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-stale-movss-launder",
      "xfn_aneg51",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg51"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{92}, int64_t{0}, int64_t{0}),
      al_list(int64_t{115}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-unaligned-movsd-stale",
      "xfn_aneg52",
      int64_t{5},
      true,
      al_list(int64_t{0}, "xfn_aneg52"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{0}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{92}, int64_t{0}, int64_t{0}),
      al_list(int64_t{96}, int64_t{5}, int64_t{-44}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-48}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-partial-gpr-below-window",
      "xfn_aneg53",
      int64_t{5},
      true,
      al_list(int64_t{0}, "xfn_aneg53"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{0}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-8}, int64_t{4}),
      al_list(int64_t{4}, int64_t{1}, int64_t{12345}),
      al_list(int64_t{136}, int64_t{5}, int64_t{-48}, int64_t{1}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-8}, int64_t{5}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    al_cons("air-neg-catch-nonhandler", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("h.catch.enter"), sexp(al_sym("blk"), al_sym("hnd"))),
          sexp(al_sym("h.catch.exit")),
          sexp(al_sym("ret"), al_sym("x"))
        ),
        sexp(
          al_sym("block"),
          al_sym("hnd"),
          sexp(sexp(al_sym("y"), al_sym("val"))),
          sexp(al_sym("ret"), al_sym("y"))
        )
      )
    )),
    al_cons("air-neg-catch-ptr-param", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("h.catch.enter"), sexp(al_sym("blk"), al_sym("hnd"))),
          sexp(al_sym("h.catch.exit")),
          sexp(al_sym("ret"), al_sym("x"))
        ),
        sexp(
          al_sym("block"),
          al_sym("hnd"),
          sexp(sexp(al_sym("p"), al_sym("ptr"))),
          sexp(al_sym("attrs"), al_sym("handler")),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-untag-rbp-launder",
      "xfn_aneg55",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg55"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{-1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-untag-raw-launder",
      "xfn_aneg56",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg56"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{11}, int64_t{12345}),
      al_list(int64_t{11}, int64_t{11}, int64_t{-5}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-untag-fx-launder",
      "xfn_aneg57",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg57"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{11}, int64_t{16}),
      al_list(int64_t{11}, int64_t{11}, int64_t{-5}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-untag-rbp-copy",
      "xfn_aneg58",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg58"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{11}, int64_t{5}),
      al_list(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{-1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-untag-r13-copy",
      "xfn_aneg59",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg59"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{11}, int64_t{13}),
      al_list(int64_t{11}, int64_t{11}, int64_t{-5}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-n22-rbp-write-fallthrough",
      "xfn_aneg60",
      int64_t{3},
      true,
      al_list(int64_t{0}, "xfn_aneg60"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{70}, int64_t{9}, int64_t{208}),
      al_list(int64_t{10}, int64_t{9}, int64_t{0}),
      al_list(int64_t{5}, "e", "rt_unwind_return"),
      al_list(int64_t{2}, int64_t{5}, int64_t{9}, int64_t{8}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-n22-rbp-write-no-catch-prov",
      "xfn_aneg61",
      int64_t{3},
      true,
      al_list(int64_t{0}, "xfn_aneg61"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{4}, int64_t{9}, int64_t{0}),
      al_list(int64_t{4}, int64_t{11}, int64_t{2}),
      al_list(int64_t{71}, int64_t{216}, int64_t{11}),
      al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{16}),
      al_list(int64_t{71}, int64_t{224}, int64_t{10}),
      al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{10}),
      al_list(int64_t{2}, int64_t{5}, int64_t{9}, int64_t{8}),
      al_list(int64_t{2}, int64_t{4}, int64_t{9}, int64_t{16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{9}, int64_t{24}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{60}, int64_t{11})
    ),
    xav_amir_neg(
      "air-mir-neg-n22-rbp-write-r9-clobbered",
      "xfn_aneg62",
      int64_t{3},
      true,
      al_list(int64_t{0}, "xfn_aneg62"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{70}, int64_t{9}, int64_t{208}),
      al_list(int64_t{10}, int64_t{9}, int64_t{0}),
      al_list(int64_t{5}, "e", "rt_unwind_return"),
      al_list(int64_t{4}, int64_t{9}, int64_t{123}),
      al_list(int64_t{4}, int64_t{11}, int64_t{2}),
      al_list(int64_t{71}, int64_t{216}, int64_t{11}),
      al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{16}),
      al_list(int64_t{71}, int64_t{224}, int64_t{10}),
      al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{10}),
      al_list(int64_t{2}, int64_t{5}, int64_t{9}, int64_t{8}),
      al_list(int64_t{2}, int64_t{4}, int64_t{9}, int64_t{16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{9}, int64_t{24}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{60}, int64_t{11})
    ),
    xav_amir_neg(
      "air-mir-neg-n22-rbp-write-bad-merge",
      "xfn_aneg63",
      int64_t{3},
      true,
      al_list(int64_t{0}, "xfn_aneg63"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{10}, int64_t{7}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Ln22_bad"),
      al_list(int64_t{70}, int64_t{9}, int64_t{208}),
      al_list(int64_t{10}, int64_t{9}, int64_t{0}),
      al_list(int64_t{5}, "e", "rt_unwind_return"),
      al_list(int64_t{7}, ".Ln22_join"),
      al_list(int64_t{0}, ".Ln22_bad"),
      al_list(int64_t{4}, int64_t{9}, int64_t{0}),
      al_list(int64_t{0}, ".Ln22_join"),
      al_list(int64_t{4}, int64_t{11}, int64_t{2}),
      al_list(int64_t{71}, int64_t{216}, int64_t{11}),
      al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{16}),
      al_list(int64_t{71}, int64_t{224}, int64_t{10}),
      al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{10}),
      al_list(int64_t{2}, int64_t{5}, int64_t{9}, int64_t{8}),
      al_list(int64_t{2}, int64_t{4}, int64_t{9}, int64_t{16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{9}, int64_t{24}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{60}, int64_t{11})
    ),
  };
}

/// Negative suite group 05, suite entries 69-80 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_05() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-n22-tail-missing-jmp",
      "xfn_aneg64",
      int64_t{3},
      true,
      al_list(int64_t{0}, "xfn_aneg64"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{70}, int64_t{9}, int64_t{208}),
      al_list(int64_t{10}, int64_t{9}, int64_t{0}),
      al_list(int64_t{5}, "e", "rt_unwind_return"),
      al_list(int64_t{4}, int64_t{11}, int64_t{2}),
      al_list(int64_t{71}, int64_t{216}, int64_t{11}),
      al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{16}),
      al_list(int64_t{71}, int64_t{224}, int64_t{10}),
      al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{10}),
      al_list(int64_t{2}, int64_t{5}, int64_t{9}, int64_t{8}),
      al_list(int64_t{2}, int64_t{4}, int64_t{9}, int64_t{16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{9}, int64_t{24}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-n22-arena-and-rsp-no-prov",
      "xfn_aneg65",
      int64_t{3},
      true,
      al_list(int64_t{0}, "xfn_aneg65"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{4}, int64_t{9}, int64_t{0}),
      al_list(int64_t{18}, int64_t{7}),
      al_list(int64_t{18}, int64_t{2}),
      al_list(int64_t{18}, int64_t{1}),
      al_list(int64_t{18}, int64_t{8}),
      al_list(int64_t{18}, int64_t{9}),
      al_list(int64_t{1}, int64_t{10}, int64_t{4}),
      al_list(int64_t{31}, int64_t{4}, int64_t{-16}),
      al_list(int64_t{18}, int64_t{10}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{2}, int64_t{7}, int64_t{9}, int64_t{8}),
      al_list(int64_t{1}, int64_t{6}, int64_t{9}),
      al_list(int64_t{9}, "rt_arena_unwind_to"),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{19}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{10}),
      al_list(int64_t{19}, int64_t{9}),
      al_list(int64_t{19}, int64_t{8}),
      al_list(int64_t{19}, int64_t{1}),
      al_list(int64_t{19}, int64_t{2}),
      al_list(int64_t{19}, int64_t{7}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-n22-arena-wrong-callee",
      "xfn_aneg66",
      int64_t{3},
      true,
      al_list(int64_t{0}, "xfn_aneg66"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{70}, int64_t{9}, int64_t{208}),
      al_list(int64_t{10}, int64_t{9}, int64_t{0}),
      al_list(int64_t{5}, "e", "rt_unwind_return"),
      al_list(int64_t{18}, int64_t{7}),
      al_list(int64_t{18}, int64_t{2}),
      al_list(int64_t{18}, int64_t{1}),
      al_list(int64_t{18}, int64_t{8}),
      al_list(int64_t{18}, int64_t{9}),
      al_list(int64_t{1}, int64_t{10}, int64_t{4}),
      al_list(int64_t{31}, int64_t{4}, int64_t{-16}),
      al_list(int64_t{18}, int64_t{10}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{2}, int64_t{7}, int64_t{9}, int64_t{8}),
      al_list(int64_t{1}, int64_t{6}, int64_t{9}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{19}, int64_t{10}),
      al_list(int64_t{1}, int64_t{4}, int64_t{10}),
      al_list(int64_t{19}, int64_t{9}),
      al_list(int64_t{19}, int64_t{8}),
      al_list(int64_t{19}, int64_t{1}),
      al_list(int64_t{19}, int64_t{2}),
      al_list(int64_t{19}, int64_t{7}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-n22-mv-recv-unguarded-rdx",
      "xfn_aneg67",
      int64_t{3},
      true,
      al_list(int64_t{0}, "xfn_aneg67"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{70}, int64_t{1}, int64_t{208}),
      al_list(int64_t{10}, int64_t{1}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lc58"),
      al_list(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{32}),
      al_list(int64_t{70}, int64_t{0}, int64_t{0}),
      al_list(int64_t{11}, int64_t{0}, int64_t{63392}),
      al_list(int64_t{22}, int64_t{2}, int64_t{0}),
      al_list(int64_t{5}, "ae", "rt_err_catch_depth"),
      al_list(int64_t{7}, ".Ld58"),
      al_list(int64_t{0}, ".Lc58"),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{11}, int64_t{2}, int64_t{8704}),
      al_list(int64_t{0}, ".Ld58"),
      al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{1}),
      al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}),
      al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}),
      al_list(int64_t{15}, int64_t{0}, ".Lh58"),
      al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{70}, int64_t{11}, int64_t{208}),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{11}),
      al_list(int64_t{7}, ".Lend58"),
      al_list(int64_t{0}, ".Lh58"),
      al_list(int64_t{1}, int64_t{3}, int64_t{2}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, ".Lend58"),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-n22-mv-cmov-raw-launder",
      "xfn_aneg68",
      int64_t{3},
      true,
      al_list(int64_t{0}, "xfn_aneg68"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{70}, int64_t{1}, int64_t{208}),
      al_list(int64_t{10}, int64_t{1}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lc59"),
      al_list(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{32}),
      al_list(int64_t{70}, int64_t{0}, int64_t{0}),
      al_list(int64_t{11}, int64_t{0}, int64_t{63392}),
      al_list(int64_t{22}, int64_t{2}, int64_t{0}),
      al_list(int64_t{5}, "ae", "rt_err_catch_depth"),
      al_list(int64_t{7}, ".Ld59"),
      al_list(int64_t{0}, ".Lc59"),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{11}, int64_t{2}, int64_t{8704}),
      al_list(int64_t{0}, ".Ld59"),
      al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{1}),
      al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}),
      al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}),
      al_list(int64_t{15}, int64_t{0}, ".Lh59"),
      al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{70}, int64_t{11}, int64_t{208}),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{11}),
      al_list(int64_t{7}, ".Lend59"),
      al_list(int64_t{0}, ".Lh59"),
      al_list(int64_t{70}, int64_t{11}, int64_t{224}),
      al_list(int64_t{22}, int64_t{11}, int64_t{4}),
      al_list(int64_t{5}, "ne", ".Lend59"),
      al_list(int64_t{70}, int64_t{11}, int64_t{216}),
      al_list(int64_t{4}, int64_t{2}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{10}, int64_t{11}, int64_t{1}),
      al_list(int64_t{76}, "le", int64_t{2}, int64_t{0}),
      al_list(int64_t{1}, int64_t{3}, int64_t{2}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, ".Lend59"),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-jtbl-own-arm-raw",
      "xfn_aneg69",
      int64_t{2},
      true,
      sexp(sexp("xjtbl_3", "xjtd_1", "xjta_2"), sexp("xjtbl_6", "xjtd_4", "xjta_5")),
      al_list(int64_t{0}, "xfn_aneg69"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xjtbl_3"),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjtd_1"),
      al_list(int64_t{7}, ".Lj69"),
      al_list(int64_t{0}, "xjta_2"),
      al_list(int64_t{7}, ".Lj69"),
      al_list(int64_t{0}, ".Lj69"),
      al_list(int64_t{4}, int64_t{0}, int64_t{13}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xjtbl_6"),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{1}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjtd_4"),
      al_list(int64_t{7}, ".Le69"),
      al_list(int64_t{0}, "xjta_5"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{7}, ".Le69"),
      al_list(int64_t{0}, ".Le69"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-jtbl-alias-raw",
      "xfn_aneg70",
      int64_t{2},
      true,
      sexp(sexp("xjtbl_4", "xjtd_2", "xjta_3", "xjta_b_1")),
      al_list(int64_t{0}, "xfn_aneg70"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{15}, int64_t{11}, "xjtbl_4"),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{13}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjtd_2"),
      al_list(int64_t{7}, ".Le70"),
      al_list(int64_t{0}, "xjta_3"),
      al_list(int64_t{7}, ".Le70"),
      al_list(int64_t{0}, "xjta_b_1"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{7}, ".Le70"),
      al_list(int64_t{0}, ".Le70"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-cond-tail-framed", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_actgt71",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_actgt71"),
            al_list(int64_t{4}, int64_t{0}, int64_t{8}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_aneg71",
          int64_t{3},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_aneg71"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{3}),
            al_list(int64_t{18}, int64_t{3}),
            al_list(int64_t{18}, int64_t{14}),
            al_list(int64_t{18}, int64_t{15}),
            al_list(int64_t{13}, int64_t{7}, int64_t{7}),
            al_list(int64_t{5}, "e", "xfn_actgt71"),
            al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
            al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
            al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-cond-tail-rbp-saved", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_actgt72",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_actgt72"),
            al_list(int64_t{4}, int64_t{0}, int64_t{8}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_aneg72",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_aneg72"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{13}, int64_t{7}, int64_t{7}),
            al_list(int64_t{5}, "e", "xfn_actgt72"),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{4}, int64_t{0}, int64_t{8}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-cond-tail-dirty-rbx", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_actgt73",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_actgt73"),
            al_list(int64_t{4}, int64_t{0}, int64_t{8}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_aneg73",
          int64_t{1},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_aneg73"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{1}),
            al_list(int64_t{18}, int64_t{3}),
            al_list(int64_t{12}, int64_t{4}, int64_t{64}),
            al_list(int64_t{4}, int64_t{3}, int64_t{16}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{13}, int64_t{7}, int64_t{7}),
            al_list(int64_t{5}, "e", "xfn_actgt73"),
            al_list(int64_t{4}, int64_t{0}, int64_t{8}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-cond-tail-not-entry",
      "xfn_aneg74",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_aneg74"),
      al_list(int64_t{13}, int64_t{7}, int64_t{7}),
      al_list(int64_t{5}, "e", "xfn_nowhere74"),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-funcall-mv-unclamped-rdx",
      "xfn_aneg75",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg75"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{4}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{4}, int64_t{7}, int64_t{1}),
      al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{9}, "rt_b_funcall"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{2}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 06, suite entries 81-97 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_06() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-r203-rbp0-launder",
      "xfn_aneg76",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg76"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{0}),
      al_list(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{-1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-tls16-launder",
      "xfn_aneg77",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg77"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{11}, int64_t{16}),
      al_list(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{-1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-uninit-launder",
      "xfn_aneg78",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg78"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{-1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-hdr-word-launder",
      "xfn_aneg79",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg79"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{-5}),
      al_list(int64_t{14}, int64_t{11}, int64_t{0}, int64_t{-1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-retaddr-gc-slot",
      "xfn_aneg80",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg80"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-sib-frame-retaddr",
      "xfn_aneg81",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg81"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{1}, int64_t{1}),
      al_list(int64_t{44}, int64_t{0}, int64_t{5}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-hdr-gc-slot",
      "xfn_aneg82",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg82"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{-5}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-pop-uninit",
      "xfn_aneg83",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg83"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{19}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-shape-bigint-opcode",
      "xfn_aneg84",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_aneg84"),
      al_list(al_big_int("99999999999999999999999999999999"), int64_t{1}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-shape-bigint-meta-ngc",
      "xfn_aneg85",
      al_big_int("99999999999999999999999999999999"),
      true,
      al_list(int64_t{0}, "xfn_aneg85"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{7}, int64_t{8}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-jtbl-nometa-unnumbered-arm",
      "xfn_aneg86",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg86"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{13}),
      al_list(int64_t{15}, int64_t{11}, "xjtbl_3"),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_2"),
      al_list(int64_t{7}, ".Le86"),
      al_list(int64_t{0}, "xjta_5"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{7}, ".Le86"),
      al_list(int64_t{0}, ".Le86"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-jtbl-nometa-cross-table",
      "xfn_aneg87",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg87"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{13}),
      al_list(int64_t{15}, int64_t{11}, "xjtbl_3"),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_2"),
      al_list(int64_t{7}, ".Lj87"),
      al_list(int64_t{0}, ".Lj87"),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{15}, int64_t{11}, "xjtbl_6"),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_5"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{7}, ".Le87"),
      al_list(int64_t{0}, ".Le87"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-jtbl-meta-unaccounted-arm",
      "xfn_aneg88",
      int64_t{2},
      true,
      sexp(sexp("xjtbl_3", "xjta_2")),
      al_list(int64_t{0}, "xfn_aneg88"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{13}),
      al_list(int64_t{15}, int64_t{11}, "xjtbl_3"),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_2"),
      al_list(int64_t{7}, ".Le88"),
      al_list(int64_t{0}, "xjta_5"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{7}, ".Le88"),
      al_list(int64_t{0}, ".Le88"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-jtbl-meta-missing-table",
      "xfn_aneg89",
      int64_t{2},
      true,
      nullptr,
      al_list(int64_t{0}, "xfn_aneg89"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{15}, int64_t{11}, "xjtbl_3"),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_2"),
      al_list(int64_t{7}, ".Le89"),
      al_list(int64_t{0}, ".Le89"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-jtbl-meta-unreached-table",
      "xfn_aneg90",
      int64_t{2},
      true,
      sexp(sexp("xjtbl_3", "xjta_2"), sexp("xjtbl_99", "xjta_5")),
      al_list(int64_t{0}, "xfn_aneg90"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{13}),
      al_list(int64_t{15}, int64_t{11}, "xjtbl_3"),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_2"),
      al_list(int64_t{7}, ".Le90"),
      al_list(int64_t{0}, "xjta_5"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{7}, ".Le90"),
      al_list(int64_t{0}, ".Le90"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg_jtbl(
      "air-mir-neg-jtbl-meta-unknown-target",
      "xfn_aneg91",
      int64_t{2},
      true,
      sexp(sexp("xjtbl_3", "xjta_2", "xjta_999")),
      al_list(int64_t{0}, "xfn_aneg91"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{15}, int64_t{11}, "xjtbl_3"),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_2"),
      al_list(int64_t{7}, ".Le91"),
      al_list(int64_t{0}, ".Le91"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-imul-mov-imm-param",
      "xfn_aneg92",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg92"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{1}, int64_t{3}),
      al_list(int64_t{37}, int64_t{7}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 07, suite entries 98-116 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_07() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-imul-mov-imm-any",
      "xfn_aneg93b",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg93b"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{7}, int64_t{6}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{3}),
      al_list(int64_t{37}, int64_t{7}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-imul-mov-imm-bigint-odd",
      "xfn_aneg93",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg93"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{1}, int64_t{4611686018427387905LL}),
      al_list(int64_t{37}, int64_t{7}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-tc-unaligned-233",
      "xfn_aneg94",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg94"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{0}, int64_t{233}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-tc-unaligned-260-launder",
      "xfn_aneg95",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg95"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{11}, int64_t{260}),
      al_list(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{-1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-unframed-rsp-overlap-launder",
      "xfn_aneg96",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg96"),
      al_list(int64_t{18}, int64_t{0}),
      al_list(int64_t{2}, int64_t{11}, int64_t{4}, int64_t{1}),
      al_list(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{-1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{19}, int64_t{1}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-unframed-rsp-overlap-direct",
      "xfn_aneg97",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg97"),
      al_list(int64_t{18}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{1}),
      al_list(int64_t{19}, int64_t{1}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-rbp-copy-retaddr",
      "xfn_aneg98",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg98"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-rbp-lea-retaddr",
      "xfn_aneg99",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg99"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{14}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-rbp-add-retaddr",
      "xfn_aneg100",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg100"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{11}, int64_t{0}, int64_t{8}),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-rbp-sub-retaddr",
      "xfn_aneg101",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg101"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{12}, int64_t{0}, int64_t{-8}),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-unframed-rsp-copy",
      "xfn_aneg102",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg102"),
      al_list(int64_t{1}, int64_t{0}, int64_t{4}),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-rbp-copy-launder",
      "xfn_aneg103",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg103"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{11}, int64_t{5}),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{8}),
      al_list(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{-1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{8}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-rsp-copy-across-frame",
      "xfn_aneg104",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg104"),
      al_list(int64_t{1}, int64_t{0}, int64_t{4}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-rbp-chain-saved-rbp",
      "xfn_aneg105",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg105"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{1}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-rbp-cmov-copy",
      "xfn_aneg106",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg106"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{13}, int64_t{7}, int64_t{7}),
      al_list(int64_t{76}, "e", int64_t{0}, int64_t{5}),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-rbp-add-rr",
      "xfn_aneg107",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg107"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{23}, int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-rbp-and-raw",
      "xfn_aneg108",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg108"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-rbp-lea-sib",
      "xfn_aneg109",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg109"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{148}, int64_t{0}, int64_t{5}, int64_t{7}, int64_t{3}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r203-unframed-rsp-unaligned",
      "xfn_aneg110",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg110"),
      al_list(int64_t{18}, int64_t{0}),
      al_list(int64_t{18}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{1}),
      al_list(int64_t{19}, int64_t{1}),
      al_list(int64_t{19}, int64_t{1}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 08, suite entries 117-134 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_08() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-deep-movsd-reload",
      "xfn_aneg112",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg112"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{512}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-424}, int64_t{0}),
      al_list(int64_t{92}, int64_t{0}, int64_t{0}),
      al_list(int64_t{96}, int64_t{5}, int64_t{-424}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-424}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-deep-partial-reload",
      "xfn_aneg113",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg113"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{512}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-424}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{12345}),
      al_list(int64_t{136}, int64_t{5}, int64_t{-424}, int64_t{1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-424}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-misaligned-load-launder",
      "xfn_aneg114",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg114"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{1}, int64_t{12345}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-64}, int64_t{1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-60}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-xchg-dest-launder",
      "xfn_aneg115",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg115"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{1}, int64_t{12345}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{1}),
      al_list(int64_t{4}, int64_t{2}, int64_t{8}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-56}, int64_t{2}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-xadd-dest-launder",
      "xfn_aneg116",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg116"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{1}, int64_t{12345}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{1}),
      al_list(int64_t{4}, int64_t{2}, int64_t{8}),
      al_list(int64_t{72}, int64_t{5}, int64_t{-56}, int64_t{2}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-cmpxchg-dest-launder",
      "xfn_aneg117",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg117"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{1}, int64_t{12345}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{4}, int64_t{2}, int64_t{16}),
      al_list(int64_t{74}, int64_t{5}, int64_t{-56}, int64_t{2}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-xchg-read-never-written",
      "xfn_aneg118",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg118"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{1}, int64_t{8}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-xchg-read-partial-uninit",
      "xfn_aneg119",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg119"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{1}, int64_t{12345}),
      al_list(int64_t{136}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{4}, int64_t{1}, int64_t{8}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-count-word-launder",
      "xfn_aneg120",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg120"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{-8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-uninit-gc-load-launder",
      "xfn_aneg121",
      int64_t{3},
      true,
      al_list(int64_t{0}, "xfn_aneg121"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-uninit-gc-xchg-launder",
      "xfn_aneg122",
      int64_t{3},
      true,
      al_list(int64_t{0}, "xfn_aneg122"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{1}, int64_t{8}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-32}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-unframed-saved-rbp-launder",
      "xfn_aneg126",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg126"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{2}, int64_t{10}, int64_t{4}, int64_t{0}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{10}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-unframed-stack-launder",
      "xfn_aneg127",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg127"),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{1}, int64_t{12345}),
      al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{2}, int64_t{10}, int64_t{4}, int64_t{0}),
      al_list(int64_t{11}, int64_t{4}, int64_t{16}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{10}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-unframed-push-pop-raw",
      "xfn_aneg128",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg128"),
      al_list(int64_t{4}, int64_t{1}, int64_t{12345}),
      al_list(int64_t{18}, int64_t{1}),
      al_list(int64_t{19}, int64_t{2}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-pop-uninit",
      "xfn_aneg129",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg129"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{19}, int64_t{2}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-gcd-lea-rsp-outside-window",
      "xfn_aneg130",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_aneg130"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{14}, int64_t{7}, int64_t{4}, int64_t{8}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-xgetbv-launder",
      "xfn_aneg131",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg131"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{104}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-cpuid-launder",
      "xfn_aneg132",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg132"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{103}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 09, suite entries 135-152 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_09() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-rdtsc-launder",
      "xfn_aneg133",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg133"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{68}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-pop-rbp-launder",
      "xfn_aneg134",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg134"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{1}, int64_t{10}, int64_t{5}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{10}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-unframed-caller-arg-launder",
      "xfn_aneg135",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg135"),
      al_list(int64_t{2}, int64_t{10}, int64_t{4}, int64_t{8}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{10}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-guard-vk-other-reg",
      "xfn_aneg123",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg123"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-lea-rip-base-overwritten",
      "xfn_aneg124",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg124"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{15}, int64_t{1}, "xstr_pos2"),
      al_list(int64_t{4}, int64_t{1}, int64_t{328}),
      al_list(int64_t{14}, int64_t{6}, int64_t{1}, int64_t{2}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-copy-eq-one-pred",
      "xfn_aneg125",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg125"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{2}, int64_t{11}),
      al_list(int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{1}),
      al_list(int64_t{1}, int64_t{0}, int64_t{2}),
      al_list(int64_t{7}, int64_t{2}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{1}, int64_t{0}, int64_t{1}),
      al_list(int64_t{0}, int64_t{2}),
      al_list(int64_t{13}, int64_t{2}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-slot-overwritten-raw",
      "xfn_aneg136",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg136"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{2}, int64_t{11}),
      al_list(int64_t{13}, int64_t{2}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{2}),
      al_list(int64_t{1}, int64_t{1}, int64_t{7}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{1}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{4}, int64_t{11}, int64_t{4}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-slot-merge-tagged",
      "xfn_aneg137",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg137"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{2}, int64_t{11}),
      al_list(int64_t{13}, int64_t{2}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{2}),
      al_list(int64_t{7}, int64_t{2}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{7}),
      al_list(int64_t{0}, int64_t{2}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{4}, int64_t{11}, int64_t{4}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-guard-slot-other-slot",
      "xfn_aneg138",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg138"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{7}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-64}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{4}, int64_t{11}, int64_t{4}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-flag-polarity",
      "xfn_aneg139",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg139"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{31}, int64_t{1}, int64_t{7}),
      al_list(int64_t{140}, "e", int64_t{2}),
      al_list(int64_t{141}, int64_t{2}),
      al_list(int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{1}),
      al_list(int64_t{4}, int64_t{1}, int64_t{5}),
      al_list(int64_t{7}, int64_t{2}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{4}, int64_t{8}, int64_t{9}),
      al_list(int64_t{0}, int64_t{2}),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-flag-witness-killed",
      "xfn_aneg140",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg140"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{31}, int64_t{1}, int64_t{7}),
      al_list(int64_t{140}, "e", int64_t{2}),
      al_list(int64_t{141}, int64_t{2}),
      al_list(int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{1}),
      al_list(int64_t{4}, int64_t{1}, int64_t{5}),
      al_list(int64_t{7}, int64_t{2}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{1}, int64_t{0}, int64_t{6}),
      al_list(int64_t{0}, int64_t{2}),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-flag-sete-ne",
      "xfn_aneg141",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg141"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{31}, int64_t{1}, int64_t{7}),
      al_list(int64_t{140}, "ne", int64_t{2}),
      al_list(int64_t{141}, int64_t{2}),
      al_list(int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{1}),
      al_list(int64_t{4}, int64_t{1}, int64_t{5}),
      al_list(int64_t{7}, int64_t{2}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{4}, int64_t{8}, int64_t{9}),
      al_list(int64_t{0}, int64_t{2}),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-flag-redefined",
      "xfn_aneg142",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg142"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{31}, int64_t{1}, int64_t{7}),
      al_list(int64_t{140}, "e", int64_t{2}),
      al_list(int64_t{141}, int64_t{2}),
      al_list(int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{1}),
      al_list(int64_t{4}, int64_t{1}, int64_t{5}),
      al_list(int64_t{7}, int64_t{2}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{4}, int64_t{2}, int64_t{1}),
      al_list(int64_t{0}, int64_t{2}),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-empty-air-with-mir", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      sexp(al_sym("air-module"), al_sym("m")),
      nullptr,
      al_list(
        al_list(
          "xfn_aneg143",
          int64_t{2},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_aneg143"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{2}),
            al_list(int64_t{18}, int64_t{3}),
            al_list(int64_t{20}, int64_t{7}),
            al_list(int64_t{12}, int64_t{4}, int64_t{64}),
            al_list(int64_t{9}, "rt_b_cons"),
            al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-fx-guard-rbp-copy",
      "xfn_aneg144",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg144"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{13}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-guard-alloc-copy",
      "xfn_aneg145",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg145"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{12}),
      al_list(int64_t{13}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-slot-rbp-copy",
      "xfn_aneg146",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg146"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{13}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-guard-slot-raw-slot",
      "xfn_aneg147",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg147"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{1}, int64_t{7}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{1}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{1}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 10, suite entries 153-167 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_10() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-copy-eq-handler-path",
      "xfn_aneg148",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg148"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{4}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{48}),
      al_list(int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{2}, int64_t{11}),
      al_list(int64_t{70}, int64_t{8}, int64_t{208}),
      al_list(int64_t{10}, int64_t{8}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{9001}),
      al_list(int64_t{14}, int64_t{9}, int64_t{8}, int64_t{32}),
      al_list(int64_t{70}, int64_t{10}, int64_t{0}),
      al_list(int64_t{11}, int64_t{10}, int64_t{63392}),
      al_list(int64_t{22}, int64_t{9}, int64_t{10}),
      al_list(int64_t{5}, "ae", "rt_err_catch_depth"),
      al_list(int64_t{7}, int64_t{9002}),
      al_list(int64_t{0}, int64_t{9001}),
      al_list(int64_t{70}, int64_t{9}, int64_t{0}),
      al_list(int64_t{11}, int64_t{9}, int64_t{8704}),
      al_list(int64_t{0}, int64_t{9002}),
      al_list(int64_t{3}, int64_t{9}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{5}),
      al_list(int64_t{3}, int64_t{9}, int64_t{16}, int64_t{4}),
      al_list(int64_t{15}, int64_t{10}, int64_t{77}),
      al_list(int64_t{3}, int64_t{9}, int64_t{24}, int64_t{10}),
      al_list(int64_t{71}, int64_t{208}, int64_t{9}),
      al_list(int64_t{5}, "o", "rt_fx_ovf"),
      al_list(int64_t{70}, int64_t{11}, int64_t{208}),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{11}),
      al_list(int64_t{1}, int64_t{0}, int64_t{2}),
      al_list(int64_t{7}, int64_t{2}),
      al_list(int64_t{0}, int64_t{77}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{7}, int64_t{2}),
      al_list(int64_t{0}, int64_t{2}),
      al_list(int64_t{13}, int64_t{2}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-flag-handler-path",
      "xfn_aneg149",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg149"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{4}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{48}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{31}, int64_t{1}, int64_t{7}),
      al_list(int64_t{140}, "e", int64_t{2}),
      al_list(int64_t{141}, int64_t{2}),
      al_list(int64_t{70}, int64_t{8}, int64_t{208}),
      al_list(int64_t{10}, int64_t{8}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{9001}),
      al_list(int64_t{14}, int64_t{9}, int64_t{8}, int64_t{32}),
      al_list(int64_t{70}, int64_t{10}, int64_t{0}),
      al_list(int64_t{11}, int64_t{10}, int64_t{63392}),
      al_list(int64_t{22}, int64_t{9}, int64_t{10}),
      al_list(int64_t{5}, "ae", "rt_err_catch_depth"),
      al_list(int64_t{7}, int64_t{9002}),
      al_list(int64_t{0}, int64_t{9001}),
      al_list(int64_t{70}, int64_t{9}, int64_t{0}),
      al_list(int64_t{11}, int64_t{9}, int64_t{8704}),
      al_list(int64_t{0}, int64_t{9002}),
      al_list(int64_t{3}, int64_t{9}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{5}),
      al_list(int64_t{3}, int64_t{9}, int64_t{16}, int64_t{4}),
      al_list(int64_t{15}, int64_t{10}, int64_t{77}),
      al_list(int64_t{3}, int64_t{9}, int64_t{24}, int64_t{10}),
      al_list(int64_t{71}, int64_t{208}, int64_t{9}),
      al_list(int64_t{5}, "o", "rt_fx_ovf"),
      al_list(int64_t{70}, int64_t{11}, int64_t{208}),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{11}),
      al_list(int64_t{7}, int64_t{2}),
      al_list(int64_t{0}, int64_t{77}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{7}, int64_t{2}),
      al_list(int64_t{0}, int64_t{2}),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-slot-stale-at-handler",
      "xfn_aneg150",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg150"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{4}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{48}),
      al_list(int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{2}, int64_t{11}),
      al_list(int64_t{13}, int64_t{2}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{2}),
      al_list(int64_t{70}, int64_t{8}, int64_t{208}),
      al_list(int64_t{10}, int64_t{8}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{9001}),
      al_list(int64_t{14}, int64_t{9}, int64_t{8}, int64_t{32}),
      al_list(int64_t{70}, int64_t{10}, int64_t{0}),
      al_list(int64_t{11}, int64_t{10}, int64_t{63392}),
      al_list(int64_t{22}, int64_t{9}, int64_t{10}),
      al_list(int64_t{5}, "ae", "rt_err_catch_depth"),
      al_list(int64_t{7}, int64_t{9002}),
      al_list(int64_t{0}, int64_t{9001}),
      al_list(int64_t{70}, int64_t{9}, int64_t{0}),
      al_list(int64_t{11}, int64_t{9}, int64_t{8704}),
      al_list(int64_t{0}, int64_t{9002}),
      al_list(int64_t{3}, int64_t{9}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{5}),
      al_list(int64_t{3}, int64_t{9}, int64_t{16}, int64_t{4}),
      al_list(int64_t{15}, int64_t{10}, int64_t{77}),
      al_list(int64_t{3}, int64_t{9}, int64_t{24}, int64_t{10}),
      al_list(int64_t{71}, int64_t{208}, int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{70}, int64_t{11}, int64_t{208}),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{71}, int64_t{208}, int64_t{11}),
      al_list(int64_t{7}, int64_t{9}),
      al_list(int64_t{0}, int64_t{77}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{4}, int64_t{11}, int64_t{4}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-guard-rbp-imul-launder",
      "xfn_aneg151",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg151"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{13}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-guard-alloc-imul-launder",
      "xfn_aneg152",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg152"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{12}),
      al_list(int64_t{13}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-slot-rbp-imul-launder",
      "xfn_aneg153",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg153"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{13}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-zero-guard-polarity",
      "xfn_aneg154",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg154"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{10}, int64_t{7}, int64_t{7}),
      al_list(int64_t{140}, "e", int64_t{0}),
      al_list(int64_t{141}, int64_t{0}),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-zero-guard-rbp-copy",
      "xfn_aneg155",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg155"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fixconst-guard-nontag0",
      "xfn_aneg146",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg146"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{10}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{148}, int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fixconst-guard-polarity",
      "xfn_aneg147",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg147"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{10}, int64_t{0}, int64_t{64}),
      al_list(int64_t{5}, "e", int64_t{9}),
      al_list(int64_t{148}, int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-zero-guard-copy-clobbered",
      "xfn_aneg148",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg148"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{28}, int64_t{7}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{148}, int64_t{1}, int64_t{0}, int64_t{7}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-guard-untag-ptr",
      "xfn_aneg149",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg149"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{14}, int64_t{1}, int64_t{0}, int64_t{-1}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{2}, int64_t{1}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-fx-guard-untag-imul-launder",
      "xfn_aneg150",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg150"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{14}, int64_t{1}, int64_t{0}, int64_t{-1}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{37}, int64_t{1}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-rdgsbase-launder",
      "xfn_aneg151",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg151"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{177}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-wrgsbase-bad-reg",
      "xfn_aneg152",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_aneg152"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{178}, int64_t{99}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 11, suite entries 168-182 (section C: AIR type discipline behind Rule P1), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_11() {
  return std::vector<AlVal>{
    al_cons("air-neg-r16-addr-dst-i64", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r16-addr-dst-val", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("val")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r16-unknown-op", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(al_sym("h.bogus.alloc"), al_sym("x"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r16-priv-ptr-launder", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.ptr.to.i64"), al_sym("p"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("p2"), al_sym("ptr")),
            sexp(al_sym("l.i64.to.ptr"), al_sym("q"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p2"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r16-priv-val-from-bits", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("x2"), al_sym("val")),
            sexp(al_sym("l.val.from.i64"), al_sym("q"))
          ),
          sexp(al_sym("ret"), al_sym("x2"))
        )
      )
    )),
    al_cons("air-neg-r16-edge-ptr-to-i64", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(al_sym("jump"), al_sym("nxt"), al_sym("p"))
        ),
        sexp(
          al_sym("block"),
          al_sym("nxt"),
          sexp(sexp(al_sym("p2"), al_sym("i64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p2"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r16-ret-raw-bits", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(al_sym("ret"), al_sym("q"))
        )
      )
    )),
    al_cons("air-neg-r16-call-arg-type", sexp(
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
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(al_sym("call"), sexp(al_sym("sym"), al_sym("g")), al_sym("q"))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r16-br-val-cond", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("br"), al_sym("x"), al_sym("yes"), al_sym("no"))
        ),
        sexp(al_sym("block"), al_sym("yes"), nullptr, sexp(al_sym("ret"), al_sym("x"))),
        sexp(al_sym("block"), al_sym("no"), nullptr, sexp(al_sym("ret"), al_sym("x")))
      )
    )),
    al_cons("air-neg-r16-entry-extra-param", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
          sexp(al_sym("ret"), al_sym("y"))
        )
      )
    )),
    al_cons("air-neg-r16-tag-non-ptr", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("l.tag"), al_sym("q"), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )),
    al_cons("air-neg-r16-const-ptr-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("p"), al_sym("ptr")),
            sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{8}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("l.tag"), al_sym("p"), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )),
    al_cons("air-neg-r16-op-arity", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("s"), al_sym("val")),
            sexp(al_sym("h.add"), al_sym("x"), al_sym("x"), al_sym("x"))
          ),
          sexp(al_sym("ret"), al_sym("s"))
        )
      )
    )),
    al_cons("air-neg-r16-empty-dump", sexp(al_sym("xa-air-mir-dump"), "neg", nullptr, nullptr, nullptr)),
    al_cons("air-neg-r16-unknown-item", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(al_sym("junk"), int64_t{1}),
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
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
  };
}

/// Negative suite group 12, suite entries 183-184 (section C: AIR type discipline behind Rule P1), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_12() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-r16-bigint-imm64",
      "xfn_aneg171",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_aneg171"),
      al_list(int64_t{4}, int64_t{11}, int64_t{-9223372036854775807LL-1}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{21})
    ),
    al_cons("air-neg-r16-ptr-through-memory", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("l.store"),
            sexp(al_sym("type"), al_sym("ptr")),
            al_sym("x"),
            sexp(al_sym("i"), int64_t{8}),
            al_sym("p")
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("p2"), al_sym("ptr")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("ptr")),
              al_sym("x"),
              sexp(al_sym("i"), int64_t{8})
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p2"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
  };
}

/// Negative suite group 13, suite entries 185-197 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_13() {
  return std::vector<AlVal>{
    al_cons("air-neg-r26-h1-ptr-via-i64-memory", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("l.store"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("x"),
            sexp(al_sym("i"), int64_t{8}),
            al_sym("p")
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("p2"), al_sym("ptr")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("x"),
              sexp(al_sym("i"), int64_t{8})
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p2"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r26-h1-load-ptr-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("p2"), al_sym("ptr")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("x"),
              sexp(al_sym("i"), int64_t{8})
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("l.tag"), al_sym("p2"), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )),
    al_cons("air-neg-r26-h1-xchg-ptr", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("o"), al_sym("i64")),
            sexp(
              al_sym("l.xchg"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("x"),
              sexp(al_sym("i"), int64_t{8}),
              al_sym("p")
            ),
            sexp(al_sym("ord"), al_sym("sc"))
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-r26-h2-tc-ptr-launder", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(al_sym("l.tc.store"), sexp(al_sym("i"), int64_t{0}), al_sym("p")),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("p2"), al_sym("ptr")),
            sexp(al_sym("l.tc.load"), sexp(al_sym("i"), int64_t{0}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p2"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r26-h2-tc-public-slot-ptr", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(al_sym("l.tc.store"), sexp(al_sym("sym"), al_sym("mv-count")), al_sym("p")),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("p2"), al_sym("ptr")),
            sexp(al_sym("l.tc.load"), sexp(al_sym("sym"), al_sym("mv-count")))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p2"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r26-h2-tc-ptr-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("p2"), al_sym("ptr")),
            sexp(al_sym("l.tc.load"), sexp(al_sym("sym"), al_sym("mv-count")))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("l.tag"), al_sym("p2"), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )),
    al_cons("air-neg-r26-h2-tc-scanned-raw", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("l.tc.store"),
            sexp(al_sym("sym"), al_sym("extra-args")),
            sexp(al_sym("i"), int64_t{0}),
            al_sym("q")
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("x2"), al_sym("val")),
            sexp(
              al_sym("l.tc.load"),
              sexp(al_sym("sym"), al_sym("extra-args")),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("x2"))
        )
      )
    )),
    al_cons("air-neg-r26-h2-tc-privileged-slot", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("h"), al_sym("i64")),
            sexp(al_sym("l.tc.load"), sexp(al_sym("sym"), al_sym("nursery-start")))
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-r26-h3-bitcast-val", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("x2"), al_sym("val")),
            sexp(al_sym("l.bitcast"), al_sym("q"))
          ),
          sexp(al_sym("ret"), al_sym("x2"))
        )
      )
    )),
    al_cons("air-neg-r26-h3-raw-int-ptr", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.add"), al_sym("p"), sexp(al_sym("i"), int64_t{0}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("x2"), al_sym("val")),
            sexp(al_sym("l.add"), al_sym("q"), sexp(al_sym("i"), int64_t{0}))
          ),
          sexp(al_sym("ret"), al_sym("x2"))
        )
      )
    )),
    al_cons("air-neg-r26-h3-raw-int-val-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("x2"), al_sym("val")),
            sexp(al_sym("l.add"), al_sym("q"), sexp(al_sym("i"), int64_t{0}))
          ),
          sexp(al_sym("ret"), al_sym("x2"))
        )
      )
    )),
    al_cons("air-neg-r26-h3-select-val", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("b1")),
            sexp(al_sym("l.eq"), al_sym("q"), al_sym("q"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("x2"), al_sym("val")),
            sexp(al_sym("l.select"), al_sym("c"), al_sym("q"), al_sym("q"))
          ),
          sexp(al_sym("ret"), al_sym("x2"))
        )
      )
    )),
    al_cons("air-neg-r26-m1-tailcall-ret-type", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("g"),
        sexp(sexp(al_sym("y"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("y"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("y"))
          ),
          sexp(al_sym("ret"), al_sym("q"))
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
          sexp(al_sym("tailcall"), sexp(al_sym("sym"), al_sym("g")), al_sym("x"))
        )
      )
    )),
  };
}

/// Negative suite group 14, suite entries 198-211 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_14() {
  return std::vector<AlVal>{
    al_cons("air-neg-r26-l1-call-rt-ptr-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("p"), al_sym("ptr")),
            sexp(al_sym("call.rt"), sexp(al_sym("sym"), al_sym("rt_b_car")), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("l.tag"), al_sym("p"), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )),
    al_cons("air-neg-r26-l1-call-clo-ptr-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("p"), al_sym("ptr")),
            sexp(al_sym("call.clo"), al_sym("x"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("l.tag"), al_sym("p"), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )),
    al_cons("air-neg-r26-nogc-call-rt", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            ),
            sexp(al_sym("attr"), al_sym("nogc"), true)
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r26-nogc-tailcall-rt", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("tailcall.rt"),
            sexp(al_sym("sym"), al_sym("rt_b_cons")),
            al_sym("x"),
            al_sym("p"),
            sexp(al_sym("attr"), al_sym("nogc"), true)
          )
        )
      )
    )),
    al_cons("air-neg-r26-privileged-module", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(al_sym("attrs"), al_sym("privileged")),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.ptr.to.i64"), al_sym("p"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("p2"), al_sym("ptr")),
            sexp(al_sym("l.i64.to.ptr"), al_sym("q"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("p2"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r26-catch-ret-ptr", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(al_sym("h.catch-ret"), al_sym("p"))
        )
      )
    )),
    al_cons("air-neg-r26-switch-ptr", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("switch"),
            al_sym("p"),
            sexp(sexp(int64_t{1}, al_sym("a"))),
            sexp(al_sym("default"), al_sym("b"))
          )
        ),
        sexp(al_sym("block"), al_sym("a"), nullptr, sexp(al_sym("ret"), al_sym("x"))),
        sexp(al_sym("block"), al_sym("b"), nullptr, sexp(al_sym("ret"), al_sym("x")))
      )
    )),
    al_cons("air-neg-r26-zext-val-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("x2"), al_sym("val")),
            sexp(al_sym("l.zext"), al_sym("q"))
          ),
          sexp(al_sym("ret"), al_sym("x2"))
        )
      )
    )),
    al_cons("air-neg-r26-fadd-val-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("d"), al_sym("f64")),
            sexp(al_sym("l.bitcast"), al_sym("q"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("x2"), al_sym("val")),
            sexp(al_sym("l.fadd"), al_sym("d"), al_sym("d"))
          ),
          sexp(al_sym("ret"), al_sym("x2"))
        )
      )
    )),
    al_cons("air-neg-r26-closure-capture-ptr", sexp(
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
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val"))),
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("val")),
            sexp(al_sym("h.clo.new"), sexp(al_sym("sym"), al_sym("g")), al_sym("p"))
          ),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    )),
    al_cons("air-neg-r26-closure-raw-sig", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("g"),
        sexp(sexp(al_sym("y"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("y"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("y"))
          ),
          sexp(al_sym("ret"), al_sym("q"))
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
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("val")),
            sexp(al_sym("h.clo.new"), sexp(al_sym("sym"), al_sym("g")))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(al_sym("call.clo"), al_sym("c"), al_sym("x"))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r26-ptr-result-sig", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("ptr")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val"))),
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(al_sym("ret"), al_sym("p"))
        )
      )
    )),
    al_cons("air-neg-r26-call-unknown-fn", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("p"), al_sym("ptr")),
            sexp(al_sym("call"), sexp(al_sym("sym"), al_sym("ext_fn")), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("l.tag"), al_sym("p"), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )),
    al_cons("air-neg-r26-tailcall-unknown-fn", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("tailcall"), sexp(al_sym("sym"), al_sym("ext_fn")), al_sym("x"))
        )
      )
    )),
  };
}

/// Negative suite group 15, suite entries 212-221 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_15() {
  return std::vector<AlVal>{
    al_cons("air-neg-r26-cycles-val-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("v"), al_sym("val")), sexp(al_sym("l.cycles"))),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )),
    al_cons("air-neg-r26-term-as-inst", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("v"), al_sym("val")), sexp(al_sym("unreachable"))),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )),
    al_cons("air-neg-r26-invalid-dst-type", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("p"), al_sym("pointer")),
            sexp(al_sym("call.rt"), sexp(al_sym("sym"), al_sym("rt_b_car")), al_sym("x"))
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-r26-var-results-raw", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("var-results")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val"))),
          sexp(al_sym("ret"))
        )
      )
    )),
    al_cons("air-neg-r26-ret-guard-raw-target", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("tailcall.rt"),
            sexp(al_sym("sym"), al_sym("rt_raw_word")),
            al_sym("x"),
            sexp(al_sym("attr"), al_sym("ret-guard"), "any")
          )
        )
      )
    )),
    al_cons("air-neg-r26-catch-enter-non-blk", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("h.catch.enter"), al_sym("x")),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-r26-cas-ptr", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("o"), al_sym("i64")),
            sexp(
              al_sym("l.cas"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("x"),
              sexp(al_sym("i"), int64_t{8}),
              sexp(al_sym("i"), int64_t{0}),
              al_sym("p")
            ),
            sexp(al_sym("ord"), al_sym("sc"))
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-r26-store-wb-raw", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(al_sym("l.store.wb"), al_sym("x"), sexp(al_sym("i"), int64_t{8}), al_sym("q")),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-r26-h-op-ptr-arg", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("val")),
            sexp(al_sym("h.cons"), al_sym("p"), al_sym("x"))
          ),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    )),
    al_cons("air-neg-r26-handler-ptr-param", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(al_sym("="), sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("l.addr"), al_sym("x"))),
          sexp(al_sym("h.catch.enter"), sexp(al_sym("blk"), al_sym("hnd"), al_sym("p"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(al_sym("h.catch.exit")),
          sexp(al_sym("ret"), al_sym("r"))
        ),
        sexp(
          al_sym("block"),
          al_sym("hnd"),
          sexp(sexp(al_sym("q"), al_sym("ptr"))),
          sexp(al_sym("attrs"), al_sym("handler")),
          sexp(
            al_sym("="),
            sexp(al_sym("w"), al_sym("i64")),
            sexp(
              al_sym("l.load"),
              sexp(al_sym("type"), al_sym("i64")),
              al_sym("q"),
              sexp(al_sym("i"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
  };
}

/// Negative suite group 16, suite entries 222-237 (section E: rev-1 R29 unreachable-block, closure, arena-exit and struct/case typing findings), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_16() {
  return std::vector<AlVal>{
    al_cons("air-neg-r29-h1-dead-priv-op", sexp(
      al_sym("air-module"),
      al_sym("test"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), sexp(al_sym("effects"), int64_t{127})),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          sexp(al_sym("ret"), al_sym("x"))
        ),
        sexp(
          al_sym("block"),
          al_sym("dead"),
          nullptr,
          sexp(al_sym("l.hp.set"), al_sym("x")),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-r29-h1-dead-type-err", sexp(
      al_sym("air-module"),
      al_sym("test"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          sexp(al_sym("ret"), al_sym("x"))
        ),
        sexp(
          al_sym("block"),
          al_sym("dead"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("l.add"), al_sym("x"), sexp(al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-r29-h1-dead-unknown-op", sexp(
      al_sym("air-module"),
      al_sym("test"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          sexp(al_sym("ret"), al_sym("x"))
        ),
        sexp(
          al_sym("block"),
          al_sym("dead"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("y"), al_sym("i64")),
            sexp(al_sym("l.bogus.dead"), al_sym("x"))
          ),
          sexp(al_sym("ret"), al_sym("y"))
        )
      )
    )),
    al_cons("air-neg-r29-h2-clo-new-raw-cap", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("target"),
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
        sexp(sexp(al_sym("raw"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("raw"), al_sym("i64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("val")),
            sexp(al_sym("h.clo.new"), sexp(al_sym("sym"), al_sym("target")), al_sym("raw"))
          ),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    )),
    al_cons("air-neg-r29-h2-clo-new-unknown-fn", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        nullptr,
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("val")),
            sexp(al_sym("h.clo.new"), sexp(al_sym("sym"), al_sym("nonexistent_rt_fn")))
          ),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    )),
    al_cons("air-neg-r29-h2-clo-new-builtin-cap", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("val")),
            sexp(al_sym("h.clo.new"), sexp(al_sym("sym"), al_sym("car")), al_sym("x"))
          ),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    )),
    al_cons("air-neg-r29-h2-call-clo-raw-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("i64")),
            sexp(al_sym("call.clo"), al_sym("c"))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r29-h2-call-clo-raw-arg", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("i64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(al_sym("call.clo"), al_sym("c"), al_sym("x"))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r29-h2-call-clo-raw-callee", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("i64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(al_sym("call.clo"), al_sym("c"))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r29-h2-tailcall-clo-raw-ret", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val"))),
          sexp(al_sym("tailcall.clo"), al_sym("c"))
        )
      )
    )),
    al_cons("air-neg-r29-h2-tailcall-clo-raw-arg", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("i64"))),
          sexp(al_sym("tailcall.clo"), al_sym("c"), al_sym("x"))
        )
      )
    )),
    al_cons("air-neg-r29-h2-mv-call-raw-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("i64")),
            sexp(al_sym("h.mv.call"), al_sym("c"))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r29-h2-mv-call-raw-arg", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("c"), al_sym("val")), sexp(al_sym("x"), al_sym("i64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(al_sym("h.mv.call"), al_sym("c"), al_sym("x"))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r29-h2-arena-exit-raw-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("v"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("v"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("i64")),
            sexp(al_sym("h.arena.exit"), al_sym("v"))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r29-l1-struct-get-raw-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("i64")),
            sexp(al_sym("h.struct.get"), al_sym("x"), sexp(al_sym("i"), int64_t{0}))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )),
    al_cons("air-neg-r29-l1-case-raw-scrut", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("q"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("q"), al_sym("i64"))),
          sexp(
            al_sym("h.case"),
            al_sym("q"),
            sexp(sexp(int64_t{1}, sexp(al_sym("b1")))),
            sexp(al_sym("default"), sexp(al_sym("b2")))
          ),
          sexp(al_sym("ret"), al_sym("x"))
        ),
        sexp(al_sym("block"), al_sym("b1"), nullptr, sexp(al_sym("ret"), al_sym("x"))),
        sexp(al_sym("block"), al_sym("b2"), nullptr, sexp(al_sym("ret"), al_sym("x")))
      )
    )),
  };
}

/// Negative suite group 17, suite entry 238 (section E: rev-1 R29 unreachable-block, closure, arena-exit and struct/case typing findings), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_17() {
  return std::vector<AlVal>{
    al_cons("air-neg-r29-l1-case-raw-dst", sexp(
      al_sym("air-module"),
      al_sym("m"),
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
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("i64")),
            sexp(
              al_sym("h.case"),
              al_sym("x"),
              sexp(sexp(int64_t{1}, sexp(al_sym("b1")))),
              sexp(al_sym("default"), sexp(al_sym("b2")))
            )
          ),
          sexp(al_sym("ret"), al_sym("x"))
        ),
        sexp(al_sym("block"), al_sym("b1"), nullptr, sexp(al_sym("ret"), al_sym("x"))),
        sexp(al_sym("block"), al_sym("b2"), nullptr, sexp(al_sym("ret"), al_sym("x")))
      )
    )),
  };
}

/// Negative suite group 18, suite entries 239-260 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_18() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-frame-copy-sib-base",
      "xfn_frame_sib_base",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_sib_base"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{56}),
      al_list(int64_t{1}, int64_t{1}, int64_t{5}),
      al_list(int64_t{45}, int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-copy-sib-index",
      "xfn_frame_sib_index",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_sib_index"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{56}),
      al_list(int64_t{1}, int64_t{2}, int64_t{5}),
      al_list(int64_t{41}, int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-address-spill",
      "xfn_frame_addr_spill",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_addr_spill"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{56}),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-64}, int64_t{1}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-address-push",
      "xfn_frame_addr_push",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_addr_push"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{14}, int64_t{1}, int64_t{4}, int64_t{0}),
      al_list(int64_t{18}, int64_t{1}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-copy-ambiguous-base",
      "xfn_frame_ambiguous",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_ambiguous"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{56}),
      al_list(int64_t{28}, int64_t{7}, int64_t{7}),
      al_list(int64_t{5}, "e", ".Lalt"),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{7}, ".Ljoin"),
      al_list(int64_t{0}, ".Lalt"),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-64}),
      al_list(int64_t{0}, ".Ljoin"),
      al_list(int64_t{3}, int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-copy-retaddr",
      "xfn_frame_retaddr_copy",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_retaddr_copy"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{5}),
      al_list(int64_t{3}, int64_t{1}, int64_t{8}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-copy-saved-cs",
      "xfn_frame_saved_cs_copy",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_saved_cs_copy"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{5}),
      al_list(int64_t{3}, int64_t{1}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-copy-r2-float",
      "xfn_frame_r2_float_copy",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_r2_float_copy"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{5}),
      al_list(int64_t{96}, int64_t{1}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-copy-unframed-retaddr",
      "xfn_frame_unframed_retaddr",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_unframed_retaddr"),
      al_list(int64_t{1}, int64_t{1}, int64_t{4}),
      al_list(int64_t{3}, int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-copy-count-hdr",
      "xfn_frame_count_hdr_copy",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_count_hdr_copy"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{1}, int64_t{1}, int64_t{5}),
      al_list(int64_t{142}, int64_t{1}, int64_t{-8}, int64_t{9999}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-spill-heap",
      "xfn_frame_spill_heap",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_spill_heap"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{1}),
      al_list(int64_t{2}, int64_t{2}, int64_t{7}, int64_t{0}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{11}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-spill-gs",
      "xfn_frame_spill_gs",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_spill_gs"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{71}, int64_t{0}, int64_t{1}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{11}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-spill-partial",
      "xfn_frame_spill_partial",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_spill_partial"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{136}, int64_t{5}, int64_t{-32}, int64_t{1}),
      al_list(int64_t{35}, int64_t{1}, int64_t{32}),
      al_list(int64_t{136}, int64_t{5}, int64_t{-28}, int64_t{1}),
      al_list(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{11}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-xmm-cvt",
      "xfn_frame_xmm_cvt",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_xmm_cvt"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{92}, int64_t{0}, int64_t{1}),
      al_list(int64_t{93}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{11}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-xmm-movq",
      "xfn_frame_xmm_movq",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_xmm_movq"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{79}, int64_t{0}, int64_t{1}),
      al_list(int64_t{80}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{11}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-xor-sib",
      "xfn_frame_xor_sib",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_xor_sib"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{27}, int64_t{1}, int64_t{1}),
      al_list(int64_t{27}, int64_t{1}, int64_t{5}),
      al_list(int64_t{45}, int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-xor-gc",
      "xfn_frame_xor_gc",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_xor_gc"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{27}, int64_t{1}, int64_t{1}),
      al_list(int64_t{27}, int64_t{1}, int64_t{5}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{3}, int64_t{1}, int64_t{-16}, int64_t{11}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-or-sib",
      "xfn_frame_or_sib",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_or_sib"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{27}, int64_t{1}, int64_t{1}),
      al_list(int64_t{25}, int64_t{1}, int64_t{5}),
      al_list(int64_t{45}, int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-imul-gc",
      "xfn_frame_imul_gc",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_imul_gc"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{5}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{37}, int64_t{1}, int64_t{11}),
      al_list(int64_t{3}, int64_t{1}, int64_t{-16}, int64_t{11}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-shift-sib",
      "xfn_frame_shift_sib",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_shift_sib"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{5}),
      al_list(int64_t{34}, int64_t{1}, int64_t{0}),
      al_list(int64_t{45}, int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-halves-sib",
      "xfn_frame_halves_sib",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_halves_sib"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{1}, int64_t{2}, int64_t{5}),
      al_list(int64_t{35}, int64_t{2}, int64_t{32}),
      al_list(int64_t{34}, int64_t{2}, int64_t{32}),
      al_list(int64_t{56}, int64_t{1}, int64_t{5}),
      al_list(int64_t{25}, int64_t{1}, int64_t{2}),
      al_list(int64_t{45}, int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-neg-sib",
      "xfn_frame_neg_sib",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_neg_sib"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{5}),
      al_list(int64_t{61}, int64_t{1}),
      al_list(int64_t{61}, int64_t{1}),
      al_list(int64_t{45}, int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative suite group 19, suite entries 261-283 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_19() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-frame-lea-raw-base",
      "xfn_frame_lea_raw_base",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_lea_raw_base"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{27}, int64_t{1}, int64_t{1}),
      al_list(int64_t{27}, int64_t{1}, int64_t{5}),
      al_list(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{0}),
      al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-spill-rip",
      "xfn_frame_spill_rip",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_spill_rip"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{17}, "xpc_frame_spill", int64_t{1}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-spill-word",
      "xfn_frame_spill_word",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_spill_word"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{144}, int64_t{7}, int64_t{0}, int64_t{1}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-spill-byte",
      "xfn_frame_spill_byte",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_spill_byte"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{39}, int64_t{7}, int64_t{0}, int64_t{1}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-spill-sib-data",
      "xfn_frame_spill_sib_data",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_spill_sib_data"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{45}, int64_t{7}, int64_t{2}, int64_t{1}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-spill-xchg",
      "xfn_frame_spill_xchg",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_spill_xchg"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{73}, int64_t{7}, int64_t{0}, int64_t{1}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-push-rsp",
      "xfn_frame_push_rsp",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_push_rsp"),
      al_list(int64_t{18}, int64_t{4}),
      al_list(int64_t{19}, int64_t{1}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-catch-save-other-base",
      "xfn_frame_catch_other",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_catch_other"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{3}, int64_t{7}, int64_t{8}, int64_t{5}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-catch-save-wrong-off",
      "xfn_frame_catch_wrong_off",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_catch_wrong_off"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{11}, int64_t{2}, int64_t{8704}),
      al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{5}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-catch-save-copy",
      "xfn_frame_catch_copy",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_catch_copy"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{11}, int64_t{2}, int64_t{8704}),
      al_list(int64_t{1}, int64_t{1}, int64_t{5}),
      al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{1}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-catch-save-fake-slot",
      "xfn_frame_catch_fake",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_catch_fake"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{70}, int64_t{2}, int64_t{8}),
      al_list(int64_t{11}, int64_t{2}, int64_t{8704}),
      al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-mv-marker-wrong-off",
      "xfn_frame_mv_wrong_off",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_mv_wrong_off"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{224}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-mv-marker-wrong-slot",
      "xfn_frame_mv_wrong_slot",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_mv_wrong_slot"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{16}),
      al_list(int64_t{71}, int64_t{216}, int64_t{11}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-rep-movs",
      "xfn_frame_rep_movs",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_rep_movs"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{4}, int64_t{1}, int64_t{2}),
      al_list(int64_t{55}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-syscall-arg",
      "xfn_frame_syscall_arg",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_syscall_arg"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{4}, int64_t{7}, int64_t{0}),
      al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{4}, int64_t{2}, int64_t{8}),
      al_list(int64_t{53}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-tc-stack-word",
      "xfn_frame_tc_stack_word",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_tc_stack_word"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{70}, int64_t{1}, int64_t{224}),
      al_list(int64_t{3}, int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-stale-copy",
      "xfn_frame_stale_copy",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_stale_copy"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{5}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{3}, int64_t{1}, int64_t{8}, int64_t{7}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-pop-rbp-rbx",
      "xfn_frame_pop_rbp_rbx",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_pop_rbp_rbx"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{1}, int64_t{10}, int64_t{5}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{3}, int64_t{10}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-guard-rbx",
      "xfn_frame_guard_rbx",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_guard_rbx"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{3}, int64_t{5}),
      al_list(int64_t{13}, int64_t{3}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-guard-imul-rbx",
      "xfn_frame_guard_imul_rbx",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_guard_imul_rbx"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{3}, int64_t{5}),
      al_list(int64_t{13}, int64_t{3}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{37}, int64_t{3}, int64_t{11}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-zero-guard-rbx",
      "xfn_frame_zero_guard_rbx",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_frame_zero_guard_rbx"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{3}, int64_t{5}),
      al_list(int64_t{28}, int64_t{3}, int64_t{3}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{37}, int64_t{3}, int64_t{11}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-catch-chain-forged",
      "xfn_frame_chain_forged",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_chain_forged"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{71}, int64_t{208}, int64_t{7}),
      al_list(int64_t{70}, int64_t{1}, int64_t{208}),
      al_list(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{32}),
      al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-frame-catch-chain-imm",
      "xfn_frame_chain_imm",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_frame_chain_imm"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{150}, int64_t{208}, int64_t{64}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Negative MIR tests 966..977 (W8-7): a static closure record (`xclo_*`, 40 bytes, no captured slot) never reaches a
/// closure body that reads its captured values from r10: not through its own code word, a closure dispatcher or another
/// function, not as the environment of a direct, rt_tail_guard or back-edge transfer (spilled to the frame or merged by
/// cmov included), and a same-unit static record names a function the dump defines (xav-sclo-err).
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_46() {
  return std::vector<AlVal>{
    al_cons("air-mir-neg-w87-sclo-codeword-call", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w87c_1",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_1"),
            al_list(int64_t{15}, int64_t{7}, "xclo_lam_t_8701"),
            al_list(int64_t{11}, int64_t{7}, int64_t{4}),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw87x"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_8701",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_8701"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w87-sclo-callclo", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w87c_2",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_2"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{15}, int64_t{7}, "xclo_lam_f3_8702"),
            al_list(int64_t{11}, int64_t{7}, int64_t{4}),
            al_list(int64_t{4}, int64_t{6}, int64_t{0}),
            al_list(int64_t{4}, int64_t{2}, int64_t{0}),
            al_list(int64_t{9}, "rt_call_clo"),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_8702",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_8702"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w87-sclo-pass-value", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w87c_3",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_3"),
            al_list(int64_t{15}, int64_t{7}, "xclo_lam_t_8703"),
            al_list(int64_t{11}, int64_t{7}, int64_t{4}),
            al_list(int64_t{7}, "xfn_w87c_3b")
          )
        ),
        al_list(
          "xfn_w87c_3b",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_3b"),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw87x"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_8703",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_8703"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w87-sclo-direct-env", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w87c_4",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_4"),
            al_list(int64_t{15}, int64_t{10}, "xclo_w87c_4"),
            al_list(int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{14}, int64_t{11}, int64_t{10}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87x"),
            al_list(int64_t{7}, "xfn_lam_8704"),
            al_list(int64_t{0}, ".Lw87x"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_8704",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_8704"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w87-sclo-back-edge", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w87c_5",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_5"),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw87x"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_8705",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_8705"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{10}, int64_t{0}, int64_t{0}),
            al_list(int64_t{5}, "e", ".Lw87q"),
            al_list(int64_t{15}, int64_t{10}, "xclo_w87c_5"),
            al_list(int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{14}, int64_t{11}, int64_t{10}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87q"),
            al_list(int64_t{7}, "xfn_lam_8705"),
            al_list(int64_t{0}, ".Lw87q"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w87-sclo-tailguard-entry", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w87c_6",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_6"),
            al_list(int64_t{15}, int64_t{10}, "xclo_w87c_6"),
            al_list(int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{14}, int64_t{11}, int64_t{10}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87x"),
            al_list(int64_t{15}, int64_t{11}, "xfn_lam_8706"),
            al_list(int64_t{4}, int64_t{0}, int64_t{1}),
            al_list(int64_t{7}, "rt_tail_guard"),
            al_list(int64_t{0}, ".Lw87x"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_8706",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_8706"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w87-sclo-spill-env", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w87c_7",
          int64_t{1},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_7"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{1}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{15}, int64_t{7}, "xclo_w87c_7"),
            al_list(int64_t{11}, int64_t{7}, int64_t{4}),
            al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
            al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
            al_list(int64_t{14}, int64_t{11}, int64_t{10}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87x"),
            al_list(int64_t{9}, "xfn_lam_8707"),
            al_list(int64_t{0}, ".Lw87x"),
            al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_8707",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_8707"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w87-sclo-cmov-env", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w87c_8",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_8"),
            al_list(int64_t{15}, int64_t{6}, "xclo_w87c_8"),
            al_list(int64_t{11}, int64_t{6}, int64_t{4}),
            al_list(int64_t{10}, int64_t{1}, int64_t{0}),
            al_list(int64_t{76}, "e", int64_t{7}, int64_t{6}),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{7}, "xfn_lam_8708"),
            al_list(int64_t{0}, ".Lw87x"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_8708",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_8708"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-w87-sclo-undefined",
      "xfn_w87c_9",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_w87c_9"),
      al_list(int64_t{15}, int64_t{7}, "xclo_lam_t_8709"),
      al_list(int64_t{11}, int64_t{7}, int64_t{4}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw87x"),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ".Lw87x"),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-w87-sclo-toplevel-reader", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w87c_10",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_10"),
            al_list(int64_t{15}, int64_t{7}, "xclo_w87c_10r"),
            al_list(int64_t{11}, int64_t{7}, int64_t{4}),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw87x"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_w87c_10r",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_10r"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_w87c_10p",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_10p"),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87y"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{7}, "xfn_w87c_10r"),
            al_list(int64_t{0}, ".Lw87y"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w87-sclo-objpfx-lambda", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w87c_11",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_11"),
            al_list(int64_t{15}, int64_t{7}, "o5a1_xclo_lam_f2_8711"),
            al_list(int64_t{11}, int64_t{7}, int64_t{4}),
            al_list(int64_t{7}, "xfn_w87c_3b")
          )
        ),
        al_list(
          "xfn_w87c_3b",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_3b"),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw87x"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-w87-sclo-forwarding-reader", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_w87c_12",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_w87c_12"),
            al_list(int64_t{15}, int64_t{7}, "xclo_lam_t_8712"),
            al_list(int64_t{11}, int64_t{7}, int64_t{4}),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw87x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, ".Lw87x"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_lam_8712",
          int64_t{0},
          int64_t{80},
          true,
          al_list(al_list(int64_t{0}, "xfn_lam_8712"), al_list(int64_t{7}, "xfn_lam_8713"))
        ),
        al_list(
          "xfn_lam_8713",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_8713"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
  };
}

/// Negative MIR tests 986..997 (R85 / R85b / R85c / R85d): cross-unit exported entries (`xfn:*`), XAO top-level entries
/// (`xfn_xa_top_*`), and bare whole-program top-level functions (`xfn_*` outside `xfn_lam_*`) may never read r10 on
/// entry even when grounded locally; mid-function `xfn_*`/`xfn:*` label definitions are forbidden; Tier A `lea-rip`
/// refuses undefined non-exported code labels; and every `<pfx>xclo_lam_*` static closure record is unit-private.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_47() {
  return std::vector<AlVal>{
    al_cons("air-mir-neg-r85-ext-xfn-colon-reader", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn:r85g1",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn:r85g1"),
            al_list(int64_t{15}, int64_t{11}, "xfn:r85e1"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn:r85e1",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn:r85e1"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-r85-ext-xfn-colon-fwd", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn:r85g2",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn:r85g2"),
            al_list(int64_t{15}, int64_t{11}, "xfn:r85e2"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn:r85e2",
          int64_t{0},
          int64_t{80},
          true,
          al_list(al_list(int64_t{0}, "xfn:r85e2"), al_list(int64_t{7}, "xfn_lam_8502"))
        ),
        al_list(
          "xfn_lam_8502",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_8502"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-r85b-lrip-bare-xfn",
      "xfn_r85b1",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r85b1"),
      al_list(int64_t{4}, int64_t{10}, int64_t{42}),
      al_list(int64_t{15}, int64_t{11}, "xfn_evil"),
      al_list(int64_t{60}, int64_t{11})
    ),
    xav_amir_neg(
      "air-mir-neg-r85b-lrip-lam",
      "xfn_r85b2",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r85b2"),
      al_list(int64_t{4}, int64_t{10}, int64_t{42}),
      al_list(int64_t{15}, int64_t{11}, "xfn_lam_77"),
      al_list(int64_t{60}, int64_t{11})
    ),
    xav_amir_neg(
      "air-mir-neg-r85b-lrip-pfxlam",
      "xfn_r85b3",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r85b3"),
      al_list(int64_t{4}, int64_t{10}, int64_t{42}),
      al_list(int64_t{15}, int64_t{11}, "o5a1_xfn_lam_77"),
      al_list(int64_t{60}, int64_t{11})
    ),
    xav_amir_neg(
      "air-mir-neg-r85b-lrip-dash-pfx",
      "xfn_r85b4",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r85b4"),
      al_list(int64_t{4}, int64_t{10}, int64_t{42}),
      al_list(int64_t{15}, int64_t{11}, "o-5_xfn:evil"),
      al_list(int64_t{60}, int64_t{11})
    ),
    xav_amir_neg(
      "air-mir-neg-r85b-sclo-pfxlam-noncanon",
      "xfn_r85b5",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r85b5"),
      al_list(int64_t{15}, int64_t{0}, "o5a1_xclo_lam_foo"),
      al_list(int64_t{11}, int64_t{0}, int64_t{4}),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-r85c-mid-xfn-colon-lbl", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn:r85cg",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn:r85cg"),
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lr85x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{0}, "xfn:mid"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{0}, ".Lr85x"),
            al_list(int64_t{21})
          )
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-r85c-mid-xfn-pfx-lbl",
      "xfn_r85c2",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r85c2"),
      al_list(int64_t{0}, "o5a1_xfn_mid"),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-r85c-xaotop-reader", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_r85c3",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r85c3"),
            al_list(int64_t{15}, int64_t{11}, "xfn_xa_top_o9c3_"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_xa_top_o9c3_",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_xa_top_o9c3_"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-r85d-wp-top-reader", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_r85d1",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r85d1"),
            al_list(int64_t{15}, int64_t{11}, "xfn_r85d1e"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_r85d1e",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r85d1e"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-neg-r85d-wp-top-fwd", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_r85d2",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_r85d2"),
            al_list(int64_t{15}, int64_t{11}, "xfn_r85d2e"),
            al_list(int64_t{21})
          )
        ),
        al_list(
          "xfn_r85d2e",
          int64_t{0},
          int64_t{80},
          true,
          al_list(al_list(int64_t{0}, "xfn_r85d2e"), al_list(int64_t{7}, "xfn_lam_85d2"))
        ),
        al_list(
          "xfn_lam_85d2",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_lam_85d2"),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21})
          )
        )
      )
    )),
  };
}

/// W9-3 negative case `name`: a framed function `fname` that allocates a heap closure for `code` with `nenv` captured
/// slots (rt_alloc_clo), guards it, makes it the environment r10 (rdi no longer the code address) and then runs
/// `tail` (the transfer under test, from instruction 15), plus the extra function entries `more`.
// local
[[nodiscard]] std::vector<AlVal> xav_w93_heap(std::string name, std::string fname, std::string code, int64_t nenv, std::vector<AlVal> tail, std::vector<AlVal> more) {
  return al_cons(name, al_list(
    al_sym("xa-air-mir-dump"),
    "neg",
    nullptr,
    nullptr,
    al_cons(al_list(
      fname,
      int64_t{0},
      int64_t{80},
      true,
      al_append(al_list(
        al_list(int64_t{0}, fname),
        al_list(int64_t{18}, int64_t{5}),
        al_list(int64_t{1}, int64_t{5}, int64_t{4}),
        al_list(int64_t{20}, int64_t{0}),
        al_list(int64_t{12}, int64_t{4}, int64_t{8}),
        al_list(int64_t{15}, int64_t{7}, code),
        al_list(int64_t{4}, int64_t{6}, int64_t{8}),
        al_list(int64_t{4}, int64_t{2}, nenv),
        al_list(int64_t{4}, int64_t{1}, int64_t{7}),
        al_list(int64_t{9}, "rt_alloc_clo"),
        al_list(int64_t{14}, int64_t{11}, int64_t{0}, int64_t{-4}),
        al_list(int64_t{13}, int64_t{11}, int64_t{7}),
        al_list(int64_t{5}, "ne", ".Lw93x"),
        al_list(int64_t{1}, int64_t{10}, int64_t{0}),
        al_list(int64_t{4}, int64_t{7}, int64_t{8})
      ), al_append(tail, al_list(
        al_list(int64_t{0}, ".Lw93x"),
        al_list(int64_t{1}, int64_t{4}, int64_t{5}),
        al_list(int64_t{19}, int64_t{5}),
        al_list(int64_t{21})
      )))
    ), more)
  ));
}

/// W9-3 fixture: the unframed function entry `fname` whose body is `insts` after its entry label.
// local
[[nodiscard]] std::vector<AlVal> xav_w93_fn(std::string fname, std::vector<AlVal> insts) {
  return std::vector<AlVal>{
    fname,
    int64_t{0},
    int64_t{80},
    true,
    al_cons(al_list(int64_t{0}, fname), insts),
  };
}

/// W9-3 closure body `fname` that copies its environment r10 into rsi (as compiled lambdas do), loads its first
/// captured slot as a closure, calls it after an arity-`k` guard and dereferences the call result: rsi is an argument
/// of that call (and the result may be the environment) only when `k` is at least 2 (xav-amir-clo-arity-mask).
// local
[[nodiscard]] std::vector<AlVal> xav_w93_clo_reader(std::string fname, int64_t k) {
  return xav_w93_fn(
    fname,
    std::vector<AlVal>{
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{1}, int64_t{6}, int64_t{10}),
      al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
      al_list(int64_t{14}, int64_t{11}, int64_t{0}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lw93q"),
      al_list(int64_t{2}, int64_t{11}, int64_t{0}, int64_t{12}),
      al_list(int64_t{10}, int64_t{11}, k),
      al_list(int64_t{5}, "ne", ".Lw93q"),
      al_list(int64_t{1}, int64_t{10}, int64_t{0}),
      al_list(int64_t{1}, int64_t{7}, int64_t{0}),
      al_list(int64_t{2}, int64_t{11}, int64_t{0}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{0}, ".Lw93q"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
    }
  );
}

/// Negative suite group 48 (W9-3): a closure body that reads r10 on entry is entered only through the code word of its
/// own closure (or by itself with its unmodified entry r10): another function's guarded heap closure, a static record
/// laundered through a call return or the heap, and a jump back with another closure are refused.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_48() {
  return std::vector<AlVal>{
    xav_w93_heap(
      "air-mir-neg-w93-heap-other-direct-jmp",
      "xfn_w93c_1",
      "xfn_lam_9301o",
      int64_t{0},
      std::vector<AlVal>{
        al_list(int64_t{1}, int64_t{4}, int64_t{5}),
        al_list(int64_t{19}, int64_t{5}),
        al_list(int64_t{7}, "xfn_lam_9301"),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9301o",
          std::vector<AlVal>{al_list(int64_t{4}, int64_t{0}, int64_t{7}), al_list(int64_t{21})}
        ),
        xav_w93_fn(
          "xfn_lam_9301",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-heap-other-direct-call",
      "xfn_w93c_2",
      "xfn_lam_9302o",
      int64_t{0},
      std::vector<AlVal>{al_list(int64_t{9}, "xfn_lam_9302")},
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9302o",
          std::vector<AlVal>{al_list(int64_t{4}, int64_t{0}, int64_t{7}), al_list(int64_t{21})}
        ),
        xav_w93_fn(
          "xfn_lam_9302",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-heap-other-tailguard-entry",
      "xfn_w93c_3",
      "xfn_lam_9303o",
      int64_t{0},
      std::vector<AlVal>{
        al_list(int64_t{1}, int64_t{4}, int64_t{5}),
        al_list(int64_t{19}, int64_t{5}),
        al_list(int64_t{15}, int64_t{11}, "xfn_lam_9303"),
        al_list(int64_t{4}, int64_t{0}, int64_t{1}),
        al_list(int64_t{7}, "rt_tail_guard"),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9303o",
          std::vector<AlVal>{al_list(int64_t{4}, int64_t{0}, int64_t{7}), al_list(int64_t{21})}
        ),
        xav_w93_fn(
          "xfn_lam_9303",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-heap-other-callr-entry",
      "xfn_w93c_4",
      "xfn_lam_9304o",
      int64_t{0},
      std::vector<AlVal>{
        al_list(int64_t{15}, int64_t{11}, "xfn_lam_9304"),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9304o",
          std::vector<AlVal>{al_list(int64_t{4}, int64_t{0}, int64_t{7}), al_list(int64_t{21})}
        ),
        xav_w93_fn(
          "xfn_lam_9304",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-heap-other-jcc",
      "xfn_w93c_5",
      "xfn_lam_9305o",
      int64_t{0},
      std::vector<AlVal>{
        al_list(int64_t{1}, int64_t{4}, int64_t{5}),
        al_list(int64_t{19}, int64_t{5}),
        al_list(int64_t{10}, int64_t{7}, int64_t{0}),
        al_list(int64_t{5}, "e", "xfn_lam_9305"),
        al_list(int64_t{21}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9305o",
          std::vector<AlVal>{al_list(int64_t{4}, int64_t{0}, int64_t{7}), al_list(int64_t{21})}
        ),
        xav_w93_fn(
          "xfn_lam_9305",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    al_cons("air-mir-neg-w93-param-direct-jmp", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        xav_w93_fn(
          "xfn_w93c_6",
          std::vector<AlVal>{
            al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw93x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{7}),
            al_list(int64_t{7}, "xfn_lam_9306"),
            al_list(int64_t{0}, ".Lw93x"),
            al_list(int64_t{21}),
          }
        ),
        xav_w93_fn(
          "xfn_lam_9306",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        )
      )
    )),
    al_cons("air-mir-neg-w93-launder-call-return", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        xav_w93_fn(
          "xfn_w93c_7",
          std::vector<AlVal>{
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{9}, "xfn_w93c_7r"),
            al_list(int64_t{14}, int64_t{11}, int64_t{0}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw93x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{0}),
            al_list(int64_t{9}, "xfn_lam_9307"),
            al_list(int64_t{0}, ".Lw93x"),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
          }
        ),
        xav_w93_fn(
          "xfn_w93c_7r",
          std::vector<AlVal>{
            al_list(int64_t{15}, int64_t{0}, "xclo_w93c_7r"),
            al_list(int64_t{11}, int64_t{0}, int64_t{4}),
            al_list(int64_t{21}),
          }
        ),
        xav_w93_fn(
          "xfn_lam_9307",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        )
      )
    )),
    al_cons("air-mir-neg-w93-launder-heap-store", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        xav_w93_fn(
          "xfn_w93c_8",
          std::vector<AlVal>{
            al_list(int64_t{15}, int64_t{0}, "xclo_w93c_8"),
            al_list(int64_t{11}, int64_t{0}, int64_t{4}),
            al_list(int64_t{3}, int64_t{7}, int64_t{7}, int64_t{0}),
            al_list(int64_t{2}, int64_t{1}, int64_t{7}, int64_t{7}),
            al_list(int64_t{14}, int64_t{11}, int64_t{1}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw93x"),
            al_list(int64_t{1}, int64_t{10}, int64_t{1}),
            al_list(int64_t{7}, "xfn_lam_9308"),
            al_list(int64_t{0}, ".Lw93x"),
            al_list(int64_t{21}),
          }
        ),
        xav_w93_fn(
          "xfn_lam_9308",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        )
      )
    )),
    al_cons("air-mir-neg-w93-back-edge-other-closure", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        xav_w93_fn(
          "xfn_lam_9309",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw93q"),
            al_list(int64_t{1}, int64_t{10}, int64_t{6}),
            al_list(int64_t{7}, "xfn_lam_9309"),
            al_list(int64_t{0}, ".Lw93q"),
            al_list(int64_t{21}),
          }
        )
      )
    )),
    al_cons("air-mir-neg-w93-self-call-other-closure", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        xav_w93_fn(
          "xfn_lam_9310",
          std::vector<AlVal>{
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw93q"),
            al_list(int64_t{1}, int64_t{10}, int64_t{6}),
            al_list(int64_t{9}, "xfn_lam_9310"),
            al_list(int64_t{0}, ".Lw93q"),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
          }
        )
      )
    )),
    al_cons("air-mir-neg-w93-self-tailguard-other-closure", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        xav_w93_fn(
          "xfn_lam_9311",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
            al_list(int64_t{13}, int64_t{11}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw93q"),
            al_list(int64_t{1}, int64_t{10}, int64_t{6}),
            al_list(int64_t{15}, int64_t{11}, "xfn_lam_9311"),
            al_list(int64_t{4}, int64_t{0}, int64_t{1}),
            al_list(int64_t{7}, "rt_tail_guard"),
            al_list(int64_t{0}, ".Lw93q"),
            al_list(int64_t{21}),
          }
        )
      )
    )),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-short",
      "xfn_w93c_12",
      "xfn_lam_9312",
      int64_t{1},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9312",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{44}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-zero",
      "xfn_w93c_13",
      "xfn_lam_9313",
      int64_t{0},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9313",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    al_cons("air-mir-neg-w93-alloc-nonconst-nenv", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        xav_w93_fn(
          "xfn_w93c_14",
          std::vector<AlVal>{
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{15}, int64_t{7}, "xfn_lam_9314"),
            al_list(int64_t{1}, int64_t{2}, int64_t{6}),
            al_list(int64_t{4}, int64_t{6}, int64_t{8}),
            al_list(int64_t{4}, int64_t{1}, int64_t{7}),
            al_list(int64_t{9}, "rt_alloc_clo"),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
          }
        ),
        xav_w93_fn(
          "xfn_lam_9314",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        )
      )
    )),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-indexed-env",
      "xfn_w93c_15",
      "xfn_lam_9315",
      int64_t{8},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9315",
          std::vector<AlVal>{
            al_list(int64_t{4}, int64_t{1}, int64_t{0}),
            al_list(int64_t{44}, int64_t{0}, int64_t{10}, int64_t{1}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-env-escape",
      "xfn_w93c_16",
      "xfn_lam_9316",
      int64_t{8},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9316",
          std::vector<AlVal>{
            al_list(int64_t{3}, int64_t{7}, int64_t{7}, int64_t{10}),
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-env-launder-call",
      "xfn_w93c_17",
      "xfn_lam_9317",
      int64_t{8},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9317",
          std::vector<AlVal>{
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{1}, int64_t{7}, int64_t{10}),
            al_list(int64_t{9}, "xfn_w93c_17i"),
            al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{44}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
          }
        ),
        xav_w93_fn(
          "xfn_w93c_17i",
          std::vector<AlVal>{al_list(int64_t{1}, int64_t{0}, int64_t{7}), al_list(int64_t{21})}
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-derived-offset",
      "xfn_w93c_18",
      "xfn_lam_9318",
      int64_t{1},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9318",
          std::vector<AlVal>{
            al_list(int64_t{14}, int64_t{0}, int64_t{10}, int64_t{8}),
            al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{36}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-copy-read",
      "xfn_w93c_19",
      "xfn_lam_9319",
      int64_t{2},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9319",
          std::vector<AlVal>{
            al_list(int64_t{1}, int64_t{1}, int64_t{10}),
            al_list(int64_t{2}, int64_t{0}, int64_t{1}, int64_t{52}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-loop-pointer",
      "xfn_w93c_20",
      "xfn_lam_9320",
      int64_t{8},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9320",
          std::vector<AlVal>{
            al_list(int64_t{14}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{0}, ".Lw93l"),
            al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{0}),
            al_list(int64_t{11}, int64_t{0}, int64_t{8}),
            al_list(int64_t{10}, int64_t{1}, int64_t{7}),
            al_list(int64_t{5}, "ne", ".Lw93l"),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-undefined",
      "xfn_w93c_21",
      "xfn_lam_9321",
      int64_t{8},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      {}
    ),
    al_cons("air-mir-neg-w93-alloc-tail-short", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        xav_w93_fn(
          "xfn_w93c_22",
          std::vector<AlVal>{
            al_list(int64_t{15}, int64_t{7}, "xfn_lam_9322"),
            al_list(int64_t{4}, int64_t{6}, int64_t{8}),
            al_list(int64_t{4}, int64_t{2}, int64_t{0}),
            al_list(int64_t{4}, int64_t{1}, int64_t{7}),
            al_list(int64_t{7}, "rt_alloc_clo"),
          }
        ),
        xav_w93_fn(
          "xfn_lam_9322",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{36}),
            al_list(int64_t{21}),
          }
        )
      )
    )),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-env-closure-arg",
      "xfn_w93c_23",
      "xfn_lam_9323",
      int64_t{8},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{xav_w93_clo_reader("xfn_lam_9323", int64_t{2})}
    ),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-env-self-store",
      "xfn_w93c_24",
      "xfn_lam_9324",
      int64_t{1},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9324",
          std::vector<AlVal>{
            al_list(int64_t{3}, int64_t{10}, int64_t{36}, int64_t{10}),
            al_list(int64_t{2}, int64_t{1}, int64_t{10}, int64_t{36}),
            al_list(int64_t{2}, int64_t{0}, int64_t{1}, int64_t{44}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    xav_w93_heap(
      "air-mir-neg-w93-alloc-env-copy-self-store",
      "xfn_w93c_25",
      "xfn_lam_9325",
      int64_t{1},
      std::vector<AlVal>{
        al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9325",
          std::vector<AlVal>{
            al_list(int64_t{1}, int64_t{0}, int64_t{10}),
            al_list(int64_t{3}, int64_t{0}, int64_t{36}, int64_t{0}),
            al_list(int64_t{2}, int64_t{1}, int64_t{10}, int64_t{36}),
            al_list(int64_t{2}, int64_t{0}, int64_t{1}, int64_t{44}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
    al_cons("air-mir-neg-w93-alloc-arity-short", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        xav_w93_fn(
          "xfn_w93c_26",
          std::vector<AlVal>{
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{15}, int64_t{7}, "xfn_lam_9326"),
            al_list(int64_t{4}, int64_t{6}, int64_t{1}),
            al_list(int64_t{4}, int64_t{2}, int64_t{0}),
            al_list(int64_t{4}, int64_t{1}, int64_t{7}),
            al_list(int64_t{9}, "rt_alloc_clo"),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
          }
        ),
        xav_w93_fn(
          "xfn_lam_9326",
          std::vector<AlVal>{al_list(int64_t{1}, int64_t{0}, int64_t{6}), al_list(int64_t{21})}
        )
      )
    )),
    al_cons("air-mir-neg-w93-alloc-arity-nonconst", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        xav_w93_fn(
          "xfn_w93c_27",
          std::vector<AlVal>{
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{15}, int64_t{7}, "xfn_lam_9327"),
            al_list(int64_t{1}, int64_t{6}, int64_t{2}),
            al_list(int64_t{4}, int64_t{2}, int64_t{0}),
            al_list(int64_t{4}, int64_t{1}, int64_t{7}),
            al_list(int64_t{9}, "rt_alloc_clo"),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
          }
        ),
        xav_w93_fn(
          "xfn_lam_9327",
          std::vector<AlVal>{al_list(int64_t{1}, int64_t{0}, int64_t{7}), al_list(int64_t{21})}
        )
      )
    )),
    xav_w93_heap(
      "air-mir-neg-w93-head-only-reader-callr-entry",
      "xfn_w93c_28",
      "xfn_lam_9328o",
      int64_t{0},
      std::vector<AlVal>{
        al_list(int64_t{15}, int64_t{11}, "xfn_lam_9328"),
        al_list(int64_t{59}, int64_t{11}),
      },
      std::vector<AlVal>{
        xav_w93_fn(
          "xfn_lam_9328o",
          std::vector<AlVal>{al_list(int64_t{4}, int64_t{0}, int64_t{7}), al_list(int64_t{21})}
        ),
        xav_w93_fn(
          "xfn_lam_9328",
          std::vector<AlVal>{
            al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{4}),
            al_list(int64_t{21}),
          }
        ),
      }
    ),
  };
}

/// Negative suite group 49 (R86), cases 1014..1020: a fixnum guard right after spilling the tested register,
/// `(3 5 off tr) (13 tr 7) (5|6 ..)`, proves only that spill slot (xav-fx-guard-slot) and only on the ZF=1 edge; a
/// spilled nil (`'nfx`) left unproven reloads as a pointer, so `sub 8` forges a raw word, and a raw spill stays raw.
/// A zero-extended setcc, `(140 cc r) (141 r) (5|6 ..)`, proves r = 0 only on the edge where cc is false
/// (xav-zero-guard-shape).
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_49() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-r86-fx-guard-spill-other-reg",
      "xfn_r86n1",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_r86n1"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{1}),
      al_list(int64_t{13}, int64_t{2}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r86-fx-guard-spill-other-slot",
      "xfn_r86n2",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_r86n2"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-64}, int64_t{1}),
      al_list(int64_t{1}, int64_t{2}, int64_t{7}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{2}),
      al_list(int64_t{13}, int64_t{2}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-64}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r86-fx-guard-spill-raw-slot",
      "xfn_r86n3",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_r86n3"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{1}, int64_t{7}),
      al_list(int64_t{4}, int64_t{11}, int64_t{3}),
      al_list(int64_t{37}, int64_t{1}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{1}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r86-fx-guard-spill-polarity",
      "xfn_r86n4",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_r86n4"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{1}, int64_t{7}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{1}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{1}),
      al_list(int64_t{7}, int64_t{9}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{12}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r86-setcc-zero-polarity",
      "xfn_r86n5",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_r86n5"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{10}, int64_t{7}, int64_t{7}),
      al_list(int64_t{140}, "e", int64_t{6}),
      al_list(int64_t{141}, int64_t{6}),
      al_list(int64_t{5}, "e", int64_t{1}),
      al_list(int64_t{7}, int64_t{9}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r86-setcc-zero-other-reg",
      "xfn_r86n6",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_r86n6"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{10}, int64_t{7}, int64_t{7}),
      al_list(int64_t{140}, "e", int64_t{6}),
      al_list(int64_t{141}, int64_t{2}),
      al_list(int64_t{5}, "e", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r86-setcc-zero-no-movzx",
      "xfn_r86n7",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_r86n7"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{10}, int64_t{7}, int64_t{7}),
      al_list(int64_t{140}, "e", int64_t{6}),
      al_list(int64_t{5}, "e", int64_t{9}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Group 50 of fault-injected MIR negative tests: the SIB vector moves 210 (load) / 211 (store) keep the shape, index,
/// scale and kind rules of the scalar SIB forms, never move a frame, thread-context, code-label or jump-table word into
/// an XMM register, and never store through a frame or thread-context base or index.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_50() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-sibvec-rsp-index",
      "xfn_sibvec_1021",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_sibvec_1021"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(
        int64_t{210},
        int64_t{0},
        int64_t{7},
        int64_t{4},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      ),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-sibvec-st-rsp-index",
      "xfn_sibvec_1022",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_sibvec_1022"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(
        int64_t{211},
        int64_t{7},
        int64_t{4},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1}
      ),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-sibvec-kind",
      "xfn_sibvec_1023",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_sibvec_1023"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(
        int64_t{210},
        int64_t{0},
        int64_t{7},
        int64_t{6},
        int64_t{0},
        int64_t{0},
        int64_t{4}
      ),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-sibvec-scale",
      "xfn_sibvec_1024",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_sibvec_1024"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(
        int64_t{211},
        int64_t{7},
        int64_t{6},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{0}
      ),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-sibvec-arity",
      "xfn_sibvec_1025",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_sibvec_1025"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{210}, int64_t{0}, int64_t{7}, int64_t{6}, int64_t{0}, int64_t{0}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-sibvec-float-kind",
      "xfn_sibvec_1026",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_sibvec_1026"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{211}, int64_t{7}, int64_t{6}, int64_t{0}, int64_t{0}, int64_t{0}, 1.5),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-sibvec-handler-xmm",
      "xfn_sibvec_1027",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_sibvec_1027"),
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
      al_list(
        int64_t{210},
        int64_t{15},
        int64_t{1},
        int64_t{6},
        int64_t{24},
        int64_t{0},
        int64_t{0}
      ),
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
      "air-mir-neg-sibvec-frame-xmm",
      "xfn_sibvec_1028",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_sibvec_1028"),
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
      al_list(
        int64_t{210},
        int64_t{15},
        int64_t{1},
        int64_t{6},
        int64_t{8},
        int64_t{0},
        int64_t{1}
      ),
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
      "air-mir-neg-sibvec-jtbl-xmm",
      "xfn_sibvec_1029",
      int64_t{0},
      true,
      sexp(sexp("xjtbl_1029", "xjta_1029")),
      al_list(int64_t{0}, "xfn_sibvec_1029"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{15}, int64_t{10}, "xjtbl_1029"),
      al_list(
        int64_t{210},
        int64_t{0},
        int64_t{10},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      ),
      al_list(int64_t{80}, int64_t{11}, int64_t{0}),
      al_list(int64_t{4}, int64_t{10}, int64_t{7}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{10}, int64_t{1}, int64_t{1}),
      al_list(int64_t{5}, "ae", "rt_type_err"),
      al_list(int64_t{15}, int64_t{10}, "xjtbl_1029"),
      al_list(int64_t{44}, int64_t{11}, int64_t{10}, int64_t{1}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, "xjta_1029"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-sibvec-frame-base-store",
      "xfn_sibvec_1030",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_sibvec_1030"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{56}),
      al_list(int64_t{1}, int64_t{1}, int64_t{5}),
      al_list(
        int64_t{211},
        int64_t{1},
        int64_t{2},
        int64_t{7},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      ),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-sibvec-frame-index-store",
      "xfn_sibvec_1031",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_sibvec_1031"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{56}),
      al_list(int64_t{1}, int64_t{2}, int64_t{5}),
      al_list(
        int64_t{211},
        int64_t{1},
        int64_t{2},
        int64_t{7},
        int64_t{16},
        int64_t{0},
        int64_t{1}
      ),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-sibvec-tc-store",
      "xfn_sibvec_1032",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_sibvec_1032"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(
        int64_t{211},
        int64_t{2},
        int64_t{1},
        int64_t{7},
        int64_t{0},
        int64_t{3},
        int64_t{3}
      ),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Group 51 of fault-injected MIR negative tests: closure stack-slot spill/reload guards (`st-p`, pre-spill must-equality,
/// and guarded-register spill) never accept forged, aliased, partial-path, post-call, modified-reg, or unscanned slots.
// local
[[nodiscard]] std::vector<AlVal> xav_air_neg_group_51() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-r142-spill-and-guard-forged",
      "xfn_r142_1",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r142_1"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{11}, int64_t{7}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{31}, int64_t{7}, int64_t{7}),
      al_list(int64_t{10}, int64_t{7}, int64_t{4}),
      al_list(int64_t{5}, "ne", ".Lr142x"),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, ".Lr142x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r142-spill-and-guard-overwrite",
      "xfn_r142_2",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r142_2"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{31}, int64_t{7}, int64_t{7}),
      al_list(int64_t{10}, int64_t{7}, int64_t{4}),
      al_list(int64_t{5}, "ne", ".Lr142x"),
      al_list(int64_t{11}, int64_t{6}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{6}),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, ".Lr142x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r142-prespill-alias-clobber",
      "xfn_r142_3",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r142_3"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{14}, int64_t{0}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{3}, int64_t{0}, int64_t{0}, int64_t{6}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lr142x"),
      al_list(int64_t{1}, int64_t{7}, int64_t{6}),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, ".Lr142x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r142-prespill-one-branch",
      "xfn_r142_4",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r142_4"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lr142j"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{0}, ".Lr142j"),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lr142x"),
      al_list(int64_t{1}, int64_t{7}, int64_t{6}),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, ".Lr142x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r142-prespill-after-call",
      "xfn_r142_5",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r142_5"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_car"),
      al_list(int64_t{1}, int64_t{7}, int64_t{0}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lr142x"),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, ".Lr142x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r142-prespill-reg-modified",
      "xfn_r142_6",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r142_6"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{1}, int64_t{7}, int64_t{6}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lr142x"),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, ".Lr142x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r142-guard-spill-unscanned-gc",
      "xfn_r142_7",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_r142_7"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{11}, int64_t{7}),
      al_list(int64_t{5}, "ne", ".Lr142x"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
      al_list(int64_t{59}, int64_t{11}),
      al_list(int64_t{0}, ".Lr142x"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-d4a-in8-raw-root",
      "xfn_d4a_1",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_d4a_1"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{227}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-d4a-rdmsr-raw-root",
      "xfn_d4a_2",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_d4a_2"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{4}, int64_t{2}, int64_t{8}),
      al_list(int64_t{233}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-d4a-rdrand-raw-root",
      "xfn_d4a_3",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_d4a_3"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{235}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-div32-raw-root",
      "xfn_div32_1",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_div32_1"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{163}, int64_t{2}, int64_t{2}),
      al_list(int64_t{238}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-avx2-vinserti128-imm2",
      "xfn_avx2_1",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_avx2_1"),
      al_list(int64_t{257}, int64_t{0}, int64_t{1}, int64_t{2}, int64_t{2}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-avx2-vextracti128-imm2",
      "xfn_avx2_2",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_avx2_2"),
      al_list(int64_t{258}, int64_t{0}, int64_t{1}, int64_t{2}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-avx2-vpsrlq-imm256",
      "xfn_avx2_3",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_avx2_3"),
      al_list(int64_t{253}, int64_t{0}, int64_t{1}, int64_t{256}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-avx2-vmovq-frame-escape",
      "xfn_avx2_4",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_avx2_4"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{259}, int64_t{0}, int64_t{5}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-avx2-vmovq-raw-root",
      "xfn_avx2_5",
      int64_t{1},
      true,
      al_list(int64_t{0}, "xfn_avx2_5"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{260}, int64_t{0}, int64_t{1}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-avx2-op264-oob",
      "xfn_avx2_6",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_avx2_6"),
      al_list(int64_t{266}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-roundsd-imm256",
      "xfn_rnd_imm",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_rnd_imm"),
      al_list(int64_t{262}, int64_t{0}, int64_t{1}, int64_t{256}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-vprolq-imm256",
      "xfn_vprol_imm",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_vprol_imm"),
      al_list(int64_t{265}, int64_t{0}, int64_t{1}, int64_t{256}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r16-op261-r12",
      "xfn_r16_op261",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r16_op261"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{261}, int64_t{12}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-wr-slow-r10-fp",
      "xfn_wr_slow_fp",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_wr_slow_fp"),
      al_list(int64_t{1}, int64_t{10}, int64_t{5}),
      al_list(int64_t{9}, "rt_x64_wr_slow"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-wr-slow-r10-raw-ret",
      "xfn_wr_slow_raw",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_wr_slow_raw"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{9}, "rt_x64_wr_slow"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{10}),
      al_list(int64_t{4}, int64_t{7}, int64_t{16}),
      al_list(int64_t{9}, "rt_alloc"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-wr-slow-r11-dead",
      "xfn_wr_slow_r11",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_wr_slow_r11"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{1}, int64_t{11}, int64_t{7}),
      al_list(int64_t{1}, int64_t{10}, int64_t{7}),
      al_list(int64_t{9}, "rt_x64_wr_slow"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{11}),
      al_list(int64_t{4}, int64_t{7}, int64_t{16}),
      al_list(int64_t{9}, "rt_alloc"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-wr-slow-r10-uninit",
      "xfn_wr_slow_u",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_wr_slow_u"),
      al_list(int64_t{9}, "rt_x64_wr_slow"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21})
    ),
    al_cons("air-neg-vpack-bad-ty", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("a"), al_sym("f64")), sexp(al_sym("b"), al_sym("f64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("a"), al_sym("f64")), sexp(al_sym("b"), al_sym("f64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("v"), sexp(al_sym("v"), al_sym("i64"), int64_t{2})),
            sexp(
              al_sym("v.pack"),
              sexp(al_sym("type"), sexp(al_sym("v"), al_sym("i64"), int64_t{2})),
              al_sym("a"),
              al_sym("b")
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("i"), int64_t{7}))
        )
      )
    )),
    al_cons("air-neg-vpackh-scalar", sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("f"),
        sexp(sexp(al_sym("a"), al_sym("f64")), sexp(al_sym("b"), al_sym("f64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("a"), al_sym("f64")), sexp(al_sym("b"), al_sym("f64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("v"), sexp(al_sym("v"), al_sym("f64"), int64_t{2})),
            sexp(
              al_sym("v.packh"),
              sexp(al_sym("type"), sexp(al_sym("v"), al_sym("f64"), int64_t{2})),
              al_sym("a"),
              al_sym("b")
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("i"), int64_t{7}))
        )
      )
    )),
    xav_amir_neg(
      "air-mir-neg-r17-bt-je",
      "xfn_r17_bt1",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r17_bt1"),
      al_list(int64_t{263}, int64_t{7}, int64_t{6}),
      al_list(int64_t{5}, "e", ".Lb"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lb"),
      al_list(int64_t{4}, int64_t{0}, int64_t{15}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r17-bt-jne",
      "xfn_r17_bt2",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r17_bt2"),
      al_list(int64_t{263}, int64_t{7}, int64_t{6}),
      al_list(int64_t{5}, "ne", ".Lb"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lb"),
      al_list(int64_t{4}, int64_t{0}, int64_t{15}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r17-bt-jl",
      "xfn_r17_bt3",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r17_bt3"),
      al_list(int64_t{263}, int64_t{7}, int64_t{6}),
      al_list(int64_t{5}, "l", ".Lb"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lb"),
      al_list(int64_t{4}, int64_t{0}, int64_t{15}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r17-bt-cmove",
      "xfn_r17_bt4",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r17_bt4"),
      al_list(int64_t{263}, int64_t{7}, int64_t{6}),
      al_list(int64_t{76}, "e", int64_t{0}, int64_t{7}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r17-bt-self-undef",
      "xfn_r17_bt5",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r17_bt5"),
      al_list(int64_t{263}, int64_t{10}, int64_t{10}),
      al_list(int64_t{5}, "b", ".Lb"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lb"),
      al_list(int64_t{4}, int64_t{0}, int64_t{15}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r17-bt-merge",
      "xfn_r17_bt6",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_r17_bt6"),
      al_list(int64_t{263}, int64_t{7}, int64_t{6}),
      al_list(int64_t{5}, "b", ".La"),
      al_list(int64_t{0}, ".La"),
      al_list(int64_t{5}, "e", ".Lx"),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lx"),
      al_list(int64_t{4}, int64_t{0}, int64_t{15}),
      al_list(int64_t{21})
    ),
  };
}

/// A two-function AArch64 MIR dump of the function entries of single-function dumps `d1` and `d2` (xav-a64-dump,
/// xav-a64-w6-catch-fn), verified in that order.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r159b_dump2(std::vector<AlVal> d1, std::vector<AlVal> d2) {
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump"),
    "a64-test",
    nullptr,
    nullptr,
    al_list(al_head(al_nth(int64_t{4}, d1)), al_head(al_nth(int64_t{4}, d2))),
  };
}

/// A thrower `tn` that runs `pre`, then delivers nil to rt_unwind_return, and a catcher `kn` (xav-a64-w6-catch-fn) that
/// calls it and runs `hnd` in its handler: whatever the thrower leaves in a caller-saved register reaches the handler.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r159b_throw(std::string tn, std::vector<AlVal> pre, std::string kn, std::vector<AlVal> hnd) {
  return xav_a64_r159b_dump2(
    xav_a64_dump(
      tn,
      al_append(al_list(
        al_list(al_sym("lbl"), tn),
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31})
      ), al_append(pre, sexp(
        sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
        sexp(al_sym("b"), "rt_unwind_return")
      )))
    ),
    xav_a64_w6_catch_fn(kn, al_list(al_list(al_sym("bl"), tn)), hnd)
  );
}

/// A framed function that calls rt_b_car and then runs `body` before its epilogue.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r159b_call_fn(std::string fname, std::vector<AlVal> body) {
  return xav_a64_dump(
    fname,
    al_append(al_list(
      al_list(al_sym("lbl"), fname),
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
      sexp(al_sym("bl"), "rt_b_car")
    ), al_append(body, sexp(
      sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
      sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      sexp(al_sym("ret"))
    )))
  );
}

/// Negatives (R159b) on dead scratch: every x1..x25 is an unknown-offset pointer at a handler (rt_arena_unwind_to leaves
/// x28 + 61440 in x17, a thrower may leave x28 or its catcher's x29 in x8 and x11..x17), and x16/x17 are after a call (a
/// runtime routine may leave a TC pointer there). A dead x8 or x11..x17 may only be spilled whole to an own stack word,
/// whose reloads (whole, partial, pair or FP/SIMD) and copies stay dead.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r159b_cases() {
  const auto un = "store through unknown-offset frame/TC pointer x";
  const auto es = "forbidden store escaping TC/frame/stack pointer to memory";
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r159b-x17-arena-tc",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159b01",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("sub-i12"), int64_t{17}, int64_t{17}, int64_t{15}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{320}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{496})
        )
      ),
      al_cat("xfn_r159b01@38: ", un, "17")
    ),
    al_list(
      "a64-neg-r159b-twofn-tc-x8",
      true,
      xav_a64_r159b_throw(
        "xfn_r159bt08",
        sexp(sexp(al_sym("mov-rr"), int64_t{8}, int64_t{28})),
        "xfn_r159bk08",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{8}, int64_t{496})
        )
      ),
      al_cat("xfn_r159bk08@37: ", un, "8")
    ),
    al_list(
      "a64-neg-r159b-twofn-tc-x11",
      true,
      xav_a64_r159b_throw(
        "xfn_r159bt11",
        sexp(sexp(al_sym("mov-rr"), int64_t{11}, int64_t{28})),
        "xfn_r159bk11",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{11}, int64_t{320})
        )
      ),
      al_cat("xfn_r159bk11@37: ", un, "11")
    ),
    al_list(
      "a64-neg-r159b-twofn-tc-x12",
      true,
      xav_a64_r159b_throw(
        "xfn_r159bt12",
        sexp(sexp(al_sym("mov-rr"), int64_t{12}, int64_t{28})),
        "xfn_r159bk12",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{12}, int64_t{496})
        )
      ),
      al_cat("xfn_r159bk12@37: ", un, "12")
    ),
    al_list(
      "a64-neg-r159b-twofn-tc-x13",
      true,
      xav_a64_r159b_throw(
        "xfn_r159bt13",
        sexp(sexp(al_sym("mov-rr"), int64_t{13}, int64_t{28})),
        "xfn_r159bk13",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{13}, int64_t{496})
        )
      ),
      al_cat("xfn_r159bk13@37: ", un, "13")
    ),
    al_list(
      "a64-neg-r159b-twofn-tc-x14",
      true,
      xav_a64_r159b_throw(
        "xfn_r159bt14",
        sexp(sexp(al_sym("mov-rr"), int64_t{14}, int64_t{28})),
        "xfn_r159bk14",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{14}, int64_t{496})
        )
      ),
      al_cat("xfn_r159bk14@37: ", un, "14")
    ),
    al_list(
      "a64-neg-r159b-twofn-tc-x15",
      true,
      xav_a64_r159b_throw(
        "xfn_r159bt15",
        sexp(sexp(al_sym("mov-rr"), int64_t{15}, int64_t{28})),
        "xfn_r159bk15",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{15}, int64_t{496})
        )
      ),
      al_cat("xfn_r159bk15@37: ", un, "15")
    ),
    al_list(
      "a64-neg-r159b-twofn-tc-x17",
      true,
      xav_a64_r159b_throw(
        "xfn_r159bt17",
        sexp(sexp(al_sym("mov-rr"), int64_t{17}, int64_t{28})),
        "xfn_r159bk17",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{496})
        )
      ),
      al_cat("xfn_r159bk17@37: ", un, "17")
    ),
    al_list(
      "a64-neg-r159b-twofn-fp-x11",
      true,
      xav_a64_r159b_throw(
        "xfn_r159bt20",
        sexp(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{29}, int64_t{0})),
        "xfn_r159bk20",
        sexp(
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{11}, int64_t{8})
        )
      ),
      al_cat("xfn_r159bk20@37: ", un, "11")
    ),
    al_list(
      "a64-neg-r159b-spill-reload-use",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159b02",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("stur-x"), int64_t{17}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("ldur-x"), int64_t{17}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("sub-i12"), int64_t{17}, int64_t{17}, int64_t{15}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{320})
        )
      ),
      al_cat("xfn_r159b02@40: ", un, "17")
    ),
    al_list(
      "a64-neg-r159b-spill-partial-overwrite",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159b03",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("stur-x"), int64_t{17}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("stur-w"), int64_t{0}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("ldur-x"), int64_t{17}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{0})
        )
      ),
      al_cat("xfn_r159b03@40: ", un, "17")
    ),
    al_list(
      "a64-neg-r159b-spill-merge-reload",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159b17",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("stur-x"), int64_t{17}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("cbz"), int64_t{0}, ".Lm"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lm"),
          sexp(al_sym("ldur-x"), int64_t{17}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{320})
        )
      ),
      al_cat("xfn_r159b17@42: ", un, "17")
    ),
    al_list(
      "a64-neg-r159b-dead-overwritten-link",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159b18",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("ldr-x"), int64_t{11}, int64_t{29}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{11}, int64_t{29}, int64_t{-144})
        )
      ),
      al_cat("xfn_r159b18@37: ", es)
    ),
    al_list(
      "a64-neg-r159b-spill-fp-reload",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159b04",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("stur-x"), int64_t{17}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("ldur-d"), int64_t{0}, int64_t{29}, int64_t{-144})
        )
      ),
      "xfn_r159b04@37: saved frame link escapes into an FP/SIMD register"
    ),
    al_list(
      "a64-neg-r159b-spill-reload-other",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159b05",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("stur-x"), int64_t{11}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("ldur-x"), int64_t{12}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{12}, int64_t{0})
        )
      ),
      al_cat("xfn_r159b05@38: ", un, "12")
    ),
    al_list(
      "a64-neg-r159b-dead-heap-store",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159b06",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(sexp(al_sym("str-x"), int64_t{11}, int64_t{0}, int64_t{0}))
      ),
      al_cat("xfn_r159b06@36: ", es)
    ),
    al_list(
      "a64-neg-r159b-dead-copy-callee-saved",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159b07",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("mov-rr"), int64_t{20}, int64_t{11}),
          sexp(al_sym("stur-x"), int64_t{20}, int64_t{29}, int64_t{-144})
        )
      ),
      al_cat("xfn_r159b07@37: ", es)
    ),
    al_list(
      "a64-neg-r159b-dead-merge-tc",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159b08",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("cbz"), int64_t{0}, ".Lm"),
          sexp(al_sym("mov-rr"), int64_t{11}, int64_t{28}),
          sexp(al_sym("lbl"), ".Lm"),
          sexp(al_sym("stur-x"), int64_t{11}, int64_t{29}, int64_t{-144})
        )
      ),
      al_cat("xfn_r159b08@39: ", es)
    ),
    al_list(
      "a64-neg-r159b-postcall-x17-tc",
      true,
      xav_a64_dump(
        "xfn_r159b09",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159b09"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("sub-i12"), int64_t{17}, int64_t{17}, int64_t{15}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{320}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      al_cat("xfn_r159b09@6: ", un, "17")
    ),
    al_list(
      "a64-neg-r159b-postcall-x16-tc",
      true,
      xav_a64_dump(
        "xfn_r159b10",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159b10"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{16}, int64_t{496}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      al_cat("xfn_r159b10@5: ", un, "16")
    ),
    al_list(
      "a64-neg-r159b-postcall-x17-escape",
      true,
      xav_a64_r159b_call_fn(
        "xfn_r159b11",
        sexp(sexp(al_sym("str-x"), int64_t{17}, int64_t{0}, int64_t{0}))
      ),
      al_cat("xfn_r159b11@5: ", es)
    ),
    al_list(
      "a64-neg-r159b-postcall-pair-spill",
      true,
      xav_a64_r159b_call_fn(
        "xfn_r159b12",
        sexp(sexp(al_sym("stp-off"), int64_t{16}, int64_t{17}, int64_t{31}, int64_t{0}))
      ),
      al_cat("xfn_r159b12@5: ", es)
    ),
  };
}

/// Negatives (R159b) on the receive and deliveries: a handler that tears down its frame and sets up another at a new x29
/// revives no lane (the entry marker names the handler's own frame), and an exact tag-4 constant (a closure no
/// allocation made) may not be delivered to a handler in x0 (rt_unwind_return by branch, conditional branch or call) or
/// in a multi-value lane of an inline catch unwind tail.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r159b_cases_b() {
  const auto fc = "is a forged closure (an exact tag-4 constant)";
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r159b-recv-frame-reset",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159b13",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq"),
          sexp(al_sym("csel"), int64_t{1}, int64_t{1}, int64_t{16}, "gt"),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("bl"), "rt_err_catch_depth"),
          sexp(al_sym("brk"), int64_t{0})
        )
      ),
      "xfn_r159b13@46: forbidden store escaping TC/frame/stack pointer to memory"
    ),
    al_list(
      "a64-neg-r159b-twofn-throw-forged-clo-x0",
      true,
      xav_a64_r159b_dump2(
        xav_a64_w6_catch_fn(
          "xfn_r159bk21",
          sexp(sexp(al_sym("bl"), "xfn_r159bt21")),
          sexp(
            sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
            sexp(al_sym("bl"), "rt_call_clo")
          )
        ),
        xav_a64_dump(
          "xfn_r159bt21",
          sexp(
            sexp(al_sym("lbl"), "xfn_r159bt21"),
            sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
            sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
            sexp(al_sym("movz"), int64_t{0}, int64_t{4}, int64_t{0}),
            sexp(al_sym("movk"), int64_t{0}, int64_t{4096}, int64_t{1}),
            sexp(al_sym("b"), "rt_unwind_return")
          )
        )
      ),
      al_cat("xfn_r159bt21@5: catch-return value x0 ", fc)
    ),
    al_list(
      "a64-neg-r159b-tail-forged-clo-x1",
      true,
      xav_a64_dump(
        "xfn_r159b14",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159b14"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{1}, int64_t{4096}, int64_t{1}),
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
      ),
      "xfn_r159b14@14: catch unwind tail delivers a forged closure (an exact tag-4 constant) in x1"
    ),
    al_list(
      "a64-neg-r159b-deliver-cbz-forged-clo",
      true,
      xav_a64_dump(
        "xfn_r159b15",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159b15"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("cbz"), int64_t{4}, "rt_unwind_return"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      al_cat("xfn_r159b15@5: catch-return value x0 ", fc)
    ),
    al_list(
      "a64-neg-r159b-deliver-bl-forged-clo",
      true,
      xav_a64_dump(
        "xfn_r159b16",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159b16"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("bl"), "rt_unwind_return"),
          sexp(al_sym("brk"), int64_t{0})
        )
      ),
      al_cat("xfn_r159b16@5: catch-return value x0 ", fc)
    ),
  };
}

/// Positives (R159b): the compiled call staging that saves and restores a dead x11 around a TC extra-argument store after
/// a handler joins (through x29 and through a computed stack pointer), the save and restore of a dead x16 around a
/// large-offset frame store after a call, and a copy of a dead scratch register spilled and reloaded.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r159b_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-pos-r159b-staging-save-x11",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159bp1",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("stur-x"), int64_t{11}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("ldur-x"), int64_t{11}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("str-x"), int64_t{11}, int64_t{28}, int64_t{512}),
          sexp(al_sym("ldur-x"), int64_t{11}, int64_t{29}, int64_t{-144})
        )
      )
    ),
    al_list(
      "a64-pos-r159b-staging-save-x11-sp",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159bp2",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("sub-i"), int64_t{17}, int64_t{29}, int64_t{144}),
          sexp(al_sym("str-x"), int64_t{11}, int64_t{17}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{28}, int64_t{512}),
          sexp(al_sym("sub-i"), int64_t{11}, int64_t{29}, int64_t{144}),
          sexp(al_sym("ldr-x"), int64_t{11}, int64_t{11}, int64_t{0})
        )
      )
    ),
    al_list(
      "a64-pos-r159b-large-off-save-x16",
      true,
      xav_a64_r159b_call_fn(
        "xfn_r159bp3",
        sexp(
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("ldur-x"), int64_t{17}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{0}),
          sexp(al_sym("sub-i"), int64_t{16}, int64_t{29}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{0}),
          sexp(al_sym("sub-i"), int64_t{16}, int64_t{29}, int64_t{32}),
          sexp(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16})
        )
      )
    ),
    al_list(
      "a64-pos-r159b-dead-copy-spill",
      true,
      xav_a64_w6_catch_fn(
        "xfn_r159bp4",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        sexp(
          sexp(al_sym("mov-rr"), int64_t{12}, int64_t{11}),
          sexp(al_sym("stur-x"), int64_t{12}, int64_t{29}, int64_t{-144}),
          sexp(al_sym("ldur-x"), int64_t{12}, int64_t{29}, int64_t{-144})
        )
      )
    ),
  };
}

/// A framed function with 32 bytes of locals that runs `body` before its epilogue (no call).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r159c_fn(std::string fname, std::vector<AlVal> body) {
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

/// Negatives (R159c) on sp bounces: a dead scratch spill (stack-word bit 4) or a static label address spill (bit 2)
/// keeps its mark when sp rises over it and falls back (add-i / add-i12 / add-ext / ldp-post / mov sp, x29 / a call /
/// the unwinder), so the reload is still an unknown-offset pointer, a refused FP/SIMD reload or a static address, and a
/// stale reload below sp never regains the dead-spill permission.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r159c_cases() {
  const auto uw = "read of unwritten stack bytes";
  const auto bnc = sexp(
    sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
    sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16})
  );
  const auto esc = sexp(
    sexp(al_sym("sub-i12"), int64_t{17}, int64_t{17}, int64_t{15}),
    sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{320}),
    sexp(al_sym("str-x"), int64_t{0}, int64_t{17}, int64_t{496})
  );
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r159c-postcall-x17-bounce",
      nullptr,
      xav_a64_r159b_call_fn(
        "xfn_r159c01",
        al_append(sexp(sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0})), al_append(bnc, al_cons(sexp(al_sym("ldr-x"), int64_t{17}, int64_t{31}, int64_t{0}), esc)))
      ),
      al_cat("xfn_r159c01@8: ", uw)
    ),
    al_list(
      "a64-neg-r159c-handler-x17-bounce",
      nullptr,
      xav_a64_w6_catch_fn(
        "xfn_r159c02",
        sexp(sexp(al_sym("bl"), "rt_b_car")),
        al_append(sexp(sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0})), al_append(bnc, al_cons(sexp(al_sym("ldr-x"), int64_t{17}, int64_t{31}, int64_t{0}), esc)))
      ),
      al_cat("xfn_r159c02@39: ", uw)
    ),
    al_list(
      "a64-neg-r159c-twofn-fp-x11-bounce",
      nullptr,
      xav_a64_r159b_throw(
        "xfn_r159ct03",
        sexp(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{29}, int64_t{0})),
        "xfn_r159bk03",
        al_append(sexp(sexp(al_sym("str-x"), int64_t{11}, int64_t{31}, int64_t{0})), al_append(bnc, sexp(
          sexp(al_sym("ldr-x"), int64_t{11}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{11}, int64_t{8})
        )))
      ),
      al_cat("xfn_r159bk03@39: ", uw)
    ),
    al_list(
      "a64-neg-r159c-bounce-fp-reload",
      nullptr,
      xav_a64_r159b_call_fn(
        "xfn_r159c04",
        al_append(sexp(sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0})), al_append(bnc, sexp(
          sexp(al_sym("ldr-d"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("fmov-xd"), int64_t{1}, int64_t{0}),
          sexp(al_sym("sub-i12"), int64_t{1}, int64_t{1}, int64_t{15}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{1}, int64_t{320})
        )))
      ),
      al_cat("xfn_r159c04@8: ", uw)
    ),
    al_list(
      "a64-neg-r159c-label-spill-bounce",
      nullptr,
      xav_a64_r159c_fn(
        "xfn_r159c05",
        al_append(sexp(
          sexp(al_sym("adr-lbl"), int64_t{1}, "xfn_r159c05"),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{0})
        ), al_append(bnc, sexp(
          sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{1}, int64_t{0})
        )))
      ),
      al_cat("xfn_r159c05@8: ", uw)
    ),
    al_list(
      "a64-neg-r159c-ldp-post-bounce",
      nullptr,
      xav_a64_r159b_call_fn(
        "xfn_r159c06",
        al_append(sexp(
          sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0}),
          sexp(al_sym("ldp-post"), int64_t{1}, int64_t{2}, int64_t{31}, int64_t{2}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{17}, int64_t{31}, int64_t{0})
        ), esc)
      ),
      al_cat("xfn_r159c06@6: ", uw)
    ),
    al_list(
      "a64-neg-r159c-mov-sp-fp-bounce",
      nullptr,
      xav_a64_r159b_call_fn(
        "xfn_r159c07",
        al_append(sexp(
          sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("ldr-x"), int64_t{17}, int64_t{31}, int64_t{0})
        ), esc)
      ),
      al_cat("xfn_r159c07@8: ", uw)
    ),
    al_list(
      "a64-neg-r159c-bounce-return-x0",
      nullptr,
      xav_a64_r159b_call_fn(
        "xfn_r159c08",
        al_append(sexp(sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0})), al_append(bnc, sexp(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{0}))))
      ),
      al_cat("xfn_r159c08@8: ", uw)
    ),
    al_list(
      "a64-neg-r159c-add-i12-bounce",
      nullptr,
      xav_a64_dump(
        "xfn_r159c09",
        al_append(sexp(
          sexp(al_sym("lbl"), "xfn_r159c09"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i12"), int64_t{31}, int64_t{31}, int64_t{1}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i12"), int64_t{31}, int64_t{31}, int64_t{1}),
          sexp(al_sym("sub-i12"), int64_t{31}, int64_t{31}, int64_t{1}),
          sexp(al_sym("ldr-x"), int64_t{17}, int64_t{31}, int64_t{0})
        ), al_append(esc, sexp(
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )))
      ),
      al_cat("xfn_r159c09@8: ", uw)
    ),
    al_list(
      "a64-neg-r159c-add-ext-bounce",
      nullptr,
      xav_a64_r159b_call_fn(
        "xfn_r159c10",
        al_append(sexp(
          sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{9}, int64_t{16}, int64_t{0}),
          sexp(al_sym("add-ext"), int64_t{31}, int64_t{31}, int64_t{9}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{17}, int64_t{31}, int64_t{0})
        ), esc)
      ),
      al_cat("xfn_r159c10@9: ", uw)
    ),
    al_list(
      "a64-neg-r159c-below-sp-reload-respill",
      nullptr,
      xav_a64_r159b_call_fn(
        "xfn_r159c11",
        sexp(
          sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldur-x"), int64_t{17}, int64_t{31}, int64_t{-16}),
          sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0})
        )
      ),
      "xfn_r159c11@8: forbidden store escaping TC/frame/stack pointer to memory"
    ),
    al_list(
      "a64-neg-r159c-call-between-bounce",
      nullptr,
      xav_a64_r159b_call_fn(
        "xfn_r159c12",
        al_append(sexp(
          sexp(al_sym("str-x"), int64_t{17}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{17}, int64_t{31}, int64_t{0})
        ), esc)
      ),
      al_cat("xfn_r159c12@9: ", uw)
    ),
    al_list(
      "a64-neg-r159c-label-pair-bounce",
      nullptr,
      xav_a64_r159c_fn(
        "xfn_r159c13",
        al_append(sexp(
          sexp(al_sym("adr-lbl"), int64_t{1}, "xfn_r159c13"),
          sexp(al_sym("stp-off"), int64_t{1}, int64_t{1}, int64_t{31}, int64_t{0})
        ), al_append(bnc, sexp(
          sexp(al_sym("ldp-off"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{3}, int64_t{0})
        )))
      ),
      al_cat("xfn_r159c13@8: ", uw)
    ),
    al_list(
      "a64-neg-r159c-unwind-releases-label",
      nullptr,
      xav_a64_w6_catch_fn(
        "xfn_r159c14",
        sexp(
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("adr-lbl"), int64_t{3}, "xfn_r159c14"),
          sexp(al_sym("str-x"), int64_t{3}, int64_t{31}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_car"),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16})
        ),
        sexp(
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{3}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{3}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16})
        )
      ),
      al_cat("xfn_r159c14@41: ", uw)
    ),
    al_list(
      "a64-neg-r159c-released-word-not-eligible",
      nullptr,
      xav_a64_r159c_fn(
        "xfn_r159c18",
        al_append(sexp(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{0})), al_append(bnc, sexp(
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("bl"), "rt_call_clo")
        )))
      ),
      al_cat("xfn_r159c18@7: ", uw)
    ),
  };
}

/// Negatives (R159c) on forged closure constants: `movn` and a `movk` at halfword 3 or on a `movn` word keep an exact
/// 48-bit sign-extended constant, so a tag-4 word built without ALU ops is no deliverable caught value.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r159c_cases_b() {
  const auto fc = "catch-return value x0 is a forged closure (an exact tag-4 constant)";
  return std::vector<AlVal>{
    al_list(
      "a64-neg-r159c-forged-movk-hw3",
      nullptr,
      xav_a64_dump(
        "xfn_r159c15",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159c15"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{4096}, int64_t{1}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{0}, int64_t{3}),
          sexp(al_sym("b"), "rt_unwind_return")
        )
      ),
      al_cat("xfn_r159c15@6: ", fc)
    ),
    al_list(
      "a64-neg-r159c-forged-movn",
      nullptr,
      xav_a64_dump(
        "xfn_r159c16",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159c16"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movn"), int64_t{0}, int64_t{3}, int64_t{0}),
          sexp(al_sym("b"), "rt_unwind_return")
        )
      ),
      al_cat("xfn_r159c16@4: ", fc)
    ),
    al_list(
      "a64-neg-r159c-forged-movn-movk",
      nullptr,
      xav_a64_dump(
        "xfn_r159c17",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159c17"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movn"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{65532}, int64_t{0}),
          sexp(al_sym("b"), "rt_unwind_return")
        )
      ),
      al_cat("xfn_r159c17@5: ", fc)
    ),
    al_list(
      "a64-neg-r159c-movn-movk-sp-sign",
      nullptr,
      xav_a64_r159c_fn(
        "xfn_r159c19",
        sexp(
          sexp(al_sym("movn"), int64_t{9}, int64_t{0}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{9}, int64_t{65520}, int64_t{0}),
          sexp(al_sym("sub-ext"), int64_t{31}, int64_t{31}, int64_t{9})
        )
      ),
      "xfn_r159c19@6: unaligned or out-of-range sp ext adjustment"
    ),
  };
}

/// Positives (R159c): exact non-tag-4 `movn` / halfword-3 constants are deliverable, and a dead x16 save slot that sp
/// released and re-exposed is clean again once rewritten whole.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r159c_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-pos-r159c-deliver-movn",
      true,
      xav_a64_dump(
        "xfn_r159cp1",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159cp1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movn"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("b"), "rt_unwind_return")
        )
      )
    ),
    al_list(
      "a64-pos-r159c-deliver-movk-hw3",
      true,
      xav_a64_dump(
        "xfn_r159cp2",
        sexp(
          sexp(al_sym("lbl"), "xfn_r159cp2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{0}, int64_t{0}, int64_t{3}),
          sexp(al_sym("b"), "rt_unwind_return")
        )
      )
    ),
    al_list(
      "a64-pos-r159c-released-dead-slot-rewritten",
      true,
      xav_a64_r159b_call_fn(
        "xfn_r159cp3",
        sexp(
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("ldur-x"), int64_t{17}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{0}),
          sexp(al_sym("sub-i"), int64_t{16}, int64_t{29}, int64_t{24}),
          sexp(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{5}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{0}),
          sexp(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{512}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16})
        )
      )
    ),
  };
}

