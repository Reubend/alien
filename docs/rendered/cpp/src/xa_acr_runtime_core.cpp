// [Alien pure view (cpp) | 29 fns, 0 structs | 0 effectful]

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

/// Emit configuration parsing, simulator RNG, and TC cleanup routines.
// local
[[nodiscard]] AlVal xa_acr_rt_core_env_and_tc_cleanup() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_parse_env_u64",
      sexp(
        sexp(al_sym("key_ptr"), al_sym("i64")),
        sexp(al_sym("key_len"), al_sym("i64")),
        sexp(al_sym("def_val"), al_sym("i64")),
        sexp(al_sym("min_val"), al_sym("i64")),
        sexp(al_sym("max_val"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("vp"), al_sym("i64")), sexp(al_sym("vl"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_w2p_env_get", al_sym("key_ptr"), al_sym("key_len")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("vp"), int64_t{0}),
            sexp(al_sym("<="), al_sym("vl"), int64_t{0})
          ),
          sexp(al_sym("ret"), al_sym("def_val"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("acc"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("vl")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("vp")), al_sym("i"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("c"), int64_t{48}),
                  sexp(al_sym(">"), al_sym("c"), int64_t{57})
                ),
                sexp(al_sym("ret"), al_sym("def_val"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("acc"), int64_t{900000000000000000LL}),
                sexp(al_sym("set!"), al_sym("acc"), al_sym("max_val")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), al_sym("acc"), int64_t{10}),
                      sexp(al_sym("-"), al_sym("c"), int64_t{48})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("acc"), al_sym("max_val")),
                    sexp(al_sym("set!"), al_sym("acc"), al_sym("max_val"))
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("acc"), al_sym("min_val")),
            sexp(al_sym("ret"), al_sym("min_val"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("acc"), al_sym("max_val")),
            sexp(al_sym("ret"), al_sym("max_val"))
          ),
          sexp(al_sym("ret"), al_sym("acc"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_parse_sim_seed",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("vp"), al_sym("i64")), sexp(al_sym("vl"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_w2p_env_get",
          sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_sim_seed")),
          int64_t{19}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("vp"), int64_t{0}),
            sexp(al_sym("<="), al_sym("vl"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("acc"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("vl")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("vp")), al_sym("i"))
                  )
                ),
                sexp(al_sym("digit"), al_sym("i64"), sexp(al_sym("-"), al_sym("c"), int64_t{48}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("c"), int64_t{48}),
                  sexp(al_sym(">"), al_sym("c"), int64_t{57})
                ),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("u>"),
                  al_sym("acc"),
                  sexp(al_sym("udiv"), sexp(al_sym("-"), int64_t{-1}, al_sym("digit")), int64_t{10})
                ),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("acc"), int64_t{10}), al_sym("digit"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("acc"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sim_rand",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_sim_rng")),
          sexp(
            al_sym("x0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{0})
          ),
          sexp(
            al_sym("x1"),
            al_sym("i64"),
            sexp(al_sym("xor"), al_sym("x0"), sexp(al_sym("shr"), al_sym("x0"), int64_t{12}))
          ),
          sexp(
            al_sym("x2"),
            al_sym("i64"),
            sexp(al_sym("xor"), al_sym("x1"), sexp(al_sym("shl"), al_sym("x1"), int64_t{25}))
          ),
          sexp(
            al_sym("x3"),
            al_sym("i64"),
            sexp(al_sym("xor"), al_sym("x2"), sexp(al_sym("shr"), al_sym("x2"), int64_t{27}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("rp")),
          int64_t{0},
          al_sym("x3")
        ),
        sexp(al_sym("ret"), sexp(al_sym("*"), al_sym("x3"), int64_t{2685821657736338717LL}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_scrub_qwords",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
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
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                al_sym("i"),
                int64_t{8},
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              al_sym("i"),
              int64_t{8},
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_scrub_tc",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_acr_scrub_qwords", al_sym("tc"), int64_t{64}),
      sexp(
        al_sym("call-void"),
        "rt_acr_scrub_qwords",
        sexp(al_sym("+"), al_sym("tc"), int64_t{63392}),
        int64_t{4}
      ),
      sexp(
        al_sym("call-void"),
        "rt_acr_scrub_qwords",
        sexp(al_sym("+"), al_sym("tc"), int64_t{65472}),
        int64_t{8}
      ),
      sexp(
        al_sym("call-void"),
        "rt_acr_scrub_qwords",
        sexp(al_sym("+"), al_sym("tc"), int64_t{69632}),
        int64_t{21}
      ),
      sexp(
        al_sym("call-void"),
        "rt_acr_scrub_qwords",
        sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
        int64_t{126}
      ),
      sexp(
        al_sym("call-void"),
        "rt_acr_scrub_qwords",
        sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
        int64_t{16}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tc_ffi_release",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70064})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70064})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{74224})),
              int64_t{0},
              int64_t{0}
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
                  ),
                  sexp(
                    al_sym("sz"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sz"), int64_t{1}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{16},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{24},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{32},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("sz"), int64_t{4096}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("cur"), al_sym("sz"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70080})),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70080})),
          int64_t{0},
          int64_t{0}
        )
      )
    )
  );
}

/// Emit the cold-slot ledger and actor-region allocator.
// local
[[nodiscard]] AlVal xa_acr_rt_core_slab_alloc() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_slab_cold_push_locked",
      sexp(sexp(al_sym("stk"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_slab_cold_pages")),
          sexp(
            al_sym("pg"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("pg"), int64_t{0}),
            sexp(
              al_sym(">="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pg")), int64_t{8}),
              int64_t{510}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("np"),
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
                sexp(al_sym("<="), al_sym("np"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("np"), int64_t{-4096})
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("np")),
              int64_t{0},
              al_sym("pg")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("np")),
              int64_t{8},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cp")),
              int64_t{0},
              al_sym("np")
            ),
            sexp(al_sym("set!"), al_sym("pg"), al_sym("np"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pg")), int64_t{8})
            )
          ),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("pg")),
            al_sym("cnt"),
            int64_t{8},
            int64_t{16},
            al_sym("stk")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("pg")),
            int64_t{8},
            sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_slab_cold_pop_locked",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_slab_cold_pages")),
          sexp(
            al_sym("pg"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("pg"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pg")), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("cnt"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pg")), int64_t{0})
              ),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("pg"), int64_t{4096}),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ni"), al_sym("i64"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1})),
              sexp(
                al_sym("stk"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("pg")),
                  al_sym("ni"),
                  int64_t{8},
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ni"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cp")),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pg")), int64_t{0})
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("pg"), int64_t{4096})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pg")),
                int64_t{8},
                al_sym("ni")
              )
            ),
            sexp(al_sym("ret"), al_sym("stk"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_alloc_actor_region",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64"), al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ssz"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stack_bytes")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("nsz"),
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
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("slab"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("slot_sz"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    al_sym("ssz"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                      int64_t{147456},
                      int64_t{135168}
                    )
                  ),
                  al_sym("nsz")
                )
              ),
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("slot_sz"),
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
                sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
              ),
              sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(
                  al_sym("sys"),
                  al_sym("mprotect"),
                  al_sym("m"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                    int64_t{16384},
                    int64_t{4096}
                  ),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), al_sym("slot_sz")),
                sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("+"), al_sym("m"), al_sym("ssz"))),
                sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{123008}))
              ),
              sexp(
                al_sym("ret"),
                al_sym("m"),
                al_sym("tc"),
                al_sym("ns"),
                sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("slot_sz"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("ssz"), al_sym("nsz")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  int64_t{16384},
                  int64_t{12288}
                )
              )
            ),
            sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_slab_lock")),
            sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_slab_free")),
            sexp(al_sym("stk"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("mw"),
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
                al_sym("mslot"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
                    int64_t{124064}
                  ),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_mag_pop",
                      al_sym("mslot"),
                      int64_t{112},
                      int64_t{120},
                      al_sym("lk"),
                      sexp(al_sym("sym-addr"), "acr_slab_batches")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("b"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("+"), al_sym("b"), int64_t{896}))),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("-"), sexp(al_sym("-"), al_sym("b"), al_sym("ssz")), int64_t{2560}),
                      int64_t{0},
                      al_sym("ns"),
                      sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_glob_pop",
                  al_sym("fp"),
                  sexp(al_sym("sym-addr"), "acr_slab_batches"),
                  int64_t{112},
                  int64_t{120}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("b"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_slab_warm_add_locked", int64_t{-1}),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("+"), al_sym("b"), int64_t{896}))),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("b"), al_sym("ssz")), int64_t{2560}),
                    int64_t{0},
                    al_sym("ns"),
                    sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("cstk"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_slab_cold_pop_locked"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("cstk"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ns"),
                      al_sym("i64"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("cstk"), al_sym("ssz")), int64_t{3456})
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    al_sym("cstk"),
                    int64_t{0},
                    al_sym("ns"),
                    sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("chunk_sz"),
                al_sym("i64"),
                sexp(al_sym("*"), al_sym("slot_sz"), int64_t{256})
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
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_cur")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("end"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_end")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                    sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("cur"), al_sym("slot_sz")), al_sym("end"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("stk"), al_sym("cur")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_cur")),
                      int64_t{0},
                      sexp(al_sym("+"), al_sym("cur"), al_sym("slot_sz"))
                    ),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_growing")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_growing")),
                      int64_t{0},
                      int64_t{1}
                    ),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("m"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sys"),
                            al_sym("mmap"),
                            int64_t{0},
                            al_sym("chunk_sz"),
                            int64_t{3},
                            int64_t{34},
                            int64_t{-1},
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_growing")),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                          sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                          sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("impl"),
                        sexp(
                          al_sym("acr-lib"),
                          sexp(al_sym("call-void"), "rt_acr_lib_track", al_sym("m"), al_sym("chunk_sz"))
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_end")),
                        int64_t{0},
                        sexp(al_sym("+"), al_sym("m"), al_sym("chunk_sz"))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_cur")),
                        int64_t{0},
                        sexp(al_sym("+"), al_sym("m"), al_sym("slot_sz"))
                      ),
                      sexp(al_sym("set!"), al_sym("stk"), al_sym("m")),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                      sexp(al_sym("break"))
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("spn"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_growing")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("spn"), int64_t{64}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("spin-hint")),
                        sexp(al_sym("set!"), al_sym("spn"), sexp(al_sym("+"), al_sym("spn"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("sys-void"), al_sym("sched_yield")),
                        sexp(al_sym("set!"), al_sym("spn"), int64_t{0})
                      )
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk"))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ns"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("stk"), al_sym("ssz")), int64_t{3456})
              )
            ),
            sexp(
              al_sym("ret"),
              al_sym("stk"),
              int64_t{0},
              al_sym("ns"),
              sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))
            )
          )
        )
      )
    )
  );
}

/// Emit slot release and bounded slab reclamation on yield.
// local
[[nodiscard]] AlVal xa_acr_rt_core_slab_release() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_free_actor_region",
      sexp(
        sexp(al_sym("stk"), al_sym("i64")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("rb"), al_sym("i64")),
        sexp(al_sym("ssz"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("stk"), int64_t{0}),
          sexp(al_sym("<="), al_sym("ssz"), int64_t{0})
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nsz"),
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
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("stk"), al_sym("ssz")), int64_t{2560})
          ),
          sexp(
            al_sym("cns"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("slab"), int64_t{0}),
              sexp(al_sym("+"), al_sym("tc"), int64_t{123008}),
              sexp(al_sym("+"), al_sym("b"), int64_t{896})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
            sexp(al_sym("!="), al_sym("ns"), al_sym("cns"))
          ),
          sexp(al_sym("call-void"), "rt_acr_nur_free", al_sym("ns"), al_sym("nsz"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("!="), al_sym("rb"), sexp(al_sym("+"), al_sym("cns"), al_sym("nsz")))
          ),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("rb"), int64_t{4096})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("slab"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_slab_lock")),
              sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_slab_free")),
              sexp(
                al_sym("mw"),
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
                al_sym("mslot"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
                    int64_t{124064}
                  ),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_mag_push",
                  al_sym("mslot"),
                  al_sym("b"),
                  int64_t{112},
                  int64_t{120},
                  al_sym("lk"),
                  sexp(al_sym("sym-addr"), "acr_slab_batches")
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("b")),
              int64_t{112},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fp")),
              int64_t{0},
              al_sym("b")
            ),
            sexp(al_sym("call-void"), "rt_acr_slab_warm_add_locked", int64_t{1}),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tc"), sexp(al_sym("+"), al_sym("stk"), al_sym("ssz"))),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("stk"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                al_sym("ssz"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  int64_t{147456},
                  int64_t{135168}
                )
              ),
              al_sym("nsz")
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), al_sym("ssz"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_slab_warm_add_locked",
      sexp(sexp(al_sym("delta"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_warm_count"))
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0}),
            al_sym("delta")
          )
        ),
        sexp(
          al_sym("xadd"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_act")),
          int64_t{0},
          int64_t{1}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_slab_detach_excess",
      sexp(
        sexp(al_sym("gb"), al_sym("i64")),
        sexp(al_sym("fp"), al_sym("i64")),
        sexp(al_sym("keep"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("bp"), al_sym("i64"), al_sym("gb")),
          sexp(al_sym("sp"), al_sym("i64"), al_sym("fp")),
          sexp(al_sym("room"), al_sym("i64"), al_sym("keep"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("room"), int64_t{32}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("b"), int64_t{0}), sexp(al_sym("break"))),
            sexp(al_sym("set!"), al_sym("bp"), sexp(al_sym("+"), al_sym("b"), int64_t{120})),
            sexp(al_sym("set!"), al_sym("room"), sexp(al_sym("-"), al_sym("room"), int64_t{32}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("b"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("b"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("bp")),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("b")), int64_t{120})
              ),
              sexp(al_sym("call-void"), "rt_acr_slab_warm_add_locked", int64_t{-32}),
              sexp(al_sym("ret"), al_sym("b"))
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("room"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("s"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("s"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("+"), al_sym("s"), int64_t{112})),
            sexp(al_sym("set!"), al_sym("room"), sexp(al_sym("-"), al_sym("room"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("s"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("s"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("last"), al_sym("i64"), al_sym("s")),
                sexp(al_sym("k"), al_sym("i64"), int64_t{1})
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("k"), int64_t{32}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("last")),
                      int64_t{112}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("last"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("last")),
                    int64_t{112}
                  )
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{0},
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("last")),
                  int64_t{112}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("last")),
                int64_t{112},
                int64_t{0}
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_slab_warm_add_locked",
                sexp(al_sym("-"), int64_t{0}, al_sym("k"))
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("s"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_slab_reclaim_yield",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("wseq_s"), al_sym("i64")),
        sexp(al_sym("dl"), al_sym("i64")),
        sexp(al_sym("epfd"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{32}
          ),
          al_sym("wseq_s")
        ),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("dl"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("now"), int64_t{0}),
              sexp(al_sym(">="), al_sym("now"), al_sym("dl"))
            ),
            sexp(al_sym("ret"), int64_t{1})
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
            sexp(al_sym(">="), al_sym("epfd"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym(">"),
                sexp(al_sym("call"), "rt_w1s_ppoll_fd", al_sym("epfd"), int64_t{1}, int64_t{0}),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          )
        )
      ),
      sexp(al_sym("ret"), int64_t{0})
    )
  );
}

/// Set the idle reclaimer's optional epoll fd; no shard state exists in the actor-only variant.
// local
[[nodiscard]] AlVal xa_acr_rt_core_idle_epfd() {
  return sexp(
    al_sym("impl"),
    sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
    sexp(
      al_sym("portable"),
      sexp(
        al_sym("let*"),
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
            al_sym("wid"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72})
          ),
          sexp(
            al_sym("sh"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("shs"), int64_t{0}),
                sexp(al_sym(">="), al_sym("wid"), int64_t{0}),
                sexp(
                  al_sym("<"),
                  al_sym("wid"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("+"), al_sym("shs"), sexp(al_sym("shl"), al_sym("wid"), int64_t{7})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("sh"), int64_t{0}),
            sexp(
              al_sym(">"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sh")),
                int64_t{32}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("epfd"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sh")), int64_t{8})
          )
        )
      )
    )
  );
}

/// Emit the idle slab reclamation path.
// local
[[nodiscard]] AlVal xa_acr_rt_core_slab_idle() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_slab_reclaim_idle",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("wseq_s"), al_sym("i64")),
        sexp(al_sym("dl"), al_sym("i64"))
      ),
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_enabled")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_acr_msg_pool_trim_idle",
            al_sym("w"),
            al_sym("wseq_s"),
            al_sym("dl"),
            int64_t{-1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_old_pool_trim_idle",
            al_sym("w"),
            al_sym("wseq_s"),
            al_sym("dl"),
            int64_t{-1}
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ssz"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stack_bytes")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_bytes")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("slot_sz"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("ssz"), al_sym("nsz")),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                int64_t{16384},
                int64_t{12288}
              )
            )
          ),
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
          sexp(
            al_sym("nw_r"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("keep"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("pcap"), int64_t{16}),
              int64_t{0},
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nw_r"), int64_t{16}),
                sexp(al_sym("shl"), al_sym("nw_r"), int64_t{2}),
                int64_t{64}
              )
            )
          ),
          sexp(al_sym("warm"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_slab_warm_count")),
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_slab_lock")),
          sexp(al_sym("gb"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_slab_batches")),
          sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_slab_free")),
          sexp(
            al_sym("sp_buf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{256}))
          ),
          sexp(al_sym("epfd"), al_sym("i64"), int64_t{-1}),
          sexp(al_sym("trim_ok"), al_sym("i64"), int64_t{0})
        ),
        al_unquote(xa_acr_rt_core_idle_epfd()),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("pcap"), int64_t{16}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mslot"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48}),
                  int64_t{124064}
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym(">"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("mslot")),
                    int64_t{8}
                  ),
                  al_sym("pcap")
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
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("mslot")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("nxt"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("b")), int64_t{112})
                  ),
                  sexp(
                    al_sym("s0"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("b"), al_sym("ssz")), int64_t{2560})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("mslot")),
                  int64_t{0},
                  al_sym("nxt")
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
                  al_sym("call-void"),
                  "rt_acr_madvise_inward",
                  al_sym("s0"),
                  sexp(al_sym("+"), al_sym("s0"), al_sym("slot_sz"))
                ),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
                sexp(al_sym("call-void"), "rt_acr_slab_cold_push_locked", al_sym("s0")),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym(">"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("warm")),
                int64_t{0}
              ),
              al_sym("keep")
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_batches")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("set!"), al_sym("trim_ok"), sexp(al_sym("call"), "rt_acr_slab_trim_ready"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("trim_ok"), int64_t{0}),
            sexp(
              al_sym(">"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("warm")),
                int64_t{0}
              ),
              al_sym("keep")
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
            al_sym("let"),
            sexp(
              sexp(al_sym("batch"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("cnt"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{32}
                  ),
                  al_sym("wseq_s")
                ),
                sexp(
                  al_sym(">"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("warm")),
                    int64_t{0}
                  ),
                  al_sym("keep")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("batch"),
                sexp(
                  al_sym("call"),
                  "rt_acr_slab_detach_excess",
                  al_sym("gb"),
                  al_sym("fp"),
                  al_sym("keep")
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("batch"), int64_t{0}),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("cur"), al_sym("i64"), al_sym("batch"))),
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
                        int64_t{112}
                      )
                    ),
                    sexp(
                      al_sym("s0"),
                      al_sym("i64"),
                      sexp(al_sym("-"), sexp(al_sym("-"), al_sym("cur"), al_sym("ssz")), int64_t{2560})
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_madvise_inward",
                    al_sym("s0"),
                    sexp(al_sym("+"), al_sym("s0"), al_sym("slot_sz"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("cnt"), int64_t{32}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("storex"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("sp_buf")),
                        al_sym("cnt"),
                        int64_t{8},
                        int64_t{0},
                        al_sym("s0")
                      ),
                      sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
                      sexp(al_sym("call-void"), "rt_acr_slab_cold_push_locked", al_sym("s0")),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("j"), al_sym("cnt")),
                    sexp(
                      al_sym("call-void"),
                      "rt_acr_slab_cold_push_locked",
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("sp_buf")),
                        al_sym("j"),
                        int64_t{8},
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  )
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("tlk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_tcp_lock")),
            sexp(al_sym("tgb"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_tcp_batches")),
            sexp(
              al_sym("keep_b"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("pcap"), int64_t{16}),
                int64_t{0},
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("nw_r"), int64_t{16}),
                  sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("nw_r"), int64_t{15}), int64_t{4}),
                  int64_t{2}
                )
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("trim_ok"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tgb")),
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
              al_sym("let"),
              sexp(sexp(al_sym("tb"), al_sym("i64"), int64_t{0})),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("tlk")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{32}
                  ),
                  al_sym("wseq_s")
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("prev"), al_sym("i64"), int64_t{0}),
                    sexp(
                      al_sym("cur"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tgb")), int64_t{0})
                    ),
                    sexp(al_sym("seen"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                      sexp(al_sym("<"), al_sym("seen"), al_sym("keep_b"))
                    ),
                    sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
                    sexp(
                      al_sym("set!"),
                      al_sym("cur"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{122952})),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("seen"), sexp(al_sym("+"), al_sym("seen"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{122992})),
                          int64_t{0}
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("nxt"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{122952})),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("tgb")),
                          int64_t{0},
                          al_sym("nxt")
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("prev"), int64_t{122952})),
                          int64_t{0},
                          al_sym("nxt")
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{122952})),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(al_sym("set!"), al_sym("tb"), al_sym("cur"))
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("tlk")),
              sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tb"), int64_t{0}), sexp(al_sym("break"))),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("c"), al_sym("i64"), al_sym("tb"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("c"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("nx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("c"), int64_t{122944})),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_acr_tc_drop_cold_pages", al_sym("c")),
                    sexp(al_sym("set!"), al_sym("c"), al_sym("nx"))
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tb"), int64_t{122992})),
                int64_t{0},
                int64_t{1}
              ),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("tlk")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tail"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tgb")), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("tail"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tgb")),
                    int64_t{0},
                    al_sym("tb")
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tail"), int64_t{122952})),
                          int64_t{0}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("tail"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tail"), int64_t{122952})),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tail"), int64_t{122952})),
                      int64_t{0},
                      al_sym("tb")
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("tlk"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("trim_ok"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("<="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("warm")),
                  int64_t{0}
                ),
                al_sym("keep")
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
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_trim_ns")),
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_msg_pool_trim_idle",
          al_sym("w"),
          al_sym("wseq_s"),
          al_sym("dl"),
          al_sym("epfd")
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_old_pool_trim_idle",
          al_sym("w"),
          al_sym("wseq_s"),
          al_sym("dl"),
          al_sym("epfd")
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_nur_pool_trim_idle",
          al_sym("w"),
          al_sym("wseq_s"),
          al_sym("dl"),
          al_sym("epfd")
        )
      )
    )
  ));
}

