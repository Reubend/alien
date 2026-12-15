// [Alien pure view (cpp) | 22 fns, 0 structs | 0 effectful]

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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }

/// Emit the monotonic clock, shard and per-fd record lookups, home locking and re-homing.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_shard_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_monotonic_ns",
    sexp(sexp(al_sym("unused"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">="), al_sym("now"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("now"), int64_t{3}), int64_t{3}),
            al_sym("now")
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("now"), int64_t{3}))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("call-rt"),
          "rt_u64_to_val",
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("now"), int64_t{0}),
            int64_t{0},
            al_sym("now")
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_shard_ptr",
    sexp(sexp(al_sym("fd"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("hp"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_reactor_fdsh_ptr", al_sym("fd"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("hp"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("h"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("hp")),
                  int64_t{0}
                ),
                int64_t{65535}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("h"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
                  int64_t{0}
                ),
                sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("h"), int64_t{1}), int64_t{7})
              )
            )
          )
        )
      )
    ),
    sexp(al_sym("tailcall"), "rt_acr_reactor_default_shard", al_sym("fd"))
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_default_shard",
    sexp(sexp(al_sym("fd"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("ns"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nshards")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("base"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_shard_base")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
          sexp(al_sym("=="), al_sym("base"), int64_t{0})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("-"), al_sym("ns"), int64_t{1})),
          sexp(
            al_sym("nfd"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
              int64_t{0},
              al_sym("fd")
            )
          ),
          sexp(
            al_sym("idx"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ns"), al_sym("mask")), int64_t{0}),
              sexp(al_sym("and"), al_sym("nfd"), al_sym("mask")),
              sexp(al_sym("urem"), al_sym("nfd"), al_sym("ns"))
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("idx"), int64_t{7}))
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_fdsh_ptr",
    sexp(sexp(al_sym("fd"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
        sexp(al_sym(">="), al_sym("fd"), int64_t{1048576})
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("tbl"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("+"),
          sexp(al_sym("+"), al_sym("tbl"), int64_t{16}),
          sexp(al_sym("shl"), al_sym("fd"), int64_t{6})
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_lock_home",
    sexp(sexp(al_sym("fd"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("hp"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_reactor_fdsh_ptr", al_sym("fd"))
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sp"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_reactor_shard_ptr", al_sym("fd"))
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sp")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_reactor_shard_ptr", al_sym("fd")),
                al_sym("sp")
              ),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{64}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_acr_reactor_claim_fallback", al_sym("hp")),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("sp"))
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sp"))
        )
      )
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_claim_fallback",
    sexp(sexp(al_sym("hp"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("hp"), int64_t{0}),
      sexp(al_sym("ret"), int64_t{1})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("cell"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("hp")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("cell"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cell"), int64_t{65535}), int64_t{0}),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("let-mv"),
      sexp(sexp(al_sym("_seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
      sexp(
        al_sym("cas"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("hp")),
        int64_t{0},
        int64_t{0},
        int64_t{16777216}
      ),
      sexp(al_sym("ret"), sexp(al_sym("if"), al_sym("ok"), int64_t{1}, int64_t{0}))
    )
  ), sexp(al_sym("routine"), "rt_acr_reactor_rehome", sexp(
    sexp(al_sym("sp"), al_sym("i64")),
    sexp(al_sym("fd"), al_sym("i64")),
    sexp(al_sym("hp"), al_sym("i64")),
    sexp(al_sym("cell"), al_sym("i64")),
    sexp(al_sym("want"), al_sym("i64")),
    sexp(al_sym("local_p"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("base"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), al_sym("base"), int64_t{0}),
      sexp(
        al_sym(">"),
        al_sym("want"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
          int64_t{0}
        )
      )
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(
        al_sym("=="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{64}),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{40}),
        int64_t{0}
      )
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_acr_reactor_fdwt_ptr", al_sym("fd"))),
        int64_t{0}
      ),
      int64_t{0}
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(al_sym("call"), "rt_acr_uring_handoff_locked", al_sym("sp")),
      int64_t{0}
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(al_sym("call"), "rt_acr_upb_pinned", al_sym("sp"), al_sym("fd")),
      int64_t{0}
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("stp"),
        al_sym("i64"),
        sexp(al_sym("call"), "rt_acr_reactor_fdst_ptr", al_sym("fd"))
      ),
      sexp(
        al_sym("wt"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("stp")),
          int64_t{24}
        )
      ),
      sexp(
        al_sym("st"),
        al_sym("i64"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("stp")), int64_t{0})
        )
      ),
      sexp(
        al_sym("r"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{64}),
            int64_t{0}
          ),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{48})
        )
      ),
      sexp(
        al_sym("nsb"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("want"), int64_t{0}),
          sexp(al_sym("call"), "rt_acr_reactor_default_shard", al_sym("fd")),
          sexp(
            al_sym("+"),
            al_sym("base"),
            sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("want"), int64_t{1}), int64_t{7})
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("wt"), int64_t{0}),
        sexp(al_sym("!="), al_sym("want"), int64_t{0})
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cell"), int64_t{16711680}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hp")),
              int64_t{0},
              sexp(al_sym("+"), al_sym("cell"), int64_t{65536})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{64}),
              int64_t{0}
            ),
            sexp(
              al_sym(">"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("nsb")),
                int64_t{32}
              ),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{32}),
                int64_t{1}
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("wt"), int64_t{0}),
        sexp(
          al_sym("!="),
          sexp(al_sym("call"), "rt_acr_uring_forget_locked", al_sym("sp"), al_sym("fd")),
          int64_t{0}
        )
      ),
      sexp(al_sym("ret"), int64_t{3})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("!="), al_sym("wt"), int64_t{0}),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("r"), int64_t{0}),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("st"), int64_t{128}), int64_t{0})
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("stp")),
          int64_t{0},
          sexp(
            al_sym("trunc"),
            al_sym("i32"),
            sexp(
              al_sym("or"),
              sexp(al_sym("and"), al_sym("st"), int64_t{-224}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{296}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{288})
                  )
                ),
                int64_t{32},
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("stp")),
          int64_t{4},
          sexp(
            al_sym("trunc"),
            al_sym("i32"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("stp")), int64_t{4})
              ),
              int64_t{1}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("wt"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("hp")),
          int64_t{0},
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("want"), int64_t{0}),
            int64_t{16777216},
            al_sym("want")
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("st"), int64_t{128}), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("nws"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("want"), int64_t{0}),
            sexp(al_sym("<="), al_sym("nws"), int64_t{1}),
            sexp(al_sym("!="), al_sym("local_p"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hp")),
              int64_t{0},
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("want"), int64_t{0}),
                int64_t{16777216},
                al_sym("want")
              )
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{64}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("hp")),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("urem"),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_home_rr")),
                int64_t{0},
                int64_t{1}
              ),
              al_sym("nws")
            ),
            int64_t{1}
          )
        ),
        sexp(al_sym("ret"), int64_t{2})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("want"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(al_sym("and"), al_sym("cell"), int64_t{16711680}),
            int64_t{196608}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hp")),
              int64_t{0},
              sexp(al_sym("+"), al_sym("cell"), int64_t{65536})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{64}),
              int64_t{0}
            ),
            sexp(
              al_sym(">"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("nsb")),
                int64_t{32}
              ),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{32}),
                int64_t{1}
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("held"), al_sym("i64"), int64_t{0})),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("want"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("nsb")),
          sexp(al_sym("set!"), al_sym("held"), int64_t{1})
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("_seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
          sexp(
            al_sym("cas"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("nsb")),
            int64_t{0},
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("set!"), al_sym("held"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("held"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ev"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(
            al_sym("g1"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("st"), int64_t{8}), int64_t{1}),
              int64_t{16777215}
            )
          ),
          sexp(
            al_sym("gen"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("g1"), int64_t{0}),
              int64_t{1},
              al_sym("g1")
            )
          ),
          sexp(
            al_sym("epfd"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("nsb")), int64_t{8})
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_reactor_pack_ev",
          al_sym("ev"),
          int64_t{2147491847LL},
          sexp(
            al_sym("or"),
            sexp(al_sym("shl"), al_sym("gen"), int64_t{32}),
            sexp(al_sym("+"), al_sym("fd"), int64_t{1})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_sys_epoll_ctl",
                al_sym("epfd"),
                int64_t{1},
                al_sym("fd"),
                al_sym("ev")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-17}),
            sexp(
              al_sym("set!"),
              al_sym("rc"),
              sexp(
                al_sym("call"),
                "rt_acr_sys_epoll_ctl",
                al_sym("epfd"),
                int64_t{3},
                al_sym("fd"),
                al_sym("ev")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("nsb")),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("call"),
          "rt_acr_sys_epoll_ctl",
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{8}),
          int64_t{2},
          al_sym("fd"),
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("stp")),
          int64_t{0},
          sexp(
            al_sym("trunc"),
            al_sym("i32"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shl"), al_sym("gen"), int64_t{8}),
              sexp(al_sym("and"), al_sym("st"), int64_t{255})
            )
          )
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("hp")),
        int64_t{0},
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("want"), int64_t{0}),
          int64_t{16777216},
          al_sym("want")
        )
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("nsb")),
      sexp(al_sym("ret"), int64_t{1})
    )
  ))));
}

/// Emit route locking for shard selection and re-homing.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_route_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_reactor_lock_route", sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("persist"), al_sym("i64"))), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("fdst"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<"), al_sym("fd"), int64_t{1048576}),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
          int64_t{0}
        ),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("hp"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fdst"), int64_t{0}),
        sexp(
          al_sym("+"),
          sexp(al_sym("+"), al_sym("fdst"), int64_t{16}),
          sexp(al_sym("shl"), al_sym("fd"), int64_t{6})
        ),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("cw"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("persist"), int64_t{0}),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
          ),
          int64_t{0}
        ),
        int64_t{0}
      )
    ),
    sexp(al_sym("moves"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("!="), al_sym("cw"), int64_t{0}),
      sexp(al_sym("!="), al_sym("hp"), int64_t{0})
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("cell0"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("hp")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("want0"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("shs0"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("cell0"), al_sym("want0")),
          sexp(al_sym("!="), al_sym("shs0"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sp0"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("shs0"),
                sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("want0"), int64_t{1}), int64_t{7})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("xchg"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp0")),
                int64_t{0},
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sp0"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("hp")),
                int64_t{0}
              ),
              al_sym("want0")
            ),
            sexp(al_sym("ret"), al_sym("sp0"))
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sp0")),
            int64_t{0},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("cell0"), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("nws"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("want"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("nws"), int64_t{1}),
                  sexp(al_sym("!="), al_sym("persist"), int64_t{2})
                ),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("urem"),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_home_rr")),
                      int64_t{0},
                      int64_t{1}
                    ),
                    al_sym("nws")
                  ),
                  int64_t{1}
                ),
                al_sym("want0")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("shs0"), int64_t{0}),
              sexp(al_sym("<="), al_sym("want"), al_sym("nws"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("shs0"),
                    sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("want"), int64_t{1}), int64_t{7})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("xchg"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sp")),
                    int64_t{0},
                    int64_t{1}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sp"))
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("_seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                sexp(
                  al_sym("cas"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("hp")),
                  int64_t{0},
                  int64_t{0},
                  al_sym("want")
                ),
                sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret"), al_sym("sp")))
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{0},
                int64_t{0}
              )
            )
          )
        )
      )
    )
  ), sexp(al_sym("while"), sexp(al_sym("=="), int64_t{1}, int64_t{1}), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("tag"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("hp"), int64_t{0}),
          int64_t{0},
          sexp(
            al_sym("and"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hp")),
              int64_t{0}
            ),
            int64_t{65535}
          )
        )
      ),
      sexp(
        al_sym("shs"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tag"), int64_t{0}),
          int64_t{0},
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("sp"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tag"), int64_t{0}),
          sexp(al_sym("call"), "rt_acr_reactor_default_shard", al_sym("fd")),
          sexp(
            al_sym("+"),
            al_sym("shs"),
            sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("tag"), int64_t{1}), int64_t{7})
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("xchg"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sp")),
          int64_t{0},
          int64_t{1}
        ),
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sp"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("tag"), int64_t{0}),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_acr_reactor_claim_fallback", al_sym("hp")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sp")),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("cell"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("hp"), int64_t{0}),
            int64_t{0},
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hp")),
              int64_t{0}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cell"), int64_t{65535}), al_sym("tag")),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{64}),
            al_sym("tag")
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("hp"), int64_t{0}),
              sexp(al_sym(">="), al_sym("moves"), int64_t{2}),
              sexp(al_sym("=="), al_sym("persist"), int64_t{0})
            ),
            sexp(al_sym("ret"), al_sym("sp"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cw"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("workers"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("tag"), int64_t{1}),
                  sexp(al_sym("!="), al_sym("workers"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
                      int64_t{0}
                    ),
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("workers")),
                      int64_t{176}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rh"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_reactor_rehome",
                        al_sym("sp"),
                        al_sym("fd"),
                        al_sym("hp"),
                        al_sym("cell"),
                        int64_t{0},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("rh"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sp")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("rh"), int64_t{3}),
                        sexp(al_sym("call-void"), "rt_acr_uring_retire", al_sym("sp")),
                        sexp(al_sym("set!"), al_sym("moves"), sexp(al_sym("+"), al_sym("moves"), int64_t{1}))
                      ),
                      sexp(al_sym("continue"))
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("sp"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("want"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72}),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("want"), al_sym("tag")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("cell"), al_sym("tag")),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("hp")),
                    int64_t{0},
                    al_sym("tag")
                  )
                ),
                sexp(al_sym("ret"), al_sym("sp"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rh"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_reactor_rehome",
                    al_sym("sp"),
                    al_sym("fd"),
                    al_sym("hp"),
                    al_sym("cell"),
                    al_sym("want"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("persist"), int64_t{2}),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rh"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("sp"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rh"), int64_t{3}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sp")),
                  sexp(al_sym("call-void"), "rt_acr_uring_retire", al_sym("sp")),
                  sexp(al_sym("continue"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("moves"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rh"), int64_t{2}),
                  int64_t{2},
                  sexp(al_sym("+"), al_sym("moves"), int64_t{1})
                )
              )
            )
          )
        )
      )
    ),
    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sp"))
  ))), sexp(al_sym("ret"), int64_t{0})));
}

