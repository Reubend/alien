// [Alien pure view (cpp) | 37 fns, 0 structs | 0 effectful]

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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}

/// Instantiate checked `bytes-*-at` string-load routines from `((name width body) ...)`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_at_rows(auto rows) {
  return xa_air_rt_sub_rows(
    sexp(
      al_sym("routine"),
      al_sym("__nm__"),
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("off"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("o"), int64_t{0}),
              sexp(al_sym(">"), al_sym("o"), sexp(al_sym("-"), al_sym("slen"), al_sym("__sz__")))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          al_sym("__body__")
        )
      )
    ),
    sexp(al_sym("__nm__"), al_sym("__sz__"), al_sym("__body__")),
    rows,
    nullptr
  );
}

/// Expand shared bytes/strbuf boilerplate shorthands across the Group E routine bundle.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_expand(auto forms) {
  const auto cpy_cnt = sexp(
    al_sym("if"),
    sexp(al_sym(">="), al_sym("count"), int64_t{16}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        al_sym("dst"),
        int64_t{0},
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("src"),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        al_sym("dst"),
        sexp(al_sym("-"), al_sym("count"), int64_t{16}),
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("src"),
          sexp(al_sym("-"), al_sym("count"), int64_t{16})
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), al_sym("count"), int64_t{8}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("dst"),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("src"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("dst"),
          sexp(al_sym("-"), al_sym("count"), int64_t{8}),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            al_sym("src"),
            sexp(al_sym("-"), al_sym("count"), int64_t{8})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("count"), int64_t{4}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("dst"),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i32"), al_sym("src"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("dst"),
            sexp(al_sym("-"), al_sym("count"), int64_t{4}),
            sexp(
              al_sym("load"),
              al_sym("i32"),
              al_sym("src"),
              sexp(al_sym("-"), al_sym("count"), int64_t{4})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("count"), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              al_sym("dst"),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i16"), al_sym("src"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("dst"),
              sexp(al_sym("-"), al_sym("count"), int64_t{1}),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                al_sym("src"),
                sexp(al_sym("-"), al_sym("count"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("dst"),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i8"), al_sym("src"), int64_t{0})
          )
        )
      )
    )
  );
  const auto fbip0 = xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("wb")))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{-5}),
            int64_t{248}
          ),
          int64_t{208}
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_strbuf_copy_span",
          al_sym("sb"),
          al_sym("s"),
          int64_t{0},
          al_sym("count"),
          int64_t{1}
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("count"), int64_t{0}),
        sexp(al_sym("ret"), al_sym("sb"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
            sexp(
              al_sym("u>="),
              sexp(al_sym("-"), al_sym("obj"), al_sym("ns")),
              sexp(al_sym("-"), sexp(al_sym("tc-load"), al_sym("nursery-end")), al_sym("ns"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("not"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-base")), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                ),
                sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-bump")))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_copy_span",
              al_sym("sb"),
              al_sym("s"),
              int64_t{0},
              al_sym("count"),
              int64_t{1}
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("n"), al_sym("count")), al_sym("cap")),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_strbuf_copy_span",
            al_sym("sb"),
            al_sym("s"),
            int64_t{0},
            al_sym("count"),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("count"), int64_t{32}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_strbuf_copy_long",
            al_sym("sb"),
            sexp(al_sym("+"), al_sym("ws"), int64_t{14}),
            sexp(al_sym("+"), al_sym("wb"), sexp(al_sym("+"), al_sym("n"), int64_t{19})),
            al_sym("count"),
            sexp(al_sym("+"), al_sym("n"), al_sym("count"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("src"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}))
            ),
            sexp(
              al_sym("dst"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), al_sym("n"), int64_t{19}))
            )
          ),
          al_sym("__cpy16_cnt__"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("p"),
            int64_t{3},
            sexp(al_sym("+"), al_sym("n"), al_sym("count"))
          ),
          sexp(al_sym("ret"), al_sym("sb"))
        )
      )
    ),
    al_list(al_cons(al_sym("__cpy16_cnt__"), cpy_cnt))
  );
  return xa_air_rt_pal_ffi_sub(
    forms,
    al_cons(al_cons(al_sym("__fbip_body0__"), fbip0), al_cons(al_cons(al_sym("__cpy16_cnt__"), cpy_cnt), sexp(
      sexp(
        al_sym("__cpy16_n__"),
        al_sym("if"),
        sexp(al_sym(">="), al_sym("n"), int64_t{16}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("dst"),
            int64_t{0},
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("src"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("dst"),
            sexp(al_sym("-"), al_sym("n"), int64_t{16}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("src"),
              sexp(al_sym("-"), al_sym("n"), int64_t{16})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("n"), int64_t{8}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dst"),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), al_sym("src"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dst"),
              sexp(al_sym("-"), al_sym("n"), int64_t{8}),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("src"),
                sexp(al_sym("-"), al_sym("n"), int64_t{8})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("n"), int64_t{4}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("dst"),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i32"), al_sym("src"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("dst"),
                sexp(al_sym("-"), al_sym("n"), int64_t{4}),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  al_sym("src"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{4})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("n"), int64_t{2}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  al_sym("dst"),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i16"), al_sym("src"), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("dst"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{1}),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    al_sym("src"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{1})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("dst"),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i8"), al_sym("src"), int64_t{0})
              )
            )
          )
        )
      ),
      sexp(
        al_sym("__lut4_eq__"),
        al_sym("while"),
        sexp(al_sym("<"), al_sym("pos"), al_sym("lim4")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c0"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c0"))
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c1"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("sp"),
                  sexp(al_sym("+"), al_sym("pos"), int64_t{1})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c1"))
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}), int64_t{3})
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c2"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("sp"),
                  sexp(al_sym("+"), al_sym("pos"), int64_t{2})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c2"))
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pos"), int64_t{2}), int64_t{3})
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c3"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("sp"),
                  sexp(al_sym("+"), al_sym("pos"), int64_t{3})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c3"))
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pos"), int64_t{3}), int64_t{3})
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{4}))
      ),
      sexp(
        al_sym("__swar_fb__"),
        al_sym("let*"),
        sexp(
          sexp(al_sym("pos"), al_sym("i64"), al_sym("start")),
          sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{8})),
          sexp(al_sym("ones"), al_sym("i64"), int64_t{72340172838076673LL}),
          sexp(al_sym("highs"), al_sym("i64"), int64_t{-9187201950435737472LL}),
          sexp(al_sym("pat"), al_sym("i64"), sexp(al_sym("*"), al_sym("target"), al_sym("ones")))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), al_sym("pos"), al_sym("lim")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("pos")),
                  al_sym("pat")
                )
              ),
              sexp(
                al_sym("hz"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("-"), al_sym("x"), al_sym("ones")),
                    sexp(al_sym("xor"), al_sym("x"), int64_t{-1})
                  ),
                  al_sym("highs")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("hz"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("+"),
                      al_sym("pos"),
                      sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("hz")), int64_t{3})
                    ),
                    int64_t{3}
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
              ),
              al_sym("target")
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
            )
          ),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
        ),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
      )
    )))
  );
}

/// Part 1 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_bytes_byte_slow` .. `rt_b_bytes_i64_at` (11 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_01() {
  return xa_air_rt_w1d_concat(
    al_list(
      sexp(
        sexp(
          al_sym("routine"),
          "rt_w1d_bytes_byte_slow",
          sexp(sexp(al_sym("x"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
                  sexp(al_sym("sar"), al_sym("w"), int64_t{3}),
                  sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("x"))
                )
              ),
              sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{255})),
              sexp(
                al_sym("tbl"),
                al_sym("i64"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_byte_strs"))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("i64->val"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("*"), al_sym("b"), int64_t{24})),
                  int64_t{2}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_bytes_byte",
          sexp(sexp(al_sym("x"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w1d_bytes_byte_slow", al_sym("x"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}), int64_t{255})
                ),
                sexp(
                  al_sym("tbl"),
                  al_sym("i64"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_byte_strs"))
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("i64->val"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("*"), al_sym("b"), int64_t{24})),
                    int64_t{2}
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_bytes_u32_slow",
          sexp(sexp(al_sym("x"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
                  sexp(al_sym("sar"), al_sym("w"), int64_t{3}),
                  sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("x"))
                )
              ),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{24})),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6160}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, int64_t{4}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{16},
              sexp(al_sym("and"), al_sym("v"), int64_t{4294967295LL})
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{2}))
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_bytes_u32",
          sexp(sexp(al_sym("x"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w1d_bytes_u32_slow", al_sym("x"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                  sexp(al_sym("u>"), al_sym("nxt"), al_sym("lim"))
                ),
                sexp(al_sym("tailcall"), "rt_w1d_bytes_u32_slow", al_sym("x"))
              ),
              sexp(al_sym("hp-set"), al_sym("nxt")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
                sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6160}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, int64_t{4}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("pp"),
                  int64_t{16},
                  sexp(al_sym("and"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}), int64_t{4294967295LL})
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_bytes_u64_slow",
          sexp(sexp(al_sym("x"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
                  sexp(al_sym("sar"), al_sym("w"), int64_t{3}),
                  sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("x"))
                )
              ),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{32})),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8208}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, int64_t{8}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("v")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{2}))
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_bytes_u64",
          sexp(sexp(al_sym("x"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w1d_bytes_u64_slow", al_sym("x"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{32}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                  sexp(al_sym("u>"), al_sym("nxt"), al_sym("lim"))
                ),
                sexp(al_sym("tailcall"), "rt_w1d_bytes_u64_slow", al_sym("x"))
              ),
              sexp(al_sym("hp-set"), al_sym("nxt")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
                sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8208}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, int64_t{8}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("pp"),
                  int64_t{16},
                  sexp(al_sym("sar"), al_sym("w"), int64_t{3})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, int64_t{0}),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_bytes_concat",
          sexp(sexp(al_sym("lst"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_string_join_sb",
              al_sym("lst"),
              sexp(al_sym("data"), "rt_d_empty")
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_join_nosep", al_sym("lst"))
        ),
        sexp(
          al_sym("routine"),
          "rt_b_bytes_find_non_ascii",
          sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("start"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
              sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
                ),
                sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
                sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
                sexp(al_sym("mask"), al_sym("i64"), int64_t{-9187201950435737472LL})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("pos"), al_sym("n"))
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("n")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("end"), al_sym("i64"), al_sym("n"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("n"), al_sym("pos")), int64_t{64}),
                        sexp(al_sym("set!"), al_sym("end"), sexp(al_sym("+"), al_sym("pos"), int64_t{64}))
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("p"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14})
                        )
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("end"), al_sym("pos")), int64_t{32}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("q"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("p"), al_sym("pos"))),
                          sexp(
                            al_sym("a"),
                            al_sym("i64"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{0}),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{8})
                            )
                          ),
                          sexp(
                            al_sym("b"),
                            al_sym("i64"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{16}),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{24})
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("a"), al_sym("b")), al_sym("mask")),
                            int64_t{0}
                          ),
                          sexp(al_sym("break"))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{32}))
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("end"), al_sym("pos")), int64_t{8}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("ptr+"), al_sym("p"), al_sym("pos")),
                              int64_t{0}
                            ),
                            al_sym("mask")
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("break"))
                      ),
                      sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{8}))
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("pos"), al_sym("end")),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("u>="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("pos"))
                          ),
                          int64_t{128}
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                    )
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
              )
            )
          )
        )
      ),
      xa_air_rt_w1d_bytes_at_rows(
        sexp(
          sexp(
            al_sym("routine"),
            "rt_b_bytes_u32_at",
            int64_t{4},
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("o"))),
                      int64_t{14}
                    )
                  ),
                  int64_t{3}
                )
              )
            )
          ),
          sexp(
            al_sym("routine"),
            "rt_b_bytes_u64_at",
            int64_t{8},
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("u"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("o"))),
                    int64_t{14}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("u"), int64_t{60}), int64_t{0}),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("u"), int64_t{3}))
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1d_alloc_big2", int64_t{1}, al_sym("u"))
            )
          ),
          sexp(
            al_sym("routine"),
            "rt_b_bytes_i64_at",
            int64_t{8},
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("v"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("o"))),
                    int64_t{14}
                  )
                ),
                sexp(al_sym("sv"), al_sym("i64"), sexp(al_sym("shl"), al_sym("v"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("sar"), al_sym("sv"), int64_t{3}), al_sym("v")),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), al_sym("sv")))
              ),
              sexp(al_sym("tailcall"), "rt_w1d_i64_to_val", al_sym("v"))
            )
          )
        )
      )
    )
  );
}

/// Part 2 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_bytes_patch_u32_slow` .. `rt_b_bytes_patch_u32` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_bytes_patch_u32_slow",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("o"), al_sym("i64")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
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
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("slen"), int64_t{6}))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v"))),
            sexp(
              al_sym("uv"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{0}),
                sexp(al_sym("sar"), al_sym("wv"), int64_t{3}),
                sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("val_v"))
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_str_alloc_any", al_sym("slen"))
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
            al_sym("slen")
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}), al_sym("o"))
            ),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i32"), al_sym("uv"))
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_bytes_patch_copy_long",
      sexp(
        sexp(al_sym("cur"), al_sym("i64")),
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("o"), al_sym("i64")),
        sexp(al_sym("uv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16})),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14})),
        al_sym("slen")
      ),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}), al_sym("o"))
        ),
        int64_t{0},
        sexp(al_sym("trunc"), al_sym("i32"), al_sym("uv"))
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_bytes_patch_fill",
      sexp(
        sexp(al_sym("cur"), al_sym("i64")),
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("o"), al_sym("i64")),
        sexp(al_sym("uv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("dp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
          ),
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}))
          ),
          sexp(al_sym("rem"), al_sym("i64"), al_sym("slen"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("rem"), int64_t{8}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dp"),
              sexp(al_sym("-"), al_sym("rem"), int64_t{8}),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("rem"), int64_t{8})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("rem"), int64_t{8}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("dp"),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("dp"),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i32"), al_sym("sp"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("dp"),
              sexp(al_sym("-"), al_sym("rem"), int64_t{4}),
              sexp(
                al_sym("load"),
                al_sym("i32"),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("rem"), int64_t{4})
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}), al_sym("o"))
          ),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("uv"))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_patch_u32",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("off"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off"))),
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("o"), int64_t{0}),
              sexp(al_sym(">"), al_sym("o"), sexp(al_sym("-"), al_sym("slen"), int64_t{4}))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_bytes_patch_u32_slow",
              sexp(al_sym("i64->val"), al_sym("ws")),
              al_sym("o"),
              sexp(al_sym("i64->val"), al_sym("wv"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("slen"), int64_t{24}), int64_t{-8})
              ),
              sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_bytes_patch_u32_slow",
                sexp(al_sym("i64->val"), al_sym("ws")),
                al_sym("o"),
                sexp(al_sym("i64->val"), al_sym("wv"))
              )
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
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("slen")),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("pp"),
                sexp(al_sym("+"), int64_t{16}, al_sym("slen")),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("slen"), int64_t{64}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_bytes_patch_copy_long",
                al_sym("cur"),
                al_sym("ws"),
                al_sym("slen"),
                al_sym("o"),
                sexp(al_sym("sar"), al_sym("wv"), int64_t{3})
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_bytes_patch_fill",
              al_sym("cur"),
              al_sym("ws"),
              al_sym("slen"),
              al_sym("o"),
              sexp(al_sym("sar"), al_sym("wv"), int64_t{3})
            )
          )
        )
      )
    )
  );
}

/// Fixnum word loads and integer appends: little-endian u16/u56 and big-endian u16/u32 string loads, and the
/// low 2, 4, 7 or 8 bytes of an exact integer appended to a strbuf with strbuf-push-byte! ownership semantics.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_word() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_bytes_at_rows(
        sexp(
          sexp(
            al_sym("routine"),
            "rt_b_bytes_u16_at",
            int64_t{2},
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i16"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("o"))),
                      int64_t{14}
                    )
                  ),
                  int64_t{3}
                )
              )
            )
          ),
          sexp(
            al_sym("routine"),
            "rt_b_bytes_u56_at",
            int64_t{7},
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("o"))),
                      int64_t{13}
                    ),
                    int64_t{8}
                  ),
                  int64_t{3}
                )
              )
            )
          ),
          sexp(
            al_sym("routine"),
            "rt_b_bytes_u16be_at",
            int64_t{2},
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("bswap32"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("o"))),
                          int64_t{12}
                        )
                      )
                    ),
                    int64_t{65535}
                  ),
                  int64_t{3}
                )
              )
            )
          ),
          sexp(
            al_sym("routine"),
            "rt_b_bytes_u32be_at",
            int64_t{4},
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("bswap32"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("o"))),
                        int64_t{14}
                      )
                    )
                  ),
                  int64_t{3}
                )
              )
            )
          )
        )
      ),
      sexp(
        sexp(
          al_sym("routine"),
          "rt_w1d_strbuf_word_commit",
          sexp(
            sexp(al_sym("out"), al_sym("val")),
            sexp(al_sym("v"), al_sym("i64")),
            sexp(al_sym("k"), al_sym("i64")),
            sexp(al_sym("n"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out")))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("k"), int64_t{8}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("p"),
                sexp(al_sym("+"), al_sym("n"), int64_t{19}),
                al_sym("v")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("k"), int64_t{7}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("n"), int64_t{19}),
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("v"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("n"), int64_t{22}),
                    sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("shr"), al_sym("v"), int64_t{24}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("k"), int64_t{4}),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("n"), int64_t{19}),
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("v"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i16"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("n"), int64_t{19}),
                    sexp(al_sym("trunc"), al_sym("i16"), al_sym("v"))
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("p"),
              int64_t{3},
              sexp(al_sym("+"), al_sym("n"), al_sym("k"))
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_strbuf_push_word",
          sexp(
            sexp(al_sym("sb"), al_sym("val")),
            sexp(al_sym("x"), al_sym("val")),
            sexp(al_sym("k"), al_sym("i64")),
            sexp(al_sym("unique"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("x"))
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("out"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
              sexp(
                al_sym("call"),
                "rt_w1d_strbuf_reserve",
                al_sym("sb"),
                al_sym("k"),
                al_sym("unique")
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_strbuf_word_commit",
                al_sym("out"),
                al_sym("v"),
                al_sym("k"),
                al_sym("n")
              )
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_strbuf_push_word_fbip",
          sexp(
            sexp(al_sym("sb"), al_sym("val")),
            sexp(al_sym("x"), al_sym("val")),
            sexp(al_sym("k"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("wx"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wx"), int64_t{7}), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_strbuf_push_word",
                al_sym("sb"),
                al_sym("x"),
                al_sym("k"),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ws")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{208}
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_strbuf_push_word",
                  al_sym("sb"),
                  al_sym("x"),
                  al_sym("k"),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("u>"),
                      sexp(al_sym("+"), al_sym("n"), al_sym("k")),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11})
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_strbuf_writable", al_sym("sb")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_strbuf_push_word",
                    al_sym("sb"),
                    al_sym("x"),
                    al_sym("k"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_strbuf_word_commit",
                  al_sym("sb"),
                  sexp(al_sym("sar"), al_sym("wx"), int64_t{3}),
                  al_sym("k"),
                  al_sym("n")
                )
              )
            )
          )
        )
      ),
      xa_air_rt_sub_rows(
        sexp(
          al_sym("routine"),
          al_sym("__nm__"),
          sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          al_sym("__body__")
        ),
        sexp(al_sym("__nm__"), al_sym("__body__")),
        sexp(
          sexp(
            "rt_b_strbuf_push_u16",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_word",
              al_sym("sb"),
              al_sym("x"),
              int64_t{2},
              int64_t{0}
            )
          ),
          sexp(
            "rt_fbip_strbuf_push_u16",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_word_fbip",
              al_sym("sb"),
              al_sym("x"),
              int64_t{2}
            )
          ),
          sexp(
            "rt_b_strbuf_push_u32",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_word",
              al_sym("sb"),
              al_sym("x"),
              int64_t{4},
              int64_t{0}
            )
          ),
          sexp(
            "rt_fbip_strbuf_push_u32",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_word_fbip",
              al_sym("sb"),
              al_sym("x"),
              int64_t{4}
            )
          ),
          sexp(
            "rt_b_strbuf_push_u56",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_word",
              al_sym("sb"),
              al_sym("x"),
              int64_t{7},
              int64_t{0}
            )
          ),
          sexp(
            "rt_fbip_strbuf_push_u56",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_word_fbip",
              al_sym("sb"),
              al_sym("x"),
              int64_t{7}
            )
          ),
          sexp(
            "rt_b_strbuf_push_u64",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_word",
              al_sym("sb"),
              al_sym("x"),
              int64_t{8},
              int64_t{0}
            )
          ),
          sexp(
            "rt_fbip_strbuf_push_u64",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_word_fbip",
              al_sym("sb"),
              al_sym("x"),
              int64_t{8}
            )
          )
        ),
        nullptr
      )
    )
  );
}