/// Emit batch and TC acquisition plus cold-page advice.
// local
[[nodiscard]] AlVal xa_acr_rt_core_tc_pool_get() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_glob_pop",
      sexp(
        sexp(al_sym("fp"), al_sym("i64")),
        sexp(al_sym("gbatch"), al_sym("i64")),
        sexp(al_sym("link"), al_sym("i64")),
        sexp(al_sym("blink"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("h"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fp")),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("h"), al_sym("link"))),
                int64_t{0}
              )
            ),
            sexp(al_sym("ret"), al_sym("h"))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("gbatch")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("b"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("gbatch")),
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), al_sym("blink"))),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("fp")),
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), al_sym("link"))),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tc_bump",
      sexp(sexp(al_sym("cp"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{0}, int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                int64_t{0}
              )
            ),
            sexp(al_sym("slot"), al_sym("i64"), sexp(al_sym("and"), al_sym("cur"), int64_t{63}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("cur"), int64_t{0}),
              sexp(al_sym("=="), al_sym("slot"), int64_t{32})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("_old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
            sexp(
              al_sym("cas"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cp")),
              int64_t{0},
              al_sym("cur"),
              sexp(al_sym("+"), al_sym("cur"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              al_sym("ok"),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), al_sym("cur"), al_sym("slot")),
                  sexp(al_sym("*"), al_sym("slot"), int64_t{135168})
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tc_get_ex",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_tcp_lock")),
          sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_tcp_free")),
          sexp(al_sym("batches"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_tcp_batches")),
          sexp(al_sym("cp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_tcp_cur")),
          sexp(
            al_sym("mw"),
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
            al_sym("mslot"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
                int64_t{124088}
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_mag_pop",
                  al_sym("mslot"),
                  int64_t{122944},
                  int64_t{122952},
                  al_sym("lk"),
                  al_sym("batches")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("tc"), int64_t{0})
            )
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
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("batches")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_tc_bump", al_sym("cp")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("tc"), int64_t{1})
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_glob_pop",
                al_sym("fp"),
                al_sym("batches"),
                int64_t{122944},
                int64_t{122952}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(al_sym("ret"), al_sym("tc"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_tc_bump", al_sym("cp")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(al_sym("ret"), al_sym("tc"), int64_t{1})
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
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_growing")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_growing")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      int64_t{4325376},
                      int64_t{3},
                      int64_t{34},
                      int64_t{-1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_growing")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                    sexp(al_sym("ret"), int64_t{0}, int64_t{0})
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(
                    al_sym("acr-lib"),
                    sexp(
                      al_sym("call-void"),
                      "rt_acr_lib_track",
                      al_sym("m"),
                      sexp(al_sym("or"), int64_t{4325376}, sexp(al_sym("shl"), int64_t{1}, int64_t{62}))
                    )
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cp")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("m"), int64_t{1})
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(al_sym("ret"), al_sym("m"), int64_t{1})
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("spn"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_growing")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("spn"), int64_t{64}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("spin-hint")),
                  sexp(al_sym("set!"), al_sym("spn"), sexp(al_sym("+"), al_sym("spn"), int64_t{1}))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("sched_yield")),
                  sexp(al_sym("set!"), al_sym("spn"), int64_t{0})
                )
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk"))
        ),
        sexp(al_sym("ret"), int64_t{0}, int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tc_get",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("_fresh"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_acr_tc_get_ex"),
        sexp(al_sym("ret"), al_sym("tc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_madvise_pages",
      sexp(
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64")),
        sexp(al_sym("pg"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("-"), al_sym("pg"), int64_t{1})),
              sexp(al_sym("-"), int64_t{0}, al_sym("pg"))
            )
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("hi"), sexp(al_sym("-"), int64_t{0}, al_sym("pg")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("a"), al_sym("b")),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("call"),
            "rt_acr_madvise",
            al_sym("a"),
            sexp(al_sym("-"), al_sym("b"), al_sym("a")),
            int64_t{4}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_pagesz",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pg"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_pgsz")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("pg"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("pg"), sexp(al_sym("call"), "rt_acr_probe_pagesz")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_pgsz")),
              int64_t{0},
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("pg"), int64_t{0}),
                int64_t{-1},
                al_sym("pg")
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("pg"), int64_t{0}),
            int64_t{0},
            al_sym("pg")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_madvise_inward",
      sexp(sexp(al_sym("lo"), al_sym("i64")), sexp(al_sym("hi"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("pg"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("impl"),
          sexp(al_sym("apple"), sexp(al_sym("set!"), al_sym("pg"), int64_t{16384})),
          sexp(
            al_sym("portable"),
            sexp(al_sym("set!"), al_sym("pg"), sexp(al_sym("call"), "rt_acr_pagesz"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_acr_madvise_pages", al_sym("lo"), al_sym("hi"), al_sym("pg"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tc_drop_cold_pages",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("pg"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("room"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("u<"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69936})),
                  int64_t{0}
                ),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69944})),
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
          sexp(al_sym("apple"), sexp(al_sym("set!"), al_sym("pg"), int64_t{16384})),
          sexp(
            al_sym("portable"),
            sexp(al_sym("set!"), al_sym("pg"), sexp(al_sym("call"), "rt_acr_pagesz"))
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("pg"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("room"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_acr_madvise_pages",
              al_sym("tc"),
              sexp(al_sym("+"), al_sym("tc"), int64_t{69632}),
              al_sym("pg")
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_madvise_pages",
              sexp(al_sym("+"), al_sym("tc"), int64_t{73760}),
              sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
              al_sym("pg")
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_madvise_pages",
            al_sym("tc"),
            sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
            al_sym("pg")
          )
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Emit TC pooling, acquisition policy, and state snapshots.
// local
[[nodiscard]] AlVal xa_acr_rt_core_tc_pool_state() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_tc_put",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_tcp_lock")),
          sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_tcp_free")),
          sexp(
            al_sym("mw"),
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
            al_sym("mslot"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
                int64_t{124088}
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
            sexp(
              al_sym(">="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_cache")),
                int64_t{0}
              ),
              int64_t{64}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("mslot"), int64_t{24}))
              ),
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{0}),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("d"), int64_t{-16}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, int64_t{0}),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_attached")),
                  int64_t{0},
                  al_sym("d")
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("d"))
            )
          ),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_attached")),
            int64_t{0},
            int64_t{-1}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{123000})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_pool_cap")),
              int64_t{0}
            ),
            int64_t{16}
          ),
          sexp(al_sym("call-void"), "rt_acr_tc_drop_cold_pages", al_sym("tc"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_acr_mag_push",
              al_sym("mslot"),
              al_sym("tc"),
              int64_t{122944},
              int64_t{122952},
              al_sym("lk"),
              sexp(al_sym("sym-addr"), "acr_tcp_batches")
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122944})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("fp")),
          int64_t{0},
          al_sym("tc")
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tc_fresh",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("fresh"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_acr_tc_alloc_ex"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("fresh"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_clear_tc", al_sym("tc"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{0},
          al_sym("tc")
        ),
        sexp(al_sym("ret"), al_sym("tc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tc_alloc_ex",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("fresh"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_acr_tc_get_ex"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("fresh"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("mslot"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_acr_mag_slot", int64_t{124088})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
                  sexp(
                    al_sym(">="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_cache")),
                      int64_t{0}
                    ),
                    int64_t{64}
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("dp"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("mslot"), int64_t{24}))
                    ),
                    sexp(
                      al_sym("d"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{0}),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("d"), int64_t{16}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, int64_t{0}),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_attached")),
                        int64_t{0},
                        al_sym("d")
                      )
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("d"))
                  )
                ),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_attached")),
                  int64_t{0},
                  int64_t{1}
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("tc"), al_sym("fresh"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tc_alloc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("_fresh"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_acr_tc_alloc_ex"),
        sexp(al_sym("ret"), al_sym("tc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_fn_needs_tc",
      sexp(sexp(al_sym("fn"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("obj"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fn")), int64_t{4})
          ),
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
          sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump")))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                sexp(al_sym("u>="), al_sym("obj"), al_sym("ns")),
                sexp(al_sym("u<"), al_sym("obj"), al_sym("hp"))
              ),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                sexp(al_sym("u>="), al_sym("obj"), al_sym("os")),
                sexp(al_sym("u<"), al_sym("obj"), al_sym("ob"))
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
      "rt_acr_tc_clean",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc")))),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{208}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{200}),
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
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{65472}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{65496}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{69632}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{70040}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{70056}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{70064}),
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
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{122904}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{122984}),
                int64_t{0}
              )
            ),
            int64_t{0},
            int64_t{1}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tc_snapshot",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("restore"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("restore"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("b")),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122880})),
            int64_t{112}
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), int64_t{112})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{8})),
            int64_t{504}
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), int64_t{616})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63392})),
            int64_t{32}
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), int64_t{648})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65472})),
            int64_t{64}
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), int64_t{712})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
            int64_t{168}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122880})),
            sexp(al_sym("i64->ptr"), al_sym("b")),
            int64_t{112}
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{8})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), int64_t{112})),
            int64_t{504}
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63392})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), int64_t{616})),
            int64_t{32}
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65472})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), int64_t{648})),
            int64_t{64}
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), int64_t{712})),
            int64_t{168}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{0},
            al_sym("tc")
          )
        )
      )
    )
  );
}

/// Emit allocation and recycling for compact parked-actor blocks.
// local
[[nodiscard]] AlVal xa_acr_rt_core_compact_blocks() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_cblk_alloc",
      sexp(sexp(al_sym("cls"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cblk_lock")),
          sexp(
            al_sym("fp"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "acr_cblk_free"),
              sexp(al_sym("shl"), al_sym("cls"), int64_t{3})
            )
          ),
          sexp(
            al_sym("gb"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "acr_cblk_batches"),
              sexp(al_sym("shl"), al_sym("cls"), int64_t{3})
            )
          ),
          sexp(
            al_sym("bsz"),
            al_sym("i64"),
            sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("cls"), int64_t{1}), int64_t{6})
          ),
          sexp(
            al_sym("mw"),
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
            al_sym("stc"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("mslot"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("stc"), int64_t{0}),
              sexp(
                al_sym("+"),
                al_sym("stc"),
                sexp(al_sym("+"), int64_t{124128}, sexp(al_sym("shl"), al_sym("cls"), int64_t{4}))
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mb"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_mag_pop",
                  al_sym("mslot"),
                  int64_t{0},
                  int64_t{8},
                  al_sym("lk"),
                  al_sym("gb")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mb"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("mb"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("cls"), int64_t{31}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ub"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_mag_pop",
                      sexp(al_sym("+"), al_sym("mslot"), int64_t{16}),
                      int64_t{0},
                      int64_t{8},
                      al_sym("lk"),
                      sexp(al_sym("+"), al_sym("gb"), int64_t{8})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("ub"), int64_t{0}),
                  sexp(al_sym("ret"), al_sym("ub"))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("bp"), al_sym("i64"), sexp(al_sym("+"), al_sym("stc"), int64_t{124640})),
                sexp(
                  al_sym("p"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("p"), int64_t{0}),
                  sexp(
                    al_sym("u>"),
                    sexp(al_sym("+"), al_sym("p"), al_sym("bsz")),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("m"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("mmap"),
                        int64_t{0},
                        int64_t{262144},
                        int64_t{3},
                        int64_t{32802},
                        int64_t{-1},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("p"), al_sym("m")),
                  sexp(
                    al_sym("impl"),
                    sexp(
                      al_sym("acr-lib"),
                      sexp(al_sym("call-void"), "rt_acr_lib_track", al_sym("m"), int64_t{262144})
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("bp")),
                    int64_t{8},
                    sexp(al_sym("+"), al_sym("m"), int64_t{262144})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("bp")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("p"), al_sym("bsz"))
              ),
              sexp(al_sym("ret"), al_sym("p"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("gbk"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_glob_pop",
                al_sym("fp"),
                al_sym("gb"),
                int64_t{0},
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("gbk"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(al_sym("ret"), al_sym("gbk"))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cblk_ptr")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("e"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cblk_end")),
                int64_t{0}
              )
            ),
            sexp(al_sym("drop_m"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("p"), int64_t{0}),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p"), al_sym("bsz")), al_sym("e"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      int64_t{1048576},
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
                    sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
                sexp(
                  al_sym("set!"),
                  al_sym("p"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cblk_ptr")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("e"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cblk_end")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("p"), int64_t{0}),
                    sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("p"), al_sym("bsz")), al_sym("e"))
                  ),
                  sexp(al_sym("set!"), al_sym("drop_m"), al_sym("m")),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("p"), al_sym("m")),
                    sexp(
                      al_sym("impl"),
                      sexp(
                        al_sym("acr-lib"),
                        sexp(al_sym("call-void"), "rt_acr_lib_track", al_sym("m"), int64_t{1048576})
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cblk_end")),
                      int64_t{0},
                      sexp(al_sym("+"), al_sym("m"), int64_t{1048576})
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cblk_ptr")),
            int64_t{0},
            sexp(al_sym("+"), al_sym("p"), al_sym("bsz"))
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("drop_m"), int64_t{0}),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("drop_m"), int64_t{1048576})
          ),
          sexp(al_sym("ret"), al_sym("p"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_cblk_pop_free",
      sexp(sexp(al_sym("cls"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cblk_lock")),
          sexp(
            al_sym("fp"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "acr_cblk_free"),
              sexp(al_sym("shl"), al_sym("cls"), int64_t{3})
            )
          ),
          sexp(
            al_sym("gb"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "acr_cblk_batches"),
              sexp(al_sym("shl"), al_sym("cls"), int64_t{3})
            )
          ),
          sexp(
            al_sym("mslot"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_mag_slot",
              sexp(al_sym("+"), int64_t{124128}, sexp(al_sym("shl"), al_sym("cls"), int64_t{4}))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mb"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_mag_pop",
                  al_sym("mslot"),
                  int64_t{0},
                  int64_t{8},
                  al_sym("lk"),
                  al_sym("gb")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mb"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("mb"))
            )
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
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("gb")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("gbk"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_glob_pop",
                al_sym("fp"),
                al_sym("gb"),
                int64_t{0},
                int64_t{8}
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
          sexp(al_sym("ret"), al_sym("gbk"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_cblk_shrink",
      sexp(
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("ncls"), al_sym("i64")),
        sexp(al_sym("used_bytes"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cls"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("b")), int64_t{0})
          ),
          sexp(
            al_sym("bp"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_mag_slot", int64_t{124640})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("bp"), int64_t{0}),
            sexp(al_sym("<"), al_sym("ncls"), int64_t{0}),
            sexp(al_sym(">="), al_sym("ncls"), al_sym("cls"))
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("newest"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0}),
                  sexp(
                    al_sym("+"),
                    al_sym("b"),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("cls"), int64_t{1}), int64_t{6})
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("mslot"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_mag_slot",
                sexp(al_sym("+"), int64_t{124128}, sexp(al_sym("shl"), al_sym("ncls"), int64_t{4}))
              )
            ),
            sexp(
              al_sym("has_free"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("sym-addr"), "acr_cblk_batches"),
                          sexp(al_sym("shl"), al_sym("ncls"), int64_t{3})
                        )
                      ),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("sym-addr"), "acr_cblk_free"),
                          sexp(al_sym("shl"), al_sym("ncls"), int64_t{3})
                        )
                      ),
                      int64_t{0}
                    ),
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
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("has_free"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("b")), int64_t{16}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nb"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_acr_cblk_pop_free", al_sym("ncls"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("nb"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), al_sym("nb")),
                    sexp(al_sym("i64->ptr"), al_sym("b")),
                    al_sym("used_bytes")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("nb")),
                    int64_t{0},
                    al_sym("ncls")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{248},
                    al_sym("nb")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("newest"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("bp")),
                      int64_t{0},
                      al_sym("b")
                    ),
                    sexp(al_sym("call-void"), "rt_acr_cblk_free", al_sym("b"))
                  ),
                  sexp(al_sym("ret"))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("newest"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("bp")),
                int64_t{0},
                sexp(
                  al_sym("+"),
                  al_sym("b"),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("ncls"), int64_t{1}), int64_t{6})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("b")),
                int64_t{0},
                al_sym("ncls")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_cblk_free",
      sexp(sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cls"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("b")), int64_t{0})
          ),
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cblk_lock")),
          sexp(
            al_sym("fp"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "acr_cblk_free"),
              sexp(al_sym("shl"), al_sym("cls"), int64_t{3})
            )
          ),
          sexp(
            al_sym("mw"),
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
            al_sym("mslot"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
                sexp(al_sym("+"), int64_t{124128}, sexp(al_sym("shl"), al_sym("cls"), int64_t{4}))
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_acr_mag_push",
              al_sym("mslot"),
              al_sym("b"),
              int64_t{0},
              int64_t{8},
              al_sym("lk"),
              sexp(
                al_sym("+"),
                sexp(al_sym("sym-addr"), "acr_cblk_batches"),
                sexp(al_sym("shl"), al_sym("cls"), int64_t{3})
              )
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("b")),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("fp")),
          int64_t{0},
          al_sym("b")
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
      )
    )
  );
}

