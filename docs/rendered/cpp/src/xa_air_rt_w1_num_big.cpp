// [Alien pure view (cpp) | 16 fns, 0 structs | 0 effectful]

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

/// Wave 1 numeric routines rt_err_f64_int through rt_w1n_alloc_big_raw_slow (part 1 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_1() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_err_f64_int",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_f64_int"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_fatal_sb_mem",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{424})
        ),
        int64_t{0},
        int64_t{1}
      ),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1n_sb_mem"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_ws_prefix",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("c"), int64_t{32}),
                sexp(al_sym("!="), al_sym("c"), int64_t{10}),
                sexp(al_sym("!="), al_sym("c"), int64_t{9}),
                sexp(al_sym("!="), al_sym("c"), int64_t{13})
              ),
              sexp(al_sym("break"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), al_sym("i"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_s2n_ws_fuel",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_w1n_sb_charge",
        sexp(
          al_sym("+"),
          sexp(al_sym("call"), "rt_w1n_ws_prefix", al_sym("buf"), al_sym("n")),
          int64_t{1}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_sb_charge",
      sexp(sexp(al_sym("cost"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{320})),
              int64_t{0}
            ),
            int64_t{2}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("cur"), al_sym("cost")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                  int64_t{0},
                  int64_t{-1}
                ),
                sexp(al_sym("call-void"), "rt_sandbox_fuel_err"),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
              int64_t{0},
              sexp(al_sym("-"), al_sym("cur"), al_sym("cost"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_alloc_big",
      sexp(sexp(al_sym("nlimbs"), al_sym("i64")), sexp(al_sym("sign"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("u<="), al_sym("nlimbs"), int64_t{4}),
          sexp(al_sym("u>="), al_sym("nlimbs"), int64_t{1}),
          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("nlimbs"), int64_t{2}), int64_t{31}),
                int64_t{-8}
              )
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), al_sym("totb")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("end"), al_sym("p")),
              sexp(al_sym("u<="), al_sym("end"), sexp(al_sym("hl-get")))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))),
              sexp(al_sym("hp-set"), al_sym("end")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{48})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("sign")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("nlimbs")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("nlimbs"), int64_t{2}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{32}, int64_t{0})
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{6}))
              )
            )
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_w1n_alloc_big_slow", al_sym("nlimbs"), al_sym("sign"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_alloc_big_slow",
      sexp(sexp(al_sym("nlimbs"), al_sym("i64")), sexp(al_sym("sign"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("nlimbs"), int64_t{0}),
          sexp(al_sym(">"), al_sym("nlimbs"), int64_t{134217720})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_prim_oob"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym(">"), al_sym("nlimbs"), int64_t{4096})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1n_fatal_sb_mem"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("nlimbs"), int64_t{2}), int64_t{31}),
              int64_t{-8}
            )
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{48})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("sign")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("nlimbs")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{24})),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("off"), al_sym("totb")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("off"))),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{6}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_alloc_big_raw",
      sexp(sexp(al_sym("nlimbs"), al_sym("i64")), sexp(al_sym("sign"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("u<="), al_sym("nlimbs"), int64_t{4}),
          sexp(al_sym("u>"), al_sym("nlimbs"), int64_t{134217720}),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
        ),
        sexp(al_sym("tailcall"), "rt_alloc_big", al_sym("nlimbs"), al_sym("sign"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("nlimbs"), int64_t{2}), int64_t{31}),
              int64_t{-8}
            )
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), al_sym("totb")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("end"), al_sym("p")),
            sexp(al_sym("u<="), al_sym("end"), sexp(al_sym("hl-get")))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))),
            sexp(al_sym("hp-set"), al_sym("end")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{48})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("sign")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("nlimbs")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
              int64_t{0}
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{6}))
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1n_alloc_big_raw_slow",
          al_sym("totb"),
          al_sym("nlimbs"),
          al_sym("sign")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_alloc_big_raw_slow",
      sexp(
        sexp(al_sym("totb"), al_sym("i64")),
        sexp(al_sym("nlimbs"), al_sym("i64")),
        sexp(al_sym("sign"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{48})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("sign")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("nlimbs")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
          int64_t{0}
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{6}))
        )
      )
    )
  );
}

/// Wave 1 numeric routines rt_big_norm through rt_val_to_i64_checked (part 2 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_2() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_big_norm",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(al_sym("ret"), al_sym("x"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{6})),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("limbs_p"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{24}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("top"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      al_sym("limbs_p"),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("n"), int64_t{1}), int64_t{4})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("top"), int64_t{0}),
                sexp(al_sym("break")),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("-"), al_sym("n"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("n"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("obj")),
            int64_t{16},
            al_sym("n")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{2}),
            sexp(al_sym("ret"), al_sym("x"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("u"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("limbs_p"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("n"), int64_t{2}),
              sexp(
                al_sym("set!"),
                al_sym("u"),
                sexp(
                  al_sym("or"),
                  al_sym("u"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("limbs_p"), int64_t{4})
                    ),
                    int64_t{32}
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sign"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("sign"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<="), al_sym("u"), int64_t{1152921504606846975LL}),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("u"), int64_t{3}))
                  ),
                  sexp(al_sym("ret"), al_sym("x"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<="), al_sym("u"), int64_t{1152921504606846976LL}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("i64->val"),
                      sexp(al_sym("shl"), sexp(al_sym("-"), int64_t{0}, al_sym("u")), int64_t{3})
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("x"))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_to_big",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(al_sym("ret"), al_sym("x"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3})),
            sexp(
              al_sym("sign"),
              al_sym("i64"),
              sexp(al_sym("if"), sexp(al_sym("<"), al_sym("v"), int64_t{0}), int64_t{-1}, int64_t{1})
            ),
            sexp(
              al_sym("u"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("v"), int64_t{0}),
                sexp(al_sym("-"), int64_t{0}, al_sym("v")),
                al_sym("v")
              )
            ),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("shr"), al_sym("u"), int64_t{32})),
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(al_sym("if"), sexp(al_sym("=="), al_sym("hi"), int64_t{0}), int64_t{1}, int64_t{2})
            ),
            sexp(
              al_sym("b"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_alloc_big", al_sym("nl"), al_sym("sign"))
            ),
            sexp(
              al_sym("bo"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{6})
            ),
            sexp(
              al_sym("lp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bo"), int64_t{24}))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("lp"),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i32"), al_sym("u"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("nl"), int64_t{2}),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("lp"),
              int64_t{4},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("hi"))
            )
          ),
          sexp(al_sym("ret"), al_sym("b"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_u64_to_val",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("x"), int64_t{1152921504606846975LL}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("b"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_alloc_big", int64_t{2}, int64_t{1})
          ),
          sexp(
            al_sym("bo"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{6})
          ),
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bo"), int64_t{24}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("lp"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("x"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("lp"),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("shr"), al_sym("x"), int64_t{32}))
        ),
        sexp(al_sym("ret"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_i64_to_val",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">="), al_sym("x"), int64_t{-1152921504606846976LL}),
          sexp(al_sym("<="), al_sym("x"), int64_t{1152921504606846975LL})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("x"), int64_t{1152921504606846975LL}),
        sexp(al_sym("tailcall"), "rt_u64_to_val", al_sym("x"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("u"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("x"))),
          sexp(
            al_sym("b"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_alloc_big", int64_t{2}, int64_t{-1})
          ),
          sexp(
            al_sym("bo"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{6})
          ),
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bo"), int64_t{24}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("lp"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("u"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("lp"),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("shr"), al_sym("u"), int64_t{32}))
        ),
        sexp(al_sym("ret"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_val_to_i64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_val_to_i64_checked", al_sym("x"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_val_to_raw_i64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_val_to_i64_checked", al_sym("x"), int64_t{1})
    ),
    sexp(
      al_sym("routine"),
      "rt_val_to_i64_overflow",
      sexp(sexp(al_sym("raw"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("raw"), int64_t{0}),
        sexp(al_sym("tailcall"), "rt_prim_oob")
      ),
      sexp(al_sym("tailcall"), "rt_err_i64raw_ovf")
    ),
    sexp(
      al_sym("routine"),
      "rt_val_to_i64_checked",
      sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("raw"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tg"), int64_t{6}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{6})),
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("nl"), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_val_to_i64_overflow", al_sym("raw")),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("u"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nl"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("lp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{24}))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("u"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("lp"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("nl"), int64_t{2}),
                  sexp(
                    al_sym("set!"),
                    al_sym("u"),
                    sexp(
                      al_sym("or"),
                      al_sym("u"),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("lp"), int64_t{4})
                        ),
                        int64_t{32}
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sign"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("sign"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("u"), int64_t{-9223372036854775807LL-1}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_val_to_i64_overflow", al_sym("raw")),
                      sexp(al_sym("ret"), int64_t{0})
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("u"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("u"), int64_t{-9223372036854775807LL-1}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_val_to_i64_overflow", al_sym("raw")),
                      sexp(al_sym("ret"), int64_t{0})
                    )
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("-"), int64_t{0}, al_sym("u")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Wave 1 numeric routines rt_big_cmp_abs through rt_big_sub_abs (part 3 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_3() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_big_cmp_abs",
    sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("pa"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{6})
          )
        ),
        sexp(
          al_sym("pb"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{6})
          )
        ),
        sexp(
          al_sym("na"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("pa"), int64_t{16})
        ),
        sexp(
          al_sym("nb"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("pb"), int64_t{16})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<"), al_sym("na"), al_sym("nb")),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("na"), al_sym("nb")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), al_sym("na"))),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("i"), int64_t{2}),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{2})),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("va"),
                al_sym("i64"),
                sexp(al_sym("loadx"), al_sym("i64"), al_sym("pa"), al_sym("i"), int64_t{4}, int64_t{24})
              ),
              sexp(
                al_sym("vb"),
                al_sym("i64"),
                sexp(al_sym("loadx"), al_sym("i64"), al_sym("pb"), al_sym("i"), int64_t{4}, int64_t{24})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("va"), al_sym("vb")),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("va"), al_sym("vb")),
                  int64_t{-1},
                  int64_t{1}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("i"), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("va"),
                al_sym("i32"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("pa"), int64_t{24})
              ),
              sexp(
                al_sym("vb"),
                al_sym("i32"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("pb"), int64_t{24})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("va"), al_sym("vb")),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("va"), al_sym("vb")),
                  int64_t{-1},
                  int64_t{1}
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  ), sexp(al_sym("routine"), "rt_big_add_abs", sexp(
    sexp(al_sym("a"), al_sym("val")),
    sexp(al_sym("b"), al_sym("val")),
    sexp(al_sym("sign"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("na"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{6})
          ),
          int64_t{16}
        )
      ),
      sexp(
        al_sym("nb"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{6})
          ),
          int64_t{16}
        )
      ),
      sexp(al_sym("a_long"), al_sym("b1"), sexp(al_sym("u>="), al_sym("na"), al_sym("nb"))),
      sexp(
        al_sym("n"),
        al_sym("i64"),
        sexp(al_sym("select"), al_sym("a_long"), al_sym("na"), al_sym("nb"))
      ),
      sexp(
        al_sym("k"),
        al_sym("i64"),
        sexp(al_sym("select"), al_sym("a_long"), al_sym("nb"), al_sym("na"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
      sexp(
        al_sym("call-void"),
        "rt_w1n_sb_charge",
        sexp(al_sym("+"), al_sym("n"), int64_t{2})
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("out"),
          al_sym("val"),
          sexp(
            al_sym("call"),
            "rt_w1n_alloc_big_raw",
            sexp(al_sym("+"), al_sym("n"), int64_t{1}),
            al_sym("sign")
          )
        ),
        sexp(
          al_sym("la"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{18})
          )
        ),
        sexp(
          al_sym("lb"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{18})
          )
        ),
        sexp(
          al_sym("lo"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{18})
          )
        ),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("carry"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("kp"), al_sym("i64"), sexp(al_sym("shr"), al_sym("k"), int64_t{1})),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("j"), al_sym("kp")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(al_sym("loadx"), al_sym("i64"), al_sym("la"), al_sym("j"), int64_t{8}, int64_t{0})
              ),
              sexp(
                al_sym("y"),
                al_sym("i64"),
                sexp(al_sym("loadx"), al_sym("i64"), al_sym("lb"), al_sym("j"), int64_t{8}, int64_t{0})
              ),
              sexp(
                true,
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("x"), al_sym("y")), al_sym("carry"))
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              al_sym("lo"),
              al_sym("j"),
              int64_t{8},
              int64_t{0},
              true
            ),
            sexp(
              al_sym("set!"),
              al_sym("carry"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("and"), al_sym("x"), al_sym("y")),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("or"), al_sym("x"), al_sym("y")),
                    sexp(al_sym("xor"), true, int64_t{-1})
                  )
                ),
                int64_t{63}
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("shl"), al_sym("kp"), int64_t{1}))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("i"), al_sym("k")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("s"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("la"), al_sym("i"), int64_t{4}, int64_t{0})
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("lb"), al_sym("i"), int64_t{4}, int64_t{0})
                  )
                ),
                al_sym("carry")
              )
            )
          ),
          sexp(
            al_sym("storex"),
            al_sym("i32"),
            al_sym("lo"),
            al_sym("i"),
            int64_t{4},
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i32"), al_sym("s"))
          ),
          sexp(al_sym("set!"), al_sym("carry"), sexp(al_sym("shr"), al_sym("s"), int64_t{32})),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rest"),
            al_sym("ptr"),
            sexp(al_sym("if"), al_sym("a_long"), al_sym("la"), al_sym("lb"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rp"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("rest"), sexp(al_sym("shl"), al_sym("i"), int64_t{2}))
            ),
            sexp(
              al_sym("op"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("i"), int64_t{2}))
            ),
            sexp(
              al_sym("rn"),
              al_sym("i64"),
              sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("n"), al_sym("i")), int64_t{1})
            ),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("j"), al_sym("rn")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("x"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i64"), al_sym("rp"), al_sym("j"), int64_t{8}, int64_t{0})
                ),
                sexp(true, al_sym("i64"), sexp(al_sym("+"), al_sym("x"), al_sym("carry")))
              ),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                al_sym("op"),
                al_sym("j"),
                int64_t{8},
                int64_t{0},
                true
              ),
              sexp(
                al_sym("set!"),
                al_sym("carry"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("and"), al_sym("x"), sexp(al_sym("xor"), true, int64_t{-1})),
                  int64_t{63}
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("i"),
            sexp(al_sym("+"), al_sym("i"), sexp(al_sym("shl"), al_sym("rn"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("s"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      al_sym("rest"),
                      al_sym("i"),
                      int64_t{4},
                      int64_t{0}
                    )
                  ),
                  al_sym("carry")
                )
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("i32"),
              al_sym("lo"),
              al_sym("i"),
              int64_t{4},
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("s"))
            ),
            sexp(al_sym("set!"), al_sym("carry"), sexp(al_sym("shr"), al_sym("s"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      ),
      sexp(
        al_sym("storex"),
        al_sym("i32"),
        al_sym("lo"),
        al_sym("n"),
        int64_t{4},
        int64_t{0},
        sexp(al_sym("trunc"), al_sym("i32"), al_sym("carry"))
      ),
      sexp(al_sym("tailcall"), "rt_big_norm", al_sym("out"))
    )
  )), sexp(
    al_sym("routine"),
    "rt_big_sub_abs",
    sexp(
      sexp(al_sym("a"), al_sym("val")),
      sexp(al_sym("b"), al_sym("val")),
      sexp(al_sym("sign"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("na"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{6})
            ),
            int64_t{16}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1n_sb_charge",
          sexp(al_sym("+"), al_sym("na"), int64_t{1})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w1n_alloc_big_raw", al_sym("na"), al_sym("sign"))
          ),
          sexp(
            al_sym("nb"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{6})
              ),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("la"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{18})
            )
          ),
          sexp(
            al_sym("lb"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{18})
            )
          ),
          sexp(
            al_sym("lo"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{18})
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("borrow"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("kp"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nb"), int64_t{1})),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("j"), al_sym("kp")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("x"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i64"), al_sym("la"), al_sym("j"), int64_t{8}, int64_t{0})
                ),
                sexp(
                  al_sym("y"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i64"), al_sym("lb"), al_sym("j"), int64_t{8}, int64_t{0})
                ),
                sexp(
                  true,
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("-"), al_sym("x"), al_sym("y")), al_sym("borrow"))
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                al_sym("lo"),
                al_sym("j"),
                int64_t{8},
                int64_t{0},
                true
              ),
              sexp(
                al_sym("set!"),
                al_sym("borrow"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("and"), sexp(al_sym("xor"), al_sym("x"), int64_t{-1}), al_sym("y")),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("xor"), sexp(al_sym("xor"), al_sym("x"), al_sym("y")), int64_t{-1}),
                      true
                    )
                  ),
                  int64_t{63}
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("shl"), al_sym("kp"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("i"), al_sym("nb")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("la"), al_sym("i"), int64_t{4}, int64_t{0})
                    ),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("lb"), al_sym("i"), int64_t{4}, int64_t{0})
                    )
                  ),
                  al_sym("borrow")
                )
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("i32"),
              al_sym("lo"),
              al_sym("i"),
              int64_t{4},
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("d"))
            ),
            sexp(al_sym("set!"), al_sym("borrow"), sexp(al_sym("shr"), al_sym("d"), int64_t{63})),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rp"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("la"), sexp(al_sym("shl"), al_sym("i"), int64_t{2}))
            ),
            sexp(
              al_sym("op"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("i"), int64_t{2}))
            ),
            sexp(
              al_sym("rn"),
              al_sym("i64"),
              sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("na"), al_sym("i")), int64_t{1})
            ),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("j"), al_sym("rn")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("x"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i64"), al_sym("rp"), al_sym("j"), int64_t{8}, int64_t{0})
                ),
                sexp(true, al_sym("i64"), sexp(al_sym("-"), al_sym("x"), al_sym("borrow")))
              ),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                al_sym("op"),
                al_sym("j"),
                int64_t{8},
                int64_t{0},
                true
              ),
              sexp(
                al_sym("set!"),
                al_sym("borrow"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("and"), sexp(al_sym("xor"), al_sym("x"), int64_t{-1}), true),
                  int64_t{63}
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("i"),
            sexp(al_sym("+"), al_sym("i"), sexp(al_sym("shl"), al_sym("rn"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("i"), al_sym("na")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("la"), al_sym("i"), int64_t{4}, int64_t{0})
                  ),
                  al_sym("borrow")
                )
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("i32"),
              al_sym("lo"),
              al_sym("i"),
              int64_t{4},
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("d"))
            ),
            sexp(al_sym("set!"), al_sym("borrow"), sexp(al_sym("shr"), al_sym("d"), int64_t{63})),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("tailcall"), "rt_big_norm", al_sym("out"))
      )
    )
  ));
}

