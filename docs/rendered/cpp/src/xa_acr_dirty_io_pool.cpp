// [Alien pure view (cpp) | 33 fns, 0 structs | 0 effectful]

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

/// Emit off-heap copy, detach, and free helpers.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_buffers() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_memcpy",
      sexp(
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), al_sym("dst")),
        sexp(al_sym("i64->ptr"), al_sym("src")),
        al_sym("n")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_detach_cstr",
      sexp(
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("stack_buf"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("slen")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("src")), al_sym("k"))
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{0}, int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("slen"), int64_t{4096}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_acr_dio_memcpy",
            al_sym("stack_buf"),
            al_sym("src"),
            al_sym("slen")
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("stack_buf")),
            al_sym("slen"),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
          ),
          sexp(al_sym("ret"), al_sym("stack_buf"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cap"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("slen"), int64_t{1}), int64_t{4095}),
                int64_t{-4096}
              )
            ),
            sexp(
              al_sym("buf"),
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
              sexp(al_sym("<="), al_sym("buf"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("buf"), int64_t{-4096})
            ),
            sexp(al_sym("ret"), int64_t{0}, int64_t{0})
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_dio_memcpy",
            al_sym("buf"),
            al_sym("src"),
            al_sym("slen")
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("buf")),
            al_sym("slen"),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
          ),
          sexp(al_sym("ret"), al_sym("buf"), al_sym("cap"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_detach_bytes",
      sexp(
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("dlen"), al_sym("i64")),
        sexp(al_sym("stack_buf"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("dlen"), int64_t{4096}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_acr_dio_memcpy",
            al_sym("stack_buf"),
            al_sym("src"),
            al_sym("dlen")
          ),
          sexp(al_sym("ret"), al_sym("stack_buf"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cap"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("dlen"), int64_t{4095}), int64_t{-4096})
            ),
            sexp(
              al_sym("buf"),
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
              sexp(al_sym("<="), al_sym("buf"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("buf"), int64_t{-4096})
            ),
            sexp(al_sym("ret"), int64_t{0}, int64_t{0})
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_dio_memcpy",
            al_sym("buf"),
            al_sym("src"),
            al_sym("dlen")
          ),
          sexp(al_sym("ret"), al_sym("buf"), al_sym("cap"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_free_buf",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("cap"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
          sexp(al_sym(">"), al_sym("cap"), int64_t{0})
        ),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
      )
    )
  );
}

/// Emit the fast and slow stream readers.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_streams() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_read_stream",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("scratch"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64"), al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cap"), al_sym("i64"), int64_t{4096}),
          sexp(al_sym("buf"), al_sym("i64"), al_sym("scratch")),
          sexp(al_sym("is_mmap"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("off"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("buf"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("buf"),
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
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("buf"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("buf"), int64_t{-4096})
              ),
              sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1})
            ),
            sexp(al_sym("set!"), al_sym("is_mmap"), int64_t{1})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("off"), al_sym("cap")),
            sexp(
              al_sym("let*"),
              sexp(sexp(al_sym("ncap"), al_sym("i64"), sexp(al_sym("*"), al_sym("cap"), int64_t{2}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("ncap"), int64_t{268435456}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
                  ),
                  sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nbuf"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      al_sym("ncap"),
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
                    sexp(al_sym("<="), al_sym("nbuf"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("nbuf"), int64_t{-4096})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
                    ),
                    sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1})
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_dio_memcpy",
                  al_sym("nbuf"),
                  al_sym("buf"),
                  al_sym("off")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
                ),
                sexp(al_sym("set!"), al_sym("buf"), al_sym("nbuf")),
                sexp(al_sym("set!"), al_sym("cap"), al_sym("ncap")),
                sexp(al_sym("set!"), al_sym("is_mmap"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("read"),
                  al_sym("fd"),
                  sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                  sexp(al_sym("-"), al_sym("cap"), al_sym("off"))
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
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
                ),
                sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1})
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
          )
        ),
        sexp(
          al_sym("ret"),
          al_sym("buf"),
          al_sym("off"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
            al_sym("cap"),
            int64_t{0}
          ),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_read_stream_slow",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("scratch"), al_sym("i64")),
        sexp(al_sym("job"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64"), al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_acr_dio_wait_fd", al_sym("fd"), int64_t{1}, al_sym("job")),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cap"), al_sym("i64"), int64_t{4096}),
          sexp(al_sym("buf"), al_sym("i64"), al_sym("scratch")),
          sexp(al_sym("is_mmap"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("off"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("buf"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("buf"),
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
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("buf"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("buf"), int64_t{-4096})
              ),
              sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1})
            ),
            sexp(al_sym("set!"), al_sym("is_mmap"), int64_t{1})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
              ),
              sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("off"), al_sym("cap")),
            sexp(
              al_sym("let*"),
              sexp(sexp(al_sym("ncap"), al_sym("i64"), sexp(al_sym("*"), al_sym("cap"), int64_t{2}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("ncap"), int64_t{268435456}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
                  ),
                  sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nbuf"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      al_sym("ncap"),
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
                    sexp(al_sym("<="), al_sym("nbuf"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("nbuf"), int64_t{-4096})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
                    ),
                    sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1})
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_dio_memcpy",
                  al_sym("nbuf"),
                  al_sym("buf"),
                  al_sym("off")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
                ),
                sexp(al_sym("set!"), al_sym("buf"), al_sym("nbuf")),
                sexp(al_sym("set!"), al_sym("cap"), al_sym("ncap")),
                sexp(al_sym("set!"), al_sym("is_mmap"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("read"),
                  al_sym("fd"),
                  sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                  sexp(al_sym("-"), al_sym("cap"), al_sym("off"))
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
              sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_acr_dio_wait_fd", al_sym("fd"), int64_t{1}, al_sym("job")),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
                    ),
                    sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1})
                  )
                ),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
                ),
                sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1})
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
          )
        ),
        sexp(
          al_sym("ret"),
          al_sym("buf"),
          al_sym("off"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
            al_sym("cap"),
            int64_t{0}
          ),
          int64_t{0}
        )
      )
    )
  );
}

/// Emit the normalized stat helpers and remaining sandbox budget lookup.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_stat() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_stat_at",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("cpath"), al_sym("i64")),
        sexp(al_sym("stx_flags"), al_sym("i64")),
        sexp(al_sym("fstat_flags"), al_sym("i64")),
        sexp(al_sym("out_i"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{256}))),
            sexp(al_sym("memset"), al_sym("buf"), int64_t{0}, int64_t{256}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("newfstatat"),
                    al_sym("dirfd"),
                    al_sym("cpath"),
                    sexp(al_sym("ptr->i64"), al_sym("buf")),
                    al_sym("fstat_flags")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("rc"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("mode"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("buf"), int64_t{24})
                        ),
                        int64_t{4294967295LL}
                      ),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("buf"), int64_t{16})
                        ),
                        int64_t{4294967295LL}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("out_i")),
                  int64_t{0},
                  al_sym("mode")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("out_i")),
                  int64_t{8},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{48})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("out_i")),
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{88})
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{256}))),
            sexp(al_sym("memset"), al_sym("buf"), int64_t{0}, int64_t{256}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("statx"),
                    al_sym("dirfd"),
                    al_sym("cpath"),
                    al_sym("stx_flags"),
                    int64_t{2047},
                    sexp(al_sym("ptr->i64"), al_sym("buf"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("out_i")),
                    int64_t{0},
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i16"), al_sym("buf"), int64_t{28})
                      ),
                      int64_t{65535}
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("out_i")),
                    int64_t{8},
                    sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{40})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("out_i")),
                    int64_t{16},
                    sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{112})
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{-38}),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{-1})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("memset"), al_sym("buf"), int64_t{0}, int64_t{256}),
                  sexp(
                    al_sym("set!"),
                    al_sym("rc"),
                    sexp(
                      al_sym("sys"),
                      al_sym("newfstatat"),
                      al_sym("dirfd"),
                      al_sym("cpath"),
                      sexp(al_sym("ptr->i64"), al_sym("buf")),
                      al_sym("fstat_flags")
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("mode"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i32"), al_sym("buf"), int64_t{24})
                              ),
                              int64_t{4294967295LL}
                            ),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i32"), al_sym("buf"), int64_t{16})
                              ),
                              int64_t{4294967295LL}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("out_i")),
                        int64_t{0},
                        al_sym("mode")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("out_i")),
                        int64_t{8},
                        sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{48})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("out_i")),
                        int64_t{16},
                        sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{88})
                      ),
                      sexp(al_sym("ret"), int64_t{0})
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("rc"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_stat_fd",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("out_i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("emp_c"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("-"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_dio_empty")),
                int64_t{2}
              ),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_acr_dio_stat_at",
          al_sym("fd"),
          al_sym("emp_c"),
          int64_t{4096},
          int64_t{4096},
          al_sym("out_i")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_stat_path",
      sexp(sexp(al_sym("cpath"), al_sym("i64")), sexp(al_sym("out_i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_acr_dio_stat_at",
        int64_t{-100},
        al_sym("cpath"),
        int64_t{2048},
        int64_t{0},
        al_sym("out_i")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_sb_rem",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("used_sb"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(al_sym("hp-get")),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("mlft"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("used_sb"), al_sym("mlft")),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("ret"), sexp(al_sym("-"), al_sym("mlft"), al_sym("used_sb")))
      )
    )
  );
}

/// Emit argv detachment and buffer growth for sys-exec.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_exec_buffers() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_dio_detach_argv",
    sexp(sexp(al_sym("argv"), al_sym("val")), sexp(al_sym("stack_buf"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64"), al_sym("i64")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("argv")), int64_t{7}),
        int64_t{1}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_pair"),
        sexp(al_sym("ret"), int64_t{0}, int64_t{0})
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("cur"), al_sym("val"), al_sym("argv")),
        sexp(al_sym("argc"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("str_tot"), al_sym("i64"), int64_t{0})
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
          sexp(al_sym(">="), al_sym("argc"), int64_t{1048576}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_dio_argv_big")),
            sexp(al_sym("ret"), int64_t{0}, int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("elem"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                ),
                int64_t{8}
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("elem")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("elem")), int64_t{2})
                  ),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("argc"), int64_t{0}),
                sexp(al_sym(">="), al_sym("slen"), int64_t{480})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), int64_t{0}, int64_t{0})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("str_tot"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("str_tot"), al_sym("slen")), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("str_tot"), int64_t{16777216}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_dio_argv_bytes")),
                sexp(al_sym("ret"), int64_t{0}, int64_t{0})
              )
            ),
            sexp(al_sym("set!"), al_sym("argc"), sexp(al_sym("+"), al_sym("argc"), int64_t{1})),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                ),
                int64_t{16}
              )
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
          sexp(al_sym("ret"), int64_t{0}, int64_t{0})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hdr_bytes"),
            al_sym("i64"),
            sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("argc"), int64_t{1}), int64_t{3})
          ),
          sexp(
            al_sym("need"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("hdr_bytes"), al_sym("str_tot"))
          ),
          sexp(al_sym("buf"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("cap"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("need"), int64_t{4096}),
          sexp(al_sym("set!"), al_sym("buf"), al_sym("stack_buf")),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("cap"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need"), int64_t{4095}), int64_t{-4096})
            ),
            sexp(
              al_sym("set!"),
              al_sym("buf"),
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
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("buf"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("buf"), int64_t{-4096})
              ),
              sexp(al_sym("ret"), int64_t{0}, int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("c2"), al_sym("val"), al_sym("argv")),
            sexp(al_sym("idx"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("off"), al_sym("i64"), al_sym("hdr_bytes"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("idx"), al_sym("argc")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("el"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{1})
                    ),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("eo"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el")), int64_t{2})
                ),
                sexp(
                  al_sym("slen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("eo")), int64_t{8})
                ),
                sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("+"), al_sym("buf"), al_sym("off")))
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_dio_memcpy",
                al_sym("dst"),
                sexp(al_sym("+"), al_sym("eo"), int64_t{16}),
                al_sym("slen")
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("dst")),
                al_sym("slen"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
              ),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("buf")),
                al_sym("idx"),
                int64_t{8},
                int64_t{0},
                al_sym("dst")
              ),
              sexp(
                al_sym("set!"),
                al_sym("off"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("off"), al_sym("slen")), int64_t{1})
              ),
              sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1})),
              sexp(
                al_sym("set!"),
                al_sym("c2"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{1})
                  ),
                  int64_t{16}
                )
              )
            )
          ),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("buf")),
            al_sym("argc"),
            int64_t{8},
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("ret"), al_sym("buf"), al_sym("cap"))
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_dio_grow_buf",
    sexp(
      sexp(al_sym("old_p"), al_sym("i64")),
      sexp(al_sym("used"), al_sym("i64")),
      sexp(al_sym("cap"), al_sym("i64")),
      sexp(al_sym("other_cap"), al_sym("i64")),
      sexp(al_sym("sb_rem"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("ncap"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cap"), int64_t{1}))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("ncap"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("ncap"), int64_t{536870880})
        ),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("sb_rem"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("ncap"), al_sym("sb_rem")),
            sexp(al_sym("u>"), al_sym("other_cap"), al_sym("sb_rem")),
            sexp(
              al_sym("u>"),
              sexp(al_sym("+"), al_sym("ncap"), al_sym("other_cap")),
              al_sym("sb_rem")
            )
          ),
          sexp(al_sym("ret"), int64_t{-2})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("nbuf"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_mmap_anon", al_sym("ncap"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("nbuf"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("used"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_acr_dio_memcpy",
            al_sym("nbuf"),
            al_sym("old_p"),
            al_sym("used")
          )
        ),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("old_p"), al_sym("cap")),
        sexp(al_sym("ret"), al_sym("nbuf"))
      )
    )
  ));
}

