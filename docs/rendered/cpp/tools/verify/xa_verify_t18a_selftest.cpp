// [Alien pure view (cpp) | 4 fns, 0 structs | 1 effectful]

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
template <typename A, typename F> inline AlVal al_and(const A& a, F&& b) { return al_truthy(a) ? AlVal(b()) : AlVal(nullptr); }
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
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}

/// Shared prelude: a helper whose precondition makes an eagerly evaluated default unprovable.
// local
[[nodiscard]] std::string xan_st_t18a_pre() {
  return "(def need-pos ((n i64)) -> i64 (requires (> n 0)) n)";
}

/// Positives: every program must verify.
// local
[[nodiscard]] AlVal xan_st_t18a_good() {
  const auto p = xan_st_t18a_pre();
  return al_list(
    "(def f ((v int)) -> i64 (match v ((: n i64) n) ((: b int) 0)))",
    "(def f ((v int)) -> i64 (ensures (or (= result 1) (= result 2))) (match v ((: n i64) 1) ((: b int) 2)))",
    "(def f ((v int)) -> i64 (ensures (<= result 1152921504606846975)) (match v ((: n i64) n) (_ 0)))",
    "(def f ((v int)) -> i64 (ensures (= result 1)) (match v ((: n i64) (if (= n v) 1 0)) (_ 1)))",
    "(def f ((v num)) -> i64 (match v ((: n i64) n) (_ 0)))",
    "(def u (v) (match v ((: n i64) n) (_ 0)))",
    "(def d ((v (or i64 str))) -> i64 (match v ((: n i64) n) ((: s str) (len s))))",
    "(def d ((v (? (or i64 str)))) -> i64 (match v (nil 0) ((: n i64) n) ((: s str) (len s))))",
    "(def d ((v (? str))) -> i64 (ensures (>= result 0)) (match v (\"ab\" 7) ((: s str) (len s)) (nil 0)))",
    "(def b ((a i64)) -> i64 (ensures (= result 1)) (match (> a 0) ((: x bool) 1)))",
    "(def b ((v (or sym i64))) -> i64 (match v ((: s sym) 1) ((: n num) 2)))",
    "(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (t 1) (nil 0) ((: n i64) n))))",
    "(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v ((: n i64) n) (nil 0) (t 1))))",
    "(def g ((a i64)) -> i64 (ensures (or (= result 1) (= result 0))) (let ((v (< a 3))) (match v (t 1) (nil 0))))",
    "(def f ((m (map sym i64))) -> i64 (match m ((record (:a x)) 1) (_ 0)))",
    "(def g ((m (map sym i64))) -> i64 (if-match (record (:a (: x i64)) &open) m x -1))",
    "(def g ((m (map sym str))) -> i64 (match m ((record (:path (: p str)) &open) (len p)) (_ 0)))",
    "(def g ((m (map sym str))) -> i64 (match m ((record (:method \"GET\") (:path (: p str)) &open) (len p)) (_ 0)))",
    "(def g ((m (map sym i64))) -> i64 (match m ((record (:a :opt _) (:b :opt x) &open) 1) (_ 0)))",
    "(def g ((v any)) -> i64 (match v ((record (:a (: x i64)) &open) x) ((: s str) (len s)) (_ 0)))",
    al_cat("(def f ((m (map sym i64))) -> i64 (ensures (= result 0))", " (if-match (record (:a _) (:b _) &open) m (match m ((record (:a x)) 1) (_ 0)) 0))"),
    al_cat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))", " (def route ((q Req)) -> i64 (ensures (>= result 0)) (match q", " ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (if (> tmo 0) (len p) 0))", " ((record (:method m) (:path _) (:timeout :opt _)) (len m))))"),
    al_cat("(type R (record (:a i64) (:b i64))) (def f ((r R)) -> i64 (ensures (= result 2))", " (match r ((record (:a x)) 1) ((record (:a x) (:b y)) 2)))"),
    "(type R (record (:a i64))) (def f ((r R)) -> i64 (ensures (= result 0)) (match r ((record (:zz x) &open) 1) (_ 0)))",
    al_cat(p, " (type R (record (:a :opt (? i64)))) (def f ((r R) (k i64)) -> i64 (requires (has r ':a))", " (match r ((record (:a :opt x (need-pos k))) 1)))"),
    al_cat(p, " (def f ((m (map sym i64)) (k i64)) -> i64", " (if-match (record (:a _) &open) m (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2)) 0))"),
    al_cat(p, " (def f ((m (map sym i64)) (k i64)) -> i64 (requires (> k 0))", " (match m ((record (:a :opt x (need-pos k)) &open) (if (> x 0) 1 0)) (_ 2)))"),
    al_cat(p, " (def f ((m (map sym i64)) (k i64)) -> i64 (requires (> k 0)) (ensures (= result 1))", " (if-match (record (:a _) &open) m 1 (match m ((record (:a :opt x (need-pos k)) &open) (if (> x 0) 1 0)) (_ 2))))"),
    "(def f ((m (map sym i64))) -> i64 (match m ((record (:t :opt x 5) &open) :when (> x 0) 1) (_ 0)))",
    al_cat("(data Box (Full (m (map sym i64))) (Empty))", " (def f ((b Box)) -> i64 (match b ((Full (record (:a :opt x 3) &open)) 1) ((Full _) 2) ((Empty) 0)))"),
    "(data Opt (None) (Some (v i64))) (def u ((o (? Opt))) -> i64 (match o ((Some x) x) (nil 0) ((None) 1)))",
    al_cat("(data Opt (None) (Some (v i64))) (data B (Y) (N)) (def u ((o (or Opt B))) -> i64 (ensures (> result 1))", " (match o ((Some x) 7) ((None) 2) ((Y) 3) ((N) 4)))"),
    "(data Opt (None) (Some (v i64))) (def u ((o Opt)) -> i64 (match o ((: x Opt) 1)))",
    "(type Req (record (:path str))) (def d ((v (or i64 Req))) -> i64 (ensures (= result 0)) (match v ((: n vec) 1) (_ 0)))",
    "(def s1 ((a (? i64))) -> i64 (ensures (>= result 0)) (if-some (x a) (if (> x 0) x 0) 0))",
    "(def h ((a (? i64)) (b (? i64))) -> i64 (if-some ((x a) (y b)) (if (> x y) 1 0) 7))",
    "(def h ((a (? i64))) -> i64 (if-some (((x i64) a) (y (if (> x 0) x nil))) y 0))",
    "(def w ((a (? i64))) -> (? i64) (when-some (x a) (if (> x 0) x 0)))",
    "(def w ((m (map sym i64))) -> (? i64) (when-match (record (:a _) &open) m 1))",
    "(def h ((a (? i64))) -> i64 (if-some (x a) (if-some (y a) (if (> y x) 1 0) 2) 3))"
  );
}