/// Emit epoll event packing and the indexed deadline min-heap.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_heap_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_pack_ev",
      sexp(
        sexp(al_sym("ev_ptr"), al_sym("i64")),
        sexp(al_sym("ev_mask"), al_sym("i64")),
        sexp(al_sym("data_val"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        sexp(al_sym("i64->ptr"), al_sym("ev_ptr")),
        int64_t{0},
        sexp(al_sym("trunc"), al_sym("i32"), al_sym("ev_mask"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ev_ptr")),
          int64_t{4},
          al_sym("data_val")
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("ev_ptr")),
            int64_t{4},
            sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ev_ptr")),
            int64_t{8},
            al_sym("data_val")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_fdwt_ptr",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(al_sym(">="), al_sym("fd"), int64_t{1048576})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tbl"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), al_sym("tbl"), int64_t{8}),
            sexp(al_sym("shl"), al_sym("fd"), int64_t{6})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_heap_place",
      sexp(
        sexp(al_sym("hp"), al_sym("i64")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("dl"), al_sym("i64")),
        sexp(al_sym("w"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("hp"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{0},
          al_sym("dl")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{8},
          al_sym("w")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{88},
          sexp(al_sym("+"), al_sym("i"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_heap_up",
      sexp(
        sexp(al_sym("hp"), al_sym("i64")),
        sexp(al_sym("i0"), al_sym("i64")),
        sexp(al_sym("dl"), al_sym("i64")),
        sexp(al_sym("w"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), al_sym("i0"))),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("i"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("i"), int64_t{1}), int64_t{1})
              ),
              sexp(
                al_sym("pe"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("hp"), sexp(al_sym("shl"), al_sym("p"), int64_t{4}))
              ),
              sexp(
                al_sym("pdl"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pe")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("pdl"), al_sym("dl")),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_reactor_heap_place",
              al_sym("hp"),
              al_sym("i"),
              al_sym("pdl"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pe")), int64_t{8})
            ),
            sexp(al_sym("set!"), al_sym("i"), al_sym("p"))
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_reactor_heap_place",
          al_sym("hp"),
          al_sym("i"),
          al_sym("dl"),
          al_sym("w")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_heap_down",
      sexp(
        sexp(al_sym("hp"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("i0"), al_sym("i64")),
        sexp(al_sym("dl"), al_sym("i64")),
        sexp(al_sym("w"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), al_sym("i0"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("i"), int64_t{1}), int64_t{1})
              )
            ),
            sexp(al_sym("if"), sexp(al_sym(">="), al_sym("c"), al_sym("n")), sexp(al_sym("break"))),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cdl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("hp"), sexp(al_sym("shl"), al_sym("c"), int64_t{4}))
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("c"), int64_t{1}), al_sym("n")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rdl"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            al_sym("hp"),
                            sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("c"), int64_t{1}), int64_t{4})
                          )
                        ),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("rdl"), al_sym("cdl")),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1})),
                      sexp(al_sym("set!"), al_sym("cdl"), al_sym("rdl"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("dl"), al_sym("cdl")),
                sexp(al_sym("break"))
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_reactor_heap_place",
                al_sym("hp"),
                al_sym("i"),
                al_sym("cdl"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("hp"), sexp(al_sym("shl"), al_sym("c"), int64_t{4}))
                  ),
                  int64_t{8}
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), al_sym("c"))
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_reactor_heap_place",
          al_sym("hp"),
          al_sym("i"),
          al_sym("dl"),
          al_sym("w")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_heap_push",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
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
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{104}
            )
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{112}
            )
          ),
          sexp(
            al_sym("hp"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{96})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("n"), al_sym("cap")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ncap"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("cap"), int64_t{0}),
                  int64_t{256},
                  sexp(al_sym("shl"), al_sym("cap"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("ncap"), int64_t{268435456}),
              sexp(al_sym("ret"), int64_t{-12})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("mmap"),
                    int64_t{0},
                    sexp(al_sym("shl"), al_sym("ncap"), int64_t{4}),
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
                  sexp(al_sym("<="), al_sym("nb"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("nb"), int64_t{-4096})
                ),
                sexp(al_sym("ret"), int64_t{-12})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("nb")),
                  sexp(al_sym("i64->ptr"), al_sym("hp")),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{4})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("hp"), int64_t{0}),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  al_sym("hp"),
                  sexp(al_sym("shl"), al_sym("cap"), int64_t{4})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{96},
                al_sym("nb")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{112},
                al_sym("ncap")
              ),
              sexp(al_sym("set!"), al_sym("hp"), al_sym("nb"))
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sb")),
          int64_t{104},
          sexp(al_sym("+"), al_sym("n"), int64_t{1})
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_reactor_heap_up",
          al_sym("hp"),
          al_sym("n"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{32}),
          al_sym("w")
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Emit heap removal, waiter link/unlink and one-shot rearm or delete.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_link_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_heap_remove",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{88})
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{104}
            )
          ),
          sexp(
            al_sym("hp"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{96})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("hi"), int64_t{0}),
            sexp(al_sym(">"), al_sym("hi"), al_sym("cnt"))
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("hp"),
                  sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("hi"), int64_t{1}), int64_t{4})
                )
              ),
              int64_t{8}
            ),
            al_sym("w")
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), int64_t{1})),
            sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{104},
            al_sym("n")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("hint"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64}),
                      int64_t{0}
                    ),
                    int64_t{32},
                    int64_t{40}
                  )
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), al_sym("hint"))),
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("i"), al_sym("n")), sexp(al_sym("ret"))),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("le"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("hp"), sexp(al_sym("shl"), al_sym("n"), int64_t{4}))
              ),
              sexp(
                al_sym("ldl"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("le")), int64_t{0})
              ),
              sexp(
                al_sym("lw"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("le")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("i"), int64_t{0}),
                sexp(
                  al_sym("<"),
                  al_sym("ldl"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        al_sym("hp"),
                        sexp(
                          al_sym("shl"),
                          sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("i"), int64_t{1}), int64_t{1}),
                          int64_t{4}
                        )
                      )
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_reactor_heap_up",
                al_sym("hp"),
                al_sym("i"),
                al_sym("ldl"),
                al_sym("lw")
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_reactor_heap_down",
                al_sym("hp"),
                al_sym("n"),
                al_sym("i"),
                al_sym("ldl"),
                al_sym("lw")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_link_locked",
      sexp(sexp(al_sym("whd"), al_sym("i64")), sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("old_hd"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("whd")), int64_t{0})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{0},
          al_sym("old_hd")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{8},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("old_hd"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("old_hd")),
            int64_t{8},
            al_sym("w")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("whd")),
          int64_t{0},
          al_sym("w")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{120},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{128},
          int64_t{0}
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("wfd"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
            ),
            sexp(
              al_sym("fdst"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("wfd"), int64_t{1048576}),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("wp"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("fdst"), int64_t{0}),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("fdst"), int64_t{8}),
                  sexp(al_sym("shl"), al_sym("wfd"), int64_t{6})
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("wp"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fh"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wp")), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{120},
                al_sym("fh")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("fh"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("fh")),
                  int64_t{128},
                  al_sym("w")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("wp")),
                int64_t{0},
                al_sym("w")
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("-"), al_sym("whd"), int64_t{24})),
          sexp(
            al_sym("owner"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("owner"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cw"),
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
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("cw"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72}),
                    int64_t{1}
                  ),
                  al_sym("owner")
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{32},
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{32}),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{32},
                int64_t{1}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_unlink_locked",
      sexp(sexp(al_sym("whd"), al_sym("i64")), sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{88}),
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_reactor_heap_remove",
          sexp(al_sym("-"), al_sym("whd"), int64_t{24}),
          al_sym("w")
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nxt"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{0})
          ),
          sexp(
            al_sym("prv"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{8})
          ),
          sexp(
            al_sym("wfd"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
          ),
          sexp(
            al_sym("fdst"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("wfd"), int64_t{1048576}),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("wp"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("fdst"), int64_t{0}),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("fdst"), int64_t{8}),
                sexp(al_sym("shl"), al_sym("wfd"), int64_t{6})
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("prv"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("prv")),
            int64_t{0},
            al_sym("nxt")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("whd")),
            int64_t{0},
            al_sym("nxt")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("nxt"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("nxt")),
            int64_t{8},
            al_sym("prv")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("wp"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fn"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{120})
              ),
              sexp(
                al_sym("fp"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{128})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("fp"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{120},
                al_sym("fn")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wp")), int64_t{0}),
                  al_sym("w")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("wp")),
                  int64_t{0},
                  al_sym("fn")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("fn"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fn")),
                int64_t{128},
                al_sym("fp")
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{8},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{120},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{128},
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("-"), al_sym("whd"), int64_t{24}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64}),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ring"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
                ),
                sexp(
                  al_sym("remaining"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{32}),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ring"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ring")),
                        int64_t{280}
                      ),
                      al_sym("w")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ring")),
                      int64_t{280},
                      al_sym("nxt")
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                      int64_t{6}
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ring")),
                      int64_t{4200},
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("remaining"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sb")),
                    int64_t{80},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sb")),
                    int64_t{40},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{32},
                al_sym("remaining")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_fd_iter",
      sexp(sexp(al_sym("whd"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("wp"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_reactor_fdwt_ptr", al_sym("fd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wp"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("whd")), int64_t{0}),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wp")), int64_t{0}),
          int64_t{120}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_rearm_or_del_locked",
      sexp(
        sexp(al_sym("whd"), al_sym("i64")),
        sexp(al_sym("epfd"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("<"), al_sym("fd"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("c0"), al_sym("i64")), sexp(al_sym("noff"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_acr_reactor_fd_iter", al_sym("whd"), al_sym("fd")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), al_sym("c0")),
            sexp(al_sym("mask"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("rep"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{16}
                  ),
                  al_sym("fd")
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{112}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("mask"),
                  sexp(
                    al_sym("or"),
                    al_sym("mask"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{24}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rep"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("rep"), al_sym("cur"))
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("noff"))),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rep"), int64_t{0}),
            sexp(
              al_sym("call"),
              "rt_acr_sys_epoll_ctl",
              al_sym("epfd"),
              int64_t{2},
              al_sym("fd"),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ev_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_reactor_pack_ev",
                al_sym("ev_i"),
                sexp(al_sym("or"), al_sym("mask"), int64_t{1073741824}),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("rep")),
                      int64_t{136}
                    ),
                    int64_t{32}
                  ),
                  sexp(al_sym("+"), al_sym("fd"), int64_t{1})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_sys_epoll_ctl",
                      al_sym("epfd"),
                      int64_t{3},
                      al_sym("fd"),
                      al_sym("ev_i")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{-2}),
                  sexp(
                    al_sym("call"),
                    "rt_acr_sys_epoll_ctl",
                    al_sym("epfd"),
                    int64_t{1},
                    al_sym("fd"),
                    al_sym("ev_i")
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

/// Emit fd state/epoch pointers, edge-trigger checks, wake lists and the timed epoll wait.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_fdst_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_fdst_ptr",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(al_sym(">="), al_sym("fd"), int64_t{1048576})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tbl"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("fd"), int64_t{6}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_fdep_ptr",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(al_sym(">="), al_sym("fd"), int64_t{1048576})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tbl"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), al_sym("tbl"), int64_t{4}),
            sexp(al_sym("shl"), al_sym("fd"), int64_t{6})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_fd_et_locked",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_reactor_fdst_ptr", al_sym("fd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sp"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
                ),
                int64_t{128}
              ),
              int64_t{0}
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_wake_list",
      sexp(sexp(al_sym("wake_head"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cur"), al_sym("i64"), al_sym("wake_head"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(
                al_sym("act"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{40}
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
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{56},
              int64_t{1}
            ),
            sexp(al_sym("call-void"), "rt_acr_wake_from_io", al_sym("act")),
            sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act")),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_timeout_ns",
      sexp(sexp(al_sym("dl"), al_sym("i64")), sexp(al_sym("now"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dl"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("now"), int64_t{0}),
          sexp(al_sym("<="), al_sym("dl"), al_sym("now"))
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("-"), al_sym("dl"), al_sym("now")))),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("d"), int64_t{1000000000}),
            int64_t{1000000000},
            al_sym("d")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_epoll_wait",
      sexp(
        sexp(al_sym("epfd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ts"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_acr_sys_epoll_pwait",
              al_sym("epfd"),
              al_sym("buf"),
              int64_t{64},
              al_sym("ns"),
              int64_t{0},
              int64_t{8}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_acr_sys_epoll_pwait",
            al_sym("epfd"),
            al_sym("buf"),
            int64_t{64},
            sexp(al_sym("sdiv"), sexp(al_sym("+"), al_sym("ns"), int64_t{999999}), int64_t{1000000}),
            int64_t{0},
            int64_t{8}
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_acr_sys_epoll_pwait",
              al_sym("epfd"),
              al_sym("buf"),
              int64_t{64},
              al_sym("ns"),
              int64_t{0},
              int64_t{8}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("ns"), int64_t{10000000}),
            sexp(
              al_sym("tailcall"),
              "rt_acr_sys_epoll_pwait",
              al_sym("epfd"),
              al_sym("buf"),
              int64_t{64},
              sexp(al_sym("sdiv"), sexp(al_sym("+"), al_sym("ns"), int64_t{999999}), int64_t{1000000}),
              int64_t{0},
              int64_t{8}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("disabled"),
                al_sym("i64"),
                sexp(al_sym("sym-addr"), "acr_reactor_no_pwait2")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("disabled")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sec"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("ns"), int64_t{1000000000}),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ts")),
                  int64_t{0},
                  al_sym("sec")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ts")),
                  int64_t{8},
                  sexp(al_sym("-"), al_sym("ns"), sexp(al_sym("*"), al_sym("sec"), int64_t{1000000000}))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_sys_epoll_pwait2",
                        al_sym("epfd"),
                        al_sym("buf"),
                        int64_t{64},
                        al_sym("ts"),
                        int64_t{0},
                        int64_t{8}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("rc"), int64_t{-38}),
                      sexp(al_sym("!="), al_sym("rc"), int64_t{-1}),
                      sexp(al_sym("!="), al_sym("rc"), int64_t{-13})
                    ),
                    sexp(al_sym("ret"), al_sym("rc"))
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("disabled")),
                    int64_t{0},
                    int64_t{1}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_acr_sys_epoll_pwait",
            al_sym("epfd"),
            al_sym("buf"),
            int64_t{64},
            sexp(al_sym("sdiv"), sexp(al_sym("+"), al_sym("ns"), int64_t{999999}), int64_t{1000000}),
            int64_t{0},
            int64_t{8}
          )
        )
      )
    )
  );
}

/// Emit bounded hit-adaptive active-worker epoll micro-recheck before OS sleep.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_repoll_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_epoll_repoll",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("epfd"), al_sym("i64")),
        sexp(al_sym("ev_buf"), al_sym("i64")),
        sexp(al_sym("self_act"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("stc"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
          ),
          sexp(
            al_sym("bud"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128088})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("bud"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("pc"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128096})),
                    int64_t{0}
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128096})),
              int64_t{0},
              al_sym("pc")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pc"), int64_t{15}), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("bud"), int64_t{1})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("r"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("r"), al_sym("bud")),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("acr-lib"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_stopping")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("s"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("s"), int64_t{24}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{8}
                      ),
                      int64_t{0}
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
                    ),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{130304})),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("self_act")),
                        int64_t{216}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("self_act")),
                        int64_t{192}
                      ),
                      int64_t{2}
                    )
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(al_sym("spin-hint")),
                sexp(al_sym("spin-hint")),
                sexp(al_sym("spin-hint")),
                sexp(al_sym("spin-hint")),
                sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), int64_t{4}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_sys_epoll_pwait",
                    al_sym("epfd"),
                    al_sym("ev_buf"),
                    int64_t{64},
                    int64_t{0},
                    int64_t{0},
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128088})),
                    int64_t{0},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("bud"), int64_t{3}),
                      sexp(al_sym("+"), al_sym("bud"), int64_t{1}),
                      int64_t{3}
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("n"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("n"))
              )
            ),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128088})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_arm_rel_idle",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("sh"), al_sym("i64")),
        sexp(al_sym("stc"), al_sym("i64")),
        sexp(al_sym("is_own"), al_sym("i64")),
        sexp(al_sym("take_first"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("now2"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("is_own"), int64_t{0}),
            sexp(al_sym(">"), al_sym("now2"), int64_t{0}),
            sexp(
              al_sym(">"),
              al_sym("now2"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126464})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126464})),
            int64_t{0},
            al_sym("now2")
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sh")),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("_nx"), al_sym("i64")), sexp(al_sym("wake"), al_sym("i64"))),
          sexp(
            al_sym("call"),
            "rt_acr_reactor_expire_locked",
            al_sym("sh"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("now2"), int64_t{0}),
              int64_t{9223372036854775807LL},
              al_sym("now2")
            ),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sh")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("is_own"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("wake"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("call"),
                "rt_acr_wake_batch_on_worker",
                al_sym("w"),
                al_sym("wake"),
                al_sym("take_first")
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    )
  );
}

