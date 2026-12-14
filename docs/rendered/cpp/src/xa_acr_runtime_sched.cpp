// [Alien pure view (cpp) | 36 fns, 0 structs | 0 effectful]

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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }

[[nodiscard]] AlVal xa_acr_rt_sched_worker_poll();

/// Emit worker-local pooling and initial actor context setup.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_init_tc() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_pool_pop",
      sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("ssz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64"), al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("phead"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{128}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("phead"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("phead"), int64_t{122960}), int64_t{0}),
              al_sym("ssz")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("pcnt"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{136}))),
            sexp(
              al_sym("@s"),
              al_sym("w"),
              int64_t{128},
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("phead"), int64_t{122944}), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("pcnt"), int64_t{0}),
              sexp(
                al_sym("@s"),
                al_sym("w"),
                int64_t{136},
                sexp(al_sym("-"), al_sym("pcnt"), int64_t{1})
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
            sexp(
              al_sym("ret"),
              al_sym("phead"),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("phead"), int64_t{122952}), int64_t{0}),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("phead"), int64_t{122968}), int64_t{0}),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("phead"), int64_t{122976}), int64_t{0})
            )
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
      sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_init_tc",
      sexp(
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("rb"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{32})),
          sexp(al_sym("stk"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{40})),
          sexp(al_sym("ssz"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{48})),
          sexp(al_sym("slab_on"), al_sym("i64"), sexp(al_sym("@gla"), "acr_slab_enabled")),
          sexp(
            al_sym("top"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("slab_on"), int64_t{0}),
              al_sym("tc"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("stk"), al_sym("ssz")), int64_t{2560})
            )
          ),
          sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc"))),
          sexp(al_sym("nsz"), al_sym("i64"), sexp(al_sym("@gla"), "acr_nursery_bytes")),
          sexp(al_sym("guard_off"), al_sym("i64"), sexp(al_sym("@gla"), "acr_guard_bytes")),
          sexp(al_sym("nid"), al_sym("i64"), sexp(al_sym("@gla"), "rt_node_id"))
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{63392}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{0}, al_sym("tc")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("tp"),
          int64_t{8},
          sexp(
            al_sym("or"),
            sexp(al_sym("shl"), al_sym("nid"), int64_t{32}),
            sexp(
              al_sym("and"),
              sexp(al_sym("@l"), al_sym("act"), int64_t{0}),
              int64_t{4294967295LL}
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{16}, al_sym("ns")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("tp"),
          int64_t{24},
          sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{32}, al_sym("nsz")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{80}, al_sym("nsz")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{120}, al_sym("rb")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{136}, int64_t{512}),
        sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{232}, sexp(nullptr)),
        sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{240}, sexp(nullptr)),
        sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{248}, sexp(nullptr)),
        sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{256}, sexp(nullptr)),
        sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{272}, int64_t{1}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("tp"),
          int64_t{504},
          sexp(al_sym("+"), al_sym("stk"), al_sym("guard_off"))
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
          int64_t{0},
          sexp(al_sym("@gla"), "acr_slice_budget")
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122888}),
          int64_t{0},
          al_sym("act")
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122896}),
          int64_t{0},
          al_sym("w")
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122904}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122912}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122920}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122928}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122936}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122944}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122952}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122960}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122968}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122976}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{184}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("pol"), al_sym("i64"), sexp(al_sym("@gla"), "acr_nursery_max"))),
          sexp(
            al_sym("@s"),
            sexp(al_sym("+"), al_sym("tc"), int64_t{122992}),
            int64_t{0},
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pol"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("pol")),
              al_sym("pol")
            )
          )
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{123000}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("call"),
            "rt_acr_ctx_init_frame",
            al_sym("top"),
            sexp(al_sym("sym-addr"), "rt_acr_actor_entry"),
            al_sym("ns"),
            sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))
          )
        )
      )
    )
  );
}

/// Build locked mailbox admission, inline publication, and enqueue forms.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_delivery_mailbox() {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("mlen"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{168})),
      sexp(
        al_sym("plen"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{112}), int64_t{0}),
          sexp(al_sym("@la"), al_sym("act"), int64_t{224}),
          int64_t{0}
        )
      ),
      sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("@gla"), "acr_max_mbox")),
      sexp(al_sym("tot"), al_sym("i64"), sexp(al_sym("+"), al_sym("mlen"), al_sym("plen")))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), sexp(al_sym("+"), al_sym("tot"), int64_t{1}), al_sym("mcap")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("dlen"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("tot"), al_sym("mcap")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("btc0"), al_sym("i64"), sexp(al_sym("@la"), al_sym("act"), int64_t{32}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("btc0"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("@la"), sexp(al_sym("+"), al_sym("btc0"), int64_t{122960}), int64_t{0}),
                  int64_t{0}
                )
              ),
              sexp(al_sym("set!"), al_sym("dlen"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), sexp(al_sym("+"), al_sym("tot"), al_sym("dlen")), al_sym("mcap")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("@unspin"), al_sym("mlk")),
            sexp(al_sym("ret"), int64_t{-1})
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("immediate"), int64_t{1}),
        sexp(al_sym("=="), al_sym("mlen"), int64_t{0}),
        sexp(al_sym("=="), al_sym("plen"), int64_t{0}),
        sexp(al_sym(">"), al_sym("mcap"), int64_t{1}),
        sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{16}), int64_t{4}),
        sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{144}), int64_t{0}),
        sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{128}), int64_t{-2})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur_tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("cur_act"),
            al_sym("i64"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122888}), int64_t{0})
          ),
          sexp(
            al_sym("cur_w"),
            al_sym("i64"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122896}), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("cur_act"), int64_t{0}),
            sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(al_sym("@la"), al_sym("act"), int64_t{8}),
              sexp(al_sym("@l"), al_sym("cur_w"), int64_t{72})
            ),
            sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("cur_w"), int64_t{80}), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("cur_w"), int64_t{8}), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_sim_seed"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("cl_em0"), al_sym("i64"), int64_t{0})),
            al_unquote(xa_acr_cl_owner_empty_form(al_sym("cur_w"), al_sym("cl_em0"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("cl_em0"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("btc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{32}))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("btc"), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{24}), int64_t{0}),
                    sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{248}), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("btc"), int64_t{122960}), int64_t{0}),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
                    sexp(
                      al_sym("@s"),
                      sexp(al_sym("+"), al_sym("btc"), int64_t{122960}),
                      int64_t{0},
                      sexp(al_sym("xor"), al_sym("payload"), int64_t{3})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("old_rn"),
                          al_sym("i64"),
                          sexp(
                            al_sym("xchg"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                            int64_t{80},
                            al_sym("act")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("old_rn"), int64_t{0}),
                        al_unquote(xa_acr_cl_push_pub_form(al_sym("cur_w"), al_sym("old_rn"), nullptr))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("wake_i"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_idle_nappers"), int64_t{0}),
                                sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_idle_sleepers"), int64_t{0})
                              ),
                              int64_t{1},
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(al_sym("@unspin"), al_sym("mlk")),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("old_rn"), int64_t{0}),
                          sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("cur_w")),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("wake_i"), int64_t{0}),
                            sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_sym("cur_w"))
                          )
                        ),
                        sexp(al_sym("ret"), int64_t{1})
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
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("immediate"), int64_t{1}),
        sexp(al_sym("=="), al_sym("mlen"), int64_t{0})
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("@s"),
          al_sym("act"),
          int64_t{200},
          sexp(al_sym("xor"), al_sym("payload"), int64_t{3})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("plen"), int64_t{0}),
            sexp(al_sym(">"), al_sym("mcap"), int64_t{1})
          ),
          sexp(al_sym("set!"), al_sym("can_direct"), int64_t{1})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tl"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{80})),
          sexp(al_sym("msg"), al_sym("i64"), al_sym("payload")),
          sexp(al_sym("append_node"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("immediate"), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("wi"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("tl"), int64_t{0}),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("@l"), al_sym("tl"), int64_t{16}),
                        sexp(al_sym("shl"), int64_t{1}, int64_t{59})
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("@l"), al_sym("tl"), int64_t{32}),
                  int64_t{256}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("wi"), int64_t{256}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tl")),
                  al_sym("wi"),
                  int64_t{8},
                  int64_t{40},
                  al_sym("payload")
                ),
                sexp(
                  al_sym("@s"),
                  al_sym("tl"),
                  int64_t{32},
                  sexp(al_sym("+"), al_sym("wi"), int64_t{1})
                ),
                sexp(al_sym("set!"), al_sym("append_node"), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("msg"), sexp(al_sym("call"), "rt_acr_msg_alloc")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("msg"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
                    sexp(al_sym("ret"), int64_t{-2})
                  )
                ),
                sexp(
                  al_sym("@s"),
                  al_sym("msg"),
                  int64_t{16},
                  sexp(al_sym("shl"), int64_t{1}, int64_t{59})
                ),
                sexp(al_sym("@s"), al_sym("msg"), int64_t{24}, int64_t{0}),
                sexp(al_sym("@s"), al_sym("msg"), int64_t{32}, int64_t{1}),
                sexp(al_sym("@s"), al_sym("msg"), int64_t{40}, al_sym("payload"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("immediate"), int64_t{2}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("c0"), al_sym("i64"), sexp(al_sym("@l"), al_sym("payload"), int64_t{0})),
                sexp(al_sym("c1"), al_sym("i64"), sexp(al_sym("@l"), al_sym("payload"), int64_t{8})),
                sexp(
                  al_sym("wi"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("tl"), int64_t{0}),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("@l"), al_sym("tl"), int64_t{16}),
                          sexp(al_sym("shl"), int64_t{1}, int64_t{59})
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("@l"), al_sym("tl"), int64_t{32}),
                    int64_t{256}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("wi"), int64_t{253}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tl")),
                    al_sym("wi"),
                    int64_t{8},
                    int64_t{40},
                    int64_t{4}
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tl")),
                    sexp(al_sym("+"), al_sym("wi"), int64_t{1}),
                    int64_t{8},
                    int64_t{40},
                    al_sym("c0")
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tl")),
                    sexp(al_sym("+"), al_sym("wi"), int64_t{2}),
                    int64_t{8},
                    int64_t{40},
                    al_sym("c1")
                  ),
                  sexp(
                    al_sym("@s"),
                    al_sym("tl"),
                    int64_t{32},
                    sexp(al_sym("+"), al_sym("wi"), int64_t{3})
                  ),
                  sexp(al_sym("set!"), al_sym("append_node"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("msg"), sexp(al_sym("call"), "rt_acr_msg_alloc")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("msg"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
                      sexp(al_sym("ret"), int64_t{-2})
                    )
                  ),
                  sexp(
                    al_sym("@s"),
                    al_sym("msg"),
                    int64_t{16},
                    sexp(al_sym("shl"), int64_t{1}, int64_t{59})
                  ),
                  sexp(al_sym("@s"), al_sym("msg"), int64_t{24}, int64_t{0}),
                  sexp(al_sym("@s"), al_sym("msg"), int64_t{32}, int64_t{3}),
                  sexp(al_sym("@s"), al_sym("msg"), int64_t{40}, int64_t{4}),
                  sexp(al_sym("@s"), al_sym("msg"), int64_t{48}, al_sym("c0")),
                  sexp(al_sym("@s"), al_sym("msg"), int64_t{56}, al_sym("c1"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("append_node"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("@s"), al_sym("msg"), int64_t{0}, int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tl"), int64_t{0}),
              sexp(al_sym("@s"), al_sym("act"), int64_t{72}, al_sym("msg")),
              sexp(al_sym("@s"), al_sym("tl"), int64_t{0}, al_sym("msg"))
            ),
            sexp(al_sym("@s"), al_sym("act"), int64_t{80}, al_sym("msg"))
          )
        )
      )
    ),
    sexp(
      al_sym("set!"),
      al_sym("notify"),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("mlen"), int64_t{0}),
        int64_t{1},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("@s"),
      al_sym("act"),
      int64_t{168},
      sexp(al_sym("+"), al_sym("mlen"), int64_t{1})
    )
  ));
}

/// Build the worker-locked wake and handoff retry loop.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_delivery_wake_loop() {
  return al_quasiquote(sexp(
    al_sym("while"),
    sexp(al_sym("=="), int64_t{1}, int64_t{1}),
    sexp(
      al_sym("set!"),
      al_sym("w"),
      sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("widx"), int64_t{192}))
    ),
    sexp(al_sym("@spin"), al_sym("w")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("widx2"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{8}))),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("widx2"), al_sym("widx")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("timed"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{144}), int64_t{0}),
                  sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{128}), int64_t{-2})
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(al_sym("sim_d"), al_sym("i64"), sexp(al_sym("@gla"), "acr_sim_seed"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("timed"), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{16}), int64_t{4})
            ),
            sexp(al_sym("call-void"), "rt_acr_timer_remove_locked", al_sym("w"), al_sym("act"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{16}), int64_t{4}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("can_direct"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("timed"), int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("btc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{32}))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("btc"), int64_t{0}),
                      sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{24}), int64_t{0}),
                      sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{248}), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("btc"), int64_t{122960}), int64_t{0}),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("@s"),
                        sexp(al_sym("+"), al_sym("btc"), int64_t{122960}),
                        int64_t{0},
                        sexp(al_sym("xor"), al_sym("payload"), int64_t{3})
                      ),
                      sexp(al_sym("@s"), al_sym("act"), int64_t{200}, int64_t{0}),
                      sexp(al_sym("@s"), al_sym("act"), int64_t{168}, int64_t{0})
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("cw_cl"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                  al_unquote(xa_acr_cl_len_set_form(al_sym("cur_w"), al_sym("cw_cl")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("cur_act"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("sim_d"), int64_t{0}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("timed"), int64_t{0}),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("w"), int64_t{8}), int64_t{0}),
                        sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("cur_w"), int64_t{8}), int64_t{0}),
                        sexp(al_sym("=="), al_sym("cw_cl"), int64_t{0})
                      )
                    ),
                    sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("cur_w"), int64_t{80}), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("w"), al_sym("cur_w")),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("@sr"),
                          al_sym("act"),
                          int64_t{8},
                          sexp(al_sym("@l"), al_sym("cur_w"), int64_t{72})
                        ),
                        sexp(
                          al_sym("@s"),
                          al_sym("w"),
                          int64_t{56},
                          sexp(al_sym("-"), sexp(al_sym("@l"), al_sym("w"), int64_t{56}), int64_t{1})
                        ),
                        sexp(al_sym("@unspin"), al_sym("w")),
                        sexp(al_sym("set!"), al_sym("w"), al_sym("cur_w")),
                        sexp(al_sym("@spin"), al_sym("w")),
                        sexp(
                          al_sym("@s"),
                          al_sym("w"),
                          int64_t{56},
                          sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("w"), int64_t{56}), int64_t{1})
                        )
                      )
                    ),
                    sexp(al_sym("@s"), al_sym("act"), int64_t{56}, int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("old_next"),
                          al_sym("i64"),
                          sexp(
                            al_sym("xchg"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("w")),
                            int64_t{80},
                            al_sym("act")
                          )
                        ),
                        sexp(al_sym("w_cl0"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("old_next"), int64_t{0}),
                        al_unquote(xa_acr_cl_push_pub_form(al_sym("w"), al_sym("old_next"), true))
                      ),
                      al_unquote(xa_acr_cl_len_set_form(al_sym("w"), al_sym("w_cl0"))),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("w"), int64_t{8}), int64_t{0}),
                          sexp(al_sym("!="), al_sym("w_cl0"), int64_t{0})
                        ),
                        sexp(al_sym("set!"), al_sym("wake_peer"), int64_t{1}),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_idle_sleepers"), int64_t{0}),
                            sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_idle_nappers"), int64_t{0})
                          ),
                          sexp(al_sym("set!"), al_sym("wake_idle"), int64_t{1})
                        )
                      )
                    ),
                    sexp(al_sym("@unspin"), al_sym("w")),
                    sexp(al_sym("set!"), al_sym("handoff"), int64_t{1})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("cdep"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                            sexp(al_sym("+"), sexp(al_sym("@la"), al_sym("cur_w"), int64_t{152}), al_sym("cw_cl")),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("!="), al_sym("w"), al_sym("cur_w")),
                          sexp(al_sym("!="), al_sym("cur_act"), int64_t{0}),
                          sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                          sexp(al_sym("=="), al_sym("timed"), int64_t{0}),
                          sexp(al_sym("<"), al_sym("cdep"), int64_t{64}),
                          sexp(al_sym("=="), al_sym("sim_d"), int64_t{0})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("@sr"),
                            al_sym("act"),
                            int64_t{8},
                            sexp(al_sym("@l"), al_sym("cur_w"), int64_t{72})
                          ),
                          sexp(
                            al_sym("@s"),
                            al_sym("w"),
                            int64_t{56},
                            sexp(al_sym("-"), sexp(al_sym("@l"), al_sym("w"), int64_t{56}), int64_t{1})
                          ),
                          sexp(al_sym("@unspin"), al_sym("w")),
                          sexp(al_sym("set!"), al_sym("w"), al_sym("cur_w")),
                          sexp(al_sym("@spin"), al_sym("w")),
                          sexp(
                            al_sym("@s"),
                            al_sym("w"),
                            int64_t{56},
                            sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("w"), int64_t{56}), int64_t{1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("nwk"), al_sym("i64"), sexp(al_sym("@gla"), "acr_nworkers"))),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("=="), al_sym("w"), al_sym("cur_w")),
                            sexp(al_sym("!="), al_sym("cur_act"), int64_t{0}),
                            sexp(al_sym(">"), al_sym("nwk"), int64_t{1}),
                            sexp(al_sym("=="), al_sym("timed"), int64_t{0}),
                            sexp(al_sym(">="), al_sym("cdep"), int64_t{64})
                          ),
                          sexp(
                            al_sym("let*"),
                            sexp(
                              sexp(al_sym("cidx"), al_sym("i64"), sexp(al_sym("@l"), al_sym("cur_w"), int64_t{72})),
                              sexp(al_sym("aid"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{0})),
                              sexp(al_sym("nmask"), al_sym("i64"), sexp(al_sym("-"), al_sym("nwk"), int64_t{1})),
                              sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("and"), al_sym("aid"), al_sym("nmask"))),
                              sexp(
                                al_sym("oidx"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("nwk"), al_sym("nmask")), int64_t{0}),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("r"), al_sym("cidx")),
                                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("r"), int64_t{1}), al_sym("nmask")),
                                    al_sym("r")
                                  ),
                                  sexp(
                                    al_sym("urem"),
                                    sexp(
                                      al_sym("+"),
                                      sexp(al_sym("+"), al_sym("cidx"), int64_t{1}),
                                      sexp(al_sym("urem"), al_sym("aid"), al_sym("nmask"))
                                    ),
                                    al_sym("nwk")
                                  )
                                )
                              ),
                              sexp(
                                al_sym("ow"),
                                al_sym("i64"),
                                sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("oidx"), int64_t{192}))
                              )
                            ),
                            sexp(al_sym("@sr"), al_sym("act"), int64_t{8}, al_sym("oidx")),
                            sexp(
                              al_sym("@s"),
                              al_sym("w"),
                              int64_t{56},
                              sexp(al_sym("-"), sexp(al_sym("@l"), al_sym("w"), int64_t{56}), int64_t{1})
                            ),
                            sexp(al_sym("@unspin"), al_sym("w")),
                            sexp(al_sym("set!"), al_sym("w"), al_sym("ow")),
                            sexp(al_sym("@spin"), al_sym("w")),
                            sexp(
                              al_sym("@s"),
                              al_sym("w"),
                              int64_t{56},
                              sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("w"), int64_t{56}), int64_t{1})
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("w"), al_sym("cur_w")),
                        sexp(al_sym("=="), al_sym("sim_d"), int64_t{0}),
                        sexp(al_sym("=="), al_sym("timed"), int64_t{0})
                      ),
                      al_unquote(xa_acr_cl_push_pub_form(al_sym("w"), al_sym("act"), true)),
                      sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("act"))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("w_cl1"), al_sym("i64"), int64_t{0})),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("w"), al_sym("cur_w")),
                        al_unquote(xa_acr_cl_len_set_form(al_sym("w"), al_sym("w_cl1")))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("ql"),
                            al_sym("i64"),
                            sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("w"), int64_t{152}), al_sym("w_cl1"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("<="), al_sym("ql"), int64_t{2}),
                            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ql"), int64_t{255}), int64_t{0}),
                            sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_idle_sleepers"), int64_t{0}),
                            sexp(al_sym("<="), sexp(al_sym("@gl"), "acr_live_actors"), int64_t{256})
                          ),
                          sexp(al_sym("set!"), al_sym("wake_peer"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("w"), al_sym("cur_w")),
                        sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("w"), int64_t{176}), int64_t{0})
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("need_wake"),
                        sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("w"))
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("handoff"), int64_t{0}),
            sexp(al_sym("@unspin"), al_sym("w"))
          ),
          sexp(al_sym("break"))
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("@unspin"), al_sym("w")),
          sexp(al_sym("set!"), al_sym("widx"), al_sym("widx2"))
        )
      )
    )
  ));
}

/// Build lock-free cur_w local wake fast paths (empty-queue runnext handoff OR shallow Chase-Lev push, zero cur_w.lock).
// local
[[nodiscard]] AlVal xa_acr_rt_sched_delivery_local_fast() {
  return al_quasiquote(sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("!="), al_sym("cur_act"), int64_t{0}),
      sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
      sexp(al_sym("=="), al_sym("widx"), sexp(al_sym("@l"), al_sym("cur_w"), int64_t{72})),
      sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{144}), int64_t{0}),
      sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{128}), int64_t{-2}),
      sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_sim_seed"), int64_t{0})
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("cl_em1"), al_sym("i64"), int64_t{0})),
      al_unquote(xa_acr_cl_owner_empty_form(al_sym("cur_w"), al_sym("cl_em1"))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("cur_w"), int64_t{80}), int64_t{0}),
          sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("cur_w"), int64_t{8}), int64_t{0}),
          sexp(al_sym("!="), al_sym("cl_em1"), int64_t{0})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("can_direct"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("btc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{32}))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("btc"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{24}), int64_t{0}),
                  sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{248}), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("btc"), int64_t{122960}), int64_t{0}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("@s"),
                    sexp(al_sym("+"), al_sym("btc"), int64_t{122960}),
                    int64_t{0},
                    sexp(al_sym("xor"), al_sym("payload"), int64_t{3})
                  ),
                  sexp(al_sym("@s"), al_sym("act"), int64_t{200}, int64_t{0}),
                  sexp(al_sym("@s"), al_sym("act"), int64_t{168}, int64_t{0})
                )
              )
            )
          ),
          sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
          sexp(al_sym("@s"), al_sym("act"), int64_t{56}, int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("old_rn"),
                al_sym("i64"),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{80},
                  al_sym("act")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("old_rn"), int64_t{0}),
              al_unquote(xa_acr_cl_push_pub_form(al_sym("cur_w"), al_sym("old_rn"), nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("wake_i"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_idle_nappers"), int64_t{0}),
                      sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_idle_sleepers"), int64_t{0})
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("@unspin"), al_sym("mlk")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("old_rn"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("cur_w")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("wake_i"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_sym("cur_w"))
                )
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cw_cl1"), al_sym("i64"), int64_t{0})),
          al_unquote(xa_acr_cl_owner_depth_form(al_sym("cur_w"), al_sym("cw_cl1"))),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cdep1"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("@la"), al_sym("cur_w"), int64_t{152}), al_sym("cw_cl1"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("cdep1"), int64_t{128}),
                sexp(al_sym("<="), sexp(al_sym("@gla"), "acr_nworkers"), int64_t{1})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("can_direct"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("btc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{32}))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("btc"), int64_t{0}),
                        sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{24}), int64_t{0}),
                        sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{248}), int64_t{0}),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("btc"), int64_t{122960}), int64_t{0}),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("@s"),
                          sexp(al_sym("+"), al_sym("btc"), int64_t{122960}),
                          int64_t{0},
                          sexp(al_sym("xor"), al_sym("payload"), int64_t{3})
                        ),
                        sexp(al_sym("@s"), al_sym("act"), int64_t{200}, int64_t{0}),
                        sexp(al_sym("@s"), al_sym("act"), int64_t{168}, int64_t{0})
                      )
                    )
                  )
                ),
                sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
                sexp(al_sym("@s"), al_sym("act"), int64_t{56}, int64_t{0}),
                al_unquote(xa_acr_cl_push_pub_form(al_sym("cur_w"), al_sym("act"), nullptr)),
                sexp(al_sym("@unspin"), al_sym("mlk")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_steal_enabled"), int64_t{0}),
                    sexp(al_sym(">"), sexp(al_sym("@gla"), "acr_nworkers"), int64_t{1})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("fence")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_idle_nappers"), int64_t{0}),
                        sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_idle_sleepers"), int64_t{0})
                      ),
                      sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_sym("cur_w"))
                    )
                  )
                ),
                sexp(al_sym("ret"), int64_t{1})
              )
            )
          )
        )
      )
    )
  ));
}