/// Part 3 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_find_byte_words` .. `rt_w1d_find_byte_short` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_find_byte_words",
      sexp(
        sexp(al_sym("sp"), al_sym("ptr")),
        sexp(al_sym("start"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("target"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), sexp(al_sym("-"), al_sym("slen"), al_sym("start")), int64_t{64}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_find_byte_avx",
              al_sym("sp"),
              al_sym("start"),
              al_sym("slen"),
              al_sym("target")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_find_byte_sse",
            al_sym("sp"),
            al_sym("start"),
            al_sym("slen"),
            al_sym("target")
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), sexp(al_sym("-"), al_sym("slen"), al_sym("start")), int64_t{16}),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_find_byte_sse",
              al_sym("sp"),
              al_sym("start"),
              al_sym("slen"),
              al_sym("target")
            )
          ),
          al_sym("__swar_fb__")
        ),
        sexp(al_sym("portable"), al_sym("__swar_fb__"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_find_byte_short",
      sexp(
        sexp(al_sym("sp"), al_sym("ptr")),
        sexp(al_sym("p1"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("target"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("p1"), int64_t{16}), al_sym("slen")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("vt"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("target"))
                ),
                sexp(
                  al_sym("m0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("vmask"),
                    sexp(
                      al_sym("veq"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        al_sym("p1")
                      ),
                      al_sym("vt")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("+"), al_sym("p1"), sexp(al_sym("ctz"), al_sym("m0"))),
                      int64_t{3}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("+"), al_sym("p1"), int64_t{16})),
                  sexp(al_sym("cap"), al_sym("i64"), sexp(al_sym("+"), al_sym("p1"), int64_t{144}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("cap"), al_sym("slen")),
                  sexp(al_sym("set!"), al_sym("cap"), al_sym("slen"))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{32}), al_sym("cap")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("v0"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("sp"),
                            al_sym("pos")
                          ),
                          al_sym("vt")
                        )
                      ),
                      sexp(
                        al_sym("v1"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("sp"),
                            sexp(al_sym("+"), al_sym("pos"), int64_t{16})
                          ),
                          al_sym("vt")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("vmask"), sexp(al_sym("vor"), al_sym("v0"), al_sym("v1"))),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("ma"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("v0")))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("ma"), int64_t{0}),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("fix-word"),
                              sexp(
                                al_sym("shl"),
                                sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("ma"))),
                                int64_t{3}
                              )
                            )
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("fix-word"),
                              sexp(
                                al_sym("shl"),
                                sexp(
                                  al_sym("+"),
                                  sexp(al_sym("+"), al_sym("pos"), int64_t{16}),
                                  sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("v1")))
                                ),
                                int64_t{3}
                              )
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{32}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("cap")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("m1"),
                        al_sym("i64"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("sp"),
                              al_sym("pos")
                            ),
                            al_sym("vt")
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("m1"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m1"))),
                            int64_t{3}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_find_byte_words",
                  al_sym("sp"),
                  al_sym("pos"),
                  al_sym("slen"),
                  al_sym("target")
                )
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_find_byte_words",
            al_sym("sp"),
            al_sym("p1"),
            al_sym("slen"),
            al_sym("target")
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("p1"), int64_t{16}), al_sym("slen")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("vt"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("target"))
                ),
                sexp(
                  al_sym("e0"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("veq"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(al_sym("ptr+"), al_sym("sp"), al_sym("p1")),
                      int64_t{0}
                    ),
                    al_sym("vt")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("vred"), al_sym("min"), al_sym("e0")), int64_t{0}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("+"),
                        al_sym("p1"),
                        sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("e0")))
                      ),
                      int64_t{3}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("p2"), al_sym("i64"), sexp(al_sym("+"), al_sym("p1"), int64_t{16}))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("p2"), int64_t{16}), al_sym("slen")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("e1"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            sexp(al_sym("ptr+"), al_sym("sp"), al_sym("p2")),
                            int64_t{0}
                          ),
                          al_sym("vt")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("vred"), al_sym("min"), al_sym("e1")), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("+"),
                              al_sym("p2"),
                              sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("e1")))
                            ),
                            int64_t{3}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_find_byte_words",
                      al_sym("sp"),
                      sexp(al_sym("+"), al_sym("p2"), int64_t{16}),
                      al_sym("slen"),
                      al_sym("target")
                    )
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_find_byte_words",
                  al_sym("sp"),
                  al_sym("p2"),
                  al_sym("slen"),
                  al_sym("target")
                )
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_find_byte_words",
            al_sym("sp"),
            al_sym("p1"),
            al_sym("slen"),
            al_sym("target")
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), sexp(al_sym("+"), al_sym("p1"), int64_t{8}), al_sym("slen")),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_find_byte_words",
              al_sym("sp"),
              al_sym("p1"),
              al_sym("slen"),
              al_sym("target")
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ones"), al_sym("i64"), int64_t{72340172838076673LL}),
              sexp(al_sym("pat"), al_sym("i64"), sexp(al_sym("*"), al_sym("target"), al_sym("ones"))),
              sexp(
                al_sym("x0"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("p1")),
                  al_sym("pat")
                )
              ),
              sexp(
                al_sym("hz0"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("-"), al_sym("x0"), al_sym("ones")),
                    sexp(al_sym("xor"), al_sym("x0"), int64_t{-1})
                  ),
                  int64_t{-9187201950435737472LL}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("hz0"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("+"),
                      al_sym("p1"),
                      sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("hz0")), int64_t{3})
                    ),
                    int64_t{3}
                  )
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_find_byte_words",
              al_sym("sp"),
              sexp(al_sym("+"), al_sym("p1"), int64_t{8}),
              al_sym("slen"),
              al_sym("target")
            )
          )
        )
      )
    )
  );
}

/// Part 4 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_b_bytes_find_byte` .. `rt_b_bytes_skip_ws` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_bytes_find_byte",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("byte_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wstart"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("byte_v")))
        ),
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
                  sexp(al_sym("+"), al_sym("ws"), int64_t{6}),
                  sexp(al_sym("or"), al_sym("wstart"), al_sym("wb"))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_bytes_find_byte_full",
            sexp(al_sym("i64->val"), al_sym("ws")),
            sexp(al_sym("i64->val"), al_sym("wstart")),
            sexp(al_sym("i64->val"), al_sym("wb"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("pos"), al_sym("slen")),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_bytes_find_byte_full",
                sexp(al_sym("i64->val"), al_sym("ws")),
                sexp(al_sym("i64->val"), al_sym("wstart")),
                sexp(al_sym("i64->val"), al_sym("wb"))
              ),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}))
              ),
              sexp(
                al_sym("target"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3}), int64_t{255})
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("x86-64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("slen"), int64_t{16}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("vt"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("target"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("m0"),
                            al_sym("i64"),
                            sexp(
                              al_sym("vmask"),
                              sexp(
                                al_sym("veq"),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("sp"),
                                  al_sym("pos")
                                ),
                                al_sym("vt")
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("fix-word"),
                              sexp(
                                al_sym("shl"),
                                sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m0"))),
                                int64_t{3}
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("+"), al_sym("pos"), int64_t{16})),
                            sexp(al_sym("cap"), al_sym("i64"), sexp(al_sym("+"), al_sym("pos"), int64_t{144}))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">"), al_sym("cap"), al_sym("slen")),
                            sexp(al_sym("set!"), al_sym("cap"), al_sym("slen"))
                          ),
                          sexp(
                            al_sym("while"),
                            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("p"), int64_t{32}), al_sym("cap")),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("v0"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("sp"),
                                      al_sym("p")
                                    ),
                                    al_sym("vt")
                                  )
                                ),
                                sexp(
                                  al_sym("v1"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("sp"),
                                      sexp(al_sym("+"), al_sym("p"), int64_t{16})
                                    ),
                                    al_sym("vt")
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("!="),
                                  sexp(al_sym("vmask"), sexp(al_sym("vor"), al_sym("v0"), al_sym("v1"))),
                                  int64_t{0}
                                ),
                                sexp(
                                  al_sym("let"),
                                  sexp(sexp(al_sym("ma"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("v0")))),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("!="), al_sym("ma"), int64_t{0}),
                                    sexp(
                                      al_sym("ret"),
                                      sexp(
                                        al_sym("fix-word"),
                                        sexp(
                                          al_sym("shl"),
                                          sexp(al_sym("+"), al_sym("p"), sexp(al_sym("ctz"), al_sym("ma"))),
                                          int64_t{3}
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("ret"),
                                      sexp(
                                        al_sym("fix-word"),
                                        sexp(
                                          al_sym("shl"),
                                          sexp(
                                            al_sym("+"),
                                            sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                                            sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("v1")))
                                          ),
                                          int64_t{3}
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{32}))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("p"), int64_t{16}), al_sym("cap")),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("m1"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("vmask"),
                                    sexp(
                                      al_sym("veq"),
                                      sexp(
                                        al_sym("vload"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("sp"),
                                        al_sym("p")
                                      ),
                                      al_sym("vt")
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("!="), al_sym("m1"), int64_t{0}),
                                sexp(
                                  al_sym("ret"),
                                  sexp(
                                    al_sym("fix-word"),
                                    sexp(
                                      al_sym("shl"),
                                      sexp(al_sym("+"), al_sym("p"), sexp(al_sym("ctz"), al_sym("m1"))),
                                      int64_t{3}
                                    )
                                  )
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("p"), al_sym("slen")),
                            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), sexp(al_sym("-"), al_sym("slen"), al_sym("p")), int64_t{16}),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                                sexp(
                                  al_sym("mt"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("shr"),
                                    sexp(
                                      al_sym("vmask"),
                                      sexp(
                                        al_sym("veq"),
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("sp"),
                                          al_sym("last")
                                        ),
                                        al_sym("vt")
                                      )
                                    ),
                                    sexp(al_sym("-"), al_sym("p"), al_sym("last"))
                                  )
                                )
                              ),
                              sexp(
                                al_sym("ret"),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("!="), al_sym("mt"), int64_t{0}),
                                  sexp(
                                    al_sym("fix-word"),
                                    sexp(
                                      al_sym("shl"),
                                      sexp(al_sym("+"), al_sym("p"), sexp(al_sym("ctz"), al_sym("mt"))),
                                      int64_t{3}
                                    )
                                  ),
                                  sexp(al_sym("i64->val"), int64_t{-8})
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("tailcall"),
                            "rt_w1d_find_byte_words",
                            al_sym("sp"),
                            al_sym("p"),
                            al_sym("slen"),
                            al_sym("target")
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                        sexp(
                          al_sym("mt"),
                          al_sym("i64"),
                          sexp(
                            al_sym("shr"),
                            sexp(
                              al_sym("vmask"),
                              sexp(
                                al_sym("veq"),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("sp"),
                                  al_sym("last")
                                ),
                                al_sym("vt")
                              )
                            ),
                            sexp(al_sym("-"), al_sym("pos"), al_sym("last"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("mt"), int64_t{0}),
                          sexp(
                            al_sym("fix-word"),
                            sexp(
                              al_sym("shl"),
                              sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("mt"))),
                              int64_t{3}
                            )
                          ),
                          sexp(al_sym("i64->val"), int64_t{-8})
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), sexp(al_sym("-"), al_sym("slen"), al_sym("pos")), int64_t{8}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1x_find_byte_sse",
                    al_sym("sp"),
                    al_sym("pos"),
                    al_sym("slen"),
                    al_sym("target")
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                      ),
                      al_sym("target")
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                ),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_find_byte_short",
                  al_sym("sp"),
                  al_sym("pos"),
                  al_sym("slen"),
                  al_sym("target")
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_skip_ws",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("start"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wstart"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("or"), sexp(al_sym("+"), al_sym("ws"), int64_t{6}), al_sym("wstart")),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_bytes_skip_ws_full",
            sexp(al_sym("i64->val"), al_sym("ws")),
            sexp(al_sym("i64->val"), al_sym("wstart"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("pos"), al_sym("slen")),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_bytes_skip_ws_full",
                sexp(al_sym("i64->val"), al_sym("ws")),
                sexp(al_sym("i64->val"), al_sym("wstart"))
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b0"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("ws")),
                    sexp(al_sym("+"), al_sym("pos"), int64_t{14})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("b0"), int64_t{32}),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("wstart")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("b0"), int64_t{32}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("b0"), int64_t{10}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("b0"), int64_t{9}),
                    sexp(al_sym("!="), al_sym("b0"), int64_t{13})
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("wstart")))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("pos1"), al_sym("i64"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("pos1"), al_sym("slen")),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
              )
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
                      sexp(al_sym("i64->ptr"), al_sym("ws")),
                      sexp(al_sym("+"), al_sym("pos"), int64_t{15})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("b1"), int64_t{32}),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("wstart"), int64_t{8}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("b1"), int64_t{32}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("b1"), int64_t{10}),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("b1"), int64_t{9}),
                      sexp(al_sym("!="), al_sym("b1"), int64_t{13})
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("wstart"), int64_t{8}))
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pos2"), al_sym("i64"), sexp(al_sym("+"), al_sym("pos"), int64_t{2}))),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("pos2"), al_sym("slen")),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
                )
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("x86-64"),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("sp"),
                        al_sym("ptr"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos2"), int64_t{16}), al_sym("slen")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("vsp"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_ws"))),
                              int64_t{96}
                            )
                          ),
                          sexp(
                            al_sym("m"),
                            al_sym("i64"),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("vmask"),
                                sexp(
                                  al_sym("veq"),
                                  sexp(
                                    al_sym("vload"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("sp"),
                                    al_sym("pos2")
                                  ),
                                  al_sym("vsp")
                                )
                              ),
                              int64_t{65535}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                          sexp(
                            al_sym("let*"),
                            sexp(
                              sexp(
                                al_sym("p0"),
                                al_sym("i64"),
                                sexp(al_sym("+"), al_sym("pos2"), sexp(al_sym("ctz"), al_sym("m")))
                              ),
                              sexp(
                                al_sym("b"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("p0"))
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("u>"), al_sym("b"), int64_t{32}),
                              sexp(
                                al_sym("ret"),
                                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("p0"), int64_t{3}))
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("!="), al_sym("b"), int64_t{10}),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("!="), al_sym("b"), int64_t{9}),
                                  sexp(al_sym("!="), al_sym("b"), int64_t{13})
                                )
                              ),
                              sexp(
                                al_sym("ret"),
                                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("p0"), int64_t{3}))
                              )
                            ),
                            sexp(
                              al_sym("tailcall"),
                              "rt_w1d_skip_ws_rest",
                              sexp(al_sym("+"), al_sym("ws"), int64_t{14}),
                              sexp(al_sym("+"), al_sym("p0"), int64_t{1}),
                              al_sym("slen")
                            )
                          )
                        ),
                        sexp(
                          al_sym("tailcall"),
                          "rt_w1d_skip_ws_rest",
                          sexp(al_sym("+"), al_sym("ws"), int64_t{14}),
                          sexp(al_sym("+"), al_sym("pos2"), int64_t{16}),
                          al_sym("slen")
                        )
                      )
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_skip_ws_rest",
                      sexp(al_sym("+"), al_sym("ws"), int64_t{14}),
                      al_sym("pos2"),
                      al_sym("slen")
                    )
                  )
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_skip_ws_rest",
                    sexp(al_sym("+"), al_sym("ws"), int64_t{14}),
                    al_sym("pos2"),
                    al_sym("slen")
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

/// Part 5 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_skip_ws_rest` .. `rt_b_bytes_scan_atom` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_skip_ws_rest",
      sexp(
        sexp(al_sym("sp_i"), al_sym("i64")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sp_i")))),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("x86-64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("vsp"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_ws"))),
                      int64_t{96}
                    )
                  ),
                  sexp(
                    al_sym("m0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("sp"),
                            al_sym("pos")
                          ),
                          al_sym("vsp")
                        )
                      ),
                      int64_t{65535}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("p0"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m0")))
                      ),
                      sexp(
                        al_sym("b0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("p0"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>"), al_sym("b0"), int64_t{32}),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("p0"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("b0"), int64_t{10}),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("!="), al_sym("b0"), int64_t{9}),
                          sexp(al_sym("!="), al_sym("b0"), int64_t{13})
                        )
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("p0"), int64_t{3}))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("p0"), int64_t{1}))
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("nonsp"), al_sym("i64"), int64_t{0})),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("m"),
                            al_sym("i64"),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("vmask"),
                                sexp(
                                  al_sym("veq"),
                                  sexp(
                                    al_sym("vload"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("sp"),
                                    al_sym("pos")
                                  ),
                                  al_sym("vsp")
                                )
                              ),
                              int64_t{65535}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("m"), int64_t{0}),
                          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16})),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("set!"),
                              al_sym("pos"),
                              sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m")))
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("b"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("u>"), al_sym("b"), int64_t{32}),
                                sexp(
                                  al_sym("ret"),
                                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("!="), al_sym("b"), int64_t{10}),
                                  sexp(
                                    al_sym("and"),
                                    sexp(al_sym("!="), al_sym("b"), int64_t{9}),
                                    sexp(al_sym("!="), al_sym("b"), int64_t{13})
                                  )
                                ),
                                sexp(
                                  al_sym("ret"),
                                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1})),
                              sexp(al_sym("set!"), al_sym("nonsp"), sexp(al_sym("+"), al_sym("nonsp"), int64_t{1})),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym(">="), al_sym("nonsp"), int64_t{2}),
                                  sexp(al_sym(">="), sexp(al_sym("-"), al_sym("slen"), al_sym("pos")), int64_t{32}),
                                  sexp(
                                    al_sym("!="),
                                    sexp(
                                      al_sym("load"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                                      int64_t{0}
                                    ),
                                    int64_t{0}
                                  )
                                ),
                                sexp(
                                  al_sym("tailcall"),
                                  "rt_w1x_skip_ws_avx",
                                  al_sym("sp"),
                                  al_sym("pos"),
                                  al_sym("slen")
                                )
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                        sexp(al_sym("break"))
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("b"), int64_t{32}),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("b"), int64_t{32}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("b"), int64_t{10}),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("b"), int64_t{9}),
                        sexp(al_sym("!="), al_sym("b"), int64_t{13})
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
            )
          ),
          sexp(
            al_sym("aarch64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), sexp(al_sym("-"), al_sym("slen"), al_sym("pos")), int64_t{16}),
              sexp(
                al_sym("tailcall"),
                "rt_w1x_skip_ws_avx",
                al_sym("sp"),
                al_sym("pos"),
                al_sym("slen")
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("lut"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_ws")))
            ),
            sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{7})),
            sexp(al_sym("lim4"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{3}))
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("lim8")),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("pos")),
                int64_t{2314885530818453536LL}
              )
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{8}))
          ),
          al_sym("__lut4_eq__"),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c"))
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_scan_atom",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("start"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wstart"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("or"), sexp(al_sym("+"), al_sym("ws"), int64_t{6}), al_sym("wstart")),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_bytes_scan_atom_full",
            sexp(al_sym("i64->val"), al_sym("ws")),
            sexp(al_sym("i64->val"), al_sym("wstart"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            ),
            sexp(
              al_sym("sp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}))
            ),
            sexp(al_sym("w"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("wstart"), int64_t{0}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_bytes_scan_atom_full",
                  sexp(al_sym("i64->val"), al_sym("ws")),
                  sexp(al_sym("i64->val"), al_sym("wstart"))
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), sexp(al_sym("+"), al_sym("pos"), int64_t{8}), al_sym("slen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("lut"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          al_sym("lut"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                          )
                        )
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("w"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("pos"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  al_sym("w"),
                  sexp(al_sym("-"), al_sym("w"), int64_t{3255307777713450285LL})
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("x1"),
                  al_sym("i64"),
                  sexp(al_sym("xor"), al_sym("w"), int64_t{4268070197446523707LL})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("m"),
                sexp(
                  al_sym("or"),
                  al_sym("m"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("-"), al_sym("x1"), int64_t{72340172838076673LL}),
                    sexp(al_sym("xor"), al_sym("x1"), int64_t{-1})
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("x2"),
                  al_sym("i64"),
                  sexp(al_sym("xor"), al_sym("w"), int64_t{6944656592455360608LL})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("m"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    al_sym("m"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("-"), al_sym("x2"), int64_t{72340172838076673LL}),
                      sexp(al_sym("xor"), al_sym("x2"), int64_t{-1})
                    )
                  ),
                  int64_t{-9187201950435737472LL}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("m"), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_scan_atom_rest",
                al_sym("sp"),
                sexp(al_sym("+"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3}), int64_t{8}),
                al_sym("slen")
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("k8"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("ctz"), al_sym("m")), int64_t{56})
                ),
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), al_sym("k8")), int64_t{255})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u>="), al_sym("b"), int64_t{64}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), int64_t{576482214255011328LL}, al_sym("b")),
                      int64_t{1}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("b"), int64_t{96}),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("wstart"), al_sym("k8")))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("m"),
                    sexp(al_sym("and"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("lut"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("k2"),
                            al_sym("i64"),
                            sexp(al_sym("and"), sexp(al_sym("ctz"), al_sym("m")), int64_t{56})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                al_sym("lut"),
                                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), al_sym("k2")), int64_t{255})
                              )
                            ),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("wstart"), al_sym("k2")))
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("m"),
                          sexp(al_sym("and"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_scan_atom_rest",
                    al_sym("sp"),
                    sexp(al_sym("+"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3}), int64_t{8}),
                    al_sym("slen")
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("wstart"), al_sym("k8")))
              )
            )
          )
        )
      )
    )
  );
}

/// Part 6 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_scan_atom_rest` .. `rt_w1d_json_special` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_scan_atom_rest",
      sexp(
        sexp(al_sym("sp"), al_sym("ptr")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("ak"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_atom_k"))
                  )
                ),
                sexp(
                  al_sym("k211"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("ak"),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("k59"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("ak"),
                    int64_t{32}
                  )
                ),
                sexp(
                  al_sym("k96"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("ak"),
                    int64_t{64}
                  )
                ),
                sexp(
                  al_sym("v0"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("sp"),
                    al_sym("pos")
                  )
                ),
                sexp(
                  al_sym("m0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("vmask"),
                    sexp(
                      al_sym("vor"),
                      sexp(al_sym("vor"), sexp(al_sym("vadd"), al_sym("v0"), al_sym("k211")), al_sym("v0")),
                      sexp(
                        al_sym("vor"),
                        sexp(al_sym("veq"), al_sym("v0"), al_sym("k59")),
                        sexp(al_sym("veq"), al_sym("v0"), al_sym("k96"))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("lut"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
                      )
                    ),
                    sexp(
                      al_sym("idx0"),
                      al_sym("i64"),
                      sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m0")))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          al_sym("lut"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx0"))
                          )
                        )
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx0"), int64_t{3}))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("m0"),
                    sexp(al_sym("and"), al_sym("m0"), sexp(al_sym("-"), al_sym("m0"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("idx"),
                          al_sym("i64"),
                          sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m0")))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("lut"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                              )
                            )
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("m0"),
                        sexp(al_sym("and"), al_sym("m0"), sexp(al_sym("-"), al_sym("m0"), int64_t{1}))
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16})),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("v1"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        al_sym("pos")
                      )
                    ),
                    sexp(
                      al_sym("m1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vor"), sexp(al_sym("vadd"), al_sym("v1"), al_sym("k211")), al_sym("v1")),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("veq"), al_sym("v1"), al_sym("k59")),
                            sexp(al_sym("veq"), al_sym("v1"), al_sym("k96"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m1"), int64_t{0}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("lut"),
                          al_sym("ptr"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
                          )
                        ),
                        sexp(
                          al_sym("idx1"),
                          al_sym("i64"),
                          sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m1")))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("lut"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx1"))
                              )
                            )
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx1"), int64_t{3}))
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("m1"),
                        sexp(al_sym("and"), al_sym("m1"), sexp(al_sym("-"), al_sym("m1"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("!="), al_sym("m1"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("idx"),
                              al_sym("i64"),
                              sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m1")))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i8"),
                                  al_sym("lut"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                                  )
                                )
                              ),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("ret"),
                              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("m1"),
                            sexp(al_sym("and"), al_sym("m1"), sexp(al_sym("-"), al_sym("m1"), int64_t{1}))
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), sexp(al_sym("-"), al_sym("slen"), al_sym("pos")), int64_t{32}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1x_scan_atom_avx",
                  al_sym("sp"),
                  al_sym("pos"),
                  al_sym("slen")
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("v"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        al_sym("pos")
                      )
                    ),
                    sexp(
                      al_sym("m"),
                      al_sym("i64"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vor"), sexp(al_sym("vadd"), al_sym("v"), al_sym("k211")), al_sym("v")),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k59")),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k96"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("lut"),
                          al_sym("ptr"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("idx"),
                              al_sym("i64"),
                              sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m")))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i8"),
                                  al_sym("lut"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                                  )
                                )
                              ),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("ret"),
                              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("m"),
                            sexp(al_sym("and"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_scan_atom_avx",
              al_sym("sp"),
              al_sym("pos"),
              al_sym("slen")
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("c01"), al_sym("i64"), int64_t{72340172838076673LL}),
              sexp(
                al_sym("lut"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{8}), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("pos"))
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      al_sym("w"),
                      sexp(al_sym("-"), al_sym("w"), int64_t{3255307777713450285LL})
                    )
                  ),
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(al_sym("xor"), al_sym("w"), int64_t{4268070197446523707LL})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("m"),
                  sexp(
                    al_sym("or"),
                    al_sym("m"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("-"), al_sym("x"), al_sym("c01")),
                      sexp(al_sym("xor"), al_sym("x"), int64_t{-1})
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("x"),
                  sexp(al_sym("xor"), al_sym("w"), int64_t{6944656592455360608LL})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("m"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("or"),
                      al_sym("m"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("-"), al_sym("x"), al_sym("c01")),
                        sexp(al_sym("xor"), al_sym("x"), int64_t{-1})
                      )
                    ),
                    int64_t{-9187201950435737472LL}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("m"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{8})),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("+"),
                          al_sym("pos"),
                          sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("m")), int64_t{3})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("lut"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                            )
                          )
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
                  )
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
            al_sym("lut"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("lut"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                  )
                )
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
            )
          ),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_json_special",
      sexp(
        sexp(al_sym("sp_i"), al_sym("i64")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("lim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sp_i")))),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("x86-64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("lim")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("v32"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{32})
                  ),
                  sexp(
                    al_sym("quote_v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{34})
                  ),
                  sexp(
                    al_sym("slash_v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{92})
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("lim")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("w"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sp"),
                          al_sym("pos")
                        )
                      ),
                      sexp(
                        al_sym("hit"),
                        al_sym("i64"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("vgt"), al_sym("v32"), al_sym("w")),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("veq"), al_sym("w"), al_sym("quote_v")),
                              sexp(al_sym("veq"), al_sym("w"), al_sym("slash_v"))
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("hit"))),
                            int64_t{3}
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                )
              )
            )
          ),
          sexp(
            al_sym("aarch64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("lim")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("v32"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{32})
                  ),
                  sexp(
                    al_sym("quote_v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{34})
                  ),
                  sexp(
                    al_sym("slash_v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{92})
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("lim")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("w"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sp"),
                          al_sym("pos")
                        )
                      ),
                      sexp(
                        al_sym("acc"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vgt"), al_sym("v32"), al_sym("w")),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("veq"), al_sym("w"), al_sym("quote_v")),
                            sexp(al_sym("veq"), al_sym("w"), al_sym("slash_v"))
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), sexp(al_sym("vred"), al_sym("min"), al_sym("acc")), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("+"),
                              al_sym("pos"),
                              sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("acc")))
                            ),
                            int64_t{3}
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                )
              )
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{8}), al_sym("lim")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("pos"))
                  ),
                  sexp(
                    al_sym("q"),
                    al_sym("i64"),
                    sexp(al_sym("xor"), al_sym("w"), int64_t{2459565876494606882LL})
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(al_sym("xor"), al_sym("w"), int64_t{6655295901103053916LL})
                  ),
                  sexp(
                    al_sym("low"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      al_sym("w"),
                      sexp(al_sym("-"), al_sym("w"), int64_t{2314885530818453536LL})
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      al_sym("low"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("-"), al_sym("q"), int64_t{72340172838076673LL}),
                          sexp(al_sym("xor"), al_sym("q"), int64_t{-1})
                        ),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("-"), al_sym("b"), int64_t{72340172838076673LL}),
                          sexp(al_sym("xor"), al_sym("b"), int64_t{-1})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("hit"),
                    al_sym("i64"),
                    sexp(al_sym("and"), al_sym("m"), int64_t{-9187201950435737472LL})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("fix-word"),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("+"),
                          al_sym("pos"),
                          sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("hit")), int64_t{3})
                        ),
                        int64_t{3}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{8}))
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("pos"), al_sym("lim")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("b"), int64_t{32}),
                sexp(al_sym(">="), al_sym("b"), int64_t{128}),
                sexp(al_sym("=="), al_sym("b"), int64_t{34}),
                sexp(al_sym("=="), al_sym("b"), int64_t{92})
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("lim"), int64_t{3}))
        )
      )
    )
  );
}

