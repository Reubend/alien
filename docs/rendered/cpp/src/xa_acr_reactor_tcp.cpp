// [Alien pure view (cpp) | 5 fns, 0 structs | 0 effectful]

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

/// Return Alien-S v2 routines for the worker-local hazard-pinned TCP read fast path.
// local
[[nodiscard]] AlVal xa_acr_reactor_tcp_pinned_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_tcp_read_pinned", sexp(
    sexp(al_sym("th"), al_sym("i64")),
    sexp(al_sym("max_b"), al_sym("i64")),
    sexp(al_sym("tmo_ms"), al_sym("i64")),
    sexp(al_sym("pins"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(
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
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("tbl"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
        int64_t{0}
      )
    ),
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
    sexp(al_sym("deadline"), al_sym("i64"), int64_t{-1}),
    sexp(
      al_sym("dlp"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
    ),
    sexp(al_sym("rel_used"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("checked_dtok"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
    sexp(al_sym("ret"), sexp(nullptr))
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("tslot"),
      al_sym("i64"),
      sexp(
        al_sym("+"),
        al_sym("tbl"),
        sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
      )
    ),
    sexp(al_sym("want_gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("th"), int64_t{20}))
  ), sexp(al_sym("while"), sexp(al_sym("=="), int64_t{1}, int64_t{1}), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("!="), al_sym("checked_dtok"), int64_t{0}),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_pins")),
          int64_t{0}
        ),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("tailcall"),
      "rt_acr_tcp_read_core",
      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("th"), int64_t{3})),
      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("max_b"), int64_t{3})),
      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("tmo_ms"), int64_t{3})),
      int64_t{0}
    )
  ), sexp(al_sym("let*"), sexp(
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
    ),
    sexp(
      al_sym("wid_p"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72})
    ),
    sexp(
      al_sym("ps"),
      al_sym("i64"),
      sexp(al_sym("+"), al_sym("pins"), sexp(al_sym("shl"), al_sym("wid_p"), int64_t{6}))
    )
  ), sexp(
    al_sym("store-rel"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("ps")),
    int64_t{0},
    al_sym("th")
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("st"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("tslot")),
        int64_t{8}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("st"), int64_t{2097151}), int64_t{0}),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st"), int64_t{2097152}), int64_t{0}),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tslot")),
          int64_t{0}
        ),
        al_sym("want_gen")
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ps")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("st"), int64_t{4194304}), int64_t{0}),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("st"), int64_t{54}), int64_t{511}),
        sexp(al_sym("+"), al_sym("wid_p"), int64_t{1})
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ps")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rem_ms"), al_sym("i64"), al_sym("tmo_ms"))),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("deadline"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("left"),
                al_sym("i64"),
                sexp(al_sym("-"), al_sym("deadline"), sexp(al_sym("call"), "rt_acr_now_ns"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("left"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("set!"),
              al_sym("rem_ms"),
              sexp(
                al_sym("sdiv"),
                sexp(al_sym("+"), al_sym("left"), int64_t{999999}),
                int64_t{1000000}
              )
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_acr_tcp_read_core",
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("th"), int64_t{3})),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("max_b"), int64_t{3})),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rem_ms"), int64_t{3})),
          int64_t{0}
        )
      )
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("fd"),
        al_sym("i64"),
        sexp(al_sym("-"), sexp(al_sym("and"), al_sym("st"), int64_t{2097151}), int64_t{1})
      ),
      sexp(
        al_sym("epp"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("fdst"), int64_t{0}),
            sexp(al_sym("u<"), al_sym("fd"), int64_t{1048576})
          ),
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), al_sym("fdst"), int64_t{4}),
            sexp(al_sym("shl"), al_sym("fd"), int64_t{6})
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("e0"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("epp"), int64_t{0}),
          int64_t{0},
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("epp")),
              int64_t{0}
            )
          )
        )
      ),
      sexp(al_sym("wtok"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("checked_dtok"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("dtok"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tslot")),
              int64_t{16}
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("checked_dtok"), int64_t{1}),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("dtok"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tslot")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("epp"), int64_t{0}),
                sexp(al_sym("!="), al_sym("tmo_ms"), int64_t{0}),
                sexp(al_sym("=="), al_sym("e0"), sexp(al_sym("-"), al_sym("dtok"), int64_t{1}))
              ),
              sexp(al_sym("set!"), al_sym("wtok"), al_sym("dtok"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("wtok"), int64_t{0}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("rb_pages"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_rbufs")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("buf"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rb_pages"), int64_t{0}),
              sexp(
                al_sym("+"),
                al_sym("rb_pages"),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("+"), al_sym("wid_p"), sexp(al_sym("shl"), al_sym("wid_p"), int64_t{1})),
                  int64_t{16}
                )
              ),
              sexp(al_sym("call"), "rt_acr_tcp_rbuf")
            )
          ),
          sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("buf"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ps")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
          sexp(
            al_sym("set!"),
            al_sym("rc"),
            sexp(
              al_sym("sys"),
              al_sym("recvfrom"),
              al_sym("fd"),
              al_sym("buf"),
              al_sym("max_b"),
              int64_t{64},
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("rc"), int64_t{-11}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("<"), al_sym("rc"), al_sym("max_b")),
                sexp(al_sym("!="), al_sym("epp"), int64_t{0}),
                sexp(al_sym("<"), al_sym("e0"), int64_t{2147483648LL})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tslot")),
                int64_t{16},
                sexp(al_sym("+"), al_sym("e0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load-acq"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tslot")), int64_t{8}),
                    int64_t{2097152}
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("set!"), al_sym("rc"), int64_t{-1})
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ps")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                  sexp(al_sym("data"), "acr_d_reactor_empty"),
                  sexp(nullptr)
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("buf"), al_sym("rc"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tmo_ms"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ps")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("wdl"), al_sym("i64"), int64_t{-1}),
        sexp(al_sym("relp"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rel_used"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("rel_used"), int64_t{1}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("dlp")),
              int64_t{0},
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{86400000}),
                  int64_t{86400000},
                  al_sym("tmo_ms")
                ),
                int64_t{1000000}
              )
            ),
            sexp(al_sym("set!"), al_sym("relp"), al_sym("dlp"))
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("d2"), al_sym("i64")), sexp(al_sym("w2"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_acr_net_wait_dl", al_sym("deadline"), al_sym("tmo_ms")),
            sexp(al_sym("set!"), al_sym("deadline"), al_sym("d2")),
            sexp(al_sym("set!"), al_sym("wdl"), al_sym("w2"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{0}),
          sexp(al_sym("=="), al_sym("relp"), int64_t{0}),
          sexp(al_sym("<"), al_sym("wdl"), int64_t{0})
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ps")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("pdl"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("relp"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("relp")),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("wdl"), int64_t{0}),
                int64_t{0},
                al_sym("wdl")
              )
            )
          ),
          sexp(
            al_sym("wr"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("relp"), int64_t{0}),
                sexp(al_sym(">="), al_sym("tmo_ms"), int64_t{50}),
                sexp(al_sym("u<"), al_sym("fd"), int64_t{1048576})
              ),
              sexp(
                al_sym("call"),
                "rt_acr_reactor_wait_park_fast",
                al_sym("fd"),
                al_sym("th"),
                al_sym("tslot"),
                al_sym("relp"),
                al_sym("cw"),
                al_sym("wtok")
              ),
              sexp(
                al_sym("call"),
                "rt_acr_reactor_wait_park",
                al_sym("fd"),
                int64_t{1},
                al_sym("pdl"),
                sexp(al_sym("+"), al_sym("th"), int64_t{1}),
                int64_t{0},
                sexp(al_sym("or"), int64_t{1}, sexp(al_sym("shl"), al_sym("wtok"), int64_t{1}))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("relp"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dlp")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("d"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("deadline"), al_sym("d"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("wr"), int64_t{0}),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    )
  ))))))));
}