/// Wave 1 numeric routines rt_neg through rt_mul2 (part 4 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_4() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_neg",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("d"), al_sym("i64")), sexp(al_sym("ov"), al_sym("b1"))),
            sexp(al_sym("sub-ovf"), int64_t{0}, al_sym("w")),
            sexp(
              al_sym("if"),
              sexp(al_sym("not"), al_sym("ov")),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("d")))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("bx"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("x"))),
            sexp(
              al_sym("ob0"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bx")), int64_t{6})
            ),
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ob0")),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("sg"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ob0")), int64_t{8})
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_alloc_big", al_sym("nl"), al_sym("sg"))
            ),
            sexp(
              al_sym("lb"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bx")), int64_t{6}),
                  int64_t{24}
                )
              )
            ),
            sexp(
              al_sym("lo"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{6}),
                  int64_t{24}
                )
              )
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("i"), al_sym("nl")),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("lo"),
              sexp(al_sym("*"), al_sym("i"), int64_t{4}),
              sexp(
                al_sym("load"),
                al_sym("i32"),
                al_sym("lb"),
                sexp(al_sym("*"), al_sym("i"), int64_t{4})
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("tailcall"), "rt_big_norm", al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_f64_both",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
          sexp(al_sym("ret"), int64_t{0})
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
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                int64_t{0}
              ),
              int64_t{248}
            ),
            int64_t{216}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
          sexp(al_sym("ret"), int64_t{0})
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
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                int64_t{0}
              ),
              int64_t{248}
            ),
            int64_t{216}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_add2",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("s"), al_sym("i64")), sexp(al_sym("ov"), al_sym("b1"))),
            sexp(al_sym("add-ovf"), al_sym("wa"), al_sym("wb")),
            sexp(
              al_sym("if"),
              sexp(al_sym("not"), al_sym("ov")),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("s")))
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1n_add_slow", al_sym("a"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_add_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("a")),
                sexp(al_sym("val->i64"), al_sym("b"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
        ),
        sexp(
          al_sym("tailcall"),
          "rt_i64_to_val",
          sexp(
            al_sym("+"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{3}),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{3})
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_w1n_add_gen", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_add_gen",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_f64_both", al_sym("a"), al_sym("b")),
          int64_t{1}
        ),
        sexp(al_sym("tailcall"), "rt_b_f64_add", al_sym("a"), al_sym("b"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ba"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("a"))),
          sexp(al_sym("bb"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("b"))),
          sexp(
            al_sym("sa"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ba")), int64_t{6})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bb")), int64_t{6})
              ),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sa"), al_sym("sb")),
          sexp(al_sym("tailcall"), "rt_big_add_abs", al_sym("ba"), al_sym("bb"), al_sym("sa"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(al_sym("call"), "rt_big_cmp_abs", al_sym("ba"), al_sym("bb")),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_big_sub_abs", al_sym("bb"), al_sym("ba"), al_sym("sb")),
          sexp(al_sym("tailcall"), "rt_big_sub_abs", al_sym("ba"), al_sym("bb"), al_sym("sa"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_sub2",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("d"), al_sym("i64")), sexp(al_sym("ov"), al_sym("b1"))),
            sexp(al_sym("sub-ovf"), al_sym("wa"), al_sym("wb")),
            sexp(
              al_sym("if"),
              sexp(al_sym("not"), al_sym("ov")),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("d")))
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1n_sub_slow", al_sym("a"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_sub_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("a")),
                sexp(al_sym("val->i64"), al_sym("b"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
        ),
        sexp(
          al_sym("tailcall"),
          "rt_i64_to_val",
          sexp(
            al_sym("-"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{3}),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{3})
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_w1n_sub_gen", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_sub_gen",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_f64_both", al_sym("a"), al_sym("b")),
          int64_t{1}
        ),
        sexp(al_sym("tailcall"), "rt_b_f64_sub", al_sym("a"), al_sym("b"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("rhs"), al_sym("val"), sexp(al_sym("call"), "rt_neg", al_sym("b"))),
            sexp(al_sym("ba"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("a"))),
            sexp(al_sym("bb"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("rhs"))),
            sexp(
              al_sym("sb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bb")), int64_t{6})
                ),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1n_add_big_signed",
            al_sym("ba"),
            al_sym("bb"),
            al_sym("sb")
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bb"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("b"))),
          sexp(al_sym("ba"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("a"))),
          sexp(
            al_sym("bsign"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bb")), int64_t{6})
              ),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1n_add_big_signed",
          al_sym("ba"),
          al_sym("bb"),
          sexp(
            al_sym("select"),
            sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("b")), int64_t{0}),
            al_sym("bsign"),
            sexp(al_sym("-"), int64_t{0}, al_sym("bsign"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_add_big_signed",
      sexp(
        sexp(al_sym("ba"), al_sym("val")),
        sexp(al_sym("bb"), al_sym("val")),
        sexp(al_sym("sb"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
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
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ba")), int64_t{6})
              ),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sa"), al_sym("sb")),
          sexp(al_sym("tailcall"), "rt_big_add_abs", al_sym("ba"), al_sym("bb"), al_sym("sa"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(al_sym("call"), "rt_big_cmp_abs", al_sym("ba"), al_sym("bb")),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_big_sub_abs", al_sym("bb"), al_sym("ba"), al_sym("sb"))
        ),
        sexp(al_sym("tailcall"), "rt_big_sub_abs", al_sym("ba"), al_sym("bb"), al_sym("sa"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mul2",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("ov"), al_sym("b1"))),
            sexp(al_sym("mul-ovf"), sexp(al_sym("sar"), al_sym("wa"), int64_t{3}), al_sym("wb")),
            sexp(
              al_sym("if"),
              sexp(al_sym("not"), al_sym("ov")),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("p")))
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1n_mul_slow", al_sym("a"), al_sym("b"))
      )
    )
  );
}

/// Wave 1 numeric routines rt_w1n_mul_slow through rt_w1n_mul_big_fix (part 5 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_5() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1n_mul_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
            sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
            sexp(al_sym("ta"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa"), int64_t{7})),
            sexp(al_sym("tb"), al_sym("i64"), sexp(al_sym("and"), al_sym("wb"), int64_t{7}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("or"), al_sym("ta"), al_sym("tb")), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_mul_fix",
              sexp(al_sym("sar"), al_sym("wa"), int64_t{3}),
              sexp(al_sym("sar"), al_sym("wb"), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("ta"), int64_t{6}),
              sexp(al_sym("=="), al_sym("tb"), int64_t{0})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_mul_big_fix",
              al_sym("a"),
              sexp(al_sym("sar"), al_sym("wb"), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("ta"), int64_t{0}),
              sexp(al_sym("=="), al_sym("tb"), int64_t{6})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_mul_big_fix",
              al_sym("b"),
              sexp(al_sym("sar"), al_sym("wa"), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("ta"), int64_t{6}),
              sexp(al_sym("=="), al_sym("tb"), int64_t{6})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("na"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{6})),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("nb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{6})),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u<="), al_sym("na"), int64_t{4}),
                  sexp(al_sym("u<="), al_sym("nb"), int64_t{4}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u>"), al_sym("na"), int64_t{2}),
                    sexp(al_sym("u>"), al_sym("nb"), int64_t{2})
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1n_mul_big_small",
                  al_sym("a"),
                  al_sym("b"),
                  al_sym("na"),
                  al_sym("nb")
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u>"), al_sym("na"), int64_t{2}),
                    sexp(al_sym("u>"), al_sym("nb"), int64_t{2})
                  ),
                  sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("na"), al_sym("nb")), int64_t{134217700})
                ),
                sexp(al_sym("tailcall"), "rt_w1n_mul_big64", al_sym("a"), al_sym("b"))
              )
            )
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_w1n_mul_gen", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_mul_gen",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_f64_both", al_sym("a"), al_sym("b")),
          int64_t{1}
        ),
        sexp(al_sym("tailcall"), "rt_b_f64_mul", al_sym("a"), al_sym("b"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ba"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("a"))),
          sexp(al_sym("bb"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("b"))),
          sexp(
            al_sym("oa0"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ba")), int64_t{6})
          ),
          sexp(
            al_sym("ob0"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bb")), int64_t{6})
          ),
          sexp(
            al_sym("na"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("oa0")),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("nb"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ob0")),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("sa"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oa0")), int64_t{8})
          ),
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ob0")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1n_sb_charge",
            sexp(al_sym("+"), sexp(al_sym("*"), al_sym("na"), al_sym("nb")), int64_t{1})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_alloc_big",
                sexp(al_sym("+"), al_sym("na"), al_sym("nb")),
                sexp(al_sym("*"), al_sym("sa"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("pa"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ba")), int64_t{6})
              )
            ),
            sexp(
              al_sym("pb"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bb")), int64_t{6})
              )
            ),
            sexp(
              al_sym("po"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{6})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<="), al_sym("na"), int64_t{2}),
              sexp(al_sym("<="), al_sym("nb"), int64_t{2}),
              sexp(al_sym(">="), sexp(al_sym("+"), al_sym("na"), al_sym("nb")), int64_t{2})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("x"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1n_big_u64", al_sym("pa"), al_sym("na"))
                ),
                sexp(
                  al_sym("y"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1n_big_u64", al_sym("pb"), al_sym("nb"))
                ),
                sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("*"), al_sym("x"), al_sym("y")))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("po"), int64_t{24}, al_sym("lo")),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("+"), al_sym("na"), al_sym("nb")), int64_t{4}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("po"),
                  int64_t{32},
                  sexp(al_sym("umulh"), al_sym("x"), al_sym("y"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("+"), al_sym("na"), al_sym("nb")), int64_t{3}),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("po"),
                    int64_t{32},
                    sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("umulh"), al_sym("x"), al_sym("y")))
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_big_norm", al_sym("out"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), al_sym("i"), al_sym("na")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ai"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("pa"), al_sym("i"), int64_t{4}, int64_t{24})
                    )
                  ),
                  sexp(
                    al_sym("loi"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("ptr+"),
                      al_sym("po"),
                      sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("i"), int64_t{2}), int64_t{24})
                    )
                  ),
                  sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("carry"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u<"), al_sym("j"), al_sym("nb")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("bj"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("pb"), al_sym("j"), int64_t{4}, int64_t{24})
                        )
                      ),
                      sexp(
                        al_sym("cur"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("loi"), al_sym("j"), int64_t{4}, int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("prod"),
                        al_sym("i64"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("+"), sexp(al_sym("*"), al_sym("ai"), al_sym("bj")), al_sym("cur")),
                          al_sym("carry")
                        )
                      )
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("i32"),
                      al_sym("loi"),
                      al_sym("j"),
                      int64_t{4},
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), al_sym("prod"))
                    ),
                    sexp(al_sym("set!"), al_sym("carry"), sexp(al_sym("shr"), al_sym("prod"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i32"),
                  al_sym("loi"),
                  al_sym("j"),
                  int64_t{4},
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("carry"))
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(al_sym("tailcall"), "rt_big_norm", al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_mul_fix",
      sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sign"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("<"), sexp(al_sym("xor"), al_sym("x"), al_sym("y")), int64_t{0}),
              int64_t{-1},
              int64_t{1}
            )
          ),
          sexp(
            al_sym("ux"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("<"), al_sym("x"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("x")),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("uy"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("<"), al_sym("y"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("y")),
              al_sym("y")
            )
          ),
          sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("*"), al_sym("ux"), al_sym("uy"))),
          sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("ux"), al_sym("uy")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("hi"), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1n_signed_u64", al_sym("lo"), al_sym("sign"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("hi"), int64_t{4294967296LL}),
                int64_t{3},
                int64_t{4}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_alloc_big", al_sym("nl"), al_sym("sign"))
            ),
            sexp(
              al_sym("po"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{6})
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("po"), int64_t{24}, al_sym("lo")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("nl"), int64_t{3}),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("po"),
              int64_t{32},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("hi"))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("po"), int64_t{32}, al_sym("hi"))
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_mul_big_fix",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("y"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("y"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("oa"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{6})
            )
          ),
          sexp(
            al_sym("na"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{16})
          ),
          sexp(
            al_sym("sa"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{8})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("<"), al_sym("y"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("y")),
              al_sym("y")
            )
          ),
          sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("shr"), al_sym("na"), int64_t{1})),
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_w1n_alloc_big_raw",
              sexp(al_sym("+"), al_sym("na"), int64_t{3}),
              sexp(
                al_sym("select"),
                sexp(al_sym("<"), al_sym("y"), int64_t{0}),
                sexp(al_sym("-"), int64_t{0}, al_sym("sa")),
                al_sym("sa")
              )
            )
          ),
          sexp(
            al_sym("la"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{18})
            )
          ),
          sexp(
            al_sym("lo"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{18})
            )
          ),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("carry"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("j"), al_sym("np")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(al_sym("loadx"), al_sym("i64"), al_sym("la"), al_sym("j"), int64_t{8}, int64_t{0})
              ),
              sexp(al_sym("pl"), al_sym("i64"), sexp(al_sym("*"), al_sym("x"), al_sym("u"))),
              sexp(al_sym("ph"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("x"), al_sym("u"))),
              sexp(true, al_sym("i64"), sexp(al_sym("+"), al_sym("pl"), al_sym("carry")))
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              al_sym("lo"),
              al_sym("j"),
              int64_t{8},
              int64_t{0},
              true
            ),
            sexp(
              al_sym("set!"),
              al_sym("carry"),
              sexp(
                al_sym("+"),
                al_sym("ph"),
                sexp(al_sym("select"), sexp(al_sym("u<"), true, al_sym("pl")), int64_t{1}, int64_t{0})
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("na"), int64_t{1}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              al_sym("lo"),
              al_sym("np"),
              int64_t{8},
              int64_t{0},
              al_sym("carry")
            ),
            sexp(
              al_sym("storex"),
              al_sym("i32"),
              al_sym("lo"),
              sexp(al_sym("+"), al_sym("na"), int64_t{2}),
              int64_t{4},
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    al_sym("la"),
                    sexp(al_sym("-"), al_sym("na"), int64_t{1}),
                    int64_t{4},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("pl"), al_sym("i64"), sexp(al_sym("*"), al_sym("x"), al_sym("u"))),
              sexp(al_sym("ph"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("x"), al_sym("u"))),
              sexp(true, al_sym("i64"), sexp(al_sym("+"), al_sym("pl"), al_sym("carry")))
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              al_sym("lo"),
              al_sym("np"),
              int64_t{8},
              int64_t{0},
              true
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              al_sym("lo"),
              sexp(al_sym("+"), al_sym("na"), int64_t{1}),
              int64_t{4},
              int64_t{0},
              sexp(
                al_sym("+"),
                al_sym("ph"),
                sexp(al_sym("select"), sexp(al_sym("u<"), true, al_sym("pl")), int64_t{1}, int64_t{0})
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_big_norm", al_sym("out"))
      )
    )
  );
}