/// Emit shard polling and the stalled-peer probe.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_poll_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_reactor_poll_shard_ex", sexp(
    sexp(al_sym("w"), al_sym("i64")),
    sexp(al_sym("sid"), al_sym("i64")),
    sexp(al_sym("blocking"), al_sym("i64")),
    sexp(al_sym("timer_dl"), al_sym("i64")),
    sexp(al_sym("take_first"), al_sym("i64")),
    sexp(al_sym("out_act"), al_sym("i64"))
  ), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("shs"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
        int64_t{0}
      )
    )
  ), sexp(al_sym("if"), sexp(al_sym("=="), al_sym("shs"), int64_t{0}), sexp(al_sym("ret"))), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("nsh"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("<"), al_sym("sid"), int64_t{0}),
      sexp(al_sym(">="), al_sym("sid"), al_sym("nsh"))
    ),
    sexp(al_sym("ret"))
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("sh"),
      al_sym("i64"),
      sexp(al_sym("+"), al_sym("shs"), sexp(al_sym("shl"), al_sym("sid"), int64_t{7}))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(
        al_sym("<="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sh")),
          int64_t{32}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sh")),
          int64_t{48}
        ),
        int64_t{0}
      )
    ),
    sexp(al_sym("ret"))
  ), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("held"), al_sym("i64"), int64_t{0})),
    sexp(
      al_sym("while"),
      sexp(al_sym("=="), al_sym("held"), int64_t{0}),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("_old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
        sexp(
          al_sym("cas"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sh")),
          int64_t{88},
          int64_t{0},
          int64_t{1}
        ),
        sexp(
          al_sym("if"),
          al_sym("ok"),
          sexp(al_sym("set!"), al_sym("held"), int64_t{1}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("blocking"), int64_t{0}),
            sexp(al_sym("ret")),
            sexp(al_sym("spin-hint"))
          )
        )
      )
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("first_act"), al_sym("i64"), int64_t{0}),
      sexp(
        al_sym("ndl"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sh")),
          int64_t{40}
        )
      ),
      sexp(
        al_sym("is_own"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            al_sym("sid"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72})
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("stc"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
      ),
      sexp(
        al_sym("def_rel"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sh")),
                int64_t{80}
              ),
              int64_t{2}
            ),
            int64_t{0}
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("need_clk"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("ndl"), int64_t{0}),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("blocking"), int64_t{0}),
              sexp(
                al_sym("or"),
                sexp(al_sym(">"), al_sym("timer_dl"), int64_t{0}),
                sexp(al_sym("!="), al_sym("def_rel"), int64_t{0})
              )
            ),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("def_rel"), int64_t{0}),
              sexp(al_sym("=="), al_sym("is_own"), int64_t{0})
            )
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(al_sym("now"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("arm_now"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("ns"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("do_wait"), al_sym("i64"), int64_t{1})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("need_clk"), int64_t{0}),
        sexp(al_sym("!="), al_sym("def_rel"), int64_t{0}),
        sexp(al_sym("!="), al_sym("is_own"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pc_d"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128104})),
                int64_t{0}
              ),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128104})),
          int64_t{0},
          al_sym("pc_d")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pc_d"), int64_t{3}), int64_t{0}),
            sexp(
              al_sym("<="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
                int64_t{0}
              ),
              int64_t{1}
            )
          ),
          sexp(al_sym("set!"), al_sym("need_clk"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("need_clk"), int64_t{0}),
      sexp(al_sym("set!"), al_sym("now"), sexp(al_sym("call"), "rt_acr_now_ns"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("is_own"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("now"), int64_t{0}),
            sexp(
              al_sym(">"),
              al_sym("now"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126464})),
                int64_t{0}
              )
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
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("def_rel"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("need_clk"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("t0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("t0"), int64_t{1}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("now"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
                    int64_t{0},
                    al_sym("now")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("now"), al_sym("t0")),
                    sexp(al_sym(">="), sexp(al_sym("-"), al_sym("now"), al_sym("t0")), int64_t{12000000})
                  ),
                  sexp(al_sym("set!"), al_sym("arm_now"), int64_t{1})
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
          sexp(al_sym("!="), al_sym("def_rel"), int64_t{0}),
          sexp(al_sym("=="), al_sym("blocking"), int64_t{0})
        ),
        sexp(al_sym("set!"), al_sym("arm_now"), int64_t{1})
      )
    ),
    sexp(
      al_sym("while"),
      sexp(
        al_sym("or"),
        sexp(al_sym("!="), al_sym("arm_now"), int64_t{0}),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("ndl"), int64_t{0}),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("now"), int64_t{0}),
            sexp(al_sym(">="), al_sym("now"), al_sym("ndl"))
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("arm_now"), int64_t{0}),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sh")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("next"), al_sym("i64")), sexp(al_sym("wake"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_acr_reactor_expire_locked",
          al_sym("sh"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("now"), int64_t{0}),
            int64_t{9223372036854775807LL},
            al_sym("now")
          ),
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sh")),
        sexp(al_sym("set!"), al_sym("ndl"), al_sym("next")),
        sexp(al_sym("set!"), al_sym("def_rel"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("is_own"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("wake"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("first"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_wake_batch_on_worker",
                  al_sym("w"),
                  al_sym("wake"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("first_act"), int64_t{0}),
                    al_sym("take_first"),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("first"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("first_act"), al_sym("first"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("first_act"), int64_t{0}),
        sexp(al_sym("!="), al_sym("do_wait"), int64_t{0}),
        sexp(al_sym("!="), al_sym("blocking"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cap_rel"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("def_rel"), int64_t{0}),
                sexp(al_sym(">"), al_sym("now"), int64_t{0})
              ),
              sexp(al_sym("+"), al_sym("now"), int64_t{2000000}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("eff_ndl"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("cap_rel"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("ndl"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("cap_rel"), al_sym("ndl"))
                )
              ),
              al_sym("cap_rel"),
              al_sym("ndl")
            )
          ),
          sexp(
            al_sym("early"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("timer_dl"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("eff_ndl"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("timer_dl"), al_sym("eff_ndl"))
                )
              ),
              al_sym("timer_dl"),
              al_sym("eff_ndl")
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("ns"),
          sexp(al_sym("call"), "rt_acr_reactor_timeout_ns", al_sym("early"), al_sym("now"))
        ),
        sexp(
          al_sym("xchg"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sh")),
          int64_t{72},
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("ns"), int64_t{0}),
            int64_t{0},
            sexp(
              al_sym("+"),
              al_sym("now"),
              sexp(
                al_sym("*"),
                sexp(al_sym("sdiv"), sexp(al_sym("+"), al_sym("ns"), int64_t{999999}), int64_t{1000000}),
                int64_t{1000000}
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ndl2"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sh")),
                int64_t{40}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("ndl2"), int64_t{0}),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("early"), int64_t{0}),
                sexp(al_sym("<"), al_sym("ndl2"), al_sym("early"))
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("now"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("now"), sexp(al_sym("call"), "rt_acr_now_ns"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("ns"),
                sexp(al_sym("call"), "rt_acr_reactor_timeout_ns", al_sym("ndl2"), al_sym("now"))
              ),
              sexp(
                al_sym("xchg"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sh")),
                int64_t{72},
                sexp(
                  al_sym("+"),
                  al_sym("now"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("sdiv"), sexp(al_sym("+"), al_sym("ns"), int64_t{999999}), int64_t{1000000}),
                    int64_t{1000000}
                  )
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
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{176}
            ),
            int64_t{2}
          ),
          sexp(al_sym("set!"), al_sym("do_wait"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ring"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sh")), int64_t{48})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("ring"), int64_t{0}),
          sexp(al_sym("=="), al_sym("first_act"), int64_t{0}),
          sexp(al_sym("!="), al_sym("do_wait"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("own"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  al_sym("sid"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72})
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("wake"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_uring_inline_poll",
                al_sym("sh"),
                al_sym("ring"),
                al_sym("ns"),
                al_sym("own")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("wake"), int64_t{0}),
              sexp(al_sym("=="), al_sym("blocking"), int64_t{0}),
              sexp(al_sym("!="), al_sym("take_first"), int64_t{0}),
              sexp(al_sym("!="), al_sym("own"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sh")),
                  int64_t{48}
                ),
                al_sym("ring")
              ),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("ndl"), int64_t{0}),
                sexp(al_sym(">"), sexp(al_sym("-"), al_sym("ndl"), al_sym("now")), int64_t{1000000})
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ring")),
                  int64_t{232}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ring")),
                  int64_t{216}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ring")),
                  int64_t{176}
                ),
                int64_t{1}
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ring")),
                  int64_t{392}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sa"),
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
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("sa"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("call"), "rt_acr_uring_repoll", al_sym("w"), al_sym("ring"), al_sym("sa")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("wake"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_uring_inline_poll",
                    al_sym("sh"),
                    al_sym("ring"),
                    int64_t{0},
                    al_sym("own")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("wake"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("blocking"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("own"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128088})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128088})),
                  int64_t{0},
                  int64_t{2}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("first_act"),
                sexp(
                  al_sym("call"),
                  "rt_acr_wake_batch_on_worker",
                  al_sym("w"),
                  al_sym("wake"),
                  al_sym("take_first")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("blocking"), int64_t{0}),
                sexp(al_sym("!="), al_sym("def_rel"), int64_t{0})
              ),
              sexp(
                al_sym("set!"),
                al_sym("first_act"),
                sexp(
                  al_sym("call"),
                  "rt_acr_reactor_arm_rel_idle",
                  al_sym("w"),
                  al_sym("sh"),
                  al_sym("stc"),
                  al_sym("is_own"),
                  al_sym("take_first")
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("do_wait"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("first_act"), int64_t{0}),
        sexp(al_sym("!="), al_sym("do_wait"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("epfd_w"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sh")), int64_t{8})
          ),
          sexp(
            al_sym("ev_buf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1024}))
          ),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("blocking"), int64_t{0}),
              sexp(
                al_sym("call"),
                "rt_acr_sys_epoll_pwait",
                al_sym("epfd_w"),
                al_sym("ev_buf"),
                int64_t{64},
                int64_t{0},
                int64_t{0},
                int64_t{8}
              ),
              sexp(
                al_sym("call"),
                "rt_acr_reactor_epoll_wait",
                al_sym("epfd_w"),
                al_sym("ev_buf"),
                al_sym("ns"),
                al_sym("ts")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("n"), int64_t{0}),
            sexp(al_sym("=="), al_sym("blocking"), int64_t{0}),
            sexp(al_sym("!="), al_sym("take_first"), int64_t{0}),
            sexp(al_sym("!="), al_sym("is_own"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("ndl"), int64_t{0}),
              sexp(al_sym(">"), sexp(al_sym("-"), al_sym("ndl"), al_sym("now")), int64_t{1000000})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sa"),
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
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("sa"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("n"),
                sexp(
                  al_sym("call"),
                  "rt_acr_reactor_epoll_repoll",
                  al_sym("w"),
                  al_sym("epfd_w"),
                  al_sym("ev_buf"),
                  al_sym("sa")
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("blocking"), int64_t{0}),
                sexp(al_sym("!="), al_sym("is_own"), int64_t{0}),
                sexp(al_sym(">="), al_sym("n"), int64_t{2})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128088})),
                int64_t{0},
                int64_t{1}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sh")),
                  int64_t{0},
                  int64_t{1}
                ),
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sh"))
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("wake"), al_sym("i64")), sexp(al_sym("info"), al_sym("i64"))),
              sexp(
                al_sym("call"),
                "rt_acr_reactor_dispatch_locked",
                al_sym("sh"),
                al_sym("ev_buf"),
                al_sym("n"),
                int64_t{0}
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sh")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("info"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    al_sym("sid"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72})
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_reactor_evfd_drain", al_sym("sh"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("wake"), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("first_act"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_wake_batch_on_worker",
                    al_sym("w"),
                    al_sym("wake"),
                    al_sym("take_first")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("n"), int64_t{0}),
              sexp(al_sym("!="), al_sym("blocking"), int64_t{0}),
              sexp(al_sym("!="), al_sym("def_rel"), int64_t{0})
            ),
            sexp(
              al_sym("set!"),
              al_sym("first_act"),
              sexp(
                al_sym("call"),
                "rt_acr_reactor_arm_rel_idle",
                al_sym("w"),
                al_sym("sh"),
                al_sym("stc"),
                al_sym("is_own"),
                al_sym("take_first")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("blocking"), int64_t{0}),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sh")),
        int64_t{72},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("sh")),
      int64_t{88},
      int64_t{0}
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sh")),
          int64_t{56}
        ),
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_acr_upb_accept_release", al_sym("sh"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("out_act"), int64_t{0}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("out_act")),
        int64_t{0},
        al_sym("first_act")
      )
    )
  ))))), sexp(
    al_sym("routine"),
    "rt_acr_reactor_poll_shard",
    sexp(
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("blocking"), al_sym("i64")),
      sexp(al_sym("timer_dl"), al_sym("i64")),
      sexp(al_sym("take_first"), al_sym("i64")),
      sexp(al_sym("out_act"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("tailcall"),
      "rt_acr_reactor_poll_shard_ex",
      al_sym("w"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72}),
      al_sym("blocking"),
      al_sym("timer_dl"),
      al_sym("take_first"),
      al_sym("out_act")
    )
  ));
}

/// Emit the stalled-peer progress detector used by steal-polling.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_stalled_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_peer_stalled",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("sid"), al_sym("i64")),
        sexp(al_sym("own"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("snap"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48}),
                int64_t{118784}
              ),
              sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("sid"), int64_t{255}), int64_t{4})
            )
          ),
          sexp(
            al_sym("tk"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("own")),
                  int64_t{144}
                ),
                int64_t{7}
              ),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("own")),
                int64_t{120}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            al_sym("tk"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("snap")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("snap")),
              int64_t{0},
              al_sym("tk")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("snap")),
              int64_t{8},
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
            sexp(
              al_sym("t0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("snap")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("t0"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("snap")),
                int64_t{8},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("now"), int64_t{0}),
                  int64_t{1},
                  al_sym("now")
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("now"), al_sym("t0")),
                sexp(al_sym(">="), sexp(al_sym("-"), al_sym("now"), al_sym("t0")), int64_t{200000})
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        )
      )
    )
  );
}