/// Part 7b of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_b_bytes_find_json_special` .. `rt_b_strbufp` (4 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_07b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_bytes_find_json_special",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("end"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
          sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("end")))
        ),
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
                  sexp(al_sym("xor"), al_sym("ws"), int64_t{2}),
                  sexp(al_sym("or"), al_sym("a"), al_sym("b"))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_bounded_scan",
            al_sym("s"),
            al_sym("start"),
            al_sym("end"),
            int64_t{1},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            ),
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("a"), int64_t{3})),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("b"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("hi"), al_sym("n")),
              sexp(al_sym("u>"), al_sym("lo"), al_sym("hi"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("hi"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("hi"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("hi"), al_sym("n")),
                sexp(al_sym("set!"), al_sym("hi"), al_sym("n"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("lo"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("lo"), al_sym("hi")),
                sexp(al_sym("set!"), al_sym("lo"), al_sym("hi"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("lo"), al_sym("hi")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("hi"), int64_t{3}))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}))
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("x86-64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("n"), int64_t{16}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("v32"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{32})
                      ),
                      sexp(
                        al_sym("qv"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{34})
                      ),
                      sexp(
                        al_sym("sv"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{92})
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("lo"), int64_t{16}), al_sym("hi")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("w"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("sp"),
                              al_sym("lo")
                            )
                          ),
                          sexp(
                            al_sym("hit"),
                            al_sym("i64"),
                            sexp(
                              al_sym("vmask"),
                              sexp(
                                al_sym("vor"),
                                sexp(al_sym("vgt"), al_sym("v32"), al_sym("w")),
                                sexp(
                                  al_sym("vor"),
                                  sexp(al_sym("veq"), al_sym("w"), al_sym("qv")),
                                  sexp(al_sym("veq"), al_sym("w"), al_sym("sv"))
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("fix-word"),
                              sexp(
                                al_sym("shl"),
                                sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("ctz"), al_sym("hit"))),
                                int64_t{3}
                              )
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("lo"), sexp(al_sym("+"), al_sym("lo"), int64_t{16}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("lo"), al_sym("hi")),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("hi"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("base"),
                          al_sym("i64"),
                          sexp(
                            al_sym("select"),
                            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("lo"), int64_t{16}), al_sym("n")),
                            al_sym("lo"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{16})
                          )
                        ),
                        sexp(
                          al_sym("w"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("sp"),
                            al_sym("base")
                          )
                        ),
                        sexp(
                          al_sym("hit"),
                          al_sym("i64"),
                          sexp(
                            al_sym("shr"),
                            sexp(
                              al_sym("vmask"),
                              sexp(
                                al_sym("vor"),
                                sexp(al_sym("vgt"), al_sym("v32"), al_sym("w")),
                                sexp(
                                  al_sym("vor"),
                                  sexp(al_sym("veq"), al_sym("w"), al_sym("qv")),
                                  sexp(al_sym("veq"), al_sym("w"), al_sym("sv"))
                                )
                              )
                            ),
                            sexp(al_sym("-"), al_sym("lo"), al_sym("base"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("idx"),
                              al_sym("i64"),
                              sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("ctz"), al_sym("hit")))
                            )
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("fix-word"),
                              sexp(
                                al_sym("shl"),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("<"), al_sym("idx"), al_sym("hi")),
                                  al_sym("idx"),
                                  al_sym("hi")
                                ),
                                int64_t{3}
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("hi"), int64_t{3}))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("lo"), int64_t{16}), al_sym("hi")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("v32"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{32})
                      ),
                      sexp(
                        al_sym("qv"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{34})
                      ),
                      sexp(
                        al_sym("sv"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{92})
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("lo"), int64_t{16}), al_sym("hi")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("w"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("sp"),
                              al_sym("lo")
                            )
                          ),
                          sexp(
                            al_sym("acc"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("vgt"), al_sym("v32"), al_sym("w")),
                              sexp(
                                al_sym("vor"),
                                sexp(al_sym("veq"), al_sym("w"), al_sym("qv")),
                                sexp(al_sym("veq"), al_sym("w"), al_sym("sv"))
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), sexp(al_sym("vred"), al_sym("min"), al_sym("acc")), int64_t{0}),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("fix-word"),
                              sexp(
                                al_sym("shl"),
                                sexp(
                                  al_sym("+"),
                                  al_sym("lo"),
                                  sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("acc")))
                                ),
                                int64_t{3}
                              )
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("lo"), sexp(al_sym("+"), al_sym("lo"), int64_t{16}))
                    )
                  )
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")), int64_t{16}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_json_special",
                    sexp(al_sym("+"), al_sym("ws"), int64_t{14}),
                    al_sym("lo"),
                    al_sym("hi")
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("lo"), al_sym("hi")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("lo"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("c"), int64_t{32}),
                    sexp(al_sym(">="), al_sym("c"), int64_t{128}),
                    sexp(al_sym("=="), al_sym("c"), int64_t{34}),
                    sexp(al_sym("=="), al_sym("c"), int64_t{92})
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("lo"), int64_t{3}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("lo"), sexp(al_sym("+"), al_sym("lo"), int64_t{1}))
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("hi"), int64_t{3}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_skip_json_ws",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("end"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_bounded_scan",
        al_sym("s"),
        al_sym("start"),
        al_sym("end"),
        int64_t{2},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_alloc",
      sexp(sexp(al_sym("cap"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
        sexp(al_sym("tailcall"), "rt_w1d_strbuf_alloc_arena", al_sym("cap"), al_sym("n"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("size"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("cap"), int64_t{32}), int64_t{-8})
          ),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("size")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("u<"), al_sym("size"), int64_t{262144}),
            sexp(al_sym("u>="), al_sym("nxt"), al_sym("cur")),
            sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get")))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("size"), int64_t{8}), int64_t{208})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("cap")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_strbuf_alloc_slow",
          al_sym("cap"),
          al_sym("n"),
          al_sym("size")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_strbufp",
      sexp(sexp(al_sym("sb"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{208}
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    )
  );
}

/// Part 8a of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_strbuf_err` .. `rt_w1d_strbuf_reserve` (6 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_08a() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_err",
      sexp(sexp(al_sym("sb"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_err_expects_val",
        sexp(al_sym("data"), "rt_d_ef_strbuf"),
        sexp(al_sym("val->i64"), al_sym("sb"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_strbuf_new",
      sexp(sexp(al_sym("cap"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cap"))),
          sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("size"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("n"), int64_t{32}),
                int64_t{32},
                al_sym("n")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("size"), int64_t{6}))
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_strbuf_alloc", al_sym("size"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_strbuf_len",
      sexp(sexp(al_sym("sb"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_strbuf_err", al_sym("sb"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{208}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_strbuf_err", al_sym("sb"))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("fix-word"),
            sexp(
              al_sym("shl"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{3}),
              int64_t{3}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_writable",
      sexp(sexp(al_sym("sb"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("obj"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sb")), int64_t{5})
          ),
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("obj"), al_sym("ns")),
            sexp(al_sym("u>="), al_sym("obj"), al_sym("ab")),
            sexp(al_sym("u<"), al_sym("obj"), al_sym("ne"))
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("mode"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("mode"), int64_t{0}),
                sexp(al_sym("!="), al_sym("mode"), int64_t{3})
              ),
              sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-start"))),
              sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-bump")))
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("ab"), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0})
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("obj"))),
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0}),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("cap"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{16})
              ),
              sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-epoch")))
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("ep"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("totb"), sexp(al_sym("+"), al_sym("cap"), int64_t{33})),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("obj"), sexp(al_sym("-"), al_sym("totb"), int64_t{8}))
                      ),
                      int64_t{0}
                    ),
                    al_sym("ep")
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_room",
      sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("extra"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb"))),
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{208}
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("u>"),
                sexp(al_sym("+"), al_sym("n"), al_sym("extra")),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11})
              ),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_w1d_strbuf_writable", al_sym("sb")),
                int64_t{0}
              )
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(al_sym("ret"), al_sym("n"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_reserve",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("extra"), al_sym("i64")),
        sexp(al_sym("unique"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{208}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call"), "rt_w1d_strbuf_err", al_sym("sb")),
            sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("sb")))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11})
          ),
          sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), al_sym("n"), al_sym("extra")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("need"), int64_t{268435456}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("extra"), int64_t{6}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("extra"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("sb"), al_sym("n"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("unique"), int64_t{0}),
            sexp(al_sym("<="), al_sym("need"), al_sym("cap")),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_w1d_strbuf_writable", al_sym("sb")),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), al_sym("sb"), al_sym("n"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("next"), al_sym("i64"), al_sym("cap"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("next"), al_sym("need")),
            sexp(
              al_sym("set!"),
              al_sym("next"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("next"), int64_t{134217728}),
                int64_t{268435456},
                sexp(al_sym("shl"), al_sym("next"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("next"), al_sym("n")), int64_t{6})
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w1d_strbuf_alloc", al_sym("next"), al_sym("n"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dst"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{19})
                    )
                  ),
                  sexp(
                    al_sym("src"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("sb")), int64_t{19})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("n"), int64_t{2048}),
                  sexp(al_sym("memcpy"), al_sym("dst"), al_sym("src"), al_sym("n")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("n"), int64_t{32}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{32}))
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("u<"), al_sym("off"), al_sym("lim")),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("dst"),
                          al_sym("off"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("src"),
                            al_sym("off")
                          )
                        ),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("dst"),
                          sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("src"),
                            sexp(al_sym("+"), al_sym("off"), int64_t{16})
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{32}))
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dst"),
                        al_sym("lim"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("src"),
                          al_sym("lim")
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dst"),
                        sexp(al_sym("-"), al_sym("n"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("src"),
                          sexp(al_sym("-"), al_sym("n"), int64_t{16})
                        )
                      )
                    ),
                    al_sym("__cpy16_n__")
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("out"), al_sym("n"))
          )
        )
      )
    )
  );
}

/// Part 8b of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_strbuf_push_byte` .. `rt_w1d_strbuf_copy_commit` (4 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_08b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_push_byte",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("unique"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("out"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
          sexp(
            al_sym("call"),
            "rt_w1d_strbuf_reserve",
            al_sym("sb"),
            int64_t{1},
            al_sym("unique")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out")))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              sexp(al_sym("+"), al_sym("n"), int64_t{19}),
              sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("p"),
              int64_t{3},
              sexp(al_sym("+"), al_sym("n"), int64_t{1})
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_strbuf_push_byte",
      sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_strbuf_push_byte",
        al_sym("sb"),
        al_sym("b"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_strbuf_push_byte",
      sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb"))),
            sexp(al_sym("mode"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
              sexp(al_sym("=="), al_sym("mode"), int64_t{2})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_byte",
              al_sym("sb"),
              al_sym("b"),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ws")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{208}
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_strbuf_push_byte",
                al_sym("sb"),
                al_sym("b"),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
                ),
                sexp(
                  al_sym("cap"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("n"), al_sym("cap")),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_strbuf_push_byte",
                  al_sym("sb"),
                  al_sym("b"),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                  sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                  sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
                  sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("u>="), al_sym("obj"), al_sym("ns")),
                      sexp(al_sym("u>="), al_sym("obj"), al_sym("ab")),
                      sexp(al_sym("u<"), al_sym("obj"), al_sym("ne"))
                    ),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("ab"), int64_t{0}),
                      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                        sexp(al_sym("=="), al_sym("mode"), int64_t{3})
                      ),
                      sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                      sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("p"),
                      sexp(al_sym("+"), al_sym("n"), int64_t{19}),
                      sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3}))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      int64_t{3},
                      sexp(al_sym("+"), al_sym("n"), int64_t{1})
                    ),
                    sexp(al_sym("ret"), al_sym("sb"))
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_strbuf_push_byte",
                al_sym("sb"),
                al_sym("b"),
                int64_t{1}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_copy_commit",
      sexp(
        sexp(al_sym("out"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("count"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("count"), int64_t{0}),
        sexp(al_sym("ret"), al_sym("out"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("count"), int64_t{32}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_strbuf_copy_long",
          al_sym("out"),
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14}),
            al_sym("lo")
          ),
          sexp(
            al_sym("+"),
            sexp(al_sym("val->i64"), al_sym("out")),
            sexp(al_sym("+"), al_sym("n"), int64_t{19})
          ),
          al_sym("count"),
          sexp(al_sym("+"), al_sym("n"), al_sym("count"))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out")))
          ),
          sexp(
            al_sym("src"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14}),
                al_sym("lo")
              )
            )
          ),
          sexp(
            al_sym("dst"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), al_sym("n"), int64_t{19}))
          )
        ),
        al_sym("__cpy16_cnt__"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{3},
          sexp(al_sym("+"), al_sym("n"), al_sym("count"))
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    )
  );
}