/// Wave 1 numeric routines rt_w1n_mul_big_small through rt_w1n_signed_u64 (part 6 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_6() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_w1n_mul_big_small",
    sexp(
      sexp(al_sym("a"), al_sym("val")),
      sexp(al_sym("b"), al_sym("val")),
      sexp(al_sym("na"), al_sym("i64")),
      sexp(al_sym("nb"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("nw"),
          al_sym("i64"),
          sexp(
            al_sym("shr"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("na"), al_sym("nb")), int64_t{1}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("out"),
          al_sym("val"),
          sexp(
            al_sym("call"),
            "rt_w1n_alloc_big_raw",
            sexp(al_sym("shl"), al_sym("nw"), int64_t{1}),
            sexp(
              al_sym("*"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{6})
                ),
                int64_t{8}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{6})
                ),
                int64_t{8}
              )
            )
          )
        ),
        sexp(
          al_sym("la"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{18})
          )
        ),
        sexp(
          al_sym("lb"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{18})
          )
        ),
        sexp(
          al_sym("lo"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{18})
          )
        ),
        sexp(al_sym("x0"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("x1"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("y0"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("y1"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("na"), int64_t{1}),
        sexp(
          al_sym("set!"),
          al_sym("x0"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("la"), int64_t{0})
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("x0"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("la"), int64_t{0})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("na"), int64_t{3}),
        sexp(
          al_sym("set!"),
          al_sym("x1"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("la"), int64_t{8})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("na"), int64_t{4}),
        sexp(
          al_sym("set!"),
          al_sym("x1"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("la"), int64_t{8})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("nb"), int64_t{1}),
        sexp(
          al_sym("set!"),
          al_sym("y0"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("lb"), int64_t{0})
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("y0"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("lb"), int64_t{0})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("nb"), int64_t{3}),
        sexp(
          al_sym("set!"),
          al_sym("y1"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("lb"), int64_t{8})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("nb"), int64_t{4}),
        sexp(
          al_sym("set!"),
          al_sym("y1"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("lb"), int64_t{8})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p00l"), al_sym("i64"), sexp(al_sym("*"), al_sym("x0"), al_sym("y0"))),
          sexp(al_sym("p00h"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("x0"), al_sym("y0"))),
          sexp(al_sym("p01l"), al_sym("i64"), sexp(al_sym("*"), al_sym("x0"), al_sym("y1"))),
          sexp(al_sym("p01h"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("x0"), al_sym("y1"))),
          sexp(al_sym("p10l"), al_sym("i64"), sexp(al_sym("*"), al_sym("x1"), al_sym("y0"))),
          sexp(al_sym("p10h"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("x1"), al_sym("y0"))),
          sexp(al_sym("p11l"), al_sym("i64"), sexp(al_sym("*"), al_sym("x1"), al_sym("y1"))),
          sexp(al_sym("p11h"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("x1"), al_sym("y1"))),
          sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("+"), al_sym("p00h"), al_sym("p01l"))),
          sexp(al_sym("r1"), al_sym("i64"), sexp(al_sym("+"), al_sym("t1"), al_sym("p10l"))),
          sexp(
            al_sym("c1"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("t1"), al_sym("p00h")),
                int64_t{1},
                int64_t{0}
              ),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("r1"), al_sym("t1")),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("t2"), al_sym("i64"), sexp(al_sym("+"), al_sym("p01h"), al_sym("p10h"))),
          sexp(al_sym("t3"), al_sym("i64"), sexp(al_sym("+"), al_sym("t2"), al_sym("c1"))),
          sexp(al_sym("r2"), al_sym("i64"), sexp(al_sym("+"), al_sym("t3"), al_sym("p11l"))),
          sexp(
            al_sym("r3"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("p11h"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("t2"), al_sym("p01h")),
                  int64_t{1},
                  int64_t{0}
                ),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("t3"), al_sym("t2")),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("r2"), al_sym("t3")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("lo"), int64_t{0}, al_sym("p00l")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("lo"), int64_t{8}, al_sym("r1")),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("nw"), int64_t{2}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("lo"), int64_t{16}, al_sym("r2"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("nw"), int64_t{3}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("lo"), int64_t{24}, al_sym("r3"))
        ),
        sexp(al_sym("tailcall"), "rt_big_norm", al_sym("out"))
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_w1n_mul_big64",
    sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("oa"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{6})
          )
        ),
        sexp(
          al_sym("ob"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{6})
          )
        ),
        sexp(
          al_sym("na"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{16})
        ),
        sexp(
          al_sym("nb"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{16})
        ),
        sexp(
          al_sym("pa_n"),
          al_sym("i64"),
          sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("na"), int64_t{1}), int64_t{1})
        ),
        sexp(
          al_sym("pb_n"),
          al_sym("i64"),
          sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("nb"), int64_t{1}), int64_t{1})
        ),
        sexp(al_sym("bf"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nb"), int64_t{1})),
        sexp(
          al_sym("out"),
          al_sym("val"),
          sexp(
            al_sym("call"),
            "rt_alloc_big",
            sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pa_n"), al_sym("pb_n")), int64_t{1}),
            sexp(
              al_sym("*"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{8}),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{8})
            )
          )
        ),
        sexp(
          al_sym("la"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{18})
          )
        ),
        sexp(
          al_sym("lb"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{18})
          )
        ),
        sexp(
          al_sym("lo"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{18})
          )
        ),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("i"), al_sym("pa_n")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("x"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), sexp(al_sym("+"), al_sym("i"), int64_t{1}), al_sym("pa_n")),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("na"), int64_t{1}), int64_t{0})
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    al_sym("la"),
                    sexp(al_sym("-"), al_sym("na"), int64_t{1}),
                    int64_t{4},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("loadx"), al_sym("i64"), al_sym("la"), al_sym("i"), int64_t{8}, int64_t{0})
              )
            ),
            sexp(
              al_sym("row"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
            ),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("carry"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("j"), al_sym("bf")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("y"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i64"), al_sym("lb"), al_sym("j"), int64_t{8}, int64_t{0})
                ),
                sexp(al_sym("pl"), al_sym("i64"), sexp(al_sym("*"), al_sym("x"), al_sym("y"))),
                sexp(al_sym("ph"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("x"), al_sym("y"))),
                sexp(
                  al_sym("s1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("pl"),
                    sexp(al_sym("loadx"), al_sym("i64"), al_sym("row"), al_sym("j"), int64_t{8}, int64_t{0})
                  )
                ),
                sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s1"), al_sym("carry")))
              ),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                al_sym("row"),
                al_sym("j"),
                int64_t{8},
                int64_t{0},
                al_sym("s2")
              ),
              sexp(
                al_sym("set!"),
                al_sym("carry"),
                sexp(
                  al_sym("+"),
                  al_sym("ph"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("s1"), al_sym("pl")),
                      int64_t{1},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("s2"), al_sym("s1")),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nb"), int64_t{1}), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("y"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      al_sym("lb"),
                      sexp(al_sym("-"), al_sym("nb"), int64_t{1}),
                      int64_t{4},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("pl"), al_sym("i64"), sexp(al_sym("*"), al_sym("x"), al_sym("y"))),
                sexp(al_sym("ph"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("x"), al_sym("y"))),
                sexp(
                  al_sym("s1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("pl"),
                    sexp(al_sym("loadx"), al_sym("i64"), al_sym("row"), al_sym("j"), int64_t{8}, int64_t{0})
                  )
                ),
                sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s1"), al_sym("carry")))
              ),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                al_sym("row"),
                al_sym("j"),
                int64_t{8},
                int64_t{0},
                al_sym("s2")
              ),
              sexp(
                al_sym("set!"),
                al_sym("carry"),
                sexp(
                  al_sym("+"),
                  al_sym("ph"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("s1"), al_sym("pl")),
                      int64_t{1},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("s2"), al_sym("s1")),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            al_sym("row"),
            al_sym("j"),
            int64_t{8},
            int64_t{0},
            al_sym("carry")
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      ),
      sexp(al_sym("tailcall"), "rt_big_norm", al_sym("out"))
    )
  ), sexp(
    al_sym("routine"),
    "rt_w1n_big_u64",
    sexp(sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("n"), int64_t{2}),
      sexp(al_sym("ret"), sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{24}))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("n"), int64_t{1}),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{24})
        )
      )
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("routine"),
    "rt_w1n_signed_u64",
    sexp(sexp(al_sym("u"), al_sym("i64")), sexp(al_sym("sign"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), al_sym("sign"), int64_t{0}),
      sexp(al_sym("tailcall"), "rt_u64_to_val", al_sym("u"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("u<="), al_sym("u"), int64_t{1152921504606846976LL}),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("i64->val"),
          sexp(al_sym("shl"), sexp(al_sym("-"), int64_t{0}, al_sym("u")), int64_t{3})
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("out"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_alloc_big", int64_t{2}, int64_t{-1})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{6})
        ),
        int64_t{24},
        al_sym("u")
      ),
      sexp(al_sym("ret"), al_sym("out"))
    )
  ));
}