/// Emit peer-shard poll stealing and final-close fd deregistration.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_steal_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_reactor_steal_poll_peers", sexp(
    sexp(al_sym("w"), al_sym("i64")),
    sexp(al_sym("take_first"), al_sym("i64")),
    sexp(al_sym("out_act"), al_sym("i64")),
    sexp(al_sym("out_dl"), al_sym("i64"))
  ), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("shs"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("nsh"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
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
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("shs"), int64_t{0}),
        sexp(al_sym("<="), al_sym("nsh"), int64_t{1}),
        sexp(al_sym("=="), al_sym("warr"), int64_t{0}),
        sexp(al_sym("<="), al_sym("nw"), int64_t{1})
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("wid"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72})
        ),
        sexp(
          al_sym("lim"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("nsh"), al_sym("nw")),
            al_sym("nsh"),
            al_sym("nw")
          )
        ),
        sexp(al_sym("now_p"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("sid"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("sid"), al_sym("lim")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("sid"), al_sym("wid")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sh"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("shs"), sexp(al_sym("shl"), al_sym("sid"), int64_t{7}))
              ),
              sexp(
                al_sym("own"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("sid"), int64_t{192}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("omode"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("own")),
                    int64_t{176}
                  )
                ),
                sexp(
                  al_sym("fw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sh")),
                      int64_t{80}
                    ),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("stalled"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("omode"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("fw"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("omode"), int64_t{2}),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("call"),
                          "rt_acr_reactor_peer_stalled",
                          al_sym("w"),
                          al_sym("sid"),
                          al_sym("own")
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("stalled"), int64_t{1}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym(">"),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("sh")),
                            int64_t{32}
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("call-void"),
                            "rt_acr_reactor_poll_shard_ex",
                            al_sym("w"),
                            al_sym("sid"),
                            int64_t{0},
                            int64_t{0},
                            al_sym("take_first"),
                            al_sym("out_act")
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("!="), al_sym("out_act"), int64_t{0}),
                              sexp(al_sym("!="), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("out_act")), int64_t{0}), int64_t{0})
                            ),
                            sexp(al_sym("ret"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("out_dl"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("!="), al_sym("stalled"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("fw"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym(">"),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("sh")),
                            int64_t{32}
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("now_p"), int64_t{0}),
                            sexp(al_sym("set!"), al_sym("now_p"), sexp(al_sym("call"), "rt_acr_now_ns"))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">"), al_sym("now_p"), int64_t{0}),
                            sexp(
                              al_sym("let*"),
                              sexp(sexp(al_sym("sdl"), al_sym("i64"), sexp(al_sym("load-acq"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sh")), int64_t{40})), sexp(al_sym("cap_dl"), al_sym("i64"), sexp(al_sym("+"), al_sym("now_p"), int64_t{2000000})), sexp(al_sym("want"), al_sym("i64"), sexp(al_sym("if"), sexp(al_sym("and"), sexp(al_sym(">"), al_sym("sdl"), al_sym("now_p")), sexp(al_sym("<"), al_sym("sdl"), al_sym("cap_dl"))), al_sym("sdl"), al_sym("cap_dl"))), sexp(al_sym("cur_d"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("out_dl")), int64_t{0}))),
                              sexp(al_sym("if"), sexp(al_sym("or"), sexp(al_sym("=="), al_sym("cur_d"), int64_t{0}), sexp(al_sym("<"), al_sym("want"), al_sym("cur_d"))), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("out_dl")), int64_t{0}, al_sym("want")))
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("now_p"), int64_t{0}),
                          sexp(al_sym("set!"), al_sym("now_p"), sexp(al_sym("call"), "rt_acr_now_ns"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("now_p"), int64_t{0}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(al_sym("want"), al_sym("i64"), sexp(al_sym("+"), al_sym("now_p"), int64_t{2000000})),
                              sexp(al_sym("cur_d"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("out_dl")), int64_t{0}))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("or"), sexp(al_sym("=="), al_sym("cur_d"), int64_t{0}), sexp(al_sym("<"), al_sym("want"), al_sym("cur_d"))),
                              sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("out_dl")), int64_t{0}, al_sym("want"))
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
        sexp(al_sym("set!"), al_sym("sid"), sexp(al_sym("+"), al_sym("sid"), int64_t{1}))
      )
    )
  )), sexp(
    al_sym("routine"),
    "rt_acr_reactor_lock_delete",
    sexp(sexp(al_sym("fd"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("while"),
      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_reactor_lock_home", al_sym("fd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_acr_uring_handoff_locked", al_sym("sb")),
            int64_t{0}
          ),
          sexp(al_sym("ret"), al_sym("sb"))
        ),
        sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb")),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{88}
            ),
            int64_t{0}
          ),
          sexp(al_sym("spin-hint"))
        )
      )
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_del_fd",
    sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("sync"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
          int64_t{0}
        ),
        int64_t{0}
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("sp"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_reactor_lock_delete", al_sym("fd"))
        ),
        sexp(
          al_sym("epfd"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sp")),
            int64_t{8}
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sp"), int64_t{24})),
          sexp(al_sym("wake_head"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("moved"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("ring"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{64}),
                int64_t{0}
              ),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{48})
            )
          ),
          sexp(
            al_sym("retire"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{64}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{48}),
                  int64_t{0}
                )
              ),
              sexp(al_sym("call"), "rt_acr_uring_forget_locked", al_sym("sp"), al_sym("fd")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("retire"), int64_t{0}),
            sexp(al_sym("!="), al_sym("ring"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ring")),
                int64_t{392}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ring")),
                int64_t{232}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_uring_local_p", al_sym("sp")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_uring_submit_locked", al_sym("sp"), al_sym("ring")),
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("retire"), int64_t{1})
          )
        ),
        sexp(
          al_sym("call"),
          "rt_acr_sys_epoll_ctl",
          al_sym("epfd"),
          int64_t{2},
          al_sym("fd"),
          int64_t{0}
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("stp"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_reactor_fdst_ptr", al_sym("fd"))
            ),
            sexp(
              al_sym("st"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("stp"), int64_t{0}),
                int64_t{0},
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("stp")), int64_t{0})
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("moved"), sexp(al_sym("and"), al_sym("st"), int64_t{32})),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("stp"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("stp")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("and"), al_sym("st"), int64_t{-256}))
            )
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("c0"), al_sym("i64")), sexp(al_sym("noff"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_acr_reactor_fd_iter", al_sym("whd"), al_sym("fd")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("cur"), al_sym("i64"), al_sym("c0"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nxt"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("noff"))),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{16}
                    ),
                    al_sym("fd")
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("cur")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{112}
                          ),
                          int64_t{1}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_uring_cancel_locked",
                        al_sym("sp"),
                        al_sym("cur"),
                        int64_t{-9}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{48},
                          int64_t{-9}
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{0},
                          al_sym("wake_head")
                        ),
                        sexp(al_sym("set!"), al_sym("wake_head"), al_sym("cur"))
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hp"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_reactor_fdsh_ptr", al_sym("fd"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hp"), int64_t{0}),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hp")),
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sp")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("retire"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_uring_retire", al_sym("sp"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("wake_head"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wake_head"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("sync"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("ring"), int64_t{0}),
              sexp(al_sym("!="), al_sym("moved"), int64_t{0})
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_uring_close_sync",
            al_sym("sp"),
            al_sym("moved"),
            int64_t{1}
          )
        )
      )
    )
  ));
}

/// Emit waiter cancellation by predicate, close key and close key plus fd.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_cancel_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_reactor_cancel_where", sexp(
    sexp(al_sym("off"), al_sym("i64")),
    sexp(al_sym("key"), al_sym("i64")),
    sexp(al_sym("res"), al_sym("i64"))
  ), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("if"),
    sexp(
      al_sym("=="),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
        int64_t{0}
      ),
      int64_t{0}
    ),
    sexp(al_sym("ret"))
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("ns"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nshards")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("base"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_shard_base")),
          int64_t{0}
        )
      ),
      sexp(al_sym("si"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym(">"), al_sym("ns"), int64_t{0}),
        sexp(al_sym("!="), al_sym("base"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("si"), al_sym("ns")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sb"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("si"), int64_t{7}))
            ),
            sexp(al_sym("rlk"), al_sym("i64"), al_sym("sb")),
            sexp(
              al_sym("epfd"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{8}
              )
            ),
            sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
            sexp(al_sym("wake_head"), al_sym("i64"), int64_t{0})
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("rlk")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("whd")), int64_t{0})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nxt"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("off"))),
                        int64_t{0}
                      ),
                      al_sym("key")
                    ),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("off"), int64_t{64}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{80}
                        ),
                        al_sym("key")
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("wfd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("cur")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{112}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_uring_cancel_locked",
                        al_sym("sb"),
                        al_sym("cur"),
                        al_sym("res")
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("call"), "rt_acr_reactor_fd_et_locked", al_sym("wfd")),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_acr_reactor_rearm_or_del_locked",
                            al_sym("whd"),
                            al_sym("epfd"),
                            al_sym("wfd")
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{48},
                          al_sym("res")
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{0},
                          al_sym("wake_head")
                        ),
                        sexp(al_sym("set!"), al_sym("wake_head"), al_sym("cur"))
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("rlk")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("wake_head"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wake_head"))
          )
        ),
        sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
      )
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("wshs"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("nwsh"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("wshs"), int64_t{0}),
        sexp(al_sym(">"), al_sym("nwsh"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("ws"), al_sym("nwsh")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sh"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("wshs"), sexp(al_sym("shl"), al_sym("ws"), int64_t{7}))
              ),
              sexp(al_sym("wh2"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("retire"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sh")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("swhd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sh"), int64_t{24})),
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("swhd")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nxt"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("off"))),
                          int64_t{0}
                        ),
                        al_sym("key")
                      ),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("off"), int64_t{64}),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{80}
                          ),
                          al_sym("key")
                        )
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("swhd"), al_sym("cur")),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{112}
                          ),
                          int64_t{2}
                        ),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(
                              al_sym("fd"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{16})
                            ),
                            sexp(
                              al_sym("sp"),
                              al_sym("i64"),
                              sexp(al_sym("call"), "rt_acr_reactor_fdst_ptr", al_sym("fd"))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("=="), al_sym("off"), int64_t{40}),
                              sexp(al_sym("=="), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{8}), int64_t{0}),
                              sexp(al_sym("=="), sexp(al_sym("call"), "rt_acr_upb_pinned", al_sym("sh"), al_sym("fd")), int64_t{0})
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("retire"),
                              sexp(al_sym("or"), al_sym("retire"), sexp(al_sym("call"), "rt_acr_uring_forget_locked", al_sym("sh"), al_sym("fd")))
                            ),
                            sexp(
                              al_sym("call-void"),
                              "rt_acr_uring_writer_left_locked",
                              al_sym("sh"),
                              al_sym("cur")
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{112}
                          ),
                          int64_t{8}
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_acr_udp_wait_cancelled",
                          al_sym("sh"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{16}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{112}
                          ),
                          int64_t{3}
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_acr_upb_cancel_locked",
                          al_sym("sh"),
                          al_sym("cur"),
                          al_sym("res")
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{48},
                            al_sym("res")
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{0},
                            al_sym("wh2")
                          ),
                          sexp(al_sym("set!"), al_sym("wh2"), al_sym("cur"))
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sh")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("retire"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_uring_retire", al_sym("sh"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("wh2"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wh2"))
            )
          ),
          sexp(al_sym("set!"), al_sym("ws"), sexp(al_sym("+"), al_sym("ws"), int64_t{1}))
        )
      )
    )
  )), sexp(
    al_sym("routine"),
    "rt_acr_reactor_cancel_key",
    sexp(sexp(al_sym("close_key"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("close_key"), int64_t{0}),
      sexp(
        al_sym("call-void"),
        "rt_acr_reactor_cancel_where",
        int64_t{64},
        al_sym("close_key"),
        int64_t{-9}
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_cancel_key_fd",
    sexp(sexp(al_sym("close_key"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("close_key"), int64_t{0}),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
          int64_t{0}
        ),
        int64_t{0}
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("wp"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_reactor_fdwt_ptr", al_sym("fd"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("wp"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_acr_reactor_cancel_where",
            int64_t{64},
            al_sym("close_key"),
            int64_t{-9}
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_reactor_lock_home", al_sym("fd"))
          ),
          sexp(al_sym("rlk"), al_sym("i64"), al_sym("sp")),
          sexp(
            al_sym("epfd"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp")),
              int64_t{8}
            )
          ),
          sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sp"), int64_t{24})),
          sexp(al_sym("wake_head"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("hit"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("cur"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("set!"),
          al_sym("cur"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wp")), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{120}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{64}
                  ),
                  al_sym("close_key")
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{80}
                  ),
                  al_sym("close_key")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("cur")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{112}
                    ),
                    int64_t{2}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_uring_writer_left_locked",
                    al_sym("sp"),
                    al_sym("cur")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{112}
                      ),
                      int64_t{1}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_uring_cancel_locked",
                    al_sym("sp"),
                    al_sym("cur"),
                    int64_t{-9}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{48},
                      int64_t{-9}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{0},
                      al_sym("wake_head")
                    ),
                    sexp(al_sym("set!"), al_sym("wake_head"), al_sym("cur")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{112}
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("set!"), al_sym("hit"), int64_t{1})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_reactor_fd_et_locked", al_sym("fd")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_reactor_rearm_or_del_locked",
            al_sym("whd"),
            al_sym("epfd"),
            al_sym("fd")
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("rlk")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("wake_head"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wake_head"))
        ),
        sexp(al_sym("fence")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_k2n")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_reactor_cancel_where",
            int64_t{64},
            al_sym("close_key"),
            int64_t{-9}
          )
        )
      )
    )
  ));
}