/// Return Alien-S v2 routines for the worker-local hazard-pinned io_uring pbuf read fast path.
// local
[[nodiscard]] AlVal xa_acr_reactor_tcp_upb_pinned_routines() {
  return al_quasiquote(sexp(sexp(al_sym("routine"), "rt_acr_upb_read_pinned", sexp(
    sexp(al_sym("th"), al_sym("i64")),
    sexp(al_sym("max_b"), al_sym("i64")),
    sexp(al_sym("tmo_ms"), al_sym("i64")),
    sexp(al_sym("pins"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("tbl"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
        int64_t{0}
      )
    ),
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
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
      sexp(al_sym("=="), al_sym("fdst"), int64_t{0}),
      sexp(al_sym("=="), al_sym("shs"), int64_t{0}),
      sexp(al_sym("=="), al_sym("cw"), int64_t{0})
    ),
    sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("wid"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72})
    ),
    sexp(al_sym("want"), al_sym("i64"), sexp(al_sym("+"), al_sym("wid"), int64_t{1})),
    sexp(
      al_sym("tslot"),
      al_sym("i64"),
      sexp(
        al_sym("+"),
        al_sym("tbl"),
        sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
      )
    ),
    sexp(al_sym("want_gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("th"), int64_t{20})),
    sexp(
      al_sym("ps"),
      al_sym("i64"),
      sexp(al_sym("+"), al_sym("pins"), sexp(al_sym("shl"), al_sym("wid"), int64_t{6}))
    ),
    sexp(
      al_sym("lbuf"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
    ),
    sexp(
      al_sym("w"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{208}))
    )
  ), sexp(
    al_sym("store-rel"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("ps")),
    int64_t{0},
    al_sym("th")
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("st"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("tslot")),
        int64_t{8}
      )
    ),
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(al_sym("-"), sexp(al_sym("and"), al_sym("st"), int64_t{2097151}), int64_t{1})
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st"), int64_t{2097152}), int64_t{0}),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tslot")),
          int64_t{0}
        ),
        al_sym("want_gen")
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ps")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("st"), int64_t{4194304}), int64_t{0}),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("st"), int64_t{54}), int64_t{511}),
        al_sym("want")
      ),
      sexp(al_sym("u>="), al_sym("fd"), int64_t{65536}),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tslot")),
          int64_t{32}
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
            sexp(al_sym("+"), al_sym("fdst"), sexp(al_sym("shl"), al_sym("fd"), int64_t{6}))
          ),
          int64_t{16}
        ),
        al_sym("want")
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ps")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("sb"),
      al_sym("i64"),
      sexp(al_sym("+"), al_sym("shs"), sexp(al_sym("shl"), al_sym("wid"), int64_t{7}))
    ),
    sexp(
      al_sym("sp"),
      al_sym("i64"),
      sexp(al_sym("+"), al_sym("fdst"), sexp(al_sym("shl"), al_sym("fd"), int64_t{6}))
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
    sexp(al_sym("wk"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("act"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ps")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
    )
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
      al_sym("r"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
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
      sexp(al_sym("=="), al_sym("r"), int64_t{0}),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{216}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("<="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{376}),
        int64_t{0}
      ),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4064}
        ),
        int64_t{0}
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
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ps")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("e"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_acr_upb_ent", al_sym("r"), al_sym("fd"))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("=="),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0}),
      int64_t{0}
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
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ps")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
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
        al_sym("!="),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tslot")),
            int64_t{8}
          ),
          int64_t{2097152}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tslot")),
          int64_t{0}
        ),
        al_sym("want_gen")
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
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ps")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("tslot")),
    int64_t{16},
    int64_t{0}
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(
        al_sym("=="),
        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8}),
        sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
      ),
      sexp(
        al_sym("=="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{24}),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("q_empty"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cw")),
                  int64_t{8}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cw")),
                  int64_t{80}
                ),
                int64_t{0}
              )
            ),
            int64_t{1},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("pend"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("pend"), int64_t{0}),
        sexp(
          al_sym("call-void"),
          "rt_acr_uring_submit_wait",
          al_sym("r"),
          al_sym("pend"),
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("q_empty"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_uring_needs_enter", al_sym("r")),
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_acr_uring_wait", al_sym("r"), int64_t{0})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
            int64_t{0}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{216}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("q_empty"), int64_t{0}),
            sexp(
              al_sym(">="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i32"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{104})
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{96})
                      ),
                      int64_t{0}
                    )
                  )
                ),
                int64_t{4294967295LL}
              ),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("wk"),
          sexp(
            al_sym("call"),
            "rt_acr_uring_harvest_locked",
            al_sym("sb"),
            al_sym("r"),
            int64_t{0}
          )
        )
      )
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("got"),
        al_sym("i64"),
        sexp(
          al_sym("call"),
          "rt_acr_upb_take_locked",
          al_sym("r"),
          al_sym("e"),
          al_sym("lbuf"),
          al_sym("max_b")
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">"), al_sym("got"), int64_t{0}),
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
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ps")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("wk"), int64_t{0}),
          sexp(
            al_sym("call"),
            "rt_acr_wake_batch_on_worker",
            al_sym("cw"),
            al_sym("wk"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("lbuf"), al_sym("got"))
        )
      )
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("end"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{24})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("end"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cl"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tslot")),
                int64_t{8}
              ),
              int64_t{2097152}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{24},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sb")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ps")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("wk"), int64_t{0}),
          sexp(
            al_sym("call"),
            "rt_acr_wake_batch_on_worker",
            al_sym("cw"),
            al_sym("wk"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("end"), int64_t{1}),
              sexp(al_sym("=="), al_sym("cl"), int64_t{0})
            ),
            sexp(al_sym("data"), "acr_d_reactor_empty"),
            sexp(nullptr)
          )
        )
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(
        al_sym("=="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0}),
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
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ps")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("wk"), int64_t{0}),
        sexp(
          al_sym("call"),
          "rt_acr_wake_batch_on_worker",
          al_sym("cw"),
          al_sym("wk"),
          int64_t{0}
        )
      ),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("wp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w"))),
      sexp(
        al_sym("rel"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{0}),
          sexp(
            al_sym("*"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{86400000}),
              int64_t{86400000},
              al_sym("tmo_ms")
            ),
            int64_t{1000000}
          ),
          int64_t{0}
        )
      ),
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
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{8}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{16}, al_sym("fd")),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{24}, int64_t{1}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{32}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{40}, al_sym("act")),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{48}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{56}, int64_t{0}),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      al_sym("wp"),
      int64_t{64},
      sexp(al_sym("+"), al_sym("th"), int64_t{1})
    ),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{72}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{80}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{88}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{104}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{112}, int64_t{4}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{120}, al_sym("fh")),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{128}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{144}, al_sym("rel")),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{152}, int64_t{27}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{160}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{168}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{176}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{184}, al_sym("lbuf")),
    sexp(al_sym("store"), al_sym("i64"), al_sym("wp"), int64_t{192}, al_sym("max_b")),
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
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("rel"), int64_t{0}),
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
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("ps")),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("wk"), int64_t{0}),
      sexp(
        al_sym("call"),
        "rt_acr_wake_batch_on_worker",
        al_sym("cw"),
        al_sym("wk"),
        int64_t{0}
      )
    ),
    al_unquote(xa_acr_links_io_fast_handoff_form(int64_t{63})),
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
      al_sym("let"),
      sexp(
        sexp(
          al_sym("rc"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("lbuf"), al_sym("rc"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-1000}),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-105})
        ),
        sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("rc"), int64_t{-2000}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("st2"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tslot")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st2"), int64_t{2097151}), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("st2"), int64_t{2097152}), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tslot")),
                  int64_t{0}
                ),
                al_sym("want_gen")
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("data"), "acr_d_reactor_empty"))
          )
        )
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ))))))))));
}