/// Emit the per-worker message-node magazine: a lock-free [head, count] list at sched TC+127600 that refills from
/// and spills to acr_msg_batches in B-node batches (B = 32 x 4 KiB on x86-64, 8 x 16 KiB on AArch64), so steady fanout
/// takes acr_msg_lock once per B nodes. A magazine keeps at most 2B nodes (256 KiB) warm per worker and is never trimmed;
/// the global pool counts only nodes on acr_msg_head and acr_msg_batches (acr_msg_cnt = |head| + B * |batches|).
// local
[[nodiscard]] AlVal xa_acr_rt_core_msg_mag() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_msg_mag",
      sexp(sexp(al_sym("cap"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("cap"), int64_t{512}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(al_sym("tailcall"), "rt_acr_mag_slot", int64_t{127600})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_msg_node_init",
      sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("nsz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("n")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("n")),
        int64_t{8},
        al_sym("nsz")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("n")),
        int64_t{16},
        int64_t{0}
      ),
      sexp(al_sym("ret"), al_sym("n"))
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_msg_refill",
      sexp(sexp(al_sym("ms"), al_sym("i64")), sexp(al_sym("nsz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_lock")),
          sexp(al_sym("hd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_head")),
          sexp(al_sym("gb"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_batches")),
          sexp(al_sym("ca"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_cnt")),
          sexp(al_sym("ga"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_gact")),
          sexp(
            al_sym("bsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{8},
              int64_t{32}
            )
          ),
          sexp(al_sym("fst"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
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
                sexp(al_sym("i64->ptr"), al_sym("gb")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("hd")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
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
          al_sym("set!"),
          al_sym("fst"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("gb")), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("fst"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("gb")),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fst")), int64_t{8})
            ),
            sexp(al_sym("set!"), al_sym("n"), al_sym("bsz"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
              ),
              sexp(al_sym("lst"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("fst"), al_sym("cur")),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                sexp(al_sym("<"), al_sym("n"), al_sym("bsz"))
              ),
              sexp(al_sym("set!"), al_sym("lst"), al_sym("cur")),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("lst"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("lst")),
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hd")),
              int64_t{0},
              al_sym("cur")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ca")),
              int64_t{0},
              sexp(
                al_sym("-"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ca")), int64_t{0}),
                al_sym("n")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ga")),
              int64_t{0},
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ga")), int64_t{0}),
                int64_t{1}
              )
            )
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
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ms")),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fst")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ms")),
          int64_t{8},
          sexp(al_sym("-"), al_sym("n"), int64_t{1})
        ),
        sexp(al_sym("tailcall"), "rt_acr_msg_node_init", al_sym("fst"), al_sym("nsz"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_msg_spill",
      sexp(
        sexp(al_sym("ms"), al_sym("i64")),
        sexp(al_sym("cap"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ms")), int64_t{0})
          ),
          sexp(
            al_sym("lst"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ms")), int64_t{0})
          ),
          sexp(
            al_sym("bsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{8},
              int64_t{32}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_lock")),
          sexp(al_sym("ca"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_cnt"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("bsz")),
          sexp(
            al_sym("set!"),
            al_sym("lst"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("lst")), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ms")),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("lst")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ms")),
          int64_t{8},
          sexp(
            al_sym("-"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ms")), int64_t{8}),
            al_sym("bsz")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("lst")),
          int64_t{0},
          int64_t{0}
        ),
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
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ca")), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("cnt"), al_sym("bsz")), al_sym("cap")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("gb"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_batches")),
                sexp(al_sym("ga"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_gact"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("b")),
                int64_t{8},
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("gb")), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("gb")),
                int64_t{0},
                al_sym("b")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ca")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("cnt"), al_sym("bsz"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ga")),
                int64_t{0},
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ga")), int64_t{0}),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("lk")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            )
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
          al_sym("while"),
          sexp(al_sym("!="), al_sym("b"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nx"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("b")), int64_t{0})
              )
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("b"), al_sym("nsz")),
            sexp(al_sym("set!"), al_sym("b"), al_sym("nx"))
          )
        )
      )
    )
  );
}

/// Emit ACR-dedicated message-node pool (page-size-aware 16 MiB default cap, overridable via
/// ALIEN_ACR_MSG_POOL_CAP) and wire encoder so high-fanout non-immediate bursts reuse nodes without
/// 256-node munmap TLB shootdowns or touching stock w2_par.
// local
[[nodiscard]] AlVal xa_acr_rt_core_msg_pool() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_msg_alloc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16384},
              int64_t{4096}
            )
          ),
          sexp(
            al_sym("raw_cap"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_cap")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("raw_cap"), int64_t{0}),
              sexp(al_sym("-"), al_sym("raw_cap"), int64_t{1}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                int64_t{1024},
                int64_t{4096}
              )
            )
          ),
          sexp(al_sym("ms"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_msg_mag", al_sym("cap")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ms"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ms")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("h"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ms")),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("h")), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ms")),
                  int64_t{8},
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ms")), int64_t{8}),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("tailcall"), "rt_acr_msg_node_init", al_sym("h"), al_sym("nsz"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("r"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_acr_msg_refill", al_sym("ms"), al_sym("nsz"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("r"))
              )
            )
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
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_head")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_batches")),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_lock")),
                sexp(al_sym("n"), al_sym("i64"), int64_t{0})
              ),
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
                al_sym("set!"),
                al_sym("n"),
                sexp(
                  al_sym("call"),
                  "rt_acr_glob_pop",
                  sexp(al_sym("sym-addr"), "acr_msg_head"),
                  sexp(al_sym("sym-addr"), "acr_msg_batches"),
                  int64_t{0},
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("n"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("ca"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_cnt")),
                    sexp(al_sym("ga"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_gact"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ca")),
                    int64_t{0},
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ca")), int64_t{0}),
                      int64_t{1}
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ga")),
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ga")), int64_t{0}),
                      int64_t{1}
                    )
                  )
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
                sexp(al_sym("!="), al_sym("n"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_acr_msg_node_init", al_sym("n"), al_sym("nsz"))
              )
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_acr_msg_alloc_fresh",
          al_sym("ms"),
          al_sym("cap"),
          al_sym("nsz")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_msg_alloc_fresh",
      sexp(
        sexp(al_sym("ms"), al_sym("i64")),
        sexp(al_sym("cap"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nsh"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("nsz"), int64_t{16384}),
              int64_t{14},
              int64_t{12}
            )
          ),
          sexp(al_sym("nper"), al_sym("i64"), sexp(al_sym("shr"), int64_t{65536}, al_sym("nsh"))),
          sexp(
            al_sym("bm"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              int64_t{65536},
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
            sexp(al_sym("<="), al_sym("bm"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("bm"), int64_t{-4096})
          ),
          sexp(al_sym("tailcall"), "rt_w2p_msg_alloc", int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{1})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), sexp(al_sym("-"), al_sym("nper"), int64_t{1})),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("bm"), sexp(al_sym("shl"), al_sym("k"), al_sym("nsh")))
              ),
              int64_t{0},
              sexp(
                al_sym("+"),
                al_sym("bm"),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("k"), int64_t{1}), al_sym("nsh"))
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ms"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ms")),
              int64_t{0},
              sexp(al_sym("+"), al_sym("bm"), al_sym("nsz"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ms")),
              int64_t{8},
              sexp(al_sym("-"), al_sym("nper"), int64_t{1})
            ),
            sexp(al_sym("tailcall"), "rt_acr_msg_node_init", al_sym("bm"), al_sym("nsz"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_lock")),
            sexp(al_sym("hd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_head")),
            sexp(al_sym("ca"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_cnt"))
          ),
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
                al_sym("cnt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ca")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("+"), al_sym("cnt"), sexp(al_sym("-"), al_sym("nper"), int64_t{1})),
                al_sym("cap")
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("ga"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_gact"))),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("bm"), sexp(al_sym("-"), int64_t{65536}, al_sym("nsz")))
                  ),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("hd")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("bm"), al_sym("nsz"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ca")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("cnt"), sexp(al_sym("-"), al_sym("nper"), int64_t{1}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ga")),
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ga")), int64_t{0}),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("lk")),
                  int64_t{0},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("lk")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  sexp(al_sym("+"), al_sym("bm"), al_sym("nsz")),
                  sexp(al_sym("-"), int64_t{65536}, al_sym("nsz"))
                )
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_acr_msg_node_init", al_sym("bm"), al_sym("nsz"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_msg_free",
      sexp(sexp(al_sym("msg"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("msg"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("fl"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("msg")),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("ab"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("msg")), int64_t{8})
          ),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16384},
              int64_t{4096}
            )
          ),
          sexp(
            al_sym("raw_cap"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_cap")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("raw_cap"), int64_t{0}),
              sexp(al_sym("-"), al_sym("raw_cap"), int64_t{1}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                int64_t{1024},
                int64_t{4096}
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
              sexp(al_sym("and"), al_sym("fl"), int64_t{3746994889972252672LL}),
              int64_t{0}
            ),
            sexp(al_sym("=="), al_sym("ab"), al_sym("nsz"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ms"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_msg_mag", al_sym("cap")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ms"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ms")), int64_t{8}),
                      int64_t{1}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("msg")),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ms")), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ms")),
                  int64_t{0},
                  al_sym("msg")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ms")),
                  int64_t{8},
                  al_sym("c")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    al_sym("c"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                      int64_t{16},
                      int64_t{64}
                    )
                  ),
                  sexp(al_sym("ret"))
                ),
                sexp(al_sym("tailcall"), "rt_acr_msg_spill", al_sym("ms"), al_sym("cap"), al_sym("nsz"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_lock")),
                sexp(al_sym("hd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_head")),
                sexp(al_sym("ca"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_cnt"))
              ),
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
                    al_sym("cnt"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ca")), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("cnt"), al_sym("cap")),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("ga"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_gact"))),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("msg")),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("hd")),
                      int64_t{0},
                      al_sym("msg")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ca")),
                      int64_t{0},
                      sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ga")),
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ga")), int64_t{0}),
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("lk")),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(al_sym("ret"))
                  )
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("lk")),
                int64_t{0},
                int64_t{0}
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_msg_free", al_sym("msg"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_wire_encode",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("is_remote"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_ext_bytes_prescan_no_host",
        sexp(al_sym("val->i64"), al_sym("v"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("msg"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_msg_alloc"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("msg"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("est"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{56}))
            ),
            sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est")))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{0}, al_sym("msg")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{8}, int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("ep"),
            int64_t{16},
            sexp(
              al_sym("-"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("msg")), int64_t{8}),
              int64_t{24}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("ep"),
            int64_t{24},
            sexp(al_sym("and"), al_sym("is_remote"), int64_t{255})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{32}, int64_t{1}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{40}, int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("ep"),
            int64_t{48},
            sexp(al_sym("shr"), al_sym("is_remote"), int64_t{8})
          ),
          sexp(al_sym("call-void"), "rt_w2p_enc_val", al_sym("est"), al_sym("v"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ep2"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
              sexp(
                al_sym("fmsg"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep2"), int64_t{0})
              ),
              sexp(
                al_sym("used"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep2"), int64_t{8})
              ),
              sexp(
                al_sym("ek"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep2"), int64_t{40})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("fmsg"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("old_fl"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("fmsg")),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("fmsg")),
                  int64_t{16},
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("and"), al_sym("old_fl"), sexp(al_sym("shl"), int64_t{1}, int64_t{60})),
                    al_sym("used")
                  )
                ),
                sexp(al_sym("ret"), al_sym("fmsg"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ek"), int64_t{1}),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ek"), int64_t{2}),
                sexp(al_sym("call-void"), "rt_gc_oom"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ek"), int64_t{3}),
                  sexp(al_sym("call-void"), "rt_sb_stack_err"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ek"), int64_t{4}),
                    sexp(al_sym("call-void"), "rt_sandbox_fuel_err"),
                    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_unser"))
                  )
                )
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    )
  );
}

/// Emit ACR message-node pool shutdown drain (no-TC, for --acr --lib) and the hysteresis-gated idle trimmer.
// local
[[nodiscard]] AlVal xa_acr_rt_core_msg_pool_maint() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_msg_pool_drain",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16384},
              int64_t{4096}
            )
          ),
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_lock"))
          ),
          sexp(al_sym("hd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_head")),
          sexp(al_sym("gb"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_batches")),
          sexp(al_sym("cur"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("bat"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(al_sym("xchg"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{1}),
            int64_t{0}
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("lp"), int64_t{0}),
              int64_t{0}
            ),
            sexp(al_sym("spin-hint"))
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("cur"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
        ),
        sexp(
          al_sym("set!"),
          al_sym("bat"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("gb")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("hd")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("gb")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_cnt")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_gact")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_trim_act")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_trim_ns")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("bat"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nb"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bat")), int64_t{8})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("bat"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nx"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bat")), int64_t{0})
                  )
                ),
                sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("bat"), al_sym("nsz")),
                sexp(al_sym("set!"), al_sym("bat"), al_sym("nx"))
              )
            ),
            sexp(al_sym("set!"), al_sym("bat"), al_sym("nb"))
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
            sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("cur"), al_sym("nsz")),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_msg_trim_ready",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_gact")),
              int64_t{0}
            )
          ),
          sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_trim_ns")),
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
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_trim_act")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_trim_act")),
              int64_t{0},
              al_sym("act")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_trim_ns")),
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
            sexp(al_sym(">="), sexp(al_sym("-"), al_sym("now"), al_sym("ts")), int64_t{250000000}),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_msg_trim_due",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("keep"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{64},
              int64_t{256}
            )
          ),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_trim_ns")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("ts"), int64_t{0}),
            sexp(
              al_sym("<="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_cnt")),
                int64_t{0}
              ),
              al_sym("keep")
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
            sexp(al_sym("due"), al_sym("i64"), sexp(al_sym("+"), al_sym("ts"), int64_t{251000000}))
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
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_msg_trim_detach",
      sexp(sexp(al_sym("keep"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_lock")),
          sexp(al_sym("hd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_head")),
          sexp(al_sym("gb"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_batches")),
          sexp(al_sym("ca"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_cnt")),
          sexp(al_sym("batch"), al_sym("i64"), int64_t{0})
        ),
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
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ca")), int64_t{0})
            ),
            sexp(
              al_sym("b"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("gb")), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("cnt"), al_sym("keep")),
              sexp(al_sym("!="), al_sym("b"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("gb")),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("b")), int64_t{8})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ca")),
                int64_t{0},
                sexp(
                  al_sym("-"),
                  al_sym("cnt"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                    int64_t{8},
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("lk")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("ret"), al_sym("b"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
              ),
              sexp(al_sym("n"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("cnt"), al_sym("keep")),
                sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                sexp(al_sym("<"), al_sym("n"), int64_t{64})
              ),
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
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{0},
                  al_sym("batch")
                ),
                sexp(al_sym("set!"), al_sym("batch"), al_sym("cur")),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt")),
                sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1})),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hd")),
              int64_t{0},
              al_sym("cur")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ca")),
              int64_t{0},
              al_sym("cnt")
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("lk")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("ret"), al_sym("batch"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_msg_pool_trim_idle",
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
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16384},
              int64_t{4096}
            )
          ),
          sexp(
            al_sym("keep"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{64},
              int64_t{256}
            )
          ),
          sexp(al_sym("ca"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_msg_cnt")),
          sexp(al_sym("done"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ca")),
              int64_t{0}
            ),
            al_sym("keep")
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("call"), "rt_acr_msg_trim_ready"), int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym(">"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ca")),
              int64_t{0}
            ),
            al_sym("keep")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("w"), int64_t{0}),
              sexp(al_sym(">="), al_sym("done"), int64_t{256})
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
              sexp(
                al_sym("batch"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_msg_trim_detach", al_sym("keep"))
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("batch"), int64_t{0}), sexp(al_sym("ret"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("batch"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nxt"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("batch")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("batch"), al_sym("nsz")),
                sexp(al_sym("set!"), al_sym("batch"), al_sym("nxt")),
                sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("+"), al_sym("done"), int64_t{1}))
              )
            )
          )
        )
      )
    )
  );
}