/// Emit actor cancellation, deadline expiry, edge caching and event dispatch.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_dispatch_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_reactor_cancel_actor",
    sexp(sexp(al_sym("act"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("act"), int64_t{0}),
      sexp(
        al_sym("call-void"),
        "rt_acr_reactor_cancel_where",
        int64_t{40},
        al_sym("act"),
        int64_t{-4}
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_expire",
    sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("now"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("while"),
      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("next"), al_sym("i64")), sexp(al_sym("wake"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_acr_reactor_expire_locked",
          al_sym("sb"),
          al_sym("now"),
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("wake"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wake"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("next"), int64_t{0}),
            sexp(al_sym(">"), al_sym("next"), al_sym("now"))
          ),
          sexp(al_sym("ret"), al_sym("next"))
        )
      )
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_cache_edge_locked",
    sexp(
      sexp(al_sym("sp"), al_sym("i64")),
      sexp(al_sym("rev"), al_sym("i64")),
      sexp(al_sym("taken"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{8219}), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("e1"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{4})
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("sp")),
          int64_t{4},
          sexp(
            al_sym("trunc"),
            al_sym("i32"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("e1"), int64_t{1}), int64_t{2147483647}),
                sexp(al_sym("and"), al_sym("e1"), int64_t{2147483648LL})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{8218}), int64_t{0}),
                int64_t{2147483648LL},
                int64_t{0}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      sexp(al_sym("i64->ptr"), al_sym("sp")),
      int64_t{0},
      sexp(
        al_sym("trunc"),
        al_sym("i32"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("taken"), int64_t{0}),
              sexp(al_sym("and"), al_sym("rev"), int64_t{24}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("and"),
            sexp(al_sym("and"), al_sym("rev"), int64_t{5}),
            sexp(al_sym("xor"), al_sym("taken"), int64_t{-1})
          )
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_acr_reactor_dispatch_locked", sexp(
    sexp(al_sym("sb"), al_sym("i64")),
    sexp(al_sym("ev_buf"), al_sym("i64")),
    sexp(al_sym("n"), al_sym("i64")),
    sexp(al_sym("wake0"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64"), al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("epfd"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
    ),
    sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
    sexp(
      al_sym("tbl"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("owner"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64})
    ),
    sexp(
      al_sym("fast_sh"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("owner"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48}),
            int64_t{0}
          )
        ),
        int64_t{1},
        int64_t{0}
      )
    )
  ), sexp(al_sym("let"), sexp(
    sexp(al_sym("w_ready"), al_sym("i64"), al_sym("wake0")),
    sexp(al_sym("drain"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("ep"), al_sym("i64"), al_sym("ev_buf")),
    sexp(al_sym("i"), al_sym("i64"), int64_t{0})
  ), sexp(al_sym("while"), sexp(al_sym("<"), al_sym("i"), al_sym("n")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("rev"),
      al_sym("i64"),
      sexp(
        al_sym("and"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{0})
        ),
        int64_t{4294967295LL}
      )
    ),
    sexp(
      al_sym("dat"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ep")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
          int64_t{4},
          int64_t{8}
        )
      )
    )
  ), sexp(al_sym("if"), sexp(al_sym("=="), al_sym("dat"), int64_t{0}), sexp(al_sym("set!"), al_sym("drain"), int64_t{1}), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("wfd"),
      al_sym("i64"),
      sexp(al_sym("-"), sexp(al_sym("and"), al_sym("dat"), int64_t{4294967295LL}), int64_t{1})
    ),
    sexp(
      al_sym("slot"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<"), al_sym("wfd"), int64_t{1048576}),
        sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("wfd"), int64_t{6})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("tag"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("slot"), int64_t{0}),
        int64_t{0},
        sexp(
          al_sym("and"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot")),
            int64_t{16}
          ),
          int64_t{65535}
        )
      )
    )
  ), sexp(al_sym("if"), sexp(
    al_sym("and"),
    sexp(al_sym(">"), al_sym("dat"), int64_t{0}),
    sexp(al_sym(">="), al_sym("wfd"), int64_t{0}),
    sexp(al_sym("=="), al_sym("tag"), al_sym("owner"))
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("egen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("dat"), int64_t{32})),
      sexp(al_sym("sp"), al_sym("i64"), al_sym("slot")),
      sexp(
        al_sym("st"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sp"), int64_t{0}),
          int64_t{0},
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
          )
        )
      ),
      sexp(al_sym("et"), al_sym("i64"), sexp(al_sym("and"), al_sym("st"), int64_t{128})),
      sexp(al_sym("taken"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("et"), int64_t{0}),
        sexp(al_sym("=="), al_sym("egen"), sexp(al_sym("shr"), al_sym("st"), int64_t{8})),
        sexp(al_sym(">="), al_sym("egen"), int64_t{1073741824})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c2"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("slot"), int64_t{0}),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("whd")), int64_t{0}),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("noff"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("slot"), int64_t{0}),
              int64_t{0},
              int64_t{120}
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("matched"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("c2"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("n2"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("c2"), al_sym("noff"))), int64_t{0}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("and"), sexp(al_sym("=="), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{16}), al_sym("wfd")), sexp(al_sym("=="), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{112}), int64_t{0}), sexp(al_sym("or"), sexp(al_sym("!="), al_sym("et"), int64_t{0}), sexp(al_sym("=="), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{136}), al_sym("egen")))),
                sexp(al_sym("let"), sexp(sexp(al_sym("em"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{24}))), sexp(al_sym("set!"), al_sym("matched"), int64_t{1}), sexp(al_sym("if"), sexp(al_sym("or"), sexp(al_sym("!="), sexp(al_sym("and"), al_sym("em"), al_sym("rev")), int64_t{0}), sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{24}), int64_t{0}), sexp(al_sym("and"), sexp(al_sym("!="), sexp(al_sym("and"), al_sym("em"), int64_t{1}), int64_t{0}), sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{8192}), int64_t{0}))), sexp(al_sym("progn"), sexp(al_sym("set!"), al_sym("taken"), sexp(al_sym("or"), al_sym("taken"), al_sym("em"))), sexp(al_sym("if"), sexp(al_sym("and"), sexp(al_sym("!="), al_sym("slot"), int64_t{0}), sexp(al_sym("!="), al_sym("et"), int64_t{0}), sexp(al_sym("!="), al_sym("fast_sh"), int64_t{0}), sexp(al_sym("=="), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{88}), int64_t{0})), sexp(al_sym("let*"), sexp(sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{0})), sexp(al_sym("prv"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{8})), sexp(al_sym("fn"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{120})), sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{128})), sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{32}), int64_t{1}))), sexp(al_sym("if"), sexp(al_sym("!="), al_sym("prv"), int64_t{0}), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("prv")), int64_t{0}, al_sym("nxt")), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("whd")), int64_t{0}, al_sym("nxt"))), sexp(al_sym("if"), sexp(al_sym("!="), al_sym("nxt"), int64_t{0}), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("nxt")), int64_t{8}, al_sym("prv"))), sexp(al_sym("if"), sexp(al_sym("!="), al_sym("fp"), int64_t{0}), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{120}, al_sym("fn")), sexp(al_sym("if"), sexp(al_sym("=="), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("slot")), int64_t{8}), al_sym("c2")), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("slot")), int64_t{8}, al_sym("fn")))), sexp(al_sym("if"), sexp(al_sym("!="), al_sym("fn"), int64_t{0}), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fn")), int64_t{128}, al_sym("fp"))), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{8}, int64_t{0}), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{120}, int64_t{0}), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{128}, int64_t{0}), sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rem"), int64_t{0}), sexp(al_sym("progn"), sexp(al_sym("store-rel"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{80}, int64_t{0}), sexp(al_sym("store-rel"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{40}, int64_t{0}))), sexp(al_sym("store-rel"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{32}, al_sym("rem"))), sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("c2"))), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{48}, al_sym("rev")), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{0}, al_sym("w_ready")), sexp(al_sym("set!"), al_sym("w_ready"), al_sym("c2")))))
              ),
              sexp(al_sym("set!"), al_sym("c2"), al_sym("n2"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("et"), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{8219}), int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("epp"), al_sym("i64"), sexp(al_sym("+"), al_sym("slot"), int64_t{4})),
                sexp(al_sym("e1"), al_sym("i64"), sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("epp")), int64_t{0})))
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("epp")),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("or"), sexp(al_sym("or"), sexp(al_sym("and"), sexp(al_sym("+"), al_sym("e1"), int64_t{1}), int64_t{2147483647}), sexp(al_sym("and"), al_sym("e1"), int64_t{2147483648LL})), sexp(al_sym("if"), sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{8218}), int64_t{0}), int64_t{2147483648LL}, int64_t{0})))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("et"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("sp")),
              int64_t{0},
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(al_sym("or"), sexp(al_sym("or"), al_sym("st"), sexp(al_sym("if"), sexp(al_sym("=="), al_sym("taken"), int64_t{0}), sexp(al_sym("and"), al_sym("rev"), int64_t{24}), int64_t{0})), sexp(al_sym("and"), sexp(al_sym("and"), al_sym("rev"), int64_t{5}), sexp(al_sym("xor"), al_sym("taken"), int64_t{-1})))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("matched"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_acr_reactor_rearm_or_del_locked",
                al_sym("whd"),
                al_sym("epfd"),
                al_sym("wfd")
              )
            )
          )
        )
      )
    )
  ))))), sexp(
    al_sym("set!"),
    al_sym("ep"),
    sexp(
      al_sym("+"),
      al_sym("ep"),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
        int64_t{12},
        int64_t{16}
      )
    )
  ), sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))), sexp(al_sym("ret"), al_sym("w_ready"), al_sym("drain"))))), sexp(
    al_sym("routine"),
    "rt_acr_reactor_dispatch",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("ev_buf"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
    sexp(
      al_sym("let-mv"),
      sexp(sexp(al_sym("wake"), al_sym("i64")), sexp(al_sym("info"), al_sym("i64"))),
      sexp(
        al_sym("call"),
        "rt_acr_reactor_dispatch_locked",
        al_sym("sb"),
        al_sym("ev_buf"),
        al_sym("n"),
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("wake"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wake"))
      ),
      sexp(al_sym("ret"), al_sym("info"))
    )
  ));
}

/// Emit the ensure step that allocates worker-integrated shards and their optional inline rings.
// local
[[nodiscard]] AlVal xa_acr_reactor_ensure_worker_forms() {
  return sexp(sexp(al_sym("impl"), sexp(al_sym("apple"), sexp(al_sym("progn"))), sexp(al_sym("portable"), sexp(al_sym("if"), sexp(
    al_sym("and"),
    sexp(al_sym("=="), al_sym("sim_on"), int64_t{0}),
    sexp(
      al_sym("=="),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("shards")),
        int64_t{40}
      ),
      int64_t{0}
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("nw0"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("ncpu_r"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("nw0"), int64_t{0}),
          al_sym("nw0"),
          sexp(al_sym("call"), "rt_w2p_count_online_cpus")
        )
      ),
      sexp(
        al_sym("def_wr"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("ncpu_r"), int64_t{0}),
          int64_t{1},
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("ncpu_r"), int64_t{4}),
            int64_t{4},
            al_sym("ncpu_r")
          )
        )
      ),
      sexp(
        al_sym("nw_sh"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("nw0"), int64_t{0}),
          al_sym("nw0"),
          sexp(
            al_sym("call"),
            "rt_acr_parse_env_u64",
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_r_env_workers")),
            int64_t{18},
            al_sym("def_wr"),
            int64_t{1},
            int64_t{256}
          )
        )
      ),
      sexp(
        al_sym("wbytes"),
        al_sym("i64"),
        sexp(
          al_sym("and"),
          sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("nw_sh"), int64_t{7}), int64_t{4095}),
          int64_t{-4096}
        )
      ),
      sexp(
        al_sym("wshs"),
        al_sym("i64"),
        sexp(
          al_sym("sys"),
          al_sym("mmap"),
          int64_t{0},
          al_sym("wbytes"),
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
        al_sym("and"),
        sexp(al_sym(">"), al_sym("wshs"), int64_t{0}),
        sexp(al_sym("u<="), al_sym("wshs"), int64_t{-4096})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wi"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("ok_w"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("wi"), al_sym("nw_sh")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("wsh"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("wshs"), sexp(al_sym("shl"), al_sym("wi"), int64_t{7}))
              ),
              sexp(
                al_sym("wep"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_sys_epoll_create1", int64_t{524288})
              ),
              sexp(
                al_sym("wev"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wep"), int64_t{0}),
                  sexp(al_sym("call"), "rt_acr_sys_eventfd2", int64_t{0}, int64_t{526336}),
                  int64_t{-1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("wep"), int64_t{0}),
                sexp(al_sym("<"), al_sym("wev"), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wep"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("wep"))
                ),
                sexp(al_sym("set!"), al_sym("ok_w"), int64_t{0}),
                sexp(al_sym("break"))
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_reactor_pack_ev",
              al_sym("ev_i"),
              int64_t{1},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(
                  al_sym("call"),
                  "rt_acr_sys_epoll_ctl",
                  al_sym("wep"),
                  int64_t{1},
                  al_sym("wev"),
                  al_sym("ev_i")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("wev")),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("wep")),
                sexp(al_sym("set!"), al_sym("ok_w"), int64_t{0}),
                sexp(al_sym("break"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("wsh")),
              int64_t{8},
              al_sym("wep")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("wsh")),
              int64_t{16},
              al_sym("wev")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("wsh")),
              int64_t{64},
              sexp(al_sym("+"), al_sym("wi"), int64_t{1})
            )
          ),
          sexp(al_sym("set!"), al_sym("wi"), sexp(al_sym("+"), al_sym("wi"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ok_w"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("inline_ring"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("ri"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("ri"), al_sym("nw_sh")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ring"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_uring_open",
                          int64_t{1},
                          sexp(al_sym("-"), al_sym("inline_ring"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("wshs"), sexp(al_sym("shl"), al_sym("ri"), int64_t{7}))
                      ),
                      int64_t{48},
                      al_sym("ring")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
                )
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
              int64_t{0},
              al_sym("nw_sh")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
              int64_t{0},
              al_sym("wshs")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ci"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("ci"), al_sym("wi")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("wsh"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("wshs"), sexp(al_sym("shl"), al_sym("ci"), int64_t{7}))
                  )
                ),
                sexp(
                  al_sym("sys-void"),
                  al_sym("close"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("wsh")),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("sys-void"),
                  al_sym("close"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wsh")), int64_t{8})
                )
              ),
              sexp(al_sym("set!"), al_sym("ci"), sexp(al_sym("+"), al_sym("ci"), int64_t{1}))
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("wshs"), al_sym("wbytes"))
          )
        )
      )
    )
  )))));
}

/// Emit the ensure steps that create each fallback shard's epoll and eventfd, then spawn its reactor thread.
// local
[[nodiscard]] AlVal xa_acr_reactor_ensure_thread_forms() {
  return sexp(sexp(
    al_sym("while"),
    sexp(al_sym("<"), al_sym("si"), al_sym("nshards")),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("apple"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sb"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("shards"), sexp(al_sym("shl"), al_sym("si"), int64_t{7}))
            ),
            sexp(
              al_sym("epfd"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_sys_epoll_create1", int64_t{524288})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("epfd"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(
                al_sym("call-void"),
                "rt_fatal_str",
                sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{8},
            al_sym("epfd")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{16},
            int64_t{-1}
          )
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sb"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("shards"), sexp(al_sym("shl"), al_sym("si"), int64_t{7}))
            ),
            sexp(
              al_sym("epfd"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_sys_epoll_create1", int64_t{524288})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("epfd"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(
                al_sym("call-void"),
                "rt_fatal_str",
                sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("evfd"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_sys_eventfd2", int64_t{0}, int64_t{526336})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("evfd"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("epfd")),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_reactor_pack_ev",
              al_sym("ev_i"),
              int64_t{1},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(
                  al_sym("call"),
                  "rt_acr_sys_epoll_ctl",
                  al_sym("epfd"),
                  int64_t{1},
                  al_sym("evfd"),
                  al_sym("ev_i")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("evfd")),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("epfd")),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{8},
              al_sym("epfd")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{16},
              al_sym("evfd")
            )
          )
        )
      )
    ),
    sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
  ), sexp(
    al_sym("impl"),
    sexp(al_sym("apple"), sexp(al_sym("progn"))),
    sexp(al_sym("android"), sexp(al_sym("progn"))),
    sexp(
      al_sym("portable"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("uring_req"), int64_t{0}),
          sexp(al_sym("=="), al_sym("inline_ring"), int64_t{0})
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_uring_init_shards",
          al_sym("shards"),
          al_sym("nshards")
        )
      )
    )
  ), sexp(al_sym("set!"), al_sym("si"), int64_t{0}), sexp(al_sym("while"), sexp(al_sym("<"), al_sym("si"), al_sym("nshards")), sexp(
    al_sym("impl"),
    sexp(
      al_sym("apple"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("shards"), sexp(al_sym("shl"), al_sym("si"), int64_t{7}))
          ),
          sexp(
            al_sym("tc"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w2p_alloc_thread_tc",
              int64_t{0},
              int64_t{3},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tid_out"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(
              al_sym("call"),
              "rt_pal_thread_spawn_tc",
              sexp(al_sym("sym-addr"), "rt_acr_reactor_entry"),
              al_sym("sb"),
              al_sym("tc"),
              al_sym("tid_out")
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
            ),
            sexp(al_sym("ret"))
          )
        )
      )
    ),
    sexp(
      al_sym("android"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("shards"), sexp(al_sym("shl"), al_sym("si"), int64_t{7}))
          ),
          sexp(
            al_sym("tc"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w2p_alloc_thread_tc",
              int64_t{0},
              int64_t{3},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tid_out"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(
              al_sym("call"),
              "rt_pal_thread_spawn_tc",
              sexp(al_sym("sym-addr"), "rt_acr_reactor_entry"),
              al_sym("sb"),
              al_sym("tc"),
              al_sym("tid_out")
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
            ),
            sexp(al_sym("ret"))
          )
        )
      )
    ),
    sexp(
      al_sym("portable"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("shards"), sexp(al_sym("shl"), al_sym("si"), int64_t{7}))
          ),
          sexp(
            al_sym("stk"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              int64_t{524288},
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
            sexp(al_sym("<="), al_sym("stk"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("stk"), int64_t{-4096})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(al_sym("sys"), al_sym("mprotect"), al_sym("stk"), int64_t{4096}, int64_t{0}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{524288}),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w2p_alloc_thread_tc",
                int64_t{0},
                int64_t{3},
                int64_t{0},
                sexp(al_sym("+"), al_sym("stk"), int64_t{65536}),
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{524288}),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(
                al_sym("call-void"),
                "rt_fatal_str",
                sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ring"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{40})
              ),
              sexp(
                al_sym("entry"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ring"), int64_t{0}),
                  sexp(al_sym("sym-addr"), "rt_acr_reactor_entry"),
                  sexp(al_sym("sym-addr"), "rt_acr_uring_entry")
                )
              ),
              sexp(
                al_sym("tid"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_clone_thread",
                  al_sym("entry"),
                  al_sym("sb"),
                  sexp(al_sym("+"), al_sym("stk"), int64_t{524272}),
                  al_sym("tc")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("ring"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_acr_uring_dispose", al_sym("ring"))
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{524288}),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
                ),
                sexp(al_sym("ret"))
              )
            )
          )
        )
      )
    )
  ), sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))));
}