/// Emit readiness waits, lookahead, and stdin mode probing.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_line_readiness() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_wait_fd",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("events"), al_sym("i64")),
        sexp(al_sym("job"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pfd"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(al_sym("scnt"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_slow")),
          sexp(al_sym("blocked"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("rc"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("break"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("pfd")),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i32"), al_sym("fd"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            sexp(al_sym("i64->ptr"), al_sym("pfd")),
            int64_t{4},
            sexp(al_sym("trunc"), al_sym("i16"), al_sym("events"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            sexp(al_sym("i64->ptr"), al_sym("pfd")),
            int64_t{6},
            sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
          ),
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
            int64_t{20000000}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("prc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("ppoll"),
                  al_sym("pfd"),
                  int64_t{1},
                  al_sym("ts"),
                  int64_t{0},
                  int64_t{8}
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym(">"), al_sym("prc"), int64_t{0}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("prc"), int64_t{0}),
                sexp(al_sym("!="), al_sym("prc"), int64_t{-4})
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("prc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("blocked"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("blocked"), int64_t{1}),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("scnt")),
                      int64_t{0},
                      int64_t{1}
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_dio_blocked_maybe_grow")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("scnt")),
            int64_t{0},
            int64_t{-1}
          )
        ),
        sexp(al_sym("ret"), al_sym("rc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_rl_lookahead",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bp"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(al_sym("seen_cr"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("fd"), int64_t{0}),
                  sexp(al_sym("call"), "rt_acr_dio_stdin_read1", al_sym("bp"), al_sym("job")),
                  sexp(al_sym("sys"), al_sym("read"), al_sym("fd"), al_sym("bp"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-2}),
              sexp(al_sym("ret"), int64_t{4})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
              sexp(al_sym("continue"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_acr_dio_wait_fd", al_sym("fd"), int64_t{1}, al_sym("job")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{4})
                ),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("seen_cr"), int64_t{0}),
                  int64_t{2},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{4})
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
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("b"), int64_t{10}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("seen_cr"), int64_t{0}),
                    int64_t{2},
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("b"), int64_t{13}),
                  sexp(al_sym("!="), al_sym("seen_cr"), int64_t{0})
                ),
                sexp(al_sym("ret"), int64_t{3})
              ),
              sexp(al_sym("set!"), al_sym("seen_cr"), int64_t{1})
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{3})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_stdin_mode",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cell"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_stdin_mode")),
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_init_lock")),
          sexp(al_sym("m"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("set!"),
          al_sym("m"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cell")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("m"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("m"))
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("set!"),
          al_sym("m"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cell")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("m"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("st_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
              ),
              sexp(
                al_sym("src"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_dio_stat_fd", int64_t{0}, al_sym("st_i"))
              ),
              sexp(
                al_sym("fmt"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                  int64_t{-1},
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("st_i")),
                      int64_t{0}
                    ),
                    int64_t{61440}
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("m"), int64_t{4}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("fmt"), int64_t{49152}),
              sexp(al_sym("set!"), al_sym("m"), int64_t{3})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("fmt"), int64_t{4096}),
                sexp(al_sym("=="), al_sym("fmt"), int64_t{8192})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("fl"),
                    al_sym("i64"),
                    sexp(al_sym("sys"), al_sym("fcntl"), int64_t{0}, int64_t{3}, int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("fl"), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2048}), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("m"), int64_t{2}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("nfd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sys"),
                          al_sym("openat"),
                          int64_t{-100},
                          sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_dio_stdin_path")),
                          int64_t{526592},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("nfd"), int64_t{0}),
                      sexp(
                        al_sym("set!"),
                        al_sym("m"),
                        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("nfd"), int64_t{8}), int64_t{2})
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
                sexp(al_sym(">="), al_sym("fmt"), int64_t{0}),
                sexp(al_sym("!="), al_sym("fmt"), int64_t{49152}),
                sexp(al_sym("!="), al_sym("fmt"), int64_t{4096}),
                sexp(al_sym("!="), al_sym("fmt"), int64_t{8192})
              ),
              sexp(al_sym("set!"), al_sym("m"), int64_t{1})
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cell")),
              int64_t{0},
              al_sym("m")
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(al_sym("ret"), al_sym("m"))
      )
    )
  );
}

/// Emit byte reads, poisoning, and line extraction.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_lines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_dio_stdin_read1",
    sexp(sexp(al_sym("bp"), al_sym("i64")), sexp(al_sym("job"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_dio_stdin_mode")),
        sexp(al_sym("kind"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{255})),
        sexp(al_sym("fd"), al_sym("i64"), sexp(al_sym("shr"), al_sym("m"), int64_t{8}))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{4}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_dio_wait_fd", int64_t{0}, int64_t{1}, al_sym("job")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-2})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{3}),
                sexp(
                  al_sym("sys"),
                  al_sym("recvfrom"),
                  al_sym("fd"),
                  al_sym("bp"),
                  int64_t{1},
                  int64_t{64},
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(al_sym("sys"), al_sym("read"), al_sym("fd"), al_sym("bp"), int64_t{1})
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
            sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_acr_dio_wait_fd", al_sym("fd"), int64_t{1}, al_sym("job")),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), int64_t{-2})
              ),
              sexp(al_sym("continue"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        )
      ),
      sexp(al_sym("ret"), int64_t{-1})
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_dio_rl_poison",
    sexp(sexp(al_sym("ctx"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ctx"), int64_t{0}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_rl_stdin_poison")),
        int64_t{0},
        int64_t{1}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("sym-addr"), "rt_proc_tab"),
                sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("ctx"), int64_t{63}), int64_t{5})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
            al_sym("ctx")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ofd"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("ofd"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("sp"),
                int64_t{24},
                sexp(al_sym("or"), al_sym("ofd"), int64_t{4294967296LL})
              )
            )
          )
        )
      )
    ),
    sexp(al_sym("call-void"), "rt_w1s_proc_unlock")
  ), sexp(al_sym("routine"), "rt_acr_dio_fd_read_line", sexp(
    sexp(al_sym("fd"), al_sym("i64")),
    sexp(al_sym("ctx"), al_sym("i64")),
    sexp(al_sym("sb_rem"), al_sym("i64")),
    sexp(al_sym("job"), al_sym("i64"))
  ), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym(">="), al_sym("sb_rem"), int64_t{0}),
      sexp(al_sym("u>"), int64_t{65536}, al_sym("sb_rem"))
    ),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{88},
        int64_t{2}
      ),
      sexp(al_sym("ret"))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("buf"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{65536}, int64_t{0})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<="), al_sym("buf"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{88},
        int64_t{1}
      ),
      sexp(al_sym("ret"))
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("cap"), al_sym("i64"), int64_t{65536}),
      sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("got"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("lim"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("n"), al_sym("cap")),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("cap"), int64_t{16777216}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("lim"),
                sexp(al_sym("call"), "rt_acr_dio_rl_lookahead", al_sym("fd"), al_sym("job"))
              ),
              sexp(al_sym("break"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ncap"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cap"), int64_t{1}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("sb_rem"), int64_t{0}),
                sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cap"), al_sym("ncap")), al_sym("sb_rem"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{88},
                  int64_t{2}
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nbuf"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1s_mmap_anon", al_sym("ncap"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("nbuf"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{88},
                    int64_t{1}
                  ),
                  sexp(al_sym("ret"))
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_dio_memcpy",
                al_sym("nbuf"),
                al_sym("buf"),
                al_sym("n")
              ),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
              sexp(al_sym("set!"), al_sym("buf"), al_sym("nbuf")),
              sexp(al_sym("set!"), al_sym("cap"), al_sym("ncap"))
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("n"), int64_t{4095}), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("got"), int64_t{0}),
          sexp(al_sym("break"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ctx"), int64_t{0}),
              sexp(
                al_sym("call"),
                "rt_acr_dio_stdin_read1",
                sexp(al_sym("+"), al_sym("buf"), al_sym("n")),
                al_sym("job")
              ),
              sexp(
                al_sym("sys"),
                al_sym("read"),
                al_sym("fd"),
                sexp(al_sym("+"), al_sym("buf"), al_sym("n")),
                int64_t{1}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("got"), int64_t{0}),
            sexp(al_sym("break"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
          sexp(al_sym("continue"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_dio_wait_fd", al_sym("fd"), int64_t{1}, al_sym("job")),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("got"), int64_t{0}),
                sexp(al_sym("break"))
              )
            ),
            sexp(al_sym("continue"))
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("got"), int64_t{0}),
            sexp(al_sym("break"))
          )
        ),
        sexp(al_sym("set!"), al_sym("got"), int64_t{1}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("n"))
            ),
            int64_t{10}
          ),
          sexp(al_sym("break"))
        ),
        sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("lim"), int64_t{3}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
        sexp(al_sym("call-void"), "rt_acr_dio_rl_poison", al_sym("ctx")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{3}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("lim"), int64_t{4}),
      sexp(al_sym("set!"), al_sym("got"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("got"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{64},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{72},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{80},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("lim"), int64_t{2}),
        sexp(
          al_sym("and"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("buf")),
                sexp(al_sym("-"), al_sym("n"), int64_t{1})
              )
            ),
            int64_t{13}
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("-"), al_sym("n"), int64_t{1}))
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{56},
      al_sym("buf")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{64},
      al_sym("n")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{72},
      al_sym("cap")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{80},
      int64_t{1}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{88},
      int64_t{0}
    )
  ))));
}

/// Emit the Darwin directory scan, which uses libSystem rather than getdents64.
// local
[[nodiscard]] AlVal xa_acr_dio_readdir_apple() {
  return sexp(al_sym("apple"), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("dirp"),
      al_sym("i64"),
      sexp(al_sym("call-ext-raw"), "opendir", int64_t{0}, al_sym("cpath"))
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("dirp"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{56},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{64},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{72},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{88},
        int64_t{1}
      ),
      sexp(al_sym("ret"))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(al_sym("cap"), al_sym("i64"), int64_t{4096}),
    sexp(al_sym("out"), al_sym("i64"), al_sym("scratch")),
    sexp(al_sym("is_mmap"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("used"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("out"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("set!"),
        al_sym("out"),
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
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("out"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("out"), int64_t{-4096})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-ext-raw-void"), "closedir", int64_t{0}, al_sym("dirp")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{56},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{64},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{72},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{88},
            int64_t{1}
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(al_sym("set!"), al_sym("is_mmap"), int64_t{1})
    )
  ), sexp(
    al_sym("while"),
    sexp(al_sym("=="), int64_t{1}, int64_t{1}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ent"),
          al_sym("i64"),
          sexp(al_sym("call-ext-raw"), "readdir", int64_t{0}, al_sym("dirp"))
        )
      ),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ent"), int64_t{0}), sexp(al_sym("break"))),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nlen"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i16"),
                sexp(al_sym("i64->ptr"), al_sym("ent")),
                int64_t{18}
              )
            )
          ),
          sexp(al_sym("name_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("ent"), int64_t{21})),
          sexp(al_sym("skip"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("nlen"), int64_t{1}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("name_p")),
                  int64_t{0}
                )
              ),
              int64_t{46}
            )
          ),
          sexp(al_sym("set!"), al_sym("skip"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("nlen"), int64_t{2}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("name_p")),
                  int64_t{0}
                )
              ),
              int64_t{46}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("name_p")),
                  int64_t{1}
                )
              ),
              int64_t{46}
            )
          ),
          sexp(al_sym("set!"), al_sym("skip"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("skip"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("need"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("used"), al_sym("nlen")), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("need"), al_sym("cap")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("ncap"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cap"), int64_t{1}))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u<"), al_sym("ncap"), al_sym("need")),
                  sexp(al_sym("set!"), al_sym("ncap"), sexp(al_sym("shl"), al_sym("ncap"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("ncap"), int64_t{268435456}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("out"), al_sym("cap"))
                    ),
                    sexp(al_sym("call-ext-raw-void"), "closedir", int64_t{0}, al_sym("dirp")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("job")),
                      int64_t{56},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("job")),
                      int64_t{64},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("job")),
                      int64_t{72},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("job")),
                      int64_t{88},
                      int64_t{1}
                    ),
                    sexp(al_sym("ret"))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nout"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("mmap"),
                        int64_t{0},
                        al_sym("ncap"),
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
                      sexp(al_sym("<="), al_sym("nout"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("nout"), int64_t{-4096})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("out"), al_sym("cap"))
                      ),
                      sexp(al_sym("call-ext-raw-void"), "closedir", int64_t{0}, al_sym("dirp")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{56},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{64},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{72},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{88},
                        int64_t{1}
                      ),
                      sexp(al_sym("ret"))
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_dio_memcpy",
                    al_sym("nout"),
                    al_sym("out"),
                    al_sym("used")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("out"), al_sym("cap"))
                  ),
                  sexp(al_sym("set!"), al_sym("out"), al_sym("nout")),
                  sexp(al_sym("set!"), al_sym("cap"), al_sym("ncap")),
                  sexp(al_sym("set!"), al_sym("is_mmap"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nlen"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_acr_dio_memcpy",
                sexp(al_sym("+"), al_sym("out"), al_sym("used")),
                al_sym("name_p"),
                al_sym("nlen")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("out"), sexp(al_sym("+"), al_sym("used"), al_sym("nlen")))
              ),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("used"), al_sym("need"))
          )
        )
      )
    )
  ), sexp(al_sym("call-ext-raw-void"), "closedir", int64_t{0}, al_sym("dirp")), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("job")),
    int64_t{56},
    al_sym("out")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("job")),
    int64_t{64},
    al_sym("used")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("job")),
    int64_t{72},
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
      al_sym("cap"),
      int64_t{0}
    )
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("job")),
    int64_t{88},
    int64_t{0}
  ), sexp(al_sym("ret")))));
}

