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

/// Core string and symbol routines rt_str_alloc_slow through rt_b_char_code_at (part 1 of 9 of xa-air-rt-core-str-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_str_part_1() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_str_alloc_slow",
      sexp(sexp(al_sym("nbytes"), al_sym("i64")), sexp(al_sym("totb"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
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
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("nbytes")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
          int64_t{0}
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{2}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_str_alloc",
      sexp(sexp(al_sym("nbytes"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("nbytes"), int64_t{1}), int64_t{67108863}),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("nbytes"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty")),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("nbytes"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_prim_oob_val"),
            sexp(al_sym("tailcall"), "rt_err_str_big_val")
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nbytes"), int64_t{24}), int64_t{-8})
          ),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(al_sym("tailcall"), "rt_str_alloc_slow", al_sym("nbytes"), al_sym("totb"))
        ),
        sexp(al_sym("hp-set"), al_sym("nxt")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("nbytes")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("nxt")),
            int64_t{-8},
            int64_t{0}
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_str_alloc_any",
      sexp(sexp(al_sym("nbytes"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("nbytes"), int64_t{67108864}),
        sexp(al_sym("tailcall"), "rt_str_alloc", al_sym("nbytes"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("nbytes"), int64_t{536870888}),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("tailcall"),
        "rt_str_alloc_slow",
        al_sym("nbytes"),
        sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nbytes"), int64_t{24}), int64_t{-8})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_string_length",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_err_not_str_val")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("fix-word"),
            sexp(
              al_sym("shl"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{6}),
              int64_t{3}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_char_code_at",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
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
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("i"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("slen")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("i"), int64_t{0}),
              sexp(al_sym(">="), al_sym("i"), al_sym("slen"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b"),
                al_sym("i8"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                  sexp(al_sym("+"), int64_t{16}, al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(al_sym("shl"), sexp(al_sym("zext"), al_sym("i64"), al_sym("b")), int64_t{3})
              )
            )
          )
        )
      )
    )
  );
}

/// Core string and symbol routines rt_str_append2 through rt_str_fill2 (part 2 of 9 of xa-air-rt-core-str-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_str_part_2() {
  return sexp(sexp(al_sym("routine"), "rt_str_append2", sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("or"),
            sexp(al_sym("xor"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{2}),
            sexp(al_sym("xor"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{2})
          ),
          int64_t{7}
        ),
        int64_t{0}
      ),
      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
    ),
    sexp(al_sym("tailcall"), "rt_str_append2_slow", al_sym("a"), al_sym("b"))
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("la"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("a"))),
        int64_t{6}
      )
    ),
    sexp(
      al_sym("lb"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
        int64_t{6}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("la"), int64_t{0}),
    sexp(al_sym("ret"), al_sym("b"))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("lb"), int64_t{0}),
    sexp(al_sym("ret"), al_sym("a"))
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("+"), al_sym("la"), al_sym("lb"))),
      sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
      sexp(
        al_sym("nxt"),
        al_sym("i64"),
        sexp(
          al_sym("+"),
          al_sym("cur"),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{24}), int64_t{-8})
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("u>"), al_sym("n"), int64_t{67108864}),
        sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
      ),
      sexp(al_sym("tailcall"), "rt_str_append2_slow", al_sym("a"), al_sym("b"))
    ),
    sexp(al_sym("hp-set"), al_sym("nxt")),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("nxt")),
      int64_t{-8},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("cur")),
      int64_t{0},
      sexp(
        al_sym("or"),
        sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("nxt"), al_sym("cur")), int64_t{8}),
        int64_t{16}
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("cur")),
      int64_t{8},
      al_sym("n")
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("u<="), al_sym("la"), int64_t{16}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("la"), int64_t{8}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("la"), int64_t{4}),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("la"), int64_t{2}),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{16},
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("a"))),
                  int64_t{14}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{16},
                  sexp(
                    al_sym("load"),
                    al_sym("i16"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("a"))),
                    int64_t{14}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("la"))),
                  int64_t{14},
                  sexp(
                    al_sym("load"),
                    al_sym("i16"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), al_sym("la"))
                    ),
                    int64_t{12}
                  )
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{16},
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("a"))),
                  int64_t{14}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("la"))),
                int64_t{12},
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), al_sym("la"))
                  ),
                  int64_t{10}
                )
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{16},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("a"))),
                int64_t{14}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("la"))),
              int64_t{8},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), al_sym("la"))
                ),
                int64_t{6}
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("db"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("la")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("lb"), int64_t{16}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("lb"), int64_t{8}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("lb"), int64_t{4}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("lb"), int64_t{2}),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("db")),
                      int64_t{16},
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
                        int64_t{14}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        sexp(al_sym("i64->ptr"), al_sym("db")),
                        int64_t{16},
                        sexp(
                          al_sym("load"),
                          al_sym("i16"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
                          int64_t{14}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("db"), al_sym("lb"))),
                        int64_t{14},
                        sexp(
                          al_sym("load"),
                          al_sym("i16"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), al_sym("lb"))
                          ),
                          int64_t{12}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("db")),
                      int64_t{16},
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
                        int64_t{14}
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("db"), al_sym("lb"))),
                      int64_t{12},
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), al_sym("lb"))
                        ),
                        int64_t{10}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("db")),
                    int64_t{16},
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
                      int64_t{14}
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("db"), al_sym("lb"))),
                    int64_t{8},
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), al_sym("lb"))
                      ),
                      int64_t{6}
                    )
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_str_fill_at",
            al_sym("cur"),
            al_sym("db"),
            sexp(al_sym("val->i64"), al_sym("b")),
            al_sym("lb")
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("u<="), al_sym("lb"), int64_t{16}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("db"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("la")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("lb"), int64_t{8}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("lb"), int64_t{4}),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("lb"), int64_t{2}),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("db")),
                int64_t{16},
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
                  int64_t{14}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  sexp(al_sym("i64->ptr"), al_sym("db")),
                  int64_t{16},
                  sexp(
                    al_sym("load"),
                    al_sym("i16"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
                    int64_t{14}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("db"), al_sym("lb"))),
                  int64_t{14},
                  sexp(
                    al_sym("load"),
                    al_sym("i16"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), al_sym("lb"))
                    ),
                    int64_t{12}
                  )
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("db")),
                int64_t{16},
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
                  int64_t{14}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("db"), al_sym("lb"))),
                int64_t{12},
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), al_sym("lb"))
                  ),
                  int64_t{10}
                )
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("db")),
              int64_t{16},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
                int64_t{14}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("db"), al_sym("lb"))),
              int64_t{8},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), al_sym("lb"))
                ),
                int64_t{6}
              )
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_str_fill_at",
          al_sym("cur"),
          al_sym("cur"),
          sexp(al_sym("val->i64"), al_sym("a")),
          al_sym("la")
        )
      )
    ),
    sexp(
      al_sym("tailcall"),
      "rt_str_fill2",
      al_sym("cur"),
      sexp(al_sym("val->i64"), al_sym("a")),
      al_sym("la"),
      sexp(al_sym("val->i64"), al_sym("b")),
      al_sym("lb")
    )
  ))), sexp(
    al_sym("routine"),
    "rt_str_fill2",
    sexp(
      sexp(al_sym("dst"), al_sym("i64")),
      sexp(al_sym("wa"), al_sym("i64")),
      sexp(al_sym("la"), al_sym("i64")),
      sexp(al_sym("wb"), al_sym("i64")),
      sexp(al_sym("lb"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>="), al_sym("la"), int64_t{64}),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), int64_t{16})),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), int64_t{14})),
        al_sym("la")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("off"), al_sym("i64"), int64_t{8}),
          sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("la"), int64_t{8}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("dst")),
          int64_t{16},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{14})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), al_sym("la"))),
          int64_t{8},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("la"))),
            int64_t{6}
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("off"), al_sym("lim")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), al_sym("off"))),
            int64_t{16},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("off"))),
              int64_t{14}
            )
          ),
          sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{8}))
        )
      )
    ),
    sexp(
      al_sym("tailcall"),
      "rt_str_fill_at",
      al_sym("dst"),
      sexp(al_sym("+"), al_sym("dst"), al_sym("la")),
      al_sym("wb"),
      al_sym("lb")
    )
  ));
}