/// Emit the dedicated reactor thread loop and lazy reactor initialization.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_ensure_routines() {
  return al_quasiquote(sexp(sexp(
    al_sym("routine"),
    "rt_acr_reactor_entry",
    sexp(sexp(al_sym("sb"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("epfd"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
        ),
        sexp(
          al_sym("ev_buf"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1024}))
        ),
        sexp(
          al_sym("ts"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
        ),
        sexp(al_sym("need_drain"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("spin"), al_sym("i64"), int64_t{0}),
        sexp(
          al_sym("rspin"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_rspin")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("acr-lib"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_stopping")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(al_sym("break"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("need_drain"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_reactor_evfd_drain", al_sym("sb")),
            sexp(al_sym("set!"), al_sym("need_drain"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("next"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{32}
              )
            ),
            sexp(
              al_sym("now"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("next"), int64_t{0}),
                int64_t{0},
                sexp(al_sym("call"), "rt_acr_now_ns")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("next"), int64_t{0}),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                sexp(al_sym("<="), al_sym("next"), al_sym("now"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("next"),
              sexp(
                al_sym("call"),
                "rt_acr_reactor_expire",
                al_sym("sb"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                  int64_t{9223372036854775807LL},
                  al_sym("now")
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ns"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("spin"), int64_t{0}),
                  int64_t{0},
                  sexp(al_sym("call"), "rt_acr_reactor_timeout_ns", al_sym("next"), al_sym("now"))
                )
              ),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_reactor_epoll_wait",
                  al_sym("epfd"),
                  al_sym("ev_buf"),
                  al_sym("ns"),
                  al_sym("ts")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                sexp(al_sym("!="), al_sym("n"), int64_t{-4})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ts")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ts")),
                  int64_t{8},
                  int64_t{1000000}
                ),
                sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("need_drain"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_reactor_dispatch",
                      al_sym("sb"),
                      al_sym("ev_buf"),
                      al_sym("n")
                    ),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("set!"), al_sym("spin"), al_sym("rspin"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("spin"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("spin"), sexp(al_sym("-"), al_sym("spin"), int64_t{1}))
              )
            )
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_ensure",
    nullptr,
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
          int64_t{0}
        ),
        int64_t{0}
      ),
      sexp(al_sym("ret"))
    ),
    sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_reactor_init_lock"))),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("uring_req"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_parse_env_u64",
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring")),
              int64_t{19},
              int64_t{0},
              int64_t{0},
              int64_t{1}
            )
          ),
          sexp(
            al_sym("explicit_n"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_parse_env_u64",
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_reactors")),
              int64_t{19},
              int64_t{0},
              int64_t{1},
              int64_t{16}
            )
          ),
          sexp(
            al_sym("sim_on"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sim_seed")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("!="), sexp(al_sym("call"), "rt_acr_parse_sim_seed"), int64_t{0})
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("inline_ring"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("uring_req"), int64_t{0}),
                sexp(al_sym("=="), al_sym("explicit_n"), int64_t{0}),
                sexp(al_sym("=="), al_sym("sim_on"), int64_t{0})
              ),
              sexp(al_sym("call"), "rt_acr_uring_choose_mode"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("nshards"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("explicit_n"), int64_t{0}),
              al_sym("explicit_n"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("uring_req"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("inline_ring"), int64_t{0})
                ),
                int64_t{4},
                int64_t{1}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("inline_ring"), int64_t{12801}),
          sexp(al_sym("call"), "rt_acr_upb_choose")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("shards"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                int64_t{4096},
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
              sexp(al_sym("<="), al_sym("shards"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("shards"), int64_t{-4096})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(
                al_sym("call-void"),
                "rt_fatal_str",
                sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fst"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  int64_t{67108864},
                  int64_t{3},
                  int64_t{16418},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("fst"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("fst"), int64_t{-4096})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("shards"), int64_t{4096}),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "acr_d_msg_reactor_init_err")
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("linux-kernel"),
                sexp(al_sym("call"), "rt_acr_madvise", al_sym("fst"), int64_t{67108864}, int64_t{15})
              ),
              sexp(al_sym("portable"), sexp(al_sym("progn")))
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
              int64_t{0},
              al_sym("fst")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rspin_n"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_parse_env_u64",
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_rspin")),
                    int64_t{23},
                    int64_t{0},
                    int64_t{0},
                    int64_t{4096}
                  )
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_rspin")),
                int64_t{0},
                al_sym("rspin_n")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("si"), al_sym("i64"), int64_t{0}),
                sexp(
                  al_sym("ev_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
                )
              ),
              al_unquote_splice(xa_acr_reactor_ensure_thread_forms()),
              al_unquote_splice(xa_acr_reactor_ensure_worker_forms()),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nshards")),
                int64_t{0},
                al_sym("nshards")
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_shard_base")),
                int64_t{0},
                al_sym("shards")
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
            )
          )
        )
      )
    )
  )));
}