/// Negatives: each must be rejected for the expected reason (`(source . message-substring)`).
// local
[[nodiscard]] AlVal xan_st_t18a_bad() {
  const auto p = xan_st_t18a_pre();
  return al_list(
    al_cons("(def f ((v int)) -> i64 (ensures (= result 1)) (match v ((: n i64) 1) ((: b int) 2)))", "could not prove"),
    al_cons("(def f ((v int)) -> i64 (match v ((: n int) n) ((: b i64) 0)))", "expected int, got exint"),
    al_cons("(def f ((v (or i64 str))) -> i64 (match v ((: n i64) n)))", "Match failure"),
    al_cons("(def f ((xs (list i64))) -> i64 (ensures (= result 2)) (match xs ((: s (? str)) 1) (_ 2)))", "could not prove"),
    al_cons("(def f ((n i64)) -> i64 (ensures (= result 2)) (let ((b (= n 0))) (match b ((: s (? str)) 1) (_ 2))))", "could not prove"),
    al_cons("(def f ((m (map sym i64))) -> i64 (match m ((record (:a x)) 1)))", "Match failure"),
    al_cons("(def f ((v (? i64))) -> i64 (match v ((: n i64) n)))", "Match failure"),
    al_cons("(def u (v) (match v ((: n i64) n)))", "catch-all"),
    al_cons("(def f ((v (or i64 str))) -> i64 (match v ((: n i64) :when (> n 0) n) ((: s str) (len s))))", "Match failure"),
    al_cons("(data Opt (None) (Some (v i64))) (def u ((o (? Opt))) -> i64 (match o ((Some x) x) (nil 0)))", "Match failure"),
    al_cons("(data Opt (None) (Some (v i64))) (data B (Y) (N)) (def u ((o (or Opt B))) -> i64 (match o ((Some x) 1) ((None) 2) ((Y) 3)))", "Match failure"),
    al_cons("(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (t 1) ((: n i64) n))))", "Match failure"),
    al_cons("(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (nil 1) ((: n i64) n))))", "Match failure"),
    al_cons("(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (t 1) (nil 0))))", "not a valid wildcard"),
    al_cons("(def g ((v (or bool i64))) -> i64 (match v (t 1) (nil 0) ((: n i64) n)))", "Match failure"),
    al_cons("(def f ((v any)) -> i64 (match v ((: g fn) 1) (_ 0)))", "Unmodelled type pattern fn"),
    al_cons("(def f ((v any)) -> i64 (match v ((: g slice) 1) (_ 0)))", "Unmodelled type pattern slice"),
    al_cons("(def f ((v any)) -> i64 (match v ((: g pid) 1) (_ 0)))", "Unmodelled type pattern pid"),
    al_cons("(def f ((v any)) -> i64 (match v ((: g future) 1) (_ 0)))", "Unmodelled type pattern future"),
    al_cons("(def f ((v any)) -> i64 (match v ((: g (fn (i64) i64)) 1) (_ 0)))", "Unmodelled type pattern (fn"),
    al_cons("(def (f a) ((v a)) -> i64 (match v ((: x a) 1) (_ 0)))", "type pattern cannot test a"),
    al_cons("(def f ((v any)) -> i64 (match v ((: x NoSuchType) 1) (_ 0)))", "type pattern cannot test nosuchtype"),
    al_cons(al_cat("(type R (record (:a i64) (:b :opt i64))) (def f ((r R)) -> i64 (ensures (= result 2))", " (match r ((record (:a x)) 1) ((record (:a x) (:b :opt y)) 2)))"), "could not prove ensures"),
    al_cons("(type R (record (:a i64) &open)) (def f ((r R)) -> i64 (match r ((record (:a x)) 1) (_ 0)))", "a closed pattern on an open record type"),
    al_cons("(type R (record (:a i64) &open)) (def f ((r R)) -> i64 (match r ((record (:b x) &open) 1) (_ 0)))", "is not declared by an open record type"),
    al_cons(al_cat(p, " (type R (record (:a :opt (? i64)))) (def f ((r R) (k i64)) -> i64 (match r ((record (:a :opt x (need-pos k))) 1)))"), "could not prove requires of need-pos"),
    al_cons(al_cat("(type Req (record (:path str) (:m :opt i64))) (def d ((v (or i64 Req))) -> i64", " (match v ((: n i64) n) ((record (:path p) &open) (len p))))"), "structural record member"),
    al_cons(al_cat(p, " (def f ((m (map sym i64)) (k i64)) -> i64 (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2)))"), "could not prove"),
    al_cons(al_cat(p, " (def f ((m (map sym i64)) (k i64)) -> i64", " (if-match (record (:a _) &open) m 0 (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2))))"), "could not prove"),
    al_cons("(def f ((m (map sym i64))) -> i64 (match m ((record (:a x) (:b :opt y x)) 1) (_ 0)))", "a default names x"),
    al_cons("(def f ((m (map sym i64))) -> i64 (match m ((record (:a :opt x (print 1))) 1) (_ 0)))", "Purity violation"),
    al_cons("(def f ((m (map sym i64))) -> i64 (ensures (= result 1)) (match m ((record (:a x)) 1) (_ 0)))", "could not prove"),
    al_cons("(def f ((m (map sym i64))) -> i64 (ensures (= result 1)) (match m ((record (:a x) &open) 1) (_ 0)))", "could not prove"),
    al_cons("(def f ((m any)) -> i64 (match m ((record (a x)) 1) (_ 0)))", "Match error: record pattern key must be a keyword symbol, got a"),
    al_cons("(def f ((m any)) -> i64 (match m ((record (:a x) (:a y)) 1) (_ 0)))", "Match error: duplicate record pattern key :a"),
    al_cons("(def f ((m any)) -> i64 (match m ((record (:a x y z q)) 1) (_ 0)))", "Match error: malformed record field pattern (:a x y z q), expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"),
    al_cons("(def f ((m any)) -> i64 (match m ((record (:a :opt (cons x y) 1)) 1) (_ 0)))", "Match error: record pattern default for :a needs a binder or _ (a refutable pattern cannot follow a default)"),
    al_cons("(def f ((m any)) -> i64 (match m ((record (:t)) 1) (_ 0)))", "Match error: record pattern pun (:t) cannot bind t; write (:t name)"),
    al_cons("(def f ((m any)) -> i64 (match m ((record (:a :opt nil 1)) 1) (_ 0)))", "Match error: record pattern pun (:a :opt nil 1) cannot bind nil; write (:a name)"),
    al_cons("(def f ((m any)) -> i64 (match m ((or (record (:a :opt x 1)) (record (:b x))) 1) (_ 0)))", "Match error: record pattern defaults are not allowed inside an or pattern"),
    al_cons("(def f ((m any)) -> i64 (match m ((record &open (:a x)) 1) (_ 0)))", "Match error: &open must end a record pattern"),
    al_cons("(def f ((m any)) -> i64 (match m ((: x) 1) (_ 0)))", "Match error: type pattern expects (: pattern type), got (: x)"),
    al_cons("(def f ((a (? i64))) -> i64 (if-some (1 a) 1 0))", "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols"),
    al_cons("(def f ((a (? i64))) -> i64 (when-some ((x)) 1))", "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols"),
    al_cons("(def f ((a (? i64))) -> i64 (if-some (x a) 1 0 2))", "if-some: expected at most 1 else expression"),
    al_cons("(def f ((a (? i64))) -> i64 (if-match x a))", "if-match: expected (if-match pattern expr then [else])"),
    al_cons("(def f ((a (? i64))) -> i64 (when-match x))", "when-match: expected (when-match pattern expr body ...)"),
    al_cons("(def if-some ((a i64)) -> i64 a)", "Cannot redefine builtin/special op 'if-some'"),
    al_cons("(def f ((a i64)) -> i64 (->> a (when-some (x 1))))", "Invalid ->> step"),
    al_cons("(def f ((a i64)) -> i64 (let ((__xt18a_g0_0 a)) 1))", "Reserved verifier name")
  );
}