/// Core string and symbol routines rt_str_append2_slow through rt_str_append_fill (part 3 of 9 of xa-air-rt-core-str-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_str_part_3() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_str_append2_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{2})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("la"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("lb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("la"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_sb_charge", int64_t{1}),
              sexp(al_sym("ret"), al_sym("b"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("lb"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_sb_charge", int64_t{1}),
              sexp(al_sym("ret"), al_sym("a"))
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_sb_charge",
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("la"), al_sym("lb")), int64_t{6})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_str_alloc", sexp(al_sym("+"), al_sym("la"), al_sym("lb")))
              ),
              sexp(
                al_sym("oo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
              ),
              sexp(
                al_sym("oa"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{2})
              ),
              sexp(
                al_sym("ob"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{2})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("la"), int64_t{64}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("da"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}))
                  ),
                  sexp(
                    al_sym("sa"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oa"), int64_t{16}))
                  ),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("la")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("da"),
                    al_sym("k"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sa"), al_sym("k"))
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("la")),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("da"),
                    al_sym("k"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sa"), al_sym("k"))
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oa"), int64_t{16})),
                al_sym("la")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("lb"), int64_t{64}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("db"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}), al_sym("la"))
                    )
                  ),
                  sexp(
                    al_sym("sb"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ob"), int64_t{16}))
                  ),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("lb")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("db"),
                    al_sym("k"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), al_sym("k"))
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("lb")),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("db"),
                    al_sym("k"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sb"), al_sym("k"))
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}), al_sym("la"))
                ),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ob"), int64_t{16})),
                al_sym("lb")
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_string_append",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("tailcall"),
          "rt_variadic_string_append",
          sexp(nullptr),
          al_sym("argc"),
          sexp(al_sym("ptr->i64"), al_sym("argv"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tot"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ws"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    al_sym("argv"),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("tailcall"),
                "rt_variadic_string_append",
                sexp(nullptr),
                al_sym("argc"),
                sexp(al_sym("ptr->i64"), al_sym("argv"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("tot"),
              sexp(
                al_sym("+"),
                al_sym("tot"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tot"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(
              al_sym("nxt"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("cur"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("tot"), int64_t{24}), int64_t{-8})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("tot"), int64_t{67108864}),
              sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_variadic_string_append",
              sexp(nullptr),
              al_sym("argc"),
              sexp(al_sym("ptr->i64"), al_sym("argv"))
            )
          ),
          sexp(al_sym("hp-set"), al_sym("nxt")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("nxt")),
            int64_t{-8},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur")),
            int64_t{0},
            sexp(
              al_sym("or"),
              sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("nxt"), al_sym("cur")), int64_t{8}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur")),
            int64_t{8},
            al_sym("tot")
          ),
          sexp(
            al_sym("tailcall"),
            "rt_str_append_fill",
            al_sym("cur"),
            al_sym("argc"),
            sexp(al_sym("ptr->i64"), al_sym("argv"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_str_append_fill",
      sexp(
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("argc"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("dw"), al_sym("i64"), al_sym("dst")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ws"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("argv")),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("n"), int64_t{16}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("n"), int64_t{8}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("n"), int64_t{4}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<"), al_sym("n"), int64_t{2}),
                        sexp(
                          al_sym("store"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("dw")),
                          int64_t{16},
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{14})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i16"),
                            sexp(al_sym("i64->ptr"), al_sym("dw")),
                            int64_t{16},
                            sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{14})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i16"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("n"))),
                            int64_t{14},
                            sexp(
                              al_sym("load"),
                              al_sym("i16"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("n"))),
                              int64_t{12}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("dw")),
                          int64_t{16},
                          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{14})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("n"))),
                          int64_t{12},
                          sexp(
                            al_sym("load"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("n"))),
                            int64_t{10}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("dw")),
                        int64_t{16},
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{14})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("n"))),
                        int64_t{8},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("n"))),
                          int64_t{6}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("dw"), sexp(al_sym("+"), al_sym("dw"), al_sym("n")))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("off"), al_sym("i64"), int64_t{8}),
                    sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("dw")),
                    int64_t{16},
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{14})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("n"))),
                    int64_t{8},
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("n"))),
                      int64_t{6}
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("u<"), al_sym("off"), al_sym("lim")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("off"))),
                      int64_t{16},
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("off"))),
                        int64_t{14}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("dw"),
                    sexp(al_sym("+"), al_sym("dw"), sexp(al_sym("+"), al_sym("lim"), int64_t{8}))
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{2}))
        )
      )
    )
  );
}

/// Core string and symbol routines rt_variadic_string_append through rt_str_join_fill0 (part 4 of 9 of xa-air-rt-core-str-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_str_part_4() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_variadic_string_append",
      sexp(
        sexp(al_sym("args"), al_sym("val")),
        sexp(al_sym("argc"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_sb_charge", sexp(al_sym("+"), int64_t{1}, al_sym("argc"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), al_sym("argv")),
          sexp(al_sym("tot"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("s"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), al_sym("i"))
              ),
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("argc"), int64_t{1030}),
                  sexp(
                    al_sym("call-void"),
                    "rt_err_expects",
                    sexp(al_sym("data"), "rt_d_efs_sapp"),
                    al_sym("ws")
                  ),
                  sexp(al_sym("call-void"), "rt_err_not_str")
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("tot"),
              sexp(
                al_sym("+"),
                al_sym("tot"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                  int64_t{8}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tot"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        ),
        sexp(
          al_sym("call-void"),
          "rt_sb_charge",
          sexp(
            al_sym("shr"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("tot"), int64_t{67108864}),
              int64_t{67108864},
              al_sym("tot")
            ),
            int64_t{6}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("tot"))),
            sexp(al_sym("dst_off"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), al_sym("argc")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("s"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), al_sym("j"))
                ),
                sexp(
                  al_sym("os"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
                ),
                sexp(
                  al_sym("slen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
                ),
                sexp(
                  al_sym("oo"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("slen"), int64_t{64}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("da"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}), al_sym("dst_off"))
                        )
                      ),
                      sexp(
                        al_sym("sa"),
                        al_sym("ptr"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16}))
                      ),
                      sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("slen")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("da"),
                        al_sym("k"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("sa"), al_sym("k"))
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), al_sym("slen")),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("da"),
                        al_sym("k"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("sa"), al_sym("k"))
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("memcpy"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}), al_sym("dst_off"))
                    ),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
                    al_sym("slen")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("dst_off"),
                sexp(al_sym("+"), al_sym("dst_off"), al_sym("slen"))
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_string_join",
      sexp(sexp(al_sym("lst"), al_sym("val")), sexp(al_sym("sep"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("sep")), int64_t{7}),
            int64_t{2}
          ),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
        ),
        sexp(al_sym("tailcall"), "rt_string_join_slow", al_sym("lst"), al_sym("sep"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst"))),
          sexp(al_sym("cnt"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("sum"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("c"), int64_t{7}), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("we"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{7})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("we"), int64_t{7}), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_string_join_slow", al_sym("lst"), al_sym("sep"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("sum"),
              sexp(
                al_sym("+"),
                al_sym("sum"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{6})
              )
            ),
            sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
            sexp(
              al_sym("set!"),
              al_sym("c"),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("c"), int64_t{7}),
          sexp(al_sym("tailcall"), "rt_string_join_slow", al_sym("lst"), al_sym("sep"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{1}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("lst"))),
              int64_t{7}
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tot"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("sum"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("-"), al_sym("cnt"), int64_t{1}),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("sep"))),
                    int64_t{6}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tot"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("cur"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("tot"), int64_t{24}), int64_t{-8})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("tot"), int64_t{67108864}),
                sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
              ),
              sexp(al_sym("tailcall"), "rt_string_join_slow", al_sym("lst"), al_sym("sep"))
            ),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("nxt")),
              int64_t{-8},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{0},
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("nxt"), al_sym("cur")), int64_t{8}),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{8},
              al_sym("tot")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("sep"))),
                  int64_t{6}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("tailcall"),
                "rt_str_join_fill0",
                al_sym("cur"),
                sexp(al_sym("val->i64"), al_sym("lst"))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_str_join_fill",
              al_sym("cur"),
              sexp(al_sym("val->i64"), al_sym("lst")),
              sexp(al_sym("val->i64"), al_sym("sep"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_str_join_fill0",
      sexp(sexp(al_sym("dst"), al_sym("i64")), sexp(al_sym("c"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst"))),
          sexp(al_sym("cv"), al_sym("val"), sexp(al_sym("i64->val"), al_sym("c")))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cv")), int64_t{7}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("wv"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cv"), int64_t{7})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("u<="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("wv"), int64_t{6}),
                int64_t{16}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("wv"), int64_t{6})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("n"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("n"), int64_t{8}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<"), al_sym("n"), int64_t{4}),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u<"), al_sym("n"), int64_t{2}),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("dp"),
                            int64_t{16},
                            sexp(al_sym("load"), al_sym("i8"), al_sym("wv"), int64_t{14})
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("store"),
                              al_sym("i16"),
                              al_sym("dp"),
                              int64_t{16},
                              sexp(al_sym("load"), al_sym("i16"), al_sym("wv"), int64_t{14})
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i16"),
                              sexp(al_sym("ptr+"), al_sym("dp"), al_sym("n")),
                              int64_t{14},
                              sexp(
                                al_sym("load"),
                                al_sym("i16"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("wv")), al_sym("n"))
                                ),
                                int64_t{12}
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i32"),
                            al_sym("dp"),
                            int64_t{16},
                            sexp(al_sym("load"), al_sym("i32"), al_sym("wv"), int64_t{14})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i32"),
                            sexp(al_sym("ptr+"), al_sym("dp"), al_sym("n")),
                            int64_t{12},
                            sexp(
                              al_sym("load"),
                              al_sym("i32"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("wv")), al_sym("n"))
                              ),
                              int64_t{10}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("dp"),
                          int64_t{16},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("wv"), int64_t{14})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("ptr+"), al_sym("dp"), al_sym("n")),
                          int64_t{8},
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("wv")), al_sym("n"))
                            ),
                            int64_t{6}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), al_sym("n")))
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("wv"), int64_t{6})
                  ),
                  sexp(al_sym("off"), al_sym("i64"), int64_t{8}),
                  sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{8}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("wv"), int64_t{14})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("ptr+"), al_sym("dp"), al_sym("n")),
                  int64_t{8},
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("wv")), al_sym("n"))
                    ),
                    int64_t{6}
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u<"), al_sym("off"), al_sym("lim")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("ptr+"), al_sym("dp"), al_sym("off")),
                    int64_t{16},
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("wv")), al_sym("off"))
                      ),
                      int64_t{14}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{8}))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("dp"),
                  sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), al_sym("lim"), int64_t{8}))
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cv"),
            sexp(al_sym("load"), al_sym("val"), al_sym("cv"), int64_t{15})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{2}))
        )
      )
    )
  );
}