/// Part 9 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_strbuf_copy_span` .. `rt_fbip_strbuf_push_slice` (7 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_09() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_copy_span",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("count"), al_sym("i64")),
        sexp(al_sym("unique"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("unique"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1d_strbuf_room", al_sym("sb"), al_sym("count"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_copy_commit",
              al_sym("sb"),
              al_sym("s"),
              al_sym("lo"),
              al_sym("count"),
              al_sym("n")
            )
          )
        )
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("out"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_w1d_strbuf_reserve",
          al_sym("sb"),
          al_sym("count"),
          al_sym("unique")
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_strbuf_copy_commit",
          al_sym("out"),
          al_sym("s"),
          al_sym("lo"),
          al_sym("count"),
          al_sym("n")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_push_str",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("unique"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_strbuf_copy_span",
          al_sym("sb"),
          al_sym("s"),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{6}),
          al_sym("unique")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_strbuf_push_str",
      sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_strbuf_push_str",
        al_sym("sb"),
        al_sym("s"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_strbuf_push_str",
      sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("count"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            ),
            sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_copy_span",
              al_sym("sb"),
              al_sym("s"),
              int64_t{0},
              al_sym("count"),
              int64_t{1}
            )
          ),
          al_sym("__fbip_body0__")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_push_slice",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("end"), al_sym("val")),
        sexp(al_sym("unique"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
          sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("end")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("a"), al_sym("b")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("a"), int64_t{3})),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("b"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("lo"), al_sym("hi")),
              sexp(
                al_sym("u>"),
                al_sym("hi"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{6})
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_strbuf_copy_span",
            al_sym("sb"),
            al_sym("s"),
            al_sym("lo"),
            sexp(al_sym("-"), al_sym("hi"), al_sym("lo")),
            al_sym("unique")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_strbuf_push_slice",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("end"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_strbuf_push_slice",
        al_sym("sb"),
        al_sym("s"),
        al_sym("start"),
        al_sym("end"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_strbuf_push_slice",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("end"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
          sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("end")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("a"), al_sym("b")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("a"), int64_t{3})),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("b"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("lo"), al_sym("hi")),
              sexp(
                al_sym("u>"),
                al_sym("hi"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("count"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo"))),
              sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_strbuf_copy_span",
                al_sym("sb"),
                al_sym("s"),
                al_sym("lo"),
                al_sym("count"),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("wb")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{208}
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_strbuf_copy_span",
                  al_sym("sb"),
                  al_sym("s"),
                  al_sym("lo"),
                  al_sym("count"),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("count"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("sb"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                  sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
                    sexp(
                      al_sym("u>="),
                      sexp(al_sym("-"), al_sym("obj"), al_sym("ns")),
                      sexp(al_sym("-"), sexp(al_sym("tc-load"), al_sym("nursery-end")), al_sym("ns"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("not"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-base")), int64_t{0}),
                        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                        ),
                        sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                        sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                      )
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_strbuf_copy_span",
                      al_sym("sb"),
                      al_sym("s"),
                      al_sym("lo"),
                      al_sym("count"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
                  ),
                  sexp(
                    al_sym("cap"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("n"), al_sym("count")), al_sym("cap")),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_strbuf_copy_span",
                    al_sym("sb"),
                    al_sym("s"),
                    al_sym("lo"),
                    al_sym("count"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("count"), int64_t{32}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_strbuf_copy_long",
                    al_sym("sb"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}), al_sym("lo")),
                    sexp(al_sym("+"), al_sym("wb"), sexp(al_sym("+"), al_sym("n"), int64_t{19})),
                    al_sym("count"),
                    sexp(al_sym("+"), al_sym("n"), al_sym("count"))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("src"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}), al_sym("lo"))
                      )
                    ),
                    sexp(
                      al_sym("dst"),
                      al_sym("ptr"),
                      sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), al_sym("n"), int64_t{19}))
                    )
                  ),
                  al_sym("__cpy16_cnt__"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p"),
                    int64_t{3},
                    sexp(al_sym("+"), al_sym("n"), al_sym("count"))
                  ),
                  sexp(al_sym("ret"), al_sym("sb"))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 10 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_strbuf_push_i64` .. `rt_b_strbuf_to_str` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_10() {
  return al_list(
    al_list(
      al_sym("routine"),
      "rt_w1d_strbuf_push_i64",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("value"), al_sym("val")),
        sexp(al_sym("unique"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("x"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_i64", al_sym("value"))
          ),
          sexp(
            al_sym("neg"),
            al_sym("i64"),
            sexp(al_sym("if"), sexp(al_sym("<"), al_sym("x"), int64_t{0}), int64_t{1}, int64_t{0})
          ),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("x"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("x")),
              al_sym("x")
            )
          )
        ),
        al_list(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("m"), int64_t{100000000}),
          al_list(
            al_sym("let*"),
            al_list(
              al_list(al_sym("d"), al_sym("i64"), xa_air_rt_w1n_dlen8(al_sym("m"))),
              sexp(al_sym("count"), al_sym("i64"), sexp(al_sym("+"), al_sym("d"), al_sym("neg")))
            ),
            al_list(
              al_sym("let-mv"),
              sexp(sexp(al_sym("out"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
              sexp(
                al_sym("call"),
                "rt_w1d_strbuf_reserve",
                al_sym("sb"),
                al_sym("count"),
                al_sym("unique")
              ),
              al_list(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("p"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out")))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("n"), int64_t{19}),
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                  )
                ),
                xa_air_rt_w1n_put_d8(
                  sexp(
                    al_sym("ptr+"),
                    al_sym("p"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("n"), int64_t{19}), al_sym("neg"))
                  ),
                  al_sym("m"),
                  al_sym("d")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("p"),
                  int64_t{3},
                  sexp(al_sym("+"), al_sym("n"), al_sym("count"))
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            )
          ),
          al_list(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("m"), int64_t{10000000000000000LL}),
            al_list(
              al_sym("let*"),
              al_list(
                sexp(
                  al_sym("hi"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("umulh"), al_sym("m"), int64_t{-6067343680855748867LL}),
                    int64_t{26}
                  )
                ),
                sexp(
                  al_sym("lo"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("m"), sexp(al_sym("*"), al_sym("hi"), int64_t{100000000}))
                ),
                al_list(al_sym("hd"), al_sym("i64"), xa_air_rt_w1n_dlen8(al_sym("hi"))),
                sexp(
                  al_sym("count"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("hd"), int64_t{8}), al_sym("neg"))
                )
              ),
              al_list(
                al_sym("let-mv"),
                sexp(sexp(al_sym("out"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
                sexp(
                  al_sym("call"),
                  "rt_w1d_strbuf_reserve",
                  al_sym("sb"),
                  al_sym("count"),
                  al_sym("unique")
                ),
                al_list(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("p"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out")))
                    ),
                    sexp(
                      al_sym("dp"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("ptr+"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out"))),
                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("n"), int64_t{19}), al_sym("neg"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("p"),
                      sexp(al_sym("+"), al_sym("n"), int64_t{19}),
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                    )
                  ),
                  xa_air_rt_w1n_put_d8(al_sym("dp"), al_sym("hi"), al_sym("hd")),
                  al_list(
                    al_sym("let*"),
                    xa_air_rt_w1n_swar8_binds(al_sym("lo"), al_sym("dw_lo")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), al_sym("hd"), al_sym("dw_lo"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p"),
                    int64_t{3},
                    sexp(al_sym("+"), al_sym("n"), al_sym("count"))
                  ),
                  sexp(al_sym("ret"), al_sym("out"))
                )
              )
            ),
            al_list(
              al_sym("let*"),
              al_list(
                sexp(
                  al_sym("q1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("umulh"), al_sym("m"), int64_t{-6067343680855748867LL}),
                    int64_t{26}
                  )
                ),
                sexp(
                  al_sym("lo"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("m"), sexp(al_sym("*"), al_sym("q1"), int64_t{100000000}))
                ),
                sexp(
                  al_sym("top"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("umulh"), al_sym("q1"), int64_t{-6067343680855748867LL}),
                    int64_t{26}
                  )
                ),
                sexp(
                  al_sym("mid"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("q1"), sexp(al_sym("*"), al_sym("top"), int64_t{100000000}))
                ),
                sexp(
                  al_sym("td"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("top"), int64_t{100}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("top"), int64_t{10}),
                      int64_t{1},
                      int64_t{2}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("top"), int64_t{1000}),
                      int64_t{3},
                      int64_t{4}
                    )
                  )
                ),
                sexp(
                  al_sym("count"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("td"), int64_t{16}), al_sym("neg"))
                )
              ),
              al_list(
                al_sym("let-mv"),
                sexp(sexp(al_sym("out"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
                sexp(
                  al_sym("call"),
                  "rt_w1d_strbuf_reserve",
                  al_sym("sb"),
                  al_sym("count"),
                  al_sym("unique")
                ),
                al_list(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("p"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out")))
                    ),
                    sexp(
                      al_sym("dp"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("ptr+"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out"))),
                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("n"), int64_t{19}), al_sym("neg"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("p"),
                      sexp(al_sym("+"), al_sym("n"), int64_t{19}),
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                    )
                  ),
                  xa_air_rt_w1n_put_d8(al_sym("dp"), al_sym("top"), al_sym("td")),
                  al_list(
                    al_sym("let*"),
                    xa_air_rt_w1n_swar8_binds(al_sym("mid"), al_sym("dw_mid")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), al_sym("td"), al_sym("dw_mid"))
                  ),
                  al_list(
                    al_sym("let*"),
                    xa_air_rt_w1n_swar8_binds(al_sym("lo"), al_sym("dw_lo")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      sexp(al_sym("+"), al_sym("td"), int64_t{8}),
                      al_sym("dw_lo")
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p"),
                    int64_t{3},
                    sexp(al_sym("+"), al_sym("n"), al_sym("count"))
                  ),
                  sexp(al_sym("ret"), al_sym("out"))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_strbuf_push_i64",
      sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_strbuf_push_i64",
        al_sym("sb"),
        al_sym("x"),
        int64_t{0}
      )
    ),
    al_list(
      al_sym("routine"),
      "rt_fbip_strbuf_push_i64",
      sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(al_sym("wx"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb"))),
          sexp(al_sym("mode"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wx"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
            sexp(al_sym("=="), al_sym("mode"), int64_t{2})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_strbuf_push_i64",
            al_sym("sb"),
            al_sym("x"),
            int64_t{1}
          )
        ),
        al_list(
          al_sym("let"),
          sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("wb")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{208}
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_i64",
              al_sym("sb"),
              al_sym("x"),
              int64_t{1}
            )
          ),
          al_list(
            al_sym("let*"),
            sexp(
              sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("not"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("obj"), al_sym("ns")),
                    sexp(al_sym("u>="), al_sym("obj"), al_sym("ab")),
                    sexp(al_sym("u<"), al_sym("obj"), al_sym("ne"))
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("ab"), int64_t{0}),
                    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                      sexp(al_sym("=="), al_sym("mode"), int64_t{3})
                    ),
                    sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                    sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_strbuf_push_i64",
                al_sym("sb"),
                al_sym("x"),
                int64_t{1}
              )
            )
          ),
          al_list(
            al_sym("let*"),
            sexp(
              sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wx"), int64_t{3})),
              sexp(
                al_sym("neg"),
                al_sym("i64"),
                sexp(al_sym("if"), sexp(al_sym("<"), al_sym("v"), int64_t{0}), int64_t{1}, int64_t{0})
              ),
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("v"), int64_t{0}),
                  sexp(al_sym("-"), int64_t{0}, al_sym("v")),
                  al_sym("v")
                )
              ),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
              ),
              sexp(
                al_sym("cap"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11})
              )
            ),
            al_list(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("m"), int64_t{100000000}),
              al_list(
                al_sym("let*"),
                al_list(
                  al_list(al_sym("d"), al_sym("i64"), xa_air_rt_w1n_dlen8(al_sym("m"))),
                  sexp(al_sym("count"), al_sym("i64"), sexp(al_sym("+"), al_sym("d"), al_sym("neg")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("n"), al_sym("count")), al_sym("cap")),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_strbuf_push_i64",
                    al_sym("sb"),
                    al_sym("x"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("n"), int64_t{19}),
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                  )
                ),
                xa_air_rt_w1n_put_d8(
                  sexp(
                    al_sym("ptr+"),
                    al_sym("p"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("n"), int64_t{19}), al_sym("neg"))
                  ),
                  al_sym("m"),
                  al_sym("d")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("p"),
                  int64_t{3},
                  sexp(al_sym("+"), al_sym("n"), al_sym("count"))
                ),
                sexp(al_sym("ret"), al_sym("sb"))
              ),
              al_list(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("m"), int64_t{10000000000000000LL}),
                al_list(
                  al_sym("let*"),
                  al_list(
                    sexp(
                      al_sym("hi"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        sexp(al_sym("umulh"), al_sym("m"), int64_t{-6067343680855748867LL}),
                        int64_t{26}
                      )
                    ),
                    sexp(
                      al_sym("lo"),
                      al_sym("i64"),
                      sexp(al_sym("-"), al_sym("m"), sexp(al_sym("*"), al_sym("hi"), int64_t{100000000}))
                    ),
                    al_list(al_sym("hd"), al_sym("i64"), xa_air_rt_w1n_dlen8(al_sym("hi"))),
                    sexp(
                      al_sym("count"),
                      al_sym("i64"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("hd"), int64_t{8}), al_sym("neg"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("n"), al_sym("count")), al_sym("cap")),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_strbuf_push_i64",
                      al_sym("sb"),
                      al_sym("x"),
                      int64_t{1}
                    )
                  ),
                  al_list(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("dp"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("ptr+"),
                          al_sym("p"),
                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("n"), int64_t{19}), al_sym("neg"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("p"),
                        sexp(al_sym("+"), al_sym("n"), int64_t{19}),
                        sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                      )
                    ),
                    xa_air_rt_w1n_put_d8(al_sym("dp"), al_sym("hi"), al_sym("hd")),
                    al_list(
                      al_sym("let*"),
                      xa_air_rt_w1n_swar8_binds(al_sym("lo"), al_sym("dw_lo")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), al_sym("hd"), al_sym("dw_lo"))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      int64_t{3},
                      sexp(al_sym("+"), al_sym("n"), al_sym("count"))
                    ),
                    sexp(al_sym("ret"), al_sym("sb"))
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_strbuf_push_i64",
                  al_sym("sb"),
                  al_sym("x"),
                  int64_t{1}
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_strbuf_to_str",
      sexp(sexp(al_sym("sb"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_strbuf_err", al_sym("sb"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{208}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_strbuf_err", al_sym("sb"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("tailcall"), "rt_w1d_strbuf_to_str_slow", al_sym("sb"), al_sym("n"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{24}), int64_t{-8})
              ),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("n"), int64_t{65536}),
                sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
              ),
              sexp(al_sym("tailcall"), "rt_w1d_strbuf_to_str_slow", al_sym("sb"), al_sym("n"))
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
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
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
              sexp(al_sym("u>"), al_sym("n"), int64_t{32}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_str_fill_long",
                al_sym("cur"),
                sexp(al_sym("+"), al_sym("w"), int64_t{19}),
                al_sym("n")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("dst"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
                ),
                sexp(
                  al_sym("src"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), int64_t{19}))
                )
              ),
              al_sym("__cpy16_n__")
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
            )
          )
        )
      )
    )
  );
}

/// Part 11 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_b_strbuf_clear` .. `rt_w1d_bytes_find_byte_full` (3 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_11() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_strbuf_clear",
      sexp(sexp(al_sym("sb"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_strbuf_err", al_sym("sb"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{208}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_strbuf_err", al_sym("sb"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cap"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{11})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("cap"), int64_t{6}))
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_strbuf_alloc", al_sym("cap"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_strbuf_clear",
      sexp(sexp(al_sym("sb"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_strbuf_err", al_sym("sb"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{208}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_strbuf_err", al_sym("sb"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(al_sym("mode"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>="), al_sym("obj"), al_sym("ab")),
                  sexp(
                    al_sym("u<"),
                    sexp(al_sym("-"), al_sym("obj"), al_sym("ns")),
                    sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))
                  )
                ),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("ab"), int64_t{0}),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{3})
                  ),
                  sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                  sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{3}, int64_t{0}),
                sexp(al_sym("ret"), al_sym("sb"))
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1d_strbuf_clear_slow", al_sym("sb"))
          )
        )
      )
    )
  );
}

/// Part 12 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_bytes_find_byte_full`, `rt_w1d_bytes_skip_ws_full`, `rt_w1d_bytes_scan_atom_full` (3 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_12() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_bytes_find_byte_full",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("byte_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wstart"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("byte_v")))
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
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wstart"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{0})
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
            sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3})),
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
            sexp(
              al_sym("target"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3}), int64_t{255})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("pos"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("pos"), al_sym("slen")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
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
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                  sexp(
                    al_sym("f"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("start_pos"), al_sym("i64"), al_sym("pos")),
                  sexp(al_sym("lim"), al_sym("i64"), al_sym("slen"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("f"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
                    sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<="), al_sym("f"), int64_t{1048576}),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("+"), al_sym("start_pos"), sexp(al_sym("shl"), al_sym("f"), int64_t{6})),
                      al_sym("slen")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("lim"),
                    sexp(al_sym("+"), al_sym("start_pos"), sexp(al_sym("shl"), al_sym("f"), int64_t{6}))
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("pos"), al_sym("lim")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                      ),
                      al_sym("target")
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_sb_charge",
                        sexp(
                          al_sym("+"),
                          int64_t{1},
                          sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("pos"), al_sym("start_pos")), int64_t{6})
                        )
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("lim"), al_sym("slen")),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sb_charge",
                    sexp(al_sym("+"), al_sym("f"), int64_t{1})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sb_charge",
                    sexp(
                      al_sym("+"),
                      int64_t{1},
                      sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("slen"), al_sym("start_pos")), int64_t{6})
                    )
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                ),
                al_sym("target")
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
              )
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pos"), al_sym("slen")),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                ),
                al_sym("target")
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
              )
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("pos"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_find_byte_words",
                al_sym("sp"),
                al_sym("pos"),
                al_sym("slen"),
                al_sym("target")
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                  ),
                  al_sym("target")
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
            ),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_bytes_skip_ws_full",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("start"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wstart"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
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
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wstart"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3})),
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
            al_sym("if"),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("pos"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("pos"), al_sym("slen")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
              )
            )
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
              sexp(
                al_sym("lut"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_ws")))
              ),
              sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{7})),
              sexp(al_sym("lim4"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                  sexp(
                    al_sym("f"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("start_pos"), al_sym("i64"), al_sym("pos")),
                  sexp(al_sym("lim"), al_sym("i64"), al_sym("slen"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("f"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<="), al_sym("f"), int64_t{1048576}),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("+"), al_sym("start_pos"), sexp(al_sym("shl"), al_sym("f"), int64_t{6})),
                      al_sym("slen")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("lim"),
                    sexp(al_sym("+"), al_sym("start_pos"), sexp(al_sym("shl"), al_sym("f"), int64_t{6}))
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("pos"), al_sym("lim")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("c"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c"))
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("call-void"),
                          "rt_w1d_sb_charge",
                          sexp(
                            al_sym("+"),
                            int64_t{1},
                            sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("pos"), al_sym("start_pos")), int64_t{6})
                          )
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("lim"), al_sym("slen")),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sb_charge",
                    sexp(al_sym("+"), al_sym("f"), int64_t{1})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sb_charge",
                    sexp(
                      al_sym("+"),
                      int64_t{1},
                      sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("slen"), al_sym("start_pos")), int64_t{6})
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    al_sym("lut"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                    )
                  )
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
              )
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1})),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("lim8")),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), al_sym("ws"), int64_t{2}),
                        sexp(al_sym("+"), int64_t{16}, al_sym("pos"))
                      )
                    ),
                    int64_t{0}
                  ),
                  int64_t{2314885530818453536LL}
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{8}))
            ),
            al_sym("__lut4_eq__"),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c"))
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_bytes_scan_atom_full",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("start"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wstart"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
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
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wstart"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3})),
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
            al_sym("if"),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("pos"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("pos"), al_sym("slen")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
              )
            )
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
              sexp(
                al_sym("lut"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                  sexp(
                    al_sym("f"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("start_pos"), al_sym("i64"), al_sym("pos")),
                  sexp(al_sym("lim"), al_sym("i64"), al_sym("slen"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("f"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<="), al_sym("f"), int64_t{1048576}),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("+"), al_sym("start_pos"), sexp(al_sym("shl"), al_sym("f"), int64_t{6})),
                      al_sym("slen")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("lim"),
                    sexp(al_sym("+"), al_sym("start_pos"), sexp(al_sym("shl"), al_sym("f"), int64_t{6}))
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("pos"), al_sym("lim")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("c"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c"))
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("call-void"),
                          "rt_w1d_sb_charge",
                          sexp(
                            al_sym("+"),
                            int64_t{1},
                            sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("pos"), al_sym("start_pos")), int64_t{6})
                          )
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("lim"), al_sym("slen")),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sb_charge",
                    sexp(al_sym("+"), al_sym("f"), int64_t{1})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sb_charge",
                    sexp(
                      al_sym("+"),
                      int64_t{1},
                      sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("slen"), al_sym("start_pos")), int64_t{6})
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("lim4"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{3}))),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("lim4")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("c0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c0"))
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("c1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          al_sym("sp"),
                          sexp(al_sym("+"), al_sym("pos"), int64_t{1})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c1"))
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}), int64_t{3})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("c2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          al_sym("sp"),
                          sexp(al_sym("+"), al_sym("pos"), int64_t{2})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c2"))
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pos"), int64_t{2}), int64_t{3})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("c3"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          al_sym("sp"),
                          sexp(al_sym("+"), al_sym("pos"), int64_t{3})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c3"))
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pos"), int64_t{3}), int64_t{3})
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{4}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("c"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("lut"), al_sym("c"))
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
              )
            )
          )
        )
      )
    )
  );
}

/// Part 13 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_b_bytes_write_file`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_part_13() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_bytes_write_file",
      sexp(
        sexp(al_sym("data_v"), al_sym("val")),
        sexp(al_sym("path"), al_sym("val")),
        sexp(al_sym("mode"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_sb_chk_cap", int64_t{4}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("path"))),
            sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("data_v"))),
            sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mode")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{2}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wd"), int64_t{7}), int64_t{2})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_not_str"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{0}),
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
                al_sym("plen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{2})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("pbuf"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("-"), al_sym("wp"), int64_t{2}), int64_t{16})
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("plen")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("pbuf")),
                      al_sym("i")
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_err_nul"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("sar"), al_sym("wm"), int64_t{3}), int64_t{4095})
                ),
                sexp(
                  al_sym("oflags"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                    int64_t{526913},
                    int64_t{524865}
                  )
                ),
                sexp(
                  al_sym("fd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("openat"),
                    int64_t{-100},
                    al_sym("pbuf"),
                    al_sym("oflags"),
                    al_sym("m")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_err_io"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("fd"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
                      sexp(
                        al_sym("src"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("fd"), al_sym("st"))
                      ),
                      sexp(
                        al_sym("st_mode"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                          int64_t{0},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("and"), al_sym("st_mode"), int64_t{61440}),
                          int64_t{32768}
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                        sexp(al_sym("call-void"), "rt_err_io"),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("dlen"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wd"), int64_t{2})),
                        int64_t{8}
                      )
                    ),
                    sexp(
                      al_sym("dbuf"),
                      al_sym("i64"),
                      sexp(al_sym("+"), sexp(al_sym("-"), al_sym("wd"), int64_t{2}), int64_t{16})
                    ),
                    sexp(al_sym("off"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("off"), al_sym("dlen")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("rc"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sys"),
                            al_sym("write"),
                            al_sym("fd"),
                            sexp(al_sym("+"), al_sym("dbuf"), al_sym("off")),
                            sexp(al_sym("-"), al_sym("dlen"), al_sym("off"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
                        sexp(al_sym("continue"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                            int64_t{0},
                            int64_t{0}
                          ),
                          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                          sexp(al_sym("call-void"), "rt_err_io"),
                          sexp(al_sym("ret"), sexp(nullptr))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
                    )
                  ),
                  sexp(al_sym("sys-void"), al_sym("fchmod"), al_sym("fd"), al_sym("m")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                  sexp(al_sym("ret"), sexp(al_sym("true")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Checked overlapping byte-buffer append. Geometric copies always use disjoint initialized ranges.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_backref() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_backref_commit",
      sexp(
        sexp(al_sym("out"), al_sym("val")),
        sexp(al_sym("dist"), al_sym("i64")),
        sexp(al_sym("count"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out")))
          ),
          sexp(
            al_sym("dst"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), al_sym("n"), int64_t{19}))
          ),
          sexp(
            al_sym("src"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("dst"), sexp(al_sym("-"), int64_t{0}, al_sym("dist")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("dist"), int64_t{1}),
          sexp(
            al_sym("memset"),
            al_sym("dst"),
            sexp(al_sym("load"), al_sym("i8"), al_sym("src"), int64_t{0}),
            al_sym("count")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("made"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("count"), al_sym("dist")),
                  al_sym("count"),
                  al_sym("dist")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("made"), int64_t{16}),
              sexp(al_sym("memcpy"), al_sym("dst"), al_sym("src"), al_sym("made")),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("made"), int64_t{8}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dst"),
                    int64_t{0},
                    sexp(al_sym("load"), al_sym("i64"), al_sym("src"), int64_t{0})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dst"),
                    sexp(al_sym("-"), al_sym("made"), int64_t{8}),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("src"),
                      sexp(al_sym("-"), al_sym("made"), int64_t{8})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("made"), int64_t{4}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      al_sym("dst"),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i32"), al_sym("src"), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      al_sym("dst"),
                      sexp(al_sym("-"), al_sym("made"), int64_t{4}),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        al_sym("src"),
                        sexp(al_sym("-"), al_sym("made"), int64_t{4})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("made"), int64_t{2}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        al_sym("dst"),
                        int64_t{0},
                        sexp(al_sym("load"), al_sym("i16"), al_sym("src"), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("dst"),
                        sexp(al_sym("-"), al_sym("made"), int64_t{1}),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          al_sym("src"),
                          sexp(al_sym("-"), al_sym("made"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("dst"),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i8"), al_sym("src"), int64_t{0})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("made"), al_sym("count")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("left"), al_sym("i64"), sexp(al_sym("-"), al_sym("count"), al_sym("made"))),
                  sexp(
                    al_sym("take"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("left"), al_sym("made")),
                      al_sym("left"),
                      al_sym("made")
                    )
                  )
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("ptr+"), al_sym("dst"), al_sym("made")),
                  al_sym("dst"),
                  al_sym("take")
                ),
                sexp(al_sym("set!"), al_sym("made"), sexp(al_sym("+"), al_sym("made"), al_sym("take")))
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{3},
          sexp(al_sym("+"), al_sym("n"), al_sym("count"))
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_push_backref",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("distance"), al_sym("val")),
        sexp(al_sym("length"), al_sym("val")),
        sexp(al_sym("unique"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb"))),
          sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("distance"))),
          sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("length")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_strbuf_err", al_sym("sb"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{208}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_strbuf_err", al_sym("sb"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("dist"), al_sym("i64"), sexp(al_sym("sar"), al_sym("d"), int64_t{3})),
              sexp(al_sym("count"), al_sym("i64"), sexp(al_sym("sar"), al_sym("k"), int64_t{3})),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("or"), al_sym("d"), al_sym("k")), int64_t{7}),
                  int64_t{0}
                ),
                sexp(al_sym("<="), al_sym("dist"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("dist"), al_sym("n")),
                sexp(al_sym("<"), al_sym("count"), int64_t{0})
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("count"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("sb"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("unique"), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("u<="),
                  sexp(al_sym("+"), al_sym("n"), al_sym("count")),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11})
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_w1d_strbuf_writable", al_sym("sb")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_strbuf_backref_commit",
                al_sym("sb"),
                al_sym("dist"),
                al_sym("count"),
                al_sym("n")
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("out"), al_sym("val")), sexp(al_sym("used"), al_sym("i64"))),
              sexp(
                al_sym("call"),
                "rt_w1d_strbuf_reserve",
                al_sym("sb"),
                al_sym("count"),
                al_sym("unique")
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_strbuf_backref_commit",
                al_sym("out"),
                al_sym("dist"),
                al_sym("count"),
                al_sym("used")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_strbuf_push_backref",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("distance"), al_sym("val")),
        sexp(al_sym("length"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_strbuf_push_backref",
        al_sym("sb"),
        al_sym("distance"),
        al_sym("length"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_backref_short",
      sexp(
        sexp(al_sym("p"), al_sym("ptr")),
        sexp(al_sym("dist"), al_sym("i64")),
        sexp(al_sym("count"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("dst"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), al_sym("n"), int64_t{19}))
          ),
          sexp(
            al_sym("src"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("dst"), sexp(al_sym("-"), int64_t{0}, al_sym("dist")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("dist"), int64_t{8}),
            sexp(al_sym(">="), al_sym("count"), int64_t{8})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dst"),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), al_sym("src"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dst"),
              sexp(al_sym("-"), al_sym("count"), int64_t{8}),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("src"),
                sexp(al_sym("-"), al_sym("count"), int64_t{8})
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("dst"),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i32"), al_sym("src"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("dst"),
              sexp(al_sym("-"), al_sym("count"), int64_t{4}),
              sexp(
                al_sym("load"),
                al_sym("i32"),
                al_sym("src"),
                sexp(al_sym("-"), al_sym("count"), int64_t{4})
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{3},
          sexp(al_sym("+"), al_sym("n"), al_sym("count"))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_backref_wide",
      sexp(
        sexp(al_sym("p"), al_sym("ptr")),
        sexp(al_sym("dist"), al_sym("i64")),
        sexp(al_sym("count"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("dst"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), al_sym("n"), int64_t{19}))
          ),
          sexp(
            al_sym("src"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("dst"), sexp(al_sym("-"), int64_t{0}, al_sym("dist")))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("dst"),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("src"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("dst"),
          int64_t{8},
          sexp(al_sym("load"), al_sym("i64"), al_sym("src"), int64_t{8})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("count"), int64_t{16}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dst"),
              int64_t{16},
              sexp(al_sym("load"), al_sym("i64"), al_sym("src"), int64_t{16})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dst"),
              int64_t{24},
              sexp(al_sym("load"), al_sym("i64"), al_sym("src"), int64_t{24})
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{3},
          sexp(al_sym("+"), al_sym("n"), al_sym("count"))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_strbuf_push_backref",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("distance"), al_sym("val")),
        sexp(al_sym("length"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb"))),
          sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("distance"))),
          sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("length"))),
          sexp(al_sym("dist"), al_sym("i64"), sexp(al_sym("sar"), al_sym("d"), int64_t{3})),
          sexp(al_sym("count"), al_sym("i64"), sexp(al_sym("sar"), al_sym("k"), int64_t{3})),
          sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u<="), sexp(al_sym("-"), al_sym("count"), int64_t{4}), int64_t{28}),
            sexp(al_sym(">="), al_sym("dist"), int64_t{4}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("d"), al_sym("k")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
                sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
              ),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-base")), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                ),
                sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-bump")))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{208}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
                  ),
                  sexp(
                    al_sym("cap"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11})
                  ),
                  sexp(
                    al_sym("wide"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<="), al_sym("count"), int64_t{16}),
                      int64_t{16},
                      int64_t{32}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<="), al_sym("dist"), al_sym("n")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">="), al_sym("dist"), int64_t{16}),
                        sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("n"), al_sym("wide")), al_sym("cap"))
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("call-void"),
                          "rt_w1d_strbuf_backref_wide",
                          al_sym("p"),
                          al_sym("dist"),
                          al_sym("count"),
                          al_sym("n")
                        ),
                        sexp(al_sym("ret"), al_sym("sb"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("<="), al_sym("count"), int64_t{16}),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym(">="), al_sym("dist"), int64_t{8}),
                          sexp(al_sym("<="), al_sym("count"), int64_t{8})
                        ),
                        sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("n"), al_sym("count")), al_sym("cap"))
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("call-void"),
                          "rt_w1d_strbuf_backref_short",
                          al_sym("p"),
                          al_sym("dist"),
                          al_sym("count"),
                          al_sym("n")
                        ),
                        sexp(al_sym("ret"), al_sym("sb"))
                      )
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_strbuf_push_backref",
          al_sym("sb"),
          al_sym("distance"),
          al_sym("length"),
          int64_t{1}
        )
      )
    )
  );
}