/// Assemble the mailbox delivery routine without introducing runtime calls.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_delivery() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_deliver_msg",
      sexp(
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("payload"), al_sym("i64")),
        sexp(al_sym("immediate"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_glane_any"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("immediate"), int64_t{1}),
            sexp(al_sym(">="), sexp(al_sym("@l"), al_sym("act"), int64_t{8}), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("gh0"), al_sym("i64"), sexp(al_sym("@la"), al_sym("act"), int64_t{152}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("gh0"), int64_t{1}), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("gh0"), int64_t{2}), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("act"), int64_t{16}), int64_t{4})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("gr"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_acr_glane_push", al_sym("act"), al_sym("payload"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("gr"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("gr"), int64_t{-3}),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64})),
          sexp(al_sym("notify"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("can_direct"), al_sym("i64"), int64_t{0})
        ),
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
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_glane_any"), int64_t{0}),
                sexp(al_sym("=="), al_sym("immediate"), int64_t{1}),
                sexp(al_sym(">="), sexp(al_sym("@l"), al_sym("act"), int64_t{8}), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("@la"), al_sym("act"), int64_t{152}), int64_t{2}),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("gr"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_acr_glane_push", al_sym("act"), al_sym("payload"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("gr"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("gr"), int64_t{-3}),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
            sexp(
              al_sym("impl"),
              sexp(al_sym("acr-lib"), sexp(al_sym("progn"))),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("immediate"), int64_t{1}),
                    sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{88}), int64_t{0}),
                    sexp(al_sym(">="), sexp(al_sym("@l"), al_sym("act"), int64_t{8}), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("act"), int64_t{16}), int64_t{4}),
                    sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{152}), int64_t{0}),
                    sexp(al_sym(">="), sexp(al_sym("@gl"), "acr_live_actors"), int64_t{256}),
                    sexp(al_sym(">="), sexp(al_sym("@gla"), "acr_max_mbox"), int64_t{65536}),
                    sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_sim_seed"), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("@gsr"), "acr_glane_any", int64_t{1}),
                    sexp(al_sym("@sr"), al_sym("act"), int64_t{152}, int64_t{2})
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{88}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("@unspin"), al_sym("mlk")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), sexp(al_sym("@l"), al_sym("act"), int64_t{8}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_mlane_head"), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("@gl"), "acr_mlane_ovf"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(al_sym("call"), "rt_acr_mlane_spill_locked", al_sym("act")),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("@unspin"), al_sym("mlk")),
                  sexp(al_sym("ret"), int64_t{-2})
                )
              )
            ),
            al_unquote(xa_acr_rt_sched_delivery_mailbox()),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("notify"), int64_t{0}),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{152},
                int64_t{1}
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("notify"), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("act"), int64_t{120}), int64_t{0})
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("futex"),
                sexp(al_sym("+"), al_sym("act"), int64_t{152}),
                int64_t{129},
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_glane_any"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("gh"), al_sym("i64"), sexp(al_sym("@la"), al_sym("act"), int64_t{152}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("gh"), int64_t{48}), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("gh"), int64_t{1}), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(al_sym("call"), "rt_acr_glane_spill_locked", al_sym("act")),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("@unspin"), al_sym("mlk")),
                  sexp(al_sym("ret"), int64_t{-2})
                )
              )
            )
          )
        ),
        al_unquote(xa_acr_rt_sched_delivery_mailbox()),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("act"), int64_t{16}), int64_t{4}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("impl"),
              sexp(al_sym("acr-lib"), sexp(al_sym("progn"))),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("immediate"), int64_t{1}),
                    sexp(al_sym(">="), sexp(al_sym("@l"), al_sym("act"), int64_t{168}), int64_t{128}),
                    sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{152}), int64_t{0}),
                    sexp(al_sym(">="), sexp(al_sym("@gla"), "acr_max_mbox"), int64_t{65536}),
                    sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_sim_seed"), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("@gsr"), "acr_glane_any", int64_t{1}),
                    sexp(al_sym("@sr"), al_sym("act"), int64_t{152}, int64_t{2})
                  )
                )
              )
            ),
            sexp(al_sym("@unspin"), al_sym("mlk")),
            sexp(al_sym("ret"), int64_t{1})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("widx"), al_sym("i64"), sexp(al_sym("@la"), al_sym("act"), int64_t{8})),
            sexp(al_sym("warr"), al_sym("i64"), sexp(al_sym("@gla"), "acr_workers_ptr")),
            sexp(al_sym("cur_tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(
              al_sym("cur_act"),
              al_sym("i64"),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122888}), int64_t{0})
            ),
            sexp(
              al_sym("cur_w"),
              al_sym("i64"),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("cur_tc"), int64_t{122896}), int64_t{0})
            ),
            sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("need_wake"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("wake_peer"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("wake_idle"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("handoff"), al_sym("i64"), int64_t{0})
          ),
          al_unquote(xa_acr_rt_sched_delivery_local_fast()),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{128}), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{144}), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{16}), int64_t{4}),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("cur_w"), int64_t{0}),
                sexp(al_sym("!="), al_sym("widx"), sexp(al_sym("@l"), al_sym("cur_w"), int64_t{72})),
                sexp(al_sym("!="), al_sym("cur_act"), int64_t{0})
              ),
              sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_sim_seed"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_acr_deliver_remote_lf",
                  al_sym("act"),
                  al_sym("mlk"),
                  sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("widx"), int64_t{192})),
                  al_sym("cur_w"),
                  al_sym("cur_act"),
                  al_sym("can_direct"),
                  al_sym("payload"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
                      sexp(al_sym("=="), al_sym("widx"), sexp(al_sym("@l"), al_sym("cur_w"), int64_t{72}))
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          ),
          al_unquote(xa_acr_rt_sched_delivery_wake_loop()),
          sexp(al_sym("@unspin"), al_sym("mlk")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("need_wake"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("w"), al_sym("need_wake"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("wake_peer"), int64_t{0}),
              sexp(al_sym("=="), al_sym("need_wake"), int64_t{0})
            ),
            sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("wake_idle"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_sym("w"))
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    )
  ));
}

/// Emit receiver handoff and local monitor delivery routines.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_handoff() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_finish_handoff",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(
              al_sym("@l"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896}),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("prev"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{96}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("prev"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("@s"), al_sym("w"), int64_t{96}, int64_t{0}),
                sexp(al_sym("@sr"), al_sym("prev"), int64_t{64}, int64_t{0})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_try_recv_handoff",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{122896}), int64_t{0})
          ),
          sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("streak"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{120}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym(">="), al_sym("streak"), int64_t{64}),
              sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("w"), int64_t{80}), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{192}), int64_t{2}),
              sexp(
                al_sym("!="),
                sexp(al_sym("shr"), sexp(al_sym("@la"), al_sym("act"), int64_t{152}), int64_t{48}),
                int64_t{0}
              ),
              sexp(
                al_sym(">"),
                sexp(al_sym("@gl"), "acr_tc_attached"),
                sexp(al_sym("@gl"), "acr_tc_eff_cap")
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("@unspin"), al_sym("mlk")),
              sexp(al_sym("ret"), int64_t{0})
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
              sexp(al_sym("=="), al_sym("next"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("@unspin"), al_sym("mlk")),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("next"), int64_t{24}), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("next"), int64_t{32}), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("@sr"), al_sym("w"), int64_t{80}, al_sym("next")),
                sexp(al_sym("@unspin"), al_sym("mlk")),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{152}), int64_t{0}),
              sexp(al_sym("@sr"), al_sym("act"), int64_t{16}, int64_t{4}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{16},
                  int64_t{4}
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("shr"), sexp(al_sym("@la"), al_sym("act"), int64_t{152}), int64_t{48}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{1}),
                    sexp(al_sym("@sr"), al_sym("w"), int64_t{80}, al_sym("next")),
                    sexp(al_sym("@unspin"), al_sym("mlk")),
                    sexp(al_sym("ret"), int64_t{0})
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ntc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("next"), int64_t{32}))),
              sexp(
                al_sym("@s"),
                sexp(al_sym("+"), al_sym("ntc"), int64_t{122896}),
                int64_t{0},
                al_sym("w")
              ),
              sexp(
                al_sym("@s"),
                al_sym("act"),
                int64_t{120},
                sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("act"), int64_t{120}), int64_t{1})
              ),
              sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
              sexp(al_sym("@s"), al_sym("next"), int64_t{16}, int64_t{1}),
              sexp(
                al_sym("@s"),
                sexp(al_sym("+"), al_sym("ntc"), int64_t{122912}),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("@s"),
                sexp(al_sym("+"), al_sym("ntc"), int64_t{122928}),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("next"), int64_t{192}), int64_t{2}),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("ntc"), int64_t{122880}),
                  int64_t{0},
                  int64_t{0}
                )
              ),
              sexp(al_sym("@s"), al_sym("w"), int64_t{88}, al_sym("next")),
              sexp(al_sym("@s"), al_sym("w"), int64_t{96}, al_sym("act")),
              sexp(
                al_sym("@sr"),
                al_sym("w"),
                int64_t{120},
                sexp(al_sym("+"), al_sym("streak"), int64_t{1})
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_ctx_switch",
                sexp(al_sym("+"), al_sym("act"), int64_t{24}),
                sexp(al_sym("@l"), al_sym("next"), int64_t{24}),
                al_sym("ntc")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("w2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("@l"),
                      sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896}),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("w2"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("prev"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w2"), int64_t{96}))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("prev"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("@s"), al_sym("w2"), int64_t{96}, int64_t{0}),
                        sexp(al_sym("@sr"), al_sym("prev"), int64_t{64}, int64_t{0})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_decode_local_down",
      sexp(sexp(al_sym("word"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("lid"), al_sym("i64"), sexp(al_sym("shr"), al_sym("word"), int64_t{4})),
          sexp(
            al_sym("err_bit"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("word"), int64_t{3}), int64_t{1})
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
        sexp(al_sym("@s"), al_sym("p"), int64_t{0}, int64_t{4168}),
        sexp(al_sym("@s"), al_sym("p"), int64_t{8}, al_sym("lid")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("pid_val"),
              al_sym("val"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
            ),
            sexp(al_sym("dn_w"), al_sym("i64"), sexp(al_sym("@gla"), "acr_sym_down")),
            sexp(
              al_sym("rsn_addr"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("err_bit"), int64_t{0}),
                sexp(al_sym("sym-addr"), "acr_sym_normal"),
                sexp(al_sym("sym-addr"), "acr_sym_error")
              )
            ),
            sexp(al_sym("rsn_w"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("dn_w"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("dn_w"),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_down"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("dn_w"), int64_t{7}), int64_t{3}),
                sexp(al_sym("@gsr"), "acr_sym_down", al_sym("dn_w"))
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("rsn_w"),
            sexp(al_sym("@la"), al_sym("rsn_addr"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rsn_w"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("rsn_w"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("call"),
                    "rt_b_string_to_symbol",
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("err_bit"), int64_t{0}),
                      sexp(al_sym("data"), "acr_d_sym_normal"),
                      sexp(al_sym("data"), "acr_d_sym_error")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("rsn_w"), int64_t{7}), int64_t{3}),
                sexp(al_sym("@sr"), al_sym("rsn_addr"), int64_t{0}, al_sym("rsn_w"))
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tail1"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_b_cons",
                  sexp(al_sym("i64->val"), al_sym("rsn_w")),
                  sexp(nullptr)
                )
              ),
              sexp(
                al_sym("tail2"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("pid_val"), al_sym("tail1"))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("call"),
                "rt_b_cons",
                sexp(al_sym("i64->val"), al_sym("dn_w")),
                al_sym("tail2")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_deliver_local_down",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("wid"), al_sym("i64")),
        sexp(al_sym("raw_pid"), al_sym("i64")),
        sexp(al_sym("is_err"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cached"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{104})),
          sexp(
            al_sym("borrowed"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("cached"), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("w"), int64_t{112}), al_sym("wid")),
              sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("cached"), int64_t{88}), int64_t{0})
            )
          ),
          sexp(
            al_sym("wact"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              al_sym("borrowed"),
              al_sym("cached"),
              sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("wid"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("wact"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("wact"), int64_t{88}), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("raw_pid"), int64_t{32}), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("packed"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shl"), al_sym("raw_pid"), int64_t{4}),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
                            int64_t{0},
                            int64_t{8}
                          ),
                          int64_t{2}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("call"), "rt_acr_deliver_msg", al_sym("wact"), al_sym("packed"), int64_t{1})
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("enc"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_msg_alloc"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("enc"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("p"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("enc"), int64_t{24}))
                        ),
                        sexp(
                          al_sym("msg"),
                          al_sym("i64"),
                          sexp(
                            al_sym("val->i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
                              sexp(al_sym("data"), "acr_d_down_normal"),
                              sexp(al_sym("data"), "acr_d_down_error")
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("memcpy"),
                        al_sym("p"),
                        sexp(al_sym("i64->ptr"), al_sym("msg")),
                        int64_t{32}
                      ),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{12}, al_sym("raw_pid")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
                        sexp(
                          al_sym("store"),
                          al_sym("i8"),
                          al_sym("p"),
                          int64_t{32},
                          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("@s"),
                        al_sym("enc"),
                        int64_t{16},
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
                          int64_t{33},
                          int64_t{32}
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("<="),
                          sexp(al_sym("call"), "rt_acr_deliver_msg", al_sym("wact"), al_sym("enc"), int64_t{0}),
                          int64_t{0}
                        ),
                        sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("enc"))
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("not"), al_sym("borrowed")),
              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("wact"))
            )
          )
        )
      )
    )
  );
}

/// Emit off-stack actor cleanup and descriptor retirement.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_reap() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_reap_actor",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("is_err"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{40})),
          sexp(al_sym("ssz"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{48})),
          sexp(al_sym("atc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{32})),
          sexp(
            al_sym("saved_ns"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("atc"), int64_t{0}),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("atc"), int64_t{122968}), int64_t{0}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("saved_rb"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("atc"), int64_t{0}),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("atc"), int64_t{122976}), int64_t{0}),
              int64_t{0}
            )
          ),
          sexp(al_sym("pcap"), al_sym("i64"), sexp(al_sym("@gla"), "acr_pool_cap")),
          sexp(al_sym("cur_stk_sz"), al_sym("i64"), sexp(al_sym("@gla"), "acr_stack_bytes")),
          sexp(al_sym("pooled"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64})),
          sexp(al_sym("mons"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("imon"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("mhead"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("ghead"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("amsg"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("@s"), al_sym("act"), int64_t{24}, int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("pblk"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{248}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("pblk"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("@s"), al_sym("act"), int64_t{248}, int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_cblk_free", al_sym("pblk"))
            )
          )
        ),
        sexp(al_sym("@spin"), al_sym("mlk")),
        sexp(al_sym("@s"), al_sym("act"), int64_t{32}, int64_t{0}),
        sexp(al_sym("@sr"), al_sym("act"), int64_t{88}, int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{152}), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("ghead"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("xchg"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{152},
                int64_t{1}
              ),
              int64_t{281474976710652LL}
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("mons"), sexp(al_sym("@l"), al_sym("act"), int64_t{96})),
        sexp(al_sym("@s"), al_sym("act"), int64_t{96}, int64_t{0}),
        sexp(al_sym("set!"), al_sym("imon"), sexp(al_sym("@l"), al_sym("act"), int64_t{240})),
        sexp(al_sym("@s"), al_sym("act"), int64_t{240}, int64_t{0}),
        sexp(al_sym("set!"), al_sym("mhead"), sexp(al_sym("@l"), al_sym("act"), int64_t{72})),
        sexp(al_sym("@s"), al_sym("act"), int64_t{72}, int64_t{0}),
        sexp(al_sym("@s"), al_sym("act"), int64_t{80}, int64_t{0}),
        sexp(al_sym("@s"), al_sym("act"), int64_t{168}, int64_t{0}),
        sexp(al_sym("@s"), al_sym("act"), int64_t{200}, int64_t{0}),
        sexp(al_sym("set!"), al_sym("amsg"), sexp(al_sym("@l"), al_sym("act"), int64_t{112})),
        sexp(al_sym("@s"), al_sym("act"), int64_t{112}, int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{104},
          sexp(nullptr)
        ),
        sexp(al_sym("@unspin"), al_sym("mlk")),
        sexp(al_sym("@s"), al_sym("act"), int64_t{40}, int64_t{0}),
        sexp(al_sym("@s"), al_sym("act"), int64_t{48}, int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("atc"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sc_act"),
                al_sym("i64"),
                sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("atc"), int64_t{122944}), int64_t{0})
              ),
              sexp(
                al_sym("sc_lid"),
                al_sym("i64"),
                sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("atc"), int64_t{122952}), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("sc_act"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("atc"), int64_t{122944}),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("atc"), int64_t{122952}),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("old_wc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{104}))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("sc_act"), al_sym("act")),
                      sexp(al_sym("=="), al_sym("old_wc"), al_sym("sc_act")),
                      sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("sc_act"), int64_t{88}), int64_t{0})
                    ),
                    sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("sc_act")),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("@s"), al_sym("w"), int64_t{104}, al_sym("sc_act")),
                      sexp(al_sym("@s"), al_sym("w"), int64_t{112}, al_sym("sc_lid")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("old_wc"), int64_t{0}),
                        sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("old_wc"))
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
          sexp(al_sym("!="), al_sym("atc"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_tc_ffi_release", al_sym("atc"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("atc"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("slab_r"), al_sym("i64"), sexp(al_sym("@gla"), "acr_slab_enabled")),
              sexp(
                al_sym("cns"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("slab_r"), int64_t{0}),
                  sexp(al_sym("+"), al_sym("atc"), int64_t{123008}),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("sb"), al_sym("ssz")), int64_t{3456})
                )
              ),
              sexp(al_sym("bnsz"), al_sym("i64"), sexp(al_sym("@gla"), "acr_nursery_bytes"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("saved_ns"), int64_t{0}),
                sexp(al_sym("!="), al_sym("saved_ns"), al_sym("cns"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_nur_free", al_sym("saved_ns"), al_sym("bnsz")),
                sexp(al_sym("set!"), al_sym("saved_ns"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("saved_rb"), int64_t{0}),
                sexp(al_sym("!="), al_sym("saved_rb"), sexp(al_sym("+"), al_sym("cns"), al_sym("bnsz")))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("saved_rb"), int64_t{4096}),
                sexp(al_sym("set!"), al_sym("saved_rb"), int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("pcap"), int64_t{0}),
            sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
            sexp(al_sym("!="), al_sym("atc"), int64_t{0}),
            sexp(al_sym("=="), al_sym("ssz"), al_sym("cur_stk_sz")),
            sexp(al_sym(">"), al_sym("ssz"), int64_t{4096}),
            sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_slab_enabled"), int64_t{0}),
            sexp(al_sym("<"), sexp(al_sym("@la"), al_sym("w"), int64_t{136}), al_sym("pcap"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_scrub_tc", al_sym("atc")),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pcnt"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{136}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("pcnt"), al_sym("pcap")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("phead"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{128}))),
                  sexp(
                    al_sym("@s"),
                    sexp(al_sym("+"), al_sym("atc"), int64_t{122944}),
                    int64_t{0},
                    al_sym("phead")
                  ),
                  sexp(
                    al_sym("@s"),
                    sexp(al_sym("+"), al_sym("atc"), int64_t{122952}),
                    int64_t{0},
                    al_sym("sb")
                  ),
                  sexp(
                    al_sym("@s"),
                    sexp(al_sym("+"), al_sym("atc"), int64_t{122960}),
                    int64_t{0},
                    al_sym("ssz")
                  ),
                  sexp(
                    al_sym("@s"),
                    sexp(al_sym("+"), al_sym("atc"), int64_t{122968}),
                    int64_t{0},
                    al_sym("saved_ns")
                  ),
                  sexp(
                    al_sym("@s"),
                    sexp(al_sym("+"), al_sym("atc"), int64_t{122976}),
                    int64_t{0},
                    al_sym("saved_rb")
                  ),
                  sexp(al_sym("@s"), al_sym("w"), int64_t{128}, al_sym("atc")),
                  sexp(
                    al_sym("@s"),
                    al_sym("w"),
                    int64_t{136},
                    sexp(al_sym("+"), al_sym("pcnt"), int64_t{1})
                  ),
                  sexp(al_sym("set!"), al_sym("pooled"), int64_t{1})
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_slab_enabled"), int64_t{0}),
            sexp(al_sym("!="), al_sym("atc"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              al_sym("atc"),
              sexp(al_sym("@l"), sexp(al_sym("@l"), al_sym("w"), int64_t{48}), int64_t{124104})
            ),
            sexp(al_sym("call-void"), "rt_acr_tc_put", al_sym("atc"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("pooled"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_acr_free_actor_region",
            al_sym("sb"),
            al_sym("atc"),
            al_sym("saved_ns"),
            al_sym("saved_rb"),
            al_sym("ssz")
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_tbl_unlink", al_sym("act")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("stc_r"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{48})),
            sexp(al_sym("ldp"), al_sym("i64"), sexp(al_sym("+"), al_sym("stc_r"), int64_t{127576}))
          ),
          sexp(
            al_sym("@s"),
            al_sym("ldp"),
            int64_t{0},
            sexp(al_sym("-"), sexp(al_sym("@l"), al_sym("ldp"), int64_t{0}), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("stc_r"), int64_t{127592}), int64_t{0}),
                int64_t{0}
              ),
              sexp(al_sym("<="), sexp(al_sym("@gl"), "acr_live_actors"), int64_t{256}),
              sexp(
                al_sym("=="),
                sexp(al_sym("@gl"), "acr_tc_eff_cap"),
                sexp(al_sym("@gl"), "acr_tc_cache")
              )
            ),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
              int64_t{0},
              int64_t{-1}
            ),
            sexp(al_sym("call-void"), "rt_acr_live_put", al_sym("stc_r"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ghead"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_mlane_free_list", al_sym("ghead"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("amsg"), int64_t{15}),
          sexp(al_sym("call-void"), "rt_acr_sarg_free", al_sym("amsg"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cur"), al_sym("i64"), al_sym("mhead"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("@l"), al_sym("cur"), int64_t{0}))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("@l"), al_sym("cur"), int64_t{16}),
                    sexp(al_sym("shl"), int64_t{1}, int64_t{57})
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_acr_mv_drop", al_sym("cur")),
                sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("cur"))
              ),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("act"), int64_t{176}), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_propagate_links", al_sym("act"), al_sym("is_err"))
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("acr-no-node"), sexp(al_sym("progn"))),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("lid_r"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("@l"), al_sym("act"), int64_t{0}),
                    int64_t{4294967295LL}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_rwatch_cnt"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_rwatch_on_exit", al_sym("lid_r"), al_sym("is_err"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_rmon_head"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_rmon_purge_watcher", al_sym("lid_r"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("imon"), int64_t{0}),
            sexp(al_sym("!="), al_sym("mons"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("nid"), al_sym("i64"), sexp(al_sym("@gla"), "rt_node_id")),
              sexp(
                al_sym("lid"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("@l"), al_sym("act"), int64_t{0}),
                  int64_t{4294967295LL}
                )
              ),
              sexp(
                al_sym("raw_pid"),
                al_sym("i64"),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("nid"), int64_t{32}), al_sym("lid"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("imon"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_acr_deliver_local_down",
                al_sym("w"),
                al_sym("imon"),
                al_sym("raw_pid"),
                al_sym("is_err")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("mc"), al_sym("i64"), al_sym("mons"))),
              sexp(
                al_sym("while"),
                sexp(al_sym("!="), al_sym("mc"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("wid"), al_sym("i64"), sexp(al_sym("@l"), al_sym("mc"), int64_t{0})),
                    sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("@l"), al_sym("mc"), int64_t{8}))
                  ),
                  sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("mc")),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_deliver_local_down",
                    al_sym("w"),
                    al_sym("wid"),
                    al_sym("raw_pid"),
                    al_sym("is_err")
                  ),
                  sexp(al_sym("set!"), al_sym("mc"), al_sym("nxt"))
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act"))
      )
    )
  );
}