/// Core string and symbol routines rt_str_join_fill through rt_string_join_slow (part 5 of 9 of xa-air-rt-core-str-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_str_part_5() {
  return sexp(sexp(al_sym("routine"), "rt_str_join_fill", sexp(
    sexp(al_sym("dst"), al_sym("i64")),
    sexp(al_sym("c"), al_sym("i64")),
    sexp(al_sym("wsep"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(sexp(al_sym("dw"), al_sym("i64"), al_sym("dst"))), sexp(
    al_sym("while"),
    sexp(al_sym("=="), int64_t{1}, int64_t{1}),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("we"),
          al_sym("i64"),
          sexp(
            al_sym("val->i64"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{7})
          )
        ),
        sexp(
          al_sym("n"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{6})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("n"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("n"), int64_t{16}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("n"), int64_t{8}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("n"), int64_t{4}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("n"), int64_t{2}),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("dw")),
                    int64_t{16},
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{14})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i16"),
                      sexp(al_sym("i64->ptr"), al_sym("dw")),
                      int64_t{16},
                      sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{14})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i16"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("n"))),
                      int64_t{14},
                      sexp(
                        al_sym("load"),
                        al_sym("i16"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("we"), al_sym("n"))),
                        int64_t{12}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("dw")),
                    int64_t{16},
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{14})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("n"))),
                    int64_t{12},
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("we"), al_sym("n"))),
                      int64_t{10}
                    )
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("dw")),
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{14})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("n"))),
                  int64_t{8},
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("we"), al_sym("n"))),
                    int64_t{6}
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("dw"), sexp(al_sym("+"), al_sym("dw"), al_sym("n")))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), int64_t{8}),
              sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{8}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("dw")),
              int64_t{16},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{14})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("n"))),
              int64_t{8},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("we"), al_sym("n"))),
                int64_t{6}
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), al_sym("off"), al_sym("lim")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("off"))),
                int64_t{16},
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("we"), al_sym("off"))),
                  int64_t{14}
                )
              ),
              sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{8}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("dw"),
              sexp(al_sym("+"), al_sym("dw"), sexp(al_sym("+"), al_sym("lim"), int64_t{8}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("set!"),
      al_sym("c"),
      sexp(
        al_sym("val->i64"),
        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
      )
    ),
    sexp(al_sym("if"), sexp(al_sym("=="), al_sym("c"), int64_t{7}), sexp(al_sym("break"))),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("sl"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("wsep")),
            int64_t{6}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("sl"), int64_t{16}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("sl"), int64_t{8}),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("sl"), int64_t{4}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("sl"), int64_t{2}),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("dw")),
                  int64_t{16},
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("wsep")),
                    int64_t{14}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i16"),
                    sexp(al_sym("i64->ptr"), al_sym("dw")),
                    int64_t{16},
                    sexp(
                      al_sym("load"),
                      al_sym("i16"),
                      sexp(al_sym("i64->ptr"), al_sym("wsep")),
                      int64_t{14}
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i16"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("sl"))),
                    int64_t{14},
                    sexp(
                      al_sym("load"),
                      al_sym("i16"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wsep"), al_sym("sl"))),
                      int64_t{12}
                    )
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("dw")),
                  int64_t{16},
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("wsep")),
                    int64_t{14}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("sl"))),
                  int64_t{12},
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wsep"), al_sym("sl"))),
                    int64_t{10}
                  )
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dw")),
                int64_t{16},
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("wsep")),
                  int64_t{14}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("sl"))),
                int64_t{8},
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wsep"), al_sym("sl"))),
                  int64_t{6}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("dw"), sexp(al_sym("+"), al_sym("dw"), al_sym("sl")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("off"), al_sym("i64"), int64_t{8}),
            sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("sl"), int64_t{8}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("dw")),
            int64_t{16},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("wsep")),
              int64_t{14}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("sl"))),
            int64_t{8},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wsep"), al_sym("sl"))),
              int64_t{6}
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("off"), al_sym("lim")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dw"), al_sym("off"))),
              int64_t{16},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wsep"), al_sym("off"))),
                int64_t{14}
              )
            ),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{8}))
          ),
          sexp(
            al_sym("set!"),
            al_sym("dw"),
            sexp(al_sym("+"), al_sym("dw"), sexp(al_sym("+"), al_sym("lim"), int64_t{8}))
          )
        )
      )
    )
  ), sexp(
    al_sym("ret"),
    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{2}))
  ))), sexp(al_sym("routine"), "rt_string_join_slow", sexp(sexp(al_sym("lst"), al_sym("val")), sexp(al_sym("sep"), al_sym("val"))), al_sym("->"), sexp(al_sym("val")), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("wsep"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sep")))),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wsep"), int64_t{7}), int64_t{2}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_str"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(al_sym("call-void"), "rt_sb_charge", int64_t{1}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("cur"), al_sym("val"), al_sym("lst")),
        sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
        sexp(al_sym("cnt"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("sum"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(
          al_sym("=="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
          int64_t{1}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(al_sym("call-void"), "rt_sb_charge", int64_t{1})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
              )
            ),
            sexp(
              al_sym("el"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{8})
            ),
            sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("we"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_not_str"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("elen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("we"), int64_t{2})),
                  int64_t{8}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("sum"), sexp(al_sym("+"), al_sym("sum"), al_sym("elen"))),
            sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{16})
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_pair"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("cnt"), int64_t{1}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("lst")), int64_t{1})
            ),
            int64_t{8}
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("seplen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sep")), int64_t{2})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("tot"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("sum"),
              sexp(al_sym("*"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}), al_sym("seplen"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tot"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_sb_charge",
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("tot"), int64_t{67108864}),
                int64_t{67108864},
                al_sym("tot")
              ),
              int64_t{6}
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("tot"))),
            sexp(al_sym("dst_off"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("c2"), al_sym("val"), al_sym("lst")),
            sexp(al_sym("fst"), al_sym("i64"), int64_t{1})
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{7}),
              int64_t{1}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("fst"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("os"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sep")), int64_t{2})
                  ),
                  sexp(
                    al_sym("sl"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
                  ),
                  sexp(
                    al_sym("oo"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("sl"), int64_t{0}),
                  sexp(
                    al_sym("memcpy"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}), al_sym("dst_off"))
                    ),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
                    al_sym("sl")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("dst_off"),
                  sexp(al_sym("+"), al_sym("dst_off"), al_sym("sl"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("fst"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("el"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{8})
                ),
                sexp(
                  al_sym("tl"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{16})
                ),
                sexp(
                  al_sym("oe"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el")), int64_t{2})
                ),
                sexp(
                  al_sym("el_len"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oe")), int64_t{8})
                ),
                sexp(
                  al_sym("oo"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("el_len"), int64_t{0}),
                sexp(
                  al_sym("memcpy"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}), al_sym("dst_off"))
                  ),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oe"), int64_t{16})),
                  al_sym("el_len")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("dst_off"),
                sexp(al_sym("+"), al_sym("dst_off"), al_sym("el_len"))
              ),
              sexp(al_sym("set!"), al_sym("c2"), al_sym("tl"))
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  )));
}

/// Core string and symbol routines rt_b_substring through rt_str_fill_at (part 6 of 9 of xa-air-rt-core-str-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_str_part_6() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_b_substring",
    sexp(
      sexp(al_sym("s"), al_sym("val")),
      sexp(al_sym("start"), al_sym("val")),
      sexp(al_sym("end"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("xor"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("start")),
                sexp(al_sym("val->i64"), al_sym("end"))
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_substring_slow",
        al_sym("s"),
        al_sym("start"),
        al_sym("end")
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("slen"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("s"))),
            int64_t{6}
          )
        ),
        sexp(
          al_sym("si"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("start")), int64_t{3})
        ),
        sexp(
          al_sym("ei"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("end")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("si"), al_sym("slen")),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("si"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), al_sym("slen"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("si"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("si"), int64_t{0})
            )
          ),
          sexp(al_sym("set!"), al_sym("si"), al_sym("slen"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("ei"), al_sym("slen")),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("ei"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("ei"), sexp(al_sym("+"), al_sym("ei"), al_sym("slen"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("ei"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("ei"), int64_t{0})
            )
          ),
          sexp(al_sym("set!"), al_sym("ei"), al_sym("slen"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), al_sym("ei"), al_sym("si")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("n"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), al_sym("slen")),
          sexp(al_sym("ret"), al_sym("s"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(
              al_sym("nxt"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("cur"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{24}), int64_t{-8})
              )
            ),
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), al_sym("si"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("n"), int64_t{67108864}),
              sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_substring_slow",
              al_sym("s"),
              al_sym("start"),
              al_sym("end")
            )
          ),
          sexp(al_sym("hp-set"), al_sym("nxt")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("nxt")),
            int64_t{-8},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur")),
            int64_t{0},
            sexp(
              al_sym("or"),
              sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("nxt"), al_sym("cur")), int64_t{8}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur")),
            int64_t{8},
            al_sym("n")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("n"), int64_t{16}),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("n"), int64_t{8}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("n"), int64_t{4}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("n"), int64_t{2}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{16},
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i16"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{16},
                      sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i16"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("n"))),
                      int64_t{14},
                      sexp(
                        al_sym("load"),
                        al_sym("i16"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("n"))),
                        int64_t{12}
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
                    )
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{16},
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("n"))),
                    int64_t{12},
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("n"))),
                      int64_t{10}
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("n"))),
                  int64_t{8},
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("n"))),
                    int64_t{6}
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
                )
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_str_fill_long", al_sym("cur"), al_sym("w"), al_sym("n"))
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_str_fill_long",
    sexp(
      sexp(al_sym("dst"), al_sym("i64")),
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>="), al_sym("n"), int64_t{64}),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), int64_t{16})),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), int64_t{14})),
        al_sym("n")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("off"), al_sym("i64"), int64_t{8}),
          sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{8}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("dst")),
          int64_t{16},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), al_sym("n"))),
          int64_t{8},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("n"))),
            int64_t{6}
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("off"), al_sym("lim")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), al_sym("off"))),
            int64_t{16},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("off"))),
              int64_t{14}
            )
          ),
          sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{8}))
        )
      )
    ),
    sexp(
      al_sym("ret"),
      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{2}))
    )
  ), sexp(
    al_sym("routine"),
    "rt_str_fill_at",
    sexp(
      sexp(al_sym("dst"), al_sym("i64")),
      sexp(al_sym("d"), al_sym("i64")),
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("u<="), al_sym("n"), int64_t{16}),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<"), al_sym("n"), int64_t{8}),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("n"), int64_t{4}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("n"), int64_t{2}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("d")),
              int64_t{16},
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i16"),
                sexp(al_sym("i64->ptr"), al_sym("d")),
                int64_t{16},
                sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
              ),
              sexp(
                al_sym("store"),
                al_sym("i16"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("n"))),
                int64_t{14},
                sexp(
                  al_sym("load"),
                  al_sym("i16"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("n"))),
                  int64_t{12}
                )
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("d")),
              int64_t{16},
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("n"))),
              int64_t{12},
              sexp(
                al_sym("load"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("n"))),
                int64_t{10}
              )
            )
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("d")),
            int64_t{16},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("n"))),
            int64_t{8},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("n"))),
              int64_t{6}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("n"), int64_t{64}),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), int64_t{16})),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), int64_t{14})),
          al_sym("n")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("off"), al_sym("i64"), int64_t{8}),
            sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{8}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("d")),
            int64_t{16},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("n"))),
            int64_t{8},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("n"))),
              int64_t{6}
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("off"), al_sym("lim")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("off"))),
              int64_t{16},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("off"))),
                int64_t{14}
              )
            ),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{8}))
          )
        )
      )
    ),
    sexp(
      al_sym("ret"),
      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{2}))
    )
  ));
}