/// Return Alien-S v2 routines for owned-handle TCP reads: the worker scratch-region lookup, the stack-buffer entry for
/// threads with no ACR worker, and the shared receive loop.
// local
[[nodiscard]] AlVal xa_acr_reactor_tcp_read_core_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_tcp_rbuf",
    nullptr,
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("slot"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_tcp_rbufs")),
        sexp(
          al_sym("pages"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot")),
            int64_t{0}
          )
        ),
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
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("cw"), int64_t{0}),
          sexp(al_sym("u<"), al_sym("cw"), al_sym("warr")),
          sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("cw"), al_sym("warr")), int64_t{49152})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("pages"), int64_t{0}),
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
                int64_t{50200576},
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
              sexp(al_sym("<="), al_sym("m"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("linux-kernel"),
              sexp(al_sym("call"), "rt_acr_madvise", al_sym("m"), int64_t{50200576}, int64_t{15})
            ),
            sexp(al_sym("portable"), sexp(al_sym("progn")))
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
            sexp(
              al_sym("cas"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{0},
              int64_t{0},
              al_sym("m")
            ),
            sexp(
              al_sym("if"),
              al_sym("ok"),
              sexp(al_sym("set!"), al_sym("pages"), al_sym("m")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), int64_t{50200576}),
                sexp(al_sym("set!"), al_sym("pages"), al_sym("seen"))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("+"),
          al_sym("pages"),
          sexp(
            al_sym("shl"),
            sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("cw"), al_sym("warr")), int64_t{6}),
            int64_t{16}
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_tcp_read_stk",
    sexp(
      sexp(al_sym("fd_val"), al_sym("val")),
      sexp(al_sym("max_bytes_val"), al_sym("val")),
      sexp(al_sym("timeout_ms_val"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("sbuf"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("call"),
          "rt_acr_tcp_read_core",
          al_sym("fd_val"),
          al_sym("max_bytes_val"),
          al_sym("timeout_ms_val"),
          al_sym("sbuf")
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_acr_tcp_read_core", sexp(
    sexp(al_sym("fd_val"), al_sym("val")),
    sexp(al_sym("max_bytes_val"), al_sym("val")),
    sexp(al_sym("timeout_ms_val"), al_sym("val")),
    sexp(al_sym("sbuf"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{8}), sexp(al_sym("let"), sexp(
    sexp(al_sym("fw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("fd_val"))),
    sexp(al_sym("mw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("max_bytes_val"))),
    sexp(al_sym("tw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("timeout_ms_val")))
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fw"), int64_t{7}), int64_t{0}),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mw"), int64_t{7}), int64_t{0}),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tw"), int64_t{7}), int64_t{0})
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_err_not_num"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(al_sym("max_b"), al_sym("i64"), sexp(al_sym("sar"), al_sym("mw"), int64_t{3})),
    sexp(al_sym("tmo_ms"), al_sym("i64"), sexp(al_sym("sar"), al_sym("tw"), int64_t{3})),
    sexp(al_sym("th"), al_sym("i64"), sexp(al_sym("sar"), al_sym("fw"), int64_t{3}))
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("<"), al_sym("max_b"), int64_t{0}),
      sexp(al_sym(">"), al_sym("max_b"), int64_t{16777216})
    ),
    sexp(al_sym("ret"), sexp(nullptr))
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("=="), al_sym("sbuf"), int64_t{0}),
      sexp(al_sym(">"), al_sym("max_b"), int64_t{0}),
      sexp(al_sym("<="), al_sym("max_b"), int64_t{65536}),
      sexp(al_sym(">="), al_sym("th"), int64_t{1048576}),
      sexp(al_sym("u<"), al_sym("th"), int64_t{1152921504606846976LL})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("pins"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_pins")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("tbl_p"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("cw_p"),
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
          al_sym("upb_on"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_pbuf_on")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("pins"), int64_t{0}),
          sexp(al_sym("!="), al_sym("tbl_p"), int64_t{0}),
          sexp(al_sym("!="), al_sym("cw_p"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("st0"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    al_sym("tbl_p"),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
                  )
                ),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st0"), int64_t{4194304}), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("st0"), int64_t{54}), int64_t{511}),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cw_p")),
                    int64_t{72}
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("upb_on"), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_acr_tcp_read_pinned",
                al_sym("th"),
                al_sym("max_b"),
                al_sym("tmo_ms"),
                al_sym("pins")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<="), al_sym("max_b"), int64_t{4096}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("tmo_ms"), int64_t{0}),
                    sexp(al_sym(">="), al_sym("tmo_ms"), int64_t{50})
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ur"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_upb_read_pinned",
                        al_sym("th"),
                        al_sym("max_b"),
                        al_sym("tmo_ms"),
                        al_sym("pins")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("ur")), int64_t{0}),
                    sexp(al_sym("ret"), al_sym("ur"))
                  )
                )
              )
            )
          )
        )
      )
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_acr_tcp_fd_get", al_sym("th"))
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
    sexp(al_sym("ret"), sexp(nullptr))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("max_b"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
      sexp(al_sym("ret"), sexp(al_sym("data"), "acr_d_reactor_empty"))
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("u"),
        al_sym("val"),
        sexp(
          al_sym("call"),
          "rt_acr_upb_read",
          al_sym("th"),
          al_sym("fd"),
          al_sym("max_b"),
          al_sym("tmo_ms")
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("u")), int64_t{0}),
      sexp(al_sym("ret"), al_sym("u"))
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("buf"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("mcap"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("deadline"), al_sym("i64"), int64_t{-1}),
      sexp(al_sym("rc"), al_sym("i64"), int64_t{-1}),
      sexp(
        al_sym("tslot"),
        al_sym("i64"),
        sexp(
          al_sym("+"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
            int64_t{0}
          ),
          sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
        )
      ),
      sexp(
        al_sym("epp"),
        al_sym("i64"),
        sexp(al_sym("call"), "rt_acr_reactor_fdep_ptr", al_sym("fd"))
      ),
      sexp(
        al_sym("dtok"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tslot")),
              int64_t{24}
            ),
            int64_t{1}
          ),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tslot")),
            int64_t{16}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("wtok"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("dtok"), int64_t{0}),
            sexp(al_sym("!="), al_sym("epp"), int64_t{0}),
            sexp(al_sym("!="), al_sym("tmo_ms"), int64_t{0})
          ),
          al_sym("dtok"),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("dlp"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
      ),
      sexp(al_sym("rel_used"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("dtok"), int64_t{0}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("tslot")),
        int64_t{16},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("<="),
        al_sym("max_b"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sbuf"), int64_t{0}),
          int64_t{65536},
          int64_t{4096}
        )
      ),
      sexp(al_sym("set!"), al_sym("buf"), al_sym("sbuf")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("max_b"), int64_t{4095}), int64_t{-4096})
          ),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("cap"),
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
            sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("set!"), al_sym("buf"), al_sym("m")),
        sexp(al_sym("set!"), al_sym("mcap"), al_sym("cap"))
      )
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("sbuf"), int64_t{0}),
          sexp(al_sym("=="), al_sym("mcap"), int64_t{0}),
          sexp(al_sym("=="), al_sym("wtok"), int64_t{0})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("buf"), sexp(al_sym("call"), "rt_acr_tcp_rbuf")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("buf"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("e0"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("epp"), int64_t{0}),
              int64_t{0},
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("epp")),
                  int64_t{0}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("wtok"), int64_t{0}),
            sexp(al_sym("!="), al_sym("e0"), sexp(al_sym("-"), al_sym("wtok"), int64_t{1}))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("wtok"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("sbuf"), int64_t{0}),
                sexp(al_sym("=="), al_sym("mcap"), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("buf"), sexp(al_sym("call"), "rt_acr_tcp_rbuf")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("buf"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("rc"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("wtok"), int64_t{0}),
            int64_t{-11},
            sexp(
              al_sym("sys"),
              al_sym("recvfrom"),
              al_sym("fd"),
              al_sym("buf"),
              al_sym("max_b"),
              int64_t{64},
              int64_t{0},
              int64_t{0}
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
          sexp(al_sym("!="), al_sym("rc"), int64_t{-11}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("<"), al_sym("rc"), al_sym("max_b")),
                sexp(al_sym("!="), al_sym("epp"), int64_t{0}),
                sexp(al_sym("<"), al_sym("e0"), int64_t{2147483648LL}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tslot")),
                    int64_t{24}
                  ),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tslot")),
                int64_t{16},
                sexp(al_sym("+"), al_sym("e0"), int64_t{1})
              )
            ),
            sexp(al_sym("break"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tmo_ms"), int64_t{0}),
        sexp(al_sym("break"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wdl"), al_sym("i64"), int64_t{-1}),
          sexp(al_sym("tk"), al_sym("i64"), al_sym("wtok")),
          sexp(al_sym("relp"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("set!"), al_sym("wtok"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rel_used"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("rel_used"), int64_t{1}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dlp")),
                int64_t{0},
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{86400000}),
                    int64_t{86400000},
                    al_sym("tmo_ms")
                  ),
                  int64_t{1000000}
                )
              ),
              sexp(al_sym("set!"), al_sym("relp"), al_sym("dlp"))
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("d2"), al_sym("i64")), sexp(al_sym("w2"), al_sym("i64"))),
              sexp(al_sym("call"), "rt_acr_net_wait_dl", al_sym("deadline"), al_sym("tmo_ms")),
              sexp(al_sym("set!"), al_sym("deadline"), al_sym("d2")),
              sexp(al_sym("set!"), al_sym("wdl"), al_sym("w2"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{0}),
            sexp(al_sym("=="), al_sym("relp"), int64_t{0}),
            sexp(al_sym("<"), al_sym("wdl"), int64_t{0})
          ),
          sexp(al_sym("break"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("wr"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("relp"), int64_t{0}),
                sexp(
                  al_sym("call"),
                  "rt_acr_reactor_wait_fd_rel",
                  al_sym("fd"),
                  int64_t{1},
                  al_sym("relp"),
                  sexp(al_sym("+"), al_sym("th"), int64_t{1}),
                  al_sym("tk")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("tk"), int64_t{0}),
                  sexp(
                    al_sym("call"),
                    "rt_acr_reactor_wait_fd_dl",
                    al_sym("fd"),
                    int64_t{1},
                    al_sym("wdl"),
                    sexp(al_sym("+"), al_sym("th"), int64_t{1})
                  ),
                  sexp(
                    al_sym("call"),
                    "rt_acr_reactor_wait_fd_tok",
                    al_sym("fd"),
                    int64_t{1},
                    al_sym("wdl"),
                    sexp(al_sym("+"), al_sym("th"), int64_t{1}),
                    al_sym("tk")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("relp"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("d"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dlp")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("d"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("deadline"), al_sym("d"))
              )
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("<="), al_sym("wr"), int64_t{0}), sexp(al_sym("break")))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tslot")),
              int64_t{8}
            ),
            int64_t{2097152}
          ),
          int64_t{0}
        )
      ),
      sexp(al_sym("set!"), al_sym("rc"), int64_t{-1})
    ),
    sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
    sexp(
      al_sym("if"),
      sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("mcap"))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
            sexp(al_sym("data"), "acr_d_reactor_empty"),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("out"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("buf"), al_sym("rc"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("mcap"))
      ),
      sexp(al_sym("ret"), al_sym("out"))
    )
  ))))));
}