/// Emit the allocation failure path for an actor without a slab slot.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_slot_oom() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_slot_oom",
      sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{32}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("@l"), al_sym("tc"), int64_t{40})),
              sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("@l"), al_sym("tc"), int64_t{48})),
              sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("@l"), al_sym("tc"), int64_t{56}))
            ),
            sexp(al_sym("call-void"), "rt_w2p_sbin_release_all_tc", al_sym("tc"), int64_t{1}),
            sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc")),
            sexp(al_sym("call-void"), "rt_w1s_fut_weak_unmap_tab", al_sym("tc")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("os_split"),
                  al_sym("i64"),
                  sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{184}), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("os_split"), int64_t{0}),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("tc"), int64_t{184}),
                  int64_t{0},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("os_split"), int64_t{0}),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("os"),
                    sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_old_free",
                    al_sym("os"),
                    sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("ob"), al_sym("os")),
                      sexp(al_sym("-"), al_sym("ob"), al_sym("os")),
                      sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
                    )
                  )
                )
              )
            ),
            sexp(al_sym("@s"), al_sym("tc"), int64_t{40}, int64_t{0}),
            sexp(al_sym("@s"), al_sym("tc"), int64_t{48}, int64_t{0}),
            sexp(al_sym("@s"), al_sym("tc"), int64_t{56}, int64_t{0})
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_reap_actor", al_sym("w"), al_sym("act"), int64_t{1})
      )
    )
  );
}

/// Build the locked timer-scan, seeded-simulator, and fallback actor selection branch.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_worker_select_locked() {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("preempt_hog"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("w_locked"), int64_t{2}),
          int64_t{1},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("w_locked"), int64_t{0}),
      sexp(al_sym("@spin"), al_sym("w")),
      sexp(al_sym("set!"), al_sym("w_locked"), int64_t{0})
    ),
    al_unquote(xa_acr_cl_flush_load_locked_form(al_sym("w"), al_sym("tc"))),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("th"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{24})),
        sexp(al_sym("now"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("cl_em"), al_sym("i64"), int64_t{0})
      ),
      al_unquote(xa_acr_cl_owner_empty_form(al_sym("w"), al_sym("cl_em"))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{126472}), int64_t{0}),
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("all_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{15}), int64_t{0}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("w"), int64_t{80}), int64_t{0}),
                    sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("w"), int64_t{8}), int64_t{0}),
                    sexp(al_sym("!="), al_sym("cl_em"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("@la"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304}), int64_t{0}),
                      int64_t{0}
                    )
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
              al_sym("or"),
              sexp(al_sym("!="), al_sym("all_p"), int64_t{0}),
              sexp(
                al_sym(">="),
                sexp(
                  al_sym("-"),
                  al_sym("tk"),
                  sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{126480}), int64_t{0})
                ),
                int64_t{2}
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("rq"), al_sym("i64")), sexp(al_sym("anow"), al_sym("i64"))),
              sexp(
                al_sym("call"),
                "rt_acr_arm_pending_locked",
                al_sym("w"),
                al_sym("tc"),
                al_sym("tk"),
                al_sym("all_p")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rq"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("pushed_timer"), int64_t{1})
              ),
              sexp(al_sym("set!"), al_sym("now"), al_sym("anow")),
              sexp(al_sym("set!"), al_sym("th"), sexp(al_sym("@l"), al_sym("w"), int64_t{24}))
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("th"), int64_t{0}),
          sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("th"), int64_t{0}), int64_t{0}),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{15}), int64_t{0}),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("w"), int64_t{80}), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("w"), int64_t{8}), int64_t{0}),
              sexp(al_sym("!="), al_sym("cl_em"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("@la"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304}), int64_t{0}),
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("fired"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("now"), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("now"),
              sexp(al_sym("call"), "rt_acr_clock_now", al_sym("tc"))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("th"), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("th"), int64_t{0}), int64_t{0}),
              sexp(al_sym("<"), al_sym("fired"), int64_t{1024}),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                sexp(al_sym(">="), al_sym("now"), sexp(al_sym("@l"), al_sym("th"), int64_t{16}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("@l"), al_sym("th"), int64_t{24})),
                sexp(al_sym("dl"), al_sym("i64"), sexp(al_sym("@l"), al_sym("th"), int64_t{16}))
              ),
              sexp(al_sym("call-void"), "rt_acr_theap_delete", al_sym("th"), int64_t{0}),
              sexp(al_sym("@s"), al_sym("cur"), int64_t{136}, int64_t{0}),
              sexp(al_sym("@s"), al_sym("cur"), int64_t{144}, int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("cur"), int64_t{16}), int64_t{4}),
                  sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("cur"), int64_t{128}), al_sym("dl"))
                ),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("_old_tm"), al_sym("i64")), sexp(al_sym("tm_ok"), al_sym("b1"))),
                  sexp(
                    al_sym("cas"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{16},
                    int64_t{4},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("if"),
                    al_sym("tm_ok"),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("@s"), al_sym("cur"), int64_t{128}, int64_t{-1}),
                      sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("cur")),
                      sexp(al_sym("set!"), al_sym("pushed_timer"), int64_t{1})
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("cur")),
              sexp(al_sym("set!"), al_sym("fired"), sexp(al_sym("+"), al_sym("fired"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("th"), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("th"), int64_t{0}), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("min_dl"), sexp(al_sym("@l"), al_sym("th"), int64_t{16}))
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("unlocked"), al_sym("i64"), int64_t{0})),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("sim"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_sim_started"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("act"),
            sexp(al_sym("call"), "rt_acr_pop_ready", al_sym("w"))
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("preempt_hog"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("@l"), al_sym("w"), int64_t{8}),
                sexp(al_sym("@l"), al_sym("w"), int64_t{16})
              )
            ),
            sexp(
              al_sym("progn"),
              al_unquote(xa_acr_cl_pop_top_form(al_sym("w"), al_sym("act"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("act"), int64_t{0}),
              sexp(al_sym("=="), al_sym("pushed_timer"), int64_t{0}),
              sexp(
                al_sym("or"),
                sexp(al_sym(">="), al_sym("streak"), int64_t{64}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{127}), int64_t{64})
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("@la"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304}), int64_t{0}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("@unspin"), al_sym("w")),
              sexp(al_sym("set!"), al_sym("unlocked"), int64_t{1}),
              sexp(
                al_sym("set!"),
                al_sym("act"),
                sexp(al_sym("call"), "rt_acr_inbox_drain", al_sym("w"), al_sym("tc"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("w"), int64_t{8}), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("pushed_timer"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("streak"), int64_t{64}),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{63}), int64_t{0})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rn"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("preempt_hog"), int64_t{0}),
                        sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("w"), int64_t{80}), int64_t{0})
                      ),
                      sexp(
                        al_sym("xchg"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{80},
                        int64_t{0}
                      ),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rn"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("rn"))
                ),
                al_unquote(xa_acr_cl_drain_ovf_unlock_form(al_sym("w"), al_sym("tc"), al_sym("act"))),
                sexp(al_sym("set!"), al_sym("unlocked"), int64_t{1})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{15}), int64_t{0}),
                    sexp(al_sym("=="), al_sym("preempt_hog"), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    al_unquote(xa_acr_cl_pop_top_form(al_sym("w"), al_sym("act"))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                      sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{1})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("act"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("act"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("w"), int64_t{80}), int64_t{0}),
                        sexp(
                          al_sym("xchg"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("w")),
                          int64_t{80},
                          int64_t{0}
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                      sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{1}),
                      sexp(
                        al_sym("progn"),
                        al_unquote(xa_acr_cl_pop_bottom_form(al_sym("w"), al_sym("act"))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                          sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{1}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("w"), int64_t{8}), int64_t{0}),
                            sexp(
                              al_sym("progn"),
                              al_unquote(xa_acr_cl_drain_ovf_unlock_form(al_sym("w"), al_sym("tc"), al_sym("act"))),
                              sexp(al_sym("set!"), al_sym("unlocked"), int64_t{1})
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
        al_sym("if"),
        sexp(al_sym("=="), al_sym("unlocked"), int64_t{0}),
        sexp(al_sym("@unspin"), al_sym("w"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("act"), int64_t{0}),
          sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(al_sym("@la"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304}), int64_t{0}),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("act"),
          sexp(al_sym("call"), "rt_acr_inbox_drain", al_sym("w"), al_sym("tc"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("pushed_timer"), int64_t{0}),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("w"), int64_t{8}), int64_t{0}),
            sexp(
              al_sym(">"),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064}), int64_t{0}),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{128072}), int64_t{0})
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("wake_peer_t"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("wake_peer_t"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
      )
    )
  ));
}

/// Build lock-free Split Chase-Lev actor selection with fallback to the locked timer/inbox path.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_worker_select() {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("tk"),
        al_sym("i64"),
        sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("w"), int64_t{144}), int64_t{1})
      ),
      sexp(al_sym("streak"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{120})),
      sexp(al_sym("th0"), al_sym("i64"), sexp(al_sym("@la"), al_sym("w"), int64_t{24})),
      sexp(
        al_sym("has_arm"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{126472}), int64_t{0}),
            int64_t{0}
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("has_th"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("th0"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("th0"), int64_t{0}), int64_t{0})
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("cl_has"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064}), int64_t{0}),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{128072}), int64_t{0})
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("rn_has"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("w"), int64_t{80}), int64_t{0}),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("ovf_has"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("w"), int64_t{8}), int64_t{0}),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("inb_chk"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{15}), int64_t{8}),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("rn_has"), int64_t{0}),
              sexp(al_sym("=="), al_sym("cl_has"), int64_t{0}),
              sexp(al_sym("=="), al_sym("ovf_has"), int64_t{0})
            )
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("inb_has"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("inb_chk"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(al_sym("@la"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304}), int64_t{0}),
              int64_t{0}
            )
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("need_tm"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("has_arm"), int64_t{0}),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("has_th"), int64_t{0}),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{15}), int64_t{0}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("rn_has"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("cl_has"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("ovf_has"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("inb_has"), int64_t{0})
                )
              )
            )
          ),
          int64_t{1},
          int64_t{0}
        )
      )
    ),
    sexp(al_sym("@sr"), al_sym("w"), int64_t{144}, al_sym("tk")),
    sexp(al_sym("@s"), al_sym("w"), int64_t{120}, int64_t{0}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
        sexp(al_sym("=="), al_sym("w_locked"), int64_t{0}),
        sexp(al_sym("=="), al_sym("need_tm"), int64_t{0})
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("streak"), int64_t{64}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tk"), int64_t{15}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tk"), int64_t{15}), int64_t{8}),
            sexp(al_sym("!="), al_sym("rn_has"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("act"),
              sexp(
                al_sym("xchg"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{80},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("act"), int64_t{0}),
              sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym(">="), al_sym("streak"), int64_t{64}),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{15}), int64_t{8})
            ),
            sexp(al_sym("!="), al_sym("inb_has"), int64_t{0})
          ),
          sexp(
            al_sym("set!"),
            al_sym("act"),
            sexp(al_sym("call"), "rt_acr_inbox_drain", al_sym("w"), al_sym("tc"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym(">="), al_sym("streak"), int64_t{64}),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{15}), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("ovf_has"), int64_t{0}),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("streak"), int64_t{64}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tk"), int64_t{63}), int64_t{0})
              )
            ),
            sexp(
              al_sym("progn"),
              al_unquote(xa_acr_cl_pop_top_form(al_sym("w"), al_sym("act"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{1})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(al_sym("<"), al_sym("streak"), int64_t{64}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tk"), int64_t{15}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            al_unquote(xa_acr_cl_pop_bottom_form(al_sym("w"), al_sym("act"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("act"), int64_t{0}),
              sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(al_sym("@la"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304}), int64_t{0}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("act"),
            sexp(al_sym("call"), "rt_acr_inbox_drain", al_sym("w"), al_sym("tc"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("w"), int64_t{8}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("@spin"), al_sym("w")),
            al_unquote(xa_acr_cl_flush_load_locked_form(al_sym("w"), al_sym("tc"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym(">="), al_sym("streak"), int64_t{64}),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{15}), int64_t{0})
                ),
                sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("w"), int64_t{80}), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rn"),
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
                  sexp(al_sym("!="), al_sym("rn"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("rn"))
                )
              )
            ),
            al_unquote(xa_acr_cl_drain_ovf_unlock_form(al_sym("w"), al_sym("tc"), al_sym("act")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("w"), int64_t{80}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("act"),
              sexp(
                al_sym("xchg"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{80},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("act"), int64_t{0}),
              sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("act"), int64_t{0}),
          sexp(
            al_sym("progn"),
            al_unquote(xa_acr_cl_pop_bottom_form(al_sym("w"), al_sym("act"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("act"), int64_t{0}),
              sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(al_sym("@la"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304}), int64_t{0}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("act"),
            sexp(al_sym("call"), "rt_acr_inbox_drain", al_sym("w"), al_sym("tc"))
          )
        )
      ),
      al_unquote(xa_acr_rt_sched_worker_select_locked())
    ),
    sexp(
      al_sym("impl"),
      sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("act"), int64_t{0}),
            sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{7}), int64_t{0}),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("streak"), int64_t{32}),
                sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("w"), int64_t{8}), int64_t{0})
              )
            ),
            sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_reactor_wshards"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_reactor_shard_has_waiters", al_sym("w")),
                int64_t{0}
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_reactor_poll_shard",
                al_sym("w"),
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{63}), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_acr_reactor_steal_poll_peers",
                al_sym("w"),
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            )
          )
        )
      )
    )
  ));
}

/// Build the epoll/futex blocking sleep tail for xa-acr-rt-sched-worker-idle (keeps each helper under 150 LOC).
// local
[[nodiscard]] AlVal xa_acr_rt_sched_worker_sleep() {
  return sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("smode"), int64_t{2}),
    sexp(
      al_sym("impl"),
      sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
      sexp(
        al_sym("portable"),
        sexp(al_sym("@s"), al_sym("oa_i"), int64_t{0}, int64_t{0}),
        sexp(
          al_sym("call-void"),
          "rt_acr_reactor_poll_shard",
          al_sym("w"),
          int64_t{1},
          al_sym("min_dl"),
          int64_t{1},
          al_sym("oa_i")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cand"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
              int64_t{0},
              int64_t{-1}
            ),
            sexp(al_sym("@s"), al_sym("lg_p"), int64_t{0}, int64_t{4})
          )
        ),
        sexp(al_sym("@sr"), al_sym("w"), int64_t{176}, int64_t{0}),
        sexp(
          al_sym("call-void"),
          "rt_acr_sleep_bit",
          sexp(al_sym("@l"), al_sym("w"), int64_t{72}),
          int64_t{0}
        ),
        sexp(al_sym("set!"), al_sym("act"), sexp(al_sym("@l"), al_sym("oa_i"), int64_t{0})),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("act"), int64_t{0}),
          sexp(al_sym("continue"))
        )
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("min_dl"), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sec"),
              al_sym("i64"),
              sexp(al_sym("udiv"), al_sym("min_dl"), int64_t{1000000000})
            ),
            sexp(
              al_sym("nsec"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                al_sym("min_dl"),
                sexp(al_sym("*"), al_sym("sec"), int64_t{1000000000})
              )
            ),
            sexp(al_sym("tsp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ts_i")))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tsp"), int64_t{0}, al_sym("sec")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tsp"), int64_t{8}, al_sym("nsec")),
          sexp(
            al_sym("sys-void"),
            al_sym("futex"),
            sexp(al_sym("+"), al_sym("w"), int64_t{32}),
            int64_t{137},
            al_sym("wseq_s"),
            al_sym("ts_i"),
            int64_t{0},
            int64_t{-1}
          )
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("futex"),
          sexp(al_sym("+"), al_sym("w"), int64_t{32}),
          int64_t{128},
          al_sym("wseq_s"),
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("cand"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
            int64_t{0},
            int64_t{-1}
          ),
          sexp(al_sym("@s"), al_sym("lg_p"), int64_t{0}, int64_t{4})
        )
      ),
      sexp(al_sym("@sr"), al_sym("w"), int64_t{176}, int64_t{0}),
      sexp(
        al_sym("call-void"),
        "rt_acr_sleep_bit",
        sexp(al_sym("@l"), al_sym("w"), int64_t{72}),
        int64_t{0}
      ),
      sexp(al_sym("continue"))
    )
  );
}

/// Build the idle recheck and sleep path.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_worker_idle() {
  return al_quasiquote(sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("act"), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("wseq_s"), al_sym("i64"), sexp(al_sym("@la"), al_sym("w"), int64_t{32})),
        sexp(al_sym("smode"), al_sym("i64"), int64_t{1})
      ),
      sexp(al_sym("set!"), al_sym("ran"), int64_t{0}),
      sexp(
        al_sym("impl"),
        sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_reactor_shard_has_waiters", al_sym("w")),
                int64_t{0}
              )
            ),
            sexp(al_sym("set!"), al_sym("smode"), int64_t{2})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{127536}), int64_t{0}),
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_acr_wsc_clear", al_sym("tc"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{127592}), int64_t{0}),
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_acr_live_put", al_sym("tc"), int64_t{1})
      ),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("acr-lib"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_lib_stopping"), int64_t{0}),
            sexp(al_sym("break"))
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("tdp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("w"), int64_t{48}), int64_t{124112})
            )
          ),
          sexp(
            al_sym("td"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tdp"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("td"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tdp"), int64_t{0}, int64_t{0}),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_attached")),
              int64_t{0},
              al_sym("td")
            )
          )
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_acr_sleep_bit",
        sexp(al_sym("@l"), al_sym("w"), int64_t{72}),
        int64_t{1}
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("_sf_old"), al_sym("i64")), sexp(al_sym("_sf_ok"), al_sym("b1"))),
        sexp(
          al_sym("cas"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{176},
          int64_t{0},
          al_sym("smode")
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w")),
        al_unquote(xa_acr_cl_flush_load_locked_form(al_sym("w"), al_sym("tc"))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("local_head"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{8})),
            sexp(al_sym("local_next"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{80})),
            sexp(
              al_sym("local_cl"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym(">"),
                  sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064}), int64_t{0}),
                  sexp(al_sym("@la"), sexp(al_sym("+"), al_sym("tc"), int64_t{127936}), int64_t{0})
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("local_inb"),
              al_sym("i64"),
              sexp(al_sym("@la"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304}), int64_t{0})
            ),
            sexp(al_sym("thx"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{24})),
            sexp(
              al_sym("local_tm"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{126472}), int64_t{0}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("thx"), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("thx"), int64_t{0}), int64_t{0}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("min_dl"), int64_t{0}),
                      sexp(al_sym("<"), sexp(al_sym("@l"), al_sym("thx"), int64_t{16}), al_sym("min_dl"))
                    )
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("local_head"), int64_t{0}),
                sexp(al_sym("!="), al_sym("local_next"), int64_t{0}),
                sexp(al_sym("!="), al_sym("local_cl"), int64_t{0}),
                sexp(al_sym("!="), al_sym("local_inb"), int64_t{0}),
                sexp(al_sym("!="), al_sym("local_tm"), int64_t{0})
              ),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_sim_started"), int64_t{0})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("@sr"), al_sym("w"), int64_t{176}, int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_acr_sleep_bit",
                sexp(al_sym("@l"), al_sym("w"), int64_t{72}),
                int64_t{0}
              ),
              sexp(al_sym("continue"))
            )
          )
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("smode"), int64_t{1}),
                sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_acr_reactor_shard_has_waiters", al_sym("w")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("@sr"), al_sym("w"), int64_t{176}, int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_sleep_bit",
                  sexp(al_sym("@l"), al_sym("w"), int64_t{72}),
                  int64_t{0}
                ),
                sexp(al_sym("continue"))
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("lg_p"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("w"), int64_t{48}), int64_t{124080})
            ),
            sexp(al_sym("lg"), al_sym("i64"), sexp(al_sym("@l"), al_sym("lg_p"), int64_t{0})),
            sexp(
              al_sym("mw"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_steal_enabled"), int64_t{0}),
                  sexp(al_sym(">"), sexp(al_sym("@gla"), "acr_nworkers"), int64_t{1})
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("cand"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("lg"), int64_t{0})
                ),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("cand"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(al_sym("fence"))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("act"),
            sexp(al_sym("call"), "rt_acr_try_steal", al_sym("w"), int64_t{1})
          ),
          sexp(
            al_sym("impl"),
            sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("act"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("sim"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("@s"), al_sym("oa_i"), int64_t{0}, int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_reactor_steal_poll_peers",
                    al_sym("w"),
                    int64_t{1},
                    al_sym("oa_i"),
                    al_sym("pdl_i")
                  ),
                  sexp(al_sym("set!"), al_sym("act"), sexp(al_sym("@l"), al_sym("oa_i"), int64_t{0}))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("act"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("cand"), int64_t{0}),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                  int64_t{0},
                  int64_t{-1}
                )
              ),
              sexp(al_sym("@sr"), al_sym("w"), int64_t{176}, int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_acr_sleep_bit",
                sexp(al_sym("@l"), al_sym("w"), int64_t{72}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("seen"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{168})),
                sexp(
                  al_sym("short"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("seen"), int64_t{1}), int64_t{0}),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
                        sexp(al_sym("=="), al_sym("cand"), int64_t{0})
                      )
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("watch"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("short"), int64_t{0}),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("seen"), int64_t{2}), int64_t{0}),
                      sexp(al_sym("!="), al_sym("cand"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("-"), sexp(al_sym("@gla"), "acr_idle_nappers"), al_sym("probing")),
                        int64_t{0}
                      )
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("impl"),
                sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("pdl"), al_sym("i64"), sexp(al_sym("@l"), al_sym("pdl_i"), int64_t{0}))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">"), al_sym("pdl"), int64_t{0}),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("min_dl"), int64_t{0}),
                          sexp(al_sym("<"), al_sym("pdl"), al_sym("min_dl"))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("min_dl"), al_sym("pdl"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("short"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("watch"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("cand"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("probing"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("probing"), int64_t{0}),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_nappers")),
                        int64_t{0},
                        int64_t{-1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("call"), "rt_acr_peer_runnext_locked", al_sym("w")),
                      int64_t{0}
                    ),
                    sexp(al_sym("set!"), al_sym("watch"), int64_t{1})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("short"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("watch"), int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("bd"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("call"), "rt_acr_clock_now", al_sym("tc")),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("short"), int64_t{0}),
                          int64_t{250000},
                          int64_t{2000000}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("probing"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("probing"), int64_t{1}),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_nappers")),
                        int64_t{0},
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("cand"), int64_t{0}),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                      int64_t{0},
                      int64_t{-1}
                    )
                  ),
                  sexp(
                    al_sym("@s"),
                    al_sym("lg_p"),
                    int64_t{0},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("seen"), int64_t{1}), int64_t{0}),
                      int64_t{4},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("lg"), int64_t{0}),
                        sexp(al_sym("-"), al_sym("lg"), int64_t{1}),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cand"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("min_dl"), int64_t{0}),
                      sexp(al_sym("<"), al_sym("bd"), al_sym("min_dl"))
                    ),
                    sexp(al_sym("set!"), al_sym("min_dl"), al_sym("bd"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("seen"), int64_t{1}), int64_t{0}),
                  sexp(al_sym("=="), al_sym("lg"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("short"), int64_t{0}),
                      sexp(al_sym("=="), al_sym("watch"), int64_t{0})
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_acr_cap_reclaim_idle",
                      al_sym("w"),
                      al_sym("wseq_s"),
                      al_sym("min_dl")
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_slab_reclaim_idle",
                    al_sym("w"),
                    al_sym("wseq_s"),
                    al_sym("min_dl")
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("td"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_all_trim_due"))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">"), al_sym("td"), int64_t{0}),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("min_dl"), int64_t{0}),
                          sexp(al_sym("<"), al_sym("td"), al_sym("min_dl"))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("min_dl"), al_sym("td"))
                    )
                  )
                )
              ),
              al_unquote(xa_acr_rt_sched_worker_sleep())
            )
          )
        )
      )
    )
  ));
}