/// Returns the multi-limb branch of rt_divmod_big, spliced into it: Knuth Algorithm D in base 2^32 on normalized
/// scratch copies, writing the quotient and, for mod, the unnormalized remainder.
// local
[[nodiscard]] AlVal xa_air_rt_w1n_divmod_knuth_d() {
  return sexp(al_sym("let"), sexp(
    sexp(al_sym("u_buf"), al_sym("val"), sexp(nullptr)),
    sexp(al_sym("v_buf"), al_sym("val"), sexp(nullptr)),
    sexp(al_sym("lu_i"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("lv_i"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<="), al_sym("na"), int64_t{31}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("set!"),
        al_sym("lu_i"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{128}))
      ),
      sexp(
        al_sym("set!"),
        al_sym("lv_i"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{128}))
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("set!"),
        al_sym("u_buf"),
        sexp(
          al_sym("call"),
          "rt_str_alloc",
          sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("na"), int64_t{1}), int64_t{2})
        )
      ),
      sexp(
        al_sym("set!"),
        al_sym("v_buf"),
        sexp(al_sym("call"), "rt_str_alloc", sexp(al_sym("shl"), al_sym("nb"), int64_t{2}))
      ),
      sexp(
        al_sym("set!"),
        al_sym("lu_i"),
        sexp(
          al_sym("+"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("u_buf")), int64_t{2}),
          int64_t{16}
        )
      ),
      sexp(
        al_sym("set!"),
        al_sym("lv_i"),
        sexp(
          al_sym("+"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v_buf")), int64_t{2}),
          int64_t{16}
        )
      )
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("la2"),
      al_sym("ptr"),
      sexp(
        al_sym("i64->ptr"),
        sexp(
          al_sym("+"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ba")), int64_t{6}),
          int64_t{24}
        )
      )
    ),
    sexp(
      al_sym("lb2"),
      al_sym("ptr"),
      sexp(
        al_sym("i64->ptr"),
        sexp(
          al_sym("+"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bb")), int64_t{6}),
          int64_t{24}
        )
      )
    ),
    sexp(
      al_sym("lq2"),
      al_sym("ptr"),
      sexp(
        al_sym("i64->ptr"),
        sexp(
          al_sym("+"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("q_big")), int64_t{6}),
          int64_t{24}
        )
      )
    ),
    sexp(
      al_sym("lr2"),
      al_sym("ptr"),
      sexp(
        al_sym("i64->ptr"),
        sexp(
          al_sym("+"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("r_big")), int64_t{6}),
          int64_t{24}
        )
      )
    ),
    sexp(al_sym("lu"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("lu_i"))),
    sexp(al_sym("lv"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("lv_i"))),
    sexp(
      al_sym("top_b"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i32"),
          al_sym("lb2"),
          sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nb"), int64_t{1}), int64_t{4})
        )
      )
    ),
    sexp(
      al_sym("s"),
      al_sym("i64"),
      sexp(al_sym("-"), sexp(al_sym("clz"), al_sym("top_b")), int64_t{32})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("s"), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("ki"), al_sym("i64"), int64_t{0})),
      sexp(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("ki"), al_sym("nb")),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("lv"),
          sexp(al_sym("*"), al_sym("ki"), int64_t{4}),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            al_sym("lb2"),
            sexp(al_sym("*"), al_sym("ki"), int64_t{4})
          )
        ),
        sexp(al_sym("set!"), al_sym("ki"), sexp(al_sym("+"), al_sym("ki"), int64_t{1}))
      ),
      sexp(al_sym("set!"), al_sym("ki"), int64_t{0}),
      sexp(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("ki"), al_sym("na")),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("lu"),
          sexp(al_sym("*"), al_sym("ki"), int64_t{4}),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            al_sym("la2"),
            sexp(al_sym("*"), al_sym("ki"), int64_t{4})
          )
        ),
        sexp(al_sym("set!"), al_sym("ki"), sexp(al_sym("+"), al_sym("ki"), int64_t{1}))
      ),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("lu"),
        sexp(al_sym("*"), al_sym("na"), int64_t{4}),
        sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("rs"), al_sym("i64"), sexp(al_sym("-"), int64_t{32}, al_sym("s"))),
        sexp(al_sym("carry"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("ki"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("ki"), al_sym("nb")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  al_sym("lb2"),
                  sexp(al_sym("*"), al_sym("ki"), int64_t{4})
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("lv"),
            sexp(al_sym("*"), al_sym("ki"), int64_t{4}),
            sexp(
              al_sym("trunc"),
              al_sym("i32"),
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("w"), al_sym("s")), al_sym("carry"))
            )
          ),
          sexp(al_sym("set!"), al_sym("carry"), sexp(al_sym("shr"), al_sym("w"), al_sym("rs"))),
          sexp(al_sym("set!"), al_sym("ki"), sexp(al_sym("+"), al_sym("ki"), int64_t{1}))
        )
      ),
      sexp(al_sym("set!"), al_sym("carry"), int64_t{0}),
      sexp(al_sym("set!"), al_sym("ki"), int64_t{0}),
      sexp(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("ki"), al_sym("na")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  al_sym("la2"),
                  sexp(al_sym("*"), al_sym("ki"), int64_t{4})
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("lu"),
            sexp(al_sym("*"), al_sym("ki"), int64_t{4}),
            sexp(
              al_sym("trunc"),
              al_sym("i32"),
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("w"), al_sym("s")), al_sym("carry"))
            )
          ),
          sexp(al_sym("set!"), al_sym("carry"), sexp(al_sym("shr"), al_sym("w"), al_sym("rs"))),
          sexp(al_sym("set!"), al_sym("ki"), sexp(al_sym("+"), al_sym("ki"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("lu"),
        sexp(al_sym("*"), al_sym("na"), int64_t{4}),
        sexp(al_sym("trunc"), al_sym("i32"), al_sym("carry"))
      )
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("vn1"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i32"),
          al_sym("lv"),
          sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nb"), int64_t{1}), int64_t{4})
        )
      )
    ),
    sexp(
      al_sym("vn2"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i32"),
          al_sym("lv"),
          sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nb"), int64_t{2}), int64_t{4})
        )
      )
    ),
    sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("-"), al_sym("na"), al_sym("nb")))
  ), sexp(al_sym("while"), sexp(al_sym(">="), al_sym("j"), int64_t{0}), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("luj"),
        al_sym("ptr"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("+"), al_sym("lu_i"), sexp(al_sym("shl"), al_sym("j"), int64_t{2}))
        )
      ),
      sexp(
        al_sym("u2"),
        al_sym("i64"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            al_sym("luj"),
            sexp(al_sym("*"), al_sym("nb"), int64_t{4})
          )
        )
      ),
      sexp(
        al_sym("u1"),
        al_sym("i64"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            al_sym("luj"),
            sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nb"), int64_t{1}), int64_t{4})
          )
        )
      ),
      sexp(
        al_sym("u0"),
        al_sym("i64"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            al_sym("luj"),
            sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nb"), int64_t{2}), int64_t{4})
          )
        )
      ),
      sexp(
        al_sym("num"),
        al_sym("i64"),
        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("u2"), int64_t{32}), al_sym("u1"))
      ),
      sexp(al_sym("qhat"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("num"), al_sym("vn1"))),
      sexp(
        al_sym("rhat"),
        al_sym("i64"),
        sexp(al_sym("-"), al_sym("num"), sexp(al_sym("*"), al_sym("qhat"), al_sym("vn1")))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>="), al_sym("qhat"), int64_t{4294967296LL}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("set!"), al_sym("qhat"), int64_t{4294967295LL}),
        sexp(
          al_sym("set!"),
          al_sym("rhat"),
          sexp(al_sym("-"), al_sym("num"), sexp(al_sym("*"), al_sym("qhat"), al_sym("vn1")))
        )
      )
    ),
    sexp(
      al_sym("while"),
      sexp(
        al_sym("and"),
        sexp(al_sym("u<"), al_sym("rhat"), int64_t{4294967296LL}),
        sexp(
          al_sym("u>"),
          sexp(al_sym("*"), al_sym("qhat"), al_sym("vn2")),
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("rhat"), int64_t{32}), al_sym("u0"))
        )
      ),
      sexp(al_sym("set!"), al_sym("qhat"), sexp(al_sym("-"), al_sym("qhat"), int64_t{1})),
      sexp(al_sym("set!"), al_sym("rhat"), sexp(al_sym("+"), al_sym("rhat"), al_sym("vn1")))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("mcarry"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("sborrow"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("mi"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("pn"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nb"), int64_t{1})),
          sexp(al_sym("pj"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("pj"), al_sym("pn")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("vw"),
                al_sym("i64"),
                sexp(al_sym("loadx"), al_sym("i64"), al_sym("lv"), al_sym("pj"), int64_t{8}, int64_t{0})
              ),
              sexp(al_sym("pl"), al_sym("i64"), sexp(al_sym("*"), al_sym("qhat"), al_sym("vw"))),
              sexp(al_sym("ph"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("qhat"), al_sym("vw"))),
              sexp(al_sym("plo"), al_sym("i64"), sexp(al_sym("+"), al_sym("pl"), al_sym("mcarry"))),
              sexp(
                al_sym("uw"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  al_sym("luj"),
                  al_sym("pj"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("dw"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("-"), al_sym("uw"), al_sym("plo")), al_sym("sborrow"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("mcarry"),
              sexp(
                al_sym("+"),
                al_sym("ph"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("plo"), al_sym("pl")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("sborrow"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("and"), sexp(al_sym("xor"), al_sym("uw"), int64_t{-1}), al_sym("plo")),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("xor"), sexp(al_sym("xor"), al_sym("uw"), al_sym("plo")), int64_t{-1}),
                    al_sym("dw")
                  )
                ),
                int64_t{63}
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              al_sym("luj"),
              al_sym("pj"),
              int64_t{8},
              int64_t{0},
              al_sym("dw")
            ),
            sexp(al_sym("set!"), al_sym("pj"), sexp(al_sym("+"), al_sym("pj"), int64_t{1}))
          )
        ),
        sexp(al_sym("set!"), al_sym("mi"), sexp(al_sym("shl"), al_sym("pn"), int64_t{1}))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("mi"), al_sym("nb")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("vi"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  al_sym("lv"),
                  sexp(al_sym("*"), al_sym("mi"), int64_t{4})
                )
              )
            ),
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("*"), al_sym("qhat"), al_sym("vi")), al_sym("mcarry"))
            ),
            sexp(
              al_sym("plo"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("p"), int64_t{4294967295LL})
            ),
            sexp(
              al_sym("uji"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  al_sym("luj"),
                  sexp(al_sym("*"), al_sym("mi"), int64_t{4})
                )
              )
            ),
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("-"), al_sym("uji"), al_sym("plo")), al_sym("sborrow"))
            )
          ),
          sexp(al_sym("set!"), al_sym("mcarry"), sexp(al_sym("shr"), al_sym("p"), int64_t{32})),
          sexp(
            al_sym("set!"),
            al_sym("sborrow"),
            sexp(
              al_sym("select"),
              sexp(al_sym("<"), al_sym("sub"), int64_t{0}),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("luj"),
            sexp(al_sym("*"), al_sym("mi"), int64_t{4}),
            sexp(al_sym("trunc"), al_sym("i32"), al_sym("sub"))
          ),
          sexp(al_sym("set!"), al_sym("mi"), sexp(al_sym("+"), al_sym("mi"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tsub"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    al_sym("luj"),
                    sexp(al_sym("*"), al_sym("nb"), int64_t{4})
                  )
                ),
                al_sym("mcarry")
              ),
              al_sym("sborrow")
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("luj"),
          sexp(al_sym("*"), al_sym("nb"), int64_t{4}),
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("tsub"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("tsub"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ac"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("ai"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("qhat"), sexp(al_sym("-"), al_sym("qhat"), int64_t{1})),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), al_sym("ai"), al_sym("nb")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sm"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("luj"), sexp(al_sym("*"), al_sym("ai"), int64_t{4}))
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("lv"), sexp(al_sym("*"), al_sym("ai"), int64_t{4}))
                        )
                      ),
                      al_sym("ac")
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  al_sym("luj"),
                  sexp(al_sym("*"), al_sym("ai"), int64_t{4}),
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("sm"))
                ),
                sexp(al_sym("set!"), al_sym("ac"), sexp(al_sym("shr"), al_sym("sm"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("ai"), sexp(al_sym("+"), al_sym("ai"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("luj"),
              sexp(al_sym("*"), al_sym("nb"), int64_t{4}),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      al_sym("luj"),
                      sexp(al_sym("*"), al_sym("nb"), int64_t{4})
                    )
                  ),
                  al_sym("ac")
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("is_mod"), int64_t{0}),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("lq2"),
        sexp(al_sym("*"), al_sym("j"), int64_t{4}),
        sexp(al_sym("trunc"), al_sym("i32"), al_sym("qhat"))
      )
    )
  ), sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{1}))), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("is_mod"), int64_t{0}),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("s"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ri"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("ri"), al_sym("nb")),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("lr2"),
            sexp(al_sym("*"), al_sym("ri"), int64_t{4}),
            sexp(
              al_sym("load"),
              al_sym("i32"),
              al_sym("lu"),
              sexp(al_sym("*"), al_sym("ri"), int64_t{4})
            )
          ),
          sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ls"), al_sym("i64"), sexp(al_sym("-"), int64_t{32}, al_sym("s"))),
          sexp(al_sym("ri"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("nbm1"), al_sym("i64"), sexp(al_sym("-"), al_sym("nb"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("ri"), al_sym("nbm1")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("w0"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    al_sym("lu"),
                    sexp(al_sym("*"), al_sym("ri"), int64_t{4})
                  )
                )
              ),
              sexp(
                al_sym("w1"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    al_sym("lu"),
                    sexp(al_sym("*"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}), int64_t{4})
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("lr2"),
              sexp(al_sym("*"), al_sym("ri"), int64_t{4}),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("w0"), al_sym("s")),
                  sexp(al_sym("shl"), al_sym("w1"), al_sym("ls"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("wlast"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  al_sym("lu"),
                  sexp(al_sym("*"), al_sym("nbm1"), int64_t{4})
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("lr2"),
            sexp(al_sym("*"), al_sym("nbm1"), int64_t{4}),
            sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("shr"), al_sym("wlast"), al_sym("s")))
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("sa"), al_sym("sb")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ri"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("ri"), al_sym("nb")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  al_sym("lu"),
                  sexp(al_sym("*"), al_sym("ri"), int64_t{4})
                )
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("rem_nz"), int64_t{1}),
              sexp(al_sym("break"))
            )
          ),
          sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
        )
      )
    )
  ))));
}