/// Emit the getdents64 directory scan for the portable branch.
// local
[[nodiscard]] AlVal xa_acr_dio_readdir_portable() {
  return sexp(al_sym("portable"), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("oflags"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
        int64_t{540672},
        int64_t{589824}
      )
    ),
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(
        al_sym("sys"),
        al_sym("openat"),
        int64_t{-100},
        al_sym("cpath"),
        al_sym("oflags"),
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{56},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{64},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{72},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{88},
        int64_t{1}
      ),
      sexp(al_sym("ret"))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("dbuf"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
    ),
    sexp(al_sym("cap"), al_sym("i64"), int64_t{4096}),
    sexp(al_sym("out"), al_sym("i64"), al_sym("scratch")),
    sexp(al_sym("is_mmap"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("used"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("out"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("set!"),
        al_sym("out"),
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
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("out"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("out"), int64_t{-4096})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{56},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{64},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{72},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{88},
            int64_t{1}
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(al_sym("set!"), al_sym("is_mmap"), int64_t{1})
    )
  ), sexp(al_sym("while"), sexp(al_sym("=="), int64_t{1}, int64_t{1}), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("nread"),
      al_sym("i64"),
      sexp(al_sym("sys"), al_sym("getdents64"), al_sym("fd"), al_sym("dbuf"), int64_t{4096})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("nread"), int64_t{-4}),
    sexp(al_sym("continue"))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<="), al_sym("nread"), int64_t{0}),
    sexp(al_sym("break"))
  ), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("pos"), al_sym("i64"), int64_t{0})),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("pos"), al_sym("nread")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ent"), al_sym("i64"), sexp(al_sym("+"), al_sym("dbuf"), al_sym("pos"))),
          sexp(
            al_sym("b0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{16})
            )
          ),
          sexp(
            al_sym("b1"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{17})
            )
          ),
          sexp(
            al_sym("reclen"),
            al_sym("i64"),
            sexp(al_sym("or"), al_sym("b0"), sexp(al_sym("shl"), al_sym("b1"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("reclen"), int64_t{0}),
          sexp(al_sym("break"))
        ),
        sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), al_sym("reclen"))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("name_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("ent"), int64_t{19})),
            sexp(
              al_sym("c0"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("name_p")),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("skip"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{46}),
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
                      sexp(al_sym("i64->ptr"), al_sym("name_p")),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("c1"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("skip"), int64_t{1}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("c1"), int64_t{46}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("name_p")), int64_t{2})
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("skip"), int64_t{1})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("skip"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("nlen"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("name_p")),
                      al_sym("nlen")
                    )
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("nlen"), sexp(al_sym("+"), al_sym("nlen"), int64_t{1}))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("need"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("used"), al_sym("nlen")), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("need"), al_sym("cap")),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("ncap"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cap"), int64_t{1}))),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("u<"), al_sym("ncap"), al_sym("need")),
                      sexp(al_sym("set!"), al_sym("ncap"), sexp(al_sym("shl"), al_sym("ncap"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>"), al_sym("ncap"), int64_t{268435456}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("if"), sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}), sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("out"), al_sym("cap"))),
                        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                        sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{56}, int64_t{0}),
                        sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{64}, int64_t{0}),
                        sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{72}, int64_t{0}),
                        sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{88}, int64_t{1}),
                        sexp(al_sym("ret"))
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("nout"), al_sym("i64"), sexp(al_sym("sys"), al_sym("mmap"), int64_t{0}, al_sym("ncap"), int64_t{3}, int64_t{34}, int64_t{-1}, int64_t{0}))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("or"), sexp(al_sym("<="), al_sym("nout"), int64_t{0}), sexp(al_sym("u>"), al_sym("nout"), int64_t{-4096})),
                        sexp(al_sym("progn"), sexp(al_sym("if"), sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}), sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("out"), al_sym("cap"))), sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{56}, int64_t{0}), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{64}, int64_t{0}), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{72}, int64_t{0}), sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{88}, int64_t{1}), sexp(al_sym("ret")))
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_dio_memcpy",
                        al_sym("nout"),
                        al_sym("out"),
                        al_sym("used")
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
                        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("out"), al_sym("cap"))
                      ),
                      sexp(al_sym("set!"), al_sym("out"), al_sym("nout")),
                      sexp(al_sym("set!"), al_sym("cap"), al_sym("ncap")),
                      sexp(al_sym("set!"), al_sym("is_mmap"), int64_t{1})
                    )
                  )
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_dio_memcpy",
                sexp(al_sym("+"), al_sym("out"), al_sym("used")),
                al_sym("name_p"),
                sexp(al_sym("+"), al_sym("nlen"), int64_t{1})
              ),
              sexp(
                al_sym("set!"),
                al_sym("used"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("used"), al_sym("nlen")), int64_t{1})
              )
            )
          )
        )
      )
    )
  ))), sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("job")),
    int64_t{56},
    al_sym("out")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("job")),
    int64_t{64},
    al_sym("used")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("job")),
    int64_t{72},
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("is_mmap"), int64_t{0}),
      al_sym("cap"),
      int64_t{0}
    )
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("job")),
    int64_t{88},
    int64_t{0}
  ))));
}

/// Emit the directory job with both target branches in the original impl.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_readdir() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_exec_readdir",
      sexp(
        sexp(al_sym("cpath"), al_sym("i64")),
        sexp(al_sym("scratch"), al_sym("i64")),
        sexp(al_sym("job"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        al_unquote(xa_acr_dio_readdir_apple()),
        al_unquote(xa_acr_dio_readdir_portable())
      )
    )
  ));
}

/// Emit cleanup for macOS image-activation failure.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_exec_failure() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_exec_fail_job",
      sexp(
        sexp(al_sym("job"), al_sym("i64")),
        sexp(al_sym("cmd0"), al_sym("i64")),
        sexp(al_sym("in_rd"), al_sym("i64")),
        sexp(al_sym("in_wr"), al_sym("i64")),
        sexp(al_sym("out_rd"), al_sym("i64")),
        sexp(al_sym("out_wr"), al_sym("i64")),
        sexp(al_sym("err_rd"), al_sym("i64")),
        sexp(al_sym("err_wr"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_rd")),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_rd")),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_wr")),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_rd")),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_wr")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ob"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{65536}, int64_t{0})
          ),
          sexp(
            al_sym("eb"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{65536}, int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("ob"), int64_t{0}),
            sexp(al_sym("<="), al_sym("eb"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("ob"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ob"), int64_t{65536})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("eb"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("eb"), int64_t{65536})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{1}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("el"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1s_exec_fail_text",
                al_sym("eb"),
                int64_t{65536},
                al_sym("cmd0")
              )
            ),
            sexp(al_sym("jp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("job")))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{56}, int64_t{127}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{64}, al_sym("ob")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{72}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{80}, int64_t{65536}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{96}, al_sym("eb")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{104}, al_sym("el")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{112}, int64_t{65536}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{88}, int64_t{0})
        )
      )
    )
  );
}

/// Emit the parent-side pipe polling, result collection, and child reaping.
// local
[[nodiscard]] AlVal xa_acr_dio_exec_capture() {
  return sexp(al_sym("let"), sexp(
    sexp(al_sym("sin_off"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("in_open"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("out_open"), al_sym("i64"), int64_t{1}),
    sexp(al_sym("err_open"), al_sym("i64"), int64_t{1}),
    sexp(
      al_sym("out_buf"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{65536}, int64_t{0})
    ),
    sexp(al_sym("out_used"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("out_cap"), al_sym("i64"), int64_t{65536}),
    sexp(
      al_sym("err_buf"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{65536}, int64_t{0})
    ),
    sexp(al_sym("err_used"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("err_cap"), al_sym("i64"), int64_t{65536}),
    sexp(al_sym("grow_rc"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("blocked"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("scnt"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_slow")),
    sexp(
      al_sym("pfd"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{24}))
    ),
    sexp(
      al_sym("ts"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
    ),
    sexp(
      al_sym("wst"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym(">"), al_sym("sin_len"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("sys-void"), al_sym("fcntl"), al_sym("in_wr"), int64_t{4}, int64_t{2048}),
      sexp(al_sym("set!"), al_sym("in_open"), int64_t{1})
    ),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr"))
  ), sexp(al_sym("if"), sexp(
    al_sym("or"),
    sexp(al_sym("<="), al_sym("out_buf"), int64_t{0}),
    sexp(al_sym("<="), al_sym("err_buf"), int64_t{0})
  ), sexp(al_sym("set!"), al_sym("grow_rc"), int64_t{-1}), sexp(al_sym("while"), sexp(
    al_sym("!="),
    sexp(
      al_sym("or"),
      sexp(al_sym("or"), al_sym("out_open"), al_sym("err_open")),
      al_sym("in_open")
    ),
    int64_t{0}
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
      int64_t{0}
    ),
    sexp(al_sym("break"))
  ), sexp(
    al_sym("store"),
    al_sym("i32"),
    sexp(al_sym("i64->ptr"), al_sym("pfd")),
    int64_t{0},
    sexp(
      al_sym("trunc"),
      al_sym("i32"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("out_open"), int64_t{0}),
        al_sym("out_rd"),
        int64_t{-1}
      )
    )
  ), sexp(
    al_sym("store"),
    al_sym("i16"),
    sexp(al_sym("i64->ptr"), al_sym("pfd")),
    int64_t{4},
    sexp(
      al_sym("trunc"),
      al_sym("i16"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("out_open"), int64_t{0}),
        int64_t{1},
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("store"),
    al_sym("i16"),
    sexp(al_sym("i64->ptr"), al_sym("pfd")),
    int64_t{6},
    sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
  ), sexp(
    al_sym("store"),
    al_sym("i32"),
    sexp(al_sym("i64->ptr"), al_sym("pfd")),
    int64_t{8},
    sexp(
      al_sym("trunc"),
      al_sym("i32"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("err_open"), int64_t{0}),
        al_sym("err_rd"),
        int64_t{-1}
      )
    )
  ), sexp(
    al_sym("store"),
    al_sym("i16"),
    sexp(al_sym("i64->ptr"), al_sym("pfd")),
    int64_t{12},
    sexp(
      al_sym("trunc"),
      al_sym("i16"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("err_open"), int64_t{0}),
        int64_t{1},
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("store"),
    al_sym("i16"),
    sexp(al_sym("i64->ptr"), al_sym("pfd")),
    int64_t{14},
    sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
  ), sexp(
    al_sym("store"),
    al_sym("i32"),
    sexp(al_sym("i64->ptr"), al_sym("pfd")),
    int64_t{16},
    sexp(
      al_sym("trunc"),
      al_sym("i32"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("in_open"), int64_t{0}),
        al_sym("in_wr"),
        int64_t{-1}
      )
    )
  ), sexp(
    al_sym("store"),
    al_sym("i16"),
    sexp(al_sym("i64->ptr"), al_sym("pfd")),
    int64_t{20},
    sexp(
      al_sym("trunc"),
      al_sym("i16"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("in_open"), int64_t{0}),
        int64_t{4},
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("store"),
    al_sym("i16"),
    sexp(al_sym("i64->ptr"), al_sym("pfd")),
    int64_t{22},
    sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("ts")),
    int64_t{0},
    int64_t{0}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("ts")),
    int64_t{8},
    int64_t{20000000}
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("prc"),
        al_sym("i64"),
        sexp(
          al_sym("sys"),
          al_sym("ppoll"),
          al_sym("pfd"),
          int64_t{3},
          al_sym("ts"),
          int64_t{0},
          int64_t{8}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("prc"), int64_t{-4}),
      sexp(al_sym("continue"))
    ),
    sexp(al_sym("if"), sexp(al_sym("<"), al_sym("prc"), int64_t{0}), sexp(al_sym("break"))),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("prc"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("blocked"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("blocked"), int64_t{1}),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("scnt")),
              int64_t{0},
              int64_t{1}
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_dio_blocked_maybe_grow"),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("in_open"), int64_t{0}),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i16"),
                sexp(al_sym("i64->ptr"), al_sym("pfd")),
                int64_t{22}
              )
            ),
            int64_t{65535}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rem_in"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("sin_len"), al_sym("sin_off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("rem_in"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
            sexp(al_sym("set!"), al_sym("in_open"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("wrc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("write"),
                  al_sym("in_wr"),
                  sexp(al_sym("+"), al_sym("in_buf"), al_sym("sin_off")),
                  al_sym("rem_in")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("wrc"), int64_t{-4}),
                sexp(al_sym("!="), al_sym("wrc"), int64_t{-11})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("wrc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
                  sexp(al_sym("set!"), al_sym("in_open"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("sin_off"),
                    sexp(al_sym("+"), al_sym("sin_off"), al_sym("wrc"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("sin_off"), al_sym("sin_len")),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
                      sexp(al_sym("set!"), al_sym("in_open"), int64_t{0})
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
        sexp(al_sym("!="), al_sym("out_open"), int64_t{0}),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("pfd")), int64_t{6})
            ),
            int64_t{65535}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u>"),
            sexp(al_sym("+"), al_sym("out_used"), int64_t{4096}),
            al_sym("out_cap")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nb"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_dio_grow_buf",
                  al_sym("out_buf"),
                  al_sym("out_used"),
                  al_sym("out_cap"),
                  al_sym("err_cap"),
                  al_sym("sb_rem")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("nb"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("grow_rc"), al_sym("nb")),
                sexp(al_sym("break"))
              )
            ),
            sexp(al_sym("set!"), al_sym("out_buf"), al_sym("nb")),
            sexp(
              al_sym("set!"),
              al_sym("out_cap"),
              sexp(al_sym("shl"), al_sym("out_cap"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rrc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("read"),
                al_sym("out_rd"),
                sexp(al_sym("+"), al_sym("out_buf"), al_sym("out_used")),
                int64_t{4096}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("rrc"), int64_t{-4}),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("rrc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_rd")),
                sexp(al_sym("set!"), al_sym("out_open"), int64_t{0})
              ),
              sexp(
                al_sym("set!"),
                al_sym("out_used"),
                sexp(al_sym("+"), al_sym("out_used"), al_sym("rrc"))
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
        sexp(al_sym("!="), al_sym("err_open"), int64_t{0}),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i16"),
                sexp(al_sym("i64->ptr"), al_sym("pfd")),
                int64_t{14}
              )
            ),
            int64_t{65535}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u>"),
            sexp(al_sym("+"), al_sym("err_used"), int64_t{4096}),
            al_sym("err_cap")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nb"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_dio_grow_buf",
                  al_sym("err_buf"),
                  al_sym("err_used"),
                  al_sym("err_cap"),
                  al_sym("out_cap"),
                  al_sym("sb_rem")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("nb"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("grow_rc"), al_sym("nb")),
                sexp(al_sym("break"))
              )
            ),
            sexp(al_sym("set!"), al_sym("err_buf"), al_sym("nb")),
            sexp(
              al_sym("set!"),
              al_sym("err_cap"),
              sexp(al_sym("shl"), al_sym("err_cap"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rrc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("read"),
                al_sym("err_rd"),
                sexp(al_sym("+"), al_sym("err_buf"), al_sym("err_used")),
                int64_t{4096}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("rrc"), int64_t{-4}),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("rrc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_rd")),
                sexp(al_sym("set!"), al_sym("err_open"), int64_t{0})
              ),
              sexp(
                al_sym("set!"),
                al_sym("err_used"),
                sexp(al_sym("+"), al_sym("err_used"), al_sym("rrc"))
              )
            )
          )
        )
      )
    )
  ))), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
    sexp(
      al_sym("xadd"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("scnt")),
      int64_t{0},
      int64_t{-1}
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("in_open"), int64_t{0}),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr"))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("out_open"), int64_t{0}),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_rd"))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("err_open"), int64_t{0}),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_rd"))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("grow_rc"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("sys-void"), al_sym("kill"), al_sym("pid"), int64_t{9}),
      sexp(
        al_sym("call"),
        "rt_acr_dio_reap_child",
        al_sym("job"),
        al_sym("pid"),
        al_sym("wst"),
        int64_t{-1}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("out_buf"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("out_buf"), al_sym("out_cap"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("err_buf"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("err_buf"), al_sym("err_cap"))
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{88},
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("grow_rc"), int64_t{-2}),
          int64_t{2},
          int64_t{1}
        )
      ),
      sexp(al_sym("ret"))
    )
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("wst")),
    int64_t{0},
    int64_t{0}
  ), sexp(
    al_sym("call"),
    "rt_acr_dio_reap_child",
    al_sym("job"),
    al_sym("pid"),
    al_sym("wst"),
    int64_t{-1}
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("status"),
        al_sym("i64"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("sext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("wst")), int64_t{0})
          ),
          int64_t{65535}
        )
      ),
      sexp(al_sym("sig"), al_sym("i64"), sexp(al_sym("and"), al_sym("status"), int64_t{127})),
      sexp(
        al_sym("code"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sig"), int64_t{0}),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("status"), int64_t{8}), int64_t{255}),
          sexp(al_sym("-"), int64_t{0}, al_sym("sig"))
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{56},
      al_sym("code")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{64},
      al_sym("out_buf")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{72},
      al_sym("out_used")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{80},
      al_sym("out_cap")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{88},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{96},
      al_sym("err_buf")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{104},
      al_sym("err_used")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{112},
      al_sym("err_cap")
    )
  ));
}