/// Build the YIELD_PARK / YIELD_PARK_RECV commit, TC/stack detachment, and Dekker lane recheck.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_worker_park() {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("park_dl"),
        al_sym("i64"),
        sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("atc"), int64_t{122936}), int64_t{0})
      ),
      sexp(al_sym("stk_c"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{40})),
      sexp(al_sym("ssz_c"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{48})),
      sexp(
        al_sym("detach"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("yk"), int64_t{6}),
            sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_slab_enabled"), int64_t{0}),
            sexp(al_sym("!="), al_sym("stk_c"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym(">"),
                sexp(al_sym("@gl"), "acr_tc_attached"),
                sexp(al_sym("@gl"), "acr_tc_eff_cap")
              ),
              sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{168}), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("shr"), sexp(al_sym("@la"), al_sym("act"), int64_t{152}), int64_t{48}),
                int64_t{0}
              ),
              sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("act"), int64_t{192}), int64_t{2}),
              sexp(al_sym("!="), sexp(al_sym("call"), "rt_acr_tc_clean", al_sym("atc")), int64_t{0})
            ),
            int64_t{1},
            int64_t{0}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("b"),
        al_sym("i64"),
        sexp(
          al_sym("+"),
          sexp(al_sym("+"), al_sym("stk_c"), sexp(al_sym("@l"), al_sym("act"), int64_t{48})),
          int64_t{2560}
        )
      ),
      sexp(al_sym("blk_c"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{248})),
      sexp(al_sym("sdet"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("detach"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sc_act"),
            al_sym("i64"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("atc"), int64_t{122944}), int64_t{0})
          ),
          sexp(
            al_sym("sc_lid"),
            al_sym("i64"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("atc"), int64_t{122952}), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("sc_act"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("@s"),
              sexp(al_sym("+"), al_sym("atc"), int64_t{122944}),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("@s"),
              sexp(al_sym("+"), al_sym("atc"), int64_t{122952}),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("sc_act"), al_sym("act")),
                sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("sc_act"), int64_t{88}), int64_t{0})
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_wsc_set",
                al_sym("w"),
                al_sym("sc_act"),
                al_sym("sc_lid")
              ),
              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("sc_act"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("detach"), int64_t{0}),
        sexp(al_sym("=="), al_sym("blk_c"), int64_t{0})
      ),
      sexp(
        al_sym("set!"),
        al_sym("blk_c"),
        sexp(al_sym("call"), "rt_acr_park_evac_direct", al_sym("act"), al_sym("atc"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("detach"), int64_t{0}),
        sexp(al_sym("!="), al_sym("blk_c"), int64_t{0})
      ),
      sexp(
        al_sym("set!"),
        al_sym("sdet"),
        sexp(al_sym("call"), "rt_acr_stk_detach", al_sym("act"), al_sym("atc"), al_sym("blk_c"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("detach"), int64_t{0}),
        sexp(al_sym("=="), al_sym("sdet"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_acr_tc_snapshot", al_sym("atc"), al_sym("b"), int64_t{0})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64})),
        sexp(al_sym("wake_p"), al_sym("i64"), int64_t{0})
      ),
      sexp(al_sym("@spin"), al_sym("mlk")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("detach"), int64_t{0}),
        sexp(al_sym("@s"), al_sym("act"), int64_t{32}, int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("sdet"), int64_t{0}),
        sexp(al_sym("@s"), al_sym("act"), int64_t{40}, int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("gh"), al_sym("i64"), sexp(al_sym("@la"), al_sym("act"), int64_t{152})),
          sexp(
            al_sym("ready"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{168}), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("gh"), int64_t{48}), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{192}), int64_t{2})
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
            sexp(al_sym(">"), al_sym("park_dl"), int64_t{-2}),
            sexp(al_sym("<="), al_sym("park_dl"), int64_t{0}),
            sexp(al_sym("=="), al_sym("ready"), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{144}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
            sexp(
              al_sym("@s"),
              al_sym("act"),
              int64_t{120},
              sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("act"), int64_t{120}), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("gh"), int64_t{0}),
              sexp(al_sym("@sr"), al_sym("act"), int64_t{16}, int64_t{4}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{16},
                  int64_t{4}
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("shr"), sexp(al_sym("@la"), al_sym("act"), int64_t{152}), int64_t{48}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
                      al_unquote(xa_acr_cl_push_form(al_sym("w"), al_sym("act"), nullptr)),
                      sexp(al_sym("set!"), al_sym("wake_p"), int64_t{1})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("@spin"), al_sym("w")),
                      sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
                      sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("act")),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("@l"), al_sym("w"), int64_t{8}),
                          sexp(al_sym("@l"), al_sym("w"), int64_t{16})
                        ),
                        sexp(al_sym("set!"), al_sym("wake_p"), int64_t{1})
                      ),
                      sexp(al_sym("@unspin"), al_sym("w"))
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
              sexp(al_sym("!="), al_sym("ready"), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{144}), int64_t{0}),
              sexp(al_sym("=="), al_sym("sim"), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
              sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
              al_unquote(xa_acr_cl_push_form(al_sym("w"), al_sym("act"), nullptr)),
              sexp(al_sym("set!"), al_sym("wake_p"), int64_t{1})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("@spin"), al_sym("w")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ready"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_acr_timer_remove_locked", al_sym("w"), al_sym("act")),
                  sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
                  sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
                    al_unquote(xa_acr_cl_push_form(al_sym("w"), al_sym("act"), true)),
                    sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("act"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("wp_cl"), al_sym("i64"), int64_t{0})),
                    al_unquote(xa_acr_cl_len_set_form(al_sym("w"), al_sym("wp_cl"))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("@l"), al_sym("w"), int64_t{8}),
                          sexp(al_sym("@l"), al_sym("w"), int64_t{16})
                        ),
                        sexp(al_sym(">"), al_sym("wp_cl"), int64_t{1})
                      ),
                      sexp(al_sym("set!"), al_sym("wake_p"), int64_t{1})
                    )
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("@s"),
                    al_sym("act"),
                    int64_t{120},
                    sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("act"), int64_t{120}), int64_t{1})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("gl_hit"), al_sym("i64"), int64_t{0})),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("gh"), int64_t{0}),
                      sexp(al_sym("@sr"), al_sym("act"), int64_t{16}, int64_t{4}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("xchg"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{16},
                          int64_t{4}
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("shr"), sexp(al_sym("@la"), al_sym("act"), int64_t{152}), int64_t{48}),
                            int64_t{0}
                          ),
                          sexp(al_sym("set!"), al_sym("gl_hit"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("!="), al_sym("gl_hit"), int64_t{0}),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("call"),
                            "rt_acr_park_timer_locked",
                            al_sym("w"),
                            al_sym("act"),
                            al_sym("park_dl")
                          ),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_acr_timer_remove_locked", al_sym("w"), al_sym("act")),
                        sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
                        sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
                          al_unquote(xa_acr_cl_push_form(al_sym("w"), al_sym("act"), true)),
                          sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("act"))
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(sexp(al_sym("wp_cl2"), al_sym("i64"), int64_t{0})),
                          al_unquote(xa_acr_cl_len_set_form(al_sym("w"), al_sym("wp_cl2"))),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(
                                al_sym("!="),
                                sexp(al_sym("@l"), al_sym("w"), int64_t{8}),
                                sexp(al_sym("@l"), al_sym("w"), int64_t{16})
                              ),
                              sexp(al_sym(">"), al_sym("wp_cl2"), int64_t{1})
                            ),
                            sexp(al_sym("set!"), al_sym("wake_p"), int64_t{1})
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("@unspin"), al_sym("w"))
            )
          )
        )
      ),
      sexp(al_sym("@unspin"), al_sym("mlk")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("detach"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_acr_tc_put", al_sym("atc"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("sdet"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cn"), al_sym("i64"), sexp(al_sym("+"), al_sym("b"), int64_t{896}))),
          sexp(
            al_sym("call-void"),
            "rt_acr_free_actor_region",
            al_sym("stk_c"),
            int64_t{0},
            al_sym("cn"),
            sexp(al_sym("+"), al_sym("cn"), sexp(al_sym("@gla"), "acr_nursery_bytes")),
            al_sym("ssz_c")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("wake_p"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
      )
    )
  ));
}

/// Build the context switch and post-switch yield handling.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_worker_dispatch() {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("atc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{32})),
      sexp(al_sym("budget"), al_sym("i64"), sexp(al_sym("@gla"), "acr_slice_budget")),
      sexp(
        al_sym("slice"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("w"), int64_t{184}), int64_t{0}),
          al_sym("budget"),
          sexp(
            al_sym("+"),
            int64_t{1},
            sexp(al_sym("urem"), sexp(al_sym("call"), "rt_acr_sim_rand"), al_sym("budget"))
          )
        )
      )
    ),
    sexp(
      al_sym("@s"),
      sexp(al_sym("+"), al_sym("atc"), int64_t{122880}),
      int64_t{0},
      al_sym("slice")
    ),
    sexp(
      al_sym("@s"),
      sexp(al_sym("+"), al_sym("atc"), int64_t{122896}),
      int64_t{0},
      al_sym("w")
    ),
    sexp(
      al_sym("@s"),
      sexp(al_sym("+"), al_sym("atc"), int64_t{122912}),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("@s"),
      sexp(al_sym("+"), al_sym("atc"), int64_t{122928}),
      int64_t{0},
      int64_t{0}
    ),
    sexp(al_sym("@s"), al_sym("w"), int64_t{88}, al_sym("act")),
    sexp(
      al_sym("call-void"),
      "rt_acr_ctx_switch",
      sexp(al_sym("+"), al_sym("w"), int64_t{40}),
      sexp(al_sym("@l"), al_sym("act"), int64_t{24}),
      al_sym("atc")
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("hprev"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{96}))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("hprev"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("@s"), al_sym("w"), int64_t{96}, int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_spin_unlock",
            sexp(al_sym("+"), al_sym("hprev"), int64_t{64})
          )
        )
      )
    ),
    sexp(al_sym("set!"), al_sym("act"), sexp(al_sym("@l"), al_sym("w"), int64_t{88})),
    sexp(al_sym("set!"), al_sym("atc"), sexp(al_sym("@l"), al_sym("act"), int64_t{32})),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("yk"),
          al_sym("i64"),
          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("atc"), int64_t{122928}), int64_t{0})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("yk"), int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("wake_p"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cl_pb"),
                al_sym("i64"),
                sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064}), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym(">"),
                al_sym("cl_pb"),
                sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{128000}), int64_t{0})
              ),
              sexp(
                al_sym("@sr"),
                sexp(al_sym("+"), al_sym("tc"), int64_t{128000}),
                int64_t{0},
                al_sym("cl_pb")
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w")),
          sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("act")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(al_sym("@l"), al_sym("w"), int64_t{8}),
                sexp(al_sym("@l"), al_sym("w"), int64_t{16})
              ),
              sexp(
                al_sym(">"),
                sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064}), int64_t{0}),
                sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{128072}), int64_t{0})
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("@la"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304}), int64_t{0}),
                int64_t{0}
              )
            ),
            sexp(al_sym("set!"), al_sym("wake_p"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("wake_p"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
              sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
            ),
            sexp(al_sym("set!"), al_sym("w_locked"), int64_t{2})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("yk"), int64_t{2}),
            sexp(al_sym("=="), al_sym("yk"), int64_t{6})
          ),
          al_unquote(xa_acr_rt_sched_worker_park()),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("yk"), int64_t{3}),
              sexp(al_sym("=="), al_sym("yk"), int64_t{4})
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_reap_actor",
              al_sym("w"),
              al_sym("act"),
              sexp(al_sym("if"), sexp(al_sym("=="), al_sym("yk"), int64_t{3}), int64_t{0}, int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("yk"), int64_t{5}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("wake_p"), al_sym("i64"), int64_t{0})),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{144}), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_acr_timer_remove_locked", al_sym("w"), al_sym("act"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("act"), int64_t{216}), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
                    sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
                    sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("act")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("@l"), al_sym("w"), int64_t{8}),
                        sexp(al_sym("@l"), al_sym("w"), int64_t{16})
                      ),
                      sexp(al_sym("set!"), al_sym("wake_p"), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{5}),
                    sexp(
                      al_sym("@s"),
                      al_sym("act"),
                      int64_t{120},
                      sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("act"), int64_t{120}), int64_t{1})
                    ),
                    sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("wake_p"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
                    sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
                  ),
                  sexp(al_sym("set!"), al_sym("w_locked"), int64_t{1})
                )
              ),
              sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{125})
            )
          )
        )
      )
    )
  ));
}

/// Build the adaptive post-run spin of an idle worker (delegated to xa-acr-links-worker-spin).
// local
[[nodiscard]] AlVal xa_acr_rt_sched_worker_spin() {
  return xa_acr_links_worker_spin();
}

/// Assemble the worker loop with the original lexical scopes.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_worker_loop() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_worker_entry",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("ts_i"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(al_sym("oa_i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("pdl_i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("probing"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("ran"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("w_locked"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("set!"),
              al_sym("oa_i"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("pdl_i"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
            )
          )
        ),
        sexp(al_sym("@s"), al_sym("w"), int64_t{48}, al_sym("tc")),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122888}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122896}),
          int64_t{0},
          al_sym("w")
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{114688}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{118784}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("@sr"), al_sym("w"), int64_t{64}, int64_t{1}),
        sexp(
          al_sym("sys-void"),
          al_sym("futex"),
          sexp(al_sym("+"), al_sym("w"), int64_t{64}),
          int64_t{129},
          int64_t{2147483647},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("act"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("min_dl"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("pushed_timer"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("wake_peer_t"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("sim"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{184}))
            ),
            al_unquote(xa_acr_rt_sched_worker_select()),
            al_unquote(xa_acr_rt_sched_worker_poll()),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("act"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("act"),
                sexp(al_sym("call"), "rt_acr_try_steal", al_sym("w"), int64_t{0})
              )
            ),
            al_unquote(xa_acr_rt_sched_worker_spin()),
            al_unquote(xa_acr_rt_sched_worker_idle()),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("ran"), int64_t{0}),
                sexp(al_sym("!="), al_sym("probing"), int64_t{0})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("np"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_nappers"))
                  ),
                  sexp(
                    al_sym("left"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("probing"), int64_t{0}),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("xadd"), al_sym("i64"), al_sym("np"), int64_t{0}, int64_t{-1}),
                        int64_t{1}
                      ),
                      sexp(al_sym("load-acq"), al_sym("i64"), al_sym("np"), int64_t{0})
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("probing"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("left"), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_idle_sleepers"), int64_t{0}),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("call"), "rt_acr_peer_runnext_locked", al_sym("w")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_sym("w"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("ran"), int64_t{1}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{32}), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{40}), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{24}), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{248}), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("call"), "rt_acr_stk_attach", al_sym("act")), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_acr_reap_actor", al_sym("w"), al_sym("act"), int64_t{1}),
                  sexp(al_sym("continue"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{32}), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("started"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{24})),
                  sexp(
                    al_sym("ntc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("started"), int64_t{0}),
                      sexp(al_sym("call"), "rt_acr_tc_fresh"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("@gl"), "acr_sim_tc_oom"), int64_t{0}),
                        sexp(al_sym("call"), "rt_acr_tc_alloc"),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ntc"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("ntc"),
                      sexp(al_sym("@l"), sexp(al_sym("@l"), al_sym("w"), int64_t{48}), int64_t{124104})
                    ),
                    sexp(al_sym("call-void"), "rt_acr_clear_tc", al_sym("ntc")),
                    sexp(al_sym("@s"), al_sym("ntc"), int64_t{0}, al_sym("ntc")),
                    sexp(
                      al_sym("store"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("ntc")),
                      int64_t{65480},
                      sexp(nullptr)
                    ),
                    sexp(al_sym("@sr"), al_sym("act"), int64_t{192}, int64_t{2})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("started"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("call-void"),
                      "rt_acr_tc_snapshot",
                      al_sym("ntc"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("@l"), al_sym("act"), int64_t{40}),
                          sexp(al_sym("@l"), al_sym("act"), int64_t{48})
                        ),
                        int64_t{2560}
                      ),
                      int64_t{1}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("pol"), al_sym("i64"), sexp(al_sym("@gla"), "acr_nursery_max"))),
                      sexp(
                        al_sym("@s"),
                        sexp(al_sym("+"), al_sym("ntc"), int64_t{122992}),
                        int64_t{0},
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), al_sym("pol"), int64_t{0}),
                          sexp(al_sym("-"), int64_t{0}, al_sym("pol")),
                          al_sym("pol")
                        )
                      )
                    ),
                    sexp(
                      al_sym("@s"),
                      sexp(al_sym("+"), al_sym("ntc"), int64_t{123000}),
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("@sr"), al_sym("act"), int64_t{32}, al_sym("ntc"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{24}), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{40}), int64_t{0})
              ),
              sexp(
                al_sym("let-mv"),
                sexp(
                  sexp(al_sym("fstk"), al_sym("i64")),
                  sexp(al_sym("_ftc"), al_sym("i64")),
                  sexp(al_sym("_fns"), al_sym("i64")),
                  sexp(al_sym("_frb"), al_sym("i64"))
                ),
                sexp(al_sym("call"), "rt_acr_alloc_actor_region"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("fstk"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_acr_slot_oom", al_sym("w"), al_sym("act")),
                    sexp(al_sym("continue"))
                  )
                ),
                sexp(al_sym("@s"), al_sym("act"), int64_t{40}, al_sym("fstk"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{24}), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("lns"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("@l"), al_sym("act"), int64_t{40}),
                        sexp(al_sym("@l"), al_sym("act"), int64_t{48})
                      ),
                      int64_t{3456}
                    )
                  ),
                  sexp(
                    al_sym("srsp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_init_tc",
                      al_sym("act"),
                      al_sym("w"),
                      al_sym("lns"),
                      sexp(al_sym("+"), al_sym("lns"), sexp(al_sym("@gla"), "acr_nursery_bytes"))
                    )
                  )
                ),
                sexp(al_sym("@s"), al_sym("act"), int64_t{24}, al_sym("srsp"))
              )
            ),
            al_unquote(xa_acr_rt_sched_worker_dispatch())
          )
        )
      )
    )
  ));
}

/// Emit simulator release and scheduler I/O parking/wake paths.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_io_and_sim() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_sim_release",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_sim_seed"), int64_t{0}),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("@gla"), "acr_workers_ptr"))),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("sw"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("@gla"), "acr_sim_started"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("@gsr"), "acr_sim_started", int64_t{1}),
            sexp(al_sym("fence"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("wk"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("sw"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("wk"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("sw"), al_sym("wk"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_park_wait_io",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("oa_p"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{216}), int64_t{0}),
              int64_t{0},
              sexp(
                al_sym("xchg"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{216},
                int64_t{0}
              )
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), sexp(al_sym("@l"), al_sym("act"), int64_t{8}), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_sim_release"),
              sexp(
                al_sym("sys-void"),
                al_sym("futex"),
                sexp(al_sym("+"), al_sym("act"), int64_t{216}),
                int64_t{128},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{122896}), int64_t{0})
                ),
                sexp(al_sym("streak"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{120})),
                sexp(al_sym("handed"), al_sym("i64"), int64_t{0})
              ),
              al_unquote(xa_acr_cl_park_io_handoff_form()),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("handed"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("sched_rsp"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{40})),
                    sexp(al_sym("sched_tc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{48}))
                  ),
                  sexp(
                    al_sym("@s"),
                    sexp(al_sym("+"), al_sym("tc"), int64_t{122928}),
                    int64_t{0},
                    int64_t{5}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_ctx_switch",
                    sexp(al_sym("+"), al_sym("act"), int64_t{24}),
                    al_sym("sched_rsp"),
                    al_sym("sched_tc")
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("w2"),
                        al_sym("i64"),
                        sexp(
                          al_sym("@l"),
                          sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896}),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("w2"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("prev"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w2"), int64_t{96}))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("prev"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("@s"), al_sym("w2"), int64_t{96}, int64_t{0}),
                            sexp(al_sym("@sr"), al_sym("prev"), int64_t{64}, int64_t{0})
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{128}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
                  sexp(al_sym("break"))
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
          sexp(al_sym(">="), sexp(al_sym("@l"), al_sym("act"), int64_t{8}), int64_t{0}),
          sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{192}), int64_t{2})
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122880}),
          int64_t{0},
          int64_t{0}
        )
      )
    )
  ));
}

/// Emit cross-thread I/O wake helper.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_io_wake() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_wake_from_io",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64}))),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
        sexp(al_sym("@sr"), al_sym("act"), int64_t{216}, int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("widx"), al_sym("i64"), sexp(al_sym("@la"), al_sym("act"), int64_t{8}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("widx"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
              sexp(
                al_sym("sys-void"),
                al_sym("futex"),
                sexp(al_sym("+"), al_sym("act"), int64_t{216}),
                int64_t{129},
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("warr"), al_sym("i64"), sexp(al_sym("@gla"), "acr_workers_ptr")),
                sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("need_wake"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("wake_peer"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                sexp(
                  al_sym("set!"),
                  al_sym("w"),
                  sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("widx"), int64_t{192}))
                ),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("widx2"), al_sym("i64"), sexp(al_sym("@la"), al_sym("act"), int64_t{8}))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("widx2"), al_sym("widx")),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("act"), int64_t{16}), int64_t{5}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("@s"), al_sym("act"), int64_t{16}, int64_t{0}),
                          sexp(al_sym("@s"), al_sym("act"), int64_t{128}, int64_t{0}),
                          sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("act")),
                          sexp(al_sym("set!"), al_sym("wake_peer"), int64_t{1}),
                          sexp(
                            al_sym("set!"),
                            al_sym("need_wake"),
                            sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("w"))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("!="), al_sym("need_wake"), int64_t{0}),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("@l"), al_sym("w"), int64_t{8}),
                                sexp(al_sym("@l"), al_sym("w"), int64_t{16})
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("wake_peer"), int64_t{0})
                          )
                        )
                      ),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
                      sexp(al_sym("break"))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
                      sexp(al_sym("set!"), al_sym("widx"), al_sym("widx2")),
                      sexp(al_sym("if"), sexp(al_sym("<"), al_sym("widx"), int64_t{0}), sexp(al_sym("break")))
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("need_wake"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("w"), al_sym("need_wake"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("wake_peer"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
              )
            )
          )
        )
      )
    )
  );
}