/// Wave 1 numeric routines rt_divmod_big (part 7 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_7() {
  return al_quasiquote(sexp(sexp(al_sym("routine"), "rt_divmod_big", sexp(
    sexp(al_sym("a"), al_sym("val")),
    sexp(al_sym("b"), al_sym("val")),
    sexp(al_sym("is_mod"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("=="), al_sym("is_mod"), int64_t{0}),
      sexp(
        al_sym("=="),
        sexp(al_sym("call"), "rt_f64_both", al_sym("a"), al_sym("b")),
        int64_t{1}
      )
    ),
    sexp(al_sym("tailcall"), "rt_b_f64_div", al_sym("a"), al_sym("b"))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("b")), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ta"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{7})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("ta"), int64_t{0}),
          sexp(al_sym("!="), al_sym("ta"), int64_t{6})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_num"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("call-void"), "rt_div_zero"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("ba"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("a"))),
      sexp(al_sym("bb"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("b"))),
      sexp(
        al_sym("oa0"),
        al_sym("i64"),
        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ba")), int64_t{6})
      ),
      sexp(
        al_sym("ob0"),
        al_sym("i64"),
        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bb")), int64_t{6})
      ),
      sexp(
        al_sym("sa"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oa0")), int64_t{8})
      ),
      sexp(
        al_sym("sb"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ob0")), int64_t{8})
      ),
      sexp(
        al_sym("na"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("oa0")),
          int64_t{16}
        )
      ),
      sexp(
        al_sym("nb"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ob0")),
          int64_t{16}
        )
      )
    ),
    sexp(
      al_sym("while"),
      sexp(
        al_sym("and"),
        sexp(al_sym(">"), al_sym("na"), int64_t{1}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oa0"), int64_t{24})),
              sexp(al_sym("*"), sexp(al_sym("-"), al_sym("na"), int64_t{1}), int64_t{4})
            )
          ),
          int64_t{0}
        )
      ),
      sexp(al_sym("set!"), al_sym("na"), sexp(al_sym("-"), al_sym("na"), int64_t{1}))
    ),
    sexp(
      al_sym("while"),
      sexp(
        al_sym("and"),
        sexp(al_sym(">"), al_sym("nb"), int64_t{1}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ob0"), int64_t{24})),
              sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nb"), int64_t{1}), int64_t{4})
            )
          ),
          int64_t{0}
        )
      ),
      sexp(al_sym("set!"), al_sym("nb"), sexp(al_sym("-"), al_sym("nb"), int64_t{1}))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("<="), al_sym("nb"), int64_t{0}),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("nb"), int64_t{1}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ob0"), int64_t{24})),
                int64_t{0}
              )
            ),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_div_zero"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("<="), al_sym("na"), int64_t{2}),
        sexp(al_sym("<="), al_sym("nb"), int64_t{2}),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1n_big_u64",
              sexp(al_sym("i64->ptr"), al_sym("oa0")),
              al_sym("na")
            )
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1n_big_u64",
              sexp(al_sym("i64->ptr"), al_sym("ob0")),
              al_sym("nb")
            )
          ),
          sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("ua"), al_sym("ub"))),
          sexp(
            al_sym("r"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("ua"), sexp(al_sym("*"), al_sym("q"), al_sym("ub")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("is_mod"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sa"), al_sym("sb")),
            sexp(al_sym("tailcall"), "rt_u64_to_val", al_sym("q")),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_signed_u64",
              sexp(
                al_sym("+"),
                al_sym("q"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              int64_t{-1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("r"), int64_t{0}),
            sexp(al_sym("!="), al_sym("sa"), al_sym("sb"))
          ),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("-"), al_sym("ub"), al_sym("r")))
        ),
        sexp(al_sym("tailcall"), "rt_w1n_signed_u64", al_sym("r"), al_sym("sb"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
      sexp(
        al_sym("call-void"),
        "rt_w1n_sb_charge",
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("nb"), int64_t{1}),
            sexp(al_sym("u<"), al_sym("na"), al_sym("nb"))
          ),
          sexp(al_sym("+"), al_sym("na"), int64_t{1}),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("*"),
              sexp(al_sym("-"), sexp(al_sym("+"), al_sym("na"), int64_t{1}), al_sym("nb")),
              al_sym("nb")
            ),
            sexp(al_sym("+"), al_sym("na"), int64_t{1})
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("q_big"),
          al_sym("val"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("is_mod"), int64_t{0}),
            sexp(al_sym("call"), "rt_alloc_big", al_sym("na"), int64_t{1}),
            sexp(al_sym("i64->val"), int64_t{0})
          )
        ),
        sexp(
          al_sym("r_big"),
          al_sym("val"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("is_mod"), int64_t{0}),
            sexp(
              al_sym("call"),
              "rt_alloc_big",
              sexp(al_sym("+"), al_sym("nb"), int64_t{1}),
              int64_t{1}
            ),
            sexp(al_sym("i64->val"), int64_t{0})
          )
        ),
        sexp(al_sym("rem_nz"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("la"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ba")), int64_t{6}),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("lb"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bb")), int64_t{6}),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("lq"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("q_big")), int64_t{6}),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("lr"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("r_big")), int64_t{6}),
                int64_t{24}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("nb"), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d0"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("lb"), int64_t{0})
                )
              ),
              sexp(al_sym("rem"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("k"), al_sym("i64"), al_sym("na"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1})),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("shl"), al_sym("rem"), int64_t{32}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          al_sym("la"),
                          sexp(al_sym("*"), al_sym("k"), int64_t{4})
                        )
                      )
                    )
                  ),
                  sexp(al_sym("qdigit"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("cur"), al_sym("d0")))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("rem"),
                  sexp(al_sym("-"), al_sym("cur"), sexp(al_sym("*"), al_sym("qdigit"), al_sym("d0")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("is_mod"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("lq"),
                    sexp(al_sym("*"), al_sym("k"), int64_t{4}),
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("qdigit"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rem"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("rem_nz"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("is_mod"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("lr"),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("rem"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("na"), al_sym("nb")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ci"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("u<"), al_sym("ci"), al_sym("na")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("w"),
                      al_sym("i32"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        al_sym("la"),
                        sexp(al_sym("*"), al_sym("ci"), int64_t{4})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("zext"), al_sym("i64"), al_sym("w")), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("rem_nz"), int64_t{1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("is_mod"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      al_sym("lr"),
                      sexp(al_sym("*"), al_sym("ci"), int64_t{4}),
                      al_sym("w")
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("ci"), sexp(al_sym("+"), al_sym("ci"), int64_t{1}))
              )
            ),
            al_unquote(xa_air_rt_w1n_divmod_knuth_d())
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("is_mod"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("qv"), al_sym("val"), sexp(al_sym("call"), "rt_big_norm", al_sym("q_big")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sa"), al_sym("sb")),
              sexp(al_sym("ret"), al_sym("qv"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rem_nz"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("qv"),
                sexp(al_sym("call"), "rt_add2", al_sym("qv"), sexp(al_sym("i64->val"), int64_t{8}))
              )
            ),
            sexp(al_sym("tailcall"), "rt_neg", al_sym("qv"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("rv"), al_sym("val"), sexp(al_sym("call"), "rt_big_norm", al_sym("r_big")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("rv")), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sa"), al_sym("sb")),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("sb"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("rv")),
                sexp(al_sym("tailcall"), "rt_neg", al_sym("rv"))
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("br"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("rv")))),
                sexp(al_sym("tailcall"), "rt_big_sub_abs", al_sym("bb"), al_sym("br"), al_sym("sb"))
              )
            )
          )
        )
      )
    )
  ))));
}