/// Emit ring test counters, shard selection and the wait-fd entry points.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_wait_fd_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_uring_test_stat",
      sexp(sexp(al_sym("which"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("which"), int64_t{5}),
        sexp(al_sym("tailcall"), "rt_acr_uring_probe_multi")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("which"), int64_t{8}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_eexist")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("u>"), al_sym("which"), int64_t{13}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
              int64_t{0}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ws"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
              int64_t{0}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("ws"), int64_t{0}),
            sexp(al_sym("<"), al_sym("i"), al_sym("nw"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sb"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("ws"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("r"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("which"), int64_t{7}),
                    sexp(al_sym("=="), al_sym("which"), int64_t{11})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{240}),
                          int64_t{8192}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("which"), int64_t{7}),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{232}),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("which"), int64_t{9}),
                    sexp(
                      al_sym("set!"),
                      al_sym("n"),
                      sexp(
                        al_sym("+"),
                        al_sym("n"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("r")),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("which"), int64_t{12}),
                            int64_t{264},
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("which"), int64_t{13}),
                              int64_t{312},
                              sexp(
                                al_sym("+"),
                                int64_t{248},
                                sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("which"), int64_t{9}), int64_t{3})
                              )
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("which"), int64_t{4}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("sp"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{184})
                          )
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("!="), al_sym("sp"), int64_t{0}),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("=="), al_sym("which"), int64_t{4}),
                              sexp(
                                al_sym("!="),
                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{56}),
                                int64_t{0}
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("sp"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{40})
                          )
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("n"),
                        sexp(
                          al_sym("+"),
                          al_sym("n"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("which"), int64_t{0}),
                            int64_t{1},
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("r")),
                              sexp(al_sym("+"), int64_t{184}, sexp(al_sym("shl"), al_sym("which"), int64_t{3}))
                            )
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb"))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_shards",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_shard_base")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nshards")),
              int64_t{0}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
                ),
                int64_t{40}
              ),
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ws"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("nw"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("ws"), int64_t{0}),
              sexp(al_sym("<"), al_sym("i"), al_sym("nw"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("ws"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
                  ),
                  int64_t{48}
                ),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_wait_fd_key",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("events_mask"), al_sym("i64")),
        sexp(al_sym("timeout_ms"), al_sym("i64")),
        sexp(al_sym("close_key"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-9})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("timeout_ms"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("pfd"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
            sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("pfd"),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i32"), al_sym("fd"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            al_sym("pfd"),
            int64_t{4},
            sexp(al_sym("trunc"), al_sym("i16"), al_sym("events_mask"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            al_sym("pfd"),
            int64_t{6},
            sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{0}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{8}, int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("prc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("ppoll"),
                  sexp(al_sym("ptr->i64"), al_sym("pfd")),
                  int64_t{1},
                  sexp(al_sym("ptr->i64"), al_sym("ts")),
                  int64_t{0},
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("prc"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i16"), al_sym("pfd"), int64_t{6})
                  ),
                  int64_t{65535}
                )
              ),
              sexp(al_sym("ret"), al_sym("prc"))
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("dl"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("timeout_ms"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("now"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("now"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("timeout_ms"), int64_t{86400000}),
                    int64_t{86400000},
                    al_sym("timeout_ms")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("dl"),
                sexp(al_sym("+"), al_sym("now"), sexp(al_sym("*"), al_sym("tc"), int64_t{1000000}))
              )
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_acr_reactor_wait_impl",
          al_sym("fd"),
          al_sym("events_mask"),
          al_sym("dl"),
          al_sym("close_key"),
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_wait_fd_dl",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("events_mask"), al_sym("i64")),
        sexp(al_sym("dl_ns"), al_sym("i64")),
        sexp(al_sym("close_key"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-9})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_acr_reactor_wait_impl",
        al_sym("fd"),
        al_sym("events_mask"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("dl_ns"), int64_t{0}),
          int64_t{0},
          al_sym("dl_ns")
        ),
        al_sym("close_key"),
        int64_t{0},
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_wait_fd_tok",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("events_mask"), al_sym("i64")),
        sexp(al_sym("dl_ns"), al_sym("i64")),
        sexp(al_sym("close_key"), al_sym("i64")),
        sexp(al_sym("dtok"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-9})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_acr_reactor_wait_impl",
        al_sym("fd"),
        al_sym("events_mask"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("dl_ns"), int64_t{0}),
          int64_t{0},
          al_sym("dl_ns")
        ),
        al_sym("close_key"),
        int64_t{0},
        sexp(al_sym("or"), int64_t{1}, sexp(al_sym("shl"), al_sym("dtok"), int64_t{1}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_wait_fd_rel",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("events_mask"), al_sym("i64")),
        sexp(al_sym("rel_p"), al_sym("i64")),
        sexp(al_sym("close_key"), al_sym("i64")),
        sexp(al_sym("dtok"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-9})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_acr_reactor_wait_impl",
        al_sym("fd"),
        al_sym("events_mask"),
        sexp(al_sym("-"), int64_t{0}, al_sym("rel_p")),
        al_sym("close_key"),
        int64_t{0},
        sexp(al_sym("or"), int64_t{1}, sexp(al_sym("shl"), al_sym("dtok"), int64_t{1}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_wait_op",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("events_mask"), al_sym("i64")),
        sexp(al_sym("deadline"), al_sym("i64")),
        sexp(al_sym("tmo_ms"), al_sym("i64")),
        sexp(al_sym("close_key"), al_sym("i64")),
        sexp(al_sym("key2"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-9}, al_sym("deadline"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("tmo_ms"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("r0"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_reactor_wait_impl",
                al_sym("fd"),
                al_sym("events_mask"),
                int64_t{0},
                al_sym("close_key"),
                al_sym("key2"),
                int64_t{1}
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("r0"), al_sym("deadline"))
        )
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("d2"), al_sym("i64")), sexp(al_sym("w2"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_acr_net_wait_dl", al_sym("deadline"), al_sym("tmo_ms")),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("w2"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0}, al_sym("deadline"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("r2"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_reactor_wait_impl",
                al_sym("fd"),
                al_sym("events_mask"),
                al_sym("w2"),
                al_sym("close_key"),
                al_sym("key2"),
                int64_t{1}
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("r2"), al_sym("d2"))
        )
      )
    )
  );
}

/// Emit epoll waiter linking, the wait core and waiter publication.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_publish_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_reactor_epoll_link_locked", sexp(
    sexp(al_sym("sb"), al_sym("i64")),
    sexp(al_sym("w"), al_sym("i64")),
    sexp(al_sym("persist"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("if"),
    sexp(
      al_sym("<"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16}),
      int64_t{0}
    ),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("call-void"),
        "rt_acr_reactor_link_locked",
        sexp(al_sym("+"), al_sym("sb"), int64_t{24}),
        al_sym("w")
      ),
      sexp(al_sym("ret"), int64_t{0})
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("epfd"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
    ),
    sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
    ),
    sexp(
      al_sym("events"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{24})
    ),
    sexp(
      al_sym("ev"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
    )
  ), sexp(al_sym("if"), sexp(
    al_sym("or"),
    sexp(al_sym("!="), al_sym("persist"), int64_t{0}),
    sexp(
      al_sym("!="),
      sexp(al_sym("call"), "rt_acr_reactor_fd_et_locked", al_sym("fd")),
      int64_t{0}
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("fdst"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("fd"), int64_t{1048576}),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
            int64_t{0}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("sp"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("fdst"), int64_t{0}),
          sexp(al_sym("+"), al_sym("fdst"), sexp(al_sym("shl"), al_sym("fd"), int64_t{6})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("st"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sp"), int64_t{0}),
          int64_t{0},
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sp"), int64_t{0}),
      sexp(al_sym("ret"), int64_t{-9})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("st"), int64_t{128}), int64_t{0}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("g1"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("st"), int64_t{8}), int64_t{1}),
              int64_t{16777215}
            )
          ),
          sexp(
            al_sym("gen"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("g1"), int64_t{0}),
              int64_t{1},
              al_sym("g1")
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_reactor_pack_ev",
          al_sym("ev"),
          int64_t{2147491847LL},
          sexp(
            al_sym("or"),
            sexp(al_sym("shl"), al_sym("gen"), int64_t{32}),
            sexp(al_sym("+"), al_sym("fd"), int64_t{1})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_sys_epoll_ctl",
                al_sym("epfd"),
                int64_t{1},
                al_sym("fd"),
                al_sym("ev")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-17}),
            sexp(
              al_sym("set!"),
              al_sym("rc"),
              sexp(
                al_sym("call"),
                "rt_acr_sys_epoll_ctl",
                al_sym("epfd"),
                int64_t{3},
                al_sym("fd"),
                al_sym("ev")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("sp")),
          int64_t{4},
          sexp(
            al_sym("trunc"),
            al_sym("i32"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{4})
                ),
                int64_t{1}
              ),
              int64_t{2147483647}
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("st"),
          sexp(
            al_sym("or"),
            sexp(al_sym("shl"), al_sym("gen"), int64_t{8}),
            sexp(al_sym("or"), int64_t{128}, sexp(al_sym("and"), al_sym("st"), int64_t{32}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("sp")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("st"))
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("mask"),
          al_sym("i64"),
          sexp(al_sym("or"), sexp(al_sym("and"), al_sym("events"), int64_t{5}), int64_t{24})
        ),
        sexp(al_sym("ready"), al_sym("i64"), sexp(al_sym("and"), al_sym("st"), al_sym("mask")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("ready"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("sp")),
            int64_t{0},
            sexp(
              al_sym("trunc"),
              al_sym("i32"),
              sexp(al_sym("and"), al_sym("st"), sexp(al_sym("xor"), al_sym("mask"), int64_t{-1}))
            )
          ),
          sexp(al_sym("ret"), al_sym("ready"))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("old_hd"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("whd")), int64_t{0})
        ),
        sexp(
          al_sym("fh"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{8})
        ),
        sexp(
          al_sym("owner"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{0},
        al_sym("old_hd")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{8},
        int64_t{0}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("old_hd"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("old_hd")),
          int64_t{8},
          al_sym("w")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("whd")),
        int64_t{0},
        al_sym("w")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{120},
        al_sym("fh")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{128},
        int64_t{0}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fh"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("fh")),
          int64_t{128},
          al_sym("w")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sp")),
        int64_t{8},
        al_sym("w")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("owner"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cw"),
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
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("cw"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72}),
                  int64_t{1}
                ),
                al_sym("owner")
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{32},
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{32}),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{32},
              int64_t{1}
            )
          )
        )
      )
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("comb"), al_sym("i64"), al_sym("events")),
      sexp(al_sym("gen"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("let-mv"),
      sexp(sexp(al_sym("s0"), al_sym("i64")), sexp(al_sym("noff"), al_sym("i64"))),
      sexp(al_sym("call"), "rt_acr_reactor_fd_iter", al_sym("whd"), al_sym("fd")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("scan"), al_sym("i64"), al_sym("s0"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("scan"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("scan")),
                  int64_t{16}
                ),
                al_sym("fd")
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("scan")),
                  int64_t{112}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("comb"),
                sexp(
                  al_sym("or"),
                  al_sym("comb"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("scan")),
                    int64_t{24}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("gen"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("scan")),
                  int64_t{136}
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("scan"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("scan"), al_sym("noff"))),
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("gen"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("gen"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sb")),
                  int64_t{120}
                ),
                int64_t{1}
              ),
              int64_t{1073741823}
            ),
            int64_t{1073741824}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sb")),
          int64_t{120},
          al_sym("gen")
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{136},
      al_sym("gen")
    ),
    sexp(
      al_sym("call-void"),
      "rt_acr_reactor_pack_ev",
      al_sym("ev"),
      sexp(al_sym("or"), al_sym("comb"), int64_t{1073741824}),
      sexp(
        al_sym("or"),
        sexp(al_sym("shl"), al_sym("gen"), int64_t{32}),
        sexp(al_sym("+"), al_sym("fd"), int64_t{1})
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("rc"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_acr_sys_epoll_ctl",
            al_sym("epfd"),
            int64_t{1},
            al_sym("fd"),
            al_sym("ev")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("rc"), int64_t{-17}),
        sexp(
          al_sym("set!"),
          al_sym("rc"),
          sexp(
            al_sym("call"),
            "rt_acr_sys_epoll_ctl",
            al_sym("epfd"),
            int64_t{3},
            al_sym("fd"),
            al_sym("ev")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
        sexp(al_sym("ret"), al_sym("rc"))
      )
    ),
    sexp(al_sym("call-void"), "rt_acr_reactor_link_locked", al_sym("whd"), al_sym("w"))
  )), sexp(al_sym("ret"), int64_t{0}))), sexp(
    al_sym("routine"),
    "rt_acr_reactor_wait_impl",
    sexp(
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("events_mask"), al_sym("i64")),
      sexp(al_sym("dl0"), al_sym("i64")),
      sexp(al_sym("close_key"), al_sym("i64")),
      sexp(al_sym("key2"), al_sym("i64")),
      sexp(al_sym("persist"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("key2"), int64_t{0}),
      sexp(
        al_sym("tailcall"),
        "rt_acr_reactor_wait_park",
        al_sym("fd"),
        al_sym("events_mask"),
        al_sym("dl0"),
        al_sym("close_key"),
        int64_t{0},
        al_sym("persist")
      )
    ),
    sexp(
      al_sym("xadd"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_k2n")),
      int64_t{0},
      int64_t{1}
    ),
    sexp(al_sym("fence")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("r"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_acr_reactor_wait_park",
            al_sym("fd"),
            al_sym("events_mask"),
            al_sym("dl0"),
            al_sym("close_key"),
            al_sym("key2"),
            al_sym("persist")
          )
        )
      ),
      sexp(
        al_sym("xadd"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_k2n")),
        int64_t{0},
        int64_t{-1}
      ),
      sexp(al_sym("ret"), al_sym("r"))
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_publish_wait",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("owner"), al_sym("i64")),
      sexp(al_sym("dl"), al_sym("i64")),
      sexp(al_sym("on_ring"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("earlier"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("kick"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("target"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("mode"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("wake_peer"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cw"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("owner"), int64_t{0}),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("local"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("cw"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72}),
                    int64_t{1}
                  ),
                  al_sym("owner")
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("dl"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hint"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    al_sym("sb"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("owner"), int64_t{0}),
                      int64_t{32},
                      int64_t{40}
                    )
                  )
                )
              ),
              sexp(
                al_sym("old"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("hint"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("old"), int64_t{0}),
                sexp(al_sym("<"), al_sym("dl"), al_sym("old"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("earlier"), int64_t{1}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("owner"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("local"), int64_t{0})
                  ),
                  sexp(al_sym("store-rel"), al_sym("i64"), al_sym("hint"), int64_t{0}, al_sym("dl")),
                  sexp(al_sym("xchg"), al_sym("i64"), al_sym("hint"), int64_t{0}, al_sym("dl"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("owner"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("kick"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("on_ring"), int64_t{0}),
              al_sym("earlier"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("local"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("warr"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("warr"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("target"),
                    sexp(
                      al_sym("+"),
                      al_sym("warr"),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("owner"), int64_t{1}), int64_t{192})
                    )
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sb")),
                    int64_t{80},
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{80}),
                      int64_t{1}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("wake_peer"), int64_t{1}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("sleep_mode"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("target")),
                          int64_t{176}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sleep_mode"), int64_t{1}),
                      sexp(
                        al_sym("set!"),
                        al_sym("mode"),
                        sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("target"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("sleep_mode"), int64_t{2}),
                        sexp(
                          al_sym("set!"),
                          al_sym("kick"),
                          sexp(
                            al_sym("or"),
                            al_sym("earlier"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("on_ring"), int64_t{3}),
                              int64_t{1},
                              int64_t{0}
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
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("mode"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("target"), al_sym("mode"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("wake_peer"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("fence")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_steal_enabled")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_sym("target"))
          )
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("kick"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_acr_kqueue_wake",
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("kick"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
          )
        )
      )
    )
  ));
}

/// Return Alien-S v2 routines shared by the sharded reactor threads.
[[nodiscard]] AlVal xa_acr_reactor_core_routines() {
  return xa_acr_reactor_concat(
    al_list(
      xa_acr_reactor_core_shard_routines(),
      xa_acr_reactor_core_route_routines(),
      xa_acr_reactor_core_heap_routines(),
      xa_acr_reactor_core_link_routines(),
      xa_acr_reactor_core_fdst_routines(),
      xa_acr_reactor_core_repoll_routines(),
      xa_acr_reactor_core_poll_routines(),
      xa_acr_reactor_core_stalled_routines(),
      xa_acr_reactor_core_steal_routines(),
      xa_acr_reactor_core_cancel_routines(),
      xa_acr_reactor_core_dispatch_routines(),
      xa_acr_reactor_core_ensure_routines(),
      xa_acr_reactor_core_wait_fd_routines(),
      xa_acr_reactor_core_publish_routines()
    )
  );
}

/// Return the stack-pinned reactor wait_park routine (kept under the 150 LOC function cap).
// local
[[nodiscard]] AlVal xa_acr_reactor_wait_park_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_reactor_wait_park", sexp(
    sexp(al_sym("fd"), al_sym("i64")),
    sexp(al_sym("events_mask"), al_sym("i64")),
    sexp(al_sym("dl0"), al_sym("i64")),
    sexp(al_sym("close_key"), al_sym("i64")),
    sexp(al_sym("key2"), al_sym("i64")),
    sexp(al_sym("persist0"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("if"),
    sexp(
      al_sym("=="),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
        int64_t{0}
      ),
      int64_t{0}
    ),
    sexp(al_sym("call-void"), "rt_acr_reactor_ensure")
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("persist"),
      al_sym("i64"),
      sexp(al_sym("and"), al_sym("persist0"), int64_t{1})
    ),
    sexp(al_sym("dtok"), al_sym("i64"), sexp(al_sym("shr"), al_sym("persist0"), int64_t{1})),
    sexp(
      al_sym("rel_p"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("dl0"), int64_t{0}),
        sexp(al_sym("-"), int64_t{0}, al_sym("dl0")),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("tns"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("rel_p"), int64_t{0}),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("rel_p")),
          int64_t{0}
        ),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("act0"),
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
      al_sym("dl"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("dl0"), int64_t{0}),
        int64_t{0},
        al_sym("dl0")
      )
    ),
    sexp(
      al_sym("sb"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_acr_reactor_lock_route", al_sym("fd"), al_sym("persist"))
    ),
    sexp(
      al_sym("owner"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64})
    ),
    sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
    sexp(
      al_sym("w"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{152}))
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("rel_p"), int64_t{0}),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("rel_p")),
      int64_t{0},
      int64_t{0}
    )
  ), sexp(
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
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
      sexp(al_sym("call-void"), "rt_acr_tcp_fd_unpin_cur"),
      sexp(al_sym("ret"), int64_t{-4})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("close_key"), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("ux_bit"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, int64_t{62}))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("and"), al_sym("close_key"), al_sym("ux_bit")),
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("close_key"), int64_t{1048577}),
            sexp(al_sym("u>"), al_sym("close_key"), int64_t{1152921504606846976LL}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_acr_tcp_fd_live_p",
                sexp(al_sym("-"), al_sym("close_key"), int64_t{1})
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
            sexp(al_sym("call-void"), "rt_acr_tcp_fd_unpin_cur"),
            sexp(al_sym("ret"), int64_t{-9})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("uh"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("and"),
                  al_sym("close_key"),
                  sexp(al_sym("-"), al_sym("ux_bit"), int64_t{1})
                ),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("uh"), int64_t{4096}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("sym-addr"), "rt_unix_fd_tab"),
                      sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("uh"), int64_t{4095}), int64_t{3})
                    )
                  ),
                  int64_t{0}
                ),
                al_sym("uh")
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
              sexp(al_sym("call-void"), "rt_acr_tcp_fd_unpin_cur"),
              sexp(al_sym("ret"), int64_t{-9})
            )
          )
        )
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("!="), al_sym("key2"), int64_t{0}),
      sexp(
        al_sym("or"),
        sexp(al_sym("<"), al_sym("key2"), int64_t{1048577}),
        sexp(al_sym("u>"), al_sym("key2"), int64_t{1152921504606846976LL}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_acr_tcp_fd_live_p",
            sexp(al_sym("-"), al_sym("key2"), int64_t{1})
          ),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
      sexp(al_sym("call-void"), "rt_acr_tcp_fd_unpin_cur"),
      sexp(al_sym("ret"), int64_t{-9})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("dtok"), int64_t{0}),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("fdst_d"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("fd"), int64_t{1048576}),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
              int64_t{0}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("epp"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("fdst_d"), int64_t{0}),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("fdst_d"), int64_t{4}),
              sexp(al_sym("shl"), al_sym("fd"), int64_t{6})
            ),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("epp"), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("epp")), int64_t{0})
            ),
            sexp(al_sym("-"), al_sym("dtok"), int64_t{1})
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
          sexp(al_sym("call-void"), "rt_acr_tcp_fd_unpin_cur"),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    )
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("w")),
    int64_t{144},
    int64_t{0}
  ), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("defer_rel"), al_sym("i64"), int64_t{0})),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("rel_p"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cw"),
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
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("owner"), int64_t{0}),
            sexp(al_sym("!="), al_sym("cw"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72}),
                int64_t{1}
              ),
              al_sym("owner")
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("dl"), int64_t{1}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{144},
              al_sym("tns")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48}),
                    int64_t{0}
                  ),
                  sexp(al_sym("=="), al_sym("events_mask"), int64_t{1})
                ),
                sexp(al_sym(">="), al_sym("tns"), int64_t{50000000})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("stc"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{48})
                  )
                ),
                sexp(al_sym("set!"), al_sym("defer_rel"), int64_t{1}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ln"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126464})),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
                      int64_t{0},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("ln"), int64_t{0}),
                        al_sym("ln"),
                        int64_t{1}
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("now"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
                sexp(al_sym("call-void"), "rt_acr_tcp_fd_unpin_cur"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(al_sym("set!"), al_sym("dl"), sexp(al_sym("+"), al_sym("now"), al_sym("tns")))
          )
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{16},
      al_sym("fd")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{24},
      al_sym("events_mask")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{32},
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("defer_rel"), int64_t{0}),
        int64_t{0},
        al_sym("dl")
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{40},
      al_sym("act")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{48},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{56},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{64},
      al_sym("close_key")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{72},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{80},
      al_sym("key2")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{88},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{104},
      int64_t{0}
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("act")),
      int64_t{216},
      int64_t{0}
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("dl"), int64_t{0}),
        sexp(al_sym("=="), al_sym("defer_rel"), int64_t{0}),
        sexp(
          al_sym("<"),
          sexp(al_sym("call"), "rt_acr_reactor_heap_push", al_sym("sb"), al_sym("w")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
        sexp(al_sym("call-void"), "rt_acr_tcp_fd_unpin_cur"),
        sexp(al_sym("ret"), int64_t{-12})
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("ring"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("owner"), int64_t{0}),
              sexp(al_sym("!="), al_sym("persist"), int64_t{0})
            ),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48}),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("sp"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("ring"), int64_t{0}),
              sexp(al_sym("u<"), al_sym("fd"), int64_t{65536})
            ),
            sexp(al_sym("call"), "rt_acr_reactor_fdst_ptr", al_sym("fd")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("on_ring"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("owner"), int64_t{0}),
              sexp(al_sym("!="), al_sym("persist"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{40}),
                int64_t{0}
              )
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("sp"), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("st"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
              )
            ),
            sexp(
              al_sym("mask"),
              al_sym("i64"),
              sexp(al_sym("or"), sexp(al_sym("and"), al_sym("events_mask"), int64_t{5}), int64_t{24})
            ),
            sexp(al_sym("ready"), al_sym("i64"), sexp(al_sym("and"), al_sym("st"), al_sym("mask")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("st"), int64_t{128}), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ready"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("sp")),
                    int64_t{0},
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("and"), al_sym("st"), sexp(al_sym("xor"), al_sym("mask"), int64_t{-1}))
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_acr_reactor_heap_remove", al_sym("sb"), al_sym("w")),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
                  sexp(al_sym("call-void"), "rt_acr_tcp_fd_unpin_cur"),
                  sexp(al_sym("ret"), al_sym("ready"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("out"),
                    al_sym("i64"),
                    sexp(al_sym("and"), al_sym("events_mask"), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{24}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("out"), int64_t{0}),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{56}),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("on_ring"), int64_t{2}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_uring_watch_locked",
                      al_sym("ring"),
                      al_sym("sp"),
                      al_sym("fd"),
                      al_sym("out")
                    ),
                    sexp(al_sym("set!"), al_sym("on_ring"), int64_t{3})
                  )
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{112},
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("on_ring"), int64_t{3}),
          int64_t{2},
          al_sym("on_ring")
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("on_ring"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_reactor_link_locked", al_sym("whd"), al_sym("w")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("on_ring"), int64_t{1}),
            sexp(al_sym("call-void"), "rt_acr_uring_queue_locked", al_sym("sb"), al_sym("w"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_reactor_epoll_link_locked",
                al_sym("sb"),
                al_sym("w"),
                al_sym("persist")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("defer_rel"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_reactor_heap_remove", al_sym("sb"), al_sym("w"))
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
              sexp(al_sym("call-void"), "rt_acr_tcp_fd_unpin_cur"),
              sexp(al_sym("ret"), al_sym("rc"))
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("defer_rel"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{80}),
                int64_t{2}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{80},
              sexp(
                al_sym("or"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{80}),
                int64_t{2}
              )
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_reactor_publish_wait",
          al_sym("sb"),
          al_sym("owner"),
          al_sym("dl"),
          al_sym("on_ring")
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("pins_u"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_pins_raw")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("pins_u"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cw_u"),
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
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("cw_u"), int64_t{0}),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("pins_u"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cw_u")),
                      int64_t{72}
                    ),
                    int64_t{6}
                  )
                )
              ),
              int64_t{0},
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(al_sym("call-void"), "rt_acr_park_wait_io", al_sym("act")),
    sexp(
      al_sym("while"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{56}
        ),
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_acr_park_wait_io", al_sym("act"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("rel_p"), int64_t{0}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("rel_p")),
        int64_t{0},
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{144}),
            int64_t{0}
          ),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{32}),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("ret"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
    )
  ))));
}