/// Emit hardware and kernel probes used during initialization.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_platform_probes() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_probe_fsgsbase",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("arch-id")), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("afd"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("openat"),
              int64_t{-100},
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_auxv_path")),
              int64_t{524288},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("afd"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("abuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{1024})),
            sexp(al_sym("rem"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("use_fsgs"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("done_aux"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), al_sym("done_aux"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nr"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("read"),
                    al_sym("afd"),
                    sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("abuf")), al_sym("rem")),
                    sexp(al_sym("-"), int64_t{1024}, al_sym("rem"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("nr"), int64_t{-4}),
                sexp(al_sym("continue"))
              ),
              sexp(al_sym("if"), sexp(al_sym("<="), al_sym("nr"), int64_t{0}), sexp(al_sym("break"))),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("tot"), al_sym("i64"), sexp(al_sym("+"), al_sym("rem"), al_sym("nr"))),
                  sexp(al_sym("off"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("off"), int64_t{16}), al_sym("tot")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("at"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("abuf"), al_sym("off"))
                      ),
                      sexp(
                        al_sym("av"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("abuf"),
                          sexp(al_sym("+"), al_sym("off"), int64_t{8})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("at"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("done_aux"), int64_t{1}),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("at"), int64_t{26}),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("av"), int64_t{2}), int64_t{0})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("use_fsgs"), int64_t{1}),
                        sexp(al_sym("set!"), al_sym("done_aux"), int64_t{1}),
                        sexp(al_sym("break"))
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{16}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("done_aux"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("new_rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("tot"), al_sym("off")))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("off"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("j"), al_sym("new_rem")),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("abuf"),
                            al_sym("j"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("abuf"),
                              sexp(al_sym("+"), al_sym("off"), al_sym("j"))
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("rem"), al_sym("new_rem"))
                  )
                )
              )
            )
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("afd")),
          sexp(al_sym("ret"), al_sym("use_fsgs"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_probe_pagesz",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{16384})),
        sexp(al_sym("android"), sexp(al_sym("tailcall"), "rt_acr_auxv_pagesz")),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
            sexp(al_sym("ret"), int64_t{4096})
          ),
          sexp(al_sym("tailcall"), "rt_acr_auxv_pagesz")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_auxv_pagesz",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("afd"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("openat"),
                  int64_t{-100},
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_auxv_path")),
                  int64_t{524288},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("afd"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{65536})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("ent"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
                sexp(al_sym("got"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("pg"), al_sym("i64"), int64_t{65536})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("got"), int64_t{16}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nr"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("read"),
                        al_sym("afd"),
                        sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("ent")), al_sym("got")),
                        sexp(al_sym("-"), int64_t{16}, al_sym("got"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("nr"), int64_t{-4}),
                    sexp(al_sym("continue"))
                  ),
                  sexp(al_sym("if"), sexp(al_sym("<="), al_sym("nr"), int64_t{0}), sexp(al_sym("break"))),
                  sexp(al_sym("set!"), al_sym("got"), sexp(al_sym("+"), al_sym("got"), al_sym("nr"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("got"), int64_t{16}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("at"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("at"), int64_t{6}),
                        sexp(
                          al_sym("set!"),
                          al_sym("pg"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("!="), al_sym("at"), int64_t{0}),
                          sexp(al_sym("!="), al_sym("at"), int64_t{6})
                        ),
                        sexp(al_sym("set!"), al_sym("got"), int64_t{0})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("afd")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("pg"), int64_t{4096}),
                  sexp(al_sym("=="), al_sym("pg"), int64_t{16384}),
                  sexp(al_sym("=="), al_sym("pg"), int64_t{65536})
                ),
                sexp(al_sym("ret"), al_sym("pg"))
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      )
    )
  );
}

/// Build allocation and platform-specific worker launch, including lib teardown tracking.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_startup_workers() {
  return sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("wbytes"),
        al_sym("i64"),
        sexp(
          al_sym("and"),
          sexp(al_sym("+"), sexp(al_sym("*"), al_sym("nw"), int64_t{192}), int64_t{4095}),
          int64_t{-4096}
        )
      ),
      sexp(
        al_sym("warr"),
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
        al_sym("or"),
        sexp(al_sym("<="), al_sym("warr"), int64_t{0}),
        sexp(al_sym("u>"), al_sym("warr"), int64_t{-4096})
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_sched_err")),
        sexp(al_sym("ret"))
      )
    ),
    sexp(al_sym("@gsr"), "acr_workers_ptr", al_sym("warr")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("nw")),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("apple"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("i"), int64_t{192}))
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
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_sched_err")),
                  sexp(al_sym("ret"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("slab_en"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("etc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("mmap"),
                        int64_t{0},
                        int64_t{131072},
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
                      sexp(al_sym("<="), al_sym("etc"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("etc"), int64_t{-4096})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
                      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_sched_err")),
                      sexp(al_sym("ret"))
                    )
                  ),
                  sexp(al_sym("@s"), al_sym("tc"), int64_t{124104}, al_sym("etc"))
                )
              ),
              sexp(al_sym("@s"), al_sym("w"), int64_t{72}, al_sym("i")),
              sexp(al_sym("@s"), al_sym("w"), int64_t{184}, al_sym("sim_seed")),
              sexp(al_sym("@s"), al_sym("w"), int64_t{48}, al_sym("tc")),
              sexp(
                al_sym("@s"),
                sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
                int64_t{0},
                int64_t{1125899906842624LL}
              ),
              sexp(
                al_sym("@s"),
                sexp(al_sym("+"), al_sym("tc"), int64_t{122888}),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("@s"),
                sexp(al_sym("+"), al_sym("tc"), int64_t{122896}),
                int64_t{0},
                al_sym("w")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(
                    al_sym("call"),
                    "rt_pal_thread_spawn_tc",
                    sexp(al_sym("sym-addr"), "rt_acr_worker_entry"),
                    al_sym("w"),
                    al_sym("tc"),
                    al_sym("tid_out")
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("slab_en"), int64_t{0}),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      sexp(al_sym("@l"), al_sym("tc"), int64_t{124104}),
                      int64_t{131072}
                    )
                  ),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_sched_err")),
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
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("i"), int64_t{192}))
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
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_sched_err")),
                  sexp(al_sym("ret"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("slab_en"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("etc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("mmap"),
                        int64_t{0},
                        int64_t{131072},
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
                      sexp(al_sym("<="), al_sym("etc"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("etc"), int64_t{-4096})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
                      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_sched_err")),
                      sexp(al_sym("ret"))
                    )
                  ),
                  sexp(al_sym("@s"), al_sym("tc"), int64_t{124104}, al_sym("etc"))
                )
              ),
              sexp(al_sym("@s"), al_sym("w"), int64_t{72}, al_sym("i")),
              sexp(al_sym("@s"), al_sym("w"), int64_t{184}, al_sym("sim_seed")),
              sexp(al_sym("@s"), al_sym("w"), int64_t{48}, al_sym("tc")),
              sexp(
                al_sym("@s"),
                sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
                int64_t{0},
                int64_t{1125899906842624LL}
              ),
              sexp(
                al_sym("@s"),
                sexp(al_sym("+"), al_sym("tc"), int64_t{122888}),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("@s"),
                sexp(al_sym("+"), al_sym("tc"), int64_t{122896}),
                int64_t{0},
                al_sym("w")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(
                    al_sym("call"),
                    "rt_pal_thread_spawn_tc",
                    sexp(al_sym("sym-addr"), "rt_acr_worker_entry"),
                    al_sym("w"),
                    al_sym("tc"),
                    al_sym("tid_out")
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("slab_en"), int64_t{0}),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      sexp(al_sym("@l"), al_sym("tc"), int64_t{124104}),
                      int64_t{131072}
                    )
                  ),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_sched_err")),
                  sexp(al_sym("ret"))
                )
              )
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("i"), int64_t{192}))
                ),
                sexp(
                  al_sym("map_sz"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("slab_en"), int64_t{0}),
                    int64_t{2097152},
                    int64_t{2228224}
                  )
                ),
                sexp(
                  al_sym("stk"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("mmap"),
                    int64_t{0},
                    al_sym("map_sz"),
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
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_sched_err")),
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
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), al_sym("map_sz")),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_sched_err")),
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
                      sexp(al_sym("+"), al_sym("stk"), int64_t{131072}),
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
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), al_sym("map_sz")),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
                    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_sched_err")),
                    sexp(al_sym("ret"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("slab_en"), int64_t{0}),
                  sexp(
                    al_sym("@s"),
                    al_sym("tc"),
                    int64_t{124104},
                    sexp(al_sym("+"), al_sym("stk"), int64_t{2097152})
                  )
                ),
                sexp(al_sym("@s"), al_sym("w"), int64_t{72}, al_sym("i")),
                sexp(al_sym("@s"), al_sym("w"), int64_t{184}, al_sym("sim_seed")),
                sexp(al_sym("@s"), al_sym("w"), int64_t{48}, al_sym("tc")),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
                  int64_t{0},
                  int64_t{1125899906842624LL}
                ),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("tc"), int64_t{122888}),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("tc"), int64_t{122896}),
                  int64_t{0},
                  al_sym("w")
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("tid"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_clone_thread",
                        sexp(al_sym("sym-addr"), "rt_acr_worker_entry"),
                        al_sym("w"),
                        sexp(al_sym("+"), al_sym("stk"), int64_t{2097136}),
                        al_sym("tc")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), al_sym("map_sz")),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
                      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_sched_err")),
                      sexp(al_sym("ret"))
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("j"), al_sym("nw")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("j"), int64_t{192}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("w"), int64_t{64}), int64_t{0}),
            sexp(
              al_sym("sys-void"),
              al_sym("futex"),
              sexp(al_sym("+"), al_sym("w"), int64_t{64}),
              int64_t{128},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
      )
    ),
    sexp(al_sym("@gsr"), "acr_inited", int64_t{1}),
    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk"))
  );
}

/// Assemble scheduler initialization, including joinable library workers.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_startup() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_ensure_sched",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_inited"), int64_t{0}),
        sexp(al_sym("ret"))
      ),
      sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
      sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_ok")),
      sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_err")),
      sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_down")),
      sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_normal")),
      sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_error")),
      sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_noproc")),
      sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_exit")),
      sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_kill")),
      sexp(al_sym("call"), "rt_acr_tbl_ensure"),
      sexp(al_sym("call"), "rt_acr_ensure_main"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("slk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_sched_lock"))),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("slk")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_inited"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tfd"),
              al_sym("i64"),
              sexp(al_sym("sys"), al_sym("fcntl"), int64_t{0}, int64_t{1030}, int64_t{512})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("tfd"), int64_t{0}),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("tfd"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ncpu"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_count_online_cpus")),
            sexp(
              al_sym("def_w"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("ncpu"), int64_t{0}),
                int64_t{1},
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("ncpu"), int64_t{4}),
                  int64_t{4},
                  al_sym("ncpu")
                )
              )
            ),
            sexp(al_sym("sim_seed"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_parse_sim_seed")),
            sexp(
              al_sym("nw_env"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_workers")),
                int64_t{18},
                al_sym("def_w"),
                int64_t{1},
                int64_t{256}
              )
            ),
            sexp(
              al_sym("nw"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("sim_seed"), int64_t{0}),
                int64_t{1},
                al_sym("nw_env")
              )
            ),
            sexp(
              al_sym("nur_budget"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("nw"), int64_t{8}),
                int64_t{33554432},
                sexp(al_sym("*"), al_sym("nw"), int64_t{4194304})
              )
            ),
            sexp(
              al_sym("budget"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_budget")),
                int64_t{17},
                int64_t{2000},
                int64_t{1},
                int64_t{100000000}
              )
            ),
            sexp(
              al_sym("stk_kb"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_stack_kb")),
                int64_t{19},
                int64_t{256},
                int64_t{64},
                int64_t{2048}
              )
            ),
            sexp(al_sym("mframe"), al_sym("i64"), sexp(al_sym("@gla"), "acr_max_frame")),
            sexp(
              al_sym("guard_bytes"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                sexp(
                  al_sym("+"),
                  int64_t{278528},
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("+"), al_sym("mframe"), int64_t{16383}),
                    int64_t{-16384}
                  )
                ),
                sexp(
                  al_sym("+"),
                  int64_t{266240},
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("mframe"), int64_t{4095}), int64_t{-4096})
                )
              )
            ),
            sexp(
              al_sym("stk_bytes"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("+"), sexp(al_sym("*"), al_sym("stk_kb"), int64_t{1024}), int64_t{16383}),
                    int64_t{-16384}
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("+"), sexp(al_sym("*"), al_sym("stk_kb"), int64_t{1024}), int64_t{4095}),
                    int64_t{-4096}
                  )
                ),
                al_sym("guard_bytes")
              )
            ),
            sexp(
              al_sym("max_live"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_max_live")),
                int64_t{19},
                int64_t{100000},
                int64_t{1},
                int64_t{1000000}
              )
            ),
            sexp(
              al_sym("max_mbox"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_max_mbox")),
                int64_t{19},
                int64_t{1000000},
                int64_t{1},
                int64_t{100000000}
              )
            ),
            sexp(
              al_sym("pool_cap_def"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nw"), int64_t{32}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), sexp(al_sym("shl"), al_sym("nw"), int64_t{3}), int64_t{1024}),
                  int64_t{1024},
                  sexp(al_sym("shl"), al_sym("nw"), int64_t{3})
                ),
                int64_t{256}
              )
            ),
            sexp(
              al_sym("pool_cap"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_pool_cap")),
                int64_t{19},
                al_sym("pool_cap_def"),
                int64_t{0},
                int64_t{1024}
              )
            ),
            sexp(
              al_sym("steal_env"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_work_steal")),
                int64_t{21},
                int64_t{1},
                int64_t{0},
                int64_t{1}
              )
            ),
            sexp(
              al_sym("steal_en"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("sim_seed"), int64_t{0}),
                int64_t{0},
                al_sym("steal_env")
              )
            ),
            sexp(
              al_sym("guard_pg"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_guard_pages")),
                int64_t{22},
                int64_t{0},
                int64_t{0},
                int64_t{1}
              )
            ),
            sexp(
              al_sym("slab_en"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("guard_pg"), int64_t{0}),
                int64_t{0},
                sexp(
                  al_sym("call"),
                  "rt_acr_parse_env_u64",
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_slab")),
                  int64_t{15},
                  int64_t{1},
                  int64_t{0},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("nur_kb"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_nursery_kb")),
                int64_t{21},
                int64_t{16},
                int64_t{16},
                int64_t{256}
              )
            ),
            sexp(
              al_sym("nur_bytes"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("nur_kb"), int64_t{1024}), int64_t{16383}),
                  int64_t{-16384}
                ),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("nur_kb"), int64_t{1024}), int64_t{4095}),
                  int64_t{-4096}
                )
              )
            ),
            sexp(
              al_sym("tc_cache_def"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nw"), int64_t{128}),
                sexp(al_sym("shl"), al_sym("nw"), int64_t{3}),
                int64_t{1024}
              )
            ),
            sexp(
              al_sym("tc_cache"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_tc_cache")),
                int64_t{19},
                al_sym("tc_cache_def"),
                int64_t{0},
                int64_t{1000000}
              )
            ),
            sexp(
              al_sym("msg_cap_base"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                int64_t{1024},
                int64_t{4096}
              )
            ),
            sexp(
              al_sym("msg_cap_s"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nw"), int64_t{8}),
                sexp(
                  al_sym("*"),
                  al_sym("msg_cap_base"),
                  sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("nw"), int64_t{7}), int64_t{3})
                ),
                al_sym("msg_cap_base")
              )
            ),
            sexp(
              al_sym("msg_cap_def"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("msg_cap_s"), int64_t{65536}),
                int64_t{65536},
                al_sym("msg_cap_s")
              )
            ),
            sexp(
              al_sym("msg_cap"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_msg_pool_cap")),
                int64_t{23},
                al_sym("msg_cap_def"),
                int64_t{0},
                int64_t{65536}
              )
            ),
            sexp(
              al_sym("old_cap_def"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nw"), int64_t{8}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), sexp(al_sym("shl"), al_sym("nw"), int64_t{23}), int64_t{536870912}),
                  int64_t{536870912},
                  sexp(al_sym("shl"), al_sym("nw"), int64_t{23})
                ),
                int64_t{67108864}
              )
            ),
            sexp(
              al_sym("old_cap"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_old_pool_cap")),
                int64_t{23},
                al_sym("old_cap_def"),
                int64_t{0},
                int64_t{1073741824}
              )
            ),
            sexp(
              al_sym("fsgs_env"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_fsgsbase")),
                int64_t{19},
                int64_t{1},
                int64_t{0},
                int64_t{1}
              )
            ),
            sexp(
              al_sym("use_fsgs"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("fsgs_env"), int64_t{0}),
                sexp(al_sym("call"), "rt_acr_probe_fsgsbase"),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("@gsr"), "acr_use_fsgsbase", al_sym("use_fsgs")),
          sexp(al_sym("call"), "rt_acr_pagesz"),
          sexp(al_sym("call-void"), "rt_acr_vdso_init"),
          sexp(al_sym("@gsr"), "acr_sim_seed", al_sym("sim_seed")),
          sexp(al_sym("@gs"), "acr_sim_rng", al_sym("sim_seed")),
          sexp(al_sym("@gs"), "acr_sim_started", int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("sim_seed"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fail_reattach"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_parse_env_u64",
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_sim_tc_oom")),
                    int64_t{21},
                    int64_t{0},
                    int64_t{0},
                    int64_t{1}
                  )
                )
              ),
              sexp(al_sym("@gs"), "acr_sim_tc_oom", al_sym("fail_reattach"))
            )
          ),
          sexp(al_sym("@gsr"), "acr_slab_enabled", al_sym("slab_en")),
          sexp(al_sym("@gsr"), "acr_nursery_bytes", al_sym("nur_bytes")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("raw_nur"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_parse_env_u64",
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_nursery_max")),
                  int64_t{22},
                  int64_t{-1},
                  int64_t{0},
                  int64_t{262144}
                )
              ),
              sexp(
                al_sym("max_nur"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("raw_nur"), int64_t{0}),
                  int64_t{262144},
                  al_sym("raw_nur")
                )
              ),
              sexp(al_sym("main_nur"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
              sexp(
                al_sym("cap"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("main_nur"), int64_t{0}),
                    sexp(al_sym("<"), al_sym("main_nur"), al_sym("max_nur"))
                  ),
                  al_sym("main_nur"),
                  al_sym("max_nur")
                )
              ),
              sexp(
                al_sym("aligned"),
                al_sym("i64"),
                sexp(al_sym("and"), al_sym("cap"), int64_t{-16384})
              )
            ),
            sexp(
              al_sym("@gsr"),
              "acr_nursery_max",
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("slab_en"), int64_t{0}),
                int64_t{0},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("raw_nur"), int64_t{0}),
                  sexp(al_sym("-"), int64_t{0}, al_sym("aligned")),
                  al_sym("aligned")
                )
              )
            )
          ),
          sexp(al_sym("@gsr"), "acr_tc_cache", al_sym("tc_cache")),
          sexp(al_sym("@gsr"), "acr_tc_eff_cap", al_sym("tc_cache")),
          sexp(al_sym("@gsr"), "acr_msg_cap", sexp(al_sym("+"), al_sym("msg_cap"), int64_t{1})),
          sexp(
            al_sym("@gsr"),
            "acr_old_pool_cap",
            sexp(al_sym("+"), al_sym("old_cap"), int64_t{1})
          ),
          sexp(al_sym("@gsr"), "acr_nur_pool_cap", int64_t{0}),
          sexp(al_sym("@gsr"), "acr_pool_cap", al_sym("pool_cap")),
          sexp(al_sym("@gsr"), "acr_steal_enabled", al_sym("steal_en")),
          sexp(al_sym("@gsr"), "acr_nworkers", al_sym("nw")),
          sexp(al_sym("@gsr"), "acr_nur_budget", al_sym("nur_budget")),
          sexp(al_sym("@gsr"), "acr_slice_budget", al_sym("budget")),
          sexp(al_sym("@gsr"), "acr_stack_bytes", al_sym("stk_bytes")),
          sexp(al_sym("@gsr"), "acr_guard_bytes", al_sym("guard_bytes")),
          sexp(al_sym("@gsr"), "acr_max_live", al_sym("max_live")),
          sexp(al_sym("@gsr"), "acr_max_mbox", al_sym("max_mbox")),
          al_unquote(xa_acr_rt_sched_startup_workers())
        )
      )
    )
  ));
}