/// Wave 1 numeric routines rt_div2 through rt_cmp (part 8 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_8() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_div2",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym("!="), al_sym("wb"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("not"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("wa"), int64_t{-9223372036854775807LL-1}),
                sexp(al_sym("=="), al_sym("wb"), int64_t{-8})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("sdiv"), al_sym("wa"), al_sym("wb")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), sexp(al_sym("xor"), al_sym("wa"), al_sym("wb")), int64_t{0}),
                  sexp(al_sym("!="), al_sym("wa"), sexp(al_sym("*"), al_sym("q"), al_sym("wb")))
                ),
                sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("-"), al_sym("q"), int64_t{1}))
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("q"), int64_t{3}))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{6}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), al_sym("wb"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(al_sym("tailcall"), "rt_w1n_div_big_fixnum", al_sym("a"), al_sym("b"))
        )
      ),
      sexp(al_sym("tailcall"), "rt_divmod_big", al_sym("a"), al_sym("b"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_div_big_fixnum",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("divisor"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{3})
          ),
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("<"), al_sym("divisor"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("divisor")),
              al_sym("divisor")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("d"), int64_t{4294967295LL}),
          sexp(al_sym("tailcall"), "rt_divmod_big", al_sym("a"), al_sym("b"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("na"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{6})
                ),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("neg"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("<"),
                  sexp(
                    al_sym("xor"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{6})
                      ),
                      int64_t{8}
                    ),
                    al_sym("divisor")
                  ),
                  int64_t{0}
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_w1n_alloc_big_raw",
                al_sym("na"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  int64_t{-1},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("la"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{18})
              )
            ),
            sexp(
              al_sym("lq"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{18})
              )
            ),
            sexp(al_sym("rem"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("k"), al_sym("i64"), al_sym("na"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("k"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1})),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("rem"), int64_t{32}),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("la"), al_sym("k"), int64_t{4}, int64_t{0})
                    )
                  )
                ),
                sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("cur"), al_sym("d")))
              ),
              sexp(
                al_sym("set!"),
                al_sym("rem"),
                sexp(al_sym("-"), al_sym("cur"), sexp(al_sym("*"), al_sym("q"), al_sym("d")))
              ),
              sexp(
                al_sym("storex"),
                al_sym("i32"),
                al_sym("lq"),
                al_sym("k"),
                int64_t{4},
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("q"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
              sexp(al_sym("!="), al_sym("rem"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("u<"), al_sym("i"), al_sym("na")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("v"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("lq"), al_sym("i"), int64_t{4}, int64_t{0})
                        ),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i32"),
                    al_sym("lq"),
                    al_sym("i"),
                    int64_t{4},
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("v"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("v"), int64_t{4294967296LL}),
                    sexp(al_sym("break"))
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_big_norm", al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mod2",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym("!="), al_sym("wb"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("not"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("wa"), int64_t{-9223372036854775807LL-1}),
                sexp(al_sym("=="), al_sym("wb"), int64_t{-8})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("srem"), al_sym("wa"), al_sym("wb")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                  sexp(al_sym("<"), sexp(al_sym("xor"), al_sym("r"), al_sym("wb")), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), al_sym("wb")))
              ),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("r")))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{6}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), al_sym("wb"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(al_sym("tailcall"), "rt_w1n_mod_big_fixnum", al_sym("a"), al_sym("b"))
        )
      ),
      sexp(al_sym("tailcall"), "rt_divmod_big", al_sym("a"), al_sym("b"), int64_t{1})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_mod_big_fixnum",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{6})
            )
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{16})
          ),
          sexp(
            al_sym("divisor"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{3})
          ),
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("<"), al_sym("divisor"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("divisor")),
              al_sym("divisor")
            )
          ),
          sexp(al_sym("r"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("d"), int64_t{4294967295LL}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("k"), al_sym("i64"), al_sym("n"))),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1})),
              sexp(
                al_sym("set!"),
                al_sym("r"),
                sexp(
                  al_sym("urem"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("r"), int64_t{32}),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("p"), al_sym("k"), int64_t{4}, int64_t{24})
                    )
                  ),
                  al_sym("d")
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{2}),
            sexp(
              al_sym("set!"),
              al_sym("r"),
              sexp(
                al_sym("urem"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{24}),
                al_sym("d")
              )
            ),
            sexp(al_sym("tailcall"), "rt_divmod_big", al_sym("a"), al_sym("b"), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("r"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sa"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), sexp(al_sym("xor"), al_sym("sa"), al_sym("divisor")), int64_t{0}),
              sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("-"), al_sym("d"), al_sym("r")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("divisor"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("-"), int64_t{0}, al_sym("r")))
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("r"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cmp",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("wa"), al_sym("wb")),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("wa"), al_sym("wb")),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1n_cmp_slow", al_sym("a"), al_sym("b"))
      )
    )
  );
}

/// Wave 1 numeric routines rt_w1n_cmp_slow through rt_b_fx_sub (part 9 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_9() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1n_cmp_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
          sexp(al_sym("ta"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa"), int64_t{7})),
          sexp(al_sym("tb"), al_sym("i64"), sexp(al_sym("and"), al_sym("wb"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("ta"), int64_t{5}),
            sexp(al_sym("=="), al_sym("tb"), int64_t{5}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{216}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{216}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fa"),
                al_sym("f64"),
                sexp(
                  al_sym("load"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("fb"),
                al_sym("f64"),
                sexp(
                  al_sym("load"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fa"), al_sym("fb"))),
              sexp(al_sym("ret"), int64_t{2})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("f<"), al_sym("fa"), al_sym("fb")),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("f>"), al_sym("fa"), al_sym("fb")),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("ta"), int64_t{6}),
            sexp(al_sym("=="), al_sym("tb"), int64_t{6})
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
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{6})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("sb"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{6})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("sa"), al_sym("sb")),
              sexp(al_sym("ret"), al_sym("sa"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1n_sb_charge",
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{6})),
                      int64_t{16}
                    ),
                    int64_t{6}
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("sa"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_big_cmp_abs", al_sym("a"), al_sym("b"))
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("-"),
                int64_t{0},
                sexp(al_sym("call"), "rt_big_cmp_abs", al_sym("a"), al_sym("b"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("ta"), int64_t{0}),
            sexp(al_sym("=="), al_sym("tb"), int64_t{6})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("-"),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{6})),
                int64_t{8}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("ta"), int64_t{6}),
            sexp(al_sym("=="), al_sym("tb"), int64_t{0})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{6})),
              int64_t{8}
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cmp_i",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_f64_both", al_sym("a"), al_sym("b")),
          int64_t{1}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_num"),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(al_sym("tailcall"), "rt_cmp", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_lt_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_cmp", al_sym("a"), al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c"), int64_t{-1}),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_lt",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("wa"), al_sym("wb")),
              sexp(al_sym("true")),
              sexp(nullptr)
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1n_lt_slow", al_sym("a"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_gt_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_cmp", al_sym("a"), al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c"), int64_t{1}),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_gt",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("wa"), al_sym("wb")),
              sexp(al_sym("true")),
              sexp(nullptr)
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1n_gt_slow", al_sym("a"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_le_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_cmp_i", al_sym("a"), al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("c"), int64_t{-1}),
              sexp(al_sym("=="), al_sym("c"), int64_t{0})
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_le",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("wa"), al_sym("wb")),
              sexp(al_sym("true")),
              sexp(nullptr)
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1n_le_slow", al_sym("a"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_ge_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_cmp_i", al_sym("a"), al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("c"), int64_t{1}),
              sexp(al_sym("=="), al_sym("c"), int64_t{0})
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_ge",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("wa"), al_sym("wb")),
              sexp(al_sym("true")),
              sexp(nullptr)
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1n_ge_slow", al_sym("a"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_num_eq_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_cmp", al_sym("a"), al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c"), int64_t{0}),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_num_eq",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("wa"), al_sym("wb")),
              sexp(al_sym("true")),
              sexp(nullptr)
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1n_num_eq_slow", al_sym("a"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_div_zero_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_div_zero"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_add",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("wa"), al_sym("wb")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_sub",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("wa"), al_sym("wb")))
        )
      )
    )
  );
}

/// Wave 1 numeric routines rt_b_fx_mul through rt_w1n_fmt_bad (part 10 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_10() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_fx_mul",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("i64->val"),
            sexp(al_sym("*"), sexp(al_sym("sar"), al_sym("wa"), int64_t{3}), al_sym("wb"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_div",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wb"), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1n_div_zero_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ax"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa"), int64_t{3})),
            sexp(al_sym("bx"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3})),
            sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("sdiv"), al_sym("ax"), al_sym("bx"))),
            sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("srem"), al_sym("ax"), al_sym("bx")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("r"), int64_t{0}),
              sexp(al_sym("<"), sexp(al_sym("xor"), al_sym("r"), al_sym("bx")), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("-"), al_sym("q"), int64_t{1}))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("q"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_mod",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wb"), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1n_div_zero_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ax"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa"), int64_t{3})),
            sexp(al_sym("bx"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3})),
            sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("srem"), al_sym("ax"), al_sym("bx")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("r"), int64_t{0}),
              sexp(al_sym("<"), sexp(al_sym("xor"), al_sym("r"), al_sym("bx")), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), al_sym("bx")))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("r"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_lt",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("wa"), al_sym("wb")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_gt",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("wa"), al_sym("wb")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_le",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("wa"), al_sym("wb")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_ge",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("wa"), al_sym("wb")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_eq",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("wa"), al_sym("wb")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_sub_v",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("argc"), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("w0"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("av")),
                    int64_t{0},
                    int64_t{8},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w0"), int64_t{7}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_num"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("-"), int64_t{0}, al_sym("w0")))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("argc"), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("w0"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("av")),
                    int64_t{0},
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("w1"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("av")),
                    int64_t{1},
                    int64_t{8},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("or"), al_sym("w0"), al_sym("w1")), int64_t{7}),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_num"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("w0"), al_sym("w1")))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_err_arity"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_number_to_string",
      sexp(sexp(al_sym("n"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("w"), int64_t{792}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tbl"),
                    al_sym("i64"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1n_i100_strs"))
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("i64->val"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("*"), al_sym("w"), int64_t{3})),
                      int64_t{2}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{63})),
                sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1n_fmt_u64",
                sexp(al_sym("-"), sexp(al_sym("xor"), al_sym("x"), al_sym("mask")), al_sym("mask")),
                sexp(al_sym("and"), al_sym("mask"), int64_t{1})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{6}),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_big", al_sym("n"))
        ),
        sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_fmt_bad",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_num"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  );
}