/// Slicing-by-8 Castagnoli CRC32C and bulk bytes <-> packed typed-vector routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_crc_pvec() {
  return xa_air_rt_w1d_concat(
    al_list(
      sexp(
        sexp(
          al_sym("routine"),
          "rt_b_bytes_crc32c",
          sexp(
            sexp(al_sym("src"), al_sym("val")),
            sexp(al_sym("start_v"), al_sym("val")),
            sexp(al_sym("len_v"), al_sym("val"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src"))),
              sexp(al_sym("w0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start_v"))),
              sexp(al_sym("w1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("len_v"))),
              sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ws"), int64_t{7})),
              sexp(al_sym("slen"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("base"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("slen"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
                ),
                sexp(al_sym("set!"), al_sym("base"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}))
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
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-5}),
                      int64_t{248}
                    ),
                    int64_t{248}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("slen"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{3})
                  ),
                  sexp(al_sym("set!"), al_sym("base"), sexp(al_sym("+"), al_sym("ws"), int64_t{11}))
                ),
                sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w0"), int64_t{7}), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w1"), int64_t{7}), int64_t{0})
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("st"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w0"), int64_t{3})),
                sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w1"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("st"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("st"), al_sym("slen")),
                  sexp(al_sym(">"), al_sym("n"), sexp(al_sym("-"), al_sym("slen"), al_sym("st")))
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("n"), int64_t{6}))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_crc32c_raw",
                      int64_t{0},
                      sexp(al_sym("+"), al_sym("base"), al_sym("st")),
                      al_sym("n")
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("c"), int64_t{4294967295LL}), int64_t{3})
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_bytes_to_pvec",
          sexp(
            sexp(al_sym("src"), al_sym("val")),
            sexp(al_sym("boff_v"), al_sym("val")),
            sexp(al_sym("cnt_v"), al_sym("val")),
            sexp(al_sym("subtag"), al_sym("i64")),
            sexp(al_sym("shift"), al_sym("i64")),
            sexp(al_sym("maxc"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ws0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src"))),
              sexp(al_sym("w0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("boff_v"))),
              sexp(al_sym("w1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cnt_v"))),
              sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ws0"), int64_t{7})),
              sexp(al_sym("slen"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("poff"), al_sym("i64"), int64_t{14})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
              sexp(
                al_sym("set!"),
                al_sym("slen"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws0")), int64_t{6})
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
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ws0")),
                        int64_t{-5}
                      ),
                      int64_t{248}
                    ),
                    int64_t{248}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("slen"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws0")), int64_t{3})
                  ),
                  sexp(al_sym("set!"), al_sym("poff"), int64_t{11})
                ),
                sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w0"), int64_t{7}), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w1"), int64_t{7}), int64_t{0})
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("boff"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w0"), int64_t{3})),
                sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w1"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("boff"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("cnt"), al_sym("maxc"))
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nbytes"),
                    al_sym("i64"),
                    sexp(al_sym("shl"), al_sym("cnt"), al_sym("shift"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym(">"), al_sym("boff"), al_sym("slen")),
                    sexp(al_sym(">"), al_sym("nbytes"), sexp(al_sym("-"), al_sym("slen"), al_sym("boff")))
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sb_charge",
                    sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("nbytes"), int64_t{6}))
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
                        sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("nbytes")), int64_t{7}),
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
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), al_sym("subtag"))
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("cnt")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("nbytes"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("p"), sexp(al_sym("-"), al_sym("totb"), int64_t{8}))
                        ),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("ws1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src")))),
                        sexp(
                          al_sym("memcpy"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("ws1"), al_sym("poff")), al_sym("boff"))
                          ),
                          al_sym("nbytes")
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
                  )
                )
              )
            )
          )
        )
      ),
      xa_air_rt_sub_rows(
        sexp(
          al_sym("routine"),
          al_sym("__nm__"),
          sexp(
            sexp(al_sym("src"), al_sym("val")),
            sexp(al_sym("boff_v"), al_sym("val")),
            sexp(al_sym("cnt_v"), al_sym("val"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_bytes_to_pvec",
            al_sym("src"),
            al_sym("boff_v"),
            al_sym("cnt_v"),
            al_sym("__sub__"),
            al_sym("__sh__"),
            al_sym("__max__")
          )
        ),
        sexp(al_sym("__nm__"), al_sym("__sub__"), al_sym("__sh__"), al_sym("__max__")),
        sexp(
          sexp("rt_b_bytes_to_i64_vec", int64_t{136}, int64_t{3}, int64_t{8388608}),
          sexp("rt_b_bytes_to_f64_vec", int64_t{56}, int64_t{3}, int64_t{8388608}),
          sexp("rt_b_bytes_to_i32_vec", int64_t{184}, int64_t{2}, int64_t{16777216}),
          sexp("rt_b_bytes_to_f32_vec", int64_t{88}, int64_t{2}, int64_t{16777216})
        ),
        nullptr
      ),
      sexp(
        sexp(
          al_sym("routine"),
          "rt_b_bytes_from_tvec",
          sexp(
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("start_v"), al_sym("val")),
            sexp(al_sym("cnt_v"), al_sym("val"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("wv0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
              sexp(al_sym("w0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start_v"))),
              sexp(al_sym("w1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cnt_v")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv0"), int64_t{7}), int64_t{5}),
              sexp(al_sym("tailcall"), "rt_w1d_err_len_type_val", al_sym("v"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sub"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("wv0")),
                      int64_t{-5}
                    ),
                    int64_t{248}
                  )
                ),
                sexp(al_sym("sh"), al_sym("i64"), int64_t{-1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{136})
                ),
                sexp(al_sym("set!"), al_sym("sh"), int64_t{3})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{184})
                ),
                sexp(al_sym("set!"), al_sym("sh"), int64_t{2})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
                sexp(al_sym("set!"), al_sym("sh"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("sh"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_w1d_err_len_type_val", al_sym("v"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w0"), int64_t{7}), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w1"), int64_t{7}), int64_t{0})
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("st"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w0"), int64_t{3})),
                  sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w1"), int64_t{3})),
                  sexp(
                    al_sym("vlen"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv0")), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("st"), int64_t{0}),
                    sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("st"), al_sym("vlen")),
                    sexp(al_sym(">"), al_sym("cnt"), sexp(al_sym("-"), al_sym("vlen"), al_sym("st")))
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cnt"), al_sym("sh")))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("nbytes"), int64_t{67108864}),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_sb_charge",
                      sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("nbytes"), int64_t{6}))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("out"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_str_alloc_any", al_sym("nbytes"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("nbytes"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(al_sym("wv1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
                          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("out")))
                        ),
                        sexp(
                          al_sym("memcpy"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wo"), int64_t{14})),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("+"), al_sym("wv1"), int64_t{11}),
                              sexp(al_sym("shl"), al_sym("st"), al_sym("sh"))
                            )
                          ),
                          al_sym("nbytes")
                        )
                      )
                    ),
                    sexp(al_sym("ret"), al_sym("out"))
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

/// Fused AVX2 affine-scaled multiplication `a * (1 + alpha * b)`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_fma() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_mul_add1",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("alpha_v"), al_sym("val"))
      ),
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
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wa"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wb"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("alpha"),
              al_sym("f64"),
              sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("alpha_v"))
            ),
            sexp(
              al_sym("na"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("a"))),
                int64_t{3}
              )
            ),
            sexp(
              al_sym("nb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
                int64_t{3}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("na"), al_sym("nb")),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("na"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("na"), int64_t{3}))
              ),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
              sexp(
                al_sym("pa"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{11})
                )
              ),
              sexp(
                al_sym("pb"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{11})
                )
              ),
              sexp(
                al_sym("pd"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("na")),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("x86-64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1x_f64_mul_add1_avx",
                      al_sym("pa"),
                      al_sym("pb"),
                      al_sym("pd"),
                      al_sym("na"),
                      al_sym("alpha"),
                      1.0
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("na")),
                sexp(
                  al_sym("storex"),
                  al_sym("f64"),
                  al_sym("pd"),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0},
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("loadx"), al_sym("f64"), al_sym("pa"), al_sym("i"), int64_t{8}, int64_t{0}),
                    sexp(
                      al_sym("fadd"),
                      1.0,
                      sexp(
                        al_sym("fmul"),
                        al_sym("alpha"),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("pb"), al_sym("i"), int64_t{8}, int64_t{0})
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_scatter_add2",
      sexp(
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("va"), al_sym("val")),
        sexp(al_sym("vb"), al_sym("val")),
        sexp(al_sym("lo_v"), al_sym("val")),
        sexp(al_sym("hi_v"), al_sym("val")),
        sexp(al_sym("nb_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("va"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("vb"))),
          sexp(al_sym("wlo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lo_v"))),
          sexp(al_sym("whi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hi_v"))),
          sexp(al_sym("wnb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nb_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("wi"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wa"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wb"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wlo"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("whi"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wnb"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ni"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{3})
            ),
            sexp(
              al_sym("na"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
            ),
            sexp(
              al_sym("nbv"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
            ),
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wlo"), int64_t{3})),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("whi"), int64_t{3})),
            sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wnb"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
              sexp(al_sym("<"), al_sym("hi"), al_sym("lo")),
              sexp(al_sym(">"), al_sym("hi"), al_sym("ni")),
              sexp(al_sym(">"), al_sym("hi"), al_sym("na")),
              sexp(al_sym(">"), al_sym("hi"), al_sym("nbv")),
              sexp(al_sym("<"), al_sym("nb"), int64_t{0}),
              sexp(al_sym(">"), al_sym("nb"), int64_t{1048576})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  int64_t{1},
                  sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")), int64_t{5})
                ),
                sexp(al_sym("shr"), al_sym("nb"), int64_t{2})
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("nb"), int64_t{3}))
              ),
              sexp(al_sym("pa"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pa")),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pa")),
              int64_t{8},
              al_sym("nb")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nb"), int64_t{0}),
              sexp(
                al_sym("memset"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pa"), int64_t{16})),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                sexp(al_sym("shl"), al_sym("nb"), int64_t{3})
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("da_v"),
                  al_sym("val"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("pa"), int64_t{5}))
                ),
                sexp(al_sym("pb"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pb")),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pb")),
                int64_t{8},
                al_sym("nb")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nb"), int64_t{0}),
                sexp(
                  al_sym("memset"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pb"), int64_t{16})),
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                  sexp(al_sym("shl"), al_sym("nb"), int64_t{3})
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("db_v"),
                    al_sym("val"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("pb"), int64_t{5}))
                  ),
                  sexp(
                    al_sym("ip"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("idx")), int64_t{11})
                    )
                  ),
                  sexp(
                    al_sym("vap"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("va")), int64_t{11})
                    )
                  ),
                  sexp(
                    al_sym("vbp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("vb")), int64_t{11})
                    )
                  ),
                  sexp(
                    al_sym("dap"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("da_v")), int64_t{11})
                    )
                  ),
                  sexp(
                    al_sym("dbp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("db_v")), int64_t{11})
                    )
                  ),
                  sexp(al_sym("i"), al_sym("i64"), al_sym("lo"))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("g"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("ip"), al_sym("i"), int64_t{4}, int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("g"), al_sym("nb")),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("storex"),
                          al_sym("f64"),
                          al_sym("dap"),
                          al_sym("g"),
                          int64_t{8},
                          int64_t{0},
                          sexp(
                            al_sym("fadd"),
                            sexp(al_sym("loadx"), al_sym("f64"), al_sym("dap"), al_sym("g"), int64_t{8}, int64_t{0}),
                            sexp(al_sym("loadx"), al_sym("f64"), al_sym("vap"), al_sym("i"), int64_t{8}, int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("f64"),
                          al_sym("dbp"),
                          al_sym("g"),
                          int64_t{8},
                          int64_t{0},
                          sexp(
                            al_sym("fadd"),
                            sexp(al_sym("loadx"), al_sym("f64"), al_sym("dbp"), al_sym("g"), int64_t{8}, int64_t{0}),
                            sexp(al_sym("loadx"), al_sym("f64"), al_sym("vbp"), al_sym("i"), int64_t{8}, int64_t{0})
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("call"), "rt_b_cons", al_sym("da_v"), al_sym("db_v")))
              )
            )
          )
        )
      )
    )
  );
}

/// Branchless SelectionVector i32 range filter & indexed f64 dot product (pure, portable).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_sel2() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_filter_sel",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("sel"), al_sym("val")),
        sexp(al_sym("mn_v"), al_sym("val")),
        sexp(al_sym("mx_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sel"))),
          sexp(al_sym("wmn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mn_v"))),
          sexp(al_sym("wmx"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mx_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("wv"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("ws"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wmn"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wmx"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("vn"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{3})
            ),
            sexp(
              al_sym("sn"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{3})
            ),
            sexp(al_sym("mn"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wmn"), int64_t{3})),
            sexp(al_sym("mx"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wmx"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("sn"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("sn"), int64_t{0}),
              sexp(al_sym(">"), al_sym("mn"), al_sym("mx"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16})),
                sexp(al_sym("pp0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p0")))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp0"),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), int64_t{16}, int64_t{8}), int64_t{184})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp0"), int64_t{8}, int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p0"), int64_t{5}))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("span"), al_sym("i64"), sexp(al_sym("-"), al_sym("mx"), al_sym("mn")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("sn"), int64_t{4096}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("sbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16388})),
                  sexp(al_sym("sbuf_i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("sbuf"))),
                  sexp(
                    al_sym("vp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11})
                    )
                  ),
                  sexp(
                    al_sym("sp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("sel")), int64_t{11})
                    )
                  ),
                  sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), al_sym("sn")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("r"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("j"), int64_t{4}, int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("r"), al_sym("vn")),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("x"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("r"), int64_t{4}, int64_t{0})
                          )
                        )
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("i32"),
                        al_sym("sbuf"),
                        al_sym("k"),
                        int64_t{4},
                        int64_t{0},
                        sexp(al_sym("trunc"), al_sym("i32"), al_sym("r"))
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("k"),
                        sexp(
                          al_sym("+"),
                          al_sym("k"),
                          sexp(
                            al_sym("select"),
                            sexp(al_sym("u<="), sexp(al_sym("-"), al_sym("x"), al_sym("mn")), al_sym("span")),
                            int64_t{1},
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("k"), int64_t{2})),
                    sexp(
                      al_sym("totb"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("nb")), int64_t{7}),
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
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{184})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("k")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("nb"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("p"), sexp(al_sym("-"), al_sym("totb"), int64_t{8}))
                        ),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
                        sexp(al_sym("i64->ptr"), al_sym("sbuf_i")),
                        al_sym("nb")
                      )
                    )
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
                  sexp(
                    al_sym("vp0"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11})
                    )
                  ),
                  sexp(
                    al_sym("sp0"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("sel")), int64_t{11})
                    )
                  ),
                  sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("k_tot"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), al_sym("sn")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("r"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp0"), al_sym("j"), int64_t{4}, int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("r"), al_sym("vn")),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("k_tot"),
                      sexp(
                        al_sym("+"),
                        al_sym("k_tot"),
                        sexp(
                          al_sym("select"),
                          sexp(
                            al_sym("u<="),
                            sexp(
                              al_sym("-"),
                              sexp(
                                al_sym("sext"),
                                al_sym("i64"),
                                sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp0"), al_sym("r"), int64_t{4}, int64_t{0})
                              ),
                              al_sym("mn")
                            ),
                            al_sym("span")
                          ),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("k_tot"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16})),
                      sexp(al_sym("pp0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p0")))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("pp0"),
                      int64_t{0},
                      sexp(al_sym("or"), sexp(al_sym("shl"), int64_t{16}, int64_t{8}), int64_t{184})
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("pp0"), int64_t{8}, int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p0"), int64_t{5}))
                    )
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
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("k_tot"), int64_t{2})),
                          int64_t{7}
                        ),
                        int64_t{-8}
                      )
                    ),
                    sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
                    sexp(
                      al_sym("vp"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11})
                      )
                    ),
                    sexp(
                      al_sym("sp"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("sel")), int64_t{11})
                      )
                    ),
                    sexp(
                      al_sym("dp"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
                    ),
                    sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    int64_t{0},
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{184})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("k_tot")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("p"), sexp(al_sym("-"), al_sym("totb"), int64_t{8}))
                    ),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("j"), al_sym("sn")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("r"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("j"), int64_t{4}, int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("x"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("r"), int64_t{4}, int64_t{0})
                          )
                        )
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("i32"),
                        al_sym("dp"),
                        al_sym("k"),
                        int64_t{4},
                        int64_t{0},
                        sexp(al_sym("trunc"), al_sym("i32"), al_sym("r"))
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("k"),
                        sexp(
                          al_sym("+"),
                          al_sym("k"),
                          sexp(
                            al_sym("select"),
                            sexp(al_sym("u<="), sexp(al_sym("-"), al_sym("x"), al_sym("mn")), al_sym("span")),
                            int64_t{1},
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("k"), al_sym("k_tot")),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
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
      "rt_b_f64_vec_dot_sel",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("sel"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sel")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wa"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wb"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("ws"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("na"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
            ),
            sexp(
              al_sym("nb"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
            ),
            sexp(
              al_sym("sn"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("sn"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ap"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), int64_t{11}))
              ),
              sexp(
                al_sym("bp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), int64_t{11}))
              ),
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{11}))
              ),
              sexp(
                al_sym("lim"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("<"), al_sym("na"), al_sym("nb")),
                  al_sym("na"),
                  al_sym("nb")
                )
              ),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("acc"), al_sym("f64"), 0.0)
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), al_sym("sn")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("r"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("j"), int64_t{4}, int64_t{0})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("r"), al_sym("lim")),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(
                    al_sym("fadd"),
                    al_sym("acc"),
                    sexp(
                      al_sym("fmul"),
                      sexp(al_sym("loadx"), al_sym("f64"), al_sym("ap"), al_sym("r"), int64_t{8}, int64_t{0}),
                      sexp(al_sym("loadx"), al_sym("f64"), al_sym("bp"), al_sym("r"), int64_t{8}, int64_t{0})
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_f64_box", al_sym("acc")))
          )
        )
      )
    )
  );
}