/// Emit heap reclamation and actor exception handling.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_actor_catch() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_reclaim_heap_keep_rb",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_w2p_pool_reset_scratch"),
      sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632}), int64_t{0}),
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
            sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
            sexp(al_sym("alt_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
            sexp(al_sym("alt_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end"))),
            sexp(al_sym("rb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf"))),
            sexp(al_sym("rc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-cap"))),
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start")))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("os_split"),
                al_sym("i64"),
                sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{184}), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("os_split"), int64_t{0}),
              sexp(
                al_sym("@s"),
                sexp(al_sym("+"), al_sym("tc"), int64_t{184}),
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("os_split"), int64_t{0}),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  al_sym("os"),
                  sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_old_free",
                  al_sym("os"),
                  sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
                  int64_t{-1}
                )
              )
            )
          ),
          sexp(al_sym("tc-store"), al_sym("old-start"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("old-end"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("old-bump"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
              sexp(al_sym("!="), al_sym("alt_s"), al_sym("os")),
              sexp(al_sym("!="), al_sym("alt_s"), al_sym("ns")),
              sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              al_sym("alt_s"),
              sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
            )
          ),
          sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
              sexp(al_sym("!="), al_sym("rc"), int64_t{512})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  al_sym("rb"),
                  sexp(al_sym("shl"), al_sym("rc"), int64_t{3})
                )
              ),
              sexp(al_sym("tc-store"), al_sym("remset-buf"), int64_t{0}),
              sexp(al_sym("tc-store"), al_sym("remset-cap"), int64_t{0})
            )
          ),
          sexp(al_sym("tc-store"), al_sym("semi-size"), sexp(al_sym("@gla"), "acr_nursery_bytes"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_actor_catch",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("sv"),
            al_sym("i64"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{122920}), int64_t{0})
          )
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122904}),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{122904}), int64_t{0}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{63392}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{504}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632}), int64_t{0}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{125}),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sv"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_write_cstr",
              int64_t{2},
              sexp(al_sym("data"), "acr_d_err_pfx")
            ),
            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("msg")),
            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "acr_d_nl")),
            sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{344}),
          int64_t{0},
          sexp(al_sym("@l"), al_sym("sv"), int64_t{0})
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{352}),
          int64_t{0},
          sexp(al_sym("@l"), al_sym("sv"), int64_t{8})
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{360}),
          int64_t{0},
          sexp(al_sym("@l"), al_sym("sv"), int64_t{16})
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{376}),
          int64_t{0},
          sexp(al_sym("@l"), al_sym("sv"), int64_t{24})
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{384}),
          int64_t{0},
          sexp(al_sym("@l"), al_sym("sv"), int64_t{32})
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{392}),
          int64_t{0},
          sexp(al_sym("@l"), al_sym("sv"), int64_t{40})
        ),
        sexp(al_sym("call-void"), "rt_sb_unlock_locks", al_sym("msg")),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("node"),
                al_sym("i64"),
                sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{400}), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("node"), int64_t{0}),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("@s"),
              sexp(al_sym("+"), al_sym("tc"), int64_t{400}),
              int64_t{0},
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("node"), int64_t{33554424}), int64_t{0})
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("node"), int64_t{33554432})
          )
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{280}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{288}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{296}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{304}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{480}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{488}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("sblim"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sb-stack-limit")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("sblim"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("tc-store"), al_sym("sb-stack-limit"), int64_t{0}),
              sexp(
                al_sym("sys-void"),
                al_sym("munmap"),
                sexp(al_sym("-"), al_sym("sblim"), int64_t{131072}),
                int64_t{16777216}
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_reclaim_heap_keep_rb", al_sym("tc")),
        sexp(al_sym("hp-set"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
        sexp(al_sym("hl-set"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc"), int64_t{122904}),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_acr_actor_finish", int64_t{1}),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Emit green-actor entry and apply-list dispatch.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_actor_start() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_apply_list_entry",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc0"), int64_t{122888}), int64_t{0})
          ),
          sexp(al_sym("sv"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
          sexp(
            al_sym("ab"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(al_sym("sw0"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{224})),
          sexp(al_sym("sw1"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{232}))
        ),
        sexp(al_sym("@s"), al_sym("act"), int64_t{232}, int64_t{0}),
        sexp(al_sym("@sr"), al_sym("act"), int64_t{224}, int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{0},
          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc0"), int64_t{344}), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{8},
          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc0"), int64_t{352}), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{16},
          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc0"), int64_t{360}), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{24},
          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc0"), int64_t{376}), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{32},
          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc0"), int64_t{384}), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{40},
          sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc0"), int64_t{392}), int64_t{0})
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc0"), int64_t{122920}),
          int64_t{0},
          sexp(al_sym("ptr->i64"), al_sym("sv"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{192}), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("kmsg"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{112}))),
            sexp(
              al_sym("store"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{104},
              sexp(nullptr)
            ),
            sexp(al_sym("@sr"), al_sym("act"), int64_t{112}, int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_sarg_free", al_sym("kmsg")),
            sexp(al_sym("call-void"), "rt_acr_actor_finish", int64_t{1})
          )
        ),
        sexp(
          al_sym("@s"),
          sexp(al_sym("+"), al_sym("tc0"), int64_t{63392}),
          int64_t{0},
          sexp(al_sym("sym-addr"), "rt_acr_actor_catch")
        ),
        sexp(al_sym("tc-store"), al_sym("sandbox"), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("fn"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{104}
              )
            ),
            sexp(al_sym("amsg"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{112}))
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{104},
            sexp(nullptr)
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("args"), al_sym("val"), sexp(nullptr))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("amsg"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("amsg"), int64_t{15}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("w0"), al_sym("i64"), al_sym("sw0")),
                    sexp(al_sym("w1"), al_sym("i64"), al_sym("sw1")),
                    sexp(al_sym("argc"), al_sym("i64"), sexp(al_sym("and"), al_sym("amsg"), int64_t{3})),
                    sexp(al_sym("v0"), al_sym("val"), sexp(nullptr))
                  ),
                  sexp(al_sym("@sr"), al_sym("act"), int64_t{112}, int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("amsg"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16}))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("p0"), int64_t{0}),
                        sexp(al_sym("call-void"), "rt_gc_oom"),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("@s"), al_sym("p0"), int64_t{0}, int64_t{4168}),
                          sexp(al_sym("@s"), al_sym("p0"), int64_t{8}, al_sym("w0")),
                          sexp(
                            al_sym("set!"),
                            al_sym("v0"),
                            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p0"), int64_t{5}))
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("v0"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("w0"), int64_t{6}),
                        sexp(al_sym("true")),
                        sexp(al_sym("i64->val"), al_sym("w0"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("v1"), al_sym("val"), sexp(nullptr)),
                      sexp(
                        al_sym("n"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("argc"), int64_t{1}),
                          int64_t{1},
                          int64_t{2}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("n"), int64_t{2}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("amsg"), int64_t{8}), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(sexp(al_sym("p1"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16}))),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("p1"), int64_t{0}),
                            sexp(al_sym("call-void"), "rt_gc_oom"),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("@s"), al_sym("p1"), int64_t{0}, int64_t{4168}),
                              sexp(al_sym("@s"), al_sym("p1"), int64_t{8}, al_sym("w1")),
                              sexp(
                                al_sym("set!"),
                                al_sym("v1"),
                                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p1"), int64_t{5}))
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("v1"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("w1"), int64_t{6}),
                            sexp(al_sym("true")),
                            sexp(al_sym("i64->val"), al_sym("w1"))
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fn")), int64_t{7}),
                          int64_t{4}
                        ),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("@l"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fn")), int64_t{4}),
                            int64_t{16}
                          ),
                          al_sym("n")
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("ab")),
                          int64_t{0},
                          al_sym("v0")
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("ab")),
                          int64_t{8},
                          al_sym("v1")
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("_r"),
                              al_sym("val"),
                              sexp(al_sym("call-rt"), "rt_call_clo", al_sym("fn"), al_sym("n"), al_sym("ab"))
                            )
                          ),
                          sexp(al_sym("ret"), sexp(nullptr))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("n"), int64_t{1}),
                      sexp(
                        al_sym("set!"),
                        al_sym("args"),
                        sexp(al_sym("call"), "rt_b_cons", al_sym("v0"), sexp(nullptr))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("tail1"),
                            al_sym("val"),
                            sexp(al_sym("call"), "rt_b_cons", al_sym("v1"), sexp(nullptr))
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("args"),
                          sexp(al_sym("call"), "rt_b_cons", al_sym("v0"), al_sym("tail1"))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("dec"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
                  sexp(al_sym("call"), "rt_wire_decode", al_sym("amsg")),
                  sexp(al_sym("@sr"), al_sym("act"), int64_t{112}, int64_t{0}),
                  sexp(al_sym("call-void"), "rt_acr_sarg_free", al_sym("amsg")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("args"), al_sym("dec"))
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("_ign"),
                  al_sym("val"),
                  sexp(al_sym("call-rt"), "rt_apply_list", al_sym("fn"), al_sym("args"))
                )
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_actor_entry",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_acr_finish_handoff"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("_res"), al_sym("val"), sexp(al_sym("call"), "rt_acr_apply_list_entry"))),
        sexp(al_sym("call-void"), "rt_acr_actor_finish", int64_t{0}),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Emit actor termination and deferred preemption.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_actor_exit() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_actor_finish",
      sexp(sexp(al_sym("err_in"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc1"), int64_t{122888}), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("is_err"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("err_in"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("act"), int64_t{192}), int64_t{2})
                ),
                int64_t{0},
                int64_t{1}
              )
            ),
            sexp(al_sym("pbatch"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{232}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("pbatch"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("@sr"), al_sym("act"), int64_t{224}, int64_t{0}),
              sexp(al_sym("@s"), al_sym("act"), int64_t{232}, int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pbatch"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_mlane_free_list",
                  sexp(al_sym("-"), al_sym("pbatch"), int64_t{1})
                ),
                sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("pbatch"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc1"), int64_t{63392}), int64_t{0}),
              int64_t{0}
            ),
            sexp(
              al_sym("@s"),
              sexp(al_sym("+"), al_sym("tc1"), int64_t{63392}),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("@s"),
            sexp(al_sym("+"), al_sym("tc1"), int64_t{122920}),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("@s"),
            sexp(al_sym("+"), al_sym("tc1"), int64_t{122904}),
            int64_t{0},
            int64_t{1}
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("node"),
                  al_sym("i64"),
                  sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc1"), int64_t{400}), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("node"), int64_t{0}),
                sexp(al_sym("break"))
              ),
              sexp(
                al_sym("@s"),
                sexp(al_sym("+"), al_sym("tc1"), int64_t{400}),
                int64_t{0},
                sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("node"), int64_t{33554424}), int64_t{0})
              ),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("node"), int64_t{33554432})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sblim"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sb-stack-limit")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("sblim"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("tc-store"), al_sym("sb-stack-limit"), int64_t{0}),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  sexp(al_sym("-"), al_sym("sblim"), int64_t{131072}),
                  int64_t{16777216}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69648}), int64_t{0}),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_w2p_sbin_release_all", int64_t{1}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69704}), int64_t{0}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("tc1"), int64_t{69704}),
                  int64_t{0},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69712}), int64_t{0}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("tc1"), int64_t{69712}),
                  int64_t{0},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69720}), int64_t{0}),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc1"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc1")),
              sexp(al_sym("call-void"), "rt_w1s_fut_weak_unmap_tab", al_sym("tc1"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("nsz"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
              sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
              sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
              sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
              sexp(al_sym("alt_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
              sexp(al_sym("alt_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end"))),
              sexp(al_sym("rb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf"))),
              sexp(al_sym("rc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-cap")))
            ),
            sexp(al_sym("hp-set"), int64_t{0}),
            sexp(al_sym("hl-set"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("nursery-start"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("nursery-end"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("nursery-size"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("old-start"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("old-end"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("old-bump"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("remset-buf"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("remset-cap"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("base_nsz"), al_sym("i64"), sexp(al_sym("@gla"), "acr_nursery_bytes")),
                sexp(al_sym("stk1"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{40})),
                sexp(al_sym("ssz1"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{48})),
                sexp(
                  al_sym("slab1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("stk1"), int64_t{0}),
                      sexp(al_sym("!="), sexp(al_sym("@gla"), "acr_slab_enabled"), int64_t{0})
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("cns"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("slab1"), int64_t{0}),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("stk1"), al_sym("ssz1")), int64_t{3456}),
                    sexp(al_sym("+"), al_sym("tc1"), int64_t{123008})
                  )
                ),
                sexp(
                  al_sym("keep_ns"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ns"), al_sym("cns")),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("keep_rb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("rb"), sexp(al_sym("+"), al_sym("cns"), al_sym("base_nsz"))),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("keep_ns"), int64_t{0}),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("tc1"), int64_t{122968}),
                  int64_t{0},
                  al_sym("ns")
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("@s"),
                    sexp(al_sym("+"), al_sym("tc1"), int64_t{122968}),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                      sexp(al_sym(">"), al_sym("nsz"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("slab1"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_acr_nur_free", al_sym("ns"), al_sym("nsz")),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_grown")),
                          int64_t{0},
                          sexp(al_sym("-"), int64_t{0}, al_sym("nsz"))
                        )
                      ),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ns"), al_sym("nsz"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("keep_rb"), int64_t{0}),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("tc1"), int64_t{122976}),
                  int64_t{0},
                  al_sym("rb")
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("@s"),
                    sexp(al_sym("+"), al_sym("tc1"), int64_t{122976}),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
                      sexp(al_sym(">"), al_sym("rc"), int64_t{0})
                    ),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      al_sym("rb"),
                      sexp(al_sym("shl"), al_sym("rc"), int64_t{3})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("os_split"),
                  al_sym("i64"),
                  sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc1"), int64_t{184}), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("os_split"), int64_t{0}),
                sexp(
                  al_sym("@s"),
                  sexp(al_sym("+"), al_sym("tc1"), int64_t{184}),
                  int64_t{0},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("os_split"), int64_t{0}),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("os"),
                    sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_old_free",
                    al_sym("os"),
                    sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("ob"), al_sym("os")),
                      sexp(al_sym("-"), al_sym("ob"), al_sym("os")),
                      sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
                sexp(al_sym("!="), al_sym("alt_s"), al_sym("os")),
                sexp(al_sym("!="), al_sym("alt_s"), al_sym("ns")),
                sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("munmap"),
                al_sym("alt_s"),
                sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{192}), int64_t{2})
            ),
            sexp(al_sym("set!"), al_sym("is_err"), int64_t{1})
          ),
          sexp(
            al_sym("@s"),
            sexp(al_sym("+"), al_sym("tc1"), int64_t{122928}),
            int64_t{0},
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
              int64_t{3},
              int64_t{4}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("w1"),
                al_sym("i64"),
                sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc1"), int64_t{122896}), int64_t{0})
              ),
              sexp(al_sym("sched_rsp"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w1"), int64_t{40})),
              sexp(al_sym("sched_tc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w1"), int64_t{48}))
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_ctx_switch",
              sexp(al_sym("+"), al_sym("act"), int64_t{24}),
              al_sym("sched_rsp"),
              al_sym("sched_tc")
            )
          ),
          sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{124}),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_poll_slow",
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
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888}), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("act"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("@s"),
              sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
              int64_t{0},
              int64_t{1125899906842624LL}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{122904}), int64_t{0}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("@s"),
              sexp(al_sym("+"), al_sym("tc"), int64_t{122912}),
              int64_t{0},
              int64_t{1}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("act"), int64_t{192}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_killed")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{122896}), int64_t{0})
            ),
            sexp(al_sym("sched_rsp"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{40})),
            sexp(al_sym("sched_tc"), al_sym("i64"), sexp(al_sym("@l"), al_sym("w"), int64_t{48}))
          ),
          sexp(
            al_sym("@s"),
            sexp(al_sym("+"), al_sym("tc"), int64_t{122912}),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("@s"),
            sexp(al_sym("+"), al_sym("tc"), int64_t{122928}),
            int64_t{0},
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_ctx_switch",
            sexp(al_sym("+"), al_sym("act"), int64_t{24}),
            al_sym("sched_rsp"),
            al_sym("sched_tc")
          ),
          sexp(al_sym("call-void"), "rt_acr_finish_handoff"),
          sexp(al_sym("ret"))
        )
      )
    )
  );
}

/// Emit Linux ELF64 vDSO auxv reader and symbol resolver.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_vdso_elf() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_auxv_ehdr",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("android"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("afd"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("openat"),
                  int64_t{-100},
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_auxv_path")),
                  int64_t{524288},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("afd"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("ent"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
                sexp(al_sym("got"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("ehdr"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("got"), int64_t{16}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nr"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("read"),
                        al_sym("afd"),
                        sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("ent")), al_sym("got")),
                        sexp(al_sym("-"), int64_t{16}, al_sym("got"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("nr"), int64_t{-4}),
                    sexp(al_sym("continue"))
                  ),
                  sexp(al_sym("if"), sexp(al_sym("<="), al_sym("nr"), int64_t{0}), sexp(al_sym("break"))),
                  sexp(al_sym("set!"), al_sym("got"), sexp(al_sym("+"), al_sym("got"), al_sym("nr"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("got"), int64_t{16}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("at"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("at"), int64_t{33}),
                        sexp(
                          al_sym("set!"),
                          al_sym("ehdr"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("!="), al_sym("at"), int64_t{0}),
                          sexp(al_sym("!="), al_sym("at"), int64_t{33})
                        ),
                        sexp(al_sym("set!"), al_sym("got"), int64_t{0})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("afd")),
              sexp(al_sym("ret"), al_sym("ehdr"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_vdso_cstr_eq",
      sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{64}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ca"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("a")), al_sym("i"))
                )
              ),
              sexp(
                al_sym("cb"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("b")), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ca"), al_sym("cb")),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ca"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_vdso_gnu_nsyms",
      sexp(sexp(al_sym("gh"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("gp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("gh"))),
          sexp(
            al_sym("nb"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("gp"), int64_t{0})
              ),
              int64_t{4294967295LL}
            )
          ),
          sexp(
            al_sym("symoff"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("gp"), int64_t{4})
              ),
              int64_t{4294967295LL}
            )
          ),
          sexp(
            al_sym("bsz"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("gp"), int64_t{8})
              ),
              int64_t{4294967295LL}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("nb"), int64_t{0}),
            sexp(al_sym(">"), al_sym("nb"), int64_t{4096}),
            sexp(al_sym(">"), al_sym("bsz"), int64_t{4096})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("buckets"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("gh"), int64_t{16}),
                sexp(al_sym("shl"), al_sym("bsz"), int64_t{3})
              )
            ),
            sexp(al_sym("max_s"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("nb")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("buckets")),
                        sexp(al_sym("shl"), al_sym("i"), int64_t{2})
                      )
                    ),
                    int64_t{4294967295LL}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("b"), al_sym("max_s")),
                sexp(al_sym("set!"), al_sym("max_s"), al_sym("b"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("max_s"), al_sym("symoff")),
            sexp(al_sym("ret"), al_sym("symoff"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("chains"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("buckets"), sexp(al_sym("shl"), al_sym("nb"), int64_t{2}))
              ),
              sexp(al_sym("cur"), al_sym("i64"), al_sym("max_s")),
              sexp(al_sym("guard"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("guard"), int64_t{1024}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cv"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("chains")),
                          sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("cur"), al_sym("symoff")), int64_t{2})
                        )
                      ),
                      int64_t{4294967295LL}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cv"), int64_t{1}), int64_t{0}),
                  sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{1})),
                sexp(al_sym("set!"), al_sym("guard"), sexp(al_sym("+"), al_sym("guard"), int64_t{1}))
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_vdso_lookup",
      sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("target"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("base"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{0})
              ),
              int64_t{4294967295LL}
            ),
            int64_t{1179403647}
          ),
          sexp(al_sym("ret"), int64_t{0})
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
                sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), int64_t{4})
              ),
              int64_t{2}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), int64_t{5})
              ),
              int64_t{1}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("phoff"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{32})
            ),
            sexp(
              al_sym("phent"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{54})
                ),
                int64_t{65535}
              )
            ),
            sexp(
              al_sym("phnum"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{56})
                ),
                int64_t{65535}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("phoff"), int64_t{0}),
              sexp(al_sym("<"), al_sym("phent"), int64_t{56}),
              sexp(al_sym("=="), al_sym("phnum"), int64_t{0}),
              sexp(al_sym(">"), al_sym("phnum"), int64_t{64})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("load_bias"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("has_load"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("dyn_va"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("has_dyn"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("phnum")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ph"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), al_sym("base"), al_sym("phoff")),
                        sexp(al_sym("*"), al_sym("i"), al_sym("phent"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("pt"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), al_sym("ph"), int64_t{0})
                      ),
                      int64_t{4294967295LL}
                    )
                  ),
                  sexp(
                    al_sym("po"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("ph"), int64_t{8})
                  ),
                  sexp(
                    al_sym("pva"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("ph"), int64_t{16})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("pt"), int64_t{1}),
                    sexp(al_sym("=="), al_sym("has_load"), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("load_bias"),
                      sexp(al_sym("-"), sexp(al_sym("+"), al_sym("base"), al_sym("po")), al_sym("pva"))
                    ),
                    sexp(al_sym("set!"), al_sym("has_load"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("pt"), int64_t{2}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("dyn_va"), al_sym("pva")),
                    sexp(al_sym("set!"), al_sym("has_dyn"), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("has_load"), int64_t{0}),
                sexp(al_sym("=="), al_sym("has_dyn"), int64_t{0})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("dyn"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("load_bias"), al_sym("dyn_va"))
                ),
                sexp(al_sym("strtab"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("symtab"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("sysv_h"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("gnu_h"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("di"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("di"), int64_t{256}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("tag"),
                      al_sym("i64"),
                      sexp(
                        al_sym("@l"),
                        sexp(al_sym("+"), al_sym("dyn"), sexp(al_sym("shl"), al_sym("di"), int64_t{4})),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("dv"),
                      al_sym("i64"),
                      sexp(
                        al_sym("@l"),
                        sexp(al_sym("+"), al_sym("dyn"), sexp(al_sym("shl"), al_sym("di"), int64_t{4})),
                        int64_t{8}
                      )
                    )
                  ),
                  sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tag"), int64_t{0}), sexp(al_sym("break"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tag"), int64_t{5}),
                    sexp(
                      al_sym("set!"),
                      al_sym("strtab"),
                      sexp(al_sym("+"), al_sym("load_bias"), al_sym("dv"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tag"), int64_t{6}),
                    sexp(
                      al_sym("set!"),
                      al_sym("symtab"),
                      sexp(al_sym("+"), al_sym("load_bias"), al_sym("dv"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tag"), int64_t{4}),
                    sexp(
                      al_sym("set!"),
                      al_sym("sysv_h"),
                      sexp(al_sym("+"), al_sym("load_bias"), al_sym("dv"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tag"), int64_t{1879047925}),
                    sexp(
                      al_sym("set!"),
                      al_sym("gnu_h"),
                      sexp(al_sym("+"), al_sym("load_bias"), al_sym("dv"))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("di"), sexp(al_sym("+"), al_sym("di"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("strtab"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("symtab"), int64_t{0})
                ),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nsyms"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("sysv_h"), int64_t{0}),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("sysv_h")),
                            int64_t{4}
                          )
                        ),
                        int64_t{4294967295LL}
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("gnu_h"), int64_t{0}),
                        sexp(al_sym("call"), "rt_acr_vdso_gnu_nsyms", al_sym("gnu_h")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(al_sym("si"), al_sym("i64"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<="), al_sym("nsyms"), int64_t{1}),
                    sexp(al_sym(">"), al_sym("nsyms"), int64_t{1024})
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("si"), al_sym("nsyms")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("sp"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("symtab"), sexp(al_sym("*"), al_sym("si"), int64_t{24}))
                        )
                      ),
                      sexp(
                        al_sym("sname"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i32"), al_sym("sp"), int64_t{0})
                          ),
                          int64_t{4294967295LL}
                        )
                      ),
                      sexp(
                        al_sym("sinfo"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), int64_t{4})
                        )
                      ),
                      sexp(
                        al_sym("shndx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i16"), al_sym("sp"), int64_t{6})
                          ),
                          int64_t{65535}
                        )
                      ),
                      sexp(
                        al_sym("sval"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                      ),
                      sexp(al_sym("stype"), al_sym("i64"), sexp(al_sym("and"), al_sym("sinfo"), int64_t{15}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("shndx"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("sval"), int64_t{0}),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("stype"), int64_t{2}),
                          sexp(al_sym("=="), al_sym("stype"), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("call"),
                            "rt_acr_vdso_cstr_eq",
                            sexp(al_sym("+"), al_sym("strtab"), al_sym("sname")),
                            al_sym("target")
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("load_bias"), al_sym("sval")))
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          )
        )
      )
    )
  );
}

/// Emit Linux vDSO clock_gettime initialization and fast monotonic nanosecond reader.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_vdso_clock() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_vdso_init",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"))),
        sexp(al_sym("android"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_no_vdso")),
                int64_t{18},
                int64_t{0},
                int64_t{0},
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ehdr"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_auxv_ehdr"))),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ehdr"), int64_t{0}), sexp(al_sym("ret"))),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("tname"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_vdso_sym_a64")),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_vdso_sym_x64"))
                  )
                ),
                sexp(
                  al_sym("fn"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_acr_vdso_lookup", al_sym("ehdr"), al_sym("tname"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("fn"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("clo"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_vdso_clock_clo"))),
                  sexp(al_sym("@s"), al_sym("clo"), int64_t{0}, int64_t{8224}),
                  sexp(al_sym("@s"), al_sym("clo"), int64_t{16}, int64_t{2}),
                  sexp(al_sym("@s"), al_sym("clo"), int64_t{24}, int64_t{0}),
                  sexp(al_sym("@sr"), al_sym("clo"), int64_t{8}, al_sym("fn")),
                  sexp(al_sym("@gsr"), "acr_vdso_clock_fn", al_sym("fn"))
                )
              )
            )
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_now_ns",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("tailcall"), "rt_w1s_now_ns")),
        sexp(al_sym("android"), sexp(al_sym("tailcall"), "rt_w1s_now_ns")),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("fn"), al_sym("i64"), sexp(al_sym("@gla"), "acr_vdso_clock_fn"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("fn"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ts_i"),
                    al_sym("i64"),
                    sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
                  ),
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("call-clo"),
                        sexp(
                          al_sym("i64->val"),
                          sexp(al_sym("or"), sexp(al_sym("sym-addr"), "acr_vdso_clock_clo"), int64_t{4})
                        ),
                        sexp(al_sym("i64->val"), int64_t{1}),
                        sexp(al_sym("i64->val"), al_sym("ts_i"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("rc"), int64_t{4294967295LL}), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), sexp(al_sym("@l"), al_sym("ts_i"), int64_t{0}), int64_t{1000000000}),
                      sexp(al_sym("@l"), al_sym("ts_i"), int64_t{8})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1s_now_ns")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_time_ns",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("now"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("now"), int64_t{3}), int64_t{3}),
            al_sym("now")
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("now"), int64_t{3}))
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("call-rt"), "rt_u64_to_val", al_sym("now")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_wall_sec",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ts_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              )
            ),
            sexp(al_sym("@s"), al_sym("ts_i"), int64_t{0}, int64_t{0}),
            sexp(al_sym("@s"), al_sym("ts_i"), int64_t{8}, int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("sys"), al_sym("clock_gettime"), int64_t{0}, al_sym("ts_i")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(al_sym("ret"), sexp(al_sym("@l"), al_sym("ts_i"), int64_t{0}))
          )
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ts_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              )
            ),
            sexp(al_sym("@s"), al_sym("ts_i"), int64_t{0}, int64_t{0}),
            sexp(al_sym("@s"), al_sym("ts_i"), int64_t{8}, int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("sys"), al_sym("clock_gettime"), int64_t{0}, al_sym("ts_i")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(al_sym("ret"), sexp(al_sym("@l"), al_sym("ts_i"), int64_t{0}))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("fn"), al_sym("i64"), sexp(al_sym("@gla"), "acr_vdso_clock_fn")),
              sexp(
                al_sym("ts_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              )
            ),
            sexp(al_sym("@s"), al_sym("ts_i"), int64_t{0}, int64_t{0}),
            sexp(al_sym("@s"), al_sym("ts_i"), int64_t{8}, int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("fn"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("call-clo"),
                        sexp(
                          al_sym("i64->val"),
                          sexp(al_sym("or"), sexp(al_sym("sym-addr"), "acr_vdso_clock_clo"), int64_t{4})
                        ),
                        sexp(al_sym("i64->val"), int64_t{0}),
                        sexp(al_sym("i64->val"), al_sym("ts_i"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("rc"), int64_t{4294967295LL}), int64_t{0}),
                  sexp(al_sym("ret"), sexp(al_sym("@l"), al_sym("ts_i"), int64_t{0}))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("sys"), al_sym("clock_gettime"), int64_t{0}, al_sym("ts_i")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(al_sym("ret"), sexp(al_sym("@l"), al_sym("ts_i"), int64_t{0}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_wall_seconds",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sec"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_wall_sec"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("sec"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("sec"), int64_t{3}), int64_t{3}),
              al_sym("sec")
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("sec"), int64_t{3}))
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
      )
    )
  );
}