/// Emit the sparse TC encoding used for parked actors.
// local
[[nodiscard]] AlVal xa_acr_rt_core_sparse_snapshot() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_nz_range",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("c"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                al_sym("i"),
                int64_t{8},
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("c"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_snap_nnz",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("+"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("call"),
                "rt_acr_nz_range",
                sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
                int64_t{14}
              ),
              sexp(
                al_sym("call"),
                "rt_acr_nz_range",
                sexp(al_sym("+"), al_sym("tc"), int64_t{8}),
                int64_t{63}
              )
            ),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("call"),
                "rt_acr_nz_range",
                sexp(al_sym("+"), al_sym("tc"), int64_t{63392}),
                int64_t{4}
              ),
              sexp(
                al_sym("call"),
                "rt_acr_nz_range",
                sexp(al_sym("+"), al_sym("tc"), int64_t{65472}),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("call"),
            "rt_acr_nz_range",
            sexp(al_sym("+"), al_sym("tc"), int64_t{69632}),
            int64_t{21}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_spk_pack",
      sexp(
        sexp(al_sym("p"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("bm"), al_sym("i64")),
        sexp(al_sym("bit0"), al_sym("i64")),
        sexp(al_sym("d"), al_sym("i64")),
        sexp(al_sym("lim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("d"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("q"), al_sym("i64"), al_sym("d"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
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
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("v"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("bit"), al_sym("i64"), sexp(al_sym("+"), al_sym("bit0"), al_sym("i"))),
                  sexp(
                    al_sym("wp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      al_sym("bm"),
                      sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("bit"), int64_t{6}), int64_t{3})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("q"), int64_t{8}), al_sym("lim")),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("wp")),
                  int64_t{0},
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wp")), int64_t{0}),
                    sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("bit"), int64_t{63}))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("q")),
                  int64_t{0},
                  al_sym("v")
                ),
                sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{8}))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("q"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_spk_unpack",
      sexp(
        sexp(al_sym("p"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("bm"), al_sym("i64")),
        sexp(al_sym("bit0"), al_sym("i64")),
        sexp(al_sym("q0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("q"), al_sym("i64"), al_sym("q0"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("bit"), al_sym("i64"), sexp(al_sym("+"), al_sym("bit0"), al_sym("i"))),
              sexp(al_sym("sh"), al_sym("i64"), sexp(al_sym("and"), al_sym("bit"), int64_t{63})),
              sexp(al_sym("room"), al_sym("i64"), sexp(al_sym("-"), int64_t{64}, al_sym("sh"))),
              sexp(
                al_sym("take"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), sexp(al_sym("-"), al_sym("n"), al_sym("i")), al_sym("room")),
                  sexp(al_sym("-"), al_sym("n"), al_sym("i")),
                  al_sym("room")
                )
              ),
              sexp(
                al_sym("wv0"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        al_sym("bm"),
                        sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("bit"), int64_t{6}), int64_t{3})
                      )
                    ),
                    int64_t{0}
                  ),
                  al_sym("sh")
                )
              ),
              sexp(
                al_sym("wv"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("take"), int64_t{64}),
                  sexp(
                    al_sym("and"),
                    al_sym("wv0"),
                    sexp(al_sym("-"), sexp(al_sym("shl"), int64_t{1}, al_sym("take")), int64_t{1})
                  ),
                  al_sym("wv0")
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("wv"), int64_t{0}),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                sexp(al_sym("+"), al_sym("i"), sexp(al_sym("ctz"), al_sym("wv"))),
                int64_t{8},
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("q")), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{8})),
              sexp(
                al_sym("set!"),
                al_sym("wv"),
                sexp(al_sym("and"), al_sym("wv"), sexp(al_sym("-"), al_sym("wv"), int64_t{1}))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("take")))
          )
        ),
        sexp(al_sym("ret"), al_sym("q"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_snap_sparse",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("s"), al_sym("i64")),
        sexp(al_sym("restore"), al_sym("i64")),
        sexp(al_sym("lim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("restore"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("s")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("s")),
            int64_t{8},
            int64_t{0}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("d0"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_spk_pack",
                  sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
                  int64_t{14},
                  al_sym("s"),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("s"), int64_t{16}),
                  al_sym("lim")
                )
              ),
              sexp(
                al_sym("d1"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_spk_pack",
                  sexp(al_sym("+"), al_sym("tc"), int64_t{8}),
                  int64_t{63},
                  al_sym("s"),
                  int64_t{14},
                  al_sym("d0"),
                  al_sym("lim")
                )
              ),
              sexp(
                al_sym("d2"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_spk_pack",
                  sexp(al_sym("+"), al_sym("tc"), int64_t{63392}),
                  int64_t{4},
                  al_sym("s"),
                  int64_t{77},
                  al_sym("d1"),
                  al_sym("lim")
                )
              ),
              sexp(
                al_sym("d3"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_spk_pack",
                  sexp(al_sym("+"), al_sym("tc"), int64_t{65472}),
                  int64_t{8},
                  al_sym("s"),
                  int64_t{81},
                  al_sym("d2"),
                  al_sym("lim")
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("call"),
                "rt_acr_spk_pack",
                sexp(al_sym("+"), al_sym("tc"), int64_t{69632}),
                int64_t{21},
                al_sym("s"),
                int64_t{89},
                al_sym("d3"),
                al_sym("lim")
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("q0"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_spk_unpack",
              sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
              int64_t{14},
              al_sym("s"),
              int64_t{0},
              sexp(al_sym("+"), al_sym("s"), int64_t{16})
            )
          ),
          sexp(
            al_sym("q1"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_spk_unpack",
              sexp(al_sym("+"), al_sym("tc"), int64_t{8}),
              int64_t{63},
              al_sym("s"),
              int64_t{14},
              al_sym("q0")
            )
          ),
          sexp(
            al_sym("q2"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_spk_unpack",
              sexp(al_sym("+"), al_sym("tc"), int64_t{63392}),
              int64_t{4},
              al_sym("s"),
              int64_t{77},
              al_sym("q1")
            )
          ),
          sexp(
            al_sym("q3"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_spk_unpack",
              sexp(al_sym("+"), al_sym("tc"), int64_t{65472}),
              int64_t{8},
              al_sym("s"),
              int64_t{81},
              al_sym("q2")
            )
          ),
          sexp(
            al_sym("q4"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_spk_unpack",
              sexp(al_sym("+"), al_sym("tc"), int64_t{69632}),
              int64_t{21},
              al_sym("s"),
              int64_t{89},
              al_sym("q3")
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{0},
          al_sym("tc")
        ),
        sexp(al_sym("ret"), al_sym("q4"))
      )
    )
  );
}

/// Emit stack detachment and restoration routines.
// local
[[nodiscard]] AlVal xa_acr_rt_core_stack_image() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_stk_detach",
      sexp(
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("atc"), al_sym("i64")),
        sexp(al_sym("blk"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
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
            al_sym("top"),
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
              int64_t{2560}
            )
          ),
          sexp(
            al_sym("srsp"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{24}
            )
          ),
          sexp(al_sym("used"), al_sym("i64"), sexp(al_sym("-"), al_sym("top"), al_sym("srsp"))),
          sexp(al_sym("prev"), al_sym("i64"), al_sym("srsp")),
          sexp(
            al_sym("fp"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("srsp"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
                    int64_t{40},
                    int64_t{0}
                  )
                )
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sv"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("atc"), int64_t{122920})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("shl"),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("blk")), int64_t{0}),
                int64_t{1}
              ),
              int64_t{6}
            )
          )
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
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{24}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("atc")),
                int64_t{128}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("used"), int64_t{0}),
            sexp(al_sym(">"), al_sym("used"), int64_t{4096}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("used"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("sv"), al_sym("srsp")),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("sv"), int64_t{48}), al_sym("top"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("fp"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fp"), int64_t{7}), int64_t{0}),
              sexp(al_sym("u<="), al_sym("fp"), al_sym("prev")),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("fp"), int64_t{16}), al_sym("top"))
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("prev"), al_sym("fp")),
          sexp(
            al_sym("set!"),
            al_sym("fp"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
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
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("blk")),
                      int64_t{16}
                    ),
                    int64_t{15}
                  ),
                  int64_t{-16}
                )
              )
            ),
            sexp(
              al_sym("hkey"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("blk")),
                  int64_t{56}
                ),
                int64_t{1099511627775LL}
              )
            ),
            sexp(
              al_sym("hinted"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("blk")),
                  int64_t{56}
                ),
                int64_t{40}
              )
            ),
            sexp(
              al_sym("dend"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_dimg_store",
                al_sym("act"),
                al_sym("atc"),
                al_sym("blk"),
                al_sym("soff"),
                al_sym("srsp"),
                al_sym("used"),
                al_sym("top"),
                sexp(al_sym("+"), al_sym("blk"), al_sym("cap"))
              )
            ),
            sexp(
              al_sym("send"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("dend"), int64_t{0}),
                  sexp(
                    al_sym("u>"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        int64_t{96},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("blk")),
                          int64_t{16}
                        )
                      ),
                      al_sym("used")
                    ),
                    al_sym("cap")
                  )
                ),
                int64_t{0},
                sexp(
                  al_sym("call"),
                  "rt_acr_snap_sparse",
                  al_sym("atc"),
                  sexp(al_sym("+"), al_sym("blk"), al_sym("soff")),
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    al_sym("blk"),
                    sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cap"), al_sym("used")), int64_t{-16})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("dend"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_dimg_learn", al_sym("hkey"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("dend"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{32},
                al_sym("used")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{40},
                al_sym("top")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{48},
                al_sym("soff")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{56},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{24},
                int64_t{1}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("hinted"), int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_cblk_shrink",
                  al_sym("act"),
                  al_sym("blk"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("+"), sexp(al_sym("-"), al_sym("dend"), al_sym("blk")), int64_t{31}),
                    int64_t{6}
                  ),
                  sexp(al_sym("-"), al_sym("dend"), al_sym("blk"))
                )
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("send"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("stoff"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("send"), al_sym("blk")), int64_t{15}),
                  int64_t{-16}
                )
              )
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("blk"), al_sym("stoff"))),
              sexp(al_sym("i64->ptr"), al_sym("srsp")),
              al_sym("used")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("blk")),
              int64_t{32},
              al_sym("used")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("blk")),
              int64_t{40},
              al_sym("top")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("blk")),
              int64_t{48},
              al_sym("soff")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("blk")),
              int64_t{56},
              al_sym("stoff")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("blk")),
              int64_t{24},
              int64_t{1}
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_cblk_shrink",
              al_sym("act"),
              al_sym("blk"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("-"), sexp(al_sym("+"), al_sym("stoff"), al_sym("used")), int64_t{1}),
                int64_t{6}
              ),
              sexp(al_sym("+"), al_sym("stoff"), al_sym("used"))
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_snap_word",
      sexp(sexp(al_sym("s"), al_sym("i64")), sexp(al_sym("idx"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("+"), al_sym("s"), int64_t{16}))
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
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      al_sym("s"),
                      sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("i"), int64_t{6}), int64_t{3})
                    )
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
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    al_sym("s"),
                    sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("idx"), int64_t{6}), int64_t{3})
                  )
                ),
                int64_t{0}
              ),
              sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("idx"), int64_t{63}))
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("q")), int64_t{0})
        )
      )
    )
  );
}

/// Emit the release and the re-attach of a stack-detached parked image.
// local
[[nodiscard]] AlVal xa_acr_rt_core_stack_attach() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_stk_drop",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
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
          ),
          sexp(
            al_sym("os"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_dimg_word", al_sym("act"), al_sym("blk"), int64_t{18})
          ),
          sexp(
            al_sym("oe"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_dimg_word", al_sym("act"), al_sym("blk"), int64_t{19})
          ),
          sexp(
            al_sym("ob"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_dimg_word", al_sym("act"), al_sym("blk"), int64_t{20})
          ),
          sexp(
            al_sym("os_split"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_dimg_word", al_sym("act"), al_sym("blk"), int64_t{36})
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
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_stk_attach",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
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
          ),
          sexp(
            al_sym("bend"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("blk"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("blk")), int64_t{0}),
                  int64_t{1}
                ),
                int64_t{6}
              )
            )
          ),
          sexp(al_sym("tp"), al_sym("i64"), sexp(al_sym("+"), al_sym("blk"), int64_t{64})),
          sexp(al_sym("tch"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("ntc"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("nfresh"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("tp"), al_sym("bend")),
          sexp(
            al_sym("set!"),
            al_sym("tch"),
            sexp(
              al_sym("xor"),
              al_sym("tch"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tp")), int64_t{0})
            )
          ),
          sexp(al_sym("set!"), al_sym("tp"), sexp(al_sym("+"), al_sym("tp"), int64_t{64}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tch"), int64_t{1}),
          sexp(al_sym("spin-hint"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sim_tc_oom")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("tc0"), al_sym("i64")), sexp(al_sym("fr0"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_acr_tc_alloc_ex"),
            sexp(al_sym("set!"), al_sym("ntc"), al_sym("tc0")),
            sexp(al_sym("set!"), al_sym("nfresh"), al_sym("fr0"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ntc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_stk_drop", al_sym("act")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(
            sexp(al_sym("stk"), al_sym("i64")),
            sexp(al_sym("_tc0"), al_sym("i64")),
            sexp(al_sym("ns"), al_sym("i64")),
            sexp(al_sym("rb"), al_sym("i64"))
          ),
          sexp(al_sym("call"), "rt_acr_alloc_actor_region"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("stk"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_tc_put", al_sym("ntc")),
              sexp(al_sym("call-void"), "rt_acr_stk_drop", al_sym("act")),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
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
              sexp(
                al_sym("used"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("blk")),
                  int64_t{32}
                )
              ),
              sexp(
                al_sym("otop"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("blk")),
                  int64_t{40}
                )
              ),
              sexp(
                al_sym("ostk"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("-"), al_sym("otop"), int64_t{2560}), al_sym("ssz"))
              ),
              sexp(al_sym("delta"), al_sym("i64"), sexp(al_sym("-"), al_sym("top"), al_sym("otop"))),
              sexp(
                al_sym("srsp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{24}
                  ),
                  al_sym("delta")
                )
              ),
              sexp(
                al_sym("nsz"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_bytes")),
                  int64_t{0}
                )
              ),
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
                al_sym("slot"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("srsp"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
                    int64_t{40},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("blk")), int64_t{8}),
                int64_t{0}
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_dimg_restore",
                al_sym("act"),
                al_sym("blk"),
                al_sym("ntc"),
                al_sym("top"),
                al_sym("nfresh")
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("nfresh"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_acr_clear_tc", al_sym("ntc"))
                ),
                sexp(
                  al_sym("call"),
                  "rt_acr_snap_sparse",
                  al_sym("ntc"),
                  sexp(
                    al_sym("+"),
                    al_sym("blk"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("blk")),
                      int64_t{48}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("top"), al_sym("used"))),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      al_sym("blk"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("blk")),
                        int64_t{56}
                      )
                    )
                  ),
                  al_sym("used")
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
                    al_sym("ofp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("slot")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ofp"), int64_t{0}), sexp(al_sym("break"))),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("ofp"), al_sym("delta"))
                ),
                sexp(al_sym("set!"), al_sym("slot"), sexp(al_sym("+"), al_sym("ofp"), al_sym("delta")))
              )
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
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{122920})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("mvm"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{224})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{122920})),
                int64_t{0},
                sexp(al_sym("+"), al_sym("sv"), al_sym("delta"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>="), al_sym("mvm"), al_sym("ostk")),
                  sexp(al_sym("u<"), al_sym("mvm"), al_sym("otop"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{224})),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("mvm"), al_sym("delta"))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{16})),
              int64_t{0},
              al_sym("ns")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{24})),
              int64_t{0},
              sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{120})),
              int64_t{0},
              al_sym("rb")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{504})),
              int64_t{0},
              sexp(
                al_sym("+"),
                al_sym("stk"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_guard_bytes")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("hd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_park_heap_direct",
                    al_sym("ntc"),
                    al_sym("blk"),
                    al_sym("srsp"),
                    al_sym("ns")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    al_sym("srsp"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
                      int64_t{24},
                      int64_t{80}
                    )
                  )
                ),
                int64_t{0},
                sexp(
                  al_sym("+"),
                  al_sym("ns"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("hd"), int64_t{0}),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("blk")),
                      int64_t{16}
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    al_sym("srsp"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
                      int64_t{16},
                      int64_t{72}
                    )
                  )
                ),
                int64_t{0},
                sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{24},
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("hd"), int64_t{0}),
                sexp(
                  al_sym("progn"),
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
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pol"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_max")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{122992})),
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
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{123000})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{24},
              al_sym("srsp")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{40},
              al_sym("stk")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{32},
              al_sym("ntc")
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        )
      )
    )
  );
}

/// Emit inline and compact spawn-argument handling.
// local
[[nodiscard]] AlVal xa_acr_rt_core_spawn_args() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_sarg_try_inline",
      sexp(sexp(al_sym("args"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("aw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("args")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("aw"), int64_t{7}),
          sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("aw"), int64_t{7}), int64_t{1}),
          sexp(al_sym("ret"), int64_t{-1}, int64_t{0}, int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("true_w"), al_sym("i64"), sexp(al_sym("val->i64"), sexp(al_sym("true")))),
            sexp(
              al_sym("a0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("aw"), int64_t{1})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("tl1"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("aw"), int64_t{1})),
                int64_t{16}
              )
            ),
            sexp(al_sym("w0"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("p0"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("a0"), int64_t{7}), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("a0"), int64_t{7}), int64_t{3}),
              sexp(al_sym("=="), al_sym("a0"), int64_t{7}),
              sexp(al_sym("=="), al_sym("a0"), al_sym("true_w"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("w0"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("a0"), al_sym("true_w")),
                int64_t{6},
                al_sym("a0")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("a0"), int64_t{7}), int64_t{5}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("a0"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  ),
                  int64_t{72}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("w0"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("a0"), int64_t{5})),
                    int64_t{8}
                  )
                ),
                sexp(al_sym("set!"), al_sym("p0"), int64_t{4})
              ),
              sexp(al_sym("ret"), int64_t{-1}, int64_t{0}, int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tl1"), int64_t{7}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("or"), int64_t{1}, al_sym("p0")),
              al_sym("w0"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tl1"), int64_t{7}), int64_t{1}),
            sexp(al_sym("ret"), int64_t{-1}, int64_t{0}, int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tl2"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("tl1"), int64_t{1})),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tl2"), int64_t{7}),
              sexp(al_sym("ret"), int64_t{-1}, int64_t{0}, int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("a1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("tl1"), int64_t{1})),
                    int64_t{8}
                  )
                ),
                sexp(al_sym("w1"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("p1"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("a1"), int64_t{7}), int64_t{0}),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("a1"), int64_t{7}), int64_t{3}),
                  sexp(al_sym("=="), al_sym("a1"), int64_t{7}),
                  sexp(al_sym("=="), al_sym("a1"), al_sym("true_w"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("w1"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("a1"), al_sym("true_w")),
                    int64_t{6},
                    al_sym("a1")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("a1"), int64_t{7}), int64_t{5}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("a1"), int64_t{5})),
                          int64_t{0}
                        ),
                        int64_t{248}
                      ),
                      int64_t{72}
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("w1"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("a1"), int64_t{5})),
                        int64_t{8}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("p1"), int64_t{8})
                  ),
                  sexp(al_sym("ret"), int64_t{-1}, int64_t{0}, int64_t{0})
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("or"), sexp(al_sym("or"), int64_t{2}, al_sym("p0")), al_sym("p1")),
                al_sym("w0"),
                al_sym("w1")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sarg_compact",
      sexp(sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("m"), int64_t{15}),
        sexp(al_sym("ret"), al_sym("m"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("fl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{16})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("fl"), int64_t{4294967295LL})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("fl"), int64_t{32}), int64_t{0}),
            sexp(al_sym("u>"), al_sym("plen"), int64_t{232})
          ),
          sexp(al_sym("ret"), al_sym("m"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_sarg_lock")),
            sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_sarg_free")),
            sexp(
              al_sym("slot"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_mag_slot", int64_t{124048})
            ),
            sexp(al_sym("c"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("slot"), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("c"),
              sexp(
                al_sym("call"),
                "rt_acr_mag_pop",
                al_sym("slot"),
                int64_t{0},
                int64_t{16},
                al_sym("lk"),
                sexp(al_sym("sym-addr"), "acr_sarg_batches")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
              sexp(
                al_sym("set!"),
                al_sym("c"),
                sexp(
                  al_sym("call"),
                  "rt_acr_glob_pop",
                  al_sym("fp"),
                  sexp(al_sym("sym-addr"), "acr_sarg_batches"),
                  int64_t{0},
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("drop_m"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("p"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sarg_ptr")),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("e"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sarg_end")),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("p"), int64_t{0}),
                        sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p"), int64_t{256}), al_sym("e"))
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("nm"),
                              al_sym("i64"),
                              sexp(
                                al_sym("sys"),
                                al_sym("mmap"),
                                int64_t{0},
                                int64_t{1048576},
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
                              sexp(al_sym("<="), al_sym("nm"), int64_t{0}),
                              sexp(al_sym("u>"), al_sym("nm"), int64_t{-4096})
                            ),
                            sexp(al_sym("ret"), al_sym("m"))
                          ),
                          sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
                          sexp(
                            al_sym("set!"),
                            al_sym("p"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sarg_ptr")),
                              int64_t{0}
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("e"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sarg_end")),
                              int64_t{0}
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("!="), al_sym("p"), int64_t{0}),
                              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("p"), int64_t{256}), al_sym("e"))
                            ),
                            sexp(al_sym("set!"), al_sym("drop_m"), al_sym("nm")),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("set!"), al_sym("p"), al_sym("nm")),
                              sexp(
                                al_sym("impl"),
                                sexp(
                                  al_sym("acr-lib"),
                                  sexp(al_sym("call-void"), "rt_acr_lib_track", al_sym("nm"), int64_t{1048576})
                                )
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sarg_end")),
                                int64_t{0},
                                sexp(al_sym("+"), al_sym("nm"), int64_t{1048576})
                              )
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sarg_ptr")),
                      int64_t{0},
                      sexp(al_sym("+"), al_sym("p"), int64_t{256})
                    ),
                    sexp(al_sym("set!"), al_sym("c"), al_sym("p"))
                  )
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("drop_m"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("drop_m"), int64_t{1048576})
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("c")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("c")),
            int64_t{8},
            int64_t{256}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("c")),
            int64_t{16},
            al_sym("fl")
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("c"), int64_t{24})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{24})),
            al_sym("plen")
          ),
          sexp(al_sym("call-void"), "rt_acr_msg_free", al_sym("m")),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sarg_free",
      sexp(sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("u<="), al_sym("m"), int64_t{15}), sexp(al_sym("ret"))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{8}),
          int64_t{256}
        ),
        sexp(al_sym("tailcall"), "rt_acr_msg_free", al_sym("m"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_sarg_lock")),
          sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_sarg_free")),
          sexp(
            al_sym("slot"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_mag_slot", int64_t{124048})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("slot"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_acr_mag_push",
              al_sym("slot"),
              al_sym("m"),
              int64_t{0},
              int64_t{16},
              al_sym("lk"),
              sexp(al_sym("sym-addr"), "acr_sarg_batches")
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("m")),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("fp")),
          int64_t{0},
          al_sym("m")
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
      )
    )
  );
}

