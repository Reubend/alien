// [Alien pure view (cpp) | 6 fns, 0 structs | 2 effectful]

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
inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }
template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) + AlVal(b); }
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
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}

/// Shared Store prelude: effect-parameterized trait with pure Mem and impure Disk (!fs) impls.
// local
[[nodiscard]] std::string xan_st_t18b_store() {
  return al_cat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct Mem (v i64)) (struct Disk (v i64))", " (impl (Store Mem) (def store-get ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))", " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))");
}

/// Shared Source prelude for dyn fail-closed tests.
// local
[[nodiscard]] std::string xan_st_t18b_source() {
  return al_cat("(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e))", " (struct Mem (v i64)) (struct Disk (v i64))", " (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))", " (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))");
}

/// Wave-T18B positives: every program must verify with real VCs and zero vacuous skips.
// local
[[nodiscard]] AlVal xan_st_t18b_good() {
  const auto st = xan_st_t18b_store();
  const auto src = xan_st_t18b_source();
  return al_list(
    al_cat(st, " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-get m \"k\"))"),
    al_cat(st, " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))", " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (lookup m \"k\"))"),
    al_cat(src, " (def pure-ok ((m Mem)) -> i64 (ensures (>= result 0)) (read-key m \"k\"))", " (def io-shell ((d Disk) (xs (list (dyn (Source !fs))))) -> i64 !fs (progn (read-key d \"k\") (pack-dyn (Source !fs) d) 0))"),
    al_cat(st, " (struct (Cached s) (inner s))", " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)", "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (+ 1 (store-get (Cached-inner x) k))))", " (def demo ((c (Cached Mem))) -> i64 (ensures (>= result 1)) (store-get c \"k\"))"),
    al_cat("(trait (Seq s !e) (:type Elem) (seq-head ((xs s)) -> Elem !e))", " (struct MemSeq (xs (list i64))) (struct DiskSeq (v i64))", " (impl (Seq MemSeq) (:type Elem i64) (def seq-head ((xs MemSeq)) -> i64 (len (MemSeq-xs xs))))", " (impl (Seq DiskSeq !fs) (:type Elem i64) (def seq-head ((xs DiskSeq)) -> i64 !fs (progn (read-file \"x\") 0)))", " (def (first-i64 c !e :where (Seq c !e) (= (Elem c) i64)) ((xs c)) -> i64 !e (seq-head xs))", " (def demo ((m MemSeq)) -> i64 (ensures (>= result 0)) (first-i64 m))"),
    al_cat(st, " (trait (Store2 s !e) :super (Store s !e)", "   (def store-twice ((x s) (k str)) -> i64 !e (+ (store-get x k) (store-get x k))))", " (impl (Store2 Mem))", " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-twice m \"k\"))"),
    al_cat(st, " (def demo ((m Mem)) -> (i64 (>= result 0)) (store-get m \"k\"))"),
    al_cat("(module st (export Store store-get Mem make-Mem Mem-v Disk make-Disk lookup)", "   (trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", "   (struct Mem (v i64)) (struct Disk (v i64))", "   (impl (Store Mem) (def store-get ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))", "   (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))", "   (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k)))", " (import st)", " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (lookup m \"k\"))")
  );
}