/// Composable packed-bitmask filter & masked dot-product kernels (1 bit/row, AVX2-accelerated, pure, portable).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_mask() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_mask_range",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("lo_v"), al_sym("val")),
        sexp(al_sym("hi_v"), al_sym("val")),
        sexp(al_sym("mn_v"), al_sym("val")),
        sexp(al_sym("mx_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("wlo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lo_v"))),
          sexp(al_sym("whi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hi_v"))),
          sexp(al_sym("wmn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mn_v"))),
          sexp(al_sym("wmx"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mx_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("wv"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wlo"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("whi"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wmn"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wmx"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{3})
            ),
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wlo"), int64_t{3})),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("whi"), int64_t{3})),
            sexp(al_sym("mn"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wmn"), int64_t{3})),
            sexp(al_sym("mx"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wmx"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
              sexp(al_sym("<"), al_sym("hi"), al_sym("lo")),
              sexp(al_sym(">"), al_sym("hi"), al_sym("n"))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("mn"), int64_t{-2147483648}),
              sexp(al_sym(">"), al_sym("mn"), int64_t{2147483647}),
              sexp(al_sym("<"), al_sym("mx"), int64_t{-2147483648}),
              sexp(al_sym(">"), al_sym("mx"), int64_t{2147483647})
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_i32_rng_val")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo"))),
              sexp(
                al_sym("nb"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("cnt"), int64_t{7}), int64_t{3})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("cnt"), int64_t{5}))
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
                    sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("nb")), int64_t{7}),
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
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{248})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("nb")),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nb"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("p"), sexp(al_sym("-"), al_sym("totb"), int64_t{8}))
                  ),
                  int64_t{0},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("mn"), al_sym("mx"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("nb"), int64_t{0}),
                    sexp(
                      al_sym("memset"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                      al_sym("nb")
                    )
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
                  sexp(
                    al_sym("vp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11})
                    )
                  ),
                  sexp(
                    al_sym("dp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(
                    al_sym("x86-64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                          int64_t{0}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("call-void"),
                          "rt_w1x_i32_mask_range_avx",
                          al_sym("vp"),
                          al_sym("dp"),
                          al_sym("lo"),
                          al_sym("hi"),
                          al_sym("mn"),
                          al_sym("mx")
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("span"), al_sym("i64"), sexp(al_sym("-"), al_sym("mx"), al_sym("mn"))),
                    sexp(al_sym("bi"), al_sym("i64"), int64_t{0}),
                    sexp(al_sym("off"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("off"), al_sym("cnt")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("b"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("bit"), al_sym("i64"), int64_t{0}),
                        sexp(
                          al_sym("lim"),
                          al_sym("i64"),
                          sexp(
                            al_sym("select"),
                            sexp(al_sym("<"), sexp(al_sym("+"), al_sym("off"), int64_t{8}), al_sym("cnt")),
                            sexp(al_sym("+"), al_sym("off"), int64_t{8}),
                            al_sym("cnt")
                          )
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), sexp(al_sym("+"), al_sym("off"), al_sym("bit")), al_sym("lim")),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("u<="),
                            sexp(
                              al_sym("-"),
                              sexp(
                                al_sym("sext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("i32"),
                                  al_sym("vp"),
                                  sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("+"), al_sym("off"), al_sym("bit"))),
                                  int64_t{4},
                                  int64_t{0}
                                )
                              ),
                              al_sym("mn")
                            ),
                            al_sym("span")
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("b"),
                            sexp(al_sym("or"), al_sym("b"), sexp(al_sym("shl"), int64_t{1}, al_sym("bit")))
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("bit"), sexp(al_sym("+"), al_sym("bit"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("i8"),
                        al_sym("dp"),
                        al_sym("bi"),
                        int64_t{1},
                        int64_t{0},
                        sexp(al_sym("trunc"), al_sym("i8"), al_sym("b"))
                      ),
                      sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1})),
                      sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{8}))
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// 64-bit word ctz f64 mask helpers (range & lt) and public f64-vec-mask-filter dispatcher.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_mask_f64() {
  return al_append(xa_air_rt_sub_rows(
    sexp(
      al_sym("routine"),
      al_sym("__nm__"),
      al_sym("__params__"),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            al_sym("__avx__")
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("bi"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("nb8"), al_sym("i64"), sexp(al_sym("and"), al_sym("nb"), int64_t{-8}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("bi"), al_sym("nb8")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mw"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("mp")), al_sym("bi"))
                  ),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mw"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("dp")), al_sym("bi"))
                ),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("base"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("bi"), int64_t{3}))
                  ),
                  sexp(al_sym("ow"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("tz"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("mw"))),
                      sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("tz")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("idx"), al_sym("vn")),
                      sexp(al_sym("tailcall"), "rt_prim_oob")
                    ),
                    al_sym("__w_step__"),
                    sexp(
                      al_sym("set!"),
                      al_sym("mw"),
                      sexp(al_sym("and"), al_sym("mw"), sexp(al_sym("-"), al_sym("mw"), int64_t{1}))
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("dp")), al_sym("bi"))
                  ),
                  int64_t{0},
                  al_sym("ow")
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{8}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("bi"), al_sym("nb")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mb"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i8"), al_sym("mp"), al_sym("bi"), int64_t{1}, int64_t{0})
                )
              ),
              sexp(
                al_sym("base"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("bi"), int64_t{3}))
              ),
              sexp(al_sym("ob"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("mb"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("tz"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("mb"))),
                  sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("tz")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("idx"), al_sym("vn")),
                  sexp(al_sym("tailcall"), "rt_prim_oob")
                ),
                al_sym("__b_step__"),
                sexp(
                  al_sym("set!"),
                  al_sym("mb"),
                  sexp(al_sym("and"), al_sym("mb"), sexp(al_sym("-"), al_sym("mb"), int64_t{1}))
                )
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("i8"),
              al_sym("dp"),
              al_sym("bi"),
              int64_t{1},
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("ob"))
            )
          ),
          sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("__nm__"),
      al_sym("__params__"),
      al_sym("__avx__"),
      al_sym("__w_step__"),
      al_sym("__b_step__")
    ),
    sexp(
      sexp(
        "rt_w1d_f64_mask_range",
        sexp(
          sexp(al_sym("vp"), al_sym("ptr")),
          sexp(al_sym("mp"), al_sym("ptr")),
          sexp(al_sym("dp"), al_sym("ptr")),
          sexp(al_sym("lo"), al_sym("i64")),
          sexp(al_sym("vn"), al_sym("i64")),
          sexp(al_sym("nb"), al_sym("i64")),
          sexp(al_sym("mn"), al_sym("f64")),
          sexp(al_sym("mx"), al_sym("f64"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1x_f64_mask_range_avx",
          al_sym("vp"),
          al_sym("mp"),
          al_sym("dp"),
          al_sym("lo"),
          al_sym("vn"),
          al_sym("nb"),
          al_sym("mn"),
          al_sym("mx")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("x"),
              al_sym("f64"),
              sexp(
                al_sym("loadx"),
                al_sym("f64"),
                al_sym("vp"),
                al_sym("idx"),
                int64_t{8},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("ok"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("f>="), al_sym("x"), al_sym("mn")),
                  int64_t{1},
                  int64_t{0}
                ),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("f<="), al_sym("x"), al_sym("mx")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("ow"),
            sexp(al_sym("or"), al_sym("ow"), sexp(al_sym("shl"), al_sym("ok"), al_sym("tz")))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("x"),
              al_sym("f64"),
              sexp(
                al_sym("loadx"),
                al_sym("f64"),
                al_sym("vp"),
                al_sym("idx"),
                int64_t{8},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("ob"),
            sexp(
              al_sym("or"),
              al_sym("ob"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("f>="), al_sym("x"), al_sym("mn")),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("f<="), al_sym("x"), al_sym("mx")),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                al_sym("tz")
              )
            )
          )
        )
      ),
      sexp(
        "rt_w1d_f64_mask_lt",
        sexp(
          sexp(al_sym("vp"), al_sym("ptr")),
          sexp(al_sym("mp"), al_sym("ptr")),
          sexp(al_sym("dp"), al_sym("ptr")),
          sexp(al_sym("lo"), al_sym("i64")),
          sexp(al_sym("vn"), al_sym("i64")),
          sexp(al_sym("nb"), al_sym("i64")),
          sexp(al_sym("mx"), al_sym("f64"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1x_f64_mask_lt_avx",
          al_sym("vp"),
          al_sym("mp"),
          al_sym("dp"),
          al_sym("lo"),
          al_sym("vn"),
          al_sym("nb"),
          al_sym("mx")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ok"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("f<"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("vp"),
                    al_sym("idx"),
                    int64_t{8},
                    int64_t{0}
                  ),
                  al_sym("mx")
                ),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("ow"),
            sexp(al_sym("or"), al_sym("ow"), sexp(al_sym("shl"), al_sym("ok"), al_sym("tz")))
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("ob"),
          sexp(
            al_sym("or"),
            al_sym("ob"),
            sexp(
              al_sym("shl"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("f<"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("vp"),
                    al_sym("idx"),
                    int64_t{8},
                    int64_t{0}
                  ),
                  al_sym("mx")
                ),
                int64_t{1},
                int64_t{0}
              ),
              al_sym("tz")
            )
          )
        )
      )
    ),
    nullptr
  ), sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_mask_filter",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("mask"), al_sym("val")),
        sexp(al_sym("lo_v"), al_sym("val")),
        sexp(al_sym("op_v"), al_sym("val")),
        sexp(al_sym("mn_v"), al_sym("val")),
        sexp(al_sym("mx_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mask"))),
          sexp(al_sym("wlo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lo_v"))),
          sexp(al_sym("wop"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("op_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wv"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wm")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("wm"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wlo"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wop"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("mn"),
              al_sym("f64"),
              sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("mn_v"))
            ),
            sexp(
              al_sym("mx"),
              al_sym("f64"),
              sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("mx_v"))
            ),
            sexp(
              al_sym("vn"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
                int64_t{3}
              )
            ),
            sexp(
              al_sym("nb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("mask"))),
                int64_t{3}
              )
            ),
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wlo"), int64_t{3})),
            sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wop"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
              sexp(al_sym(">"), al_sym("lo"), al_sym("vn")),
              sexp(al_sym("<"), al_sym("op"), int64_t{0}),
              sexp(al_sym(">"), al_sym("op"), int64_t{2})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, al_sym("nb"))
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
                  sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("nb")), int64_t{7}),
                  int64_t{-8}
                )
              ),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
              sexp(
                al_sym("vp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11})
                )
              ),
              sexp(
                al_sym("mp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("mask")), int64_t{11})
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{248})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("nb")),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nb"), int64_t{0}),
              sexp(
                al_sym("memset"),
                al_sym("dp"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                sexp(al_sym("-"), al_sym("totb"), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_f64_mask_range",
                al_sym("vp"),
                al_sym("mp"),
                al_sym("dp"),
                al_sym("lo"),
                al_sym("vn"),
                al_sym("nb"),
                al_sym("mn"),
                al_sym("mx")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("op"), int64_t{1}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_f64_mask_lt",
                  al_sym("vp"),
                  al_sym("mp"),
                  al_sym("dp"),
                  al_sym("lo"),
                  al_sym("vn"),
                  al_sym("nb"),
                  al_sym("mx")
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("bi"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("bi"), al_sym("nb")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("mb"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("loadx"), al_sym("i8"), al_sym("mp"), al_sym("bi"), int64_t{1}, int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("base"),
                          al_sym("i64"),
                          sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("bi"), int64_t{3}))
                        ),
                        sexp(al_sym("ob"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("!="), al_sym("mb"), int64_t{0}),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(al_sym("tz"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("mb"))),
                            sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("tz")))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("u>="), al_sym("idx"), al_sym("vn")),
                            sexp(al_sym("tailcall"), "rt_prim_oob_val")
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("ob"),
                            sexp(
                              al_sym("or"),
                              al_sym("ob"),
                              sexp(
                                al_sym("shl"),
                                sexp(
                                  al_sym("select"),
                                  sexp(
                                    al_sym("f>"),
                                    sexp(
                                      al_sym("loadx"),
                                      al_sym("f64"),
                                      al_sym("vp"),
                                      al_sym("idx"),
                                      int64_t{8},
                                      int64_t{0}
                                    ),
                                    al_sym("mn")
                                  ),
                                  int64_t{1},
                                  int64_t{0}
                                ),
                                al_sym("tz")
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("mb"),
                            sexp(al_sym("and"), al_sym("mb"), sexp(al_sym("-"), al_sym("mb"), int64_t{1}))
                          )
                        )
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("i8"),
                        al_sym("dp"),
                        al_sym("bi"),
                        int64_t{1},
                        int64_t{0},
                        sexp(al_sym("trunc"), al_sym("i8"), al_sym("ob"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1}))
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
            )
          )
        )
      )
    )
  ));
}

/// Packed-bitmask masked dot product skipping 64-row zero qwords in O(1) (pure, portable).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_mask_dot() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_mask_dot",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("mask"), al_sym("val")),
        sexp(al_sym("lo_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mask"))),
          sexp(al_sym("wlo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lo_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            ),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wa"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wm")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("wm"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wlo"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("na"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
            ),
            sexp(
              al_sym("nb_v"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
            ),
            sexp(
              al_sym("nb"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wm")), int64_t{3})
            ),
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wlo"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, al_sym("nb"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ap"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), int64_t{11}))
              ),
              sexp(
                al_sym("bp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), int64_t{11}))
              ),
              sexp(
                al_sym("mp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wm"), int64_t{11}))
              ),
              sexp(
                al_sym("lim"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("<"), al_sym("na"), al_sym("nb_v")),
                  al_sym("na"),
                  al_sym("nb_v")
                )
              ),
              sexp(al_sym("nb8"), al_sym("i64"), sexp(al_sym("and"), al_sym("nb"), int64_t{-8})),
              sexp(al_sym("bi"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("acc"), al_sym("f64"), 0.0)
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("bi"), al_sym("nb8")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("mw"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("mp")), al_sym("bi"))
                      ),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("base"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("bi"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("tz"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("mw"))),
                          sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("tz")))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u>="), al_sym("idx"), al_sym("lim")),
                          sexp(al_sym("tailcall"), "rt_prim_oob_val")
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("acc"),
                          sexp(
                            al_sym("fadd"),
                            al_sym("acc"),
                            sexp(
                              al_sym("fmul"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("f64"),
                                al_sym("ap"),
                                al_sym("idx"),
                                int64_t{8},
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("loadx"),
                                al_sym("f64"),
                                al_sym("bp"),
                                al_sym("idx"),
                                int64_t{8},
                                int64_t{0}
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("mw"),
                          sexp(al_sym("and"), al_sym("mw"), sexp(al_sym("-"), al_sym("mw"), int64_t{1}))
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{8}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("bi"), al_sym("nb")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("mb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i8"), al_sym("mp"), al_sym("bi"), int64_t{1}, int64_t{0})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("mb"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("base"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("bi"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("!="), al_sym("mb"), int64_t{0}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("tz"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("mb"))),
                          sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("tz")))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u>="), al_sym("idx"), al_sym("lim")),
                          sexp(al_sym("tailcall"), "rt_prim_oob_val")
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("acc"),
                          sexp(
                            al_sym("fadd"),
                            al_sym("acc"),
                            sexp(
                              al_sym("fmul"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("f64"),
                                al_sym("ap"),
                                al_sym("idx"),
                                int64_t{8},
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("loadx"),
                                al_sym("f64"),
                                al_sym("bp"),
                                al_sym("idx"),
                                int64_t{8},
                                int64_t{0}
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("mb"),
                          sexp(al_sym("and"), al_sym("mb"), sexp(al_sym("-"), al_sym("mb"), int64_t{1}))
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1}))
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_f64_box", al_sym("acc")))
          )
        )
      )
    )
  );
}

/// Float loads and ASCII case mapping: little-endian f64 and f32 (widened) and big-endian f64 string loads boxed
/// by the runtime, and SWAR ASCII upper/lower casing that returns the input itself when no byte changes.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_word2() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_bytes_at_rows(
        sexp(
          sexp(
            al_sym("routine"),
            "rt_b_bytes_f64_at",
            int64_t{8},
            sexp(
              al_sym("tailcall"),
              "rt_f64_box",
              sexp(
                al_sym("load"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("o"))),
                int64_t{14}
              )
            )
          ),
          sexp(
            al_sym("routine"),
            "rt_b_bytes_f32_at",
            int64_t{4},
            sexp(
              al_sym("tailcall"),
              "rt_f64_box",
              sexp(
                al_sym("f32->f64"),
                sexp(
                  al_sym("load"),
                  al_sym("f32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("o"))),
                  int64_t{14}
                )
              )
            )
          ),
          sexp(
            al_sym("routine"),
            "rt_b_bytes_f64be_at",
            int64_t{8},
            sexp(
              al_sym("tailcall"),
              "rt_f64_box",
              sexp(
                al_sym("bits->f64"),
                sexp(
                  al_sym("bswap64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), al_sym("o"))),
                    int64_t{14}
                  )
                )
              )
            )
          )
        )
      ),
      sexp(
        sexp(
          al_sym("routine"),
          "rt_w1d_ascii_case",
          sexp(
            sexp(al_sym("s"), al_sym("val")),
            sexp(al_sym("first"), al_sym("i64")),
            sexp(al_sym("ca"), al_sym("i64")),
            sexp(al_sym("cz"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("let"),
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
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_sb_charge",
                sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("slen"), int64_t{6}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14})
                  )
                ),
                sexp(al_sym("m7"), al_sym("i64"), int64_t{9187201950435737471LL}),
                sexp(al_sym("m80"), al_sym("i64"), int64_t{-9187201950435737472LL}),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("hit"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("slen")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("w"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("i"))
                    ),
                    sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), al_sym("m7")))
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
                            sexp(al_sym("+"), al_sym("lo"), al_sym("ca")),
                            sexp(al_sym("+"), al_sym("lo"), al_sym("cz"))
                          ),
                          sexp(al_sym("xor"), al_sym("w"), int64_t{-1})
                        ),
                        al_sym("m80")
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("hit"), int64_t{1}),
                      sexp(al_sym("break"))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("hit"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("j"), al_sym("i64"), al_sym("i"))),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("u<"),
                        sexp(
                          al_sym("-"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("j"))
                          ),
                          al_sym("first")
                        ),
                        int64_t{26}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("hit"), int64_t{1}),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("hit"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("s"))
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("out"), al_sym("val"), sexp(nullptr))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("slen"), int64_t{262144}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("tb"),
                        al_sym("i64"),
                        sexp(al_sym("and"), sexp(al_sym("+"), al_sym("slen"), int64_t{24}), int64_t{-8})
                      ),
                      sexp(
                        al_sym("p"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_w1s_pfree_large_alloc", al_sym("tb"))
                      ),
                      sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("pp"),
                      int64_t{0},
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("tb"), int64_t{8}), int64_t{16})
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("slen")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("tb"))),
                      int64_t{-8},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("out"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{2}))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("out"),
                    sexp(al_sym("call"), "rt_str_alloc_any", al_sym("slen"))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("op"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{14})
                      )
                    ),
                    sexp(
                      al_sym("sp2"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14})
                      )
                    ),
                    sexp(al_sym("j"), al_sym("i64"), al_sym("i"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("i"), int64_t{0}),
                    sexp(al_sym("memcpy"), al_sym("op"), al_sym("sp2"), al_sym("i"))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<="), sexp(al_sym("+"), al_sym("j"), int64_t{8}), al_sym("slen")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("w"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("sp2"), al_sym("j"))
                        ),
                        sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), al_sym("m7")))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("op"),
                        al_sym("j"),
                        sexp(
                          al_sym("xor"),
                          al_sym("w"),
                          sexp(
                            al_sym("shr"),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("xor"),
                                  sexp(al_sym("+"), al_sym("lo"), al_sym("ca")),
                                  sexp(al_sym("+"), al_sym("lo"), al_sym("cz"))
                                ),
                                sexp(al_sym("xor"), al_sym("w"), int64_t{-1})
                              ),
                              al_sym("m80")
                            ),
                            int64_t{2}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{8})),
                          sexp(
                            al_sym("w"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("sp2"), al_sym("k"))
                          ),
                          sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), al_sym("m7")))
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("op"),
                          al_sym("k"),
                          sexp(
                            al_sym("xor"),
                            al_sym("w"),
                            sexp(
                              al_sym("shr"),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("and"),
                                  sexp(
                                    al_sym("xor"),
                                    sexp(al_sym("+"), al_sym("lo"), al_sym("ca")),
                                    sexp(al_sym("+"), al_sym("lo"), al_sym("cz"))
                                  ),
                                  sexp(al_sym("xor"), al_sym("w"), int64_t{-1})
                                ),
                                al_sym("m80")
                              ),
                              int64_t{2}
                            )
                          )
                        )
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
                                sexp(al_sym("load"), al_sym("i8"), al_sym("sp2"), al_sym("j"))
                              )
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("op"),
                            al_sym("j"),
                            sexp(
                              al_sym("trunc"),
                              al_sym("i8"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("c"), al_sym("first")), int64_t{26}),
                                sexp(al_sym("xor"), al_sym("c"), int64_t{32}),
                                al_sym("c")
                              )
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                      )
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("out"))
                )
              )
            )
          )
        )
      ),
      xa_air_rt_sub_rows(
        sexp(
          al_sym("routine"),
          al_sym("__nm__"),
          sexp(sexp(al_sym("s"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{7}),
              int64_t{2}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_ascii_case",
            al_sym("s"),
            al_sym("__f__"),
            al_sym("__ca__"),
            al_sym("__cz__")
          )
        ),
        sexp(al_sym("__nm__"), al_sym("__f__"), al_sym("__ca__"), al_sym("__cz__")),
        sexp(
          sexp(
            al_sym("routine"),
            "rt_b_bytes_ascii_upcase",
            int64_t{97},
            int64_t{2242545357980376863LL},
            int64_t{361700864190383365LL}
          ),
          sexp(
            al_sym("routine"),
            "rt_b_bytes_ascii_downcase",
            int64_t{65},
            int64_t{4557430888798830399LL},
            int64_t{2676586395008836901LL}
          )
        ),
        nullptr
      )
    )
  );
}

/// Canonical scalar gather-dot of dim f32 lanes at qp and rp (hosts without AVX2+FMA, portable targets).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_f32_dot_scalar() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_dot32_sc",
      sexp(
        sexp(al_sym("qp"), al_sym("i64")),
        sexp(al_sym("rp"), al_sym("i64")),
        sexp(al_sym("dim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("acc"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
          sexp(al_sym("pq"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("qp"))),
          sexp(al_sym("pr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rp"))),
          sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-16})),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("d"), al_sym("f64"), sexp(al_sym("f"), 0.0))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), int64_t{16}),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            al_sym("acc"),
            al_sym("j"),
            int64_t{8},
            int64_t{0},
            sexp(al_sym("f"), 0.0)
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
          sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), int64_t{16}),
            sexp(
              al_sym("storex"),
              al_sym("f64"),
              al_sym("acc"),
              al_sym("j"),
              int64_t{8},
              int64_t{0},
              sexp(
                al_sym("f32->f64"),
                sexp(
                  al_sym("f64->f32"),
                  sexp(
                    al_sym("fma"),
                    sexp(
                      al_sym("f32->f64"),
                      sexp(al_sym("loadx"), al_sym("f32"), al_sym("pq"), al_sym("j"), int64_t{4}, int64_t{0})
                    ),
                    sexp(
                      al_sym("f32->f64"),
                      sexp(al_sym("loadx"), al_sym("f32"), al_sym("pr"), al_sym("j"), int64_t{4}, int64_t{0})
                    ),
                    sexp(al_sym("loadx"), al_sym("f64"), al_sym("acc"), al_sym("j"), int64_t{8}, int64_t{0})
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          ),
          sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{64})),
          sexp(al_sym("set!"), al_sym("pr"), sexp(al_sym("ptr+"), al_sym("pr"), int64_t{64})),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("dim")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), int64_t{8}),
              sexp(
                al_sym("storex"),
                al_sym("f64"),
                al_sym("acc"),
                al_sym("j"),
                int64_t{8},
                int64_t{0},
                sexp(
                  al_sym("f32->f64"),
                  sexp(
                    al_sym("f64->f32"),
                    sexp(
                      al_sym("fma"),
                      sexp(
                        al_sym("f32->f64"),
                        sexp(al_sym("loadx"), al_sym("f32"), al_sym("pq"), al_sym("j"), int64_t{4}, int64_t{0})
                      ),
                      sexp(
                        al_sym("f32->f64"),
                        sexp(al_sym("loadx"), al_sym("f32"), al_sym("pr"), al_sym("j"), int64_t{4}, int64_t{0})
                      ),
                      sexp(al_sym("loadx"), al_sym("f64"), al_sym("acc"), al_sym("j"), int64_t{8}, int64_t{0})
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("pr"), sexp(al_sym("ptr+"), al_sym("pr"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
          )
        ),
        sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), int64_t{8}),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            al_sym("acc"),
            al_sym("j"),
            int64_t{8},
            int64_t{0},
            sexp(
              al_sym("f32->f64"),
              sexp(
                al_sym("f64->f32"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("loadx"), al_sym("f64"), al_sym("acc"), al_sym("j"), int64_t{8}, int64_t{0}),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("acc"),
                    al_sym("j"),
                    int64_t{8},
                    int64_t{64}
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(
          al_sym("set!"),
          al_sym("d"),
          sexp(
            al_sym("fadd"),
            sexp(
              al_sym("fadd"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{0}),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{32})
              ),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{16}),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{48})
              )
            ),
            sexp(
              al_sym("fadd"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{8}),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{40})
              ),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{24}),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{56})
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
          sexp(
            al_sym("set!"),
            al_sym("d"),
            sexp(
              al_sym("fadd"),
              al_sym("d"),
              sexp(
                al_sym("fmul"),
                sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pq"), int64_t{0})),
                sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pr"), int64_t{0}))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{4})),
          sexp(al_sym("set!"), al_sym("pr"), sexp(al_sym("ptr+"), al_sym("pr"), int64_t{4})),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("d"))
      )
    )
  );
}