/// Emit slab magazines and descriptor allocation and recycling.
// local
[[nodiscard]] AlVal xa_acr_rt_core_descriptors() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_mag_slot",
      sexp(sexp(al_sym("off"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("w"),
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
          sexp(al_sym("=="), al_sym("w"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48}),
            al_sym("off")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_mag_pop",
      sexp(
        sexp(al_sym("slot"), al_sym("i64")),
        sexp(al_sym("link"), al_sym("i64")),
        sexp(al_sym("blink"), al_sym("i64")),
        sexp(al_sym("glock"), al_sym("i64")),
        sexp(al_sym("gbatch"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("h"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("h"), al_sym("link"))),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{8},
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{8}
                ),
                int64_t{1}
              )
            ),
            sexp(al_sym("ret"), al_sym("h"))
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
            sexp(al_sym("i64->ptr"), al_sym("gbatch")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("glock")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("gbatch")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("b"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("gbatch")),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), al_sym("blink"))),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("gbatch"), sexp(al_sym("sym-addr"), "acr_slab_batches")),
              sexp(al_sym("call-void"), "rt_acr_slab_warm_add_locked", int64_t{-32}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("gbatch"), sexp(al_sym("sym-addr"), "acr_tcp_batches")),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_act")),
                  int64_t{0},
                  int64_t{1}
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("glock")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("b"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("slot")),
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), al_sym("link"))),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("slot")),
          int64_t{8},
          int64_t{31}
        ),
        sexp(al_sym("ret"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_mag_push",
      sexp(
        sexp(al_sym("slot"), al_sym("i64")),
        sexp(al_sym("node"), al_sym("i64")),
        sexp(al_sym("link"), al_sym("i64")),
        sexp(al_sym("blink"), al_sym("i64")),
        sexp(al_sym("glock"), al_sym("i64")),
        sexp(al_sym("gbatch"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), al_sym("link"))),
        int64_t{0},
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("slot")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("slot")),
        int64_t{0},
        al_sym("node")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot")),
                int64_t{8}
              ),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("c"), int64_t{64}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{8},
              al_sym("c")
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("last"), al_sym("i64"), al_sym("node")),
            sexp(al_sym("i"), al_sym("i64"), int64_t{1})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), int64_t{32}),
            sexp(
              al_sym("set!"),
              al_sym("last"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("last"), al_sym("link"))),
                int64_t{0}
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot")),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("last"), al_sym("link"))),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot")),
            int64_t{8},
            int64_t{32}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("last"), al_sym("link"))),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("glock")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), al_sym("blink"))),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("gbatch")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("gbatch")),
            int64_t{0},
            al_sym("node")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("gbatch"), sexp(al_sym("sym-addr"), "acr_slab_batches")),
            sexp(al_sym("call-void"), "rt_acr_slab_warm_add_locked", int64_t{32}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("gbatch"), sexp(al_sym("sym-addr"), "acr_tcp_batches")),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_act")),
                int64_t{0},
                int64_t{1}
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("glock"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_desc_alloc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_desc_lock")),
          sexp(al_sym("pp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_desc_ptr")),
          sexp(al_sym("pe"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_desc_end")),
          sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_desc_free")),
          sexp(
            al_sym("mw"),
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
            al_sym("slot"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
                int64_t{124032}
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("slot"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mp"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_mag_pop",
                  al_sym("slot"),
                  int64_t{160},
                  int64_t{168},
                  al_sym("lk"),
                  sexp(al_sym("sym-addr"), "acr_desc_batches")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mp"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_clear_desc", al_sym("mp")),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("mp")),
                  int64_t{208},
                  int64_t{1}
                ),
                sexp(al_sym("ret"), al_sym("mp"))
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("free"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_glob_pop",
                al_sym("fp"),
                sexp(al_sym("sym-addr"), "acr_desc_batches"),
                int64_t{160},
                int64_t{168}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("free"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(al_sym("call-void"), "rt_acr_clear_desc", al_sym("free")),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("free")),
                int64_t{208},
                int64_t{1}
              ),
              sexp(al_sym("ret"), al_sym("free"))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{0})
            ),
            sexp(
              al_sym("e"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pe")), int64_t{0})
            ),
            sexp(
              al_sym("want"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("slot"), int64_t{0}),
                int64_t{8192},
                int64_t{256}
              )
            ),
            sexp(al_sym("drop_m"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("p"), int64_t{0}),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p"), al_sym("want")), al_sym("e"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      int64_t{1048576},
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
                    sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
                sexp(
                  al_sym("set!"),
                  al_sym("p"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{0})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("e"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pe")), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("p"), int64_t{0}),
                    sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("p"), al_sym("want")), al_sym("e"))
                  ),
                  sexp(al_sym("set!"), al_sym("drop_m"), al_sym("m")),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("p"), al_sym("m")),
                    sexp(al_sym("set!"), al_sym("e"), sexp(al_sym("+"), al_sym("m"), int64_t{1048576})),
                    sexp(
                      al_sym("impl"),
                      sexp(
                        al_sym("acr-lib"),
                        sexp(al_sym("call-void"), "rt_acr_lib_track", al_sym("m"), int64_t{1048576})
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("pe")),
                      int64_t{0},
                      al_sym("e")
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("pp")),
            int64_t{0},
            sexp(al_sym("+"), al_sym("p"), al_sym("want"))
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("drop_m"), int64_t{0}),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("drop_m"), int64_t{1048576})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("slot"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{1})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), int64_t{32}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d"),
                      al_sym("i64"),
                      sexp(al_sym("+"), al_sym("p"), sexp(al_sym("*"), al_sym("i"), int64_t{256}))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("d")),
                    int64_t{160},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("i"), int64_t{31}),
                      sexp(al_sym("+"), al_sym("d"), int64_t{256}),
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("p"), int64_t{256})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot")),
                int64_t{8},
                int64_t{31}
              )
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{208},
            int64_t{1}
          ),
          sexp(al_sym("ret"), al_sym("p"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_desc_recycle",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_desc_lock")),
          sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_desc_free")),
          sexp(
            al_sym("mw"),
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
            al_sym("slot"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
                int64_t{124032}
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("slot"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_acr_mag_push",
              al_sym("slot"),
              al_sym("act"),
              int64_t{160},
              int64_t{168},
              al_sym("lk"),
              sexp(al_sym("sym-addr"), "acr_desc_batches")
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{160},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("fp")),
          int64_t{0},
          al_sym("act")
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
      )
    )
  );
}

/// Emit sharded actor-table operations and reference acquisition.
// local
[[nodiscard]] AlVal xa_acr_rt_core_actor_table() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_tbl_ensure",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_tbl_ptr")),
          sexp(
            al_sym("tbl"),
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
          sexp(al_sym("!="), al_sym("tbl"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("tbl"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_tbl_lock"))),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
          sexp(
            al_sym("set!"),
            al_sym("tbl"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tp")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tbl"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(al_sym("ret"), al_sym("tbl"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  int64_t{2113536},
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
                sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(al_sym("call-void"), "rt_gc_oom"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tp")),
              int64_t{0},
              al_sym("m")
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(al_sym("ret"), al_sym("m"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tbl_insert",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tbl"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_tbl_ensure"))),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tbl"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("lid"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("act")), int64_t{0}),
                int64_t{4294967295LL}
              )
            ),
            sexp(al_sym("bkt"), al_sym("i64"), sexp(al_sym("and"), al_sym("lid"), int64_t{262143})),
            sexp(
              al_sym("lk"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("tbl"), int64_t{2097152}),
                sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("bkt"), int64_t{255}), int64_t{6})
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
                sexp(al_sym("i64->ptr"), al_sym("lk")),
                int64_t{0},
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{160},
            sexp(
              al_sym("loadx"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tbl")),
              al_sym("bkt"),
              int64_t{8},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("bkt"), int64_t{3}))
            ),
            int64_t{0},
            al_sym("act")
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("lk")),
            int64_t{0},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tbl_lookup",
      sexp(sexp(al_sym("local_id"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("local_id"), int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("main"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_main_act")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("main"), int64_t{0}),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("main")),
              int64_t{208},
              int64_t{1}
            )
          ),
          sexp(al_sym("ret"), al_sym("main"))
        )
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
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tbl_ptr")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("lid"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("local_id"), int64_t{4294967295LL})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
            sexp(al_sym("=="), al_sym("lid"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("bkt"), al_sym("i64"), sexp(al_sym("and"), al_sym("lid"), int64_t{262143})),
            sexp(
              al_sym("lk"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("tbl"), int64_t{2097152}),
                sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("bkt"), int64_t{255}), int64_t{6})
              )
            ),
            sexp(al_sym("sqp"), al_sym("i64"), sexp(al_sym("+"), al_sym("lk"), int64_t{8})),
            sexp(
              al_sym("hdp"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("bkt"), int64_t{3}))
            ),
            sexp(al_sym("tries"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("tries"), int64_t{4}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("s1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sqp")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("cur"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("steps"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("s1"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("cur"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("hdp")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                      sexp(al_sym("<"), al_sym("steps"), int64_t{64})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{0}
                        ),
                        al_sym("lid")
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("r"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("cur")),
                              int64_t{208}
                            )
                          )
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym(">"), al_sym("r"), int64_t{0}),
                          sexp(
                            al_sym("let-mv"),
                            sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                            sexp(
                              al_sym("cas"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("cur")),
                              int64_t{208},
                              al_sym("r"),
                              sexp(al_sym("+"), al_sym("r"), int64_t{1})
                            ),
                            sexp(
                              al_sym("if"),
                              al_sym("ok"),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("if"),
                                  sexp(
                                    al_sym("=="),
                                    sexp(
                                      al_sym("load-acq"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                                      int64_t{0}
                                    ),
                                    al_sym("lid")
                                  ),
                                  sexp(al_sym("ret"), al_sym("cur"))
                                ),
                                sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("cur")),
                                sexp(al_sym("set!"), al_sym("r"), int64_t{0})
                              ),
                              sexp(al_sym("set!"), al_sym("r"), al_sym("old"))
                            )
                          )
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("cur"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{160}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("steps"), sexp(al_sym("+"), al_sym("steps"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("cur"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("sqp")),
                          int64_t{0}
                        ),
                        al_sym("s1")
                      )
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  )
                ),
                sexp(al_sym("spin-hint"))
              ),
              sexp(al_sym("set!"), al_sym("tries"), sexp(al_sym("+"), al_sym("tries"), int64_t{1}))
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tbl")),
                  al_sym("bkt"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
                  al_sym("lid")
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{88}
                      ),
                      int64_t{2}
                    ),
                    sexp(al_sym("spin-hint"))
                  ),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{208},
                    int64_t{1}
                  ),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                  sexp(al_sym("ret"), al_sym("cur"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{160}
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    )
  );
}

/// Emit lock-free actor liveness and stripe-unlinked removal routines.
// local
[[nodiscard]] AlVal xa_acr_rt_core_actor_table_unlink() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_tbl_alive_lf",
      sexp(sexp(al_sym("local_id"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lid"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("local_id"), int64_t{4294967295LL})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("lid"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("lid"), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("main"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_main_act")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("main"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("main")),
                    int64_t{88}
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
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tbl"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tbl_ptr")),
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
            al_sym("let*"),
            sexp(
              sexp(al_sym("bkt"), al_sym("i64"), sexp(al_sym("and"), al_sym("lid"), int64_t{262143})),
              sexp(
                al_sym("sqp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("tbl"), int64_t{2097152}),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("bkt"), int64_t{255}), int64_t{6})
                  ),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("hdp"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("bkt"), int64_t{3}))
              ),
              sexp(al_sym("tries"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("tries"), int64_t{4}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("s1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sqp")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("cur"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("steps"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("s1"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("cur"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("hdp")),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                        sexp(al_sym("<"), al_sym("steps"), int64_t{64})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{0}
                          ),
                          al_sym("lid")
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("live"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load-acq"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("cur")),
                                int64_t{88}
                              )
                            )
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("!="), al_sym("live"), int64_t{0}),
                                sexp(
                                  al_sym("=="),
                                  sexp(
                                    al_sym("load-acq"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                                    int64_t{0}
                                  ),
                                  al_sym("lid")
                                )
                              ),
                              int64_t{1},
                              int64_t{0}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("cur"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{160}
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("steps"), sexp(al_sym("+"), al_sym("steps"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("cur"), int64_t{0}),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("sqp")),
                            int64_t{0}
                          ),
                          al_sym("s1")
                        )
                      ),
                      sexp(al_sym("ret"), int64_t{0})
                    )
                  ),
                  sexp(al_sym("spin-hint"))
                ),
                sexp(al_sym("set!"), al_sym("tries"), sexp(al_sym("+"), al_sym("tries"), int64_t{1}))
              )
            ),
            sexp(al_sym("ret"), int64_t{-1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_tbl_unlink",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tbl"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tbl_ptr")),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tbl"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("lid"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("act")), int64_t{0}),
                int64_t{4294967295LL}
              )
            ),
            sexp(al_sym("bkt"), al_sym("i64"), sexp(al_sym("and"), al_sym("lid"), int64_t{262143})),
            sexp(
              al_sym("lk"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("tbl"), int64_t{2097152}),
                sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("bkt"), int64_t{255}), int64_t{6})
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
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tbl")),
                  al_sym("bkt"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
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
                      int64_t{160}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("cur"), al_sym("act")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("sq"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("lk")), int64_t{8})
                      )
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("lk")),
                      int64_t{8},
                      sexp(al_sym("+"), al_sym("sq"), int64_t{1})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("bkt"), int64_t{3}))
                        ),
                        int64_t{0},
                        al_sym("nxt")
                      ),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("prev")),
                        int64_t{160},
                        al_sym("nxt")
                      )
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{160},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("lk")),
                      int64_t{8},
                      sexp(al_sym("+"), al_sym("sq"), int64_t{2})
                    ),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
              )
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("lk")),
            int64_t{0},
            int64_t{0}
          )
        )
      )
    )
  );
}