/// Wave 1 numeric routines rt_w1n_fmt_u64 through rt_w1n_fmt_big_stack (part 11 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_11() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1n_fmt_u64",
      sexp(sexp(al_sym("u"), al_sym("i64")), sexp(al_sym("neg"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("u"), int64_t{10000}),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("u"), int64_t{100000000}),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_u64_d8", al_sym("u"), al_sym("neg")),
          sexp(al_sym("tailcall"), "rt_w1n_fmt_u64_long", al_sym("u"), al_sym("neg"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<"), al_sym("u"), int64_t{10}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("d1"), al_sym("i64"), sexp(al_sym("+"), al_sym("u"), int64_t{48})),
            sexp(
              al_sym("d_out"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("d1"), int64_t{8}), int64_t{45}),
                al_sym("d1")
              )
            ),
            sexp(al_sym("l_out"), al_sym("i64"), sexp(al_sym("+"), int64_t{1}, al_sym("neg"))),
            sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp"), int64_t{24}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<"), al_sym("end"), al_sym("hp")),
              sexp(al_sym("u>"), al_sym("end"), sexp(al_sym("hl-get")))
            ),
            sexp(al_sym("tailcall"), "rt_w1n_fmt_short_slow", al_sym("d_out"), al_sym("l_out"))
          ),
          sexp(al_sym("hp-set"), al_sym("end")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp")))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{6160}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, al_sym("l_out")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{16}, al_sym("d_out")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp"), int64_t{2}))
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tbl_i"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_digits100")),
              int64_t{14}
            )
          ),
          sexp(al_sym("digits"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("len"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("u"), int64_t{100}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("digits"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i16"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("tbl_i"), sexp(al_sym("shl"), al_sym("u"), int64_t{1}))
                  ),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("len"), int64_t{2})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("q"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("u"), int64_t{5243}), int64_t{19})
              ),
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(al_sym("-"), al_sym("u"), sexp(al_sym("*"), al_sym("q"), int64_t{100}))
              ),
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i16"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("tbl_i"), sexp(al_sym("shl"), al_sym("r"), int64_t{1}))
                    ),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("q"), int64_t{10}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("digits"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("+"), al_sym("q"), int64_t{48}),
                    sexp(al_sym("shl"), al_sym("lo"), int64_t{8})
                  )
                ),
                sexp(al_sym("set!"), al_sym("len"), int64_t{3})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("digits"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i16"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("tbl_i"), sexp(al_sym("shl"), al_sym("q"), int64_t{1}))
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("shl"), al_sym("lo"), int64_t{16})
                  )
                ),
                sexp(al_sym("set!"), al_sym("len"), int64_t{4})
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("d_out"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("digits"), int64_t{8}), int64_t{45}),
                al_sym("digits")
              )
            ),
            sexp(al_sym("l_out"), al_sym("i64"), sexp(al_sym("+"), al_sym("len"), al_sym("neg"))),
            sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp"), int64_t{24}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<"), al_sym("end"), al_sym("hp")),
              sexp(al_sym("u>"), al_sym("end"), sexp(al_sym("hl-get")))
            ),
            sexp(al_sym("tailcall"), "rt_w1n_fmt_short_slow", al_sym("d_out"), al_sym("l_out"))
          ),
          sexp(al_sym("hp-set"), al_sym("end")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp")))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{6160}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, al_sym("l_out")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{16}, al_sym("d_out")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp"), int64_t{2}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_fmt_short_slow",
      sexp(sexp(al_sym("digits"), al_sym("i64")), sexp(al_sym("len"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("s"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("len")))),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          ),
          int64_t{16},
          al_sym("digits")
        ),
        sexp(al_sym("ret"), al_sym("s"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_fmt_neg8_slow",
      sexp(sexp(al_sym("digits"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("s"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{9})),
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{16},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{17}, al_sym("digits")),
        sexp(al_sym("ret"), al_sym("s"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_fmt_big",
      sexp(sexp(al_sym("n"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("obj"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("n")), int64_t{6})
            )
          ),
          sexp(
            al_sym("sign"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("obj"), int64_t{8})
          ),
          sexp(
            al_sym("nl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("obj"), int64_t{16})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("nl"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_zero_str"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1n_sb_charge",
            sexp(
              al_sym("+"),
              sexp(al_sym("*"), al_sym("nl"), al_sym("nl")),
              sexp(al_sym("+"), al_sym("nl"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("nl"), int64_t{2}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("n")), int64_t{6})
                )
              ),
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{24})
                )
              ),
              sexp(
                al_sym("hi"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("nl"), int64_t{2}),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{28})
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("u"),
                al_sym("i64"),
                sexp(al_sym("or"), al_sym("lo"), sexp(al_sym("shl"), al_sym("hi"), int64_t{32}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("u"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_zero_str"))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_fmt_u64",
              al_sym("u"),
              sexp(
                al_sym("select"),
                sexp(al_sym("<"), al_sym("sign"), int64_t{0}),
                int64_t{1},
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("nl"), int64_t{32}),
            sexp(al_sym("<="), al_sym("nl"), int64_t{256}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("floor"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("stack-limit"))),
              sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("fp-get")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("floor"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("fp"), al_sym("floor")),
                sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("fp"), al_sym("floor")), int64_t{8192})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1n_fmt_big_stack",
                al_sym("n"),
                al_sym("nl"),
                al_sym("sign")
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("maxd"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("*"), al_sym("nl"), int64_t{10}), int64_t{16})
            ),
            sexp(al_sym("digits"), al_sym("val"), sexp(nullptr)),
            sexp(
              al_sym("use_stk"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("<="), al_sym("nl"), int64_t{32}),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("work"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{128}))
            ),
            sexp(
              al_sym("buf"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{352}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("use_stk"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("limbs"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_alloc_big", al_sym("nl"), int64_t{1})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("digits"),
                sexp(al_sym("call"), "rt_str_alloc", al_sym("maxd"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("work"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("limbs")), int64_t{18})
              ),
              sexp(
                al_sym("set!"),
                al_sym("buf"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("digits")), int64_t{14})
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("wp"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1n_fmt_big_digits",
                  al_sym("n"),
                  al_sym("nl"),
                  al_sym("sign"),
                  sexp(al_sym("i64->ptr"), al_sym("work")),
                  sexp(al_sym("i64->ptr"), al_sym("buf")),
                  al_sym("maxd")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("wp"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_zero_str"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("out_len"), al_sym("i64"), sexp(al_sym("-"), al_sym("maxd"), al_sym("wp"))),
                sexp(
                  al_sym("out"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_str_alloc", al_sym("out_len"))
                ),
                sexp(
                  al_sym("src"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("use_stk"), int64_t{0}),
                    al_sym("buf"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("digits")), int64_t{14})
                  )
                ),
                sexp(
                  al_sym("dst"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{14})
                  )
                )
              ),
              sexp(
                al_sym("memcpy"),
                al_sym("dst"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src"), al_sym("wp"))),
                al_sym("out_len")
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_fmt_big_stack",
      sexp(
        sexp(al_sym("n"), al_sym("val")),
        sexp(al_sym("nl"), al_sym("i64")),
        sexp(al_sym("sign"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("work"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{1024})),
          sexp(
            al_sym("buf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{2576}))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("*"), al_sym("nl"), int64_t{10}), int64_t{16})
          ),
          sexp(
            al_sym("wp"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1n_fmt_big_digits",
              al_sym("n"),
              al_sym("nl"),
              al_sym("sign"),
              al_sym("work"),
              sexp(al_sym("i64->ptr"), al_sym("buf")),
              al_sym("cap")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("wp"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_zero_str"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("len"), al_sym("i64"), sexp(al_sym("-"), al_sym("cap"), al_sym("wp"))),
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("len")))
          ),
          sexp(
            al_sym("memcpy"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{14})
            ),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("wp"))),
            al_sym("len")
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Wave 1 numeric routines rt_w1n_fmt_big_digits through rt_cstr_to_num (part 12 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_12() {
  return sexp(sexp(al_sym("routine"), "rt_w1n_fmt_big_digits", sexp(
    sexp(al_sym("n"), al_sym("val")),
    sexp(al_sym("nl"), al_sym("i64")),
    sexp(al_sym("sign"), al_sym("i64")),
    sexp(al_sym("work"), al_sym("ptr")),
    sexp(al_sym("digits"), al_sym("ptr")),
    sexp(al_sym("maxd"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(
    al_sym("memcpy"),
    al_sym("work"),
    sexp(
      al_sym("i64->ptr"),
      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("n")), int64_t{18})
    ),
    sexp(al_sym("shl"), al_sym("nl"), int64_t{2})
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("cur_n"), al_sym("i64"), al_sym("nl")),
      sexp(al_sym("wp"), al_sym("i64"), al_sym("maxd")),
      sexp(
        al_sym("tbl"),
        al_sym("ptr"),
        sexp(
          al_sym("i64->ptr"),
          sexp(
            al_sym("+"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_digits100")),
            int64_t{14}
          )
        )
      ),
      sexp(al_sym("m1e9"), al_sym("i64"), int64_t{4835703278458517LL}),
      sexp(al_sym("m25"), al_sym("i64"), int64_t{2951479051793528259LL})
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym(">"), al_sym("cur_n"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("loadx"),
            al_sym("i32"),
            al_sym("work"),
            sexp(al_sym("-"), al_sym("cur_n"), int64_t{1}),
            int64_t{4},
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("break")),
        sexp(al_sym("set!"), al_sym("cur_n"), sexp(al_sym("-"), al_sym("cur_n"), int64_t{1}))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<="), al_sym("cur_n"), int64_t{0}),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym(">"), al_sym("cur_n"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rem"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("di"), al_sym("i64"), al_sym("cur_n"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("di"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("di"), sexp(al_sym("-"), al_sym("di"), int64_t{1})),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shl"), al_sym("rem"), int64_t{32}),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      al_sym("work"),
                      al_sym("di"),
                      int64_t{4},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("q"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("umulh"), sexp(al_sym("shr"), al_sym("cur"), int64_t{9}), al_sym("m1e9")),
                  int64_t{9}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("rem"),
              sexp(al_sym("-"), al_sym("cur"), sexp(al_sym("*"), al_sym("q"), int64_t{1000000000}))
            ),
            sexp(
              al_sym("storex"),
              al_sym("i32"),
              al_sym("work"),
              al_sym("di"),
              int64_t{4},
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("q"))
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("cur_n"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("loadx"),
                al_sym("i32"),
                al_sym("work"),
                sexp(al_sym("-"), al_sym("cur_n"), int64_t{1}),
                int64_t{4},
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("break")),
            sexp(al_sym("set!"), al_sym("cur_n"), sexp(al_sym("-"), al_sym("cur_n"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("cur_n"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("wp"), int64_t{9}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), int64_t{-1})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), int64_t{4}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("q"),
                    al_sym("i64"),
                    sexp(
                      al_sym("shr"),
                      sexp(al_sym("umulh"), sexp(al_sym("shr"), al_sym("rem"), int64_t{2}), al_sym("m25")),
                      int64_t{2}
                    )
                  ),
                  sexp(
                    al_sym("r"),
                    al_sym("i64"),
                    sexp(al_sym("-"), al_sym("rem"), sexp(al_sym("*"), al_sym("q"), int64_t{100}))
                  )
                ),
                sexp(al_sym("set!"), al_sym("rem"), al_sym("q")),
                sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("-"), al_sym("wp"), int64_t{2})),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  al_sym("digits"),
                  al_sym("wp"),
                  sexp(al_sym("loadx"), al_sym("i16"), al_sym("tbl"), al_sym("r"), int64_t{2}, int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
              )
            ),
            sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("-"), al_sym("wp"), int64_t{1})),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("digits"),
              al_sym("wp"),
              sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), al_sym("rem"), int64_t{48}))
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("while"),
              sexp(al_sym("u>="), al_sym("rem"), int64_t{100}),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("wp"), int64_t{2}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_prim_oob"),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("q"),
                    al_sym("i64"),
                    sexp(
                      al_sym("shr"),
                      sexp(al_sym("umulh"), sexp(al_sym("shr"), al_sym("rem"), int64_t{2}), al_sym("m25")),
                      int64_t{2}
                    )
                  ),
                  sexp(
                    al_sym("r"),
                    al_sym("i64"),
                    sexp(al_sym("-"), al_sym("rem"), sexp(al_sym("*"), al_sym("q"), int64_t{100}))
                  )
                ),
                sexp(al_sym("set!"), al_sym("rem"), al_sym("q")),
                sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("-"), al_sym("wp"), int64_t{2})),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  al_sym("digits"),
                  al_sym("wp"),
                  sexp(al_sym("loadx"), al_sym("i16"), al_sym("tbl"), al_sym("r"), int64_t{2}, int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("rem"), int64_t{10}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("wp"), int64_t{2}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_prim_oob"),
                    sexp(al_sym("ret"), int64_t{-1})
                  )
                ),
                sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("-"), al_sym("wp"), int64_t{2})),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  al_sym("digits"),
                  al_sym("wp"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i16"),
                    al_sym("tbl"),
                    al_sym("rem"),
                    int64_t{2},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("wp"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_prim_oob"),
                      sexp(al_sym("ret"), int64_t{-1})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("-"), al_sym("wp"), int64_t{1})),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("digits"),
                    al_sym("wp"),
                    sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), al_sym("rem"), int64_t{48}))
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
      sexp(al_sym("<"), al_sym("sign"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("wp"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("-"), al_sym("wp"), int64_t{1})),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("digits"),
          al_sym("wp"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
        )
      )
    ),
    sexp(al_sym("ret"), al_sym("wp"))
  )), sexp(
    al_sym("routine"),
    "rt_cstr_to_num",
    sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
      sexp(al_sym("call-void"), "rt_w1n_s2n_ws_fuel", al_sym("buf"), al_sym("n"))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("fast"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_w1n_parse_fixnum_fast", al_sym("buf"), al_sym("n"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("fast"), int64_t{7}), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("fast")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("n"), int64_t{67108864}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_num"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("shr"), al_sym("fast"), int64_t{2})),
          sexp(
            al_sym("neg"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fast"), int64_t{1}), int64_t{1})
          ),
          sexp(
            al_sym("saw_sign"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
              int64_t{1},
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("i"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("buf")),
                        sexp(al_sym("-"), al_sym("i"), int64_t{1})
                      )
                    ),
                    int64_t{43}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("start"), al_sym("i64"), sexp(al_sym("-"), al_sym("i"), al_sym("saw_sign"))),
          sexp(al_sym("sublen"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), al_sym("start"))),
          sexp(
            al_sym("tmp"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_str_alloc", al_sym("sublen"))
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("tmp")), int64_t{2}),
              int64_t{16}
            )
          ),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("start"))),
          al_sym("sublen")
        ),
        sexp(al_sym("tailcall"), "rt_b_string_to_number", al_sym("tmp"))
      )
    )
  ));
}