/// Wave-T18B negatives: each `(source . expected-substring)` must fail closed with the exact diagnostic.
// local
[[nodiscard]] AlVal xan_st_t18b_bad() {
  const auto st = xan_st_t18b_store();
  const auto src = xan_st_t18b_source();
  return al_list(
    al_cons(al_cat(st, " (def bad ((d Disk)) -> i64 (store-get d \"k\"))"), "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"),
    al_cons(al_cat(st, " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))", " (def bad ((d Disk)) -> i64 (lookup d \"k\"))"), "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"),
    al_cons(al_cat(st, " (struct (Cached s) (inner s))", " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)", "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (store-get (Cached-inner x) k)))", " (def bad ((c (Cached Disk))) -> i64 (store-get c \"k\"))"), "Impure trait instance: store for (cached disk) binds !e to !fs; only pure instances are verified"),
    al_cons(al_cat(src, " (def bad ((d (dyn Source))) -> i64 0)"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun bad)"),
    al_cons(al_cat(src, " (def bad ((xs (list (dyn (Source !fs))))) -> i64 0)"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun bad)"),
    al_cons(al_cat(src, " (def bad ((d Disk)) -> any (pack-dyn (Source !fs) d))"), "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"),
    al_cons(al_cat(src, " (def bad (m) (pack-dyn (Source !fs) m))"), "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn (source !fs) ...) in defun bad"),
    al_cons(al_cat(src, " (type DynSrc (dyn Source)) (def bad ((d DynSrc)) -> i64 0)"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program"),
    al_cons("(trait (Show s) (shw ((x s)) -> i64)) (struct Pt (x i64)) (impl (Show Pt) (def shw ((x Pt)) -> i64 (Pt-x x))) (def bad ((d (dyn Show))) -> i64 0)", "Unmodelled dyn value: (dyn show) has no pack site in the verified program (needed by defun bad)"),
    al_cons(al_cat(src, " (law bad-dyn (m) (pack-dyn Source m) m)"), "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn source ...) in law bad-dyn"),
    al_cons(al_cat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct Disk (v i64))", " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))", " (def (pure-only a :where (Store a !pure)) ((s a) (k str)) -> i64 (store-get s k))"), "Verification target pure-only has zero checked instances"),
    al_cons(al_cat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct Disk (v i64))", " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))", " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))"), "Verification target lookup has zero checked instances"),
    al_cons(al_cat("(trait (D s !e) (def dd ((x s)) -> i64 !e 1))", " (struct Disk (v i64)) (impl (D Disk !fs))"), "Verification target default method dd of trait d has zero checked instances"),
    al_cons(al_cat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct (Cached s) (inner s))", " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)", "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (store-get (Cached-inner x) k)))"), "has zero checked instances"),
    al_cons(al_cat(src, " (def io-h ((d (dyn (Source !fs)))) -> i64 !fs 0) (def pure-bad ((d (dyn (Source !fs)))) -> i64 (io-h d))"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun pure-bad)"),
    al_cons(al_cat(st, " (def io-h ((d Disk)) -> i64 !fs (store-get d \"k\")) (def pure-bad ((d Disk)) -> i64 (io-h d))"), "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"),
    al_cons(al_cat("(trait (Log s !e) (emit ((x s)) -> i64 (!io !e)))", " (struct Mem (v i64))", " (impl (Log Mem) (def emit ((x Mem)) -> i64 !io (progn (print (Mem-v x)) 1)))", " (def bad ((m Mem)) -> i64 (emit m))"), "Impure trait instance: log for mem binds !e to !io; only pure instances are verified"),
    al_cons(al_cat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct Bad (v i64))", " (def io-helper ((n i64)) -> i64 !io (print n) n)", " (impl (Store Bad) (def store-get ((x Bad) (k str)) -> i64 (io-helper (Bad-v x))))", " (def demo ((b Bad)) -> i64 (store-get b \"k\"))"), "io-helper"),
    al_cons(al_cat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct Bad (v i64))", " (impl (Store Bad) (def store-get ((x Bad) (k str)) -> i64 (progn (print (Bad-v x)) 1)))", " (def demo ((b Bad)) -> i64 (store-get b \"k\"))"), "print"),
    al_cons("(trait (Bad s !io) (m ((x s)) -> i64 !io))", "Trait error: invalid effect parameter !io in the header of trait bad"),
    al_cons("(trait (Bad s (!e Show)) (m ((x s)) -> i64 !e))", "Trait error: effect parameter !e of trait bad cannot carry trait constraints"),
    al_cons("(trait (Bad s !e) (m ((x s)) -> i64 !z))", "Trait error: undeclared effect variable !z in method m of trait bad"),
    al_cons("(trait (Plain s) (m ((x s)) -> i64 !z))", "Trait error: undeclared effect variable !z in method m of trait plain"),
    al_cons("(trait (Unused s !e) (m ((x s)) -> i64))", "Trait error: effect parameter !e of trait unused is not used by any method"),
    al_cons("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Store Mem !e) (def m ((x Mem)) -> i64 !e 1))", "Impl error: concrete impl of trait store for mem cannot use effect variable !e"),
    al_cons("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Store Mem) (def m ((x Mem)) -> i64 !io 1))", "Impl error: method m of trait store for mem declares effects that differ from the trait"),
    al_cons("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct (Wrap s) (x s)) (impl (s !e) (Store (Wrap s) !e) (def m ((x (Wrap s))) -> i64 !e 1))", "Impl error: effect parameter !e of impl of trait store is not determined by a :where constraint"),
    al_cons(al_cat(st, " (def (bad (a Store)) ((s a)) -> i64 (store-get s \"k\"))"), "Type error: constraint (a store) in bad must give the effect arguments of trait store"),
    al_cons(al_cat("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64))", " (impl (Store Mem) (def m ((x Mem)) -> i64 1))", " (impl (Store Mem !io) (def m ((x Mem)) -> i64 !io 2))"), "Impl error: overlapping impls of trait store"),
    al_cons(al_cat(st, " (def (pure-only a :where (Store a !pure)) ((s a) (k str)) -> i64 (store-get s k))", " (def bad ((d Disk)) -> i64 (pure-only d \"k\"))"), "Type error: impl store for disk has effects !fs incompatible with !pure required by pure-only (covariant effect parameter !e)"),
    al_cons(al_cat(st, " (def bad ((m Mem)) -> i64 (ensures (>= result 2)) (store-get m \"k\"))"), "could not prove ensures in bad"),
    al_cons(al_cat(st, " (def __xt18_forged () -> i64 1)"), "uses the reserved __xt18_ namespace")
  );
}