/// Emit runqueue push and timer-heap bookkeeping.
// local
[[nodiscard]] AlVal xa_acr_rt_core_timer_heap() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_runq_push_locked",
      sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w"))),
          sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{56}, int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("wp"),
          int64_t{152},
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{152}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tl"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{16})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tl"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{8}, al_sym("act")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{16}, al_sym("act"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tl")),
                int64_t{56},
                al_sym("act")
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{16}, al_sym("act"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_theap_up",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("dl"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("hp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("h"))),
          sexp(al_sym("j"), al_sym("i64"), al_sym("i"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("j"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("j"), int64_t{1}), int64_t{1})
              ),
              sexp(
                al_sym("pdl"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  al_sym("hp"),
                  sexp(al_sym("shl"), al_sym("p"), int64_t{1}),
                  int64_t{8},
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("pdl"), al_sym("dl")),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pact"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    al_sym("hp"),
                    sexp(al_sym("shl"), al_sym("p"), int64_t{1}),
                    int64_t{8},
                    int64_t{24}
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                al_sym("hp"),
                sexp(al_sym("shl"), al_sym("j"), int64_t{1}),
                int64_t{8},
                int64_t{16},
                al_sym("pdl")
              ),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                al_sym("hp"),
                sexp(al_sym("shl"), al_sym("j"), int64_t{1}),
                int64_t{8},
                int64_t{24},
                al_sym("pact")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pact")),
                int64_t{136},
                al_sym("j")
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), al_sym("p"))
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          al_sym("hp"),
          sexp(al_sym("shl"), al_sym("j"), int64_t{1}),
          int64_t{8},
          int64_t{16},
          al_sym("dl")
        ),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          al_sym("hp"),
          sexp(al_sym("shl"), al_sym("j"), int64_t{1}),
          int64_t{8},
          int64_t{24},
          al_sym("act")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{136},
          al_sym("j")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_theap_down",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("dl"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("hp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("h"))),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("h")), int64_t{0})
          ),
          sexp(al_sym("j"), al_sym("i64"), al_sym("i"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("j"), int64_t{1}), int64_t{1})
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
                    al_sym("loadx"),
                    al_sym("i64"),
                    al_sym("hp"),
                    sexp(al_sym("shl"), al_sym("c"), int64_t{1}),
                    int64_t{8},
                    int64_t{16}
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
                      al_sym("c2dl"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        al_sym("hp"),
                        sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("c"), int64_t{1}), int64_t{1}),
                        int64_t{8},
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("c2dl"), al_sym("cdl")),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1})),
                      sexp(al_sym("set!"), al_sym("cdl"), al_sym("c2dl"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("cdl"), al_sym("dl")),
                sexp(al_sym("break"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cact"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      al_sym("hp"),
                      sexp(al_sym("shl"), al_sym("c"), int64_t{1}),
                      int64_t{8},
                      int64_t{24}
                    )
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  al_sym("hp"),
                  sexp(al_sym("shl"), al_sym("j"), int64_t{1}),
                  int64_t{8},
                  int64_t{16},
                  al_sym("cdl")
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  al_sym("hp"),
                  sexp(al_sym("shl"), al_sym("j"), int64_t{1}),
                  int64_t{8},
                  int64_t{24},
                  al_sym("cact")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cact")),
                  int64_t{136},
                  al_sym("j")
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), al_sym("c"))
            )
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          al_sym("hp"),
          sexp(al_sym("shl"), al_sym("j"), int64_t{1}),
          int64_t{8},
          int64_t{16},
          al_sym("dl")
        ),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          al_sym("hp"),
          sexp(al_sym("shl"), al_sym("j"), int64_t{1}),
          int64_t{8},
          int64_t{24},
          al_sym("act")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{136},
          al_sym("j")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_theap_delete",
      sexp(sexp(al_sym("h"), al_sym("i64")), sexp(al_sym("i"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("hp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("h"))),
          sexp(
            al_sym("last"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("hp"), int64_t{0}),
              int64_t{1}
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("hp"), int64_t{0}, al_sym("last")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("i"), al_sym("last")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ldl"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  al_sym("hp"),
                  sexp(al_sym("shl"), al_sym("last"), int64_t{1}),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("lact"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  al_sym("hp"),
                  sexp(al_sym("shl"), al_sym("last"), int64_t{1}),
                  int64_t{8},
                  int64_t{24}
                )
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
                    al_sym("loadx"),
                    al_sym("i64"),
                    al_sym("hp"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("i"), int64_t{1}), int64_t{1}),
                      int64_t{1}
                    ),
                    int64_t{8},
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_theap_up",
                al_sym("h"),
                al_sym("i"),
                al_sym("ldl"),
                al_sym("lact")
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_theap_down",
                al_sym("h"),
                al_sym("i"),
                al_sym("ldl"),
                al_sym("lact")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_timer_insert_locked",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("dl"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{24})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("h"), int64_t{0}),
            sexp(
              al_sym(">="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("h")), int64_t{0}),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("h")), int64_t{8})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ocap"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("h"), int64_t{0}),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("h")), int64_t{8})
                )
              ),
              sexp(
                al_sym("obytes"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("ocap"), int64_t{4}), int64_t{16})
              ),
              sexp(
                al_sym("nbytes"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("h"), int64_t{0}),
                  int64_t{4096},
                  sexp(al_sym("shl"), al_sym("obytes"), int64_t{1})
                )
              ),
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("nbytes"),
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
                sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("h"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("m")),
                  sexp(al_sym("i64->ptr"), al_sym("h")),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("h")), int64_t{0}),
                      int64_t{4}
                    ),
                    int64_t{16}
                  )
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("h"), al_sym("obytes"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("m")),
              int64_t{8},
              sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("nbytes"), int64_t{4}), int64_t{1})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{24},
              al_sym("m")
            ),
            sexp(al_sym("set!"), al_sym("h"), al_sym("m"))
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
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{144},
          int64_t{1}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("h")), int64_t{0})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("h")),
            int64_t{0},
            sexp(al_sym("+"), al_sym("n"), int64_t{1})
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_theap_up",
            al_sym("h"),
            al_sym("n"),
            al_sym("dl"),
            al_sym("act")
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_timer_update_locked",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("dl"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{24})
          ),
          sexp(
            al_sym("i"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{136}
            )
          ),
          sexp(
            al_sym("old"),
            al_sym("i64"),
            sexp(
              al_sym("loadx"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("h")),
              sexp(al_sym("shl"), al_sym("i"), int64_t{1}),
              int64_t{8},
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("dl"), al_sym("old")),
          sexp(
            al_sym("call-void"),
            "rt_acr_theap_up",
            al_sym("h"),
            al_sym("i"),
            al_sym("dl"),
            al_sym("act")
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_theap_down",
            al_sym("h"),
            al_sym("i"),
            al_sym("dl"),
            al_sym("act")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_timer_remove_locked",
      sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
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
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{24})
          ),
          sexp(
            al_sym("i"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{136}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("h"), int64_t{0}),
            sexp(
              al_sym("u>="),
              al_sym("i"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("h")), int64_t{0})
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("h")),
                sexp(al_sym("shl"), al_sym("i"), int64_t{1}),
                int64_t{8},
                int64_t{24}
              ),
              al_sym("act")
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{125}),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_theap_delete", al_sym("h"), al_sym("i")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{144},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{136},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act"))
      )
    )
  );
}

/// Emit runqueue accounting and ready-actor selection.
// local
[[nodiscard]] AlVal xa_acr_rt_core_runqueue_pop() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_runq_dec_locked",
      sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("l"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{152}),
              al_sym("n")
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{152},
          al_sym("l")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("l"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("stc"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{48}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("stc"), int64_t{0}),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("<="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128064})),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127936})),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{130304})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{160},
                int64_t{1}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_pop_ready",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w"))),
          sexp(
            al_sym("sim"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{184})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sim"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("act"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{80})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("act"), int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{80}, int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("act"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{8})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("nxt"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{56}
                        )
                      )
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{8}, al_sym("nxt")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("wp"),
                      int64_t{152},
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{152}),
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{152}),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        al_sym("wp"),
                        int64_t{160},
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{160}),
                          int64_t{1}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("nxt"), int64_t{0}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{16}, int64_t{0})
                    )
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
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{56},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{16},
                  int64_t{1}
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("act"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rn"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{80})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("rn"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{80}, int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("rn"))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("head"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("head"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("qlen"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("cur"), al_sym("i64"), al_sym("head"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("qlen"), sexp(al_sym("+"), al_sym("qlen"), int64_t{1})),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{56}
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pick"),
                  al_sym("i64"),
                  sexp(al_sym("urem"), sexp(al_sym("call"), "rt_acr_sim_rand"), al_sym("qlen"))
                ),
                sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("head")),
              sexp(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("pick"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
                sexp(
                  al_sym("set!"),
                  al_sym("cur"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{56}
                  )
                ),
                sexp(al_sym("set!"), al_sym("pick"), sexp(al_sym("-"), al_sym("pick"), int64_t{1}))
              ),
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
                      int64_t{56}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{8}, al_sym("nxt")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("prev")),
                    int64_t{56},
                    al_sym("nxt")
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("wp"),
                  int64_t{152},
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{152}),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{152}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    al_sym("wp"),
                    int64_t{160},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{160}),
                      int64_t{1}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{16}),
                    al_sym("cur")
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{16}, al_sym("prev"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{56},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{16},
                  int64_t{1}
                ),
                sexp(al_sym("ret"), al_sym("cur"))
              )
            )
          )
        )
      )
    )
  );
}

/// Emit idle peer wakeups and runnext probes.
// local
[[nodiscard]] AlVal xa_acr_rt_core_peer_wake() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_wake_sleeping_peer",
      sexp(sexp(al_sym("skip_w"), al_sym("i64"))),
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_steal_enabled")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cl_q"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("stc_q"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("skip_w")),
              int64_t{48}
            )
          )
        ),
        al_unquote(xa_acr_cl_len_set_form(al_sym("skip_w"), al_sym("cl_q"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ql"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("skip_w")),
                    int64_t{152}
                  ),
                  al_sym("cl_q")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("stc_q"), int64_t{0}),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc_q"), int64_t{130304})),
                        int64_t{0}
                      ),
                      int64_t{0}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("<="), al_sym("ql"), int64_t{0}), sexp(al_sym("ret"))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("ql"), int64_t{2}),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("ql"), int64_t{256}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ql"), int64_t{255}), int64_t{0})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("fence")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("ret"))
              )
            )
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_acr_signal_sleeping_peer", al_sym("skip_w"))
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_wake_sleeping_peer_io",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_steal_enabled")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cl_q"), al_sym("i64"), int64_t{0})),
        al_unquote(xa_acr_cl_len_set_form(al_sym("w"), al_sym("cl_q"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ql"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{152}
                ),
                al_sym("cl_q")
              )
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("<="), al_sym("ql"), int64_t{0}), sexp(al_sym("ret"))),
          sexp(al_sym("fence")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_nappers")),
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
            sexp(al_sym("tailcall"), "rt_acr_signal_sleeping_peer", al_sym("w"))
          ),
          sexp(al_sym("if"), sexp(al_sym("<="), al_sym("ql"), int64_t{1}), sexp(al_sym("ret"))),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ep"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{160}
                )
              ),
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48}),
                  int64_t{124120}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                al_sym("ep"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0},
                  al_sym("ep")
                ),
                sexp(al_sym("ret"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("ql"), int64_t{2}),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("ql"), int64_t{256}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ql"), int64_t{255}), int64_t{0})
              )
            ),
            sexp(al_sym("tailcall"), "rt_acr_signal_sleeping_peer", al_sym("w"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_peer_runnext_locked",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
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
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("nw"), int64_t{1}),
            sexp(al_sym("=="), al_sym("warr"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("fence")),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("nw")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("peer"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("k"), int64_t{192}))
              ),
              sexp(
                al_sym("stc"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("peer")),
                  int64_t{48}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("peer"), al_sym("w")),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("peer")),
                      int64_t{80}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("peer")),
                      int64_t{152}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("stc"), int64_t{0}),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("<"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127936})),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128000})),
                          int64_t{0}
                        )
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
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          ),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_rn_tag",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("shl"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{144}
                ),
                int64_t{7}
              ),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{120}
              )
            ),
            int64_t{1}
          ),
          int64_t{1}
        )
      )
    )
  ));
}

/// Emit the cross-worker stealing path (lock-free Chase-Lev steal first, then overflow FIFO & runnext rescue).
// local
[[nodiscard]] AlVal xa_acr_rt_core_steal() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_try_steal",
      sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("full"), al_sym("i64"))),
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_steal_enabled")),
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
            al_sym("nw_s"),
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
          sexp(al_sym("<="), al_sym("nw_s"), int64_t{1}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("wid"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72})
            ),
            sexp(
              al_sym("warr_s"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("stc"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
            ),
            sexp(
              al_sym("bounded"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("full"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("nw_s"), int64_t{17})
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("max_k"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("bounded"), int64_t{0}),
                int64_t{16},
                sexp(al_sym("-"), al_sym("nw_s"), int64_t{1})
              )
            ),
            sexp(
              al_sym("cur_c"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("bounded"), int64_t{0}),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{123008})),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vid"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("bounded"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("cur_c"), int64_t{0}),
                  sexp(al_sym("<="), al_sym("cur_c"), al_sym("nw_s"))
                ),
                sexp(al_sym("-"), al_sym("cur_c"), int64_t{1}),
                sexp(al_sym("+"), al_sym("wid"), int64_t{1})
              )
            ),
            sexp(al_sym("seen"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("warr_s"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("vid"), al_sym("nw_s")),
            sexp(al_sym("set!"), al_sym("vid"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("bounded"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("nc"), al_sym("i64"), sexp(al_sym("+"), al_sym("vid"), int64_t{16}))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{123008})),
                int64_t{0},
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("nc"), al_sym("nw_s")),
                    sexp(al_sym("-"), al_sym("nc"), al_sym("nw_s")),
                    al_sym("nc")
                  ),
                  int64_t{1}
                )
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("max_k")),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("vid"), al_sym("nw_s")),
              sexp(al_sym("set!"), al_sym("vid"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("vid"), al_sym("wid")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("vid"), sexp(al_sym("+"), al_sym("vid"), int64_t{1})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("vid"), al_sym("nw_s")),
                  sexp(al_sym("set!"), al_sym("vid"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("victim"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("warr_s"), sexp(al_sym("*"), al_sym("vid"), int64_t{192}))
                ),
                sexp(
                  al_sym("v_stc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("victim")),
                    int64_t{48}
                  )
                ),
                sexp(
                  al_sym("v_cl0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("v_stc"), int64_t{0}),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("v_stc"), int64_t{128000})),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("v_stc"), int64_t{127936})),
                        int64_t{0}
                      )
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("v_cl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("v_cl0"), int64_t{0}),
                    al_sym("v_cl0"),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("v_inb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("v_stc"), int64_t{0}),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("v_stc"), int64_t{130304})),
                          int64_t{0}
                        ),
                        int64_t{0}
                      )
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("vlen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("v_cl"), al_sym("v_inb")),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("victim")),
                      int64_t{152}
                    )
                  )
                ),
                sexp(
                  al_sym("vrn_h"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("vlen"), int64_t{0}),
                    int64_t{0},
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("victim")),
                      int64_t{80}
                    )
                  )
                ),
                sexp(
                  al_sym("snap"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("stc"), int64_t{114688}),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("vid"), int64_t{255}), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("go"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("vlen"), int64_t{256}),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("vlen"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("seen"), sexp(al_sym("or"), al_sym("seen"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("victim")),
                    int64_t{176}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("seen"), sexp(al_sym("or"), al_sym("seen"), int64_t{2}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym(">"), al_sym("vlen"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("vrn_h"), int64_t{0})
                  ),
                  sexp(al_sym("=="), al_sym("go"), int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("tag"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("vlen"), int64_t{0}),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("victim")),
                            int64_t{160}
                          ),
                          int64_t{1}
                        ),
                        sexp(al_sym("call"), "rt_acr_rn_tag", al_sym("victim"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      al_sym("tag"),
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
                        al_sym("tag")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("snap")),
                        int64_t{8},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("vrn_h"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("seen"), sexp(al_sym("or"), al_sym("seen"), int64_t{2}))
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("now"),
                          al_sym("i64"),
                          sexp(al_sym("call"), "rt_acr_clock_now", al_sym("stc"))
                        ),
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
                      sexp(al_sym("set!"), al_sym("seen"), sexp(al_sym("or"), al_sym("seen"), int64_t{1})),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("t0"), int64_t{0}),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("snap")),
                          int64_t{8},
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("now"), int64_t{0}),
                            int64_t{1},
                            al_sym("now")
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("<"), al_sym("now"), al_sym("t0")),
                            sexp(al_sym(">="), sexp(al_sym("-"), al_sym("now"), al_sym("t0")), int64_t{200000})
                          ),
                          sexp(al_sym("set!"), al_sym("go"), int64_t{1})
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
                  sexp(al_sym("!="), al_sym("go"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("v_cl"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("v_stc"), int64_t{0})
                ),
                al_unquote(xa_acr_cl_steal_victim_form(
                  al_sym("w"),
                  al_sym("wid"),
                  al_sym("victim"),
                  al_sym("v_stc"),
                  al_sym("v_cl"),
                  al_sym("snap")
                ))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("go"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("v_inb"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("v_stc"), int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("isa"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_inbox_steal",
                        al_sym("w"),
                        al_sym("wid"),
                        al_sym("victim"),
                        al_sym("v_stc"),
                        al_sym("snap")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("isa"), int64_t{0}),
                    sexp(al_sym("ret"), al_sym("isa"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("go"), int64_t{0}),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("victim")),
                        int64_t{8}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("victim")),
                        int64_t{80}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("victim")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("old_lk"), al_sym("i64")), sexp(al_sym("got_lk"), al_sym("b1"))),
                  sexp(
                    al_sym("cas"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("victim")),
                    int64_t{0},
                    int64_t{0},
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("if"),
                    al_sym("got_lk"),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("cur"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("prev"), al_sym("i64"), int64_t{0}),
                        sexp(
                          al_sym("want"),
                          al_sym("i64"),
                          sexp(
                            al_sym("shr"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("victim")),
                              int64_t{152}
                            ),
                            int64_t{1}
                          )
                        ),
                        sexp(
                          al_sym("lim"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("want"), int64_t{1}),
                            int64_t{1},
                            sexp(
                              al_sym("if"),
                              sexp(al_sym(">"), al_sym("want"), int64_t{32}),
                              int64_t{32},
                              al_sym("want")
                            )
                          )
                        ),
                        sexp(al_sym("got"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("scanned"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("first"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("last"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("cur"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("victim")),
                          int64_t{8}
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                          sexp(al_sym("<"), al_sym("got"), al_sym("lim")),
                          sexp(al_sym("<"), al_sym("scanned"), int64_t{64})
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("vnxt"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("cur")),
                                int64_t{56}
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("scanned"),
                            sexp(al_sym("+"), al_sym("scanned"), int64_t{1})
                          ),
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
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("=="),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                                  int64_t{144}
                                ),
                                int64_t{0}
                              )
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("victim")),
                                  int64_t{8},
                                  al_sym("vnxt")
                                ),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("prev")),
                                  int64_t{56},
                                  al_sym("vnxt")
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("vnxt"), int64_t{0}),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("victim")),
                                  int64_t{16},
                                  al_sym("prev")
                                )
                              ),
                              sexp(
                                al_sym("store-rel"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("cur")),
                                int64_t{8},
                                al_sym("wid")
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("first"), int64_t{0}),
                                sexp(al_sym("set!"), al_sym("first"), al_sym("cur")),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("last")),
                                  int64_t{56},
                                  al_sym("cur")
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("last"), al_sym("cur")),
                              sexp(al_sym("set!"), al_sym("got"), sexp(al_sym("+"), al_sym("got"), int64_t{1}))
                            ),
                            sexp(al_sym("set!"), al_sym("prev"), al_sym("cur"))
                          ),
                          sexp(al_sym("set!"), al_sym("cur"), al_sym("vnxt"))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("got"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("call-void"), "rt_acr_runq_dec_locked", al_sym("victim"), al_sym("got")),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("victim")),
                            int64_t{56},
                            sexp(
                              al_sym("-"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("victim")),
                                int64_t{56}
                              ),
                              al_sym("got")
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("last")),
                            int64_t{56},
                            int64_t{0}
                          ),
                          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("victim")),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("snap")),
                            int64_t{8},
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("first")),
                            int64_t{16},
                            int64_t{1}
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("rest"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("first")),
                                  int64_t{56}
                                )
                              ),
                              sexp(
                                al_sym("ldp"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("+"),
                                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48}),
                                  int64_t{127576}
                                )
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("first")),
                              int64_t{56},
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("ldp")),
                              int64_t{0},
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ldp")), int64_t{0}),
                                al_sym("got")
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("rest"), int64_t{0}),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("while"),
                                  sexp(al_sym("!="), al_sym("rest"), int64_t{0}),
                                  sexp(
                                    al_sym("let"),
                                    sexp(
                                      sexp(
                                        al_sym("rn"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("load"),
                                          al_sym("i64"),
                                          sexp(al_sym("i64->ptr"), al_sym("rest")),
                                          int64_t{56}
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), al_sym("rest")),
                                      int64_t{56},
                                      int64_t{0}
                                    ),
                                    al_unquote(xa_acr_cl_push_pub_form(al_sym("w"), al_sym("rest"), nullptr)),
                                    sexp(al_sym("set!"), al_sym("rest"), al_sym("rn"))
                                  )
                                ),
                                sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
                              )
                            )
                          ),
                          sexp(al_sym("ret"), al_sym("first"))
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("vrn"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load-acq"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("victim")),
                                int64_t{80}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("!="), al_sym("vrn"), int64_t{0}),
                              sexp(
                                al_sym("=="),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("vrn")),
                                  int64_t{16}
                                ),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("=="),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("vrn")),
                                  int64_t{144}
                                ),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("call"), "rt_acr_rn_tag", al_sym("victim")),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("snap")),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("let-mv"),
                              sexp(sexp(al_sym("_old_rn"), al_sym("i64")), sexp(al_sym("rn_ok"), al_sym("b1"))),
                              sexp(
                                al_sym("cas"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("victim")),
                                int64_t{80},
                                al_sym("vrn"),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("if"),
                                al_sym("rn_ok"),
                                sexp(
                                  al_sym("progn"),
                                  sexp(
                                    al_sym("store-rel"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("vrn")),
                                    int64_t{8},
                                    al_sym("wid")
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("vrn")),
                                    int64_t{56},
                                    int64_t{0}
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("vrn")),
                                    int64_t{16},
                                    int64_t{1}
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("victim")),
                                    int64_t{56},
                                    sexp(
                                      al_sym("-"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("victim")),
                                        int64_t{56}
                                      ),
                                      int64_t{1}
                                    )
                                  ),
                                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("victim")),
                                  sexp(
                                    al_sym("let"),
                                    sexp(
                                      sexp(
                                        al_sym("ldp"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("+"),
                                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48}),
                                          int64_t{127576}
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), al_sym("ldp")),
                                      int64_t{0},
                                      sexp(
                                        al_sym("+"),
                                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ldp")), int64_t{0}),
                                        int64_t{1}
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("snap")),
                                    int64_t{8},
                                    int64_t{0}
                                  ),
                                  sexp(al_sym("ret"), al_sym("vrn"))
                                ),
                                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("victim"))
                              )
                            ),
                            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("victim"))
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("vid"), sexp(al_sym("+"), al_sym("vid"), int64_t{1})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{168},
            al_sym("seen")
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    )
  ));
}