/// Emit the sys-exec worker path with capture in the original parent scope.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_exec() {
  return al_quasiquote(sexp(sexp(al_sym("routine"), "rt_acr_dio_exec_sys_exec", sexp(sexp(al_sym("job"), al_sym("i64"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("av_buf"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{24}
      )
    ),
    sexp(
      al_sym("in_buf"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{32}
      )
    ),
    sexp(
      al_sym("sin_len"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{40}
      )
    ),
    sexp(
      al_sym("sb_rem"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{48}
      )
    ),
    sexp(
      al_sym("p1"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
    ),
    sexp(
      al_sym("p2"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
    ),
    sexp(
      al_sym("p3"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
    ),
    sexp(
      al_sym("r1"),
      al_sym("i64"),
      sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p1"), int64_t{524288})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("r1"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{88},
        int64_t{1}
      ),
      sexp(al_sym("ret"))
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("r2"),
        al_sym("i64"),
        sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p2"), int64_t{524288})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("r2"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("sys-void"),
          al_sym("close"),
          sexp(
            al_sym("sext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{0})
          )
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("close"),
          sexp(
            al_sym("sext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{4})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{1}
        ),
        sexp(al_sym("ret"))
      )
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("r3"),
        al_sym("i64"),
        sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p3"), int64_t{524288})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("r3"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("sys-void"),
          al_sym("close"),
          sexp(
            al_sym("sext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{0})
          )
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("close"),
          sexp(
            al_sym("sext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{4})
          )
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("close"),
          sexp(
            al_sym("sext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p2")), int64_t{0})
          )
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("close"),
          sexp(
            al_sym("sext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p2")), int64_t{4})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{1}
        ),
        sexp(al_sym("ret"))
      )
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("in_rd"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{0})
        )
      ),
      sexp(
        al_sym("in_wr"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{4})
        )
      ),
      sexp(
        al_sym("out_rd"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p2")), int64_t{0})
        )
      ),
      sexp(
        al_sym("out_wr"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p2")), int64_t{4})
        )
      ),
      sexp(
        al_sym("err_rd"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p3")), int64_t{0})
        )
      ),
      sexp(
        al_sym("err_wr"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p3")), int64_t{4})
        )
      ),
      sexp(
        al_sym("pid"),
        al_sym("i64"),
        sexp(
          al_sym("sys"),
          al_sym("clone"),
          int64_t{17},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("darwin"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cmd0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("av_buf")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("pid"),
            sexp(
              al_sym("call"),
              "rt_pal_spawn_exec_search",
              al_sym("cmd0"),
              al_sym("av_buf"),
              int64_t{0},
              al_sym("in_rd"),
              al_sym("out_wr"),
              al_sym("err_wr")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_w1s_exec_fail_p", al_sym("pid")),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_acr_dio_exec_fail_job",
                al_sym("job"),
                al_sym("cmd0"),
                al_sym("in_rd"),
                al_sym("in_wr"),
                al_sym("out_rd"),
                al_sym("out_wr"),
                al_sym("err_rd"),
                al_sym("err_wr")
              ),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      sexp(al_sym("portable"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("pid"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_rd")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_rd")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_wr")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_rd")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_wr")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{1}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("pid"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cmd0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("av_buf")),
              int64_t{0}
            )
          ),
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
          sexp(
            al_sym("pbuf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_sig_dfl_child"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("in_rd"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("dup3"), al_sym("in_rd"), int64_t{0}, int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("fcntl"), int64_t{0}, int64_t{2}, int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("out_wr"), int64_t{1}),
          sexp(al_sym("sys-void"), al_sym("dup3"), al_sym("out_wr"), int64_t{1}, int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("fcntl"), int64_t{1}, int64_t{2}, int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("err_wr"), int64_t{2}),
          sexp(al_sym("sys-void"), al_sym("dup3"), al_sym("err_wr"), int64_t{2}, int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("fcntl"), int64_t{2}, int64_t{2}, int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("in_rd")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("in_wr")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("out_rd")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("out_wr")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("err_rd")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("err_wr")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("has_slash"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("clen"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("clen"), int64_t{480}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("cmd0")),
                    al_sym("clen")
                  )
                ),
                int64_t{0}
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
                    sexp(al_sym("i64->ptr"), al_sym("cmd0")),
                    al_sym("clen")
                  )
                ),
                int64_t{47}
              ),
              sexp(al_sym("set!"), al_sym("has_slash"), int64_t{1})
            ),
            sexp(al_sym("set!"), al_sym("clen"), sexp(al_sym("+"), al_sym("clen"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("has_slash"), int64_t{0}),
            sexp(
              al_sym("sys-void"),
              al_sym("execve"),
              al_sym("cmd0"),
              al_sym("av_buf"),
              al_sym("envp")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("clen"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  sexp(al_sym("data"), "acr_d_dio_usrbin"),
                  al_sym("cmd0"),
                  al_sym("pbuf"),
                  al_sym("av_buf"),
                  al_sym("envp")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  sexp(al_sym("data"), "acr_d_dio_bin"),
                  al_sym("cmd0"),
                  al_sym("pbuf"),
                  al_sym("av_buf"),
                  al_sym("envp")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  sexp(al_sym("data"), "acr_d_dio_usrlocbin"),
                  al_sym("cmd0"),
                  al_sym("pbuf"),
                  al_sym("av_buf"),
                  al_sym("envp")
                )
              )
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_write_cstr",
            int64_t{2},
            sexp(al_sym("data"), "acr_d_dio_sexec_pre")
          ),
          sexp(al_sym("call-void"), "rt_write_all", int64_t{2}, al_sym("cmd0"), al_sym("clen")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("has_slash"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_write_cstr",
              int64_t{2},
              sexp(al_sym("data"), "acr_d_dio_sexec_post2")
            ),
            sexp(
              al_sym("call-void"),
              "rt_write_cstr",
              int64_t{2},
              sexp(al_sym("data"), "acr_d_dio_sexec_post")
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_write_cstr",
            int64_t{2},
            sexp(al_sym("data"), "acr_d_dio_nl")
          ),
          sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{127})
        )
      )
    ),
    sexp(al_sym("call"), "rt_acr_dio_publish_child", al_sym("job"), al_sym("pid")),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_rd")),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_wr")),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_wr")),
    al_unquote(xa_acr_dio_exec_capture())
  )))));
}

/// Emit child PID publication, cancellation checks, and reaping.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_child_state() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_publish_child",
      sexp(sexp(al_sym("job"), al_sym("i64")), sexp(al_sym("pid"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{8})
          ),
          sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64})),
          sexp(al_sym("marked"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{120},
          al_sym("pid")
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
          sexp(al_sym("set!"), al_sym("marked"), int64_t{1})
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("marked"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("kill"), al_sym("pid"), int64_t{9})
        ),
        sexp(al_sym("ret"), al_sym("marked"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_cancelled",
      sexp(sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("act"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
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
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_unpublish_child",
      sexp(sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{120},
        int64_t{-1}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("act"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64}))),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_reap_child",
      sexp(
        sexp(al_sym("job"), al_sym("i64")),
        sexp(al_sym("pid"), al_sym("i64")),
        sexp(al_sym("wst"), al_sym("i64")),
        sexp(al_sym("slot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("si"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{128}))
          ),
          sexp(al_sym("wrc"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("apple"),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("si")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("si")),
              int64_t{12},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nh"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_pal_waitid_exited_nowait_nohang", al_sym("pid"), al_sym("si"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("nh"), int64_t{-4}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("nh"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("si")), int64_t{12}),
                      sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("scnt"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_slow"))),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("scnt")),
                    int64_t{0},
                    int64_t{1}
                  ),
                  sexp(al_sym("call-void"), "rt_acr_dio_blocked_maybe_grow"),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_pal_waitid_exited_nowait", al_sym("pid"), al_sym("si")),
                      int64_t{-4}
                    ),
                    sexp(al_sym("set!"), al_sym("pid"), al_sym("pid"))
                  ),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("scnt")),
                    int64_t{0},
                    int64_t{-1}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("si")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nh"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("waitid"),
                    int64_t{1},
                    al_sym("pid"),
                    al_sym("si"),
                    int64_t{16777221},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("nh"), int64_t{-4}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("nh"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("si")), int64_t{0}),
                      sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("scnt"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_slow"))),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("scnt")),
                    int64_t{0},
                    int64_t{1}
                  ),
                  sexp(al_sym("call-void"), "rt_acr_dio_blocked_maybe_grow"),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("sys"),
                        al_sym("waitid"),
                        int64_t{1},
                        al_sym("pid"),
                        al_sym("si"),
                        int64_t{16777220},
                        int64_t{0}
                      ),
                      int64_t{-4}
                    ),
                    sexp(al_sym("set!"), al_sym("pid"), al_sym("pid"))
                  ),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("scnt")),
                    int64_t{0},
                    int64_t{-1}
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_dio_unpublish_child", al_sym("job")),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("slot"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ref_addr"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "acr_dio_proc_refs"),
                  sexp(al_sym("shl"), al_sym("slot"), int64_t{3})
                )
              ),
              sexp(
                al_sym("ts"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              )
            ),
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
            sexp(
              al_sym("while"),
              sexp(
                al_sym(">"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ref_addr")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("set!"),
            al_sym("wrc"),
            sexp(
              al_sym("sys"),
              al_sym("wait4"),
              al_sym("pid"),
              al_sym("wst"),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("wrc"), int64_t{-4}),
            sexp(al_sym("break"))
          )
        ),
        sexp(al_sym("ret"), al_sym("wrc"))
      )
    )
  );
}