/// Run every negative case and confirm its diagnostic contains the expected substring.
// local
// effects: (!try)
[[nodiscard]] AlVal xan_st_t18b_all_bad(auto cases, int64_t n) {
  if (al_is_null(cases)) {
    return al_cons(true, n);
  } else {
    const auto r = xan_verify_source(al_head(al_head(cases)));
    if (al_truthy(al_head(r))) {
      return al_cons(nullptr, al_cat("accepted: ", al_head(al_head(cases))));
    } else if (!(al_truthy(xan_str_contains_p(al_tail(r), al_tail(al_head(cases)))))) {
      return al_cons(nullptr, al_cat("wrong reason (", al_tail(r), ") expected (", al_tail(al_head(cases)), ") for: ", al_head(al_head(cases))));
    } else {
      return xan_st_t18b_all_bad(al_tail(cases), al_fx_add(n, int64_t{1}));
    }
  }
}

/// Wave-T18B self-test suite for alien-verify: pure effect traits, fail-closed impure & dyn paths, zero-instance ok:false.
// effects: (!io !try)
[[nodiscard]] AlVal xan_st_t18b_eff_traits_dyn() {
  const auto gr = xan_st_t15_all_good(xan_st_t18b_good(), int64_t{0});
  const auto br = xan_st_t18b_all_bad(xan_st_t18b_bad(), int64_t{0});
  const auto cnt = xan_verify_source(al_cat(xan_st_t18b_store(), " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-get m \"k\"))"));
  const auto ok = al_and(
    al_head(gr),
    [&]() -> AlVal {
      return al_and(
        al_head(br),
        [&]() -> AlVal {
          return al_and(
            al_head(cnt),
            [&]() -> AlVal {
              return ((al_at_c<3>(al_tail(cnt)) > int64_t{0}) && (al_at_c<4>(al_tail(cnt)) > int64_t{0}));
            }
          );
        }
      );
    }
  );
  return xan_st_report(
    "t18b-eff-traits-dyn",
    ok,
    [&]() -> AlVal {
      if (!al_truthy(al_head(gr))) {
        return al_cat("positive suite failed: ", al_str(al_tail(gr)));
      } else if (!al_truthy(al_head(br))) {
        return al_cat("negative suite failed: ", al_str(al_tail(br)));
      } else if (!al_truthy(al_head(cnt))) {
        return al_cat("counted positive failed: ", al_str(al_tail(cnt)));
      } else {
        return al_cat("positive=", al_str(al_tail(gr)), " rejected=", al_str(al_tail(br)), "/", al_str(al_tail(br)), " vcs=", al_str(al_at_c<3>(al_tail(cnt))), " kernel_certs=", al_str(al_at_c<4>(al_tail(cnt))));
      }
    }()
  );
}