/// Emit worker wake claims and local I/O notification.
// local
[[nodiscard]] AlVal xa_acr_rt_core_io_wake() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_claim_worker_wake_ex",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("wp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w"))),
          sexp(
            al_sym("sf"),
            al_sym("i64"),
            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("wp"), int64_t{176})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sf"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sf"), int64_t{1}),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("_old"), al_sym("i64")), sexp(al_sym("claimed"), al_sym("b1"))),
            sexp(al_sym("cas"), al_sym("i64"), al_sym("wp"), int64_t{176}, int64_t{1}, int64_t{0}),
            sexp(
              al_sym("if"),
              al_sym("claimed"),
              sexp(
                al_sym("progn"),
                sexp(al_sym("xadd"), al_sym("i64"), al_sym("wp"), int64_t{32}, int64_t{1}),
                sexp(al_sym("ret"), int64_t{1})
              )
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
              sexp(al_sym("=="), al_sym("sf"), int64_t{2}),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("_old2"), al_sym("i64")), sexp(al_sym("claimed2"), al_sym("b1"))),
                sexp(al_sym("cas"), al_sym("i64"), al_sym("wp"), int64_t{176}, int64_t{2}, int64_t{0}),
                sexp(
                  al_sym("if"),
                  al_sym("claimed2"),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("xadd"), al_sym("i64"), al_sym("wp"), int64_t{32}, int64_t{1}),
                    sexp(al_sym("ret"), int64_t{2})
                  )
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_claim_worker_wake",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("k"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("w"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("if"), sexp(al_sym("!="), al_sym("k"), int64_t{0}), int64_t{1}, int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_shard_has_waiters",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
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
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("shs"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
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
              al_sym("nsh"),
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
              sexp(al_sym("<"), al_sym("wid"), int64_t{0}),
              sexp(al_sym(">="), al_sym("wid"), al_sym("nsh"))
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sh"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("shs"), sexp(al_sym("shl"), al_sym("wid"), int64_t{7}))
              )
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
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sh")),
                  int64_t{48}
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{0})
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
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("r"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sh")), int64_t{48})
                ),
                sexp(
                  al_sym("act"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("r")),
                            int64_t{232}
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("r")),
                            int64_t{392}
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("r")),
                            int64_t{216}
                          ),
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
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sh")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("ret"), al_sym("act"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_kick_worker",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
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
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("shs"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("wid"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72})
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
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("wid"), int64_t{0}),
              sexp(al_sym(">="), al_sym("wid"), al_sym("nsh"))
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("evfd"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("shs"), sexp(al_sym("shl"), al_sym("wid"), int64_t{7}))
                  ),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("one"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("evfd"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("one")),
                  int64_t{0},
                  int64_t{1}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rc"),
                      al_sym("i64"),
                      sexp(al_sym("sys"), al_sym("write"), al_sym("evfd"), al_sym("one"), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
                    sexp(
                      al_sym("set!"),
                      al_sym("rc"),
                      sexp(al_sym("sys"), al_sym("write"), al_sym("evfd"), al_sym("one"), int64_t{8})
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
      "rt_acr_signal_worker",
      sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("kind"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("kind"), int64_t{1}),
        sexp(
          al_sym("sys-void"),
          al_sym("futex"),
          sexp(al_sym("+"), al_sym("w"), int64_t{32}),
          int64_t{129},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("kind"), int64_t{2}),
              sexp(al_sym("call-void"), "rt_acr_reactor_kick_worker", al_sym("w"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_wake_local_io",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("wid"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("waiter"), al_sym("i64")),
        sexp(al_sym("take"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w")),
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
              int64_t{8}
            ),
            al_sym("wid")
          ),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{16}
            ),
            int64_t{5}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("waiter")),
        int64_t{56},
        int64_t{1}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{128},
        int64_t{1}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{16},
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("take"), int64_t{0}),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("take"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("act"))
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("take"), int64_t{0}),
          int64_t{2},
          int64_t{1}
        )
      )
    )
  );
}

/// Emit batched I/O wakeup and handoff bookkeeping.
// local
[[nodiscard]] AlVal xa_acr_rt_core_io_wake_batch() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_wake_batch_on_worker",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("wlist"), al_sym("i64")),
        sexp(al_sym("take_first"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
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
          ),
          sexp(
            al_sym("wid"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72})
          ),
          sexp(
            al_sym("self_act"),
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
          sexp(al_sym("first_act"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("pushed_w"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("cur"), al_sym("i64"), al_sym("wlist")),
          sexp(al_sym("rest_head"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("rest_tail"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("xchg"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{0},
              int64_t{1}
            ),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("bh"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("bt"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("bc"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("let*"),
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
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("act"), al_sym("self_act"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{216},
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{56},
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{8}
                      ),
                      al_sym("wid")
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{16}
                      ),
                      int64_t{5}
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("take"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("=="), al_sym("first_act"), int64_t{0}),
                            sexp(al_sym("!="), al_sym("take_first"), int64_t{0})
                          ),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{56},
                      int64_t{1}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{128},
                      int64_t{1}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{16},
                      al_sym("take")
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("take"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("first_act"), al_sym("act")),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{56},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("bt"), int64_t{0}),
                          sexp(al_sym("set!"), al_sym("bh"), al_sym("act")),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("bt")),
                            int64_t{56},
                            al_sym("act")
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("bt"), al_sym("act")),
                        sexp(al_sym("set!"), al_sym("bc"), sexp(al_sym("+"), al_sym("bc"), int64_t{1}))
                      )
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("rest_tail"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("rest_head"), al_sym("cur")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("rest_tail")),
                        int64_t{0},
                        al_sym("cur")
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("rest_tail"), al_sym("cur"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("bc"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("wp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w"))),
                sexp(
                  al_sym("tl"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("wp"),
                int64_t{152},
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("wp"), int64_t{152}),
                  al_sym("bc")
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tl"), int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{8}, al_sym("bh")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tl")),
                  int64_t{56},
                  al_sym("bh")
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{16}, al_sym("bt")),
              sexp(al_sym("set!"), al_sym("pushed_w"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("set!"), al_sym("cur"), al_sym("rest_head")),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let*"),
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
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{8}
                  ),
                  al_sym("wid")
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("local"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_wake_local_io",
                      al_sym("w"),
                      al_sym("wid"),
                      al_sym("act"),
                      al_sym("cur"),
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
                  sexp(al_sym("!="), al_sym("local"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("local"), int64_t{2}),
                      sexp(al_sym("set!"), al_sym("first_act"), al_sym("act")),
                      sexp(al_sym("set!"), al_sym("pushed_w"), int64_t{1})
                    ),
                    sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt")),
                    sexp(al_sym("continue"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("act"), int64_t{0}),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{208},
                int64_t{1}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{56},
              int64_t{1}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("act"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64}))),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{216},
                  int64_t{1}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("widx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{8}
                      )
                    )
                  ),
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
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("ow"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("taken"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("need_wake"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("wake_peer"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                        sexp(
                          al_sym("set!"),
                          al_sym("ow"),
                          sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("widx"), int64_t{192}))
                        ),
                        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("ow")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("widx2"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load-acq"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("act")),
                                int64_t{8}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("widx2"), al_sym("widx")),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("=="),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("act")),
                                    int64_t{16}
                                  ),
                                  int64_t{5}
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
                                  sexp(
                                    al_sym("if"),
                                    sexp(
                                      al_sym("and"),
                                      sexp(al_sym("!="), al_sym("ow"), al_sym("w")),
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
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("store-rel"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("act")),
                                        int64_t{8},
                                        al_sym("wid")
                                      ),
                                      sexp(
                                        al_sym("store"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("ow")),
                                        int64_t{56},
                                        sexp(
                                          al_sym("-"),
                                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ow")), int64_t{56}),
                                          int64_t{1}
                                        )
                                      ),
                                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("ow")),
                                      sexp(al_sym("set!"), al_sym("ow"), al_sym("w")),
                                      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("ow")),
                                      sexp(
                                        al_sym("store"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("w")),
                                        int64_t{56},
                                        sexp(
                                          al_sym("+"),
                                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{56}),
                                          int64_t{1}
                                        )
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(
                                      al_sym("and"),
                                      sexp(al_sym("=="), al_sym("ow"), al_sym("w")),
                                      sexp(al_sym("!="), al_sym("take_first"), int64_t{0}),
                                      sexp(al_sym("=="), al_sym("first_act"), int64_t{0})
                                    ),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("store"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("act")),
                                        int64_t{16},
                                        int64_t{1}
                                      ),
                                      sexp(al_sym("set!"), al_sym("first_act"), al_sym("act")),
                                      sexp(al_sym("set!"), al_sym("taken"), int64_t{1})
                                    ),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("store"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("act")),
                                        int64_t{16},
                                        int64_t{0}
                                      ),
                                      sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("ow"), al_sym("act")),
                                      sexp(
                                        al_sym("if"),
                                        sexp(al_sym("=="), al_sym("ow"), al_sym("w")),
                                        sexp(al_sym("set!"), al_sym("pushed_w"), int64_t{1}),
                                        sexp(
                                          al_sym("progn"),
                                          sexp(al_sym("set!"), al_sym("wake_peer"), int64_t{1}),
                                          sexp(
                                            al_sym("set!"),
                                            al_sym("need_wake"),
                                            sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("ow"))
                                          ),
                                          sexp(
                                            al_sym("if"),
                                            sexp(
                                              al_sym("and"),
                                              sexp(al_sym("!="), al_sym("need_wake"), int64_t{0}),
                                              sexp(
                                                al_sym("=="),
                                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ow")), int64_t{8}),
                                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ow")), int64_t{16})
                                              )
                                            ),
                                            sexp(al_sym("set!"), al_sym("wake_peer"), int64_t{0})
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              ),
                              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("ow")),
                              sexp(al_sym("break"))
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("ow")),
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
                        sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("ow"), al_sym("need_wake"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("wake_peer"), int64_t{0}),
                        sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("ow"))
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("act"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act"))
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("pushed_w"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer_io", al_sym("w"))
        ),
        sexp(al_sym("ret"), al_sym("first_act"))
      )
    )
  );
}

/// Emit pooled 4 KiB (16 KiB AArch64) closure-capture block allocation and bounded release.
// local
[[nodiscard]] AlVal xa_acr_rt_core_cap_pool() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_cap_pgz",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
          int64_t{16384},
          int64_t{4096}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_cap_alloc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("mslot"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_mag_slot", int64_t{127520})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
          sexp(
            al_sym("let"),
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
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("hd"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("mslot")),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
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
                sexp(al_sym("ret"), al_sym("hd"))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cap_lock")),
          sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cap_free")),
          sexp(al_sym("cp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cap_cnt"))
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hd"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hd"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                int64_t{0},
                sexp(
                  al_sym("-"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0}),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_act")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(al_sym("ret"), al_sym("hd"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("pgz"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_cap_pgz")),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("pgz"),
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
            sexp(al_sym("<="), al_sym("m"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("ret"), al_sym("m"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_cap_release",
      sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("base"), int64_t{0}),
          sexp(al_sym("<="), al_sym("sz"), int64_t{0})
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("pgz"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_cap_pgz")),
          sexp(
            al_sym("pcap"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_pool_cap")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("sz"), al_sym("pgz")),
            sexp(al_sym(">"), al_sym("pcap"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("mslot"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_acr_mag_slot", int64_t{127520})
                ),
                sexp(
                  al_sym("wcap"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("pcap"), int64_t{16}),
                    al_sym("pcap"),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("cnt"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{8}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("cnt"), al_sym("wcap")),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("base")),
                        int64_t{0},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("mslot")),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{0},
                        al_sym("base")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{8},
                        sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("cnt"), int64_t{4}),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_act")),
                          int64_t{0},
                          int64_t{1}
                        )
                      ),
                      sexp(al_sym("ret"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cap_lock")),
                sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cap_free")),
                sexp(al_sym("cp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cap_cnt")),
                sexp(
                  al_sym("nw_c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("gmax"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("nw_c"), int64_t{16}),
                    sexp(al_sym("shl"), al_sym("nw_c"), int64_t{4}),
                    int64_t{256}
                  )
                ),
                sexp(
                  al_sym("gcap"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("pcap"), int64_t{16}),
                    al_sym("pcap"),
                    al_sym("gmax")
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("gcnt"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("gcnt"), al_sym("gcap")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("base")),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("fp")),
                      int64_t{0},
                      al_sym("base")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cp")),
                      int64_t{0},
                      sexp(al_sym("+"), al_sym("gcnt"), int64_t{1})
                    ),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_act")),
                      int64_t{0},
                      int64_t{1}
                    ),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                    sexp(al_sym("ret"))
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
            )
          )
        )
      ),
      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("base"), al_sym("sz")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_cap_reclaim_idle",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("wseq_s"), al_sym("i64")),
        sexp(al_sym("dl"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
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
          sexp(
            al_sym("keep"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("pcap"), int64_t{16}),
              int64_t{0},
              int64_t{4}
            )
          ),
          sexp(al_sym("pgz"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_cap_pgz")),
          sexp(al_sym("epfd"), al_sym("i64"), int64_t{-1}),
          sexp(
            al_sym("mslot"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48}),
              int64_t{127520}
            )
          )
        ),
        al_unquote(xa_acr_rt_core_idle_epfd()),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("keep"), int64_t{0}),
            sexp(
              al_sym("<="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("mslot")),
                int64_t{8}
              ),
              al_sym("keep")
            ),
            sexp(
              al_sym("<="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_cnt")),
                int64_t{0}
              ),
              al_sym("keep")
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("keep"), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("call"), "rt_acr_cap_trim_ready"), int64_t{0})
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym(">"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("mslot")),
                int64_t{8}
              ),
              al_sym("keep")
            ),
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
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("hd"), al_sym("pgz"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("cp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cap_cnt")),
            sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cap_free")),
            sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_cap_lock"))
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym(">"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cp")),
                  int64_t{0}
                ),
                al_sym("keep")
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
              al_sym("let"),
              sexp(sexp(al_sym("batch"), al_sym("i64"), int64_t{0})),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("gcnt"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0})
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
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{32}
                      ),
                      al_sym("wseq_s")
                    ),
                    sexp(al_sym(">"), al_sym("gcnt"), al_sym("keep"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("want"), al_sym("i64"), sexp(al_sym("-"), al_sym("gcnt"), al_sym("keep"))),
                      sexp(al_sym("n"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("want"), int64_t{16}),
                      sexp(al_sym("set!"), al_sym("want"), int64_t{16})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("n"), al_sym("want")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("hd"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
                          )
                        ),
                        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("hd"), int64_t{0}), sexp(al_sym("break"))),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("fp")),
                          int64_t{0},
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("hd")),
                          int64_t{0},
                          al_sym("batch")
                        ),
                        sexp(al_sym("set!"), al_sym("batch"), al_sym("hd")),
                        sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cp")),
                      int64_t{0},
                      sexp(al_sym("-"), al_sym("gcnt"), al_sym("n"))
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("batch"), int64_t{0}),
                sexp(al_sym("break"))
              ),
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
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("batch"), al_sym("pgz")),
                  sexp(al_sym("set!"), al_sym("batch"), al_sym("nx"))
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"))
      )
    )
  ));
}