/// Core string and symbol routines rt_substring_slow through rt_b_string_downcase (part 7 of 9 of xa-air-rt-core-str-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_str_part_7() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_substring_slow",
    sexp(
      sexp(al_sym("s"), al_sym("val")),
      sexp(al_sym("start"), al_sym("val")),
      sexp(al_sym("end"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
        sexp(al_sym("w1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
        sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("end")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_str"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w1"), int64_t{7}), int64_t{0}),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w2"), int64_t{7}), int64_t{0})
        ),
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
            al_sym("slen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
              int64_t{8}
            )
          ),
          sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w1"), int64_t{3})),
          sexp(al_sym("ei"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w2"), int64_t{3}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("si"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), al_sym("slen")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("si"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("si"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("si"), al_sym("slen")),
          sexp(al_sym("set!"), al_sym("si"), al_sym("slen"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("ei"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("ei"), sexp(al_sym("+"), al_sym("ei"), al_sym("slen")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("ei"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("ei"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("ei"), al_sym("slen")),
          sexp(al_sym("set!"), al_sym("ei"), al_sym("slen"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("sub_len"), al_sym("i64"), sexp(al_sym("-"), al_sym("ei"), al_sym("si")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("sub_len"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_sb_charge", int64_t{1}),
              sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_sb_charge",
            sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("sub_len"), int64_t{6}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub_len"), al_sym("slen")),
            sexp(al_sym("ret"), al_sym("s"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_str_alloc_any", al_sym("sub_len"))
              ),
              sexp(
                al_sym("oo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
              ),
              sexp(
                al_sym("os"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
              )
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("os"), int64_t{16}), al_sym("si"))
              ),
              al_sym("sub_len")
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_string_downcase_slow", sexp(sexp(al_sym("s"), al_sym("val"))), al_sym("->"), sexp(al_sym("val")), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
      sexp(
        al_sym("slen"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
          int64_t{8}
        )
      )
    ),
    sexp(
      al_sym("call-void"),
      "rt_sb_charge",
      sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("slen"), int64_t{6}))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("slen"), int64_t{0}),
      sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("sp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("-"), al_sym("ws"), int64_t{2}), int64_t{16})
          )
        ),
        sexp(al_sym("m80"), al_sym("i64"), int64_t{-9187201950435737472LL}),
        sexp(al_sym("c3f"), al_sym("i64"), int64_t{4557430888798830399LL}),
        sexp(al_sym("c25"), al_sym("i64"), int64_t{2676586395008836901LL}),
        sexp(al_sym("has_up"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("si"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<="), sexp(al_sym("+"), al_sym("si"), int64_t{8}), al_sym("slen")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("si"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), al_sym("m80")), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("+"), al_sym("w"), al_sym("c3f")),
                    sexp(al_sym("+"), al_sym("w"), al_sym("c25"))
                  ),
                  al_sym("m80")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("has_up"), int64_t{1}),
                sexp(al_sym("break"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("e8"), al_sym("i64"), sexp(al_sym("+"), al_sym("si"), int64_t{8})),
                sexp(al_sym("j"), al_sym("i64"), al_sym("si"))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), al_sym("e8")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("c"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("j"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("c"), int64_t{65}), int64_t{26}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("has_up"), int64_t{1}),
                      sexp(al_sym("break"))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("has_up"), int64_t{0}),
                sexp(al_sym("break"))
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{8}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("has_up"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("si"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("si"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("c"), int64_t{65}), int64_t{26}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("has_up"), int64_t{1}),
                sexp(al_sym("break"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("has_up"), int64_t{0}),
        sexp(al_sym("ret"), al_sym("s"))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("out"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_str_alloc_any", al_sym("slen"))
        ),
        sexp(
          al_sym("oo"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("os"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
            int64_t{16}
          )
        ),
        sexp(al_sym("m80"), al_sym("i64"), int64_t{-9187201950435737472LL}),
        sexp(al_sym("c3f"), al_sym("i64"), int64_t{4557430888798830399LL}),
        sexp(al_sym("c25"), al_sym("i64"), int64_t{2676586395008836901LL}),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("slen")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), al_sym("i"))),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), al_sym("m80")), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("up"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("+"), al_sym("w"), al_sym("c3f")),
                      sexp(al_sym("+"), al_sym("w"), al_sym("c25"))
                    ),
                    al_sym("m80")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), al_sym("i"))),
                int64_t{0},
                sexp(al_sym("or"), al_sym("w"), sexp(al_sym("shr"), al_sym("up"), int64_t{2}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("e8"), al_sym("i64"), sexp(al_sym("+"), al_sym("i"), int64_t{8})),
                sexp(al_sym("j"), al_sym("i64"), al_sym("i"))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), al_sym("e8")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("c"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("os")), al_sym("j"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("c"), int64_t{65}), int64_t{26}),
                    sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{32}))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("oo")),
                    al_sym("j"),
                    sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("os")), al_sym("i"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("c"), int64_t{65}), int64_t{26}),
            sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{32}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("oo")),
            al_sym("i"),
            sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      ),
      sexp(al_sym("ret"), al_sym("out"))
    )
  )), sexp(
    al_sym("routine"),
    "rt_b_string_downcase",
    sexp(sexp(al_sym("s"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_err_not_str_val")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_string_downcase_slow", al_sym("s"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("slen"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}))
            ),
            sexp(al_sym("w"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("slen"), int64_t{8}),
            sexp(
              al_sym("set!"),
              al_sym("w"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                sexp(
                  al_sym("shr"),
                  int64_t{-1},
                  sexp(al_sym("shl"), sexp(al_sym("-"), int64_t{8}, al_sym("slen")), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("si"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{8}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("u<"), al_sym("si"), al_sym("lim")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("cw"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("si"))
                    ),
                    sexp(
                      al_sym("lo"),
                      al_sym("i64"),
                      sexp(al_sym("and"), al_sym("cw"), int64_t{9187201950435737471LL})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("+"), al_sym("lo"), int64_t{4557430888798830399LL}),
                            sexp(al_sym("+"), al_sym("lo"), int64_t{2676586395008836901LL})
                          ),
                          sexp(al_sym("xor"), al_sym("cw"), int64_t{-1})
                        ),
                        int64_t{-9187201950435737472LL}
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("tailcall"), "rt_string_downcase_slow", al_sym("s"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{8}))
              ),
              sexp(
                al_sym("set!"),
                al_sym("w"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("lim"))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(al_sym("and"), al_sym("w"), int64_t{9187201950435737471LL})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("+"), al_sym("lo"), int64_t{4557430888798830399LL}),
                      sexp(al_sym("+"), al_sym("lo"), int64_t{2676586395008836901LL})
                    ),
                    sexp(al_sym("xor"), al_sym("w"), int64_t{-1})
                  ),
                  int64_t{-9187201950435737472LL}
                ),
                int64_t{0}
              ),
              sexp(al_sym("tailcall"), "rt_string_downcase_slow", al_sym("s"))
            )
          ),
          sexp(al_sym("ret"), al_sym("s"))
        )
      )
    )
  ));
}