/// Statement setting dst to the f64 total of one row's two 8-lane f32 accumulators (lanes 0..7 and 8..15) in the
/// canonical order (x86-64 form), emitting `vzeroupper` before 128-bit SSE `vadd`/`fadd` to avoid AVX-SSE stalls.
[[nodiscard]] AlVal xa_air_rt_w1d_f32_red_x64(auto lo, auto hi, auto dst) {
  return al_list(
    al_sym("let*"),
    al_list(
      al_list(
        al_sym("sv"),
        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
        al_list(al_sym("vadd"), lo, hi)
      ),
      sexp(
        al_sym("wv"),
        sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
        sexp(
          al_sym("vadd"),
          sexp(
            al_sym("vwiden"),
            sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
            sexp(
              al_sym("vget"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
              al_sym("sv"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("vwiden"),
            sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
            sexp(
              al_sym("vget"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
              al_sym("sv"),
              int64_t{1}
            )
          )
        )
      ),
      sexp(
        al_sym("lo2"),
        sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
        sexp(
          al_sym("vget"),
          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
          al_sym("wv"),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("hi2"),
        sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
        sexp(
          al_sym("vget"),
          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
          al_sym("wv"),
          int64_t{1}
        )
      )
    ),
    sexp(al_sym("vzeroupper")),
    al_list(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("hv"),
          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
          sexp(al_sym("vadd"), al_sym("lo2"), al_sym("hi2"))
        )
      ),
      al_list(
        al_sym("set!"),
        dst,
        sexp(
          al_sym("fadd"),
          sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{0}),
          sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{1})
        )
      )
    )
  );
}

/// x86-64 AVX2+FMA gather-dot driver: contiguous scans (`idp == 0`) dispatch to 1-row sequential `rt_w1d_f32_dots_seq_x64`
/// to saturate L3/DRAM hardware stream prefetchers; random gathers (`idp != 0`) run 4 rows simultaneously with one
/// hoisted `vzeroupper` before all four 128-bit reductions (zero AVX-SSE transitions).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_f32_dots_x64() {
  return sexp(
    al_sym("x86-64"),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("has"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
            int64_t{0}
          )
        ),
        sexp(al_sym("rb4"), al_sym("i64"), sexp(al_sym("shl"), al_sym("rs"), int64_t{2})),
        sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-16})),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("has"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("r"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("idp"), int64_t{0}),
                    sexp(al_sym("+"), al_sym("start"), al_sym("i")),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("idp")),
                        al_sym("i"),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("op")),
                al_sym("i"),
                int64_t{8},
                int64_t{0},
                sexp(
                  al_sym("call"),
                  "rt_w1d_f32_dot32_sc",
                  al_sym("qp"),
                  sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("r"), al_sym("rb4"))),
                  al_sym("dim")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("idp"), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_f32_dots_seq_x64",
          al_sym("qp"),
          sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("start"), al_sym("rb4"))),
          al_sym("dim"),
          al_sym("rb4"),
          al_sym("cnt"),
          al_sym("op")
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("i1"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("i"), int64_t{1}), al_sym("cnt")),
                sexp(al_sym("+"), al_sym("i"), int64_t{1}),
                al_sym("i")
              )
            ),
            sexp(
              al_sym("i2"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("i"), int64_t{2}), al_sym("cnt")),
                sexp(al_sym("+"), al_sym("i"), int64_t{2}),
                al_sym("i1")
              )
            ),
            sexp(
              al_sym("i3"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("i"), int64_t{3}), al_sym("cnt")),
                sexp(al_sym("+"), al_sym("i"), int64_t{3}),
                al_sym("i2")
              )
            ),
            sexp(
              al_sym("r0"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("idp")),
                  al_sym("i"),
                  int64_t{4},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("r1"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("idp")),
                  al_sym("i1"),
                  int64_t{4},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("r2"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("idp")),
                  al_sym("i2"),
                  int64_t{4},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("r3"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("idp")),
                  al_sym("i3"),
                  int64_t{4},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("pa"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("r0"), al_sym("rb4")))
              )
            ),
            sexp(
              al_sym("pb"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("r1"), al_sym("rb4")))
              )
            ),
            sexp(
              al_sym("pc"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("r2"), al_sym("rb4")))
              )
            ),
            sexp(
              al_sym("pd"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("r3"), al_sym("rb4")))
              )
            ),
            sexp(al_sym("pq"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("qp"))),
            sexp(
              al_sym("a0"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(
              al_sym("a1"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(
              al_sym("b0"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(
              al_sym("b1"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(
              al_sym("c0"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(
              al_sym("c1"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(
              al_sym("d0"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(
              al_sym("d1"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("da"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
            sexp(al_sym("db"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
            sexp(al_sym("dc"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
            sexp(al_sym("dd"), al_sym("f64"), sexp(al_sym("f"), 0.0))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("q0"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pq"),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("q1"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pq"),
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pa"),
                    int64_t{0}
                  ),
                  al_sym("q0"),
                  al_sym("a0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pa"),
                    int64_t{32}
                  ),
                  al_sym("q1"),
                  al_sym("a1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pb"),
                    int64_t{0}
                  ),
                  al_sym("q0"),
                  al_sym("b0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pb"),
                    int64_t{32}
                  ),
                  al_sym("q1"),
                  al_sym("b1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("c0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pc"),
                    int64_t{0}
                  ),
                  al_sym("q0"),
                  al_sym("c0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("c1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pc"),
                    int64_t{32}
                  ),
                  al_sym("q1"),
                  al_sym("c1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("d0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pd"),
                    int64_t{0}
                  ),
                  al_sym("q0"),
                  al_sym("d0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("d1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pd"),
                    int64_t{32}
                  ),
                  al_sym("q1"),
                  al_sym("d1")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("pc"), sexp(al_sym("ptr+"), al_sym("pc"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("pd"), sexp(al_sym("ptr+"), al_sym("pd"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("dim")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("q0"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pq"),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pa"),
                    int64_t{0}
                  ),
                  al_sym("q0"),
                  al_sym("a0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pb"),
                    int64_t{0}
                  ),
                  al_sym("q0"),
                  al_sym("b0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("c0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pc"),
                    int64_t{0}
                  ),
                  al_sym("q0"),
                  al_sym("c0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("d0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pd"),
                    int64_t{0}
                  ),
                  al_sym("q0"),
                  al_sym("d0")
                )
              ),
              sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("pc"), sexp(al_sym("ptr+"), al_sym("pc"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("pd"), sexp(al_sym("ptr+"), al_sym("pd"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sa"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                sexp(al_sym("vadd"), al_sym("a0"), al_sym("a1"))
              ),
              sexp(
                al_sym("wa"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(
                  al_sym("vadd"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sa"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sa"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("la"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vget"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  al_sym("wa"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("ha"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vget"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  al_sym("wa"),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("sb"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                sexp(al_sym("vadd"), al_sym("b0"), al_sym("b1"))
              ),
              sexp(
                al_sym("wb"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(
                  al_sym("vadd"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sb"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sb"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("lb"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vget"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  al_sym("wb"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("hb"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vget"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  al_sym("wb"),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("sc"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                sexp(al_sym("vadd"), al_sym("c0"), al_sym("c1"))
              ),
              sexp(
                al_sym("wc"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(
                  al_sym("vadd"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sc"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sc"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("lc"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vget"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  al_sym("wc"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("hc"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vget"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  al_sym("wc"),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("sd"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                sexp(al_sym("vadd"), al_sym("d0"), al_sym("d1"))
              ),
              sexp(
                al_sym("wd"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(
                  al_sym("vadd"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sd"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sd"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("ld"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vget"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  al_sym("wd"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("hd"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vget"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  al_sym("wd"),
                  int64_t{1}
                )
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("hva"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(al_sym("vadd"), al_sym("la"), al_sym("ha"))
                ),
                sexp(
                  al_sym("hvb"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(al_sym("vadd"), al_sym("lb"), al_sym("hb"))
                ),
                sexp(
                  al_sym("hvc"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(al_sym("vadd"), al_sym("lc"), al_sym("hc"))
                ),
                sexp(
                  al_sym("hvd"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(al_sym("vadd"), al_sym("ld"), al_sym("hd"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("da"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("hva"), int64_t{0}),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("hva"), int64_t{1})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("db"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("hvb"), int64_t{0}),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("hvb"), int64_t{1})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("dc"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("hvc"), int64_t{0}),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("hvc"), int64_t{1})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("dd"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("hvd"), int64_t{0}),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("hvd"), int64_t{1})
                )
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("qv"),
                  al_sym("f64"),
                  sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pq"), int64_t{0}))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("da"),
                sexp(
                  al_sym("fadd"),
                  al_sym("da"),
                  sexp(
                    al_sym("fmul"),
                    al_sym("qv"),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0}))
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("db"),
                sexp(
                  al_sym("fadd"),
                  al_sym("db"),
                  sexp(
                    al_sym("fmul"),
                    al_sym("qv"),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("dc"),
                sexp(
                  al_sym("fadd"),
                  al_sym("dc"),
                  sexp(
                    al_sym("fmul"),
                    al_sym("qv"),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pc"), int64_t{0}))
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("dd"),
                sexp(
                  al_sym("fadd"),
                  al_sym("dd"),
                  sexp(
                    al_sym("fmul"),
                    al_sym("qv"),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pd"), int64_t{0}))
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("pc"), sexp(al_sym("ptr+"), al_sym("pc"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("pd"), sexp(al_sym("ptr+"), al_sym("pd"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("op")),
            al_sym("i3"),
            int64_t{8},
            int64_t{0},
            al_sym("dd")
          ),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("op")),
            al_sym("i2"),
            int64_t{8},
            int64_t{0},
            al_sym("dc")
          ),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("op")),
            al_sym("i1"),
            int64_t{8},
            int64_t{0},
            al_sym("db")
          ),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("op")),
            al_sym("i"),
            int64_t{8},
            int64_t{0},
            al_sym("da")
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{4}))
        )
      ),
      sexp(al_sym("ret"))
    )
  );
}

/// AArch64 NEON one-row gather-dot loop of rt_w1d_f32_dots (4 q accumulators = the 16 canonical lanes).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_f32_dots_a64() {
  return sexp(
    al_sym("aarch64"),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("rb4"), al_sym("i64"), sexp(al_sym("shl"), al_sym("rs"), int64_t{2})),
        sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-16})),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("idp"), int64_t{0}),
                sexp(al_sym("+"), al_sym("start"), al_sym("i")),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("idp")),
                    al_sym("i"),
                    int64_t{4},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("pa"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("r"), al_sym("rb4")))
              )
            ),
            sexp(al_sym("pq"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("qp"))),
            sexp(
              al_sym("n0"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
            ),
            sexp(
              al_sym("n1"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
            ),
            sexp(
              al_sym("n2"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
            ),
            sexp(
              al_sym("n3"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
            ),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("d"), al_sym("f64"), sexp(al_sym("f"), 0.0))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
            sexp(
              al_sym("set!"),
              al_sym("n0"),
              sexp(
                al_sym("vfma"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  al_sym("pa"),
                  int64_t{0}
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  al_sym("pq"),
                  int64_t{0}
                ),
                al_sym("n0")
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("n1"),
              sexp(
                al_sym("vfma"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  al_sym("pa"),
                  int64_t{16}
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  al_sym("pq"),
                  int64_t{16}
                ),
                al_sym("n1")
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("n2"),
              sexp(
                al_sym("vfma"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  al_sym("pa"),
                  int64_t{32}
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  al_sym("pq"),
                  int64_t{32}
                ),
                al_sym("n2")
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("n3"),
              sexp(
                al_sym("vfma"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  al_sym("pa"),
                  int64_t{48}
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  al_sym("pq"),
                  int64_t{48}
                ),
                al_sym("n3")
              )
            ),
            sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("dim")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("n0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pa"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pq"),
                    int64_t{0}
                  ),
                  al_sym("n0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("n1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pa"),
                    int64_t{16}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pq"),
                    int64_t{16}
                  ),
                  al_sym("n1")
                )
              ),
              sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("lo"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                sexp(al_sym("vadd"), al_sym("n0"), al_sym("n2"))
              ),
              sexp(
                al_sym("hi"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                sexp(al_sym("vadd"), al_sym("n1"), al_sym("n3"))
              ),
              sexp(
                al_sym("w01"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vadd"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("lo"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("hi"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("w23"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vadd"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("lo"),
                      int64_t{1}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("hi"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("h"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vadd"), al_sym("w01"), al_sym("w23"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("d"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("h"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("h"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
            sexp(
              al_sym("set!"),
              al_sym("d"),
              sexp(
                al_sym("fadd"),
                al_sym("d"),
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pq"), int64_t{0})),
                  sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0}))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("op")),
            al_sym("i"),
            int64_t{8},
            int64_t{0},
            al_sym("d")
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      ),
      sexp(al_sym("ret"))
    )
  );
}

/// Raw gather-dot driver: out[i] (f64 at op) = dot(q, row_i) over dim lanes for i < cnt, where row_i starts at
/// fp + 4*rs*r with r = start + i (idp = 0) or the i32 lane idp[i]. Callers validate every row; it never allocates.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_f32_dots() {
  return al_list(
    al_list(
      al_sym("routine"),
      "rt_w1d_f32_dots",
      sexp(
        sexp(al_sym("qp"), al_sym("i64")),
        sexp(al_sym("fp"), al_sym("i64")),
        sexp(al_sym("dim"), al_sym("i64")),
        sexp(al_sym("rs"), al_sym("i64")),
        sexp(al_sym("idp"), al_sym("i64")),
        sexp(al_sym("start"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("impl"),
        xa_air_rt_w1d_f32_dots_x64(),
        xa_air_rt_w1d_f32_dots_win(),
        xa_air_rt_w1d_f32_dots_a64(),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("rb4"), al_sym("i64"), sexp(al_sym("shl"), al_sym("rs"), int64_t{2})),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("r"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("idp"), int64_t{0}),
                      sexp(al_sym("+"), al_sym("start"), al_sym("i")),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("idp")),
                          al_sym("i"),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), al_sym("op")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0},
                  sexp(
                    al_sym("call"),
                    "rt_w1d_f32_dot32_sc",
                    al_sym("qp"),
                    sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("r"), al_sym("rb4"))),
                    al_sym("dim")
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"))
          )
        )
      )
    )
  );
}

/// Argument checks shared by the f32 gather-dot builtins (1 = valid; otherwise the type or bounds error is raised).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_f32_dots_chk() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_dots_chk",
      sexp(
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("out"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wq"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("q"))),
          sexp(al_sym("wf"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("fl"))),
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dim_v"))),
          sexp(al_sym("wr"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("rs_v"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cnt_v"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("out")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wq"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wq")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{88}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f32v", al_sym("wq")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wf"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wf")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{88}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f32v", al_sym("wf")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wo")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f64v", al_sym("wo")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("or"), al_sym("wd"), sexp(al_sym("or"), al_sym("wr"), al_sym("wc"))),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("dim"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wd"), int64_t{3})),
            sexp(al_sym("rs"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wr"), int64_t{3})),
            sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wc"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("dim"), int64_t{0}),
              sexp(
                al_sym(">"),
                al_sym("dim"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wq")), int64_t{3})
              ),
              sexp(al_sym("<"), al_sym("rs"), int64_t{0}),
              sexp(
                al_sym(">"),
                al_sym("rs"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wf")), int64_t{3})
              ),
              sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
              sexp(
                al_sym(">"),
                al_sym("cnt"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wo")), int64_t{3})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(al_sym("*"), al_sym("cnt"), sexp(al_sym("+"), al_sym("dim"), int64_t{1}))
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_dot_ids_chk",
      sexp(
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("ids"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ids"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i32v", al_sym("wi")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("dim"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3})
            ),
            sexp(
              al_sym("rs"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3})
            ),
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
            ),
            sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("flen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("fl"))),
                int64_t{3}
              )
            ),
            sexp(
              al_sym("ip"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wi"), int64_t{11}))
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("off"), int64_t{0}),
              sexp(
                al_sym(">"),
                al_sym("off"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{3})
              ),
              sexp(
                al_sym(">"),
                sexp(al_sym("+"), al_sym("off"), al_sym("cnt")),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{3})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("id"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      al_sym("ip"),
                      sexp(al_sym("+"), al_sym("off"), al_sym("i")),
                      int64_t{4},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("id"), int64_t{0}),
                  sexp(
                    al_sym(">"),
                    sexp(al_sym("+"), sexp(al_sym("*"), al_sym("id"), al_sym("rs")), al_sym("dim")),
                    al_sym("flen")
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_prim_oob"),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_dot_rows_chk",
      sexp(
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("start_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("dim"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3})
            ),
            sexp(
              al_sym("rs"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3})
            ),
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
            ),
            sexp(al_sym("start"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ws"), int64_t{3})),
            sexp(
              al_sym("flen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("fl"))),
                int64_t{3}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("start"), int64_t{0}),
              sexp(al_sym(">"), al_sym("start"), al_sym("flen")),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
                sexp(
                  al_sym(">"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("-"), sexp(al_sym("+"), al_sym("start"), al_sym("cnt")), int64_t{1}),
                      al_sym("rs")
                    ),
                    al_sym("dim")
                  ),
                  al_sym("flen")
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    )
  );
}

/// Public f32 gather-dot builtins: copying (rt_b_*) and in-place FBIP (rt_fbip_*, unique out) forms.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_f32_dots_pub() {
  return al_append(xa_air_rt_w1d_concat(
    xa_air_rt_sub_rows(
      sexp(
        sexp(
          al_sym("routine"),
          al_sym("__bnm__"),
          al_sym("__params__"),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_w1d_f32_dots_chk",
                al_sym("q"),
                al_sym("fl"),
                al_sym("dim_v"),
                al_sym("rs_v"),
                al_sym("cnt_v"),
                al_sym("out")
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("__chk2__"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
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
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out"))),
                  int64_t{3}
                )
              ),
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
              ),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5})
              ),
              al_sym("totb")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_f32_dots",
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("q")), int64_t{11}),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("fl")), int64_t{11}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
              al_sym("__idp__"),
              al_sym("__st__"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
              sexp(al_sym("+"), al_sym("p"), int64_t{16})
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
            )
          )
        ),
        sexp(
          al_sym("routine"),
          al_sym("__fnm__"),
          al_sym("__params__"),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("out")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("out")),
                int64_t{0}
              ),
              al_sym("__fcall__")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("call"),
                  "rt_w1d_f32_dots_chk",
                  al_sym("q"),
                  al_sym("fl"),
                  al_sym("dim_v"),
                  al_sym("rs_v"),
                  al_sym("cnt_v"),
                  al_sym("out")
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("__chk2__"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_f32_dots",
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("q")), int64_t{11}),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("fl")), int64_t{11}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
              al_sym("__idp__"),
              al_sym("__st__"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
              sexp(al_sym("+"), al_sym("wo"), int64_t{11})
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      ),
      sexp(
        al_sym("__bnm__"),
        al_sym("__fnm__"),
        al_sym("__params__"),
        al_sym("__chk2__"),
        al_sym("__idp__"),
        al_sym("__st__"),
        al_sym("__fcall__")
      ),
      sexp(
        sexp(
          al_sym("routine"),
          "rt_b_f32_vec_dot_batch",
          "rt_fbip_f32_vec_dot_batch",
          sexp(
            sexp(al_sym("q"), al_sym("val")),
            sexp(al_sym("fl"), al_sym("val")),
            sexp(al_sym("dim_v"), al_sym("val")),
            sexp(al_sym("rs_v"), al_sym("val")),
            sexp(al_sym("ids"), al_sym("val")),
            sexp(al_sym("off_v"), al_sym("val")),
            sexp(al_sym("cnt_v"), al_sym("val")),
            sexp(al_sym("out"), al_sym("val"))
          ),
          sexp(
            al_sym("call"),
            "rt_w1d_f32_dot_ids_chk",
            al_sym("fl"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("ids"),
            al_sym("off_v"),
            al_sym("cnt_v")
          ),
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("ids")), int64_t{11}),
            sexp(
              al_sym("shl"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3}),
              int64_t{2}
            )
          ),
          int64_t{0},
          sexp(
            al_sym("tailcall"),
            "rt_b_f32_vec_dot_batch",
            al_sym("q"),
            al_sym("fl"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("ids"),
            al_sym("off_v"),
            al_sym("cnt_v"),
            al_sym("out")
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_f32_vec_dot_rows",
          "rt_fbip_f32_vec_dot_rows",
          sexp(
            sexp(al_sym("q"), al_sym("val")),
            sexp(al_sym("fl"), al_sym("val")),
            sexp(al_sym("dim_v"), al_sym("val")),
            sexp(al_sym("rs_v"), al_sym("val")),
            sexp(al_sym("start_v"), al_sym("val")),
            sexp(al_sym("cnt_v"), al_sym("val")),
            sexp(al_sym("out"), al_sym("val"))
          ),
          sexp(
            al_sym("call"),
            "rt_w1d_f32_dot_rows_chk",
            al_sym("fl"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("start_v"),
            al_sym("cnt_v")
          ),
          int64_t{0},
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("start_v")), int64_t{3}),
          sexp(
            al_sym("tailcall"),
            "rt_b_f32_vec_dot_rows",
            al_sym("q"),
            al_sym("fl"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("start_v"),
            al_sym("cnt_v"),
            al_sym("out")
          )
        )
      ),
      nullptr
    )
  ), sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f32_vec_dot_at",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("ao_v"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("bo_v"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
          sexp(al_sym("wao"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ao_v"))),
          sexp(al_sym("wbo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("bo_v"))),
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dim_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{88}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f32v_val", al_sym("wa"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{88}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f32v_val", al_sym("wb"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("or"), al_sym("wao"), sexp(al_sym("or"), al_sym("wbo"), al_sym("wd"))),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ao"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wao"), int64_t{3})),
            sexp(al_sym("bo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wbo"), int64_t{3})),
            sexp(al_sym("dim"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wd"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("ao"), int64_t{0}),
              sexp(al_sym("<"), al_sym("bo"), int64_t{0}),
              sexp(al_sym("<"), al_sym("dim"), int64_t{0}),
              sexp(
                al_sym(">"),
                al_sym("ao"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
              ),
              sexp(
                al_sym(">"),
                al_sym("bo"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
              ),
              sexp(
                al_sym(">"),
                sexp(al_sym("+"), al_sym("ao"), al_sym("dim")),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
              ),
              sexp(
                al_sym(">"),
                sexp(al_sym("+"), al_sym("bo"), al_sym("dim")),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), al_sym("dim"), int64_t{1})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ys"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
            sexp(
              al_sym("call-void"),
              "rt_w1d_f32_dots",
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("wa"), int64_t{11}),
                sexp(al_sym("shl"), al_sym("ao"), int64_t{2})
              ),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("wb"), int64_t{11}),
                sexp(al_sym("shl"), al_sym("bo"), int64_t{2})
              ),
              al_sym("dim"),
              al_sym("dim"),
              int64_t{0},
              int64_t{0},
              int64_t{1},
              sexp(al_sym("ptr->i64"), al_sym("ys"))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_f64_box",
              sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{0})
            )
          )
        )
      )
    )
  ));
}

/// The f32 gather-dot routine bundle (kernels, checks and public builtins).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_f32_gather() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_f32_dot_scalar(),
      xa_air_rt_w1d_f32_dots(),
      xa_air_rt_w1d_f32_dots_chk(),
      xa_air_rt_w1d_f32_dots_pub()
    )
  );
}

/// Float appends: the 8 little-endian IEEE-754 bytes of a number as f64, or the 4 of its single rounding, appended
/// with strbuf-push-byte! ownership semantics (the shared form copies the builder, the rt_fbip_ form extends a
/// writable unique builder in place).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_pushf() {
  return xa_air_rt_w1d_concat(
    al_list(
      sexp(
        sexp(
          al_sym("routine"),
          "rt_w1d_strbuf_push_raw",
          sexp(
            sexp(al_sym("sb"), al_sym("val")),
            sexp(al_sym("v"), al_sym("i64")),
            sexp(al_sym("k"), al_sym("i64")),
            sexp(al_sym("unique"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("out"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_w1d_strbuf_reserve",
              al_sym("sb"),
              al_sym("k"),
              al_sym("unique")
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_word_commit",
              al_sym("out"),
              al_sym("v"),
              al_sym("k"),
              al_sym("n")
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_strbuf_push_raw_fbip",
          sexp(
            sexp(al_sym("sb"), al_sym("val")),
            sexp(al_sym("v"), al_sym("i64")),
            sexp(al_sym("k"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_strbuf_push_raw",
                al_sym("sb"),
                al_sym("v"),
                al_sym("k"),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ws")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{208}
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_strbuf_push_raw",
                  al_sym("sb"),
                  al_sym("v"),
                  al_sym("k"),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("u>"),
                      sexp(al_sym("+"), al_sym("n"), al_sym("k")),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11})
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_strbuf_writable", al_sym("sb")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_strbuf_push_raw",
                    al_sym("sb"),
                    al_sym("v"),
                    al_sym("k"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_strbuf_word_commit",
                  al_sym("sb"),
                  al_sym("v"),
                  al_sym("k"),
                  al_sym("n")
                )
              )
            )
          )
        )
      ),
      xa_air_rt_sub_rows(
        sexp(
          al_sym("routine"),
          al_sym("__nm__"),
          sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          al_sym("__body__")
        ),
        sexp(al_sym("__nm__"), al_sym("__body__")),
        sexp(
          sexp(
            "rt_b_strbuf_push_f64",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_raw",
              al_sym("sb"),
              sexp(al_sym("f64->bits"), sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("x"))),
              int64_t{8},
              int64_t{0}
            )
          ),
          sexp(
            "rt_fbip_strbuf_push_f64",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_raw_fbip",
              al_sym("sb"),
              sexp(al_sym("f64->bits"), sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("x"))),
              int64_t{8}
            )
          )
        ),
        nullptr
      ),
      sexp(
        sexp(
          al_sym("routine"),
          "rt_w1d_f32_push_bits",
          sexp(sexp(al_sym("x"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("i64")),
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
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
                sexp(al_sym("=="), al_sym("tg"), int64_t{6})
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1d_val_to_f32_bits", al_sym("x"))
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("f32->bits"),
                  sexp(al_sym("f64->f32"), sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("x")))
                )
              )
            )
          )
        )
      ),
      xa_air_rt_sub_rows(
        sexp(
          al_sym("routine"),
          al_sym("__nm__"),
          sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          al_sym("__body__")
        ),
        sexp(al_sym("__nm__"), al_sym("__body__")),
        sexp(
          sexp(
            "rt_b_strbuf_push_f32",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_raw",
              al_sym("sb"),
              sexp(al_sym("call"), "rt_w1d_f32_push_bits", al_sym("x")),
              int64_t{4},
              int64_t{0}
            )
          ),
          sexp(
            "rt_fbip_strbuf_push_f32",
            sexp(
              al_sym("tailcall"),
              "rt_w1d_strbuf_push_raw_fbip",
              al_sym("sb"),
              sexp(al_sym("call"), "rt_w1d_f32_push_bits", al_sym("x")),
              int64_t{4}
            )
          )
        ),
        nullptr
      )
    )
  );
}