/// Emit the worker-side proc-spawn operation.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_proc_spawn() {
  return sexp(sexp(al_sym("routine"), "rt_acr_dio_exec_proc_spawn", sexp(sexp(al_sym("job"), al_sym("i64"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("av_buf"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{24}
      )
    ),
    sexp(al_sym("slot_idx"), al_sym("i64"), int64_t{-1}),
    sexp(al_sym("handle_i"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("tab"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_proc_tab"))
  ), sexp(al_sym("call-void"), "rt_w1s_proc_lock"), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("i"), int64_t{64}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("i"), int64_t{5}))
            ),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("slot_idx"), al_sym("i")),
          sexp(al_sym("break"))
        )
      ),
      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("slot_idx"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{88},
        int64_t{4}
      ),
      sexp(al_sym("ret"))
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("gp"),
        al_sym("ptr"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_proc_generation"))
      ),
      sexp(
        al_sym("gen"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("gp"), int64_t{0})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>="), al_sym("gen"), int64_t{281474976710655LL}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{4}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(al_sym("set!"), al_sym("gen"), sexp(al_sym("+"), al_sym("gen"), int64_t{1})),
    sexp(al_sym("store"), al_sym("i64"), al_sym("gp"), int64_t{0}, al_sym("gen")),
    sexp(
      al_sym("set!"),
      al_sym("handle_i"),
      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen"), int64_t{6}), al_sym("slot_idx"))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("sp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{5}))
          )
        )
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{0}, int64_t{-1}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{8}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{16}, int64_t{-1}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, int64_t{-1})
    )
  ), sexp(al_sym("call-void"), "rt_w1s_proc_unlock"), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("p_in"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
    ),
    sexp(
      al_sym("p_out"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
    ),
    sexp(
      al_sym("r1"),
      al_sym("i64"),
      sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p_in"), int64_t{524288})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("r1"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{5}))
        ),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{88},
        int64_t{1}
      ),
      sexp(al_sym("ret"))
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("r2"),
        al_sym("i64"),
        sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p_out"), int64_t{524288})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("r2"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("sys-void"),
          al_sym("close"),
          sexp(
            al_sym("sext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("p_in")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("close"),
          sexp(
            al_sym("sext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("p_in")),
              int64_t{4}
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{5}))
          ),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{1}
        ),
        sexp(al_sym("ret"))
      )
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("in_rd"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("p_in")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("in_wr"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("p_in")),
            int64_t{4}
          )
        )
      ),
      sexp(
        al_sym("out_rd"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("p_out")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("out_wr"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("p_out")),
            int64_t{4}
          )
        )
      ),
      sexp(
        al_sym("pid"),
        al_sym("i64"),
        sexp(
          al_sym("sys"),
          al_sym("clone"),
          int64_t{17},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("darwin"),
        sexp(
          al_sym("set!"),
          al_sym("pid"),
          sexp(
            al_sym("call"),
            "rt_pal_spawn_exec_search",
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("av_buf")),
              int64_t{0}
            ),
            al_sym("av_buf"),
            int64_t{0},
            al_sym("in_rd"),
            al_sym("out_wr"),
            int64_t{-1}
          )
        )
      ),
      sexp(al_sym("portable"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("pid"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_rd")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_rd")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_wr")),
        sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{5}))
          ),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{1}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("pid"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cmd0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("av_buf")),
              int64_t{0}
            )
          ),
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
          sexp(
            al_sym("pbuf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_sig_dfl_child"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("in_rd"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("fcntl"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("dup3"), al_sym("in_rd"), int64_t{0}, int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("out_wr"), int64_t{1}),
          sexp(al_sym("sys-void"), al_sym("fcntl"), int64_t{1}, int64_t{2}, int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("dup3"), al_sym("out_wr"), int64_t{1}, int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("in_rd")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("in_wr")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("out_rd")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("out_wr")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("has_slash"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("clen"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("clen"), int64_t{480}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("cmd0")),
                    al_sym("clen")
                  )
                ),
                int64_t{0}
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
                    sexp(al_sym("i64->ptr"), al_sym("cmd0")),
                    al_sym("clen")
                  )
                ),
                int64_t{47}
              ),
              sexp(al_sym("set!"), al_sym("has_slash"), int64_t{1})
            ),
            sexp(al_sym("set!"), al_sym("clen"), sexp(al_sym("+"), al_sym("clen"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("has_slash"), int64_t{0}),
            sexp(
              al_sym("sys-void"),
              al_sym("execve"),
              al_sym("cmd0"),
              al_sym("av_buf"),
              al_sym("envp")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("clen"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  sexp(al_sym("data"), "acr_d_dio_usrbin"),
                  al_sym("cmd0"),
                  al_sym("pbuf"),
                  al_sym("av_buf"),
                  al_sym("envp")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  sexp(al_sym("data"), "acr_d_dio_bin"),
                  al_sym("cmd0"),
                  al_sym("pbuf"),
                  al_sym("av_buf"),
                  al_sym("envp")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  sexp(al_sym("data"), "acr_d_dio_usrlocbin"),
                  al_sym("cmd0"),
                  al_sym("pbuf"),
                  al_sym("av_buf"),
                  al_sym("envp")
                )
              )
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_write_cstr",
            int64_t{2},
            sexp(al_sym("data"), "acr_d_dio_pspawn_pre")
          ),
          sexp(al_sym("call-void"), "rt_write_all", int64_t{2}, al_sym("cmd0"), al_sym("clen")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("has_slash"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_write_cstr",
              int64_t{2},
              sexp(al_sym("data"), "acr_d_dio_sexec_post2")
            ),
            sexp(
              al_sym("call-void"),
              "rt_write_cstr",
              int64_t{2},
              sexp(al_sym("data"), "acr_d_dio_sexec_post")
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_write_cstr",
            int64_t{2},
            sexp(al_sym("data"), "acr_d_dio_nl")
          ),
          sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{127})
        )
      )
    ),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_rd")),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_wr")),
    sexp(al_sym("sys-void"), al_sym("fcntl"), al_sym("in_wr"), int64_t{4}, int64_t{2048}),
    sexp(al_sym("sys-void"), al_sym("fcntl"), al_sym("out_rd"), int64_t{4}, int64_t{2048}),
    sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("sp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{5}))
          )
        )
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{8}, al_sym("pid")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{16}, al_sym("in_wr")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, al_sym("out_rd")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{0}, al_sym("handle_i")),
      sexp(
        al_sym("xadd"),
        al_sym("i64"),
        sexp(
          al_sym("i64->ptr"),
          sexp(
            al_sym("+"),
            sexp(al_sym("sym-addr"), "acr_dio_proc_refs"),
            sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{3})
          )
        ),
        int64_t{0},
        int64_t{1}
      )
    ),
    sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
    sexp(al_sym("call"), "rt_acr_dio_publish_child", al_sym("job"), al_sym("pid")),
    sexp(al_sym("call-void"), "rt_acr_dio_unpublish_child", al_sym("job")),
    sexp(
      al_sym("xadd"),
      al_sym("i64"),
      sexp(
        al_sym("i64->ptr"),
        sexp(
          al_sym("+"),
          sexp(al_sym("sym-addr"), "acr_dio_proc_refs"),
          sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{3})
        )
      ),
      int64_t{0},
      int64_t{-1}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{56},
      al_sym("handle_i")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{88},
      int64_t{0}
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_acr_dio_cancel_proc", al_sym("job"), al_sym("handle_i")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{6}
        )
      )
    )
  )))));
}

/// Emit worker operations that read and write subprocess pipes.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_proc_pipes() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_exec_proc_write",
      sexp(sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{24}
            )
          ),
          sexp(
            al_sym("dbuf"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{32}
            )
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{40}
            )
          ),
          sexp(al_sym("slot"), al_sym("i64"), sexp(al_sym("and"), al_sym("hi"), int64_t{63})),
          sexp(
            al_sym("sp_i"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "rt_proc_tab"),
              sexp(al_sym("shl"), al_sym("slot"), int64_t{5})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("dlen"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                  int64_t{0}
                ),
                al_sym("hi")
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{88},
                  int64_t{5}
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("old_fd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                int64_t{16},
                int64_t{-1}
              ),
              sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("old_fd"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{88},
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp_i")),
              int64_t{0}
            ),
            al_sym("hi")
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{5}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fd"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("pid"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{88},
                int64_t{1}
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dupfd"),
                al_sym("i64"),
                sexp(al_sym("sys"), al_sym("fcntl"), al_sym("fd"), int64_t{1030}, int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("dupfd"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{88},
                  int64_t{1}
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "acr_dio_proc_refs"),
                  sexp(al_sym("shl"), al_sym("slot"), int64_t{3})
                )
              ),
              int64_t{0},
              int64_t{1}
            ),
            sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
            sexp(al_sym("call"), "rt_acr_dio_publish_child", al_sym("job"), al_sym("pid")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_dio_write_all",
                    al_sym("dupfd"),
                    al_sym("dbuf"),
                    al_sym("dlen"),
                    al_sym("job")
                  )
                )
              ),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("dupfd")),
              sexp(al_sym("call-void"), "rt_acr_dio_unpublish_child", al_sym("job")),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("sym-addr"), "acr_dio_proc_refs"),
                    sexp(al_sym("shl"), al_sym("slot"), int64_t{3})
                  )
                ),
                int64_t{0},
                int64_t{-1}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{88},
                sexp(al_sym("if"), sexp(al_sym("<"), al_sym("rc"), int64_t{0}), int64_t{1}, int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_acr_dio_cancel_proc", al_sym("job"), al_sym("hi")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{56},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{88},
                    int64_t{6}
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
      "rt_acr_dio_exec_proc_read_line",
      sexp(sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{24}
            )
          ),
          sexp(
            al_sym("sb_rem"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{32}
            )
          ),
          sexp(al_sym("slot"), al_sym("i64"), sexp(al_sym("and"), al_sym("hi"), int64_t{63})),
          sexp(
            al_sym("sp_i"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "rt_proc_tab"),
              sexp(al_sym("shl"), al_sym("slot"), int64_t{5})
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp_i")),
              int64_t{0}
            ),
            al_sym("hi")
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{5}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fd"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                int64_t{24}
              )
            ),
            sexp(
              al_sym("pid"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{88},
                int64_t{1}
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("fd"), int64_t{32}), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{88},
                int64_t{3}
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dupfd"),
                al_sym("i64"),
                sexp(al_sym("sys"), al_sym("fcntl"), al_sym("fd"), int64_t{1030}, int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("dupfd"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{88},
                  int64_t{1}
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "acr_dio_proc_refs"),
                  sexp(al_sym("shl"), al_sym("slot"), int64_t{3})
                )
              ),
              int64_t{0},
              int64_t{1}
            ),
            sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
            sexp(al_sym("call"), "rt_acr_dio_publish_child", al_sym("job"), al_sym("pid")),
            sexp(
              al_sym("call-void"),
              "rt_acr_dio_fd_read_line",
              al_sym("dupfd"),
              al_sym("hi"),
              al_sym("sb_rem"),
              al_sym("job")
            ),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("dupfd")),
            sexp(al_sym("call-void"), "rt_acr_dio_unpublish_child", al_sym("job")),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "acr_dio_proc_refs"),
                  sexp(al_sym("shl"), al_sym("slot"), int64_t{3})
                )
              ),
              int64_t{0},
              int64_t{-1}
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
                int64_t{0}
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
                      sexp(al_sym("i64->ptr"), al_sym("job")),
                      int64_t{88}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("rbuf"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("job")),
                          int64_t{56}
                        )
                      ),
                      sexp(
                        al_sym("rcap"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("job")),
                          int64_t{72}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("rbuf"), int64_t{0}),
                        sexp(al_sym(">"), al_sym("rcap"), int64_t{0})
                      ),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("rbuf"), al_sym("rcap"))
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{56},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{64},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{72},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{80},
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_acr_dio_cancel_proc", al_sym("job"), al_sym("hi")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{88},
                  int64_t{6}
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Emit shared write helpers, termination, and the proc-wait operation.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_proc_wait() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_write_nonblock",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("n")),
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
                  sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                  sexp(al_sym("-"), al_sym("n"), al_sym("off"))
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
              sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
              sexp(al_sym("ret"), int64_t{1}, al_sym("off"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1}, al_sym("off"))
            ),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
          )
        ),
        sexp(al_sym("ret"), int64_t{0}, al_sym("off"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_write_all",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("job"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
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
                  sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                  sexp(al_sym("-"), al_sym("n"), al_sym("off"))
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
              sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_acr_dio_wait_fd", al_sym("fd"), int64_t{4}, al_sym("job")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_cancel_proc",
      sexp(sexp(al_sym("job"), al_sym("i64")), sexp(al_sym("hi"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("a0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{24}
            )
          ),
          sexp(
            al_sym("r0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{56}
            )
          ),
          sexp(
            al_sym("e0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{24},
          al_sym("hi")
        ),
        sexp(al_sym("call-void"), "rt_acr_dio_exec_proc_wait", al_sym("job")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{24},
          al_sym("a0")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("r0")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          al_sym("e0")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_exec_proc_wait",
      sexp(sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{24}
            )
          ),
          sexp(al_sym("slot"), al_sym("i64"), sexp(al_sym("and"), al_sym("hi"), int64_t{63})),
          sexp(
            al_sym("sp_i"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "rt_proc_tab"),
              sexp(al_sym("shl"), al_sym("slot"), int64_t{5})
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp_i")),
              int64_t{0}
            ),
            al_sym("hi")
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{5}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("pid"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("in_w"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("out_raw"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                int64_t{24}
              )
            ),
            sexp(
              al_sym("out_r"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("out_raw"), int64_t{0}),
                int64_t{-1},
                sexp(al_sym("and"), al_sym("out_raw"), int64_t{2147483647})
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sp_i")),
            int64_t{0},
            int64_t{-1}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sp_i")),
            int64_t{8},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sp_i")),
            int64_t{16},
            int64_t{-1}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sp_i")),
            int64_t{24},
            int64_t{-1}
          ),
          sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
          sexp(al_sym("call"), "rt_acr_dio_publish_child", al_sym("job"), al_sym("pid")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("in_w"), int64_t{0}),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_w"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("out_r"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("dbuf"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{2048}))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
                    int64_t{0}
                  ),
                  sexp(al_sym("break"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rc"),
                      al_sym("i64"),
                      sexp(al_sym("sys"), al_sym("read"), al_sym("out_r"), al_sym("dbuf"), int64_t{2048})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
                    sexp(al_sym("continue"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("call"), "rt_acr_dio_wait_fd", al_sym("out_r"), int64_t{1}, al_sym("job")),
                          int64_t{0}
                        ),
                        sexp(al_sym("break"))
                      ),
                      sexp(al_sym("continue"))
                    )
                  ),
                  sexp(al_sym("if"), sexp(al_sym("<="), al_sym("rc"), int64_t{0}), sexp(al_sym("break")))
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("wst"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(al_sym("wrc"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("wst")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("set!"),
              al_sym("wrc"),
              sexp(
                al_sym("call"),
                "rt_acr_dio_reap_child",
                al_sym("job"),
                al_sym("pid"),
                al_sym("wst"),
                al_sym("slot")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("out_r"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_r"))
            ),
            sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp_i")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("wrc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{88},
                  int64_t{1}
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("status"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("wst")), int64_t{0})
                    ),
                    int64_t{65535}
                  )
                ),
                sexp(al_sym("sig"), al_sym("i64"), sexp(al_sym("and"), al_sym("status"), int64_t{127})),
                sexp(
                  al_sym("code"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sig"), int64_t{0}),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("status"), int64_t{8}), int64_t{255}),
                    sexp(al_sym("+"), int64_t{128}, al_sym("sig"))
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{56},
                al_sym("code")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{88},
                int64_t{0}
              )
            )
          )
        )
      )
    )
  );
}