/// Wave-T18A suite: positives verify, negatives fail for their own reason, and a counted proof ran.
// effects: (!io !try)
[[nodiscard]] AlVal xan_st_t18a_patterns() {
  const auto gr = xan_st_t15_all_good(xan_st_t18a_good(), int64_t{0});
  const auto br = xan_st_t15_all_bad(xan_st_t18a_bad(), int64_t{0});
  const auto cnt = xan_verify_source("(def d ((v (? (or i64 str)))) -> i64 (match v (nil 0) ((: n i64) n) ((: s str) (len s))))");
  const auto ok = al_and(
    al_head(gr),
    [&]() -> AlVal {
      return al_and(al_head(br), [&]() -> AlVal { return al_head(cnt); });
    }
  );
  return xan_st_report(
    "t18a-record-type-patterns",
    ok,
    [&]() -> AlVal {
      if (!al_truthy(al_head(gr))) {
        return al_cat("positive suite failed: ", al_str(al_tail(gr)));
      } else if (!al_truthy(al_head(br))) {
        return al_cat("negative suite failed: ", al_str(al_tail(br)));
      } else if (!al_truthy(al_head(cnt))) {
        return al_cat("counted positive failed: ", al_str(al_tail(cnt)));
      } else {
        return al_cat("positive=", al_str(al_tail(gr)), " rejected=", al_str(al_tail(br)), "/", al_str(al_tail(br)), " typed_match_vcs=", al_str(al_at_c<3>(al_tail(cnt))), " typed_match_kernel_certs=", al_str(al_at_c<4>(al_tail(cnt))));
      }
    }()
  );
}