/// Return the dedicated worker-local ET deferred EPOLLIN fast path for rt_acr_tcp_read_pinned.
// local
[[nodiscard]] AlVal xa_acr_reactor_wait_park_fast_routines() {
  return al_quasiquote(sexp(sexp(al_sym("routine"), "rt_acr_reactor_wait_park_fast", sexp(
    sexp(al_sym("fd"), al_sym("i64")),
    sexp(al_sym("th"), al_sym("i64")),
    sexp(al_sym("tslot"), al_sym("i64")),
    sexp(al_sym("relp"), al_sym("i64")),
    sexp(al_sym("cw"), al_sym("i64")),
    sexp(al_sym("dtok"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("fdst"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("shs"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("wid"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72})
    ),
    sexp(al_sym("want"), al_sym("i64"), sexp(al_sym("+"), al_sym("wid"), int64_t{1})),
    sexp(
      al_sym("sp"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fdst"), int64_t{0}),
        sexp(al_sym("+"), al_sym("fdst"), sexp(al_sym("shl"), al_sym("fd"), int64_t{6})),
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), al_sym("sp"), int64_t{0}),
      sexp(al_sym("=="), al_sym("shs"), int64_t{0}),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sp")),
          int64_t{16}
        ),
        al_sym("want")
      )
    ),
    sexp(
      al_sym("tailcall"),
      "rt_acr_reactor_wait_park",
      al_sym("fd"),
      int64_t{1},
      sexp(al_sym("-"), int64_t{0}, al_sym("relp")),
      sexp(al_sym("+"), al_sym("th"), int64_t{1}),
      int64_t{0},
      sexp(al_sym("or"), int64_t{1}, sexp(al_sym("shl"), al_sym("dtok"), int64_t{1}))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("sb"),
      al_sym("i64"),
      sexp(al_sym("+"), al_sym("shs"), sexp(al_sym("shl"), al_sym("wid"), int64_t{7}))
    ),
    sexp(
      al_sym("w"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{152}))
    ),
    sexp(
      al_sym("tns"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("relp")),
        int64_t{0}
      )
    ),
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
    ),
    sexp(
      al_sym("pins_u"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_pins_raw")),
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("wp0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w")))),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{8}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{16}, al_sym("fd")),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{24}, int64_t{1}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{32}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{40}, al_sym("act")),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{48}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{56}, int64_t{0}),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      al_sym("wp0"),
      int64_t{64},
      sexp(al_sym("+"), al_sym("th"), int64_t{1})
    ),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{72}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{80}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{88}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{104}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{112}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{128}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp0"), int64_t{144}, al_sym("tns"))
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(
        al_sym("xchg"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sb")),
        int64_t{0},
        int64_t{1}
      ),
      int64_t{0}
    ),
    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb"))
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("st"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sp")),
          int64_t{16}
        ),
        al_sym("want")
      ),
      sexp(
        al_sym("!="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48}),
        int64_t{0}
      ),
      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("st"), int64_t{128}), int64_t{0})
    ),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sb")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("tailcall"),
        "rt_acr_reactor_wait_park",
        al_sym("fd"),
        int64_t{1},
        sexp(al_sym("-"), int64_t{0}, al_sym("relp")),
        sexp(al_sym("+"), al_sym("th"), int64_t{1}),
        int64_t{0},
        sexp(al_sym("or"), int64_t{1}, sexp(al_sym("shl"), al_sym("dtok"), int64_t{1}))
      )
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("ps_u"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("pins_u"), int64_t{0}),
          sexp(al_sym("+"), al_sym("pins_u"), sexp(al_sym("shl"), al_sym("wid"), int64_t{6})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("relp")),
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
          sexp(al_sym("i64->ptr"), al_sym("sb")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ps_u"), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ps_u")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{-4})
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("sth"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tslot")),
            int64_t{8}
          )
        ),
        sexp(
          al_sym("genh"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tslot")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("sth"), int64_t{2097151}), int64_t{0}),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sth"), int64_t{2097152}), int64_t{0}),
          sexp(al_sym("!="), al_sym("genh"), sexp(al_sym("shr"), al_sym("th"), int64_t{20}))
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("ps_u"), int64_t{0}),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ps_u")),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{-9})
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("dtok"), int64_t{0}),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{4})
          ),
          sexp(al_sym("-"), al_sym("dtok"), int64_t{1})
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sb")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ps_u"), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ps_u")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("ready"), al_sym("i64"), sexp(al_sym("and"), al_sym("st"), int64_t{25}))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("ready"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("sp")),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("and"), al_sym("st"), int64_t{-26}))
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("ps_u"), int64_t{0}),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ps_u")),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), al_sym("ready"))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("wp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w"))),
        sexp(
          al_sym("old_hd"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{24})
        ),
        sexp(
          al_sym("fh"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{8})
        )
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{0}, al_sym("old_hd")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{120}, al_sym("fh")),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{216},
        int64_t{0}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("old_hd"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("old_hd")),
          int64_t{8},
          al_sym("w")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sb")),
        int64_t{24},
        al_sym("w")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fh"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("fh")),
          int64_t{128},
          al_sym("w")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sp")),
        int64_t{8},
        al_sym("w")
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sb")),
        int64_t{32},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{32}),
          int64_t{1}
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("sbf"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{80})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("sbf"), int64_t{2}), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("stc"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{48})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ln"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126464})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
                int64_t{0},
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("ln"), int64_t{0}),
                  al_sym("ln"),
                  int64_t{1}
                )
              )
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{80},
            sexp(al_sym("or"), al_sym("sbf"), int64_t{2})
          )
        )
      )
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("sb")),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("ps_u"), int64_t{0}),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ps_u")),
        int64_t{0},
        int64_t{0}
      )
    ),
    al_unquote(xa_acr_links_io_fast_handoff_form(int64_t{127})),
    sexp(
      al_sym("while"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{56}
        ),
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_acr_park_wait_io", al_sym("act"))
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("relp")),
      int64_t{0},
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{144}),
          int64_t{0}
        ),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{32}),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("ret"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
    )
  )))))));
}

/// Return the public wait-fd wrapper routines (placed right after rt_acr_reactor_wait_park in forms order).
// local
[[nodiscard]] AlVal xa_acr_reactor_wait_entry_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_wait_fd",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("events_mask"), al_sym("i64")),
        sexp(al_sym("timeout_ms"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_acr_reactor_wait_fd_key",
        al_sym("fd"),
        al_sym("events_mask"),
        al_sym("timeout_ms"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_epoll_wait_fd",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("events"), al_sym("i64")),
        sexp(al_sym("timeout_ms"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_acr_reactor_wait_fd",
        al_sym("fd"),
        al_sym("events"),
        al_sym("timeout_ms")
      )
    )
  );
}

/// Return the reactor park and wait-fd routines in exact signature order.
[[nodiscard]] AlVal xa_acr_reactor_wait_routines() {
  return xa_acr_reactor_concat(
    al_list(
      xa_acr_reactor_wait_park_routines(),
      xa_acr_reactor_wait_park_fast_routines(),
      xa_acr_reactor_wait_entry_routines()
    )
  );
}

/// Install opt-in shutdown signal handlers and consume their bits from a cooperative timer wait.
[[nodiscard]] AlVal xa_acr_reactor_signal_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_signal_record",
      sexp(sexp(al_sym("raw_sig"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sig"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("raw_sig"))
            )
          ),
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_shutdown_pending"))
          ),
          sexp(
            al_sym("bit"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sig"), int64_t{2}),
              int64_t{1},
              int64_t{2}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("sig"), int64_t{2}),
            sexp(al_sym("!="), al_sym("sig"), int64_t{15})
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("old"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("p"), int64_t{0})
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("_seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                al_sym("p"),
                int64_t{0},
                al_sym("old"),
                sexp(al_sym("or"), al_sym("old"), al_sym("bit"))
              ),
              sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret")))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_signal_arm",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(
        al_sym("impl"),
        sexp(al_sym("acr-lib"), sexp(al_sym("ret"), sexp(nullptr))),
        sexp(al_sym("portable"), sexp(al_sym("progn")))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_shutdown_lock")),
          sexp(al_sym("armed"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_shutdown_armed"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("armed")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("armed")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("sa"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
              sexp(al_sym("old"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("sa"),
              int64_t{0},
              sexp(al_sym("sym-addr"), "rt_acr_signal_record")
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sa"), int64_t{8}, int64_t{268435456}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sa"), int64_t{16}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sa"), int64_t{24}, int64_t{16386}),
            sexp(
              al_sym("impl"),
              sexp(al_sym("apple"), sexp(al_sym("progn"))),
              sexp(
                al_sym("x86-64"),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sa"), int64_t{8}, int64_t{335544320}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("sa"),
                  int64_t{16},
                  sexp(al_sym("sym-addr"), "rt_acr_signal_return")
                )
              ),
              sexp(al_sym("portable"), sexp(al_sym("progn")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym(">="),
                sexp(
                  al_sym("sys"),
                  al_sym("rt_sigaction"),
                  int64_t{15},
                  sexp(al_sym("ptr->i64"), al_sym("sa")),
                  sexp(al_sym("ptr->i64"), al_sym("old")),
                  int64_t{8}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym(">="),
                  sexp(
                    al_sym("sys"),
                    al_sym("rt_sigaction"),
                    int64_t{2},
                    sexp(al_sym("ptr->i64"), al_sym("sa")),
                    int64_t{0},
                    int64_t{8}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("armed")),
                  int64_t{0},
                  int64_t{1}
                ),
                sexp(
                  al_sym("sys-void"),
                  al_sym("rt_sigaction"),
                  int64_t{15},
                  sexp(al_sym("ptr->i64"), al_sym("old")),
                  int64_t{0},
                  int64_t{8}
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("armed")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_signal_take",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_shutdown_pending"))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("old"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("p"), int64_t{0})
              ),
              sexp(
                al_sym("bit"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("old"), int64_t{1}), int64_t{0}),
                  int64_t{1},
                  int64_t{2}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("old"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("_seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                al_sym("p"),
                int64_t{0},
                al_sym("old"),
                sexp(al_sym("xor"), al_sym("old"), al_sym("bit"))
              ),
              sexp(
                al_sym("if"),
                al_sym("ok"),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("bit"), int64_t{1}),
                      int64_t{16},
                      int64_t{120}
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
      al_sym("routine"),
      "rt_acr_signal_wait",
      sexp(sexp(al_sym("ms"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("timeout"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_val_to_raw_i64", al_sym("ms"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("val->i64"), sexp(al_sym("call"), "rt_acr_signal_arm")),
            sexp(al_sym("val->i64"), sexp(nullptr))
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("first"), al_sym("val"), sexp(al_sym("call"), "rt_acr_signal_take"))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(al_sym("val->i64"), al_sym("first")),
                sexp(al_sym("val->i64"), sexp(nullptr))
              ),
              sexp(al_sym("=="), al_sym("timeout"), int64_t{0})
            ),
            sexp(al_sym("ret"), al_sym("first"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
            sexp(al_sym("cap"), al_sym("i64"), int64_t{9223372036854775807LL})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("now"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ns"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("timeout"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("timeout"), int64_t{9223372036854LL})
                  ),
                  al_sym("cap"),
                  sexp(al_sym("*"), al_sym("timeout"), int64_t{1000000})
                )
              ),
              sexp(
                al_sym("dl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("ns"), sexp(al_sym("-"), al_sym("cap"), al_sym("now"))),
                  al_sym("cap"),
                  sexp(al_sym("+"), al_sym("now"), al_sym("ns"))
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("now"), int64_t{0}),
                sexp(al_sym("<"), al_sym("now"), al_sym("dl"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("left"), al_sym("i64"), sexp(al_sym("-"), al_sym("dl"), al_sym("now"))),
                  sexp(
                    al_sym("slice"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      al_sym("now"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("left"), int64_t{10000000}),
                        al_sym("left"),
                        int64_t{10000000}
                      )
                    )
                  ),
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_reactor_wait_park",
                      int64_t{-1},
                      int64_t{0},
                      al_sym("slice"),
                      int64_t{0},
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
                  sexp(al_sym("call-void"), "rt_acr_poll_slow")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("sig"), al_sym("val"), sexp(al_sym("call"), "rt_acr_signal_take"))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("val->i64"), al_sym("sig")),
                    sexp(al_sym("val->i64"), sexp(nullptr))
                  ),
                  sexp(al_sym("ret"), al_sym("sig"))
                )
              ),
              sexp(al_sym("set!"), al_sym("now"), sexp(al_sym("call"), "rt_acr_now_ns"))
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      )
    )
  );
}