/// Emit slow-lane stream writes and cooperative queue yielding.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_write_slow() {
  return sexp(sexp(al_sym("routine"), "rt_acr_dio_exec_write_slow", sexp(sexp(al_sym("job"), al_sym("i64"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("fd"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{24}
        )
      ),
      sexp(
        al_sym("buf"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{32}
        )
      ),
      sexp(
        al_sym("n"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{40}
        )
      ),
      sexp(
        al_sym("mflags"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{48}
        )
      ),
      sexp(
        al_sym("cpath"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{96}
        )
      ),
      sexp(
        al_sym("oflags"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{104}
        )
      ),
      sexp(
        al_sym("mode"),
        al_sym("i64"),
        sexp(al_sym("and"), al_sym("mflags"), int64_t{4095})
      ),
      sexp(al_sym("scnt"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_slow")),
      sexp(al_sym("qcnt"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_queued")),
      sexp(
        al_sym("ts"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
      ),
      sexp(
        al_sym("pfd"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
      ),
      sexp(al_sym("blocked"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("off"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("scnt")),
              int64_t{0},
              int64_t{-1}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{88},
            int64_t{1}
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ofd"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("openat"),
              int64_t{-100},
              al_sym("cpath"),
              al_sym("oflags"),
              al_sym("mode")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("ofd"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("fd"), al_sym("ofd")),
            sexp(al_sym("break"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ofd"), int64_t{-4}),
          sexp(al_sym("continue"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ofd"), int64_t{-6}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("scnt")),
                int64_t{0},
                int64_t{-1}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{1}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("blocked"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("blocked"), int64_t{1}),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("scnt")),
              int64_t{0},
              int64_t{1}
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_dio_blocked_maybe_grow"),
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
          int64_t{20000000}
        ),
        sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("scnt")),
                int64_t{0},
                int64_t{-1}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{1}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("qcnt")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ofd2"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("openat"),
                  int64_t{-100},
                  al_sym("cpath"),
                  al_sym("oflags"),
                  al_sym("mode")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("ofd2"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("fd"), al_sym("ofd2")),
                sexp(al_sym("break"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ofd2"), int64_t{-6}),
                sexp(al_sym("!="), al_sym("ofd2"), int64_t{-4})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("scnt")),
                    int64_t{0},
                    int64_t{-1}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{88},
                  int64_t{1}
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("scnt")),
                int64_t{0},
                int64_t{-1}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{56},
              int64_t{-1}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{64},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{8}
            ),
            sexp(al_sym("ret"))
          )
        )
      )
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("off"), al_sym("n")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("scnt")),
              int64_t{0},
              int64_t{-1}
            )
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{88},
            int64_t{1}
          ),
          sexp(al_sym("ret"))
        )
      ),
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
              sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
              sexp(al_sym("-"), al_sym("n"), al_sym("off"))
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
          sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("pfd")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("fd"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              sexp(al_sym("i64->ptr"), al_sym("pfd")),
              int64_t{4},
              sexp(al_sym("trunc"), al_sym("i16"), int64_t{4})
            ),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              sexp(al_sym("i64->ptr"), al_sym("pfd")),
              int64_t{6},
              sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
            ),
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
              int64_t{20000000}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("prc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("ppoll"),
                    al_sym("pfd"),
                    int64_t{1},
                    al_sym("ts"),
                    int64_t{0},
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("prc"), int64_t{0}),
                sexp(al_sym("continue"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("prc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("blocked"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("blocked"), int64_t{1}),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("scnt")),
                        int64_t{0},
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_acr_dio_blocked_maybe_grow"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("scnt")),
                          int64_t{0},
                          int64_t{-1}
                        )
                      ),
                      sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{88},
                        int64_t{1}
                      ),
                      sexp(al_sym("ret"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym(">"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("qcnt")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("scnt")),
                          int64_t{0},
                          int64_t{-1}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{56},
                        al_sym("fd")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{64},
                        al_sym("off")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{88},
                        int64_t{8}
                      ),
                      sexp(al_sym("ret"))
                    )
                  )
                )
              ),
              sexp(al_sym("continue"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("scnt")),
                int64_t{0},
                int64_t{-1}
              )
            ),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{1}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
      sexp(
        al_sym("xadd"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("scnt")),
        int64_t{0},
        int64_t{-1}
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{1}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mflags"), int64_t{65536}), int64_t{0}),
      sexp(al_sym("sys-void"), al_sym("fchmod"), al_sym("fd"), al_sym("mode"))
    ),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("job")),
      int64_t{88},
      int64_t{0}
    )
  )));
}

/// Emit dispatch for regular-file reads and their stream handoff.
// local
[[nodiscard]] AlVal xa_acr_dio_dispatch_read() {
  return sexp(sexp(al_sym("if"), sexp(al_sym("=="), al_sym("op"), int64_t{1}), sexp(al_sym("let*"), sexp(
    sexp(al_sym("sb"), al_sym("i64"), al_sym("arg3")),
    sexp(
      al_sym("oflags"),
      al_sym("i64"),
      sexp(
        al_sym("or"),
        int64_t{526336},
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          al_sym("nofollow"),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(
        al_sym("sys"),
        al_sym("openat"),
        int64_t{-100},
        al_sym("arg0"),
        al_sym("oflags"),
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{88},
        int64_t{1}
      ),
      sexp(al_sym("ret"))
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("st_i"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
      ),
      sexp(
        al_sym("src"),
        al_sym("i64"),
        sexp(al_sym("call"), "rt_acr_dio_stat_fd", al_sym("fd"), al_sym("st_i"))
      ),
      sexp(
        al_sym("mode"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("src"), int64_t{0}),
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("st_i")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("fsize"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("src"), int64_t{0}),
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("st_i")),
            int64_t{8}
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("<"), al_sym("src"), int64_t{0}),
        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{16384})
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{1}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{32768}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{1}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("fd")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{64},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{72},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{7}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("fsize"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{56},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{64},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{72},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{0}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(
            sexp(al_sym("b"), al_sym("i64")),
            sexp(al_sym("n"), al_sym("i64")),
            sexp(al_sym("c"), al_sym("i64")),
            sexp(al_sym("e"), al_sym("i64"))
          ),
          sexp(al_sym("call"), "rt_acr_dio_read_stream", al_sym("fd"), al_sym("arg1")),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{56},
            al_sym("b")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{64},
            al_sym("n")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{72},
            al_sym("c")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{88},
            al_sym("e")
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>"), al_sym("fsize"), int64_t{268435456}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{1}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("<="), al_sym("fsize"), int64_t{4096}),
        sexp(al_sym("!="), al_sym("arg1"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("fsize")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("read"),
                  al_sym("fd"),
                  sexp(al_sym("+"), al_sym("arg1"), al_sym("off")),
                  sexp(al_sym("-"), al_sym("fsize"), al_sym("off"))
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
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{88},
                  int64_t{1}
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
          )
        ),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("arg1")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{64},
          al_sym("off")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{72},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("cap"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("fsize"), int64_t{4095}), int64_t{-4096})
        ),
        sexp(
          al_sym("buf"),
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
          sexp(al_sym("<="), al_sym("buf"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("buf"), int64_t{-4096})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{88},
            int64_t{1}
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("fsize")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("read"),
                  al_sym("fd"),
                  sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                  sexp(al_sym("-"), al_sym("fsize"), al_sym("off"))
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
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{88},
                  int64_t{1}
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
          )
        ),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("buf")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{64},
          al_sym("off")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{72},
          al_sym("cap")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    )
  ))));
}