/// Wave 1 numeric routines rt_b_string_to_number (part 13 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_13() {
  return sexp(sexp(al_sym("routine"), "rt_b_string_to_number", sexp(sexp(al_sym("s"), al_sym("val"))), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_err_not_str"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("os0"), al_sym("i64"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
    sexp(
      al_sym("slen"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os0")), int64_t{8})
    )
  ), sexp(al_sym("if"), sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}), sexp(al_sym("progn"), sexp(
    al_sym("if"),
    sexp(al_sym("<="), al_sym("slen"), int64_t{0}),
    sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("sp0"),
        al_sym("ptr"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os0"), int64_t{16}))
      ),
      sexp(
        al_sym("c0"),
        al_sym("i64"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), int64_t{0})
        )
      ),
      sexp(al_sym("neg"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("i0"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("c0"), int64_t{45}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("slen"), int64_t{1}),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
        ),
        sexp(al_sym("set!"), al_sym("neg"), int64_t{1}),
        sexp(al_sym("set!"), al_sym("i0"), int64_t{1})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
        sexp(al_sym("u<="), sexp(al_sym("-"), al_sym("c0"), int64_t{48}), int64_t{9})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rem0"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), al_sym("i0")))),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("rem0"), int64_t{67108864}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("n18"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("rem0"), int64_t{18}),
                al_sym("rem0"),
                int64_t{18}
              )
            ),
            sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("+"), al_sym("i0"), al_sym("n18"))),
            sexp(al_sym("p"), al_sym("i64"), al_sym("i0")),
            sexp(al_sym("acc"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("p"), int64_t{8}), al_sym("lim")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("v0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp0"), al_sym("p")),
                    int64_t{3472328296227680304LL}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("or"),
                      al_sym("v0"),
                      sexp(al_sym("+"), al_sym("v0"), int64_t{434041037028460038LL})
                    ),
                    int64_t{-1085102592571150096LL}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("break"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("v0"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v0"), int64_t{2561}), int64_t{8}),
                  int64_t{71777214294589695LL}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v0"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v0"), int64_t{6553601}), int64_t{16}),
                  int64_t{281470681808895LL}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("*"), al_sym("acc"), int64_t{100000000}),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("*"), al_sym("v0"), int64_t{42949672960001LL}),
                    int64_t{32}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("p"), al_sym("lim")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("d"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), al_sym("p"))
                    ),
                    int64_t{48}
                  )
                )
              ),
              sexp(al_sym("if"), sexp(al_sym("u>"), al_sym("d"), int64_t{9}), sexp(al_sym("break"))),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("acc"), int64_t{10}), al_sym("d"))
              ),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<="), al_sym("rem0"), int64_t{18}),
              sexp(al_sym("u<"), al_sym("p"), al_sym("lim")),
              sexp(
                al_sym("u>"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), al_sym("p"))
                  ),
                  int64_t{48}
                ),
                int64_t{9}
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("i64->val"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                    sexp(al_sym("-"), int64_t{0}, al_sym("acc")),
                    al_sym("acc")
                  ),
                  int64_t{3}
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("e"), al_sym("i64"), al_sym("p"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("e"), int64_t{8}), al_sym("slen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("v0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp0"), al_sym("e")),
                      int64_t{3472328296227680304LL}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("or"), al_sym("v0"), sexp(al_sym("+"), al_sym("v0"), int64_t{434041037028460038LL})),
                      int64_t{-1085102592571150096LL}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("break"))
                ),
                sexp(al_sym("set!"), al_sym("e"), sexp(al_sym("+"), al_sym("e"), int64_t{8}))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("e"), al_sym("slen")),
                sexp(
                  al_sym("u<="),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), al_sym("e"))
                    ),
                    int64_t{48}
                  ),
                  int64_t{9}
                )
              ),
              sexp(al_sym("set!"), al_sym("e"), sexp(al_sym("+"), al_sym("e"), int64_t{1}))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_s2n_big",
              al_sym("s"),
              al_sym("i0"),
              al_sym("e"),
              al_sym("neg")
            )
          )
        )
      )
    )
  )), sexp(
    al_sym("call-void"),
    "rt_w1n_s2n_ws_fuel",
    sexp(al_sym("+"), al_sym("os0"), int64_t{16}),
    al_sym("slen")
  )), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("fast"),
      al_sym("i64"),
      sexp(
        al_sym("call"),
        "rt_w1n_parse_fixnum_fast",
        sexp(al_sym("+"), al_sym("os0"), int64_t{16}),
        al_sym("slen")
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("fast"), int64_t{7}), int64_t{0}),
    sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("fast")))
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("shr"), al_sym("fast"), int64_t{2})),
      sexp(
        al_sym("neg"),
        al_sym("i64"),
        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fast"), int64_t{1}), int64_t{1})
      ),
      sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), al_sym("i")))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">"), al_sym("rem"), int64_t{67108864}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym(">"), al_sym("rem"), int64_t{18}),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os0"), int64_t{16}))
          ),
          sexp(al_sym("e"), al_sym("i64"), al_sym("i"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("e"), int64_t{8}), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v0"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("e")),
                  int64_t{3472328296227680304LL}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    al_sym("v0"),
                    sexp(al_sym("+"), al_sym("v0"), int64_t{434041037028460038LL})
                  ),
                  int64_t{-1085102592571150096LL}
                ),
                int64_t{0}
              ),
              sexp(al_sym("break"))
            ),
            sexp(al_sym("set!"), al_sym("e"), sexp(al_sym("+"), al_sym("e"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("e"), al_sym("slen")),
            sexp(
              al_sym("u<="),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("e"))
                ),
                int64_t{48}
              ),
              int64_t{9}
            )
          ),
          sexp(al_sym("set!"), al_sym("e"), sexp(al_sym("+"), al_sym("e"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), sexp(al_sym("-"), al_sym("e"), al_sym("i")), int64_t{18}),
          sexp(
            al_sym("tailcall"),
            "rt_w1n_s2n_big",
            al_sym("s"),
            al_sym("i"),
            al_sym("e"),
            al_sym("neg")
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("acc"), al_sym("val"), sexp(al_sym("i64->val"), int64_t{0}))),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1n_sb_charge", int64_t{2})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                  int64_t{16}
                )
              )
            ),
            sexp(al_sym("start"), al_sym("i64"), al_sym("i")),
            sexp(
              al_sym("end"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("<"), sexp(al_sym("-"), al_sym("slen"), al_sym("i")), int64_t{18}),
                al_sym("slen"),
                sexp(al_sym("+"), al_sym("i"), int64_t{18})
              )
            ),
            sexp(al_sym("chunk"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("end")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("v0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("i")),
                    int64_t{3472328296227680304LL}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("or"),
                      al_sym("v0"),
                      sexp(al_sym("+"), al_sym("v0"), int64_t{434041037028460038LL})
                    ),
                    int64_t{-1085102592571150096LL}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("break"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("v1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v0"), int64_t{2561}), int64_t{8}),
                      int64_t{71777214294589695LL}
                    )
                  ),
                  sexp(
                    al_sym("v2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v1"), int64_t{6553601}), int64_t{16}),
                      int64_t{281470681808895LL}
                    )
                  ),
                  sexp(
                    al_sym("d8"),
                    al_sym("i64"),
                    sexp(
                      al_sym("shr"),
                      sexp(al_sym("*"), al_sym("v2"), int64_t{42949672960001LL}),
                      int64_t{32}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("chunk"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("chunk"), int64_t{100000000}), al_sym("d8"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("end")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("d"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                    ),
                    int64_t{48}
                  )
                )
              ),
              sexp(al_sym("if"), sexp(al_sym("u>"), al_sym("d"), int64_t{9}), sexp(al_sym("break"))),
              sexp(
                al_sym("set!"),
                al_sym("chunk"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("chunk"), int64_t{10}), al_sym("d"))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("i"), al_sym("start")),
            sexp(al_sym("break"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("acc")), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("chunk"), int64_t{3}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("-"), al_sym("i"), al_sym("start"))),
                sexp(
                  al_sym("pow10"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ryu_pow10_u64"))
                  )
                ),
                sexp(
                  al_sym("power"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    al_sym("pow10"),
                    al_sym("k"),
                    int64_t{8},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("scaled"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_mul2",
                    al_sym("acc"),
                    sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("power"), int64_t{3}))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("chunk"), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(
                    al_sym("call"),
                    "rt_add2",
                    al_sym("scaled"),
                    sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("chunk"), int64_t{3}))
                  )
                ),
                sexp(al_sym("set!"), al_sym("acc"), al_sym("scaled"))
              )
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("<"), al_sym("i"), al_sym("end")), sexp(al_sym("break")))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("acc")), int64_t{0})
        ),
        sexp(al_sym("tailcall"), "rt_neg", al_sym("acc")),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    )
  ))))));
}

/// Wave 1 numeric routines rt_w1n_s2n_big through rt_b_int (part 14 of 14 of xa-air-rt-w1n-big-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_big_part_14() {
  return sexp(sexp(al_sym("routine"), "rt_w1n_s2n_big", sexp(
    sexp(al_sym("s"), al_sym("val")),
    sexp(al_sym("i0_in"), al_sym("i64")),
    sexp(al_sym("e"), al_sym("i64")),
    sexp(al_sym("neg"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("sp0"),
      al_sym("ptr"),
      sexp(
        al_sym("i64->ptr"),
        sexp(
          al_sym("+"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
          int64_t{16}
        )
      )
    ),
    sexp(al_sym("i0"), al_sym("i64"), al_sym("i0_in"))
  ), sexp(
    al_sym("while"),
    sexp(
      al_sym("and"),
      sexp(al_sym("<"), al_sym("i0"), al_sym("e")),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), al_sym("i0"))
        ),
        int64_t{48}
      )
    ),
    sexp(al_sym("set!"), al_sym("i0"), sexp(al_sym("+"), al_sym("i0"), int64_t{1}))
  ), sexp(
    al_sym("if"),
    sexp(al_sym(">="), al_sym("i0"), al_sym("e")),
    sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
  ), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("-"), al_sym("e"), al_sym("i0")))),
    sexp(
      al_sym("if"),
      sexp(al_sym("u<="), al_sym("d"), int64_t{20}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("n18"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("u<"), al_sym("d"), int64_t{18}),
              al_sym("d"),
              int64_t{18}
            )
          ),
          sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("+"), al_sym("i0"), al_sym("n18"))),
          sexp(al_sym("p"), al_sym("i64"), al_sym("i0")),
          sexp(al_sym("u"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("p"), int64_t{8}), al_sym("lim")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("v0"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp0"), al_sym("p")),
                  int64_t{3472328296227680304LL}
                )
              ),
              sexp(
                al_sym("v1"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v0"), int64_t{2561}), int64_t{8}),
                  int64_t{71777214294589695LL}
                )
              ),
              sexp(
                al_sym("v2"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v1"), int64_t{6553601}), int64_t{16}),
                  int64_t{281470681808895LL}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("u"),
              sexp(
                al_sym("+"),
                sexp(al_sym("*"), al_sym("u"), int64_t{100000000}),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("*"), al_sym("v2"), int64_t{42949672960001LL}),
                  int64_t{32}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("p"), al_sym("lim")),
          sexp(
            al_sym("set!"),
            al_sym("u"),
            sexp(
              al_sym("+"),
              sexp(al_sym("*"), al_sym("u"), int64_t{10}),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), al_sym("p"))
                ),
                int64_t{48}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("d"), int64_t{18}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("i64->val"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  sexp(al_sym("-"), int64_t{0}, al_sym("u")),
                  al_sym("u")
                ),
                int64_t{3}
              )
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("u"),
          sexp(
            al_sym("+"),
            sexp(al_sym("*"), al_sym("u"), int64_t{10}),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), al_sym("p"))
              ),
              int64_t{48}
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sign"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                int64_t{-1},
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("d"), int64_t{19}),
            sexp(al_sym("tailcall"), "rt_w1n_signed_u64", al_sym("u"), al_sym("sign"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d19"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      al_sym("sp0"),
                      sexp(al_sym("+"), al_sym("p"), int64_t{1})
                    )
                  ),
                  int64_t{48}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), al_sym("u"), int64_t{1844674407370955161LL}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("u"), int64_t{1844674407370955161LL}),
                  sexp(al_sym("u<="), al_sym("d19"), int64_t{5})
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1n_signed_u64",
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("u"), int64_t{10}), al_sym("d19")),
                al_sym("sign")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("np"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("d"), int64_t{1701}), int64_t{15}),
            int64_t{3}
          )
        ),
        sexp(
          al_sym("out"),
          al_sym("val"),
          sexp(
            al_sym("call"),
            "rt_alloc_big",
            sexp(al_sym("shl"), al_sym("np"), int64_t{1}),
            sexp(
              al_sym("select"),
              sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
              int64_t{-1},
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("pow10"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ryu_pow10_u64"))
          )
        ),
        sexp(al_sym("cur_p"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("i"), al_sym("i64"), al_sym("i0")),
        sexp(
          al_sym("k"),
          al_sym("i64"),
          sexp(
            al_sym("-"),
            al_sym("d"),
            sexp(
              al_sym("*"),
              int64_t{18},
              sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("d"), int64_t{1}), int64_t{18})
            )
          )
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("e")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("lp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{18})
              )
            ),
            sexp(al_sym("cend"), al_sym("i64"), sexp(al_sym("+"), al_sym("i"), al_sym("k"))),
            sexp(al_sym("chunk"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("cend")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("v0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("i")),
                    int64_t{3472328296227680304LL}
                  )
                ),
                sexp(
                  al_sym("v1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v0"), int64_t{2561}), int64_t{8}),
                    int64_t{71777214294589695LL}
                  )
                ),
                sexp(
                  al_sym("v2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v1"), int64_t{6553601}), int64_t{16}),
                    int64_t{281470681808895LL}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("chunk"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("*"), al_sym("chunk"), int64_t{100000000}),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("*"), al_sym("v2"), int64_t{42949672960001LL}),
                    int64_t{32}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("cend")),
            sexp(
              al_sym("set!"),
              al_sym("chunk"),
              sexp(
                al_sym("+"),
                sexp(al_sym("*"), al_sym("chunk"), int64_t{10}),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                  ),
                  int64_t{48}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  al_sym("pow10"),
                  al_sym("k"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("carry"), al_sym("i64"), al_sym("chunk"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), al_sym("j"), al_sym("cur_p")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i64"), al_sym("lp"), al_sym("j"), int64_t{8}, int64_t{0})
                  ),
                  sexp(al_sym("pl"), al_sym("i64"), sexp(al_sym("*"), al_sym("x"), al_sym("m"))),
                  sexp(al_sym("ph"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("x"), al_sym("m"))),
                  sexp(true, al_sym("i64"), sexp(al_sym("+"), al_sym("pl"), al_sym("carry")))
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  al_sym("lp"),
                  al_sym("j"),
                  int64_t{8},
                  int64_t{0},
                  true
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("carry"),
                  sexp(
                    al_sym("+"),
                    al_sym("ph"),
                    sexp(al_sym("select"), sexp(al_sym("u<"), true, al_sym("pl")), int64_t{1}, int64_t{0})
                  )
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("carry"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  al_sym("lp"),
                  al_sym("cur_p"),
                  int64_t{8},
                  int64_t{0},
                  al_sym("carry")
                ),
                sexp(al_sym("set!"), al_sym("cur_p"), sexp(al_sym("+"), al_sym("cur_p"), int64_t{1}))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("k"), int64_t{18})
        )
      ),
      sexp(al_sym("tailcall"), "rt_big_norm", al_sym("out"))
    )
  ))), sexp(
    al_sym("routine"),
    "rt_b_int",
    sexp(sexp(al_sym("x"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
        sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6})
        ),
        sexp(al_sym("ret"), al_sym("x"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_b_string_to_number", al_sym("x"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{216}),
            sexp(al_sym("tailcall"), "rt_b_f64_to_int", al_sym("x"))
          )
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_err_expects",
        sexp(al_sym("data"), "rt_d_ef_int"),
        al_sym("w")
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ));
}

/// Exported shard aggregator for the BigInt half of xa-air-rt-w1n-routines: error/allocation helpers, generic arithmetic,
/// comparisons, unchecked fixnum primitives and number/string conversions, in their canonical runtime order.
[[nodiscard]] AlVal xa_air_rt_w1n_big_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_w1n_big_part_14();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_w1n_big_part_13(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_w1n_big_part_12(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_w1n_big_part_11(), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(xa_air_rt_w1n_big_part_10(), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_append_fast(xa_air_rt_w1n_big_part_9(), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_append_fast(xa_air_rt_w1n_big_part_8(), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_append_fast(xa_air_rt_w1n_big_part_7(), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_append_fast(xa_air_rt_w1n_big_part_6(), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_append_fast(xa_air_rt_w1n_big_part_5(), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_append_fast(xa_air_rt_w1n_big_part_4(), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_append_fast(xa_air_rt_w1n_big_part_3(), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_append_fast(xa_air_rt_w1n_big_part_2(), _x_th_12);
  return xa_append_fast(xa_air_rt_w1n_big_part_1(), _x_th_13);
}