/// Emit the GC-free restore of a stack-detached actor's pid/pair-only parked heap (a copy plus a linear root rebase).
// local
[[nodiscard]] AlVal xa_acr_rt_sched_park_direct() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_rebase_range",
      sexp(
        sexp(al_sym("s"), al_sym("i64")),
        sexp(al_sym("e"), al_sym("i64")),
        sexp(al_sym("hb"), al_sym("i64")),
        sexp(al_sym("hlen"), al_sym("i64")),
        sexp(al_sym("delta"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("p"), al_sym("i64"), al_sym("s"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("p"), al_sym("e")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("@l"), al_sym("p"), int64_t{0}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("v"), al_sym("hb")), al_sym("hlen")),
                sexp(
                  al_sym("u<"),
                  sexp(al_sym("-"), sexp(al_sym("and"), al_sym("v"), int64_t{7}), int64_t{1}),
                  int64_t{6}
                )
              ),
              sexp(
                al_sym("@s"),
                al_sym("p"),
                int64_t{0},
                sexp(al_sym("+"), al_sym("v"), al_sym("delta"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_count_range",
      sexp(
        sexp(al_sym("s"), al_sym("i64")),
        sexp(al_sym("e"), al_sym("i64")),
        sexp(al_sym("hb"), al_sym("i64")),
        sexp(al_sym("hlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), al_sym("s")),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("p"), al_sym("e")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("@l"), al_sym("p"), int64_t{0}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("v"), al_sym("hb")), al_sym("hlen")),
                sexp(
                  al_sym("u<"),
                  sexp(al_sym("-"), sexp(al_sym("and"), al_sym("v"), int64_t{7}), int64_t{1}),
                  int64_t{6}
                )
              ),
              sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
            )
          ),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8}))
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_rebase_pairs",
      sexp(
        sexp(al_sym("q"), al_sym("i64")),
        sexp(al_sym("e"), al_sym("i64")),
        sexp(al_sym("hb"), al_sym("i64")),
        sexp(al_sym("hlen"), al_sym("i64")),
        sexp(al_sym("delta"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("q"), al_sym("e")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("@l"), al_sym("q"), int64_t{0}), int64_t{6152}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("@l"), al_sym("q"), int64_t{8})),
              sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("@l"), al_sym("q"), int64_t{16}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("a"), al_sym("hb")), al_sym("hlen")),
                sexp(
                  al_sym("u<"),
                  sexp(al_sym("-"), sexp(al_sym("and"), al_sym("a"), int64_t{7}), int64_t{1}),
                  int64_t{6}
                )
              ),
              sexp(
                al_sym("@s"),
                al_sym("q"),
                int64_t{8},
                sexp(al_sym("+"), al_sym("a"), al_sym("delta"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("d"), al_sym("hb")), al_sym("hlen")),
                sexp(
                  al_sym("u<"),
                  sexp(al_sym("-"), sexp(al_sym("and"), al_sym("d"), int64_t{7}), int64_t{1}),
                  int64_t{6}
                )
              ),
              sexp(
                al_sym("@s"),
                al_sym("q"),
                int64_t{16},
                sexp(al_sym("+"), al_sym("d"), al_sym("delta"))
              )
            ),
            sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{24}))
          ),
          sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{16}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_park_heap_direct",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("blk"), al_sym("i64")),
        sexp(al_sym("srsp"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("hlen"), al_sym("i64"), sexp(al_sym("@l"), al_sym("blk"), int64_t{16})),
          sexp(al_sym("hb"), al_sym("i64"), sexp(al_sym("+"), al_sym("blk"), int64_t{64})),
          sexp(al_sym("pairs"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("hlen"), int64_t{0}),
            sexp(al_sym(">"), al_sym("hlen"), int64_t{1024}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hlen"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("p"), al_sym("i64"), al_sym("hb"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("p"), sexp(al_sym("+"), al_sym("hb"), al_sym("hlen"))),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("@l"), al_sym("p"), int64_t{0}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("h"), int64_t{4168}),
                sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("h"), int64_t{6152}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{24})),
                    sexp(al_sym("set!"), al_sym("pairs"), int64_t{1})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("@gl"), "acr_wake_stats"), int64_t{1}),
                      sexp(al_sym("call-void"), "rt_acr_wake_stat_fb")
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("p"), sexp(al_sym("+"), al_sym("hb"), al_sym("hlen"))),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{40}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{64}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{72}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{96}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{104}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{112}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{128}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{200}),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{272}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{280}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{320}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{400}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{480}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{65496}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{69648}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{69720}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{70056}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{73696}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{73704}),
                int64_t{0}
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("ns")),
          sexp(al_sym("i64->ptr"), al_sym("hb")),
          al_sym("hlen")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("delta"), al_sym("i64"), sexp(al_sym("-"), al_sym("ns"), al_sym("hb"))),
            sexp(
              al_sym("x64"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("rs"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("srsp"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
                  int64_t{0},
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("fp"),
              al_sym("i64"),
              sexp(
                al_sym("@l"),
                sexp(
                  al_sym("+"),
                  al_sym("srsp"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
                    int64_t{40},
                    int64_t{0}
                  )
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("@gl"), "acr_wake_stats"), int64_t{1}),
            sexp(
              al_sym("call-void"),
              "rt_acr_wake_stat_ok",
              al_sym("tc"),
              al_sym("srsp"),
              al_sym("hb"),
              al_sym("hlen"),
              al_sym("pairs")
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_rebase_range",
            al_sym("rs"),
            sexp(
              al_sym("+"),
              al_sym("rs"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
                int64_t{16},
                int64_t{32}
              )
            ),
            al_sym("hb"),
            al_sym("hlen"),
            al_sym("delta")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_acr_rebase_range",
              sexp(al_sym("+"), al_sym("srsp"), int64_t{32}),
              sexp(al_sym("+"), al_sym("srsp"), int64_t{40}),
              al_sym("hb"),
              al_sym("hlen"),
              al_sym("delta")
            )
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("fp"), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("fp"), int64_t{7}), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("@l"), sexp(al_sym("-"), al_sym("fp"), int64_t{8}), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("n"), int64_t{65536})
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_rebase_range",
                  sexp(
                    al_sym("-"),
                    al_sym("fp"),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("n"), int64_t{1}), int64_t{3})
                  ),
                  sexp(al_sym("-"), al_sym("fp"), int64_t{8}),
                  al_sym("hb"),
                  al_sym("hlen"),
                  al_sym("delta")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("fp"), sexp(al_sym("@l"), al_sym("fp"), int64_t{0}))
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_rebase_range",
            sexp(al_sym("+"), al_sym("tc"), int64_t{232}),
            sexp(al_sym("+"), al_sym("tc"), int64_t{264}),
            al_sym("hb"),
            al_sym("hlen"),
            al_sym("delta")
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_rebase_range",
            sexp(al_sym("+"), al_sym("tc"), int64_t{65480}),
            sexp(al_sym("+"), al_sym("tc"), int64_t{65488}),
            al_sym("hb"),
            al_sym("hlen"),
            al_sym("delta")
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_rebase_range",
            sexp(al_sym("+"), al_sym("tc"), int64_t{69744}),
            sexp(al_sym("+"), al_sym("tc"), int64_t{69800}),
            al_sym("hb"),
            al_sym("hlen"),
            al_sym("delta")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("pairs"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_acr_rebase_pairs",
              al_sym("ns"),
              sexp(al_sym("+"), al_sym("ns"), al_sym("hlen")),
              al_sym("hb"),
              al_sym("hlen"),
              al_sym("delta")
            )
          ),
          sexp(
            al_sym("memset"),
            sexp(al_sym("i64->ptr"), al_sym("hb")),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
            al_sym("hlen")
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    )
  );
}

/// Emit the locked spill of native main's fan-in lane into its queue and main's own lane batch.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_mlane_drain() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_mbox_append_imm_locked",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tl"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{80})),
          sexp(
            al_sym("wi"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("tl"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("@l"), al_sym("tl"), int64_t{16}),
                    sexp(al_sym("shl"), int64_t{1}, int64_t{59})
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("@l"), al_sym("tl"), int64_t{32}),
              int64_t{256}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("wi"), int64_t{256}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tl")),
              al_sym("wi"),
              int64_t{8},
              int64_t{40},
              al_sym("w")
            ),
            sexp(
              al_sym("@s"),
              al_sym("tl"),
              int64_t{32},
              sexp(al_sym("+"), al_sym("wi"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("msg"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_msg_alloc"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("msg"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(al_sym("@s"), al_sym("msg"), int64_t{0}, int64_t{0}),
          sexp(
            al_sym("@s"),
            al_sym("msg"),
            int64_t{16},
            sexp(al_sym("shl"), int64_t{1}, int64_t{59})
          ),
          sexp(al_sym("@s"), al_sym("msg"), int64_t{24}, int64_t{0}),
          sexp(al_sym("@s"), al_sym("msg"), int64_t{32}, int64_t{1}),
          sexp(al_sym("@s"), al_sym("msg"), int64_t{40}, al_sym("w")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tl"), int64_t{0}),
            sexp(al_sym("@s"), al_sym("act"), int64_t{72}, al_sym("msg")),
            sexp(al_sym("@s"), al_sym("tl"), int64_t{0}, al_sym("msg"))
          ),
          sexp(al_sym("@s"), al_sym("act"), int64_t{80}, al_sym("msg")),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_mlane_append_chain",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("first"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), al_sym("first")),
          sexp(al_sym("last"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_acr_mbox_append_imm_locked",
                al_sym("act"),
                sexp(al_sym("@l"), al_sym("p"), int64_t{8})
              ),
              int64_t{0}
            ),
            sexp(al_sym("break"))
          ),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1})),
          sexp(al_sym("set!"), al_sym("last"), al_sym("p")),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("@l"), al_sym("p"), int64_t{0}))
        ),
        sexp(
          al_sym("@s"),
          al_sym("act"),
          int64_t{168},
          sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("act"), int64_t{168}), al_sym("k"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("last"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_mlane_free_chain", al_sym("first"), al_sym("last"))
        ),
        sexp(al_sym("ret"), al_sym("p"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_mlane_reverse",
      sexp(sexp(al_sym("c"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("prev"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("c"), int64_t{281474976710655LL})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("nx"), al_sym("i64"), sexp(al_sym("@l"), al_sym("p"), int64_t{0}))),
            sexp(al_sym("@s"), al_sym("p"), int64_t{0}, al_sym("prev")),
            sexp(al_sym("set!"), al_sym("prev"), al_sym("p")),
            sexp(al_sym("set!"), al_sym("p"), al_sym("nx"))
          )
        ),
        sexp(al_sym("ret"), al_sym("prev"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_mlane_spill_locked",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ovp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_mlane_ovf")),
          sexp(al_sym("mlen0"), al_sym("i64"), sexp(al_sym("@l"), al_sym("act"), int64_t{168})),
          sexp(
            al_sym("r"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_mlane_append_chain",
              al_sym("act"),
              sexp(al_sym("@l"), al_sym("ovp"), int64_t{0})
            )
          )
        ),
        sexp(al_sym("@sr"), al_sym("ovp"), int64_t{0}, al_sym("r")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("r"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_mlane_head")),
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("c"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("r2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_mlane_append_chain",
                      al_sym("act"),
                      sexp(al_sym("call"), "rt_acr_mlane_reverse", al_sym("c"))
                    )
                  )
                ),
                sexp(al_sym("@sr"), al_sym("ovp"), int64_t{0}, al_sym("r2"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("mlen0"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("act"), int64_t{168}), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("ovp"), int64_t{0}), int64_t{0})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{152},
              int64_t{1}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("@la"), al_sym("act"), int64_t{120}), int64_t{0}),
              sexp(
                al_sym("sys-void"),
                al_sym("futex"),
                sexp(al_sym("+"), al_sym("act"), int64_t{152}),
                int64_t{129},
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("@l"), al_sym("ovp"), int64_t{0}), int64_t{0}),
            int64_t{-2},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_mlane_take_locked",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ovp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_mlane_ovf")),
          sexp(al_sym("f"), al_sym("i64"), sexp(al_sym("@l"), al_sym("ovp"), int64_t{0})),
          sexp(al_sym("cnt"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("f"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_mlane_head"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("@la"), al_sym("hp"), int64_t{0}), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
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
                    sexp(al_sym("i64->ptr"), al_sym("hp")),
                    int64_t{0},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("shr"), al_sym("c"), int64_t{48})),
              sexp(
                al_sym("set!"),
                al_sym("f"),
                sexp(al_sym("call"), "rt_acr_mlane_reverse", al_sym("c"))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("p"), al_sym("i64"), al_sym("f"))),
            sexp(al_sym("@unspin"), al_sym("ovp")),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("p"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("@l"), al_sym("p"), int64_t{0}))
            )
          )
        ),
        sexp(al_sym("@sr"), al_sym("act"), int64_t{224}, al_sym("cnt")),
        sexp(al_sym("@gs"), "acr_mlane_pfirst", al_sym("f")),
        sexp(al_sym("@gs"), "acr_mlane_pcur", al_sym("f")),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_mlane_pop",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_mlane_pcur")),
          sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("@l"), al_sym("cp"), int64_t{0}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("c"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0}, int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("@l"), al_sym("c"), int64_t{8})),
            sexp(al_sym("nx"), al_sym("i64"), sexp(al_sym("@l"), al_sym("c"), int64_t{0}))
          ),
          sexp(al_sym("@s"), al_sym("cp"), int64_t{0}, al_sym("nx")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("nx"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_mlane_pfirst"))),
              sexp(al_sym("@sr"), al_sym("act"), int64_t{224}, int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_acr_mlane_free_chain",
                sexp(al_sym("@l"), al_sym("fp"), int64_t{0}),
                al_sym("c")
              ),
              sexp(al_sym("@s"), al_sym("fp"), int64_t{0}, int64_t{0})
            ),
            sexp(
              al_sym("@sr"),
              al_sym("act"),
              int64_t{224},
              sexp(al_sym("-"), sexp(al_sym("@l"), al_sym("act"), int64_t{224}), int64_t{1})
            )
          ),
          sexp(al_sym("ret"), al_sym("w"), int64_t{1})
        )
      )
    )
  );
}

/// Emit the template-delta codec of stack-detached parked images: actors parked at one code point share almost every
/// TC and stack word, so a block keeps only the words that differ from a per-worker template of the same shape.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_dimg() {
  return al_quasiquote(sexp(
    al_unquote_splice(xa_acr_links_stpl_alloc()),
    sexp(
      al_sym("routine"),
      "rt_acr_stpl_fill",
      sexp(
        sexp(true, al_sym("i64")),
        sexp(al_sym("p"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("bit0"), al_sym("i64")),
        sexp(al_sym("otop"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("+"), al_sym("bit0"), al_sym("i"))),
              sexp(
                al_sym("wo"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  true,
                  sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("idx"), int64_t{6}), int64_t{3})
                )
              ),
              sexp(
                al_sym("bit"),
                al_sym("i64"),
                sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("idx"), int64_t{63}))
              ),
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(al_sym("dt"), al_sym("i64"), sexp(al_sym("-"), al_sym("v"), al_sym("otop")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), sexp(al_sym("+"), al_sym("dt"), int64_t{1048576}), int64_t{2097152}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("@s"),
                  al_sym("wo"),
                  int64_t{32},
                  sexp(al_sym("or"), sexp(al_sym("@l"), al_sym("wo"), int64_t{32}), al_sym("bit"))
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), true),
                  al_sym("idx"),
                  int64_t{8},
                  int64_t{176},
                  al_sym("dt")
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("v"), al_sym("act")), int64_t{256}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("@s"),
                    al_sym("wo"),
                    int64_t{80},
                    sexp(al_sym("or"), sexp(al_sym("@l"), al_sym("wo"), int64_t{80}), al_sym("bit"))
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), true),
                    al_sym("idx"),
                    int64_t{8},
                    int64_t{176},
                    sexp(al_sym("-"), al_sym("v"), al_sym("act"))
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("v"), int64_t{0}),
                    sexp(
                      al_sym("@s"),
                      al_sym("wo"),
                      int64_t{128},
                      sexp(al_sym("or"), sexp(al_sym("@l"), al_sym("wo"), int64_t{128}), al_sym("bit"))
                    )
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), true),
                    al_sym("idx"),
                    int64_t{8},
                    int64_t{176},
                    al_sym("v")
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_stpl_new",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("srsp"), al_sym("i64")),
        sexp(al_sym("used"), al_sym("i64")),
        sexp(al_sym("otop"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{110}, sexp(al_sym("shr"), al_sym("used"), int64_t{3}))
          ),
          sexp(
            true,
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_stpl_alloc",
              sexp(al_sym("+"), int64_t{176}, sexp(al_sym("shl"), al_sym("nw"), int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), true, int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("@s"), true, int64_t{0}, al_sym("used")),
        sexp(al_sym("@s"), true, int64_t{8}, al_sym("nw")),
        sexp(
          al_sym("call-void"),
          "rt_acr_stpl_fill",
          true,
          sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
          int64_t{14},
          int64_t{0},
          al_sym("otop"),
          al_sym("act")
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_stpl_fill",
          true,
          sexp(al_sym("+"), al_sym("tc"), int64_t{8}),
          int64_t{63},
          int64_t{14},
          al_sym("otop"),
          al_sym("act")
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_stpl_fill",
          true,
          sexp(al_sym("+"), al_sym("tc"), int64_t{63392}),
          int64_t{4},
          int64_t{77},
          al_sym("otop"),
          al_sym("act")
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_stpl_fill",
          true,
          sexp(al_sym("+"), al_sym("tc"), int64_t{65472}),
          int64_t{8},
          int64_t{81},
          al_sym("otop"),
          al_sym("act")
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_stpl_fill",
          true,
          sexp(al_sym("+"), al_sym("tc"), int64_t{69632}),
          int64_t{21},
          int64_t{89},
          al_sym("otop"),
          al_sym("act")
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_stpl_fill",
          true,
          al_sym("srsp"),
          sexp(al_sym("shr"), al_sym("used"), int64_t{3}),
          int64_t{110},
          al_sym("otop"),
          al_sym("act")
        ),
        sexp(al_sym("ret"), true)
      )
    )
  ));
}