/// Emit zero-mmap small closure-capture copying with fallback to rt_w2p_copy_capture.
// local
[[nodiscard]] AlVal xa_acr_rt_core_cap_copy() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_cap_copy_one_small",
      sexp(
        sexp(al_sym("vw"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("hp"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("ob"), al_sym("i64")),
        sexp(al_sym("tab"), al_sym("i64")),
        sexp(al_sym("cnt_slot"), al_sym("i64")),
        sexp(al_sym("bump_slot"), al_sym("i64")),
        sexp(al_sym("end_lim"), al_sym("i64")),
        sexp(al_sym("dst_tc"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("vw"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
            sexp(al_sym("=="), al_sym("vw"), int64_t{7})
          ),
          sexp(al_sym("ret"), al_sym("vw"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("vw"), al_sym("tg"))),
            sexp(
              al_sym("in_src"),
              al_sym("b1"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("obj"), al_sym("ns")),
                  sexp(al_sym("u<"), al_sym("obj"), al_sym("hp"))
                ),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("obj"), al_sym("os")),
                  sexp(al_sym("u<"), al_sym("obj"), al_sym("ob"))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("not"), al_sym("in_src")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0}),
                      int64_t{248}
                    ),
                    int64_t{40}
                  )
                ),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{5})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hdr"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{4}), int64_t{0}),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{144})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("call"),
                          "rt_w2p_sbin_register_tc",
                          al_sym("dst_tc"),
                          sexp(al_sym("-"), al_sym("obj"), int64_t{16})
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("ret"), int64_t{-3})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0}),
                      int64_t{248}
                    ),
                    int64_t{176}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pend"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("obj")),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{1}),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{2})
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pend"), int64_t{64})),
                      int64_t{0},
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("vw"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("idx"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("shr"), al_sym("obj"), int64_t{3}),
                    sexp(al_sym("shr"), al_sym("obj"), int64_t{10})
                  ),
                  int64_t{63}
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
                    al_sym("k"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("idx"), int64_t{4}))
                      ),
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("if"), sexp(al_sym("=="), al_sym("k"), int64_t{0}), sexp(al_sym("break"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("k"), al_sym("obj")),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("idx"), int64_t{4}))
                      ),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("idx"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}), int64_t{63})
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cnt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cnt_slot")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("hdr"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                ),
                sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
                sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
                sexp(
                  al_sym("dst"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("bump_slot")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{40})
                ),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym(">="), al_sym("cnt"), int64_t{48}),
                  sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("dst"), al_sym("totb")), al_sym("end_lim"))
                ),
                sexp(al_sym("ret"), int64_t{-2})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{176})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pend"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("obj")),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{1}),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{2})
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pend"), int64_t{64})),
                      int64_t{0},
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("nv"), al_sym("i64"), sexp(al_sym("or"), al_sym("dst"), al_sym("tg")))),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("bump_slot")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("dst"), al_sym("totb"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("idx"), int64_t{4}))
                  ),
                  int64_t{0},
                  al_sym("obj")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("idx"), int64_t{4}))
                  ),
                  int64_t{8},
                  al_sym("nv")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cnt_slot")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  sexp(al_sym("i64->ptr"), al_sym("obj")),
                  al_sym("totb")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{176})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("pend2"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("dst")),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("pend2"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("pend2"), int64_t{1}),
                        sexp(al_sym("!="), al_sym("pend2"), int64_t{2})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("call"),
                            "rt_w1s_fut_weak_reg_tc",
                            al_sym("dst_tc"),
                            al_sym("dst"),
                            al_sym("pend2"),
                            int64_t{0}
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("ret"), int64_t{-3}),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pend2"), int64_t{56})),
                          int64_t{0},
                          int64_t{1}
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("nv"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_copy_capture",
      sexp(sexp(al_sym("clo"), al_sym("val")), sexp(al_sym("dst_tc"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val"), al_sym("i64"), al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("clo"))),
          sexp(al_sym("cobj"), al_sym("i64"), sexp(al_sym("-"), al_sym("cw"), int64_t{4})),
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
          sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
          sexp(
            al_sym("in_n"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
              sexp(al_sym("u>="), al_sym("cobj"), al_sym("ns")),
              sexp(al_sym("u<"), al_sym("cobj"), al_sym("hp"))
            )
          ),
          sexp(
            al_sym("in_o"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("os"), int64_t{0}),
              sexp(al_sym("u>="), al_sym("cobj"), al_sym("os")),
              sexp(al_sym("u<"), al_sym("cobj"), al_sym("ob"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("not"), sexp(al_sym("or"), al_sym("in_n"), al_sym("in_o"))),
          sexp(al_sym("ret"), al_sym("clo"), int64_t{0}, int64_t{0}, int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("pgz"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_cap_pgz")),
            sexp(al_sym("blk"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_cap_alloc"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("blk"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_w2p_copy_capture", al_sym("clo"), al_sym("dst_tc"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tab"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1024}))
              ),
              sexp(
                al_sym("cnt_slot"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(
                al_sym("bump_slot"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(al_sym("end_lim"), al_sym("i64"), sexp(al_sym("+"), al_sym("blk"), al_sym("pgz"))),
              sexp(al_sym("zi"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("zi"), int64_t{1024}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), al_sym("zi"))),
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("zi"), sexp(al_sym("+"), al_sym("zi"), int64_t{16}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cnt_slot")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("bump_slot")),
              int64_t{0},
              al_sym("blk")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ncw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_cap_copy_one_small",
                    al_sym("cw"),
                    al_sym("ns"),
                    al_sym("hp"),
                    al_sym("os"),
                    al_sym("ob"),
                    al_sym("tab"),
                    al_sym("cnt_slot"),
                    al_sym("bump_slot"),
                    al_sym("end_lim"),
                    al_sym("dst_tc")
                  )
                ),
                sexp(al_sym("ovf"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("ncw"), int64_t{-1}),
                  sexp(al_sym("=="), al_sym("ncw"), int64_t{-3})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_acr_cap_release", al_sym("blk"), al_sym("pgz")),
                  sexp(al_sym("ret"), sexp(nullptr), al_sym("ncw"), int64_t{0}, int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ncw"), int64_t{-2}),
                sexp(al_sym("set!"), al_sym("ovf"), int64_t{1})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("scan"), al_sym("i64"), al_sym("blk"))),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("ovf"), int64_t{0}),
                    sexp(
                      al_sym("u<"),
                      al_sym("scan"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("bump_slot")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("hdr"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("scan")),
                          int64_t{0}
                        )
                      ),
                      sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
                      sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
                      sexp(al_sym("sbeg"), al_sym("i64"), int64_t{0}),
                      sexp(al_sym("send"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{8}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("sbeg"), sexp(al_sym("+"), al_sym("scan"), int64_t{8})),
                        sexp(al_sym("set!"), al_sym("send"), sexp(al_sym("+"), al_sym("scan"), int64_t{24}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{24}),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{176}),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{200})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("sbeg"), sexp(al_sym("+"), al_sym("scan"), int64_t{8})),
                          sexp(al_sym("set!"), al_sym("send"), sexp(al_sym("+"), al_sym("scan"), int64_t{16}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("sbeg"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
                            sexp(al_sym("set!"), al_sym("send"), sexp(al_sym("+"), al_sym("scan"), int64_t{24}))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("set!"), al_sym("sbeg"), sexp(al_sym("+"), al_sym("scan"), int64_t{32})),
                              sexp(al_sym("set!"), al_sym("send"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb")))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                                sexp(al_sym("=="), al_sym("sub"), int64_t{232})
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("set!"), al_sym("sbeg"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
                                sexp(al_sym("set!"), al_sym("send"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb")))
                              )
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("p"), al_sym("i64"), al_sym("sbeg"))),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("u<"), al_sym("p"), al_sym("send")),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(
                              al_sym("ov"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                            ),
                            sexp(
                              al_sym("nv"),
                              al_sym("i64"),
                              sexp(
                                al_sym("call"),
                                "rt_acr_cap_copy_one_small",
                                al_sym("ov"),
                                al_sym("ns"),
                                al_sym("hp"),
                                al_sym("os"),
                                al_sym("ob"),
                                al_sym("tab"),
                                al_sym("cnt_slot"),
                                al_sym("bump_slot"),
                                al_sym("end_lim"),
                                al_sym("dst_tc")
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("=="), al_sym("nv"), int64_t{-1}),
                              sexp(al_sym("=="), al_sym("nv"), int64_t{-3})
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("call-void"), "rt_acr_cap_release", al_sym("blk"), al_sym("pgz")),
                              sexp(al_sym("ret"), sexp(nullptr), al_sym("nv"), int64_t{0}, int64_t{0})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("nv"), int64_t{-2}),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("set!"), al_sym("ovf"), int64_t{1}),
                              sexp(al_sym("break"))
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("p")),
                            int64_t{0},
                            al_sym("nv")
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8}))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("scan"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb")))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ovf"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w2p_sbin_release_all_tc", al_sym("dst_tc"), int64_t{1}),
                  sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("dst_tc"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("dst_tc")),
                  sexp(al_sym("call-void"), "rt_w1s_fut_weak_unmap_tab", al_sym("dst_tc")),
                  sexp(al_sym("call-void"), "rt_acr_cap_release", al_sym("blk"), al_sym("pgz")),
                  sexp(al_sym("tailcall"), "rt_w2p_copy_capture", al_sym("clo"), al_sym("dst_tc"))
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), al_sym("ncw")),
                al_sym("blk"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("bump_slot")),
                  int64_t{0}
                ),
                al_sym("end_lim")
              )
            )
          )
        )
      )
    )
  );
}

/// Emit the ACR old-gen slab pool's size classes (buckets: 64K, 128K, 256K, 512K, 1M, 2M), the promotion limit of a
/// pooled slab, and the byte cap with its CAS reservation.
// local
[[nodiscard]] AlVal xa_acr_rt_core_old_pool_sizing() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_old_bucket",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{65536}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{131072}),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{262144}),
        sexp(al_sym("ret"), int64_t{2})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{524288}),
        sexp(al_sym("ret"), int64_t{3})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{1048576}),
        sexp(al_sym("ret"), int64_t{4})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{2097152}),
        sexp(al_sym("ret"), int64_t{5})
      ),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_old_soft_end",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("osz"), al_sym("i64"), sexp(al_sym("-"), al_sym("oe"), al_sym("os")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("osz"), int64_t{65536}),
            sexp(al_sym("u>"), al_sym("osz"), int64_t{2097152}),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), al_sym("osz"), sexp(al_sym("-"), al_sym("osz"), int64_t{1})),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tc")),
                int64_t{122904}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), al_sym("oe"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("semi"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{80})
            ),
            sexp(
              al_sym("lim"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  al_sym("os"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("semi"), int64_t{65536}),
                      int64_t{65536},
                      al_sym("semi")
                    ),
                    al_sym("nsz")
                  )
                ),
                int64_t{4096}
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("lim"), al_sym("oe")),
              al_sym("lim"),
              al_sym("oe")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_old_pool_reserve",
      sexp(sexp(al_sym("sz"), al_sym("i64")), sexp(al_sym("cap"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_bytes"))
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
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("bp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("cur"), int64_t{0}),
                sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), al_sym("sz")), al_sym("cap"))
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("_old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                al_sym("bp"),
                int64_t{0},
                al_sym("cur"),
                sexp(al_sym("+"), al_sym("cur"), al_sym("sz"))
              ),
              sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret"), int64_t{1}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_old_pool_cap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_old_pool_cap")),
          sexp(
            al_sym("raw"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cp")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("raw"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ocap"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_parse_env_u64",
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_old_pool_cap")),
                  int64_t{23},
                  int64_t{67108864},
                  int64_t{0},
                  int64_t{1073741824}
                )
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("+"), al_sym("ocap"), int64_t{1})
              ),
              sexp(
                al_sym("set!"),
                al_sym("raw"),
                sexp(
                  al_sym("if"),
                  al_sym("ok"),
                  sexp(al_sym("+"), al_sym("ocap"), int64_t{1}),
                  al_sym("old")
                )
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("raw"), int64_t{0}),
            sexp(al_sym("-"), al_sym("raw"), int64_t{1}),
            int64_t{0}
          )
        )
      )
    )
  );
}

/// Emit byte-capped power-of-2 ACR old-gen slab pool allocation and release (zero-filled reuse, warm or page-dropped).
// local
[[nodiscard]] AlVal xa_acr_rt_core_old_pool() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_old_alloc",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_old_bucket", al_sym("sz"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("b"), int64_t{0}),
              sexp(al_sym("call"), "rt_acr_old_pool_cap"),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("b"), int64_t{0}),
            sexp(al_sym(">"), al_sym("cap"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "acr_old_bkt_act"),
                  sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                )
              ),
              int64_t{0},
              int64_t{1}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("mslot"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_mag_slot",
                    sexp(al_sym("+"), int64_t{127792}, sexp(al_sym("shl"), al_sym("b"), int64_t{4}))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
                sexp(
                  al_sym("let"),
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
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("hd"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{0},
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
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
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("hd")),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_bytes")),
                        int64_t{0},
                        sexp(al_sym("-"), int64_t{0}, al_sym("sz"))
                      ),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_hits")),
                        int64_t{0},
                        int64_t{1}
                      ),
                      sexp(al_sym("ret"), al_sym("hd"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_old_pool_lock")),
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
                )
              ),
              sexp(
                al_sym("if"),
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
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("hd"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("fp")),
                          int64_t{0},
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cp")),
                          int64_t{0},
                          sexp(
                            al_sym("-"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0}),
                            int64_t{1}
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
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("hd")),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_bytes")),
                          int64_t{0},
                          sexp(al_sym("-"), int64_t{0}, al_sym("sz"))
                        ),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_hits")),
                          int64_t{0},
                          int64_t{1}
                        ),
                        sexp(al_sym("ret"), al_sym("hd"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("lk")),
                    int64_t{0},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_misses")),
              int64_t{0},
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("sys"),
            al_sym("mmap"),
            int64_t{0},
            al_sym("sz"),
            int64_t{3},
            int64_t{34},
            int64_t{-1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_old_dn_zero",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("pg"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("st"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_old_pool_dnz")),
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("st")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("v"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("if"), sexp(al_sym("=="), al_sym("v"), int64_t{1}), int64_t{1}, int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{0},
              int64_t{-1}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_madvise_inward",
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("p"), al_sym("pg"))
                  )
                ),
                sexp(
                  al_sym("ok"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0}),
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
                sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  int64_t{0},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("st")),
                int64_t{0},
                sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ok"), int64_t{0}), int64_t{2}, int64_t{1})
              ),
              sexp(al_sym("ret"), al_sym("ok"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_old_zero",
      sexp(
        sexp(al_sym("p"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("zlen"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("pg"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_pagesz"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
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
            sexp(al_sym(">="), al_sym("pg"), int64_t{4096}),
            sexp(al_sym("u<"), al_sym("pg"), al_sym("zlen")),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), al_sym("p"), sexp(al_sym("-"), al_sym("pg"), int64_t{1})),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), al_sym("sz"), sexp(al_sym("-"), al_sym("pg"), int64_t{1})),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("call"),
                "rt_acr_old_dn_zero",
                sexp(al_sym("+"), al_sym("p"), al_sym("pg")),
                al_sym("pg")
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("memset"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              al_sym("pg")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_acr_madvise_inward",
                  sexp(al_sym("+"), al_sym("p"), al_sym("pg")),
                  sexp(
                    al_sym("+"),
                    al_sym("p"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("+"), al_sym("zlen"), sexp(al_sym("-"), al_sym("pg"), int64_t{1})),
                      sexp(al_sym("-"), int64_t{0}, al_sym("pg"))
                    )
                  )
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("memset"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("pg"))),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                sexp(al_sym("-"), al_sym("zlen"), al_sym("pg"))
              )
            )
          ),
          sexp(
            al_sym("memset"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
            al_sym("zlen")
          )
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_old_free",
      sexp(
        sexp(al_sym("p"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("used"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(al_sym("<="), al_sym("sz"), int64_t{0})
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), sexp(al_sym("call"), "rt_acr_cap_pgz")),
        sexp(al_sym("tailcall"), "rt_acr_cap_release", al_sym("p"), al_sym("sz"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_old_bucket", al_sym("sz"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("b"), int64_t{0}),
              sexp(al_sym("call"), "rt_acr_old_pool_cap"),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("b"), int64_t{0}),
            sexp(al_sym(">"), al_sym("cap"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_old_pool_reserve", al_sym("sz"), al_sym("cap")),
              int64_t{0}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("zlen0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<"), al_sym("used"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("used"), al_sym("sz"))
                    ),
                    al_sym("sz"),
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("used"), int64_t{7}), int64_t{-8})
                  )
                ),
                sexp(
                  al_sym("zlen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("zlen0"), al_sym("sz")),
                    al_sym("sz"),
                    al_sym("zlen0")
                  )
                ),
                sexp(
                  al_sym("mslot"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_mag_slot",
                    sexp(al_sym("+"), int64_t{127792}, sexp(al_sym("shl"), al_sym("b"), int64_t{4}))
                  )
                ),
                sexp(
                  al_sym("wcap"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("b"), int64_t{3}),
                    int64_t{1},
                    sexp(al_sym("shr"), int64_t{8}, al_sym("b"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("cnt"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{8}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("cnt"), al_sym("wcap")),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("zlen"), int64_t{0}),
                        sexp(
                          al_sym("memset"),
                          sexp(al_sym("i64->ptr"), al_sym("p")),
                          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                          al_sym("zlen")
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("p")),
                        int64_t{0},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("mslot")),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{0},
                        al_sym("p")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{8},
                        sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
                      ),
                      sexp(al_sym("ret"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("zlen"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_old_zero", al_sym("p"), al_sym("sz"), al_sym("zlen"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_old_pool_lock")),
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
                  )
                ),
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
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("fp")),
                  int64_t{0},
                  al_sym("p")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cp")),
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0}),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("lk")),
                  int64_t{0},
                  int64_t{0}
                )
              ),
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
                sexp(
                  al_sym("call-void"),
                  "rt_acr_old_pool_trim_idle",
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{-1}
                )
              ),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("p"), al_sym("sz")),
      sexp(al_sym("ret"))
    )
  );
}

/// Return Alien-S v2 routines for env config parsing, the refcounted descriptor pool,
/// 65536-bucket actor hash table, runqueue helpers, and lazy main actor setup.
[[nodiscard]] AlVal xa_acr_rt_core_routines() {
  return al_quasiquote(sexp(
    al_unquote_splice(xa_acr_rt_core_env_and_tc_cleanup()),
    al_unquote_splice(xa_acr_rt_core_slab_alloc()),
    al_unquote_splice(xa_acr_rt_core_slab_release()),
    al_unquote_splice(xa_acr_rt_core_slab_idle()),
    al_unquote_splice(xa_acr_rt_core_tc_pool_get()),
    al_unquote_splice(xa_acr_rt_core_tc_pool_state()),
    al_unquote_splice(xa_acr_rt_core_cap_pool()),
    al_unquote_splice(xa_acr_rt_core_cap_copy()),
    al_unquote_splice(xa_acr_rt_core_old_pool_sizing()),
    al_unquote_splice(xa_acr_rt_core_old_pool()),
    al_unquote_splice(xa_acr_rt_old_pool_maint()),
    al_unquote_splice(xa_acr_rt_old_pool_drain()),
    al_unquote_splice(xa_acr_rt_core_compact_blocks()),
    al_unquote_splice(xa_acr_rt_core_msg_mag()),
    al_unquote_splice(xa_acr_rt_core_msg_pool()),
    al_unquote_splice(xa_acr_rt_core_msg_pool_maint()),
    al_unquote_splice(xa_acr_rt_core_sparse_snapshot()),
    al_unquote_splice(xa_acr_rt_core_stack_image()),
    al_unquote_splice(xa_acr_rt_core_stack_attach()),
    al_unquote_splice(xa_acr_rt_core_spawn_args()),
    al_unquote_splice(xa_acr_rt_core_descriptors()),
    al_unquote_splice(xa_acr_rt_core_actor_table()),
    al_unquote_splice(xa_acr_rt_core_actor_table_unlink()),
    al_unquote_splice(xa_acr_rt_core_timer_heap()),
    al_unquote_splice(xa_acr_rt_core_runqueue_pop()),
    al_unquote_splice(xa_acr_rt_core_peer_wake()),
    al_unquote_splice(xa_acr_rt_core_steal()),
    al_unquote_splice(xa_acr_rt_core_io_wake()),
    al_unquote_splice(xa_acr_rt_core_io_wake_batch()),
    al_unquote_splice(xa_acr_rt_core_main_actor())
  ));
}