/// Assemble the worker scratch-region, pinned fast-path, stack-buffer, and general TCP read routines.
[[nodiscard]] AlVal xa_acr_reactor_tcp_read_routines() {
  return xa_acr_reactor_concat(
    al_list(
      xa_acr_reactor_tcp_pinned_routines(),
      xa_acr_reactor_tcp_upb_pinned_routines(),
      xa_acr_reactor_tcp_read_core_routines()
    )
  );
}

/// Return Alien-S v2 routines for the owned-handle TCP peer address query.
[[nodiscard]] AlVal xa_acr_reactor_tcp_peer_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_tcp_peer_format",
    sexp(
      sexp(al_sym("ip"), al_sym("val")),
      sexp(al_sym("family"), al_sym("i64")),
      sexp(al_sym("port"), al_sym("i64")),
      sexp(al_sym("mapped"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("buf"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{64}))
        ),
        sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf"))),
        sexp(
          al_sym("raw"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ip")), int64_t{2})
        ),
        sexp(
          al_sym("n"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("raw")), int64_t{8})
        ),
        sexp(al_sym("pos"), al_sym("i64"), int64_t{64}),
        sexp(al_sym("rem"), al_sym("i64"), al_sym("port"))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("-"), al_sym("pos"), int64_t{1})),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          al_sym("pos"),
          sexp(
            al_sym("trunc"),
            al_sym("i8"),
            sexp(al_sym("+"), int64_t{48}, sexp(al_sym("urem"), al_sym("rem"), int64_t{10}))
          )
        ),
        sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("udiv"), al_sym("rem"), int64_t{10})),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rem"), int64_t{0}), sexp(al_sym("break")))
      ),
      sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("-"), al_sym("pos"), int64_t{1})),
      sexp(
        al_sym("store"),
        al_sym("i8"),
        al_sym("p"),
        al_sym("pos"),
        sexp(al_sym("trunc"), al_sym("i8"), int64_t{58})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("family"), int64_t{10}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("-"), al_sym("pos"), int64_t{1})),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("p"),
            al_sym("pos"),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{93})
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("-"), al_sym("pos"), al_sym("n"))),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("pos"))),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("raw"), int64_t{16})),
        al_sym("n")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("mapped"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("-"), al_sym("pos"), int64_t{7})),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("pos"))),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_tcp_peer_mapped"))
            ),
            int64_t{7}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("family"), int64_t{10}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("-"), al_sym("pos"), int64_t{1})),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("p"),
            al_sym("pos"),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{91})
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("call"),
          "rt_w1s_str_from_buf",
          sexp(al_sym("+"), al_sym("buf"), al_sym("pos")),
          sexp(al_sym("-"), int64_t{64}, al_sym("pos"))
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_tcp_peer_addr",
    sexp(sexp(al_sym("fd_val"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{8}),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("fw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("fd_val")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fw"), int64_t{7}), int64_t{0}),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("th"), al_sym("i64"), sexp(al_sym("sar"), al_sym("fw"), int64_t{3})),
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_tcp_fd_get", al_sym("th"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("tbl"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("ep"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("tbl"),
                sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
              )
            ),
            sexp(
              al_sym("kind"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
                int64_t{-1},
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{24})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("kind"), int64_t{1}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sa_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
              ),
              sexp(
                al_sym("alen_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(al_sym("rc"), al_sym("i64"), int64_t{-1})
            ),
            sexp(
              al_sym("memset"),
              sexp(al_sym("i64->ptr"), al_sym("sa_i")),
              int64_t{0},
              int64_t{32}
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("alen_i")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{32})
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("windows"),
                sexp(
                  al_sym("set!"),
                  al_sym("rc"),
                  sexp(
                    al_sym("call"),
                    "rt_pal_getpeername",
                    al_sym("fd"),
                    al_sym("sa_i"),
                    al_sym("alen_i")
                  )
                )
              ),
              sexp(
                al_sym("apple"),
                sexp(
                  al_sym("set!"),
                  al_sym("rc"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_sys_getpeername",
                    al_sym("fd"),
                    al_sym("sa_i"),
                    al_sym("alen_i")
                  )
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("set!"),
                  al_sym("rc"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_sys_getpeername",
                    al_sym("fd"),
                    al_sym("sa_i"),
                    al_sym("alen_i")
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("alen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("alen_i")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("fam"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i16"),
                      sexp(al_sym("i64->ptr"), al_sym("sa_i")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("port"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sa_i")), int64_t{2})
                      ),
                      int64_t{8}
                    ),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sa_i")), int64_t{3})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("fam"), int64_t{2}),
                  sexp(al_sym(">="), al_sym("alen"), int64_t{16})
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_acr_tcp_peer_format",
                  sexp(al_sym("call"), "rt_acr_fmt_ipv4", sexp(al_sym("+"), al_sym("sa_i"), int64_t{4})),
                  al_sym("fam"),
                  al_sym("port"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("fam"), int64_t{10}),
                  sexp(al_sym(">="), al_sym("alen"), int64_t{28})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("addr"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sa_i"), int64_t{8}))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("addr"), int64_t{0}),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("load"), al_sym("i16"), al_sym("addr"), int64_t{8}),
                        sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
                      ),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("load"), al_sym("i16"), al_sym("addr"), int64_t{10}),
                        sexp(al_sym("trunc"), al_sym("i16"), int64_t{65535})
                      )
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_acr_tcp_peer_format",
                      sexp(al_sym("call"), "rt_acr_fmt_ipv4", sexp(al_sym("+"), al_sym("sa_i"), int64_t{20})),
                      al_sym("fam"),
                      al_sym("port"),
                      int64_t{1}
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_acr_tcp_peer_format",
                      sexp(al_sym("call"), "rt_acr_fmt_ipv6", sexp(al_sym("+"), al_sym("sa_i"), int64_t{8})),
                      al_sym("fam"),
                      al_sym("port"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      )
    )
  ));
}