/// XXH32 and XXH64 of a checked string range: the shared entry checks and the XXH32 stripe loop over untagged
/// 32-bit words (no tagging or allocation inside the loop, the same code on every target).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_xxh32() {
  return xa_air_rt_w1d_concat(
    al_list(
      sexp(
        sexp(
          al_sym("routine"),
          "rt_w1d_xxh_entry",
          sexp(
            sexp(al_sym("s"), al_sym("val")),
            sexp(al_sym("start"), al_sym("val")),
            sexp(al_sym("end"), al_sym("val")),
            sexp(al_sym("seed"), al_sym("val")),
            sexp(al_sym("mode"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
              sexp(
                al_sym("ta"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("start")), int64_t{7})
              ),
              sexp(
                al_sym("tb"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("end")), int64_t{7})
              ),
              sexp(
                al_sym("tk"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("seed")), int64_t{7})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ta"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("ta"), int64_t{6})
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("tb"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("tb"), int64_t{6})
                  )
                ),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("tk"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("tk"), int64_t{6})
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("or"), al_sym("ta"), al_sym("tb")), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("lo"),
                  al_sym("i64"),
                  sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("start")), int64_t{3})
                ),
                sexp(
                  al_sym("hi"),
                  al_sym("i64"),
                  sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("end")), int64_t{3})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
                    sexp(al_sym("<"), al_sym("hi"), al_sym("lo"))
                  ),
                  sexp(
                    al_sym(">"),
                    al_sym("hi"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
                  )
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("k"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("tk"), int64_t{0}),
                      sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("seed")), int64_t{3}),
                      sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("seed"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sb_charge",
                    sexp(
                      al_sym("+"),
                      int64_t{1},
                      sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")), int64_t{6})
                    )
                  )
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
                          sexp(al_sym("val->i64"), al_sym("s")),
                          sexp(al_sym("+"), al_sym("lo"), int64_t{14})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_xxh32_core",
                            al_sym("p"),
                            sexp(al_sym("-"), al_sym("hi"), al_sym("lo")),
                            sexp(al_sym("and"), al_sym("k"), int64_t{4294967295LL})
                          ),
                          int64_t{3}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("h"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_xxh64_core",
                          al_sym("p"),
                          sexp(al_sym("-"), al_sym("hi"), al_sym("lo")),
                          al_sym("k"),
                          int64_t{-7046029288634856825LL},
                          int64_t{-4417276706812531889LL}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), int64_t{4294967295LL}), int64_t{3})
                        )
                      )
                    ),
                    sexp(al_sym("tailcall"), "rt_w1d_u64_to_val", al_sym("h"))
                  )
                )
              )
            )
          )
        )
      ),
      xa_air_rt_sub_rows(
        sexp(
          al_sym("routine"),
          al_sym("__nm__"),
          sexp(
            sexp(al_sym("s"), al_sym("val")),
            sexp(al_sym("start"), al_sym("val")),
            sexp(al_sym("end"), al_sym("val")),
            sexp(al_sym("seed"), al_sym("val"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_xxh_entry",
            al_sym("s"),
            al_sym("start"),
            al_sym("end"),
            al_sym("seed"),
            al_sym("__mode__")
          )
        ),
        sexp(al_sym("__nm__"), al_sym("__mode__")),
        sexp(
          sexp(al_sym("routine"), "rt_b_bytes_xxh32", int64_t{0}),
          sexp(al_sym("routine"), "rt_b_bytes_xxh64", int64_t{1}),
          sexp(al_sym("routine"), "rt_b_bytes_xxh64_low", int64_t{2})
        ),
        nullptr
      ),
      sexp(
        sexp(
          al_sym("routine"),
          "rt_w1d_xxh32_core",
          sexp(
            sexp(al_sym("p"), al_sym("ptr")),
            sexp(al_sym("n"), al_sym("i64")),
            sexp(al_sym("k"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("i64")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("+"), al_sym("k"), int64_t{374761393})),
              sexp(al_sym("q"), al_sym("ptr"), al_sym("p")),
              sexp(al_sym("m"), al_sym("i64"), al_sym("n"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("n"), int64_t{16}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("v1"), al_sym("i64"), sexp(al_sym("+"), al_sym("k"), int64_t{606290984})),
                  sexp(al_sym("v2"), al_sym("i64"), sexp(al_sym("+"), al_sym("k"), int64_t{2246822519LL})),
                  sexp(al_sym("v3"), al_sym("i64"), al_sym("k")),
                  sexp(al_sym("v4"), al_sym("i64"), sexp(al_sym("+"), al_sym("k"), int64_t{1640531535})),
                  sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{4}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym(">"), al_sym("c"), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("v1"),
                    sexp(
                      al_sym("*"),
                      sexp(
                        al_sym("rotr32"),
                        sexp(
                          al_sym("+"),
                          al_sym("v1"),
                          sexp(
                            al_sym("*"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("q"), int64_t{0})
                            ),
                            int64_t{-2048144777}
                          )
                        ),
                        int64_t{19}
                      ),
                      int64_t{-1640531535}
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("v2"),
                    sexp(
                      al_sym("*"),
                      sexp(
                        al_sym("rotr32"),
                        sexp(
                          al_sym("+"),
                          al_sym("v2"),
                          sexp(
                            al_sym("*"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("q"), int64_t{4})
                            ),
                            int64_t{-2048144777}
                          )
                        ),
                        int64_t{19}
                      ),
                      int64_t{-1640531535}
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("v3"),
                    sexp(
                      al_sym("*"),
                      sexp(
                        al_sym("rotr32"),
                        sexp(
                          al_sym("+"),
                          al_sym("v3"),
                          sexp(
                            al_sym("*"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("q"), int64_t{8})
                            ),
                            int64_t{-2048144777}
                          )
                        ),
                        int64_t{19}
                      ),
                      int64_t{-1640531535}
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("v4"),
                    sexp(
                      al_sym("*"),
                      sexp(
                        al_sym("rotr32"),
                        sexp(
                          al_sym("+"),
                          al_sym("v4"),
                          sexp(
                            al_sym("*"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("q"), int64_t{12})
                            ),
                            int64_t{-2048144777}
                          )
                        ),
                        int64_t{19}
                      ),
                      int64_t{-1640531535}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("ptr+"), al_sym("q"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("-"), al_sym("c"), int64_t{1}))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("rotr32"), al_sym("v1"), int64_t{31}),
                      sexp(al_sym("rotr32"), al_sym("v2"), int64_t{25})
                    ),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("rotr32"), al_sym("v3"), int64_t{20}),
                      sexp(al_sym("rotr32"), al_sym("v4"), int64_t{14})
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("and"), al_sym("n"), int64_t{15}))
              )
            ),
            sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("+"), al_sym("h"), al_sym("n"))),
            sexp(
              al_sym("while"),
              sexp(al_sym(">="), al_sym("m"), int64_t{4}),
              sexp(
                al_sym("set!"),
                al_sym("h"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("rotr32"),
                    sexp(
                      al_sym("+"),
                      al_sym("h"),
                      sexp(
                        al_sym("*"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("q"), int64_t{0})
                        ),
                        int64_t{-1028477379}
                      )
                    ),
                    int64_t{15}
                  ),
                  int64_t{668265263}
                )
              ),
              sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("ptr+"), al_sym("q"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{4}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("m"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("h"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("rotr32"),
                    sexp(
                      al_sym("+"),
                      al_sym("h"),
                      sexp(
                        al_sym("*"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{0})
                        ),
                        int64_t{374761393}
                      )
                    ),
                    int64_t{21}
                  ),
                  int64_t{-1640531535}
                )
              ),
              sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("ptr+"), al_sym("q"), int64_t{1})),
              sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(al_sym("and"), al_sym("h"), int64_t{4294967295LL})
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("xor"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{15})),
                  int64_t{-2048144777}
                ),
                int64_t{4294967295LL}
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("xor"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{13})),
                  int64_t{-1028477379}
                ),
                int64_t{4294967295LL}
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("xor"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{16}))
            )
          )
        )
      )
    )
  );
}

/// XXH64 stripe loop over untagged 64-bit words (wrapping multiplies and rotates, no allocation or call).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_xxh64() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_xxh64_core",
      sexp(
        sexp(al_sym("p"), al_sym("ptr")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("i64")),
        sexp(al_sym("p1"), al_sym("i64")),
        sexp(al_sym("p2"), al_sym("i64"))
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
            sexp(al_sym("+"), al_sym("k"), int64_t{2870177450012600261LL})
          ),
          sexp(al_sym("q"), al_sym("ptr"), al_sym("p")),
          sexp(al_sym("m"), al_sym("i64"), al_sym("n"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("n"), int64_t{32}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v1"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("k"), al_sym("p1")), al_sym("p2"))
              ),
              sexp(al_sym("v2"), al_sym("i64"), sexp(al_sym("+"), al_sym("k"), al_sym("p2"))),
              sexp(al_sym("v3"), al_sym("i64"), al_sym("k")),
              sexp(al_sym("v4"), al_sym("i64"), sexp(al_sym("-"), al_sym("k"), al_sym("p1"))),
              sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("c"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("v1"),
                sexp(
                  al_sym("+"),
                  al_sym("v1"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{0}),
                    al_sym("p2")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v1"), int64_t{33}))),
                sexp(
                  al_sym("set!"),
                  al_sym("v1"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v1"), int64_t{31}), true),
                    al_sym("p1")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v2"),
                sexp(
                  al_sym("+"),
                  al_sym("v2"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{8}),
                    al_sym("p2")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v2"), int64_t{33}))),
                sexp(
                  al_sym("set!"),
                  al_sym("v2"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v2"), int64_t{31}), true),
                    al_sym("p1")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v3"),
                sexp(
                  al_sym("+"),
                  al_sym("v3"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{16}),
                    al_sym("p2")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v3"), int64_t{33}))),
                sexp(
                  al_sym("set!"),
                  al_sym("v3"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v3"), int64_t{31}), true),
                    al_sym("p1")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v4"),
                sexp(
                  al_sym("+"),
                  al_sym("v4"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{24}),
                    al_sym("p2")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v4"), int64_t{33}))),
                sexp(
                  al_sym("set!"),
                  al_sym("v4"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v4"), int64_t{31}), true),
                    al_sym("p1")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v1"),
                sexp(
                  al_sym("+"),
                  al_sym("v1"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{32}),
                    al_sym("p2")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v1"), int64_t{33}))),
                sexp(
                  al_sym("set!"),
                  al_sym("v1"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v1"), int64_t{31}), true),
                    al_sym("p1")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v2"),
                sexp(
                  al_sym("+"),
                  al_sym("v2"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{40}),
                    al_sym("p2")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v2"), int64_t{33}))),
                sexp(
                  al_sym("set!"),
                  al_sym("v2"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v2"), int64_t{31}), true),
                    al_sym("p1")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v3"),
                sexp(
                  al_sym("+"),
                  al_sym("v3"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{48}),
                    al_sym("p2")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v3"), int64_t{33}))),
                sexp(
                  al_sym("set!"),
                  al_sym("v3"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v3"), int64_t{31}), true),
                    al_sym("p1")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v4"),
                sexp(
                  al_sym("+"),
                  al_sym("v4"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{56}),
                    al_sym("p2")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v4"), int64_t{33}))),
                sexp(
                  al_sym("set!"),
                  al_sym("v4"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v4"), int64_t{31}), true),
                    al_sym("p1")
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("ptr+"), al_sym("q"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("-"), al_sym("c"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("n"), int64_t{32}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("v1"),
                  sexp(
                    al_sym("+"),
                    al_sym("v1"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{0}),
                      al_sym("p2")
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v1"), int64_t{33}))),
                  sexp(
                    al_sym("set!"),
                    al_sym("v1"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v1"), int64_t{31}), true),
                      al_sym("p1")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("v2"),
                  sexp(
                    al_sym("+"),
                    al_sym("v2"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{8}),
                      al_sym("p2")
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v2"), int64_t{33}))),
                  sexp(
                    al_sym("set!"),
                    al_sym("v2"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v2"), int64_t{31}), true),
                      al_sym("p1")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("v3"),
                  sexp(
                    al_sym("+"),
                    al_sym("v3"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{16}),
                      al_sym("p2")
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v3"), int64_t{33}))),
                  sexp(
                    al_sym("set!"),
                    al_sym("v3"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v3"), int64_t{31}), true),
                      al_sym("p1")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("v4"),
                  sexp(
                    al_sym("+"),
                    al_sym("v4"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{24}),
                      al_sym("p2")
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(true, al_sym("i64"), sexp(al_sym("shr"), al_sym("v4"), int64_t{33}))),
                  sexp(
                    al_sym("set!"),
                    al_sym("v4"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v4"), int64_t{31}), true),
                      al_sym("p1")
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("ptr+"), al_sym("q"), int64_t{32}))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("v1"), int64_t{1}),
                    sexp(al_sym("shr"), al_sym("v1"), int64_t{63})
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("v2"), int64_t{7}),
                    sexp(al_sym("shr"), al_sym("v2"), int64_t{57})
                  )
                ),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("v3"), int64_t{12}),
                    sexp(al_sym("shr"), al_sym("v3"), int64_t{52})
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("v4"), int64_t{18}),
                    sexp(al_sym("shr"), al_sym("v4"), int64_t{46})
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("v1"), sexp(al_sym("*"), al_sym("v1"), al_sym("p2"))),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("xor"),
                    al_sym("h"),
                    sexp(
                      al_sym("*"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shl"), al_sym("v1"), int64_t{31}),
                        sexp(al_sym("shr"), al_sym("v1"), int64_t{33})
                      ),
                      al_sym("p1")
                    )
                  ),
                  al_sym("p1")
                ),
                int64_t{-8796714831421723037LL}
              )
            ),
            sexp(al_sym("set!"), al_sym("v2"), sexp(al_sym("*"), al_sym("v2"), al_sym("p2"))),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("xor"),
                    al_sym("h"),
                    sexp(
                      al_sym("*"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shl"), al_sym("v2"), int64_t{31}),
                        sexp(al_sym("shr"), al_sym("v2"), int64_t{33})
                      ),
                      al_sym("p1")
                    )
                  ),
                  al_sym("p1")
                ),
                int64_t{-8796714831421723037LL}
              )
            ),
            sexp(al_sym("set!"), al_sym("v3"), sexp(al_sym("*"), al_sym("v3"), al_sym("p2"))),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("xor"),
                    al_sym("h"),
                    sexp(
                      al_sym("*"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shl"), al_sym("v3"), int64_t{31}),
                        sexp(al_sym("shr"), al_sym("v3"), int64_t{33})
                      ),
                      al_sym("p1")
                    )
                  ),
                  al_sym("p1")
                ),
                int64_t{-8796714831421723037LL}
              )
            ),
            sexp(al_sym("set!"), al_sym("v4"), sexp(al_sym("*"), al_sym("v4"), al_sym("p2"))),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("xor"),
                    al_sym("h"),
                    sexp(
                      al_sym("*"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shl"), al_sym("v4"), int64_t{31}),
                        sexp(al_sym("shr"), al_sym("v4"), int64_t{33})
                      ),
                      al_sym("p1")
                    )
                  ),
                  al_sym("p1")
                ),
                int64_t{-8796714831421723037LL}
              )
            ),
            sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("and"), al_sym("n"), int64_t{31}))
          )
        ),
        sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("+"), al_sym("h"), al_sym("n"))),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("m"), int64_t{8}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{0}),
                  al_sym("p2")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("xor"),
                al_sym("h"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("w"), int64_t{31}),
                    sexp(al_sym("shr"), al_sym("w"), int64_t{33})
                  ),
                  al_sym("p1")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("h"), int64_t{27}),
                    sexp(al_sym("shr"), al_sym("h"), int64_t{37})
                  ),
                  al_sym("p1")
                ),
                int64_t{-8796714831421723037LL}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("ptr+"), al_sym("q"), int64_t{8})),
          sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("m"), int64_t{4}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("xor"),
                al_sym("h"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("q"), int64_t{0})
                  ),
                  al_sym("p1")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("h"), int64_t{23}),
                    sexp(al_sym("shr"), al_sym("h"), int64_t{41})
                  ),
                  al_sym("p2")
                ),
                int64_t{1609587929392839161LL}
              )
            ),
            sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("ptr+"), al_sym("q"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{4}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("m"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("h"),
            sexp(
              al_sym("xor"),
              al_sym("h"),
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{0})
                ),
                int64_t{2870177450012600261LL}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("h"),
            sexp(
              al_sym("*"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), al_sym("h"), int64_t{11}),
                sexp(al_sym("shr"), al_sym("h"), int64_t{53})
              ),
              al_sym("p1")
            )
          ),
          sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("ptr+"), al_sym("q"), int64_t{1})),
          sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
        ),
        sexp(
          al_sym("set!"),
          al_sym("h"),
          sexp(
            al_sym("*"),
            sexp(al_sym("xor"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{33})),
            al_sym("p2")
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("h"),
          sexp(
            al_sym("*"),
            sexp(al_sym("xor"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{29})),
            int64_t{1609587929392839161LL}
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("xor"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{32}))
        )
      )
    )
  );
}

/// Returns Wave 1 Data raw byte-buffer routines for little-endian integer packing/patching,
/// word-at-a-time byte scanning, whitespace/atom skipping, and binary file output.
[[nodiscard]] AlVal xa_air_rt_w1d_bytes_routines() {
  return xa_air_rt_w1d_bytes_expand(
    xa_air_rt_w1d_concat(
      al_list(
        xa_air_rt_w1d_bytes_part_01(),
        xa_air_rt_w1d_bytes_part_02(),
        xa_air_rt_w1d_bytes_word(),
        xa_air_rt_w1d_bytes_word2(),
        xa_air_rt_w1d_bytes_xxh32(),
        xa_air_rt_w1d_bytes_xxh64(),
        xa_air_rt_w1d_bytes_pushf(),
        xa_air_rt_w1d_bytes_part_03(),
        xa_air_rt_w1d_bytes_part_04(),
        xa_air_rt_w1d_bytes_part_05(),
        xa_air_rt_w1d_bytes_part_06(),
        xa_air_rt_w1d_bytes_part_07b(),
        xa_air_rt_w1d_bytes_part_08a(),
        xa_air_rt_w1d_bytes_part_08b(),
        xa_air_rt_w1d_bytes_part_09(),
        xa_air_rt_w1d_bytes_part_10(),
        xa_air_rt_w1d_bytes_part_11(),
        xa_air_rt_w1d_bytes_part_12(),
        xa_air_rt_w1d_bytes_part_13(),
        xa_air_rt_w1d_bytes_backref(),
        xa_air_rt_w1d_bytes_crc_pvec(),
        xa_air_rt_w1d_pvec_fma(),
        xa_air_rt_w1d_pvec_sel2(),
        xa_air_rt_w1d_pvec_mask(),
        xa_air_rt_w1d_pvec_mask_f64(),
        xa_air_rt_w1d_pvec_mask_dot(),
        xa_air_rt_w1d_f32_gather()
      )
    )
  );
}