/// Core string and symbol routines rt_b_string_ref through rt_b_str (part 8 of 9 of xa-air-rt-core-str-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_str_part_8() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_b_string_ref",
    sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
        sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_str"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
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
            al_sym("slen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
              int64_t{8}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("i"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("slen")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("i"), int64_t{0}),
            sexp(al_sym(">="), al_sym("i"), al_sym("slen"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{1})),
            sexp(
              al_sym("os"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
            ),
            sexp(
              al_sym("oo"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
            ),
            sexp(
              al_sym("b"),
              al_sym("i8"),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
                al_sym("i")
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
            int64_t{0},
            al_sym("b")
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_b_char_code",
    sexp(sexp(al_sym("s"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_err_not_str_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{6})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("slen"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("b"),
              al_sym("i8"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(al_sym("shl"), sexp(al_sym("zext"), al_sym("i64"), al_sym("b")), int64_t{3})
            )
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_b_symbol_to_string",
    sexp(sexp(al_sym("sym"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sym")))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("and"), sexp(al_sym("-"), al_sym("w"), int64_t{3}), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{5})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("w"), int64_t{7}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_nil"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("w"), sexp(al_sym("val->i64"), sexp(al_sym("true")))),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_t"))
      ),
      sexp(al_sym("tailcall"), "rt_err_type_val")
    )
  ), sexp(al_sym("routine"), "rt_b_string_to_symbol", sexp(sexp(al_sym("s"), al_sym("val"))), al_sym("->"), sexp(al_sym("val")), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_str"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
        sexp(
          al_sym("slen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("slen"), int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c0"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("c0"), int64_t{116}),
              sexp(al_sym("=="), al_sym("c0"), int64_t{84})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("tv"), al_sym("i64"), sexp(al_sym("val->i64"), sexp(al_sym("true"))))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("tv"), int64_t{7}),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("tv")))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("h"), al_sym("i64"), int64_t{-3750763034362895579LL}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
                    al_sym("i")
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("c"), int64_t{65}),
                sexp(al_sym("<="), al_sym("c"), int64_t{90})
              ),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{32}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("h"), al_sym("c")),
                int64_t{1099511628211LL}
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("weak-sym-head")))),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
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
                al_sym("h")
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("nv"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                  ),
                  sexp(
                    al_sym("no"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nv")), int64_t{2})
                  ),
                  sexp(
                    al_sym("nl"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("no")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("nl"), al_sym("slen")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("eq_p"), al_sym("i64"), int64_t{1}),
                      sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), al_sym("slen")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("c1"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})), al_sym("k"))
                            )
                          ),
                          sexp(
                            al_sym("c2"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("no"), int64_t{16})), al_sym("k"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym(">="), al_sym("c1"), int64_t{65}),
                            sexp(al_sym("<="), al_sym("c1"), int64_t{90})
                          ),
                          sexp(al_sym("set!"), al_sym("c1"), sexp(al_sym("+"), al_sym("c1"), int64_t{32}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("c1"), al_sym("c2")),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("eq_p"), int64_t{0}),
                            sexp(al_sym("break"))
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("eq_p"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{3}))
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{24}
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("nm"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_string_downcase", al_sym("s"))
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{32})),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
            sexp(al_sym("head"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("weak-sym-head")))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8216}),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("nm")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("h")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, al_sym("head")),
          sexp(al_sym("tc-store"), al_sym("weak-sym-head"), al_sym("p")),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{3}))
          )
        )
      )
    )
  )), sexp(
    al_sym("routine"),
    "rt_intern_buf",
    sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("s"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n")))),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("n"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("os"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
            sexp(al_sym("i64->ptr"), al_sym("buf")),
            al_sym("n")
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_b_string_to_symbol", al_sym("s"))
    )
  ), sexp(
    al_sym("routine"),
    "rt_b_sym",
    sexp(sexp(al_sym("x"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("tg"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{7})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
        sexp(al_sym("ret"), al_sym("x"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_b_string_to_symbol", al_sym("x"))
      ),
      sexp(al_sym("call-void"), "rt_err_user"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("routine"),
    "rt_b_str",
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
        sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
        sexp(al_sym("ret"), al_sym("x"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
        sexp(al_sym("tailcall"), "rt_b_number_to_string", al_sym("x"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
          sexp(al_sym("=="), al_sym("w"), int64_t{7})
        ),
        sexp(al_sym("tailcall"), "rt_b_symbol_to_string", al_sym("x"))
      ),
      sexp(al_sym("tailcall"), "rt_b_format_sexp", al_sym("x"))
    )
  ));
}

/// Core string and symbol routines rt_b_number_to_string through rt_b_int (part 9 of 9 of xa-air-rt-core-str-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_str_part_9() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_number_to_string",
      sexp(sexp(al_sym("n"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3})),
            sexp(
              al_sym("neg"),
              al_sym("i64"),
              sexp(al_sym("if"), sexp(al_sym("<"), al_sym("x"), int64_t{0}), int64_t{1}, int64_t{0})
            ),
            sexp(
              al_sym("u"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("x"), int64_t{0}),
                sexp(al_sym("-"), int64_t{0}, al_sym("x")),
                al_sym("x")
              )
            ),
            sexp(al_sym("tmp"), al_sym("i64"), al_sym("u")),
            sexp(al_sym("nd"), al_sym("i64"), int64_t{1})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u>="), al_sym("tmp"), int64_t{10}),
            sexp(al_sym("set!"), al_sym("nd"), sexp(al_sym("+"), al_sym("nd"), int64_t{1})),
            sexp(al_sym("set!"), al_sym("tmp"), sexp(al_sym("udiv"), al_sym("tmp"), int64_t{10}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tot"), al_sym("i64"), sexp(al_sym("+"), al_sym("nd"), al_sym("neg"))),
              sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("tot"))),
              sexp(
                al_sym("oo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
              ),
              sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("-"), al_sym("tot"), int64_t{1}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u>="), al_sym("u"), int64_t{10}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("urem"), al_sym("u"), int64_t{10}), int64_t{48})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                  al_sym("idx"),
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("d"))
                ),
                sexp(al_sym("set!"), al_sym("u"), sexp(al_sym("udiv"), al_sym("u"), int64_t{10})),
                sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("-"), al_sym("idx"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
              al_sym("idx"),
              sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), al_sym("u"), int64_t{48}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_string_to_number",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("sign"), al_sym("i64"), int64_t{1})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
                      al_sym("i")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{32}),
                  sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                  sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                  sexp(al_sym("=="), al_sym("c"), int64_t{13})
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(al_sym("break"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
                      al_sym("i")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("c"), int64_t{45}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("sign"), int64_t{-1}),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{43}),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("acc"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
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
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
                          al_sym("i")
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
                    sexp(al_sym("<"), al_sym("d"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("d"), int64_t{9})
                  ),
                  sexp(al_sym("break"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("acc"), int64_t{10}), al_sym("d"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(al_sym("shl"), sexp(al_sym("*"), al_sym("acc"), al_sym("sign")), int64_t{3})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_int",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tg"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{7})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("x"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_b_string_to_number", al_sym("x"))
        ),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  );
}

/// Returns M4a core string allocation, indexing, concatenation, downcasing, symbol interning, and number/string conversions.
[[nodiscard]] AlVal xa_air_rt_core_str_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_core_str_part_9();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_core_str_part_8(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_core_str_part_7(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_core_str_part_6(), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(xa_air_rt_core_str_part_5(), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_append_fast(xa_air_rt_core_str_part_4(), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_append_fast(xa_air_rt_core_str_part_3(), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_append_fast(xa_air_rt_core_str_part_2(), _x_th_7);
  return xa_append_fast(xa_air_rt_core_str_part_1(), _x_th_8);
}

/// Core vector, formatting and printing routines rt_vec_slow through rt_vec_ref_raw (part 1 of 5 of xa-air-rt-core-vec-io-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_vec_io_part_1() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_vec_slow",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("argc"), int64_t{33554432}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_prim_oob"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("argc"), int64_t{3}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("argc")),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("argc"), int64_t{0}),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
            sexp(al_sym("i64->ptr"), al_sym("av")),
            sexp(al_sym("shl"), al_sym("argc"), int64_t{3})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_vec",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("argc"), int64_t{33554432}),
        sexp(al_sym("tailcall"), "rt_vec_slow", al_sym("argc"), al_sym("argv"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("argc"), int64_t{3})),
          sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("+"), int64_t{16}, al_sym("bytes"))),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(al_sym("tailcall"), "rt_vec_slow", al_sym("argc"), al_sym("argv"))
        ),
        sexp(al_sym("hp-set"), al_sym("nxt")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("argc")),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("bytes"), int64_t{32}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("pp"), int64_t{16})),
                sexp(al_sym("sp"), al_sym("ptr"), al_sym("argv")),
                sexp(al_sym("end32"), al_sym("i64"), sexp(al_sym("-"), al_sym("nxt"), int64_t{32}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("u<"), sexp(al_sym("ptr->i64"), al_sym("dp")), al_sym("end32")),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("dp"),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("dp"),
                  int64_t{8},
                  sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("dp"),
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{16})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("dp"),
                  int64_t{24},
                  sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{24})
                ),
                sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{32}))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ts"),
                    al_sym("ptr"),
                    sexp(al_sym("ptr+"), al_sym("argv"), sexp(al_sym("-"), al_sym("bytes"), int64_t{32}))
                  ),
                  sexp(al_sym("td"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("end32")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("td"),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("val"), al_sym("ts"), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("td"),
                  int64_t{8},
                  sexp(al_sym("load"), al_sym("val"), al_sym("ts"), int64_t{8})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("td"),
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("val"), al_sym("ts"), int64_t{16})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("td"),
                  int64_t{24},
                  sexp(al_sym("load"), al_sym("val"), al_sym("ts"), int64_t{24})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("bytes"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("pp"),
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("val"), al_sym("argv"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("bytes"), int64_t{16}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("val"),
                      al_sym("pp"),
                      int64_t{24},
                      sexp(al_sym("load"), al_sym("val"), al_sym("argv"), int64_t{8})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("bytes"), int64_t{24}),
                      sexp(
                        al_sym("store"),
                        al_sym("val"),
                        al_sym("pp"),
                        int64_t{32},
                        sexp(al_sym("load"), al_sym("val"), al_sym("argv"), int64_t{16})
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_vec_len",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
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
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                int64_t{0}
              )
            ),
            sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{152})
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("sub"), int64_t{104}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{8}
                ),
                int64_t{3}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_f64_box",
      sexp(sexp(al_sym("x"), al_sym("f64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(
            al_sym("progn"),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{4312}),
              sexp(al_sym("store"), al_sym("f64"), al_sym("pp"), int64_t{8}, al_sym("x")),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_f64_box_slow", al_sym("x"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_f64_box_slow",
      sexp(sexp(al_sym("x"), al_sym("f64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bits"), al_sym("i64"), sexp(al_sym("f64->bits"), al_sym("x"))),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16})),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{4312}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("bits")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_vec_ref",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_err_expects",
              sexp(al_sym("data"), "rt_d_ef_vref"),
              al_sym("wv")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
            sexp(al_sym("tailcall"), "rt_vec_ref_raw", al_sym("v"), al_sym("idx"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
            sexp(al_sym("tailcall"), "rt_vec_ref_raw", al_sym("v"), al_sym("idx"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("sub"), int64_t{104}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_err_expects",
                sexp(al_sym("data"), "rt_d_ef_vref"),
                al_sym("wv")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                  int64_t{8}
                )
              ),
              sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("i"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                sexp(al_sym(">="), al_sym("i"), al_sym("n"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("loadx"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                al_sym("i"),
                int64_t{8},
                int64_t{16}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_vec_ref_raw",
      sexp(
        sexp(al_sym("col"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("is_i64"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("oc"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("col")), int64_t{5})
          ),
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oc")), int64_t{0})
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8}),
              int64_t{3}
            )
          ),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx"))),
          sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("i"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("i"), int64_t{0}),
            sexp(al_sym(">="), al_sym("i"), al_sym("n"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("i"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("oc")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("is_i64"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_i64_to_val",
            sexp(
              al_sym("loadx"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("oc")),
              al_sym("i"),
              int64_t{8},
              int64_t{8}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_f64_box",
            sexp(
              al_sym("loadx"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("oc")),
              al_sym("i"),
              int64_t{8},
              int64_t{8}
            )
          )
        )
      )
    )
  );
}

/// Core vector, formatting and printing routines rt_try_unbox_i64 through rt_b_at (part 2 of 5 of xa-air-rt-core-vec-io-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_vec_io_part_2() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_try_unbox_i64",
    sexp(sexp(al_sym("x"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("i64"), al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
        sexp(al_sym("tag"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tag"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("tag"), int64_t{6}),
        sexp(al_sym("ret"), int64_t{0}, int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{6}))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{16})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("n"), int64_t{2}),
          sexp(al_sym("ret"), int64_t{0}, int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("mag"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{24})
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{2}),
            sexp(
              al_sym("set!"),
              al_sym("mag"),
              sexp(
                al_sym("or"),
                al_sym("mag"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{28})
                  ),
                  int64_t{32}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("<"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{8}),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("mag"), int64_t{-9223372036854775807LL-1}),
                sexp(al_sym("ret"), int64_t{0}, int64_t{0})
              ),
              sexp(al_sym("ret"), sexp(al_sym("-"), int64_t{0}, al_sym("mag")), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("mag"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0}, int64_t{0})
          ),
          sexp(al_sym("ret"), al_sym("mag"), int64_t{1})
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_vec_set_raw",
    sexp(
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("idx"), al_sym("val")),
      sexp(al_sym("replacement"), al_sym("val")),
      sexp(al_sym("sub"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("totb"),
          al_sym("i64"),
          sexp(
            al_sym("shr"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
              ),
              int64_t{0}
            ),
            int64_t{8}
          )
        ),
        sexp(
          al_sym("n"),
          al_sym("i64"),
          sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("totb"), int64_t{8}), int64_t{3})
        ),
        sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx"))),
        sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
        sexp(al_sym("raw_bits"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("raw_ok"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_prim_oob"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("i"), int64_t{0}),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("i"), int64_t{0}),
          sexp(al_sym(">="), al_sym("i"), al_sym("n"))
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_prim_oob"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("i"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("bits"), al_sym("i64")), sexp(al_sym("ok"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_try_unbox_i64", al_sym("replacement")),
            sexp(al_sym("set!"), al_sym("raw_bits"), al_sym("bits")),
            sexp(al_sym("set!"), al_sym("raw_ok"), al_sym("ok"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("replacement")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("p"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0}),
                      int64_t{248}
                    ),
                    int64_t{216}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("raw_bits"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{8})
                    ),
                    sexp(al_sym("set!"), al_sym("raw_ok"), int64_t{1})
                  )
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("raw_ok"), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(
              al_sym("src"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
              )
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            al_sym("src"),
            al_sym("totb")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), al_sym("sub"))
          ),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            al_sym("i"),
            int64_t{8},
            int64_t{8},
            al_sym("raw_bits")
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rev"), al_sym("val"), sexp(nullptr)),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("j"), al_sym("i")),
                  al_sym("replacement"),
                  sexp(
                    al_sym("call"),
                    "rt_vec_ref_raw",
                    al_sym("v"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("j"), int64_t{3})),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("rev"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("el"), al_sym("rev"))
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("size"),
              al_sym("i64"),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{8}))
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("size"))),
            sexp(al_sym("cur"), al_sym("val"), al_sym("rev")),
            sexp(al_sym("j2"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("size"), int64_t{8}), int64_t{104})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{8},
            al_sym("n")
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">="), al_sym("j2"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                al_sym("j2"),
                int64_t{8},
                int64_t{16},
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{8})
              ),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{16})
              )
            ),
            sexp(al_sym("set!"), al_sym("j2"), sexp(al_sym("-"), al_sym("j2"), int64_t{1}))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_b_vec_set",
    sexp(
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("idx"), al_sym("val")),
      sexp(al_sym("val_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
        sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_err_expects",
            sexp(al_sym("data"), "rt_d_ef_vset"),
            al_sym("wv")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sub"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                int64_t{0}
              ),
              int64_t{248}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{152})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_vec_set_raw",
            al_sym("v"),
            al_sym("idx"),
            al_sym("val_v"),
            al_sym("sub")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("sub"), int64_t{104}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_err_expects",
              sexp(al_sym("data"), "rt_d_ef_vset"),
              al_sym("wv")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_prim_oob"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
              int64_t{8}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("i"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("i"), int64_t{0}),
            sexp(al_sym(">="), al_sym("i"), al_sym("n"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{8}))
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(
              al_sym("ov"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            sexp(al_sym("i64->ptr"), al_sym("ov")),
            al_sym("totb")
          ),
          sexp(
            al_sym("storex"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            al_sym("i"),
            int64_t{8},
            int64_t{16},
            al_sym("val_v")
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_b_len",
    sexp(sexp(al_sym("v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
        sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("w"), int64_t{7}),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_b_string_length", al_sym("v"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
        sexp(al_sym("tailcall"), "rt_b_length", al_sym("v"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{152})
            ),
            sexp(al_sym("tailcall"), "rt_b_vec_len", al_sym("v"))
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_err_len_type", al_sym("v")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("routine"),
    "rt_b_at",
    sexp(sexp(al_sym("col"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("col"))),
        sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_b_char_code_at", al_sym("col"), al_sym("idx"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
          sexp(al_sym("=="), al_sym("w"), int64_t{7})
        ),
        sexp(al_sym("tailcall"), "rt_b_nth", al_sym("idx"), al_sym("col"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{152})
            ),
            sexp(al_sym("tailcall"), "rt_b_vec_ref", al_sym("col"), al_sym("idx"))
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_err_user"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ));
}

/// Core vector, formatting and printing routines rt_b_put through rt_b_print_err (part 3 of 5 of xa-air-rt-core-vec-io-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_vec_io_part_3() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_put",
      sexp(
        sexp(al_sym("col"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("col"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sub"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{152})
              ),
              sexp(al_sym("tailcall"), "rt_b_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_err_not_vec"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_quote_str",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("os0"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os0")), int64_t{8})
          ),
          sexp(al_sym("extra"), al_sym("i64"), int64_t{2}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os0"), int64_t{16})),
                    al_sym("i")
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("c"), int64_t{34}),
                sexp(al_sym("=="), al_sym("c"), int64_t{92})
              ),
              sexp(al_sym("set!"), al_sym("extra"), sexp(al_sym("+"), al_sym("extra"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_str_alloc", sexp(al_sym("+"), al_sym("slen"), al_sym("extra")))
            ),
            sexp(
              al_sym("oo"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
            ),
            sexp(
              al_sym("os"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
            ),
            sexp(al_sym("wp"), al_sym("i64"), int64_t{1}),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{34})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
                      al_sym("j")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{34}),
                  sexp(al_sym("=="), al_sym("c"), int64_t{92})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                    al_sym("wp"),
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{92})
                  ),
                  sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                al_sym("wp"),
                sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
              ),
              sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{1})),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
            al_sym("wp"),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{34})
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_format_sexp",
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
          sexp(al_sym("=="), al_sym("w"), int64_t{7}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_nil"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("w"), sexp(al_sym("val->i64"), sexp(al_sym("true")))),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_t"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_b_number_to_string", al_sym("x"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_quote_str", al_sym("x"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
          sexp(al_sym("tailcall"), "rt_b_symbol_to_string", al_sym("x"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{4}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_clo_str"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_big_str"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("hd"), al_sym("val"), sexp(al_sym("call"), "rt_b_car", al_sym("x"))),
              sexp(
                al_sym("hs"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_format_sexp", al_sym("hd"))
              ),
              sexp(
                al_sym("acc"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_str_append2",
                  sexp(al_sym("data"), "rt_d_lparen"),
                  al_sym("hs")
                )
              ),
              sexp(al_sym("cur"), al_sym("val"), sexp(al_sym("call"), "rt_b_cdr", al_sym("x")))
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
                int64_t{1}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("eh"), al_sym("val"), sexp(al_sym("call"), "rt_b_car", al_sym("cur"))),
                  sexp(
                    al_sym("es"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_format_sexp", al_sym("eh"))
                  ),
                  sexp(
                    al_sym("sp"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_str_append2", al_sym("acc"), sexp(al_sym("data"), "rt_d_sp"))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(al_sym("call"), "rt_str_append2", al_sym("sp"), al_sym("es"))
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("call"), "rt_b_cdr", al_sym("cur")))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ds"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_str_append2", al_sym("acc"), sexp(al_sym("data"), "rt_d_dot"))
                  ),
                  sexp(
                    al_sym("ts"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_format_sexp", al_sym("cur"))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(al_sym("call"), "rt_str_append2", al_sym("ds"), al_sym("ts"))
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_str_append2",
              al_sym("acc"),
              sexp(al_sym("data"), "rt_d_rparen")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sub"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
              sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_f64_str"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                      int64_t{8}
                    )
                  ),
                  sexp(al_sym("acc"), al_sym("val"), sexp(al_sym("data"), "rt_d_vec_open")),
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("i"), int64_t{0}),
                    sexp(
                      al_sym("set!"),
                      al_sym("acc"),
                      sexp(al_sym("call"), "rt_str_append2", al_sym("acc"), sexp(al_sym("data"), "rt_d_sp"))
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("el"),
                        al_sym("val"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{5})
                          ),
                          al_sym("i"),
                          int64_t{8},
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("es"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_b_format_sexp", al_sym("el"))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("acc"),
                      sexp(al_sym("call"), "rt_str_append2", al_sym("acc"), al_sym("es"))
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_str_append2",
                  al_sym("acc"),
                  sexp(al_sym("data"), "rt_d_rparen")
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_obj_str"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_print_fd",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("argc"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
          sexp(al_sym("last"), al_sym("val"), sexp(nullptr)),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{1}),
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_sb_cap_err")
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("i"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_write_cstr",
              al_sym("fd"),
              sexp(al_sym("data"), "rt_d_sp")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("arg"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("av")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("last"), al_sym("arg")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("arg")), int64_t{7}),
                int64_t{2}
              ),
              sexp(al_sym("call-void"), "rt_write_cstr", al_sym("fd"), al_sym("arg")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("s"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_format_sexp", al_sym("arg"))
                  )
                ),
                sexp(al_sym("call-void"), "rt_write_cstr", al_sym("fd"), al_sym("s"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_write_cstr",
          al_sym("fd"),
          sexp(al_sym("data"), "rt_d_nl")
        ),
        sexp(al_sym("ret"), al_sym("last"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_print",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("tailcall"), "rt_print_fd", int64_t{1}, al_sym("argc"), al_sym("argv"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_print_err",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("tailcall"), "rt_print_fd", int64_t{2}, al_sym("argc"), al_sym("argv"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_print_str",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{1}),
            int64_t{0}
          )
        ),
        sexp(al_sym("call-void"), "rt_sb_cap_err")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{7}),
          int64_t{2}
        ),
        sexp(al_sym("call-void"), "rt_err_type")
      ),
      sexp(al_sym("call-void"), "rt_write_cstr", int64_t{1}, al_sym("s")),
      sexp(al_sym("call-void"), "rt_write_cstr", int64_t{1}, sexp(al_sym("data"), "rt_d_nl")),
      sexp(al_sym("ret"), al_sym("s"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_print_err_str",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{1}),
            int64_t{0}
          )
        ),
        sexp(al_sym("call-void"), "rt_sb_cap_err")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{7}),
          int64_t{2}
        ),
        sexp(al_sym("call-void"), "rt_err_type")
      ),
      sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("s")),
      sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_nl")),
      sexp(al_sym("ret"), al_sym("s"))
    )
  );
}