/// Emit the per-worker template choice of a detaching image and the shared block-class hints.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_dimg_store() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dimg_store",
      sexp(
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("blk"), al_sym("i64")),
        sexp(al_sym("off"), al_sym("i64")),
        sexp(al_sym("srsp"), al_sym("i64")),
        sexp(al_sym("used"), al_sym("i64")),
        sexp(al_sym("otop"), al_sym("i64")),
        sexp(al_sym("lim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("@s"), al_sym("blk"), int64_t{8}, int64_t{0}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{110}, sexp(al_sym("shr"), al_sym("used"), int64_t{3}))
          ),
          sexp(
            al_sym("nbw"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("nw"), int64_t{63}), int64_t{6})
          ),
          sexp(al_sym("bm"), al_sym("i64"), sexp(al_sym("+"), al_sym("blk"), al_sym("off"))),
          sexp(
            al_sym("mw"),
            al_sym("i64"),
            sexp(
              al_sym("@l"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("slots"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
              sexp(al_sym("+"), sexp(al_sym("@l"), al_sym("mw"), int64_t{48}), int64_t{127616}),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("slots"), int64_t{0}),
            sexp(al_sym(">"), al_sym("nw"), int64_t{384}),
            sexp(
              al_sym("u>"),
              sexp(al_sym("+"), al_sym("bm"), sexp(al_sym("shl"), al_sym("nbw"), int64_t{3})),
              al_sym("lim")
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("q"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_dimg_scan",
                al_sym("slots"),
                al_sym("tc"),
                al_sym("srsp"),
                al_sym("used"),
                al_sym("bm"),
                al_sym("nbw"),
                al_sym("lim"),
                al_sym("otop"),
                al_sym("act"),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("q"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("shr"), sexp(al_sym("@l"), al_sym("blk"), int64_t{56}), int64_t{40}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_dimg_learn",
              sexp(
                al_sym("and"),
                sexp(al_sym("@l"), al_sym("blk"), int64_t{56}),
                int64_t{1099511627775LL}
              ),
              sexp(
                al_sym("shr"),
                sexp(al_sym("+"), sexp(al_sym("-"), al_sym("q"), al_sym("blk")), int64_t{31}),
                int64_t{6}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("q"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_stpl_new",
                    al_sym("tc"),
                    al_sym("srsp"),
                    al_sym("used"),
                    al_sym("otop"),
                    al_sym("act")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("nt"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("k"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_acr_dimg_free_slot", al_sym("slots"))
                    )
                  ),
                  sexp(
                    al_sym("@s"),
                    sexp(al_sym("+"), al_sym("slots"), sexp(al_sym("shl"), al_sym("k"), int64_t{3})),
                    int64_t{0},
                    al_sym("nt")
                  ),
                  sexp(
                    al_sym("@s"),
                    sexp(al_sym("+"), al_sym("slots"), sexp(al_sym("shl"), al_sym("k"), int64_t{3})),
                    int64_t{112},
                    int64_t{0}
                  ),
                  sexp(al_sym("@s"), al_sym("slots"), int64_t{72}, al_sym("k")),
                  sexp(
                    al_sym("set!"),
                    al_sym("q"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_dimg_try",
                      al_sym("nt"),
                      al_sym("tc"),
                      al_sym("srsp"),
                      al_sym("used"),
                      al_sym("bm"),
                      al_sym("nbw"),
                      al_sym("lim"),
                      al_sym("otop"),
                      al_sym("act")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("q"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_dimg_scan",
                    al_sym("slots"),
                    al_sym("tc"),
                    al_sym("srsp"),
                    al_sym("used"),
                    al_sym("bm"),
                    al_sym("nbw"),
                    al_sym("lim"),
                    al_sym("otop"),
                    al_sym("act"),
                    int64_t{0}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("q"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("@s"),
                al_sym("blk"),
                int64_t{8},
                sexp(
                  al_sym("@l"),
                  sexp(
                    al_sym("+"),
                    al_sym("slots"),
                    sexp(al_sym("shl"), sexp(al_sym("@l"), al_sym("slots"), int64_t{72}), int64_t{3})
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("@gl"), "acr_wake_stats"), int64_t{1}),
                sexp(al_sym("call-void"), "rt_acr_wake_stat_k", int64_t{4})
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("q"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dimg_scan",
      sexp(
        sexp(al_sym("slots"), al_sym("i64")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("srsp"), al_sym("i64")),
        sexp(al_sym("used"), al_sym("i64")),
        sexp(al_sym("bm"), al_sym("i64")),
        sexp(al_sym("nbw"), al_sym("i64")),
        sexp(al_sym("lim"), al_sym("i64")),
        sexp(al_sym("otop"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("strict"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("mru"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("@l"), al_sym("slots"), int64_t{72}), int64_t{7})
          ),
          sexp(
            al_sym("q0"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("bm"), sexp(al_sym("shl"), al_sym("nbw"), int64_t{3}))
          ),
          sexp(al_sym("s"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("s"), int64_t{8}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("mru"), al_sym("s")), int64_t{7})
              ),
              sexp(
                al_sym("sp"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("slots"), sexp(al_sym("shl"), al_sym("k"), int64_t{3}))
              ),
              sexp(true, al_sym("i64"), sexp(al_sym("@l"), al_sym("sp"), int64_t{0}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), true, int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("@l"), true, int64_t{0}), al_sym("used"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("@l"), al_sym("sp"), int64_t{112})),
                  sexp(
                    al_sym("nw8"),
                    al_sym("i64"),
                    sexp(
                      al_sym("shr"),
                      sexp(al_sym("+"), int64_t{110}, sexp(al_sym("shr"), al_sym("used"), int64_t{3})),
                      int64_t{3}
                    )
                  ),
                  sexp(
                    al_sym("allow"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("base"), int64_t{0}),
                        sexp(al_sym(">"), sexp(al_sym("+"), al_sym("base"), int64_t{15}), al_sym("nw8"))
                      ),
                      sexp(al_sym("+"), al_sym("base"), int64_t{15}),
                      sexp(
                        al_sym("shl"),
                        al_sym("nw8"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("base"), int64_t{0}),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("cap"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("q0"), sexp(al_sym("shl"), al_sym("allow"), int64_t{3}))
                  ),
                  sexp(
                    al_sym("q"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_dimg_try",
                      true,
                      al_sym("tc"),
                      al_sym("srsp"),
                      al_sym("used"),
                      al_sym("bm"),
                      al_sym("nbw"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("strict"), int64_t{0}),
                          sexp(al_sym("u<"), al_sym("lim"), al_sym("cap"))
                        ),
                        al_sym("lim"),
                        al_sym("cap")
                      ),
                      al_sym("otop"),
                      al_sym("act")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("q"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("base"), int64_t{0}),
                      sexp(
                        al_sym("@s"),
                        al_sym("sp"),
                        int64_t{112},
                        sexp(
                          al_sym("+"),
                          int64_t{1},
                          sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("q"), al_sym("q0")), int64_t{3})
                        )
                      )
                    ),
                    sexp(al_sym("@s"), al_sym("slots"), int64_t{72}, al_sym("k")),
                    sexp(al_sym("ret"), al_sym("q"))
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dimg_hint",
      sexp(sexp(al_sym("key"), al_sym("i64")), sexp(al_sym("cls"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ep"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "acr_dimg_hints"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("*"), al_sym("key"), int64_t{-7046029254386353131LL}),
                  int64_t{58}
                ),
                int64_t{3}
              )
            )
          ),
          sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("@la"), al_sym("ep"), int64_t{0})),
          sexp(
            al_sym("hc"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("and"), al_sym("e"), int64_t{255}), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("e"), int64_t{8}), al_sym("key")),
            sexp(al_sym(">="), al_sym("hc"), int64_t{0}),
            sexp(al_sym("<"), al_sym("hc"), al_sym("cls"))
          ),
          sexp(al_sym("ret"), al_sym("hc"))
        ),
        sexp(al_sym("ret"), al_sym("cls"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dimg_learn",
      sexp(sexp(al_sym("key"), al_sym("i64")), sexp(al_sym("cls"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ep"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "acr_dimg_hints"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("*"), al_sym("key"), int64_t{-7046029254386353131LL}),
                  int64_t{58}
                ),
                int64_t{3}
              )
            )
          ),
          sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("@la"), al_sym("ep"), int64_t{0})),
          sexp(
            al_sym("old"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("and"), al_sym("e"), int64_t{255}), int64_t{1})
          ),
          sexp(
            al_sym("nc"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("e"), int64_t{8}), al_sym("key")),
                sexp(al_sym(">="), al_sym("cls"), int64_t{0}),
                sexp(al_sym(">"), al_sym("old"), al_sym("cls"))
              ),
              al_sym("old"),
              al_sym("cls")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            al_sym("e"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shl"), al_sym("key"), int64_t{8}),
              sexp(al_sym("+"), al_sym("nc"), int64_t{1})
            )
          ),
          sexp(
            al_sym("@sr"),
            al_sym("ep"),
            int64_t{0},
            sexp(
              al_sym("or"),
              sexp(al_sym("shl"), al_sym("key"), int64_t{8}),
              sexp(al_sym("+"), al_sym("nc"), int64_t{1})
            )
          )
        )
      )
    )
  );
}

/// Emit template slot replacement and the restore and word lookup of a delta-coded parked image.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_dimg_restore() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dimg_free_slot",
      sexp(sexp(al_sym("slots"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("s"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("s"), int64_t{8}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("@l"),
                sexp(al_sym("+"), al_sym("slots"), sexp(al_sym("shl"), al_sym("s"), int64_t{3})),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), al_sym("s"))
          ),
          sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("@l"), al_sym("slots"), int64_t{64}))),
          sexp(
            al_sym("@s"),
            al_sym("slots"),
            int64_t{64},
            sexp(al_sym("+"), al_sym("c"), int64_t{1})
          ),
          sexp(al_sym("ret"), sexp(al_sym("and"), al_sym("c"), int64_t{7}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dimg_restore",
      sexp(
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("blk"), al_sym("i64")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("top"), al_sym("i64")),
        sexp(al_sym("fresh"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(true, al_sym("i64"), sexp(al_sym("@l"), al_sym("blk"), int64_t{8})),
          sexp(al_sym("used"), al_sym("i64"), sexp(al_sym("@l"), al_sym("blk"), int64_t{32})),
          sexp(al_sym("otop"), al_sym("i64"), sexp(al_sym("@l"), al_sym("blk"), int64_t{40})),
          sexp(
            al_sym("bm"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("blk"), sexp(al_sym("@l"), al_sym("blk"), int64_t{48}))
          ),
          sexp(
            al_sym("nbw"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), int64_t{110}, sexp(al_sym("shr"), al_sym("used"), int64_t{3})),
                int64_t{63}
              ),
              int64_t{6}
            )
          ),
          sexp(
            al_sym("ctx"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{40}))
          )
        ),
        sexp(al_sym("@s"), al_sym("ctx"), int64_t{0}, al_sym("bm")),
        sexp(al_sym("@s"), al_sym("ctx"), int64_t{8}, int64_t{0}),
        sexp(al_sym("@s"), al_sym("ctx"), int64_t{16}, true),
        sexp(al_sym("@s"), al_sym("ctx"), int64_t{24}, al_sym("otop")),
        sexp(al_sym("@s"), al_sym("ctx"), int64_t{32}, al_sym("act")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("q0"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_dimg_unpack",
                sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
                int64_t{14},
                int64_t{0},
                sexp(al_sym("+"), al_sym("bm"), sexp(al_sym("shl"), al_sym("nbw"), int64_t{3})),
                al_sym("ctx"),
                al_sym("fresh")
              )
            ),
            sexp(
              al_sym("q1"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_dimg_unpack",
                sexp(al_sym("+"), al_sym("tc"), int64_t{8}),
                int64_t{63},
                int64_t{14},
                al_sym("q0"),
                al_sym("ctx"),
                al_sym("fresh")
              )
            ),
            sexp(
              al_sym("q2"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_dimg_unpack",
                sexp(al_sym("+"), al_sym("tc"), int64_t{63392}),
                int64_t{4},
                int64_t{77},
                al_sym("q1"),
                al_sym("ctx"),
                al_sym("fresh")
              )
            ),
            sexp(
              al_sym("q3"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_dimg_unpack",
                sexp(al_sym("+"), al_sym("tc"), int64_t{65472}),
                int64_t{8},
                int64_t{81},
                al_sym("q2"),
                al_sym("ctx"),
                al_sym("fresh")
              )
            ),
            sexp(
              al_sym("q4"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_dimg_unpack",
                sexp(al_sym("+"), al_sym("tc"), int64_t{69632}),
                int64_t{21},
                int64_t{89},
                al_sym("q3"),
                al_sym("ctx"),
                al_sym("fresh")
              )
            )
          ),
          sexp(
            al_sym("call"),
            "rt_acr_dimg_unpack",
            sexp(al_sym("-"), al_sym("top"), al_sym("used")),
            sexp(al_sym("shr"), al_sym("used"), int64_t{3}),
            int64_t{110},
            al_sym("q4"),
            al_sym("ctx"),
            int64_t{0}
          ),
          sexp(al_sym("@s"), al_sym("tc"), int64_t{0}, al_sym("tc")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("@gl"), "acr_wake_stats"), int64_t{1}),
            sexp(al_sym("call-void"), "rt_acr_wake_stat_k", int64_t{5})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dimg_word",
      sexp(
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("blk"), al_sym("i64")),
        sexp(al_sym("idx"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(true, al_sym("i64"), sexp(al_sym("@l"), al_sym("blk"), int64_t{8})),
          sexp(
            al_sym("bm"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("blk"), sexp(al_sym("@l"), al_sym("blk"), int64_t{48}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), true, int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_acr_snap_word", al_sym("bm"), al_sym("idx"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("q"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("bm"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("+"), sexp(al_sym("@l"), true, int64_t{8}), int64_t{63}),
                    int64_t{6}
                  ),
                  int64_t{3}
                )
              )
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("idx")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("@l"),
                    sexp(
                      al_sym("+"),
                      al_sym("bm"),
                      sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("i"), int64_t{6}), int64_t{3})
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("i"), int64_t{63}))
                ),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{8}))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("wo"),
                al_sym("i64"),
                sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("idx"), int64_t{6}), int64_t{3})
              ),
              sexp(
                al_sym("bit"),
                al_sym("i64"),
                sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("idx"), int64_t{63}))
              ),
              sexp(
                al_sym("tv"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), true),
                  al_sym("idx"),
                  int64_t{8},
                  int64_t{176}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("bm"), al_sym("wo")), int64_t{0}),
                  al_sym("bit")
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(al_sym("@l"), al_sym("q"), int64_t{0}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("@l"), sexp(al_sym("+"), true, al_sym("wo")), int64_t{32}),
                  al_sym("bit")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("+"), al_sym("tv"), sexp(al_sym("@l"), al_sym("blk"), int64_t{40}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("@l"), sexp(al_sym("+"), true, al_sym("wo")), int64_t{80}),
                  al_sym("bit")
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("tv"), al_sym("act")))
            ),
            sexp(al_sym("ret"), al_sym("tv"))
          )
        )
      )
    )
  );
}

/// Emit the opt-in ALIEN_ACR_WAKE_STATS wake-restore counters: a one-shot env probe and a counter bump that reports
/// each counter's first event on stderr, so tests can prove which restore path ran; all counting runs only when on.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_wake_stats() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_wake_stats_probe",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("st"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_wake_stats")),
                int64_t{21},
                int64_t{0},
                int64_t{0},
                int64_t{1}
              )
            )
          )
        ),
        sexp(al_sym("@gsr"), "acr_wake_stats", al_sym("st")),
        sexp(al_sym("ret"), al_sym("st"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_wake_stat",
      sexp(sexp(al_sym("k"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("old"),
            al_sym("i64"),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_wake_stats")),
              sexp(al_sym("+"), int64_t{8}, sexp(al_sym("shl"), al_sym("k"), int64_t{3})),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("old"), int64_t{0}),
          sexp(
            al_sym("sys-void"),
            al_sym("write"),
            int64_t{2},
            sexp(
              al_sym("+"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_wake_stat_names")),
              sexp(al_sym("*"), al_sym("k"), int64_t{26})
            ),
            int64_t{26}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_wake_stat_k",
      sexp(sexp(al_sym("k"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("st"), al_sym("i64"), sexp(al_sym("@gl"), "acr_wake_stats"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("st"), sexp(al_sym("call"), "rt_acr_wake_stats_probe"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{2}),
          sexp(al_sym("call-void"), "rt_acr_wake_stat", al_sym("k"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_wake_stat_fb",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("st"), al_sym("i64"), sexp(al_sym("@gl"), "acr_wake_stats"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("st"), sexp(al_sym("call"), "rt_acr_wake_stats_probe"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{2}),
          sexp(al_sym("call-void"), "rt_acr_wake_stat", int64_t{3})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_wake_stat_ok",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("srsp"), al_sym("i64")),
        sexp(al_sym("hb"), al_sym("i64")),
        sexp(al_sym("hlen"), al_sym("i64")),
        sexp(al_sym("pairs"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("st"), al_sym("i64"), sexp(al_sym("@gl"), "acr_wake_stats"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("st"), sexp(al_sym("call"), "rt_acr_wake_stats_probe"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{2}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x64"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("rs"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("srsp"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
                    int64_t{0},
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("rr"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_count_range",
                  al_sym("rs"),
                  sexp(
                    al_sym("+"),
                    al_sym("rs"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
                      int64_t{16},
                      int64_t{32}
                    )
                  ),
                  al_sym("hb"),
                  al_sym("hlen")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("rr"),
                sexp(
                  al_sym("+"),
                  al_sym("rr"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_count_range",
                    sexp(al_sym("+"), al_sym("srsp"), int64_t{32}),
                    sexp(al_sym("+"), al_sym("srsp"), int64_t{40}),
                    al_sym("hb"),
                    al_sym("hlen")
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("rr"),
              sexp(
                al_sym("+"),
                al_sym("rr"),
                sexp(
                  al_sym("call"),
                  "rt_acr_count_range",
                  sexp(al_sym("+"), al_sym("tc"), int64_t{232}),
                  sexp(al_sym("+"), al_sym("tc"), int64_t{264}),
                  al_sym("hb"),
                  al_sym("hlen")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("rr"),
              sexp(
                al_sym("+"),
                al_sym("rr"),
                sexp(
                  al_sym("call"),
                  "rt_acr_count_range",
                  sexp(al_sym("+"), al_sym("tc"), int64_t{65480}),
                  sexp(al_sym("+"), al_sym("tc"), int64_t{65488}),
                  al_sym("hb"),
                  al_sym("hlen")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("rr"),
              sexp(
                al_sym("+"),
                al_sym("rr"),
                sexp(
                  al_sym("call"),
                  "rt_acr_count_range",
                  sexp(al_sym("+"), al_sym("tc"), int64_t{69744}),
                  sexp(al_sym("+"), al_sym("tc"), int64_t{69800}),
                  al_sym("hb"),
                  al_sym("hlen")
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_wake_stat", int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("pairs"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_wake_stat", int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rr"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_wake_stat", int64_t{2})
            )
          )
        )
      )
    )
  );
}

/// Poll local and peer shards before stealing work; closed actor-only images have no shard deadlines.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_worker_poll() {
  return sexp(
    al_sym("impl"),
    sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
    sexp(
      al_sym("portable"),
      sexp(al_sym("@s"), al_sym("pdl_i"), int64_t{0}, int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("skip_ep"),
            al_sym("i64"),
            sexp(al_sym("@l"), sexp(al_sym("+"), al_sym("tc"), int64_t{128080}), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("skip_ep"), int64_t{0}),
          sexp(
            al_sym("@s"),
            sexp(al_sym("+"), al_sym("tc"), int64_t{128080}),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
            sexp(al_sym("=="), al_sym("skip_ep"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_reactor_shard_has_waiters", al_sym("w")),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("@s"), al_sym("oa_i"), int64_t{0}, int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_reactor_poll_shard",
                  al_sym("w"),
                  int64_t{0},
                  int64_t{0},
                  int64_t{1},
                  al_sym("oa_i")
                ),
                sexp(al_sym("set!"), al_sym("act"), sexp(al_sym("@l"), al_sym("oa_i"), int64_t{0}))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("@s"), al_sym("oa_i"), int64_t{0}, int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_reactor_steal_poll_peers",
                  al_sym("w"),
                  int64_t{1},
                  al_sym("oa_i"),
                  al_sym("pdl_i")
                ),
                sexp(al_sym("set!"), al_sym("act"), sexp(al_sym("@l"), al_sym("oa_i"), int64_t{0}))
              )
            )
          )
        )
      )
    )
  );
}

/// Emit the 4x64-bit cache-line-separated sleeping-worker bitset (256 workers max) into static .data.
[[nodiscard]] AlVal xa_acr_rt_data_sleep_ir(auto acc) {
  return xa_asm(
    acc,
    label("acr_sleep_bits"),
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
    quad_data(int64_t{0})
  );
}

/// Emit the 4x64-bit sleeping-worker bitset update and O(1)/O(4) ctz peer-wake scanner.
// local
[[nodiscard]] AlVal xa_acr_rt_sched_sleep_bits() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_sleep_bit",
      sexp(sexp(al_sym("wid"), al_sym("i64")), sexp(al_sym("on"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("wid"), int64_t{256}),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("sym-addr"), "acr_sleep_bits"),
                sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("wid"), int64_t{6}), int64_t{6})
              )
            )
          ),
          sexp(
            al_sym("bit"),
            al_sym("i64"),
            sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("wid"), int64_t{63}))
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
                al_sym("nxt"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("on"), int64_t{0}),
                  sexp(al_sym("or"), al_sym("old"), al_sym("bit")),
                  sexp(al_sym("and"), al_sym("old"), sexp(al_sym("xor"), al_sym("bit"), int64_t{-1}))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("nxt"), al_sym("old")),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("_s"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                al_sym("p"),
                int64_t{0},
                al_sym("old"),
                al_sym("nxt")
              ),
              sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret")))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_signal_sleeping_peer",
      sexp(sexp(al_sym("skip_w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("@gla"), "acr_nworkers"))),
        sexp(al_sym("if"), sexp(al_sym("<="), al_sym("nw"), int64_t{1}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("warr"), al_sym("i64"), sexp(al_sym("@gla"), "acr_workers_ptr"))),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("warr"), int64_t{0}), sexp(al_sym("ret"))),
          sexp(al_sym("fence")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("base_id"),
                al_sym("i64"),
                sexp(al_sym("@l"), al_sym("skip_w"), int64_t{72})
              ),
              sexp(
                al_sym("nwords"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("nw"), int64_t{1}), int64_t{6}),
                  int64_t{1}
                )
              ),
              sexp(al_sym("bits_base"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_sleep_bits")),
              sexp(
                al_sym("start_w"),
                al_sym("i64"),
                sexp(al_sym("shr"), al_sym("base_id"), int64_t{6})
              ),
              sexp(
                al_sym("rot0"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("base_id"), int64_t{1}), int64_t{63})
              ),
              sexp(al_sym("wi"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("wi"), al_sym("nwords")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("widx"), al_sym("i64"), sexp(al_sym("+"), al_sym("start_w"), al_sym("wi"))),
                  sexp(
                    al_sym("widx2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("widx"), al_sym("nwords")),
                      sexp(al_sym("-"), al_sym("widx"), al_sym("nwords")),
                      al_sym("widx")
                    )
                  ),
                  sexp(
                    al_sym("m0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("@la"),
                      sexp(al_sym("+"), al_sym("bits_base"), sexp(al_sym("shl"), al_sym("widx2"), int64_t{6})),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("widx2"), al_sym("start_w")),
                      sexp(
                        al_sym("and"),
                        al_sym("m0"),
                        sexp(
                          al_sym("xor"),
                          sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("base_id"), int64_t{63})),
                          int64_t{-1}
                        )
                      ),
                      al_sym("m0")
                    )
                  ),
                  sexp(
                    al_sym("rot"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("widx2"), al_sym("start_w")),
                      al_sym("rot0"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("rm"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("rot"), int64_t{0}),
                      al_sym("m"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shr"), al_sym("m"), al_sym("rot")),
                        sexp(al_sym("shl"), al_sym("m"), sexp(al_sym("-"), int64_t{64}, al_sym("rot")))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("rm"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("b"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("+"), sexp(al_sym("ctz"), al_sym("rm")), al_sym("rot")),
                          int64_t{63}
                        )
                      ),
                      sexp(
                        al_sym("pid"),
                        al_sym("i64"),
                        sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("widx2"), int64_t{6}), al_sym("b"))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("rm"),
                      sexp(al_sym("and"), al_sym("rm"), sexp(al_sym("-"), al_sym("rm"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("pid"), al_sym("nw")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("peer"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("pid"), int64_t{192}))
                          ),
                          sexp(
                            al_sym("wk"),
                            al_sym("i64"),
                            sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("peer"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("wk"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("peer"), al_sym("wk")),
                            sexp(al_sym("ret"))
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("wi"), sexp(al_sym("+"), al_sym("wi"), int64_t{1}))
            )
          )
        )
      )
    )
  );
}

/// Return Alien-S v2 routines for message delivery, off-stack reaping, worker scheduling loop,
/// lazy scheduler startup, green-actor entry/catch, and preemption slow path.
[[nodiscard]] AlVal xa_acr_rt_sched_routines() {
  return xa_acr_rt_core_expand(
    al_quasiquote(sexp(
      al_unquote_splice(xa_acr_rt_sched_sleep_bits()),
      al_unquote_splice(xa_acr_rt_sched_init_tc()),
      al_unquote_splice(xa_acr_rt_sched_delivery()),
      al_unquote_splice(xa_acr_rt_sched_handoff()),
      al_unquote_splice(xa_acr_rt_sched_reap()),
      al_unquote_splice(xa_acr_rt_sched_slot_oom()),
      al_unquote_splice(xa_acr_rt_sched_worker_loop()),
      al_unquote_splice(xa_acr_rt_sched_io_and_sim()),
      al_unquote_splice(xa_acr_rt_sched_io_wake()),
      al_unquote_splice(xa_acr_rt_sched_platform_probes()),
      al_unquote_splice(xa_acr_rt_sched_vdso_elf()),
      al_unquote_splice(xa_acr_rt_sched_vdso_clock()),
      al_unquote_splice(xa_acr_rt_sched_startup()),
      al_unquote_splice(xa_acr_rt_sched_actor_catch()),
      al_unquote_splice(xa_acr_rt_sched_actor_start()),
      al_unquote_splice(xa_acr_rt_sched_actor_exit()),
      al_unquote_splice(xa_acr_rt_sched_park_direct()),
      al_unquote_splice(xa_acr_rt_sched_dimg()),
      al_unquote_splice(xa_acr_links_dimg_pack()),
      al_unquote_splice(xa_acr_links_dimg_unpack()),
      al_unquote_splice(xa_acr_rt_sched_dimg_store()),
      al_unquote_splice(xa_acr_rt_sched_dimg_restore()),
      al_unquote_splice(xa_acr_links_mlane()),
      al_unquote_splice(xa_acr_rt_sched_mlane_drain()),
      al_unquote_splice(xa_acr_rt_sched_wake_stats())
    ))
  );
}