/// Emit dispatch for writes, appends, and bytes-write-file.
// local
[[nodiscard]] AlVal xa_acr_dio_dispatch_write() {
  return sexp(sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), al_sym("op"), int64_t{2}),
      sexp(al_sym("=="), al_sym("op"), int64_t{3})
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("sb"), al_sym("i64"), al_sym("arg3")),
        sexp(
          al_sym("base_fl"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("op"), int64_t{2}),
            int64_t{526913},
            int64_t{527425}
          )
        ),
        sexp(
          al_sym("oflags"),
          al_sym("i64"),
          sexp(
            al_sym("or"),
            al_sym("base_fl"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("op"), int64_t{3}),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2})
              ),
              al_sym("nofollow"),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(
            al_sym("sys"),
            al_sym("openat"),
            int64_t{-100},
            al_sym("arg0"),
            al_sym("oflags"),
            int64_t{420}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("fd"), int64_t{-6}),
              sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("st_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
                ),
                sexp(
                  al_sym("src"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_acr_dio_stat_path", al_sym("arg0"), al_sym("st_i"))
                ),
                sexp(
                  al_sym("mode"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                    int64_t{0},
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("st_i")),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("src"), int64_t{0}),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{4096})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{56},
                    int64_t{-1}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{64},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{104},
                    sexp(al_sym("and"), al_sym("oflags"), int64_t{-65})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{88},
                    int64_t{7}
                  ),
                  sexp(al_sym("ret"))
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{88},
            int64_t{1}
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("st_i"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
            ),
            sexp(
              al_sym("src"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_dio_stat_fd", al_sym("fd"), al_sym("st_i"))
            ),
            sexp(
              al_sym("mode"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                int64_t{0},
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("st_i")),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("src"), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{32768})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{88},
                int64_t{1}
              ),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("wst"), al_sym("i64")), sexp(al_sym("woff"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_acr_dio_write_nonblock",
          al_sym("fd"),
          al_sym("arg1"),
          al_sym("arg2")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wst"), int64_t{1}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{88},
                  int64_t{1}
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{56},
              al_sym("fd")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{64},
              al_sym("woff")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{104},
              sexp(al_sym("and"), al_sym("oflags"), int64_t{-65})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{7}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          sexp(al_sym("if"), sexp(al_sym("<"), al_sym("wst"), int64_t{0}), int64_t{1}, int64_t{0})
        ),
        sexp(al_sym("ret"))
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("op"), int64_t{4}),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("and"), al_sym("arg3"), int64_t{4095})),
        sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("sar"), al_sym("arg3"), int64_t{16})),
        sexp(
          al_sym("oflags"),
          al_sym("i64"),
          sexp(
            al_sym("or"),
            int64_t{526913},
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
              al_sym("nofollow"),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(
            al_sym("sys"),
            al_sym("openat"),
            int64_t{-100},
            al_sym("arg0"),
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
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("fd"), int64_t{-6}),
              sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("st_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
                ),
                sexp(
                  al_sym("src"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_acr_dio_stat_path", al_sym("arg0"), al_sym("st_i"))
                ),
                sexp(
                  al_sym("st_mode"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                    int64_t{0},
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("st_i")),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("src"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("and"), al_sym("st_mode"), int64_t{61440}),
                    int64_t{4096}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{56},
                    int64_t{-1}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{64},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{104},
                    sexp(al_sym("and"), al_sym("oflags"), int64_t{-65})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{88},
                    int64_t{7}
                  ),
                  sexp(al_sym("ret"))
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{88},
            int64_t{1}
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("st_i"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
            ),
            sexp(
              al_sym("src"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_dio_stat_fd", al_sym("fd"), al_sym("st_i"))
            ),
            sexp(
              al_sym("st_mode"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                int64_t{0},
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("st_i")),
                  int64_t{0}
                )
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
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{88},
                int64_t{1}
              ),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("wst"), al_sym("i64")), sexp(al_sym("woff"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_acr_dio_write_nonblock",
          al_sym("fd"),
          al_sym("arg1"),
          al_sym("arg2")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wst"), int64_t{1}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{88},
                  int64_t{1}
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{56},
              al_sym("fd")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{64},
              al_sym("woff")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{104},
              sexp(al_sym("and"), al_sym("oflags"), int64_t{-65})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{7}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("wst"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{1}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("sys-void"), al_sym("fchmod"), al_sym("fd"), al_sym("m")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    )
  ));
}

/// Emit dispatch for stat, mkdir, rename, and unlink jobs.
// local
[[nodiscard]] AlVal xa_acr_dio_dispatch_stat() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{5}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("st_i"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
          ),
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_dio_stat_path", al_sym("arg0"), al_sym("st_i"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("rc")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("rc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{64},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("st_i")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{72},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("st_i")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{80},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("st_i")),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{6}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(al_sym("sys"), al_sym("mkdirat"), int64_t{-100}, al_sym("arg0"), int64_t{493})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("rc")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{7}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("renameat"),
              int64_t{-100},
              al_sym("arg0"),
              int64_t{-100},
              al_sym("arg1")
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("rc")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{8}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(al_sym("sys"), al_sym("unlinkat"), int64_t{-100}, al_sym("arg0"), int64_t{0})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("rc")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Emit dispatch for the remaining path operations, stdin, and subprocess jobs.
// local
[[nodiscard]] AlVal xa_acr_dio_dispatch_paths_and_proc() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{10}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("st_i"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
          ),
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_dio_stat_at",
              int64_t{-100},
              al_sym("arg0"),
              int64_t{2304},
              int64_t{256},
              al_sym("st_i")
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("rc")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("rc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{64},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("st_i")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{72},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("st_i")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{80},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("st_i")),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{11}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("readlinkat"),
              int64_t{-100},
              al_sym("arg0"),
              al_sym("arg1"),
              int64_t{4096}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("rc")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{12}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(al_sym("sys"), al_sym("getcwd"), al_sym("arg0"), int64_t{4096})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("rc")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{13}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("call-void"),
          "rt_acr_dio_exec_readdir",
          al_sym("arg0"),
          al_sym("arg1"),
          al_sym("job")
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{14}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("call-void"),
          "rt_acr_dio_fd_read_line",
          int64_t{0},
          int64_t{0},
          al_sym("arg0"),
          al_sym("job")
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("android"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("op"), int64_t{15}),
            sexp(al_sym("=="), al_sym("op"), int64_t{16})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{1}
            ),
            sexp(al_sym("ret"))
          )
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{15}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_dio_exec_sys_exec", al_sym("job")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{16}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_dio_exec_proc_spawn", al_sym("job")),
            sexp(al_sym("ret"))
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{17}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_acr_dio_exec_proc_write", al_sym("job")),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{18}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_acr_dio_exec_proc_read_line", al_sym("job")),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{19}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_acr_dio_exec_proc_wait", al_sym("job")),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Emit dispatch for SHM waits and both slow-lane stream handoffs.
// local
[[nodiscard]] AlVal xa_acr_dio_dispatch_ring_and_streams() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{20}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wst"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("spin"), al_sym("i64"), int64_t{4000}),
          sexp(al_sym("scnt"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_fast_slow")),
          sexp(al_sym("blocked"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
              sexp(
                al_sym("slice_dl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                    sexp(al_sym("<"), sexp(al_sym("-"), al_sym("arg1"), al_sym("now")), int64_t{100000000})
                  ),
                  al_sym("arg1"),
                  sexp(al_sym("+"), al_sym("now"), int64_t{100000000})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("wst"),
              sexp(
                al_sym("call"),
                "rt_w1s_shm_call_wait",
                al_sym("arg0"),
                al_sym("spin"),
                al_sym("slice_dl")
              )
            ),
            sexp(al_sym("set!"), al_sym("spin"), int64_t{0}),
            sexp(al_sym("if"), sexp(al_sym("!="), al_sym("wst"), int64_t{0}), sexp(al_sym("break"))),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("now2"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("now2"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("now2"), al_sym("arg1"))
                ),
                sexp(al_sym("break"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
                int64_t{0}
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("blocked"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("blocked"), int64_t{1}),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("scnt")),
                  int64_t{0},
                  int64_t{1}
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_dio_fast_maybe_grow")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("blocked"), int64_t{0}),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("scnt")),
            int64_t{0},
            int64_t{-1}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("wst")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{21}),
      sexp(
        al_sym("let-mv"),
        sexp(
          sexp(al_sym("b"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64")),
          sexp(al_sym("c"), al_sym("i64")),
          sexp(al_sym("e"), al_sym("i64"))
        ),
        sexp(
          al_sym("call"),
          "rt_acr_dio_read_stream_slow",
          al_sym("arg0"),
          al_sym("arg1"),
          al_sym("job")
        ),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("arg0")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("b")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{64},
          al_sym("n")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{72},
          al_sym("c")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          al_sym("e")
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{22}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_acr_dio_exec_write_slow", al_sym("job")),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Emit the cancellable lock wait and filesystem sync operations for fd jobs.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_fd() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_flock_identity",
      sexp(
        sexp(al_sym("job"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("capture"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{-9})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{144}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("sys"),
                  al_sym("fstat"),
                  al_sym("fd"),
                  sexp(al_sym("ptr->i64"), al_sym("st"))
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-9})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("dev"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
                ),
                sexp(
                  al_sym("ino"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("capture"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{40},
                    al_sym("dev")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{48},
                    al_sym("ino")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("!="),
                      al_sym("dev"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{40}
                      )
                    ),
                    sexp(
                      al_sym("!="),
                      al_sym("ino"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{48}
                      )
                    )
                  ),
                  sexp(al_sym("ret"), int64_t{-9})
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_flock_wait",
      sexp(
        sexp(al_sym("job"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{-125})
          ),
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
                sexp(al_sym("ret"), int64_t{-125})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("call"),
                "rt_acr_dio_flock_identity",
                al_sym("job"),
                al_sym("fd"),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{-9})
          ),
          sexp(
            al_sym("set!"),
            al_sym("rc"),
            sexp(al_sym("sys"), al_sym("flock"), al_sym("fd"), al_sym("op"))
          )
        ),
        sexp(al_sym("ret"), al_sym("rc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_sync_dir",
      sexp(sexp(al_sym("cpath"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("flags"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
              int64_t{589824},
              int64_t{540672}
            )
          ),
          sexp(al_sym("fd"), al_sym("i64"), int64_t{-4}),
          sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), al_sym("fd"), int64_t{-4}),
          sexp(
            al_sym("set!"),
            al_sym("fd"),
            sexp(
              al_sym("sys"),
              al_sym("openat"),
              int64_t{-100},
              al_sym("cpath"),
              al_sym("flags"),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("fd"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
          sexp(al_sym("set!"), al_sym("rc"), sexp(al_sym("sys"), al_sym("fsync"), al_sym("fd")))
        ),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(al_sym("ret"), al_sym("rc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_exec_fd",
      sexp(
        sexp(al_sym("job"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("arg0"), al_sym("i64")),
        sexp(al_sym("arg1"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{23}),
          sexp(
            al_sym("set!"),
            al_sym("rc"),
            sexp(
              al_sym("call"),
              "rt_acr_dio_flock_wait",
              al_sym("job"),
              al_sym("arg0"),
              al_sym("arg1")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("op"), int64_t{24}),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
              sexp(
                al_sym("set!"),
                al_sym("rc"),
                sexp(al_sym("sys"), al_sym("fdatasync"), al_sym("arg0"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("rc"),
              sexp(al_sym("call"), "rt_acr_dio_sync_dir", al_sym("arg0"))
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          al_sym("rc")
        )
      )
    )
  );
}

/// Emit worker dispatch, splicing op fragments under the same job locals.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_dispatch() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_exec_job",
      sexp(sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("op"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("arg0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{24}
            )
          ),
          sexp(
            al_sym("arg1"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{32}
            )
          ),
          sexp(
            al_sym("arg2"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{40}
            )
          ),
          sexp(
            al_sym("arg3"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{48}
            )
          ),
          sexp(
            al_sym("nofollow"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
              int64_t{131072},
              int64_t{32768}
            )
          )
        ),
        al_unquote_splice(xa_acr_dio_dispatch_read()),
        al_unquote_splice(xa_acr_dio_dispatch_write()),
        al_unquote_splice(xa_acr_dio_dispatch_stat()),
        al_unquote_splice(xa_acr_dio_dispatch_paths_and_proc()),
        al_unquote_splice(xa_acr_dio_dispatch_ring_and_streams()),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("op"), int64_t{23}),
            sexp(al_sym("<="), al_sym("op"), int64_t{25})
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_dio_exec_fd",
            al_sym("job"),
            al_sym("op"),
            al_sym("arg0"),
            al_sym("arg1")
          )
        )
      )
    )
  ));
}

/// Emit lane selection and OS thread creation.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_spawn() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_op_is_fast",
      sexp(sexp(al_sym("op"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("op"), int64_t{1}),
              sexp(al_sym("<="), al_sym("op"), int64_t{8})
            ),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("op"), int64_t{10}),
              sexp(al_sym("<="), al_sym("op"), int64_t{13})
            ),
            sexp(al_sym("=="), al_sym("op"), int64_t{20})
          ),
          int64_t{1},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_spawn_worker",
      sexp(sexp(al_sym("wid"), al_sym("i64")), sexp(al_sym("lane"), al_sym("i64"))),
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
              ),
              sexp(
                al_sym("entry"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("lane"), int64_t{0}),
                  sexp(al_sym("sym-addr"), "rt_acr_dio_fast_worker_entry"),
                  sexp(al_sym("sym-addr"), "rt_acr_dio_worker_entry")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(
                  al_sym("call"),
                  "rt_pal_thread_spawn_tc",
                  al_sym("entry"),
                  al_sym("wid"),
                  al_sym("tc"),
                  al_sym("tid_out")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                sexp(al_sym("ret"), int64_t{-1})
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("android"),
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
              ),
              sexp(
                al_sym("entry"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("lane"), int64_t{0}),
                  sexp(al_sym("sym-addr"), "rt_acr_dio_fast_worker_entry"),
                  sexp(al_sym("sym-addr"), "rt_acr_dio_worker_entry")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(
                  al_sym("call"),
                  "rt_pal_thread_spawn_tc",
                  al_sym("entry"),
                  al_sym("wid"),
                  al_sym("tc"),
                  al_sym("tid_out")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                sexp(al_sym("ret"), int64_t{-1})
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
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
              sexp(al_sym("ret"), int64_t{-1})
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
                sexp(al_sym("ret"), int64_t{-1})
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
                  sexp(al_sym("ret"), int64_t{-1})
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("entry"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("lane"), int64_t{0}),
                      sexp(al_sym("sym-addr"), "rt_acr_dio_fast_worker_entry"),
                      sexp(al_sym("sym-addr"), "rt_acr_dio_worker_entry")
                    )
                  ),
                  sexp(
                    al_sym("tid"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_clone_thread",
                      al_sym("entry"),
                      al_sym("wid"),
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
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{524288}),
                    sexp(al_sym("ret"), int64_t{-1})
                  )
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

/// Emit elastic growth for both lanes and lane-specific job classification.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_grow() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_maybe_grow",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_nworkers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("q"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_queued")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("r"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_running")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("s"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_slow")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_readers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_base")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("lim"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("b"), int64_t{56}),
                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("base"), al_sym("s")), int64_t{64})
              ),
              int64_t{64},
              sexp(al_sym("+"), al_sym("base"), al_sym("s"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("q"), int64_t{0}),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("q"), al_sym("r")), al_sym("nw")),
            sexp(al_sym(">="), al_sym("nw"), al_sym("lim")),
            sexp(al_sym(">="), al_sym("nw"), int64_t{64})
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_init_lock"))),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
          sexp(
            al_sym("set!"),
            al_sym("nw"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_nworkers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("q"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_queued")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("r"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_running")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("s"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_slow")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("b"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_readers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("lim"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("b"), int64_t{56}),
                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("base"), al_sym("s")), int64_t{64})
              ),
              int64_t{64},
              sexp(al_sym("+"), al_sym("base"), al_sym("s"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("q"), int64_t{0}),
              sexp(al_sym(">"), sexp(al_sym("+"), al_sym("q"), al_sym("r")), al_sym("nw")),
              sexp(al_sym("<"), al_sym("nw"), al_sym("lim")),
              sexp(al_sym("<"), al_sym("nw"), int64_t{64})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_dio_spawn_worker", al_sym("nw"), int64_t{0}),
                int64_t{0}
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_nworkers")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("nw"), int64_t{1})
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_blocked_maybe_grow",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_acr_dio_maybe_grow"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_deferred")),
          sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_slow")),
          sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_nworkers")),
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("n")),
              int64_t{0}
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
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("d")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("<"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("s")),
                int64_t{0}
              ),
              al_sym("nw")
            ),
            sexp(al_sym(">="), al_sym("nw"), int64_t{64})
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_init_lock"))),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
          sexp(
            al_sym("set!"),
            al_sym("nw"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("n")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("d")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym(">="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("s")),
                  int64_t{0}
                ),
                al_sym("nw")
              ),
              sexp(al_sym("<"), al_sym("nw"), int64_t{64})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_dio_spawn_worker", al_sym("nw"), int64_t{0}),
                int64_t{0}
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("n")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("nw"), int64_t{1})
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_fast_maybe_grow",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_nworkers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("q"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_queued")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("r"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_running")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("s"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_slow")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_readers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_base")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("lim"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("b"), int64_t{24}),
                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("base"), al_sym("s")), int64_t{25})
              ),
              int64_t{25},
              sexp(al_sym("+"), al_sym("base"), al_sym("s"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("q"), int64_t{0}),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("q"), al_sym("r")), al_sym("nw")),
            sexp(al_sym(">="), al_sym("nw"), al_sym("lim")),
            sexp(al_sym(">="), al_sym("nw"), int64_t{32})
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_fast_init_lock"))),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
          sexp(
            al_sym("set!"),
            al_sym("nw"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_nworkers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("q"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_queued")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("r"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_running")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("s"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_slow")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("b"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_readers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("lim"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("b"), int64_t{24}),
                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("base"), al_sym("s")), int64_t{25})
              ),
              int64_t{25},
              sexp(al_sym("+"), al_sym("base"), al_sym("s"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("q"), int64_t{0}),
              sexp(al_sym(">"), sexp(al_sym("+"), al_sym("q"), al_sym("r")), al_sym("nw")),
              sexp(al_sym("<"), al_sym("nw"), al_sym("lim")),
              sexp(al_sym("<"), al_sym("nw"), int64_t{32})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_dio_spawn_worker", al_sym("nw"), int64_t{1}),
                int64_t{0}
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_nworkers")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("nw"), int64_t{1})
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_job_blocking",
      sexp(sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("op"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("op"), int64_t{14}),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("op"), int64_t{18}),
                sexp(al_sym("<="), al_sym("op"), int64_t{21})
              )
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    )
  );
}

/// Emit cancellation and resource cleanup for queued work.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_cancel() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_cancel_job",
      sexp(sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("op"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("arg0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{24}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("op"), int64_t{21}),
            sexp(al_sym("=="), al_sym("op"), int64_t{22})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("arg0"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("arg0"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{56},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{64},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{72},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{1}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{18}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{56},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{64},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{72},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{80},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_acr_dio_cancel_proc", al_sym("job"), al_sym("arg0")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{6}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{19}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_dio_exec_proc_wait", al_sym("job")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{20}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{56},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{88},
              int64_t{0}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{56},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{64},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{72},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{80},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{88},
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("op"), int64_t{14}),
            int64_t{0},
            int64_t{1}
          )
        )
      )
    )
  );
}

/// Emit constant-time FIFO link updates and the wake-free flock requeue.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_queues() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_append_locked",
      sexp(
        sexp(al_sym("job"), al_sym("i64")),
        sexp(al_sym("head"), al_sym("i64")),
        sexp(al_sym("tail"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("prev"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tail")),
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
            sexp(al_sym("i64->ptr"), al_sym("head")),
            int64_t{0},
            al_sym("job")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("prev")),
            int64_t{0},
            al_sym("job")
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("tail")),
        int64_t{0},
        al_sym("job")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_unlink_locked",
      sexp(
        sexp(al_sym("job"), al_sym("i64")),
        sexp(al_sym("prev"), al_sym("i64")),
        sexp(al_sym("head"), al_sym("i64")),
        sexp(al_sym("tail"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("next"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{0})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
              al_sym("head"),
              al_sym("prev")
            )
          ),
          int64_t{0},
          al_sym("next")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("next"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tail")),
            int64_t{0},
            al_sym("prev")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_retry_head_locked",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("short_head"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_d_head")),
          sexp(
            al_sym("long_head"),
            al_sym("i64"),
            sexp(al_sym("sym-addr"), "acr_dio_d_backoff_head")
          ),
          sexp(
            al_sym("short_job"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("short_head")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("long_job"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("long_head")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("long_job"), int64_t{0}),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("short_job"), int64_t{0}),
              sexp(
                al_sym("<="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("short_job")),
                  int64_t{96}
                ),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("long_job")),
                  int64_t{96}
                )
              )
            )
          ),
          sexp(
            al_sym("ret"),
            al_sym("short_job"),
            al_sym("short_head"),
            sexp(al_sym("sym-addr"), "acr_dio_d_tail")
          )
        ),
        sexp(
          al_sym("ret"),
          al_sym("long_job"),
          al_sym("long_head"),
          sexp(al_sym("sym-addr"), "acr_dio_d_backoff_tail")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_defer_flock",
      sexp(sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("qlk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_q_lock")),
          sexp(al_sym("dcnt"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_deferred"))
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("qlk")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("now"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("dcnt")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("step"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{104}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("step"), int64_t{4}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{104},
                  sexp(al_sym("+"), al_sym("step"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("step"), int64_t{4}),
                  sexp(al_sym("=="), al_sym("n"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{96},
                    sexp(al_sym("+"), al_sym("now"), int64_t{5000000})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_dio_append_locked",
                    al_sym("job"),
                    sexp(al_sym("sym-addr"), "acr_dio_d_head"),
                    sexp(al_sym("sym-addr"), "acr_dio_d_tail")
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{96},
                    sexp(al_sym("+"), al_sym("now"), int64_t{25000000})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_dio_append_locked",
                    al_sym("job"),
                    sexp(al_sym("sym-addr"), "acr_dio_d_backoff_head"),
                    sexp(al_sym("sym-addr"), "acr_dio_d_backoff_tail")
                  )
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dcnt")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("n"), int64_t{1})
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("qlk")),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("now"), int64_t{0}),
              al_sym("now"),
              int64_t{0}
            )
          )
        )
      )
    )
  );
}