/// Core vector, formatting and printing routines rt_b_error through rt_prof_write_u00xx (part 4 of 5 of xa-air-rt-core-vec-io-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_vec_io_part_4() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_error",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_restore_heap_regs"),
        sexp(
          al_sym("call-void"),
          "rt_write_cstr",
          int64_t{2},
          sexp(al_sym("data"), "rt_d_err_pfx")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("argc"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_write_cstr",
            int64_t{2},
            sexp(al_sym("data"), "rt_d_msg_error")
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("i"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_sp"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("arg"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("av")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("arg")), int64_t{7}),
                int64_t{2}
              ),
              sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("arg")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("s"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_format_sexp", al_sym("arg"))
                  )
                ),
                sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("s"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_nl")),
        sexp(al_sym("call-void"), "rt_print_backtrace"),
        sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_time_ns",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{0}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{8}, int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("_rc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("clock_gettime"),
                int64_t{1},
                sexp(al_sym("ptr->i64"), al_sym("ts"))
              )
            ),
            sexp(
              al_sym("sec"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{0})
            ),
            sexp(
              al_sym("nsec"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{8})
            ),
            sexp(
              al_sym("tot"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("*"), al_sym("sec"), int64_t{1000000000}), al_sym("nsec"))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("tot"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_wall_seconds",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{0}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{8}, int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("clock_gettime"),
                int64_t{0},
                sexp(al_sym("ptr->i64"), al_sym("ts"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sec"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{0})
              )
            ),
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
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_prof_write_u64",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("v"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{24})),
          sexp(al_sym("pos"), al_sym("i64"), int64_t{24}),
          sexp(al_sym("u"), al_sym("i64"), al_sym("v"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("u"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("pos"), int64_t{23}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("buf"),
              int64_t{23},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{48})
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("u"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("-"), al_sym("pos"), int64_t{1})),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("buf"),
              al_sym("pos"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(al_sym("+"), sexp(al_sym("urem"), al_sym("u"), int64_t{10}), int64_t{48})
              )
            ),
            sexp(al_sym("set!"), al_sym("u"), sexp(al_sym("udiv"), al_sym("u"), int64_t{10}))
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_write_all",
          al_sym("fd"),
          sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("buf")), al_sym("pos")),
          sexp(al_sym("-"), int64_t{24}, al_sym("pos"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_prof_write_cstr_raw",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("cstr"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("cstr"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cstr"))),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("n"))
            ),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_write_all", al_sym("fd"), al_sym("cstr"), al_sym("n"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_prof_utf8_len",
      sexp(
        sexp(al_sym("p"), al_sym("ptr")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">="), al_sym("b"), int64_t{194}),
          sexp(al_sym("<="), al_sym("b"), int64_t{223})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("b1"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("p"),
                  sexp(al_sym("+"), al_sym("i"), int64_t{1})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("b1"), int64_t{128}),
              sexp(al_sym("<="), al_sym("b1"), int64_t{191})
            ),
            sexp(al_sym("ret"), int64_t{2}),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">="), al_sym("b"), int64_t{224}),
          sexp(al_sym("<="), al_sym("b"), int64_t{239})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("b1"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("p"),
                  sexp(al_sym("+"), al_sym("i"), int64_t{1})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("b1"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b2"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("i"), int64_t{2})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("b2"), int64_t{128}),
                sexp(al_sym(">"), al_sym("b2"), int64_t{191})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("b"), int64_t{224}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("b1"), int64_t{160}),
                  sexp(al_sym("<="), al_sym("b1"), int64_t{191})
                ),
                sexp(al_sym("ret"), int64_t{3}),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("b"), int64_t{237}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("b1"), int64_t{128}),
                    sexp(al_sym("<="), al_sym("b1"), int64_t{159})
                  ),
                  sexp(al_sym("ret"), int64_t{3}),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("b1"), int64_t{128}),
                    sexp(al_sym("<="), al_sym("b1"), int64_t{191})
                  ),
                  sexp(al_sym("ret"), int64_t{3}),
                  sexp(al_sym("ret"), int64_t{0})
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
          sexp(al_sym(">="), al_sym("b"), int64_t{240}),
          sexp(al_sym("<="), al_sym("b"), int64_t{244})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("b1"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("p"),
                  sexp(al_sym("+"), al_sym("i"), int64_t{1})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("b1"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b2"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("i"), int64_t{2})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("b2"), int64_t{128}),
                sexp(al_sym(">"), al_sym("b2"), int64_t{191})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("b3"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      al_sym("p"),
                      sexp(al_sym("+"), al_sym("i"), int64_t{3})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("b3"), int64_t{128}),
                  sexp(al_sym(">"), al_sym("b3"), int64_t{191})
                ),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("b"), int64_t{240}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("b1"), int64_t{144}),
                    sexp(al_sym("<="), al_sym("b1"), int64_t{191})
                  ),
                  sexp(al_sym("ret"), int64_t{4}),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("b"), int64_t{244}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("b1"), int64_t{128}),
                      sexp(al_sym("<="), al_sym("b1"), int64_t{143})
                    ),
                    sexp(al_sym("ret"), int64_t{4}),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("b1"), int64_t{128}),
                      sexp(al_sym("<="), al_sym("b1"), int64_t{191})
                    ),
                    sexp(al_sym("ret"), int64_t{4}),
                    sexp(al_sym("ret"), int64_t{0})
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
      "rt_prof_write_u00xx",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("b"), int64_t{4}), int64_t{15})
          ),
          sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("and"), al_sym("b"), int64_t{15})),
          sexp(
            al_sym("hc"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("hi"), int64_t{10}),
              sexp(al_sym("+"), al_sym("hi"), int64_t{48}),
              sexp(al_sym("+"), al_sym("hi"), int64_t{87})
            )
          ),
          sexp(
            al_sym("lc"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("lo"), int64_t{10}),
              sexp(al_sym("+"), al_sym("lo"), int64_t{48}),
              sexp(al_sym("+"), al_sym("lo"), int64_t{87})
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("buf"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{92})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("buf"),
          int64_t{1},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{117})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("buf"),
          int64_t{2},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{48})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("buf"),
          int64_t{3},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{48})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("buf"),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("hc"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("buf"),
          int64_t{5},
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("lc"))
        ),
        sexp(
          al_sym("call-void"),
          "rt_write_all",
          al_sym("fd"),
          sexp(al_sym("ptr->i64"), al_sym("buf")),
          int64_t{6}
        )
      )
    )
  );
}

