// [Alien pure view (cpp) | 8 fns, 0 structs | 8 effectful]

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
template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }
template <typename A, typename F> inline AlVal al_and(const A& a, F&& b) { return al_truthy(a) ? AlVal(b()) : AlVal(nullptr); }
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

[[nodiscard]] AlVal xae_test_t18b_eff_traits();
[[nodiscard]] AlVal xae_test_t18b_eff_errors();
[[nodiscard]] AlVal xae_test_t18b_dyn_rt();
[[nodiscard]] AlVal xae_test_t18b_dyn_diamond();
[[nodiscard]] AlVal xae_test_t18b_dyn_errors();
[[nodiscard]] AlVal xae_test_t18b_pack_dyn_recv();
[[nodiscard]] AlVal xae_test_t18b_dyn_opacity();

/// Suite 20: Wave-T18 Pillar B reference-evaluator tests, split into focused groups below the function cap.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_t18b() {
  return al_and(
    xae_test_t18b_eff_traits(),
    [&]() -> AlVal {
      return al_and(
        xae_test_t18b_eff_errors(),
        [&]() -> AlVal {
          return al_and(
            xae_test_t18b_dyn_rt(),
            [&]() -> AlVal {
              return al_and(
                xae_test_t18b_dyn_diamond(),
                [&]() -> AlVal {
                  return al_and(
                    xae_test_t18b_dyn_errors(),
                    [&]() -> AlVal {
                      return al_and(
                        xae_test_t18b_pack_dyn_recv(),
                        [&]() -> AlVal {
                          return xae_test_t18b_dyn_opacity();
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Suite 20 part 1: effect-polymorphic traits, concrete & parameterized :where impls, effect normal form,
/// callback effect parameters, default methods, supertraits, and module-qualified effect traits.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_t18b_eff_traits() {
  return al_and(
    xae_assert_run(
      "t18b-store-mem-disk-cached",
      "(trait (Store s !e)\n         (store-get ((x s) (k str)) -> (? str) !e)\n         (store-put ((x s) (k str) (v str)) -> s !e))\n       (struct Mem (m (map str str)))\n       (struct Disk (dir str))\n       (struct (Cached s) (inner s) (hot (map str str)))\n       (impl (Store Mem)\n         (def store-get ((x Mem) (k str)) -> (? str) (get (Mem-m x) k))\n         (def store-put ((x Mem) (k str) (v str)) -> Mem (make-Mem (put (Mem-m x) k v))))\n       (impl (Store Disk !fs)\n         (def store-get ((x Disk) (k str)) -> (? str) !fs (cat (Disk-dir x) \"/\" k))\n         (def store-put ((x Disk) (k str) (v str)) -> Disk !fs x))\n       (impl (s !e :where (Store s !e)) (Store (Cached s) !e)\n         (def store-get ((x (Cached s)) (k str)) -> (? str) !e\n           (let ((h (get (Cached-hot x) k))) (if h h (store-get (Cached-inner x) k))))\n         (def store-put ((x (Cached s)) (k str) (v str)) -> (Cached s) !e\n           (make-Cached (store-put (Cached-inner x) k v) (put (Cached-hot x) k v))))\n       (def (lookup a !e :where (Store a !e)) ((st a) (k str)) -> str !e\n         (let ((v (store-get st k))) (if v v \"\")))\n       (let* ((m (store-put (make-Mem (map)) \"k\" \"val\"))\n              (d (make-Disk \"/tmp\"))\n              (cm (make-Cached m (map)))\n              (cd (make-Cached d (map \"hit\" \"fast\"))))\n         (list (lookup m \"k\") (lookup d \"a\") (lookup cm \"k\") (lookup cd \"hit\") (lookup cd \"miss\")))",
      al_list("val", "/tmp/a", "val", "fast", "/tmp/miss"),
      xae_make_env()
    ),
    [&]() -> AlVal {
      return al_and(
        xae_assert_run(
          "t18b-eff-normal-form-and-fn-param",
          "(trait (Log s !e)\n         (log-emit ((x s) (m str)) -> str (!e !io))\n         (log-map ((x s) (f (fn (str) str !e))) -> str !e))\n       (struct PureL (tag str))\n       (struct FsL (tag str))\n       (struct MultiL (tag str))\n       (impl (Log PureL)\n         (def log-emit ((x PureL) (m str)) -> str !io (cat (PureL-tag x) \":\" m))\n         (def log-map ((x PureL) (f (fn (str) str))) -> str (funcall f (PureL-tag x))))\n       (impl (Log FsL !fs)\n         (def log-emit ((x FsL) (m str)) -> str (!io !fs) (cat (FsL-tag x) \":\" m))\n         (def log-map ((x FsL) (f (fn (str) str !fs))) -> str !fs (funcall f (FsL-tag x))))\n       (impl (Log MultiL (!io !fs))\n         (def log-emit ((x MultiL) (m str)) -> str (!fs !io) (cat (MultiL-tag x) \":\" m))\n         (def log-map ((x MultiL) (f (fn (str) str (!fs !io)))) -> str (!fs !io) (funcall f (MultiL-tag x))))\n       (list (log-emit (make-PureL \"p\") \"1\")\n             (log-map (make-PureL \"p\") (lambda ((s str)) -> str (cat s \"!\")))\n             (log-emit (make-FsL \"f\") \"2\")\n             (log-emit (make-MultiL \"m\") \"3\"))",
          al_list("p:1", "p!", "f:2", "m:3"),
          xae_make_env()
        ),
        [&]() -> AlVal {
          return al_and(
            xae_assert_run(
              "t18b-eff-default-and-super-and-module",
              "(module M\n         (export Base Sub base-v sub-v greet-v)\n         (trait (Base s !e)\n           (base-v ((x s)) -> i64 !e))\n         (trait (Sub s !e) :super (Base s !e)\n           (sub-v ((x s)) -> i64 !e)\n           (def greet-v ((x s)) -> i64 !e (+ (base-v x) (sub-v x)))))\n       (import M :as m)\n       (struct Item (n i64))\n       (impl (m/Base Item !io) (def base-v ((x Item)) -> i64 !io (Item-n x)))\n       (impl (m/Sub Item !io) (def sub-v ((x Item)) -> i64 !io (* (Item-n x) 2)))\n       (m/greet-v (make-Item 14))",
              int64_t{42},
              xae_make_env()
            ),
            [&]() -> AlVal {
              return xae_assert_run(
                "t18b-contra-where-ok",
                "(trait (Sink s !e)\n         (feed ((x s) (f (fn (i64) i64 !e))) -> i64))\n       (struct IoSink (k i64))\n       (impl (Sink IoSink !io)\n         (def feed ((x IoSink) (f (fn (i64) i64 !io))) -> i64 (+ (IoSink-k x) (funcall f 1))))\n       (def (run-pure a :where (Sink a !pure)) ((s a)) -> i64\n         (feed s (lambda ((n i64)) -> i64 (+ n 40))))\n       (run-pure (make-IoSink 1))",
                int64_t{42},
                xae_make_env()
              );
            }
          );
        }
      );
    }
  );
}

/// Suite 20 part 2: exact Wave-T18B trait and impl static diagnostics (rules 1, 2, 4, 7, 8, 9, 10, 11, 12).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_t18b_eff_errors() {
  return al_and(
    xae_assert_err_msg(
      "t18b-no-tparam-only-eff",
      "(trait (Ord !e) (cmp ((x i64)) -> i64 !e))",
      "Trait error: trait ord expects at least 1 type parameter",
      xae_make_env()
    ),
    [&]() -> AlVal {
      return al_and(
        xae_assert_err_msg(
          "t18b-invalid-eff-param-cap",
          "(trait (Ord a !io) (cmp ((x a)) -> i64 !io))",
          "Trait error: invalid effect parameter !io in the header of trait ord",
          xae_make_env()
        ),
        [&]() -> AlVal {
          return al_and(
            xae_assert_err_msg(
              "t18b-invalid-eff-param-pure",
              "(trait (Ord a !pure) (cmp ((x a)) -> i64))",
              "Trait error: invalid effect parameter !pure in the header of trait ord",
              xae_make_env()
            ),
            [&]() -> AlVal {
              return al_and(
                xae_assert_err_msg(
                  "t18b-constrained-eff-param",
                  "(trait (Eq a) (eqv ((x a)) -> bool))\n       (trait (Ord a (!e Eq)) (cmp ((x a)) -> i64 !e))",
                  "Trait error: effect parameter !e of trait ord cannot carry trait constraints",
                  xae_make_env()
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_assert_err_msg(
                      "t18b-undeclared-method-eff-plain",
                      "(trait (Show a) (shw ((x a)) -> str !e))",
                      "Trait error: undeclared effect variable !e in method shw of trait show",
                      xae_make_env()
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_assert_err_msg(
                          "t18b-undeclared-method-eff-t15",
                          "(trait (Conv a b) (cnv ((x a)) -> b !f))",
                          "Trait error: undeclared effect variable !f in method cnv of trait conv",
                          xae_make_env()
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_assert_err_msg(
                              "t18b-unused-eff-param",
                              "(trait (Show a !e) (shw ((x a)) -> str))",
                              "Trait error: effect parameter !e of trait show is not used by any method",
                              xae_make_env()
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_assert_err_msg(
                                  "t18b-concrete-impl-eff-var",
                                  "(trait (Show a !e) (shw ((x a)) -> str !e))\n       (impl (Show i64 !f) (def shw ((x i64)) -> str !f (str x)))",
                                  "Impl error: concrete impl of trait show for i64 cannot use effect variable !f",
                                  xae_make_env()
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_assert_err_msg(
                                      "t18b-undetermined-impl-eff",
                                      "(trait (Show a !e) (shw ((x a)) -> str !e))\n       (struct (Box a) (v a))\n       (impl (a !e) (Show (Box a) !e) (def shw ((x (Box a))) -> str !e \"b\"))",
                                      "Impl error: effect parameter !e of impl of trait show is not determined by a :where constraint",
                                      xae_make_env()
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_assert_err_msg(
                                          "t18b-shorthand-def-rej",
                                          "(trait (Store s !e) (sget ((x s)) -> i64 !e))\n       (def (f (a Store)) ((x a)) -> i64 0)",
                                          "Type error: constraint (a store) in f must give the effect arguments of trait store; write :where (store a !e)",
                                          xae_make_env()
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_assert_err_msg(
                                              "t18b-shorthand-impl-rej",
                                              "(trait (Store s !e) (sget ((x s)) -> i64 !e))\n       (struct (Wrap s) (inner s))\n       (impl ((s Store)) (Store (Wrap s)) (def sget ((x (Wrap s))) -> i64 0))",
                                              "Type error: constraint (s store) in impl store must give the effect arguments of trait store; write :where (store s !e)",
                                              xae_make_env()
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_assert_err_msg(
                                                  "t18b-overlap-ignores-eff",
                                                  "(trait (Store s !e) (sget ((x s)) -> i64 !e))\n       (struct Mem (v i64))\n       (impl (Store Mem) (def sget ((x Mem)) -> i64 (Mem-v x)))\n       (impl (Store Mem !io) (def sget ((x Mem)) -> i64 !io (Mem-v x)))",
                                                  "overlapping impls of trait store",
                                                  xae_make_env()
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_assert_err_msg(
                                                      "t18b-impl-method-eff-mismatch",
                                                      "(trait (Store s !e) (sget ((x s)) -> i64 !e))\n       (struct Disk (v i64))\n       (impl (Store Disk !fs) (def sget ((x Disk)) -> i64 (Disk-v x)))",
                                                      "Impl error: method sget of trait store for disk declares effects that differ from the trait",
                                                      xae_make_env()
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_assert_err_msg(
                                                          "t18b-where-co-eff-incompatible",
                                                          "(trait (Source s !e) (rk ((x s)) -> i64 !e))\n       (struct Disk (v i64))\n       (impl (Source Disk !fs) (def rk ((x Disk)) -> i64 !fs (Disk-v x)))\n       (def (need-pure a :where (Source a !pure)) ((x a)) -> i64 (rk x))\n       (need-pure (make-Disk 1))",
                                                          "Type error: impl source for disk has effects !fs incompatible with !pure required by need-pure (covariant effect parameter !e)",
                                                          xae_make_env()
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_assert_err_msg(
                                                              "t18b-where-contra-eff-incompatible",
                                                              "(trait (Sink s !e) (feed ((x s) (f (fn (i64) i64 !e))) -> i64))\n       (struct PureSink (k i64))\n       (impl (Sink PureSink) (def feed ((x PureSink) (f (fn (i64) i64))) -> i64 (+ (PureSink-k x) (funcall f 1))))\n       (def (need-io a :where (Sink a !io)) ((s a)) -> i64 (feed s (lambda ((n i64)) -> i64 (+ n 1))))\n       (need-io (make-PureSink 1))",
                                                              "Type error: impl sink for puresink has effects !pure incompatible with !io required by need-io (contravariant effect parameter !e)",
                                                              xae_make_env()
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_assert_err_msg(
                                                                  "t18b-effpoly-pure-header-io-bypass",
                                                                  "(def (sneak !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (funcall f x))\n       (def do-io ((x i64)) -> i64 !io (let ((_ (print \"leak\"))) x))\n       (sneak do-io 42)",
                                                                  "Capability error",
                                                                  xae_make_env()
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_assert_err_msg(
                                                                      "t18b-effpoly-undecl-evar-bypass",
                                                                      "(def (sneak !e1 !e2) ((f (fn (i64) i64 !e1)) (g (fn (i64) i64 !e2)) (x i64)) -> i64 !e1\n         (+ (funcall f x) (funcall g x)))\n       (def p1 ((x i64)) -> i64 (+ x 1))\n       (def do-io ((x i64)) -> i64 !io (let ((_ (print \"leak\"))) x))\n       (sneak p1 do-io 42)",
                                                                      "Capability error",
                                                                      xae_make_env()
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return xae_assert_err_msg(
                                                                        "t18b-where-effpoly-pure-header-bypass",
                                                                        "(trait (Act a !e) (act ((x a)) -> i64 !e))\n       (impl (Act i64 !io) (def act ((x i64)) -> i64 !io (let ((_ (print \"leak\"))) x)))\n       (def (run-sneak a !e :where (Act a !e)) ((x a)) -> i64 (act x))\n       (run-sneak 42)",
                                                                        "Capability error",
                                                                        xae_make_env()
                                                                      );
                                                                    }
                                                                  );
                                                                }
                                                              );
                                                            }
                                                          );
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Suite 20 part 3: pack-dyn exact vector representation, printing parity, dyn dispatch, assoc types,
/// default methods, generic pack-dyn, modules, forged-vector runtime guard, and tail-loop stack safety.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_t18b_dyn_rt() {
  return al_and(
    xae_assert_run(
      "t18b-dyn-total-and-print-parity",
      "(trait (Source s !e)\n         (read-key ((x s) (k str)) -> (? str) !e))\n       (struct Mem (m (map str str)))\n       (struct Disk (dir str))\n       (impl (Source Mem)\n         (def read-key ((x Mem) (k str)) -> (? str) (get (Mem-m x) k)))\n       (impl (Source Disk !fs)\n         (def read-key ((x Disk) (k str)) -> (? str) !fs (cat (Disk-dir x) \"/\" k)))\n       (def total ((xs (list (dyn (Source !fs)))) (k str) (acc i64)) -> i64 !fs\n         (if (null xs) acc\n           (total (cdr xs) k (+ acc (len (or (read-key (car xs) k) \"\"))))))\n       (def raw-len ((x any)) -> i64 (len x))\n       (def raw-at ((x any) (i i64)) -> any (at x i))\n       (let* ((d1 (pack-dyn (Source !fs) (make-Mem (map \"k\" \"abc\"))))\n              (d2 (pack-dyn (Source !fs) (make-Disk \"/tmp\")))\n              (tot (total (list d1 d2) \"k\" 0)))\n         (list tot (raw-len d1) (raw-at d1 0) (format-sexp d1)))",
      al_list(
        int64_t{9},
        int64_t{3},
        al_sym("__struct_ dyn:source"),
        "#(|__struct_ dyn:source| #(__struct_mem #<map:1>) #<fn>)"
      ),
      xae_make_env()
    ),
    [&]() -> AlVal {
      return al_and(
        xae_assert_run(
          "t18b-dyn-assoc-default-generic-mod",
          "(module M\n         (export Seq seq-head seq-or Elem)\n         (trait (Seq s)\n           (:type Elem)\n           (seq-head ((xs s)) -> (? Elem))\n           (def seq-or ((xs s) (d Elem)) -> Elem (let ((h (seq-head xs))) (if h h d)))))\n       (import M :as m)\n       (struct IntBox (v (? i64)))\n       (impl (m/Seq IntBox)\n         (:type m/Elem i64)\n         (def seq-head ((xs IntBox)) -> (? i64) (IntBox-v xs)))\n       (def (box-it a :where (m/Seq a) (= (m/Elem a) i64)) ((x a)) -> (dyn (m/Seq (= (m/Elem) i64)))\n         (pack-dyn (m/Seq (= (m/Elem) i64)) x))\n       (let ((d1 (box-it (make-IntBox 42)))\n             (d2 (pack-dyn (m/Seq (= (m/Elem) i64)) (make-IntBox nil))))\n         (list (m/seq-or d1 0) (m/seq-or d2 99)))",
          al_list(int64_t{42}, int64_t{99}),
          xae_make_env()
        ),
        [&]() -> AlVal {
          return al_and(
            xae_assert_run(
              "t18b-dyn-tail-loop",
              "(trait (Step s) (step ((x s) (n i64)) -> i64))\n       (struct Inc (k i64))\n       (impl (Step Inc) (def step ((x Inc) (n i64)) -> i64 (+ n (Inc-k x))))\n       (def loop ((d (dyn Step)) (i i64) (acc i64)) -> i64\n         (if (<= i 0) acc (loop d (- i 1) (step d acc))))\n       (loop (pack-dyn Step (make-Inc 1)) 2000 0)",
              int64_t{2000},
              xae_make_env()
            ),
            [&]() -> AlVal {
              return al_and(
                xae_assert_run(
                  "t18b-dyn-cached-and-dual-and-alias",
                  "(trait (Source s !e) (rk ((x s) (k str)) -> str !e))\n       (type (AnySrc !e) (dyn (Source !e)))\n       (struct Disk (dir str))\n       (struct (Cached s) (inner s) (hot (map str str)))\n       (impl (Source Disk !fs) (def rk ((x Disk) (k str)) -> str !fs (cat (Disk-dir x) \"/\" k)))\n       (impl (s !e :where (Source s !e)) (Source (Cached s) !e)\n         (def rk ((x (Cached s)) (k str)) -> str !e\n           (let ((h (get (Cached-hot x) k))) (if h h (rk (Cached-inner x) k)))))\n       (trait (Dual s !e1 !e2) (rdual ((x s) (cb (fn (i64) i64 !e2))) -> i64 !e1))\n       (struct D1 (k i64))\n       (impl (Dual D1 !io !fs) (def rdual ((x D1) (cb (fn (i64) i64 !fs))) -> i64 !io (+ (D1-k x) (funcall cb 1))))\n       (def run-src ((d (AnySrc !fs)) (k str)) -> str !fs (rk d k))\n       (let ((ds (pack-dyn (Source !fs) (make-Cached (make-Disk \"/d\") (map \"a\" \"hit\"))))\n             (dd (pack-dyn (Dual (!io !net) !pure) (make-D1 40))))\n         (list (run-src ds \"a\") (run-src ds \"b\") (rdual dd (lambda ((n i64)) -> i64 (+ n 1)))))",
                  al_list("hit", "/d/b", int64_t{42}),
                  xae_make_env()
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_assert_err_msg(
                      "t18b-dyn-forged-rt-guard",
                      "(trait (Step s) (step ((x s)) -> i64))\n       (def use-d ((d (dyn Step))) -> i64 (step d))\n       (use-d (vec 'wrong 1 2))",
                      "Runtime type error",
                      xae_make_env()
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_assert_err_msg(
                          "t18b-dyn-unnom-fixnum-wrap-rej",
                          "(trait (Step s) (step ((x s)) -> i64))\n       (def run ((x any)) -> i64 (step x))\n       (run (vec (sym \"__struct_ dyn:|2305843009213693956:step\") 1 (lambda ((a any)) -> i64 99)))",
                          "does not implement trait step",
                          xae_make_env()
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_assert_err_msg(
                              "t18b-dyn-unnom-max-fixnum-add-overflow-rej",
                              "(trait (Step s) (step ((x s)) -> i64))\n       (def run ((x any)) -> i64 (step x))\n       (run (vec (sym \"__struct_ dyn:|1152921504606846975:step\") 1 (lambda ((a any)) -> i64 99)))",
                              "does not implement trait step",
                              xae_make_env()
                            ),
                            [&]() -> AlVal {
                              return ((xae_parse_uint_loop("1152921504606846975", int64_t{0}, int64_t{19}, int64_t{0}) == int64_t{1152921504606846975LL}) &&
                                (xae_parse_uint_loop("1152921504606846976", int64_t{0}, int64_t{19}, int64_t{0}) == int64_t{-1}) &&
                                (xae_parse_uint_loop("2305843009213693956", int64_t{0}, int64_t{19}, int64_t{0}) == int64_t{-1}) &&
                                al_equal(xae_t18b_dyn_unnom("|2305843009213693956:step"), "|2305843009213693956:step") &&
                                al_equal(xae_t18b_dyn_unnom("|1152921504606846975:step"), "|1152921504606846975:step") &&
                                (!(al_truthy(xae_type_ok_p(
                                  "vecn:2305843009213693954",
                                  std::vector<AlVal>{int64_t{1}, int64_t{2}},
                                  AlMap{}
                                )))));
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Suite 20 part 4: diamond supertrait canonical DFS pre-order with first-visit deduplication (A, B, D, C).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_t18b_dyn_diamond() {
  return xae_assert_run(
    "t18b-dyn-diamond-dfs-dedup",
    "(trait (D s) (md ((x s)) -> i64))\n     (trait (B s) :super (D s) (mb ((x s)) -> i64))\n     (trait (C s) :super (D s) (mc ((x s)) -> i64))\n     (trait (A s) :super ((B s) (C s)) (ma ((x s)) -> i64))\n     (struct Val (v i64))\n     (impl (D Val) (def md ((x Val)) -> i64 (+ (Val-v x) 100)))\n     (impl (B Val) (def mb ((x Val)) -> i64 (+ (Val-v x) 20)))\n     (impl (C Val) (def mc ((x Val)) -> i64 (+ (Val-v x) 3)))\n     (impl (A Val) (def ma ((x Val)) -> i64 (+ (Val-v x) 1000)))\n     (def raw-len ((x any)) -> i64 (len x))\n     (def raw-at ((x any) (i i64)) -> any (at x i))\n     (let ((d (pack-dyn A (make-Val 1))))\n       (list (raw-len d)\n             (ma d) (mb d) (md d) (mc d)\n             (funcall (raw-at d 2) d)\n             (funcall (raw-at d 3) d)\n             (funcall (raw-at d 4) d)\n             (funcall (raw-at d 5) d)))",
    al_list(
      int64_t{6},
      int64_t{1001},
      int64_t{21},
      int64_t{101},
      int64_t{4},
      int64_t{1001},
      int64_t{21},
      int64_t{101},
      int64_t{4}
    ),
    xae_make_env()
  );
}

/// Suite 20 part 5: static object safety (O1-O4), assoc binding, !dyn ban, pack-dyn static diagnostics,
/// forged literal rejection, and dyn type name reservation.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_t18b_dyn_errors() {
  return al_and(
    xae_assert_err_msg(
      "t18b-dyn-o1-two-tparams",
      "(trait (Conv a b) (cnv ((x a)) -> b))\n       (def f ((d (dyn Conv))) -> i64 0)",
      "Trait error: trait conv is not object safe: it has 2 type parameters (dyn needs exactly one)",
      xae_make_env()
    ),
    [&]() -> AlVal {
      return al_and(
        xae_assert_err_msg(
          "t18b-dyn-o2-not-first-param",
          "(trait (Bad2 s) (m ((k i64) (x s)) -> i64))\n       (def f ((d (dyn Bad2))) -> i64 0)",
          "Trait error: trait bad2 is not object safe: method m does not take Self as its first parameter",
          xae_make_env()
        ),
        [&]() -> AlVal {
          return al_and(
            xae_assert_err_msg(
              "t18b-dyn-o3-self-returned",
              "(trait (Store s) (sput ((x s) (k str)) -> s))\n       (def f ((d (dyn Store))) -> i64 0)",
              "Trait error: trait store is not object safe: method sput mentions Self outside its receiver",
              xae_make_env()
            ),
            [&]() -> AlVal {
              return al_and(
                xae_assert_err_msg(
                  "t18b-dyn-o3-binary-self",
                  "(trait (Eq2 s) (eq2 ((x s) (y s)) -> bool))\n       (def f ((d (dyn Eq2))) -> i64 0)",
                  "Trait error: trait eq2 is not object safe: method eq2 mentions Self outside its receiver",
                  xae_make_env()
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_assert_err_msg(
                      "t18b-dyn-o4-unsafe-super",
                      "(trait (Base s) (mk ((x s)) -> s))\n       (trait (Sub s) :super (Base s) (ok ((x s)) -> i64))\n       (def f ((d (dyn Sub))) -> i64 0)",
                      "Trait error: trait sub is not object safe: supertrait base is not object safe",
                      xae_make_env()
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_assert_err_msg(
                          "t18b-dyn-o4-effect-super",
                          "(trait (Src s !e) (rd ((x s)) -> i64 !e))\n       (trait (Mid s) :super (Src s) (m1 ((x s)) -> i64))\n       (trait (Top s) :super (Mid s) (m2 ((x s)) -> i64))\n       (def f ((d (dyn Top))) -> i64 0)",
                          "Trait error: trait top is not object safe: supertrait src is not object safe",
                          xae_make_env()
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_assert_err_msg(
                              "t18b-dyn-o4-transitive-super",
                              "(trait (Bad s) (mk ((x s)) -> s))\n       (trait (Mid s) :super (Bad s) (m1 ((x s)) -> i64))\n       (trait (Top s) :super (Mid s) (m2 ((x s)) -> i64))\n       (def f ((d (dyn Top))) -> i64 0)",
                              "Trait error: trait top is not object safe: supertrait bad is not object safe",
                              xae_make_env()
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_assert_err_msg(
                                  "t18b-dyn-unbound-assoc",
                                  "(trait (Seq s) (:type Elem) (seq-head ((xs s)) -> (? Elem)))\n       (def f ((d (dyn Seq))) -> i64 0)",
                                  "Type error: (dyn seq) must bind associated type elem used by method seq-head; write (dyn (seq (= (elem) T)))",
                                  xae_make_env()
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_assert_err_msg(
                                      "t18b-dyn-ban-bang-dyn-eff",
                                      "(trait (Source s !e) (rk ((x s)) -> i64 !e))\n       (def f ((d (dyn (Source !dyn)))) -> i64 0)",
                                      "Type error: !dyn is not an effect argument of (dyn source)",
                                      xae_make_env()
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_assert_err_msg(
                                          "t18b-pack-dyn-covariant-mismatch-dead-def",
                                          "(trait (Source s !e) (rk ((x s)) -> i64 !e))\n       (struct Disk (v i64))\n       (impl (Source Disk !fs) (def rk ((x Disk)) -> i64 !fs (Disk-v x)))\n       (def dead () -> (dyn (Source !pure)) (pack-dyn (Source !pure) (make-Disk 1)))\n       42",
                                          "Type error: pack-dyn: impl source for disk has effects !fs incompatible with (dyn (source !pure)) (covariant effect parameter !e)",
                                          xae_make_env()
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_assert_err_msg(
                                              "t18b-pack-dyn-invariant-mismatch",
                                              "(trait (Iter s !e) (each ((x s) (f (fn (i64) i64 !e))) -> i64 !e))\n       (struct Mem (v i64))\n       (impl (Iter Mem) (def each ((x Mem) (f (fn (i64) i64))) -> i64 (funcall f (Mem-v x))))\n       (def dead () -> (dyn (Iter !fs)) (pack-dyn (Iter !fs) (make-Mem 1)))\n       42",
                                              "Type error: pack-dyn: impl iter for mem has effects !pure incompatible with (dyn (iter !fs)) (invariant effect parameter !e)",
                                              xae_make_env()
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_assert_err_msg(
                                                  "t18b-pack-dyn-cached-eff-mismatch",
                                                  "(trait (Source s !e) (rk ((x s)) -> i64 !e))\n       (struct Disk (v i64))\n       (struct (Cached s) (inner s))\n       (impl (Source Disk !fs) (def rk ((x Disk)) -> i64 !fs (Disk-v x)))\n       (impl (s !e :where (Source s !e)) (Source (Cached s) !e)\n         (def rk ((x (Cached s))) -> i64 !e (rk (Cached-inner x))))\n       (def dead () -> (dyn (Source !pure)) (pack-dyn (Source !pure) (make-Cached (make-Disk 1))))\n       42",
                                                  "Type error: pack-dyn: impl source for (cached disk) has effects !fs incompatible with (dyn (source !pure)) (covariant effect parameter !e)",
                                                  xae_make_env()
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_assert_err_msg(
                                                      "t18b-pack-dyn-assoc-mismatch",
                                                      "(trait (Seq s) (:type Elem) (seq-head ((xs s)) -> (? Elem)))\n       (struct IntSeq (v i64))\n       (impl (Seq IntSeq) (:type Elem i64) (def seq-head ((xs IntSeq)) -> (? i64) (IntSeq-v xs)))\n       (def dead () -> (dyn (Seq (= (Elem) str))) (pack-dyn (Seq (= (Elem) str)) (make-IntSeq 1)))\n       42",
                                                      "Type error: pack-dyn: impl seq for intseq binds elem to i64, but (dyn (seq (= (elem) str))) requires str",
                                                      xae_make_env()
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_assert_err_msg(
                                                          "t18b-where-eff-caps-no-leak-rej",
                                                          "(trait (Store s !e) (store-get ((x s) (k str)) -> (? str) !e))\n       (struct Mem (m (map str str)))\n       (impl (Store Mem) (def store-get ((x Mem) (k str)) -> (? str) (get (Mem-m x) k)))\n       (def leak () -> i64 !io (progn (print \"LEAK\") 0))\n       (def (lookup a !e :where (Store a !e)) ((st a) (k str) g) -> str (!fs-ro !e)\n         (progn (funcall g) (let ((v (store-get st k))) (if v v \"\"))))\n       (def main () -> str (!io !fs-ro) (lookup (make-Mem (map \"k\" \"v\")) \"k\" leak))\n       (main)",
                                                          "print requires !io, which the running function does not declare",
                                                          xae_make_env()
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_assert_err_msg(
                                                              "t18b-dyn-forge-literal-rej",
                                                              "(trait (Source s) (rk ((x s)) -> i64))\n       (def dead () (vec '|__struct_ dyn:source| 1 2))\n       42",
                                                              "Type error: dyn values are built only by pack-dyn",
                                                              xae_make_env()
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_assert_err_msg(
                                                                  "t18b-dyn-dual-contra-rej",
                                                                  "(trait (Dual s !e1 !e2) (rdual ((x s) (cb (fn (i64) i64 !e2))) -> i64 !e1))\n       (struct D1 (k i64))\n       (impl (Dual D1 !io !fs) (def rdual ((x D1) (cb (fn (i64) i64 !fs))) -> i64 !io (+ (D1-k x) (funcall cb 1))))\n       (def dead () -> (dyn (Dual !io (!fs !net))) (pack-dyn (Dual !io (!fs !net)) (make-D1 1)))\n       42",
                                                                  "Type error: pack-dyn: impl dual for d1 has effects !fs incompatible with (dyn (dual !io (!fs !net))) (contravariant effect parameter !e2)",
                                                                  xae_make_env()
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_assert_err_msg(
                                                                      "t18b-dyn-unsafe-in-struct",
                                                                      "(trait (Bad s) (mk ((x s)) -> s))\n       (struct Holder (d (dyn Bad)))\n       42",
                                                                      "Trait error: trait bad is not object safe: method mk mentions Self outside its receiver",
                                                                      xae_make_env()
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xae_assert_err_msg(
                                                                          "t18b-dyn-generic-pack-eff-rej",
                                                                          "(trait (Source s !e) (rk ((x s)) -> i64 !e))\n       (def (bad a :where (Source a !fs)) ((x a)) -> (dyn (Source !pure)) (pack-dyn (Source !pure) x))\n       42",
                                                                          "Type error: pack-dyn: impl source for a has effects !fs incompatible with (dyn (source !pure)) (covariant effect parameter !e)",
                                                                          xae_make_env()
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return xae_assert_err_msg(
                                                                            "t18b-dyn-reserved-struct-name",
                                                                            "(struct dyn (x i64))",
                                                                            "Struct error: invalid type name dyn",
                                                                            xae_make_env()
                                                                          );
                                                                        }
                                                                      );
                                                                    }
                                                                  );
                                                                }
                                                              );
                                                            }
                                                          );
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Suite 20 part 5b: pack-dyn receiver inference: the operand shapes the compiler's `xa-tr-builtin-ty` and
/// `xa-tr-quote-ty` type, and the ones both engines refuse.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_t18b_pack_dyn_recv() {
  return al_and(
    xae_assert_err_msg(
      "t18b-pack-dyn-unannotated-operand",
      "(trait (Source s) (rk ((x s)) -> i64))\n       (def f (x) (pack-dyn Source x))\n       42",
      "Type error: pack-dyn needs a statically known receiver type for trait source; annotate the operand",
      xae_make_env()
    ),
    [&]() -> AlVal {
      return al_and(
        xae_assert_run(
          "t18b-pack-dyn-builtin-operand-receivers",
          "(trait (Get a) (get-v ((x a)) -> str))\n       (impl (Get i64) (def get-v ((x i64)) -> str (cat \"i\" (str x))))\n       (impl (Get bool) (def get-v ((x bool)) -> str (if x \"T\" \"F\")))\n       (impl (Get str) (def get-v ((x str)) -> str (cat \"s\" x)))\n       (impl (Get f64) (def get-v ((x f64)) -> str \"f\"))\n       (impl ((a Get)) (Get (list a)) (def get-v ((x (list a))) -> str (cat \"L\" (str (len x)))))\n       (def use ((d (dyn Get))) -> str (get-v d))\n       (defmacro pk1 (e) `(pack-dyn Get (+ ,e 1)))\n       (def f ((n i64) (g f64)) -> (list str)\n         (list (use (pk1 n)) (use (pack-dyn Get (< n 2))) (use (pack-dyn Get (format-sexp n)))\n               (use (pack-dyn Get (- g 1.0))) (use (pack-dyn Get 2.5)) (use (pack-dyn Get (list n n)))\n               (use (pack-dyn Get '7)) (use (pack-dyn Get (fx/ n 2))) (use (pack-dyn Get 't))))\n       (f 5 3.0)",
          al_list("i6", "F", "s5", "f", "f", "L2", "i7", "i2", "T"),
          xae_make_env()
        ),
        [&]() -> AlVal {
          return al_and(
            xae_assert_err_msg(
              "t18b-pack-dyn-mixed-arith-operand",
              "(trait (Get a) (get-v ((x a)) -> i64))\n       (impl (Get i64) (def get-v ((x i64)) -> i64 x))\n       (def f ((n i64) (g f64)) (pack-dyn Get (+ n g)))\n       42",
              "Type error: pack-dyn needs a statically known receiver type for trait get; annotate the operand",
              xae_make_env()
            ),
            [&]() -> AlVal {
              return xae_assert_err_msg(
                "t18b-pack-dyn-quoted-t-is-bool",
                "(trait (Get a) (get-v ((x a)) -> str))\n       (impl (Get sym) (def get-v ((x sym)) -> str \"SYM\"))\n       (def f () (pack-dyn Get 't))\n       42",
                "Type error: type bool does not implement trait get",
                xae_make_env()
              );
            }
          );
        }
      );
    }
  );
}

/// Suite 20 part 6: static (dyn Trait) opacity checks on builtins, type patterns, record patterns, and legal container storage.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_t18b_dyn_opacity() {
  return al_and(
    xae_assert_err_msg(
      "t18b-dyn-opaque-at",
      "(trait (Show s) (sv ((x s)) -> i64)) (def f ((d (dyn Show))) -> any (at d 1)) 0",
      "Type error in f: dyn values are opaque; call a trait method of show",
      xae_make_env()
    ),
    [&]() -> AlVal {
      return al_and(
        xae_assert_err_msg(
          "t18b-dyn-opaque-vec-ref-len-equal-put-vec-set",
          "(trait (Show s) (sv ((x s)) -> i64)) (def f ((d (dyn Show))) -> i64 (len d)) 0",
          "Type error in f: dyn values are opaque; call a trait method of show",
          xae_make_env()
        ),
        [&]() -> AlVal {
          return al_and(
            xae_assert_err_msg(
              "t18b-dyn-opaque-equal",
              "(trait (Show s) (sv ((x s)) -> i64)) (def f ((a (dyn Show)) (b (dyn Show))) -> bool (equal a b)) 0",
              "Type error in f: dyn values are opaque; call a trait method of show",
              xae_make_env()
            ),
            [&]() -> AlVal {
              return al_and(
                xae_assert_err_msg(
                  "t18b-dyn-opaque-vec-set-target",
                  "(trait (Show s) (sv ((x s)) -> i64)) (def f ((d (dyn Show))) -> any (vec-set d 0 1)) 0",
                  "Type error in f: dyn values are opaque; call a trait method of show",
                  xae_make_env()
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_assert_err_msg(
                      "t18b-dyn-opaque-put-key",
                      "(trait (Show s) (sv ((x s)) -> i64)) (def f ((d (dyn Show))) -> any (put (map) d 1)) 0",
                      "Type error in f: dyn values are opaque; call a trait method of show",
                      xae_make_env()
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_assert_err_msg(
                          "t18b-dyn-opaque-tpat-vec",
                          "(trait (Show s) (sv ((x s)) -> i64)) (def f ((d (dyn Show))) -> i64 (match d ((: v vec) 1) (_ 0))) 0",
                          "Type error in f: dyn values are opaque; call a trait method of show",
                          xae_make_env()
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_assert_err_msg(
                              "t18b-dyn-opaque-rec-pat",
                              "(trait (Show s) (sv ((x s)) -> i64)) (def f ((d (dyn Show))) -> i64 (match d ((record (:a x)) x) (_ 0))) 0",
                              "can never match struct: dyn:show",
                              xae_make_env()
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_assert_err_msg(
                                  "t18b-dyn-opaque-tpat-dyn",
                                  "(trait (Show s) (sv ((x s)) -> i64)) (def f ((v any)) -> i64 (match v ((: d (dyn Show)) 1) (_ 0))) 0",
                                  "Match error: type pattern cannot test (dyn show); call a trait method instead",
                                  xae_make_env()
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_assert_err_msg(
                                      "t18b-dyn-opaque-pvec-ref",
                                      "(trait (Show s) (sv ((x s)) -> i64)) (def f ((pv (pvec (dyn Show)))) -> i64 (len (pvec-ref pv 0))) 0",
                                      "Type error in f: dyn values are opaque; call a trait method of show",
                                      xae_make_env()
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_assert_err_msg(
                                          "t18b-dyn-opaque-nested-cons",
                                          "(trait (Show s) (sv ((x s)) -> i64)) (def f ((xs (list (dyn Show)))) -> i64 (match xs ((cons (: v vec) _) 1) (_ 0))) 0",
                                          "Type error in f: dyn values are opaque; call a trait method of show",
                                          xae_make_env()
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_assert_err_msg(
                                              "t18b-dyn-opaque-nested-rec",
                                              "(trait (Show s) (sv ((x s)) -> i64)) (def f ((r (record (:d (dyn Show))))) -> i64 (match r ((record (:d (: v vec))) 1) (_ 0))) 0",
                                              "Type error in f: dyn values are opaque; call a trait method of show",
                                              xae_make_env()
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_assert_err_msg(
                                                  "t18b-dyn-opaque-veclit-pat",
                                                  "(trait (Show s) (sv ((x s)) -> i64)) (def f ((d (dyn Show))) -> i64 (match d (#(a b c) 1) (_ 0))) 0",
                                                  "Type error in f: dyn values are opaque; call a trait method of show",
                                                  xae_make_env()
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_assert_err_msg(
                                                      "t18b-dyn-opaque-veclit-forged-tag",
                                                      "(trait (Show s) (sv ((x s)) -> i64)) (def f ((d (dyn Show))) -> i64 (match d (#(|__struct_ dyn:show| _ _) 1) (_ 0))) 0",
                                                      "Type error: dyn values are built only by pack-dyn",
                                                      xae_make_env()
                                                    ),
                                                    [&]() -> AlVal {
                                                      return xae_assert_run(
                                                        "t18b-dyn-store-in-containers-ok",
                                                        "(trait (Show s) (sv ((x s)) -> i64))\n       (struct Box (n i64))\n       (impl (Show Box) (def sv ((x Box)) -> i64 (Box-n x)))\n       (def run () -> i64\n         (let* ((d (pack-dyn Show (make-Box 7)))\n                (m (put (map \"k\" d) \"k2\" d))\n                (v (vec-set (vec d) 0 d))\n                (xs (list d)))\n           (+ (sv (car xs)) (+ (sv (at v 0)) (sv (get-or m \"k2\" d))))))\n       (run)",
                                                        int64_t{21},
                                                        xae_make_env()
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
}