/// Emit the shared worker loop, including the slow lane's exclusive retry role.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_worker() {
  return sexp(sexp(al_sym("routine"), "rt_acr_dio_worker_loop", sexp(sexp(al_sym("lane"), al_sym("i64")), sexp(al_sym("wid"), al_sym("i64"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("qlk"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("lane"), int64_t{0}),
        sexp(al_sym("sym-addr"), "acr_dio_fast_q_lock"),
        sexp(al_sym("sym-addr"), "acr_dio_q_lock")
      )
    ),
    sexp(
      al_sym("qhd"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("lane"), int64_t{0}),
        sexp(al_sym("sym-addr"), "acr_dio_fast_q_head"),
        sexp(al_sym("sym-addr"), "acr_dio_q_head")
      )
    ),
    sexp(
      al_sym("qtl"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("lane"), int64_t{0}),
        sexp(al_sym("sym-addr"), "acr_dio_fast_q_tail"),
        sexp(al_sym("sym-addr"), "acr_dio_q_tail")
      )
    ),
    sexp(
      al_sym("qft"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("lane"), int64_t{0}),
        sexp(al_sym("sym-addr"), "acr_dio_fast_q_futex"),
        sexp(al_sym("sym-addr"), "acr_dio_q_futex")
      )
    ),
    sexp(
      al_sym("qcnt"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("lane"), int64_t{0}),
        sexp(al_sym("sym-addr"), "acr_dio_fast_queued"),
        sexp(al_sym("sym-addr"), "acr_dio_queued")
      )
    ),
    sexp(
      al_sym("rcnt"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("lane"), int64_t{0}),
        sexp(al_sym("sym-addr"), "acr_dio_fast_running"),
        sexp(al_sym("sym-addr"), "acr_dio_running")
      )
    ),
    sexp(
      al_sym("bcnt"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("lane"), int64_t{0}),
        sexp(al_sym("sym-addr"), "acr_dio_fast_readers"),
        sexp(al_sym("sym-addr"), "acr_dio_readers")
      )
    ),
    sexp(
      al_sym("bcap"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("lane"), int64_t{0}),
        int64_t{24},
        int64_t{56}
      )
    ),
    sexp(al_sym("dcnt"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_deferred")),
    sexp(al_sym("owner"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_retry_owner")),
    sexp(
      al_sym("ts"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
    ),
    sexp(al_sym("token"), al_sym("i64"), sexp(al_sym("+"), al_sym("wid"), int64_t{1})),
    sexp(al_sym("last_ready"), al_sym("i64"), int64_t{0})
  ), sexp(al_sym("while"), sexp(al_sym("=="), int64_t{1}, int64_t{1}), sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("job"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("first"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("dhead"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("dtail"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("flock_ns"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("prev"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("blk"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("can_cancel"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("wait_ns"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("wake_retry"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("stopping"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("seq"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("picked_cnt"), al_sym("i64"), al_sym("qcnt"))
    ),
    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("qlk")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("lane"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("who"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("owner")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("who"), int64_t{0}),
            sexp(al_sym("=="), al_sym("who"), al_sym("token")),
            sexp(al_sym("=="), al_sym("who"), sexp(al_sym("-"), int64_t{0}, al_sym("token")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dcnt")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("who"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("owner")),
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(
                sexp(al_sym("head_job"), al_sym("i64")),
                sexp(al_sym("head_cell"), al_sym("i64")),
                sexp(al_sym("tail_cell"), al_sym("i64"))
              ),
              sexp(al_sym("call"), "rt_acr_dio_retry_head_locked"),
              sexp(al_sym("set!"), al_sym("first"), al_sym("head_job")),
              sexp(al_sym("set!"), al_sym("dhead"), al_sym("head_cell")),
              sexp(al_sym("set!"), al_sym("dtail"), al_sym("tail_cell")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("now"), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("flock_ns"),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("first")),
                        int64_t{96}
                      ),
                      al_sym("now")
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
        al_sym("or"),
        sexp(al_sym("=="), al_sym("last_ready"), int64_t{0}),
        sexp(al_sym("=="), al_sym("first"), int64_t{0}),
        sexp(al_sym(">"), al_sym("flock_ns"), int64_t{0})
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("job"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("qhd")), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("job"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("blk"),
            sexp(al_sym("call"), "rt_acr_dio_job_blocking", al_sym("job"))
          ),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("blk"), int64_t{0}), sexp(al_sym("break"))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_dio_cancelled", al_sym("job")),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("can_cancel"), int64_t{1}),
              sexp(al_sym("break"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("<"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("bcnt")),
                int64_t{0}
              ),
              al_sym("bcap")
            ),
            sexp(al_sym("break"))
          ),
          sexp(al_sym("set!"), al_sym("prev"), al_sym("job")),
          sexp(
            al_sym("set!"),
            al_sym("job"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("job"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("set!"), al_sym("last_ready"), int64_t{1}),
        sexp(
          al_sym("call-void"),
          "rt_acr_dio_unlink_locked",
          al_sym("job"),
          al_sym("prev"),
          al_sym("qhd"),
          al_sym("qtl")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("first"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("owner")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("wake_retry"), int64_t{1}),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("qft")),
              int64_t{0},
              int64_t{1}
            )
          )
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("seq"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("qft")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("acr-lib"),
            sexp(
              al_sym("set!"),
              al_sym("stopping"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_stopping")),
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("first"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("prev"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("wait_ns"), int64_t{20000000})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("stopping"), int64_t{0}),
              sexp(al_sym("<="), al_sym("flock_ns"), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("job"), al_sym("first")),
              sexp(al_sym("set!"), al_sym("blk"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("last_ready"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("owner")),
                int64_t{0},
                al_sym("token")
              ),
              sexp(al_sym("set!"), al_sym("picked_cnt"), al_sym("dcnt")),
              sexp(
                al_sym("call-void"),
                "rt_acr_dio_unlink_locked",
                al_sym("job"),
                int64_t{0},
                al_sym("dhead"),
                al_sym("dtail")
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("owner")),
                int64_t{0},
                sexp(al_sym("-"), int64_t{0}, al_sym("token"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("wait_ns"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("flock_ns"), int64_t{5000000}),
                  int64_t{5000000},
                  al_sym("flock_ns")
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("job"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("picked_cnt")),
          int64_t{0},
          sexp(
            al_sym("-"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("picked_cnt")),
              int64_t{0}
            ),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("xadd"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("rcnt")),
          int64_t{0},
          int64_t{1}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("blk"), int64_t{0}),
            sexp(al_sym("=="), al_sym("can_cancel"), int64_t{0})
          ),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("bcnt")),
            int64_t{0},
            int64_t{1}
          )
        )
      )
    ),
    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("qlk")),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("wake_retry"), int64_t{0}),
      sexp(
        al_sym("sys-void"),
        al_sym("futex"),
        al_sym("qft"),
        int64_t{129},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("job"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("stopping"), int64_t{0}),
          sexp(al_sym("break"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("wait_ns"), int64_t{0}),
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
              al_sym("wait_ns")
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("futex"),
              al_sym("qft"),
              int64_t{128},
              al_sym("seq"),
              al_sym("ts"),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("futex"),
            al_sym("qft"),
            int64_t{128},
            al_sym("seq"),
            int64_t{0},
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("act"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{8})
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{120},
        int64_t{-1}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("can_cancel"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_acr_dio_cancel_job", al_sym("job")),
        sexp(al_sym("call-void"), "rt_acr_dio_exec_job", al_sym("job"))
      ),
      sexp(
        al_sym("xadd"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("rcnt")),
        int64_t{0},
        int64_t{-1}
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("blk"), int64_t{0}),
          sexp(al_sym("=="), al_sym("can_cancel"), int64_t{0})
        ),
        sexp(
          al_sym("xadd"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("bcnt")),
          int64_t{0},
          int64_t{-1}
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("lane"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{16}
            ),
            int64_t{23}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{56}
            ),
            int64_t{-11}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_dio_defer_flock", al_sym("job"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
            sexp(al_sym("continue"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{56},
            al_sym("rc")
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
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{120},
        int64_t{1}
      ),
      sexp(al_sym("call-void"), "rt_acr_wake_from_io", al_sym("act")),
      sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act"))
    )
  )))));
}

/// Emit the native entrypoints for the two dirty lanes.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_worker_entries() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_worker_entry",
      sexp(sexp(al_sym("wid"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_acr_dio_worker_loop", int64_t{0}, al_sym("wid"))
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_fast_worker_entry",
      sexp(sexp(al_sym("wid"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_acr_dio_worker_loop", int64_t{1}, al_sym("wid"))
    )
  );
}

/// Emit the per-lane lazy pool initialization routines.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_init() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_ensure",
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_inited")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_init_lock"))),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_inited")),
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
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nw"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_dirty_workers")),
                int64_t{24},
                int64_t{2},
                int64_t{1},
                int64_t{16}
              )
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_base")),
            int64_t{0},
            al_sym("nw")
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_nworkers")),
            int64_t{0},
            al_sym("nw")
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("nw")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_dio_spawn_worker", al_sym("i"), int64_t{0}),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "acr_d_msg_dio_init_err")
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_inited")),
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_fast_ensure",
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_inited")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_dio_fast_init_lock"))),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_inited")),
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
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nw"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_dirty_workers")),
                int64_t{24},
                int64_t{2},
                int64_t{1},
                int64_t{16}
              )
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_base")),
            int64_t{0},
            al_sym("nw")
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_nworkers")),
            int64_t{0},
            al_sym("nw")
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("nw")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_dio_spawn_worker", al_sym("i"), int64_t{1}),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "acr_d_msg_dio_init_err")
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_inited")),
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
        )
      )
    )
  );
}

/// Emit the job enqueue, actor park, and final completion handshake.
// local
[[nodiscard]] AlVal xa_acr_dio_pool_submit() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_dio_enqueue",
      sexp(sexp(al_sym("job"), al_sym("i64")), sexp(al_sym("fast"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("qlk"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("fast"), int64_t{0}),
              sexp(al_sym("sym-addr"), "acr_dio_fast_q_lock"),
              sexp(al_sym("sym-addr"), "acr_dio_q_lock")
            )
          ),
          sexp(
            al_sym("qhd"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("fast"), int64_t{0}),
              sexp(al_sym("sym-addr"), "acr_dio_fast_q_head"),
              sexp(al_sym("sym-addr"), "acr_dio_q_head")
            )
          ),
          sexp(
            al_sym("qtl"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("fast"), int64_t{0}),
              sexp(al_sym("sym-addr"), "acr_dio_fast_q_tail"),
              sexp(al_sym("sym-addr"), "acr_dio_q_tail")
            )
          ),
          sexp(
            al_sym("qft"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("fast"), int64_t{0}),
              sexp(al_sym("sym-addr"), "acr_dio_fast_q_futex"),
              sexp(al_sym("sym-addr"), "acr_dio_q_futex")
            )
          ),
          sexp(
            al_sym("qcnt"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("fast"), int64_t{0}),
              sexp(al_sym("sym-addr"), "acr_dio_fast_queued"),
              sexp(al_sym("sym-addr"), "acr_dio_queued")
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("qlk")),
        sexp(
          al_sym("call-void"),
          "rt_acr_dio_append_locked",
          al_sym("job"),
          al_sym("qhd"),
          al_sym("qtl")
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("qcnt")),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("qcnt")),
              int64_t{0}
            ),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("xadd"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("qft")),
          int64_t{0},
          int64_t{1}
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("qlk")),
        sexp(
          al_sym("sys-void"),
          al_sym("futex"),
          al_sym("qft"),
          int64_t{129},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_dio_submit_and_wait",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fast"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_dio_op_is_fast",
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("fast"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_dio_fast_ensure"),
          sexp(al_sym("call-void"), "rt_acr_dio_ensure")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{8},
          al_sym("act")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{120},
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
          al_sym("let"),
          sexp(
            sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64})),
            sexp(al_sym("tc"), al_sym("i64"), int64_t{0})
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
          sexp(
            al_sym("set!"),
            al_sym("tc"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{32}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122984})),
              int64_t{0},
              al_sym("job")
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk"))
        ),
        sexp(al_sym("call-void"), "rt_acr_dio_enqueue", al_sym("job"), al_sym("fast")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("fast"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_dio_fast_maybe_grow"),
          sexp(al_sym("call-void"), "rt_acr_dio_maybe_grow")
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("job")),
              int64_t{120}
            ),
            int64_t{1}
          ),
          sexp(al_sym("call-void"), "rt_acr_park_wait_io", al_sym("act"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64})),
            sexp(al_sym("tc"), al_sym("i64"), int64_t{0})
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
          sexp(
            al_sym("set!"),
            al_sym("tc"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{32}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122984})),
                  int64_t{0}
                ),
                al_sym("job")
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122984})),
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk"))
        )
      )
    )
  );
}

/// Collect detached-buffer, job, and worker routines in declaration order.
[[nodiscard]] AlVal xa_acr_dio_pool_routines() {
  return al_quasiquote(sexp(
    al_unquote_splice(xa_acr_dio_pool_buffers()),
    al_unquote_splice(xa_acr_dio_pool_streams()),
    al_unquote_splice(xa_acr_dio_pool_stat()),
    al_unquote_splice(xa_acr_dio_pool_exec_buffers()),
    al_unquote_splice(xa_acr_dio_pool_line_readiness()),
    al_unquote_splice(xa_acr_dio_pool_lines()),
    al_unquote_splice(xa_acr_dio_pool_readdir()),
    al_unquote_splice(xa_acr_dio_pool_exec_failure()),
    al_unquote_splice(xa_acr_dio_pool_exec()),
    al_unquote_splice(xa_acr_dio_pool_child_state()),
    al_unquote_splice(xa_acr_dio_pool_proc_spawn()),
    al_unquote_splice(xa_acr_dio_pool_proc_pipes()),
    al_unquote_splice(xa_acr_dio_pool_proc_wait()),
    al_unquote_splice(xa_acr_dio_pool_write_slow()),
    al_unquote_splice(xa_acr_dio_pool_fd()),
    al_unquote_splice(xa_acr_dio_pool_dispatch()),
    al_unquote_splice(xa_acr_dio_pool_spawn()),
    al_unquote_splice(xa_acr_dio_pool_grow()),
    al_unquote_splice(xa_acr_dio_pool_cancel()),
    al_unquote_splice(xa_acr_dio_pool_queues()),
    al_unquote_splice(xa_acr_dio_pool_worker()),
    al_unquote_splice(xa_acr_dio_pool_worker_entries()),
    al_unquote_splice(xa_acr_dio_pool_init()),
    al_unquote_splice(xa_acr_dio_pool_submit())
  ));
}