/// Core vector, formatting and printing routines rt_prof_write_json_cstr through rt_cli_env_telemetry (part 5 of 5 of xa-air-rt-core-vec-io-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_vec_io_part_5() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_prof_write_json_cstr",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("cstr"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("cstr"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cstr"))),
          sexp(al_sym("start"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("i"))
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("b"), int64_t{0}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("b"), int64_t{128}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("k"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_prof_utf8_len", al_sym("p"), al_sym("i"), al_sym("b"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("k"))),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("i"), al_sym("start")),
                      sexp(
                        al_sym("call-void"),
                        "rt_write_all",
                        al_sym("fd"),
                        sexp(al_sym("+"), al_sym("cstr"), al_sym("start")),
                        sexp(al_sym("-"), al_sym("i"), al_sym("start"))
                      )
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_write_cstr",
                      al_sym("fd"),
                      sexp(al_sym("data"), "rt_d_profj_ufffd")
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                    sexp(al_sym("set!"), al_sym("start"), al_sym("i"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("b"), int64_t{34}),
                  sexp(al_sym("=="), al_sym("b"), int64_t{92}),
                  sexp(al_sym("<"), al_sym("b"), int64_t{32}),
                  sexp(al_sym("=="), al_sym("b"), int64_t{127})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("i"), al_sym("start")),
                    sexp(
                      al_sym("call-void"),
                      "rt_write_all",
                      al_sym("fd"),
                      sexp(al_sym("+"), al_sym("cstr"), al_sym("start")),
                      sexp(al_sym("-"), al_sym("i"), al_sym("start"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("b"), int64_t{34}),
                    sexp(
                      al_sym("call-void"),
                      "rt_write_cstr",
                      al_sym("fd"),
                      sexp(al_sym("data"), "rt_d_profj_esc_q")
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("b"), int64_t{92}),
                      sexp(
                        al_sym("call-void"),
                        "rt_write_cstr",
                        al_sym("fd"),
                        sexp(al_sym("data"), "rt_d_profj_esc_bs")
                      ),
                      sexp(al_sym("call-void"), "rt_prof_write_u00xx", al_sym("fd"), al_sym("b"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                  sexp(al_sym("set!"), al_sym("start"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("i"), al_sym("start")),
          sexp(
            al_sym("call-void"),
            "rt_write_all",
            al_sym("fd"),
            sexp(al_sym("+"), al_sym("cstr"), al_sym("start")),
            sexp(al_sym("-"), al_sym("i"), al_sym("start"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_print_profile",
      sexp(sexp(al_sym("json_flag"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tab"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_prof_table")),
          sexp(al_sym("emitted"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("top"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("json_flag"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0}),
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_write_cstr",
              int64_t{2},
              sexp(al_sym("data"), "rt_d_prof_hdr")
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_write_cstr",
              int64_t{2},
              sexp(al_sym("data"), "rt_d_profj_hdr")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0}),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_write_cstr",
                  int64_t{2},
                  sexp(al_sym("data"), "rt_d_profj_end")
                ),
                sexp(al_sym("ret"))
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("top"), int64_t{25}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cur"), al_sym("i64"), al_sym("tab")),
              sexp(al_sym("best_p"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("best_cyc"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("calls"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                  ),
                  sexp(
                    al_sym("cyc"),
                    al_sym("i64"),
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
                    al_sym("and"),
                    sexp(al_sym("u>"), al_sym("calls"), int64_t{0}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("best_p"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("cyc"), al_sym("best_cyc"))
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("best_p"), al_sym("cur")),
                    sexp(al_sym("set!"), al_sym("best_cyc"), al_sym("cyc"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("best_p"), int64_t{0}),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nm"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("best_p")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("calls"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("best_p")),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("cyc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("best_p")),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("json_flag"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_write_cstr",
                    int64_t{2},
                    sexp(al_sym("data"), "rt_d_prof_at")
                  ),
                  sexp(al_sym("call-void"), "rt_prof_write_cstr_raw", int64_t{2}, al_sym("nm")),
                  sexp(
                    al_sym("call-void"),
                    "rt_write_cstr",
                    int64_t{2},
                    sexp(al_sym("data"), "rt_d_prof_calls")
                  ),
                  sexp(al_sym("call-void"), "rt_prof_write_u64", int64_t{2}, al_sym("calls")),
                  sexp(
                    al_sym("call-void"),
                    "rt_write_cstr",
                    int64_t{2},
                    sexp(al_sym("data"), "rt_d_prof_cyc")
                  ),
                  sexp(al_sym("call-void"), "rt_prof_write_u64", int64_t{2}, al_sym("cyc")),
                  sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_nl"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("emitted"), int64_t{0}),
                    sexp(
                      al_sym("call-void"),
                      "rt_write_cstr",
                      int64_t{2},
                      sexp(al_sym("data"), "rt_d_profj_comma")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("emitted"),
                    sexp(al_sym("+"), al_sym("emitted"), int64_t{1})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_write_cstr",
                    int64_t{2},
                    sexp(al_sym("data"), "rt_d_profj_fn")
                  ),
                  sexp(al_sym("call-void"), "rt_prof_write_json_cstr", int64_t{2}, al_sym("nm")),
                  sexp(
                    al_sym("call-void"),
                    "rt_write_cstr",
                    int64_t{2},
                    sexp(al_sym("data"), "rt_d_profj_calls")
                  ),
                  sexp(al_sym("call-void"), "rt_prof_write_u64", int64_t{2}, al_sym("calls")),
                  sexp(
                    al_sym("call-void"),
                    "rt_write_cstr",
                    int64_t{2},
                    sexp(al_sym("data"), "rt_d_profj_cyc")
                  ),
                  sexp(al_sym("call-void"), "rt_prof_write_u64", int64_t{2}, al_sym("cyc")),
                  sexp(
                    al_sym("call-void"),
                    "rt_write_cstr",
                    int64_t{2},
                    sexp(al_sym("data"), "rt_d_profj_rbrace")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("best_p")),
                int64_t{8},
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("top"), sexp(al_sym("+"), al_sym("top"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("json_flag"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_write_cstr",
            int64_t{2},
            sexp(al_sym("data"), "rt_d_profj_end")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_print_profile_empty",
      sexp(sexp(al_sym("json_flag"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("json_flag"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_write_cstr",
            int64_t{2},
            sexp(al_sym("data"), "rt_d_profj_hdr")
          ),
          sexp(
            al_sym("call-void"),
            "rt_write_cstr",
            int64_t{2},
            sexp(al_sym("data"), "rt_d_profj_end")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_env_prefix_eq1",
      sexp(
        sexp(al_sym("ent"), al_sym("i64")),
        sexp(al_sym("pfx_s"), al_sym("val")),
        sexp(al_sym("plen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ent"))),
          sexp(
            al_sym("pp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pfx_s")), int64_t{2}),
                int64_t{16}
              )
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("plen")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), al_sym("i"))
              ),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("pp"), al_sym("i"))
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), al_sym("plen"))
              ),
              int64_t{49}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("ep"),
                  sexp(al_sym("+"), al_sym("plen"), int64_t{1})
                )
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{1}),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_env_telemetry",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("envp"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_envp")),
              int64_t{0}
            )
          ),
          sexp(al_sym("flags"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("idx"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("envp"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ent"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("envp")),
                  al_sym("idx"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ent"), int64_t{0}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{0})
                ),
                int64_t{65}
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("call"),
                      "rt_cli_env_prefix_eq1",
                      al_sym("ent"),
                      sexp(al_sym("data"), "rt_d_env_gcstats"),
                      int64_t{15}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("set!"), al_sym("flags"), sexp(al_sym("or"), al_sym("flags"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("call"),
                      "rt_cli_env_prefix_eq1",
                      al_sym("ent"),
                      sexp(al_sym("data"), "rt_d_env_profjson"),
                      int64_t{19}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("set!"), al_sym("flags"), sexp(al_sym("or"), al_sym("flags"), int64_t{2}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("call"),
                      "rt_cli_env_prefix_eq1",
                      al_sym("ent"),
                      sexp(al_sym("data"), "rt_d_env_noavx2"),
                      int64_t{14}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("set!"), al_sym("flags"), sexp(al_sym("or"), al_sym("flags"), int64_t{4}))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), al_sym("flags"))
      )
    )
  );
}

/// Returns M4a core vector ops, f64 boxing, polymorphic len/at/put stubs, S-exp formatter, print, and error routines.
[[nodiscard]] AlVal xa_air_rt_core_vec_io_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_core_vec_io_part_5();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_core_vec_io_part_4(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_core_vec_io_part_3(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_core_vec_io_part_2(), _x_th_3);
  return xa_append_fast(xa_air_rt_core_vec_io_part_1(), _x_th_4);
}

