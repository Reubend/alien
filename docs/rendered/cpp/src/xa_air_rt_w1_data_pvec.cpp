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

/// Typed Alien-S raw byte-scan leaf (`rt_w1d_find_byte_raw`, flattened slice + start + target -> i64, noguard).
/// Scans from `max(0, start)` 8 bytes at a time (SWAR zero-byte test of `word xor target*0x01..01`: borrows
/// only mark lanes above a match, so the lowest marked lane is the first match), then byte by byte; a target
/// outside 0..255 can never match a byte, so it returns -1 at once. All reads are checked and proven in bounds.
[[nodiscard]] AlVal xa_air_rt_w1d_find_byte_raw_routine() {
  return xa_air_rt_s_expand(
    sexp(
      al_sym("def"),
      al_sym("rt_w1d_find_byte_raw"),
      sexp(
        sexp(al_sym("bytes"), sexp(al_sym("slice"), al_sym("u8"))),
        sexp(al_sym("start"), al_sym("i64")),
        sexp(al_sym("target"), al_sym("i64"))
      ),
      al_sym("->"),
      al_sym("i64"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("len"), al_sym("bytes"))),
          sexp(
            al_sym("i"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("start"), int64_t{0}),
              int64_t{0},
              al_sym("start")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("target"), int64_t{255}),
          sexp(al_sym("return"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("n"), int64_t{8}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{8})),
              sexp(al_sym("ones"), al_sym("i64"), int64_t{72340172838076673LL}),
              sexp(al_sym("highs"), al_sym("i64"), int64_t{-9187201950435737472LL}),
              sexp(al_sym("pat"), al_sym("i64"), sexp(al_sym("*"), al_sym("target"), al_sym("ones")))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), al_sym("i"), al_sym("last")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(
                      al_sym("bit-xor"),
                      sexp(al_sym("load-u64"), al_sym("bytes"), al_sym("i")),
                      al_sym("pat")
                    )
                  ),
                  sexp(
                    al_sym("hit"),
                    al_sym("i64"),
                    sexp(
                      al_sym("bit-and"),
                      sexp(
                        al_sym("bit-and"),
                        sexp(al_sym("-"), al_sym("x"), al_sym("ones")),
                        sexp(al_sym("bit-xor"), al_sym("x"), int64_t{-1})
                      ),
                      al_sym("highs")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                  sexp(
                    al_sym("return"),
                    sexp(
                      al_sym("+"),
                      al_sym("i"),
                      sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("hit")), int64_t{3})
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(al_sym("="), sexp(al_sym("at"), al_sym("bytes"), al_sym("i")), al_sym("target")),
            sexp(al_sym("return"), al_sym("i"))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("return"), int64_t{-1})
      )
    )
  );
}

/// Part 1 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_b_i64_vecp` .. `rt_w1d_i64_vec_set_slow` (7 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_i64_vecp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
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
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{136}
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_len",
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
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("vp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0}),
                int64_t{248}
              ),
              int64_t{136}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("w"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{8}),
                int64_t{3}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_i64_vec_make_slow",
      sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("init"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}), int64_t{1})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("iv"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_i64", al_sym("init"))
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{136})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
        sexp(
          al_sym("tailcall"),
          "rt_w1x_fill64",
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
          al_sym("n"),
          al_sym("iv"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_make",
      sexp(sexp(al_sym("n_v"), al_sym("val")), sexp(al_sym("init"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("n"), int64_t{33554432}),
            sexp(al_sym("tailcall"), "rt_w1d_err_vsz_val", int64_t{33554432})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("init")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
              ),
              sexp(al_sym("tailcall"), "rt_w1d_i64_vec_make_slow", al_sym("n"), al_sym("init"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("totb"),
                  al_sym("i64"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                ),
                sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                  sexp(al_sym("u>"), al_sym("nxt"), al_sym("lim"))
                ),
                sexp(al_sym("tailcall"), "rt_w1d_i64_vec_make_slow", al_sym("n"), al_sym("init"))
              ),
              sexp(al_sym("hp-set"), al_sym("nxt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
                  sexp(al_sym("iv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
                  sexp(
                    al_sym("dp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("pp"),
                  int64_t{0},
                  sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{136})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("n"), int64_t{24}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1x_fill64",
                    al_sym("dp"),
                    al_sym("n"),
                    al_sym("iv"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("k"), al_sym("i64"), al_sym("n"))),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym(">="), al_sym("k"), int64_t{8}),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("iv")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("iv")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("iv")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("iv")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{32}, al_sym("iv")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{40}, al_sym("iv")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{48}, al_sym("iv")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{56}, al_sym("iv")),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{64})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("k"), int64_t{4}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("iv")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("iv")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("iv")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("iv")),
                      sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{4}))
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("iv")),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_from_list",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("lst")),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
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
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{33554432}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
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
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{8}))
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
            sexp(al_sym("c2"), al_sym("val"), al_sym("lst")),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{136})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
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
                  al_sym("ev"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1d_val_to_i64", al_sym("el"))
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                al_sym("i"),
                int64_t{8},
                int64_t{16},
                al_sym("ev")
              ),
              sexp(al_sym("set!"), al_sym("c2"), al_sym("tl")),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_ref",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ov"), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ov"), int64_t{3})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i64"), al_sym("ov"), al_sym("i"), int64_t{8}, int64_t{11})
                  ),
                  sexp(al_sym("sx"), al_sym("i64"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("sar"), al_sym("sx"), int64_t{3}), al_sym("x")),
                  sexp(al_sym("ret"), sexp(al_sym("fix-word"), al_sym("sx")))
                ),
                sexp(al_sym("tailcall"), "rt_w1d_i64_to_val", al_sym("x"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_i64_vec_set_slow",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("nv"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_i64", al_sym("val_v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}), int64_t{1})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{8})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{8})),
            sexp(al_sym("-"), al_sym("totb"), int64_t{8})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{136})
          ),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            al_sym("i"),
            int64_t{8},
            int64_t{16},
            al_sym("nv")
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    )
  );
}

/// Part 2 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_b_i64_vec_set` .. `rt_b_i64_vec_sum` (5 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{136}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v")))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("totb"),
                        al_sym("i64"),
                        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                      ),
                      sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                      sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u>="), al_sym("nxt"), al_sym("cur")),
                        sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get")))
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("hp-set"), al_sym("nxt")),
                        sexp(
                          al_sym("memcpy"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{8})),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{8})),
                          sexp(al_sym("-"), al_sym("totb"), int64_t{8})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{0},
                          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{136})
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          al_sym("i"),
                          int64_t{8},
                          int64_t{16},
                          sexp(al_sym("sar"), al_sym("wv"), int64_t{3})
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_i64_vec_set_slow",
                  al_sym("v"),
                  al_sym("i"),
                  al_sym("val_v")
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_i64_vec_set_slow",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("nv"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_i64", al_sym("val_v"))
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
          ),
          al_sym("i"),
          int64_t{8},
          int64_t{16},
          al_sym("nv")
        ),
        sexp(al_sym("ret"), al_sym("v"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_i64_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("tailcall"),
          "rt_b_i64_vec_set",
          al_sym("v"),
          al_sym("idx"),
          al_sym("val_v")
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{136}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("ns"), al_sym("ab")),
                  al_sym("ab"),
                  al_sym("ns")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("ov"), al_sym("lo")),
                  sexp(al_sym("u>="), al_sym("ov"), al_sym("ne"))
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("ab"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                  ),
                  sexp(al_sym("u<"), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                  sexp(al_sym("u>="), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_b_i64_vec_set",
                al_sym("v"),
                al_sym("idx"),
                al_sym("val_v")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                  ),
                  sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v")))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("storex"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ov")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{16},
                        sexp(al_sym("sar"), al_sym("wv"), int64_t{3})
                      ),
                      sexp(al_sym("ret"), al_sym("v"))
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_fbip_i64_vec_set_slow",
                    al_sym("v"),
                    al_sym("i"),
                    al_sym("val_v")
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
      "rt_w1d_i64_sum_lanes",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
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
              sexp(al_sym(">="), al_sym("n"), int64_t{8}),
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
            sexp(al_sym("tailcall"), "rt_w1x_i64_sum_avx", al_sym("p"), al_sym("n"))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("c"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{2})),
          sexp(al_sym("sh"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("sl"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("k"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("sl"),
            sexp(
              al_sym("+"),
              al_sym("sl"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{0})
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{16})
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{24})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("sh"),
            sexp(
              al_sym("+"),
              al_sym("sh"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{4})
                  ),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{12})
                  )
                ),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{20})
                  ),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{28})
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{32})),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
        ),
        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("n"), int64_t{3})),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("k"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("sl"),
            sexp(
              al_sym("+"),
              al_sym("sl"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("sh"),
            sexp(
              al_sym("+"),
              al_sym("sh"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{4})
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{8})),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("l1"), al_sym("i64"), sexp(al_sym("shl"), al_sym("sh"), int64_t{32})),
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("+"), al_sym("l1"), al_sym("sl"))),
            sexp(
              al_sym("hi"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("sar"), al_sym("sh"), int64_t{32}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("lo"), al_sym("l1")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("hi"), sexp(al_sym("sar"), al_sym("lo"), int64_t{63})),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("sx"), al_sym("i64"), sexp(al_sym("shl"), al_sym("lo"), int64_t{3}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("sar"), al_sym("sx"), int64_t{3}), al_sym("lo")),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), al_sym("sx")))
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_i128_to_val", al_sym("lo"), al_sym("hi"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_i64_vec_sum_sb",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
              int64_t{3}
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), al_sym("n"), int64_t{1})
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_i64_sum_lanes",
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11}),
          al_sym("n")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_sum",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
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
              int64_t{136}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("w"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_i64_vec_sum_sb", al_sym("v"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_i64_sum_lanes",
          sexp(al_sym("+"), al_sym("w"), int64_t{11}),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{3})
        )
      )
    )
  );
}

/// Part 3 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_b_f64_vecp` .. `rt_w1d_fbip_f64_vec_set_slow` (7 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f64_vecp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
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
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{56}
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_len",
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
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("vp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0}),
                int64_t{248}
              ),
              int64_t{56}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("w"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{8}),
                int64_t{3}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_from_list",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("lst")),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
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
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{33554432}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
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
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{8}))
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
            sexp(al_sym("c2"), al_sym("val"), al_sym("lst")),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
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
                  al_sym("fv"),
                  al_sym("f64"),
                  sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("el"))
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                al_sym("i"),
                int64_t{8},
                int64_t{16},
                al_sym("fv")
              ),
              sexp(al_sym("set!"), al_sym("c2"), al_sym("tl")),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_ref",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ov"), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ov"), int64_t{3})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_f64_box",
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("ov"), al_sym("i"), int64_t{8}, int64_t{11})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f64_vec_set_slow",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("fv"),
            al_sym("f64"),
            sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("val_v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}), int64_t{1})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{8})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{8})),
            sexp(al_sym("-"), al_sym("totb"), int64_t{8})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
          ),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            al_sym("i"),
            int64_t{8},
            int64_t{16},
            al_sym("fv")
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{56}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v"))),
                    sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("wv"), int64_t{7}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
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
                              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                              int64_t{0}
                            ),
                            int64_t{248}
                          ),
                          int64_t{216}
                        )
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("fv"),
                          al_sym("f64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
                            sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("wv"), int64_t{3})),
                            sexp(
                              al_sym("load"),
                              al_sym("f64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                              int64_t{8}
                            )
                          )
                        ),
                        sexp(
                          al_sym("totb"),
                          al_sym("i64"),
                          sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                        ),
                        sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                        sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                        sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u>="), al_sym("nxt"), al_sym("cur")),
                          sexp(al_sym("u<="), al_sym("nxt"), al_sym("lim"))
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("hp-set"), al_sym("nxt")),
                          sexp(
                            al_sym("memcpy"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{8})),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{8})),
                            sexp(al_sym("-"), al_sym("totb"), int64_t{8})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{0},
                            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
                          ),
                          sexp(
                            al_sym("storex"),
                            al_sym("f64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            al_sym("i"),
                            int64_t{8},
                            int64_t{16},
                            al_sym("fv")
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_f64_vec_set_slow",
                al_sym("v"),
                al_sym("i"),
                al_sym("val_v")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_f64_vec_set_slow",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fv"),
            al_sym("f64"),
            sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("val_v"))
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
          ),
          al_sym("i"),
          int64_t{8},
          int64_t{16},
          al_sym("fv")
        ),
        sexp(al_sym("ret"), al_sym("v"))
      )
    )
  );
}

/// Part 4 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_fbip_f64_vec_set`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_fbip_f64_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("tailcall"),
          "rt_b_f64_vec_set",
          al_sym("v"),
          al_sym("idx"),
          al_sym("val_v")
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{56}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("oh"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0})
              ),
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("ns"), al_sym("ab")),
                  al_sym("ab"),
                  al_sym("ns")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("ov"), al_sym("lo")),
                  sexp(al_sym("u>="), al_sym("ov"), al_sym("ne"))
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("ab"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u<"), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                      sexp(al_sym("u>="), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                    ),
                    sexp(
                      al_sym("not"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ov"), int64_t{4095}), int64_t{16}),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("oh"), int64_t{4}), int64_t{0}),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("ov")),
                            int64_t{-8}
                          ),
                          int64_t{1}
                        ),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), al_sym("ov"), sexp(al_sym("shr"), al_sym("oh"), int64_t{8}))
                            ),
                            int64_t{0}
                          ),
                          int64_t{0}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_b_f64_vec_set",
                al_sym("v"),
                al_sym("idx"),
                al_sym("val_v")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                  ),
                  sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v"))),
                    sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("wv"), int64_t{7}))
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
                            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                            int64_t{0}
                          ),
                          int64_t{248}
                        ),
                        int64_t{216}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("storex"),
                        al_sym("f64"),
                        sexp(al_sym("i64->ptr"), al_sym("ov")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{16},
                        sexp(
                          al_sym("load"),
                          al_sym("f64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                          int64_t{8}
                        )
                      ),
                      sexp(al_sym("ret"), al_sym("v"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("storex"),
                        al_sym("f64"),
                        sexp(al_sym("i64->ptr"), al_sym("ov")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{16},
                        sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("wv"), int64_t{3}))
                      ),
                      sexp(al_sym("ret"), al_sym("v"))
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_fbip_f64_vec_set_slow",
                    al_sym("v"),
                    al_sym("i"),
                    al_sym("val_v")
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

/// Part 5 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_w1d_f64_sum_chunk`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f64_sum_chunk",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("start"), al_sym("i64")),
        sexp(al_sym("m"), al_sym("i64")),
        sexp(al_sym("has_avx"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("shl"), al_sym("start"), int64_t{3})
                  )
                )
              ),
              sexp(
                al_sym("avx"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("avx"), int64_t{0}),
                sexp(al_sym(">="), al_sym("m"), int64_t{4})
              ),
              sexp(al_sym("tailcall"), "rt_w1x_f64_sum_avx", al_sym("cur"), al_sym("m"))
            ),
            sexp(al_sym("tailcall"), "rt_w1x_f64_sum_sse", al_sym("cur"), al_sym("m"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("shl"), al_sym("start"), int64_t{3})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("has_avx"), int64_t{0}),
                sexp(al_sym("<"), al_sym("m"), int64_t{4})
              ),
              sexp(al_sym("tailcall"), "rt_w1x_f64_sum_sse", al_sym("cur"), al_sym("m"))
            ),
            sexp(al_sym("tailcall"), "rt_w1x_f64_sum_avx", al_sym("cur"), al_sym("m"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("shl"), al_sym("start"), int64_t{3})
                  )
                )
              ),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("has_avx"), int64_t{0}),
                sexp(al_sym(">="), al_sym("m"), int64_t{4})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("y00"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y01"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y02"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y03"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y10"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y11"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y12"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y13"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y20"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y21"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y22"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y23"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y30"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y31"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y32"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y33"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
                  sexp(
                    al_sym("set!"),
                    al_sym("y00"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y00"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y01"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y01"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y02"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y02"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y03"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y03"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{24})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y10"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y10"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y11"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y11"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{40})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y12"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y12"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{48})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y13"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y13"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{56})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y20"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y20"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{64})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y21"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y21"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{72})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y22"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y22"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{80})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y23"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y23"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{88})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y30"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y30"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{96})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y31"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y31"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{104})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y32"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y32"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{112})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y33"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y33"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{120})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{128})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
                ),
                sexp(al_sym("set!"), al_sym("y00"), sexp(al_sym("fadd"), al_sym("y00"), al_sym("y10"))),
                sexp(al_sym("set!"), al_sym("y01"), sexp(al_sym("fadd"), al_sym("y01"), al_sym("y11"))),
                sexp(al_sym("set!"), al_sym("y02"), sexp(al_sym("fadd"), al_sym("y02"), al_sym("y12"))),
                sexp(al_sym("set!"), al_sym("y03"), sexp(al_sym("fadd"), al_sym("y03"), al_sym("y13"))),
                sexp(al_sym("set!"), al_sym("y20"), sexp(al_sym("fadd"), al_sym("y20"), al_sym("y30"))),
                sexp(al_sym("set!"), al_sym("y21"), sexp(al_sym("fadd"), al_sym("y21"), al_sym("y31"))),
                sexp(al_sym("set!"), al_sym("y22"), sexp(al_sym("fadd"), al_sym("y22"), al_sym("y32"))),
                sexp(al_sym("set!"), al_sym("y23"), sexp(al_sym("fadd"), al_sym("y23"), al_sym("y33"))),
                sexp(al_sym("set!"), al_sym("y00"), sexp(al_sym("fadd"), al_sym("y00"), al_sym("y20"))),
                sexp(al_sym("set!"), al_sym("y01"), sexp(al_sym("fadd"), al_sym("y01"), al_sym("y21"))),
                sexp(al_sym("set!"), al_sym("y02"), sexp(al_sym("fadd"), al_sym("y02"), al_sym("y22"))),
                sexp(al_sym("set!"), al_sym("y03"), sexp(al_sym("fadd"), al_sym("y03"), al_sym("y23"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("y00"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y00"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y01"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y01"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y02"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y02"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y03"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y03"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{24})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("x0"), al_sym("f64"), sexp(al_sym("fadd"), al_sym("y00"), al_sym("y02"))),
                    sexp(al_sym("x1"), al_sym("f64"), sexp(al_sym("fadd"), al_sym("y01"), al_sym("y03")))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                    sexp(
                      al_sym("set!"),
                      al_sym("x0"),
                      sexp(
                        al_sym("fadd"),
                        al_sym("x0"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("x1"),
                      sexp(
                        al_sym("fadd"),
                        al_sym("x1"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{8})
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                  ),
                  sexp(al_sym("set!"), al_sym("res"), sexp(al_sym("fadd"), al_sym("x0"), al_sym("x1"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                    sexp(
                      al_sym("set!"),
                      al_sym("res"),
                      sexp(
                        al_sym("fadd"),
                        al_sym("res"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{0})
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("x00"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x01"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x10"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x11"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x20"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x21"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x30"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x31"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-8}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("lim8")),
                  sexp(
                    al_sym("set!"),
                    al_sym("x00"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x00"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x01"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x01"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x10"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x10"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x11"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x11"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{24})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x20"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x20"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x21"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x21"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{40})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x30"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x30"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{48})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x31"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x31"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{56})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{64})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                ),
                sexp(al_sym("set!"), al_sym("x00"), sexp(al_sym("fadd"), al_sym("x00"), al_sym("x10"))),
                sexp(al_sym("set!"), al_sym("x01"), sexp(al_sym("fadd"), al_sym("x01"), al_sym("x11"))),
                sexp(al_sym("set!"), al_sym("x20"), sexp(al_sym("fadd"), al_sym("x20"), al_sym("x30"))),
                sexp(al_sym("set!"), al_sym("x21"), sexp(al_sym("fadd"), al_sym("x21"), al_sym("x31"))),
                sexp(al_sym("set!"), al_sym("x00"), sexp(al_sym("fadd"), al_sym("x00"), al_sym("x20"))),
                sexp(al_sym("set!"), al_sym("x01"), sexp(al_sym("fadd"), al_sym("x01"), al_sym("x21"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("x00"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x00"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x01"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x01"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{8})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                ),
                sexp(al_sym("set!"), al_sym("res"), sexp(al_sym("fadd"), al_sym("x00"), al_sym("x01"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("res"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("res"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{0})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    )
  );
}

/// Part 6 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_w1d_f64_dot_chunk` .. `rt_b_f64_vec_sum` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f64_dot_chunk",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("start"), al_sym("i64")),
        sexp(al_sym("m"), al_sym("i64")),
        sexp(al_sym("has_avx"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ca"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("shl"), al_sym("start"), int64_t{3})
                  )
                )
              ),
              sexp(
                al_sym("cb"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("shl"), al_sym("start"), int64_t{3})
                  )
                )
              ),
              sexp(
                al_sym("avx"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("avx"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("m"), int64_t{4}),
                sexp(al_sym("tailcall"), "rt_w1x_f64_dot_avx", al_sym("ca"), al_sym("cb"), al_sym("m"))
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1x_f64_dot_sse", al_sym("ca"), al_sym("cb"), al_sym("m"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ca"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("shl"), al_sym("start"), int64_t{3})
                  )
                )
              ),
              sexp(
                al_sym("cb"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("shl"), al_sym("start"), int64_t{3})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("has_avx"), int64_t{0}),
                sexp(al_sym("<"), al_sym("m"), int64_t{4})
              ),
              sexp(al_sym("tailcall"), "rt_w1x_f64_dot_sse", al_sym("ca"), al_sym("cb"), al_sym("m"))
            ),
            sexp(al_sym("tailcall"), "rt_w1x_f64_dot_avx", al_sym("ca"), al_sym("cb"), al_sym("m"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ca"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("shl"), al_sym("start"), int64_t{3})
                  )
                )
              ),
              sexp(
                al_sym("cb"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("shl"), al_sym("start"), int64_t{3})
                  )
                )
              ),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("has_avx"), int64_t{0}),
                sexp(al_sym(">="), al_sym("m"), int64_t{4})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("y00"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y01"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y02"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y03"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y10"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y11"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y12"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y13"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y20"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y21"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y22"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y23"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y30"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y31"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y32"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("y33"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
                  sexp(
                    al_sym("set!"),
                    al_sym("y00"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0}),
                      al_sym("y00")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y01"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{8}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{8}),
                      al_sym("y01")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y02"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{16}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{16}),
                      al_sym("y02")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y03"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{24}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{24}),
                      al_sym("y03")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y10"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{32}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{32}),
                      al_sym("y10")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y11"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{40}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{40}),
                      al_sym("y11")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y12"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{48}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{48}),
                      al_sym("y12")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y13"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{56}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{56}),
                      al_sym("y13")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y20"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{64}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{64}),
                      al_sym("y20")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y21"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{72}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{72}),
                      al_sym("y21")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y22"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{80}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{80}),
                      al_sym("y22")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y23"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{88}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{88}),
                      al_sym("y23")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y30"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{96}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{96}),
                      al_sym("y30")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y31"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{104}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{104}),
                      al_sym("y31")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y32"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{112}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{112}),
                      al_sym("y32")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y33"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{120}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{120}),
                      al_sym("y33")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{128})),
                  sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{128})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
                ),
                sexp(al_sym("set!"), al_sym("y00"), sexp(al_sym("fadd"), al_sym("y00"), al_sym("y10"))),
                sexp(al_sym("set!"), al_sym("y01"), sexp(al_sym("fadd"), al_sym("y01"), al_sym("y11"))),
                sexp(al_sym("set!"), al_sym("y02"), sexp(al_sym("fadd"), al_sym("y02"), al_sym("y12"))),
                sexp(al_sym("set!"), al_sym("y03"), sexp(al_sym("fadd"), al_sym("y03"), al_sym("y13"))),
                sexp(al_sym("set!"), al_sym("y20"), sexp(al_sym("fadd"), al_sym("y20"), al_sym("y30"))),
                sexp(al_sym("set!"), al_sym("y21"), sexp(al_sym("fadd"), al_sym("y21"), al_sym("y31"))),
                sexp(al_sym("set!"), al_sym("y22"), sexp(al_sym("fadd"), al_sym("y22"), al_sym("y32"))),
                sexp(al_sym("set!"), al_sym("y23"), sexp(al_sym("fadd"), al_sym("y23"), al_sym("y33"))),
                sexp(al_sym("set!"), al_sym("y00"), sexp(al_sym("fadd"), al_sym("y00"), al_sym("y20"))),
                sexp(al_sym("set!"), al_sym("y01"), sexp(al_sym("fadd"), al_sym("y01"), al_sym("y21"))),
                sexp(al_sym("set!"), al_sym("y02"), sexp(al_sym("fadd"), al_sym("y02"), al_sym("y22"))),
                sexp(al_sym("set!"), al_sym("y03"), sexp(al_sym("fadd"), al_sym("y03"), al_sym("y23"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("y00"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0}),
                      al_sym("y00")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y01"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{8}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{8}),
                      al_sym("y01")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y02"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{16}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{16}),
                      al_sym("y02")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y03"),
                    sexp(
                      al_sym("fma"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{24}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{24}),
                      al_sym("y03")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("x0"), al_sym("f64"), sexp(al_sym("fadd"), al_sym("y00"), al_sym("y02"))),
                    sexp(al_sym("x1"), al_sym("f64"), sexp(al_sym("fadd"), al_sym("y01"), al_sym("y03")))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                    sexp(
                      al_sym("set!"),
                      al_sym("x0"),
                      sexp(
                        al_sym("fadd"),
                        al_sym("x0"),
                        sexp(
                          al_sym("fmul"),
                          sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                          sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("x1"),
                      sexp(
                        al_sym("fadd"),
                        al_sym("x1"),
                        sexp(
                          al_sym("fmul"),
                          sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{8}),
                          sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{8})
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                  ),
                  sexp(al_sym("set!"), al_sym("res"), sexp(al_sym("fadd"), al_sym("x0"), al_sym("x1"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                    sexp(
                      al_sym("set!"),
                      al_sym("res"),
                      sexp(
                        al_sym("fadd"),
                        al_sym("res"),
                        sexp(
                          al_sym("fmul"),
                          sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                          sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("x00"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x01"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x10"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x11"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x20"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x21"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x30"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("x31"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
                  sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-8}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("lim8")),
                  sexp(
                    al_sym("set!"),
                    al_sym("x00"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x00"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x01"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x01"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{8}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{8})
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x10"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x10"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{16}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{16})
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x11"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x11"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{24}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{24})
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x20"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x20"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{32}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{32})
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x21"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x21"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{40}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{40})
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x30"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x30"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{48}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{48})
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x31"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x31"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{56}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{56})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{64})),
                  sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{64})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                ),
                sexp(al_sym("set!"), al_sym("x00"), sexp(al_sym("fadd"), al_sym("x00"), al_sym("x10"))),
                sexp(al_sym("set!"), al_sym("x01"), sexp(al_sym("fadd"), al_sym("x01"), al_sym("x11"))),
                sexp(al_sym("set!"), al_sym("x20"), sexp(al_sym("fadd"), al_sym("x20"), al_sym("x30"))),
                sexp(al_sym("set!"), al_sym("x21"), sexp(al_sym("fadd"), al_sym("x21"), al_sym("x31"))),
                sexp(al_sym("set!"), al_sym("x00"), sexp(al_sym("fadd"), al_sym("x00"), al_sym("x20"))),
                sexp(al_sym("set!"), al_sym("x01"), sexp(al_sym("fadd"), al_sym("x01"), al_sym("x21"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("x00"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x00"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("x01"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("x01"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{8}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{8})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                ),
                sexp(al_sym("set!"), al_sym("res"), sexp(al_sym("fadd"), al_sym("x00"), al_sym("x01"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("res"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("res"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_sum",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("f64"),
            sexp(al_sym("call"), "rt_b_f64_vec_sum_u", al_sym("v"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_f64_box", al_sym("s"))
      )
    )
  );
}

/// Part 7 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_w1d_f64_add_lanes` .. `rt_b_f64_vec_mul` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_07() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f64_add_lanes",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("pa"), al_sym("i64")),
        sexp(al_sym("pb"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("res"), al_sym("val"))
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
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_f64_add_sse",
              al_sym("dp"),
              al_sym("pa"),
              al_sym("pb"),
              al_sym("n"),
              al_sym("res")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f64_add_avx",
            al_sym("dp"),
            al_sym("pa"),
            al_sym("pb"),
            al_sym("n"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f64_add_sse",
            al_sym("dp"),
            al_sym("pa"),
            al_sym("pb"),
            al_sym("n"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
              sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
              sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb"))),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{2}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{8},
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{8}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{8})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{16},
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{16}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{16})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{24},
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{24}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{24})
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("n"), int64_t{3})),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f64_ew_slow",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("na"), al_sym("i64")),
        sexp(al_sym("is_mul"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), al_sym("na"), int64_t{1})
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
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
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
          al_sym("if"),
          sexp(al_sym("=="), al_sym("is_mul"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_f64_add_lanes",
            sexp(al_sym("+"), al_sym("p"), int64_t{16}),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{11}),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{11}),
            al_sym("na"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_f64_mul_lanes",
            sexp(al_sym("+"), al_sym("p"), int64_t{16}),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{11}),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{11}),
            al_sym("na"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_add",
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
          al_sym("let"),
          sexp(
            sexp(
              al_sym("na"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              al_sym("na"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_f64_ew_slow",
              al_sym("a"),
              al_sym("b"),
              al_sym("na"),
              int64_t{0}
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
                "rt_w1d_f64_ew_slow",
                al_sym("a"),
                al_sym("b"),
                al_sym("na"),
                int64_t{0}
              )
            ),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{8},
              al_sym("na")
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_f64_add_lanes",
              sexp(al_sym("+"), al_sym("cur"), int64_t{16}),
              sexp(al_sym("+"), al_sym("wa"), int64_t{11}),
              sexp(al_sym("+"), al_sym("wb"), int64_t{11}),
              al_sym("na"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f64_mul_lanes",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("pa"), al_sym("i64")),
        sexp(al_sym("pb"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("res"), al_sym("val"))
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
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_f64_mul_sse",
              al_sym("dp"),
              al_sym("pa"),
              al_sym("pb"),
              al_sym("n"),
              al_sym("res")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f64_mul_avx",
            al_sym("dp"),
            al_sym("pa"),
            al_sym("pb"),
            al_sym("n"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f64_mul_sse",
            al_sym("dp"),
            al_sym("pa"),
            al_sym("pb"),
            al_sym("n"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
              sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
              sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb"))),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{2}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{8},
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{8}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{8})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{16},
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{16}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{16})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{24},
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{24}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{24})
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("n"), int64_t{3})),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_mul",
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
          al_sym("let"),
          sexp(
            sexp(
              al_sym("na"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              al_sym("na"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_f64_ew_slow",
              al_sym("a"),
              al_sym("b"),
              al_sym("na"),
              int64_t{1}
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
                "rt_w1d_f64_ew_slow",
                al_sym("a"),
                al_sym("b"),
                al_sym("na"),
                int64_t{1}
              )
            ),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{8},
              al_sym("na")
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_f64_mul_lanes",
              sexp(al_sym("+"), al_sym("cur"), int64_t{16}),
              sexp(al_sym("+"), al_sym("wa"), int64_t{11}),
              sexp(al_sym("+"), al_sym("wb"), int64_t{11}),
              al_sym("na"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
            )
          )
        )
      )
    )
  );
}

/// Part 8 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_w1d_f64_scale_lanes` .. `rt_b_f64_vec_axpy` (5 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_08() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f64_scale_lanes",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("pv"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("sc"), al_sym("f64"))
      ),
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
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_f64_scale_sse",
              al_sym("dp"),
              al_sym("pv"),
              al_sym("n"),
              al_sym("sc")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f64_scale_avx",
            al_sym("dp"),
            al_sym("pv"),
            al_sym("n"),
            al_sym("sc")
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f64_scale_sse",
            al_sym("dp"),
            al_sym("pv"),
            al_sym("n"),
            al_sym("sc")
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
              sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pv"))),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{2}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
                  al_sym("sc")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{8},
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{8}),
                  al_sym("sc")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{16},
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{16}),
                  al_sym("sc")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{24},
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{24}),
                  al_sym("sc")
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("n"), int64_t{3})),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
                  al_sym("sc")
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_scale",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))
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
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                  int64_t{0}
                ),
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
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{216}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1n_err_not_f64_val", al_sym("ws"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_b_f64_vec_scale_u",
          al_sym("v"),
          sexp(
            al_sym("load"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
            int64_t{8}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_dot",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("f64"),
            sexp(al_sym("call"), "rt_b_f64_vec_dot_u", al_sym("a"), al_sym("b"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_f64_box", al_sym("s"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f64_axpy_lanes",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("px"), al_sym("i64")),
        sexp(al_sym("py"), al_sym("i64")),
        sexp(al_sym("nf"), al_sym("i64")),
        sexp(al_sym("nu"), al_sym("i64")),
        sexp(al_sym("sc"), al_sym("f64")),
        sexp(al_sym("res"), al_sym("val"))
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
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nf"), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1x_f64_axpy_avx",
                al_sym("dp"),
                al_sym("px"),
                al_sym("py"),
                al_sym("nf"),
                al_sym("nu"),
                al_sym("sc"),
                al_sym("res")
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f64_axpy_sse",
            al_sym("dp"),
            al_sym("px"),
            al_sym("py"),
            sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("nf"), int64_t{2}), al_sym("nu")),
            al_sym("sc"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("nf"), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_f64_axpy_avx",
              al_sym("dp"),
              al_sym("px"),
              al_sym("py"),
              al_sym("nf"),
              al_sym("nu"),
              al_sym("sc"),
              al_sym("res")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f64_axpy_sse",
            al_sym("dp"),
            al_sym("px"),
            al_sym("py"),
            al_sym("nu"),
            al_sym("sc"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
              sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("px"))),
              sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("py"))),
              sexp(al_sym("k"), al_sym("i64"), al_sym("nf"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("fma"),
                  al_sym("sc"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{8},
                sexp(
                  al_sym("fma"),
                  al_sym("sc"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{8}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{8})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{16},
                sexp(
                  al_sym("fma"),
                  al_sym("sc"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{16}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{16})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{24},
                sexp(
                  al_sym("fma"),
                  al_sym("sc"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{24}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{24})
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("k"), al_sym("nu")),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("fadd"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
                    al_sym("sc")
                  ),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_axpy",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("x"), al_sym("val")),
        sexp(al_sym("y"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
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
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1n_err_not_f64_val", al_sym("wa"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_b_f64_vec_axpy_u",
          sexp(
            al_sym("load"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
            int64_t{8}
          ),
          al_sym("x"),
          al_sym("y")
        )
      )
    )
  );
}

/// Part 9 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_fbip_f64_vec_axpy` .. `rt_b_f32_vec_from_list` (6 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_09() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_fbip_f64_vec_axpy",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("x"), al_sym("val")),
        sexp(al_sym("y"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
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
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1n_err_not_f64_val", al_sym("wa"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_fbip_f64_vec_axpy_u",
          sexp(
            al_sym("load"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
            int64_t{8}
          ),
          al_sym("x"),
          al_sym("y")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f32_vecp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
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
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{88}
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f32_vec_len",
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
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f32v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("vp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0}),
                int64_t{248}
              ),
              int64_t{88}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_f32v_val", al_sym("w"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{8}),
                int64_t{3}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_vec_make_slow",
      sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("init"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), al_sym("n"), int64_t{1})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("u32"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1d_val_to_f32_bits", al_sym("init"))
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{2})),
                int64_t{7}
              ),
              int64_t{-8}
            )
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{1}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{88})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("n"), int64_t{1}), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("nw"), int64_t{3})),
            al_sym("u32")
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1x_fill64",
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
          al_sym("nw"),
          sexp(al_sym("or"), al_sym("u32"), sexp(al_sym("shl"), al_sym("u32"), int64_t{32})),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f32_vec_make",
      sexp(sexp(al_sym("n_v"), al_sym("val")), sexp(al_sym("init"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("n"), int64_t{134217724}),
            sexp(al_sym("tailcall"), "rt_w1d_err_vsz_val", int64_t{134217724})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("tailcall"), "rt_w1d_f32_vec_make_slow", al_sym("n"), al_sym("init"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("init"))),
              sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("wi"), int64_t{7})),
              sexp(al_sym("u32"), al_sym("i64"), int64_t{0})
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
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{216}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("u32"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("f32->bits"),
                    sexp(
                      al_sym("f64->f32"),
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{3})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("iv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("u>"),
                      sexp(al_sym("+"), al_sym("iv"), int64_t{16777216}),
                      int64_t{33554432}
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_f32_vec_make_slow",
                      al_sym("n"),
                      sexp(al_sym("i64->val"), al_sym("wi"))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("u32"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("f32->bits"),
                        sexp(al_sym("f64->f32"), sexp(al_sym("i64->f64"), al_sym("iv")))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_f32_vec_make_slow",
                  al_sym("n"),
                  sexp(al_sym("i64->val"), al_sym("wi"))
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
                      sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{2})),
                      int64_t{7}
                    ),
                    int64_t{-8}
                  )
                ),
                sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                  sexp(al_sym("u>"), al_sym("nxt"), al_sym("lim"))
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_f32_vec_make_slow",
                  al_sym("n"),
                  sexp(al_sym("i64->val"), al_sym("wi"))
                )
              ),
              sexp(al_sym("hp-set"), al_sym("nxt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
                  sexp(
                    al_sym("w64"),
                    al_sym("i64"),
                    sexp(al_sym("or"), al_sym("u32"), sexp(al_sym("shl"), al_sym("u32"), int64_t{32}))
                  ),
                  sexp(
                    al_sym("dp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
                  ),
                  sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{1}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("pp"),
                  int64_t{0},
                  sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{88})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("n"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    sexp(al_sym("shl"), al_sym("nw"), int64_t{3}),
                    al_sym("u32")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("nw"), int64_t{24}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1x_fill64",
                    al_sym("dp"),
                    al_sym("nw"),
                    al_sym("w64"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("q"), al_sym("i64"), al_sym("nw"))),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym(">="), al_sym("q"), int64_t{4}),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w64")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("w64")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("w64")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("w64")),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("-"), al_sym("q"), int64_t{4}))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym(">"), al_sym("q"), int64_t{0}),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w64")),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
                    sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("-"), al_sym("q"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f32_vec_from_list",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("lst")),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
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
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{134217724}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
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
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{4})),
                  int64_t{7}
                ),
                int64_t{-8}
              )
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
            sexp(al_sym("c2"), al_sym("val"), al_sym("lst")),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{88})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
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
                  al_sym("fb"),
                  al_sym("i32"),
                  sexp(al_sym("call"), "rt_w1d_val_to_f32_bits", al_sym("el"))
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                al_sym("i"),
                int64_t{4},
                int64_t{16},
                al_sym("fb")
              ),
              sexp(al_sym("set!"), al_sym("c2"), al_sym("tl")),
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
  );
}

/// Part 10 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_b_f32_vec_ref` .. `rt_w1d_f32_sum4_lanes` (6 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_10() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f32_vec_ref",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f32v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ov"), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{88}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_f32v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ov"), int64_t{3})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_f64_box",
                sexp(
                  al_sym("f32->f64"),
                  sexp(al_sym("loadx"), al_sym("f32"), al_sym("ov"), al_sym("i"), int64_t{4}, int64_t{11})
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_vec_set_slow",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("fb"),
            al_sym("i32"),
            sexp(al_sym("call"), "rt_w1d_val_to_f32_bits", al_sym("val_v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}), int64_t{1})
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
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{2})),
                  int64_t{7}
                ),
                int64_t{-8}
              )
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{8})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{8})),
            sexp(al_sym("-"), al_sym("totb"), int64_t{8})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{88})
          ),
          sexp(
            al_sym("storex"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            al_sym("i"),
            int64_t{4},
            int64_t{16},
            al_sym("fb")
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f32_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f32v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{88}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_f32v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v")))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                          int64_t{0}
                        ),
                        int64_t{248}
                      ),
                      int64_t{216}
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("fb"),
                        al_sym("i32"),
                        sexp(
                          al_sym("f32->bits"),
                          sexp(
                            al_sym("f64->f32"),
                            sexp(
                              al_sym("load"),
                              al_sym("f64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                              int64_t{8}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("totb"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{2})),
                            int64_t{7}
                          ),
                          int64_t{-8}
                        )
                      ),
                      sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                      sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                      sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u>="), al_sym("nxt"), al_sym("cur")),
                        sexp(al_sym("u<="), al_sym("nxt"), al_sym("lim"))
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("hp-set"), al_sym("nxt")),
                        sexp(
                          al_sym("memcpy"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{8})),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{8})),
                          sexp(al_sym("-"), al_sym("totb"), int64_t{8})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{0},
                          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{88})
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          al_sym("i"),
                          int64_t{4},
                          int64_t{16},
                          al_sym("fb")
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_f32_vec_set_slow",
                  al_sym("v"),
                  al_sym("i"),
                  al_sym("val_v")
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_f32_vec_set_slow",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fb"),
            al_sym("i32"),
            sexp(al_sym("call"), "rt_w1d_val_to_f32_bits", al_sym("val_v"))
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("i32"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
          ),
          al_sym("i"),
          int64_t{4},
          int64_t{16},
          al_sym("fb")
        ),
        sexp(al_sym("ret"), al_sym("v"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_f32_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("tailcall"),
          "rt_b_f32_vec_set",
          al_sym("v"),
          al_sym("idx"),
          al_sym("val_v")
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f32v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{88}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_f32v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("ns"), al_sym("ab")),
                  al_sym("ab"),
                  al_sym("ns")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("ov"), al_sym("lo")),
                  sexp(al_sym("u>="), al_sym("ov"), al_sym("ne"))
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("ab"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                  ),
                  sexp(al_sym("u<"), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                  sexp(al_sym("u>="), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_b_f32_vec_set",
                al_sym("v"),
                al_sym("idx"),
                al_sym("val_v")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                  ),
                  sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v")))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                            int64_t{0}
                          ),
                          int64_t{248}
                        ),
                        int64_t{216}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("storex"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("ov")),
                        al_sym("i"),
                        int64_t{4},
                        int64_t{16},
                        sexp(
                          al_sym("f32->bits"),
                          sexp(
                            al_sym("f64->f32"),
                            sexp(
                              al_sym("load"),
                              al_sym("f64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                              int64_t{8}
                            )
                          )
                        )
                      ),
                      sexp(al_sym("ret"), al_sym("v"))
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_fbip_f32_vec_set_slow",
                    al_sym("v"),
                    al_sym("i"),
                    al_sym("val_v")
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
      "rt_w1d_f32_sum4_lanes",
      sexp(
        sexp(al_sym("p"), al_sym("i64")),
        sexp(al_sym("nb"), al_sym("i64")),
        sexp(al_sym("out"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("c"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(al_sym("k"), al_sym("i64"), al_sym("nb")),
          sexp(
            al_sym("s0"),
            al_sym("f64"),
            sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("out")), int64_t{0})
          ),
          sexp(
            al_sym("s1"),
            al_sym("f64"),
            sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("out")), int64_t{8})
          ),
          sexp(
            al_sym("s2"),
            al_sym("f64"),
            sexp(
              al_sym("load"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("out")),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("s3"),
            al_sym("f64"),
            sexp(
              al_sym("load"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("out")),
              int64_t{24}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("k"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("s0"),
            sexp(
              al_sym("fadd"),
              al_sym("s0"),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("c"), int64_t{0}))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("s1"),
            sexp(
              al_sym("fadd"),
              al_sym("s1"),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("c"), int64_t{4}))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("s2"),
            sexp(
              al_sym("fadd"),
              al_sym("s2"),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("c"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("s3"),
            sexp(
              al_sym("fadd"),
              al_sym("s3"),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("c"), int64_t{12}))
            )
          ),
          sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{64})),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("o"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out")))),
          sexp(al_sym("store"), al_sym("f64"), al_sym("o"), int64_t{0}, al_sym("s0")),
          sexp(al_sym("store"), al_sym("f64"), al_sym("o"), int64_t{8}, al_sym("s1")),
          sexp(al_sym("store"), al_sym("f64"), al_sym("o"), int64_t{16}, al_sym("s2")),
          sexp(al_sym("store"), al_sym("f64"), al_sym("o"), int64_t{24}, al_sym("s3"))
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Part 11 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_w1d_f32_dot4_lanes` .. `rt_w1d_f32_red_tiled` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_11() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_dot4_lanes",
      sexp(
        sexp(al_sym("pa"), al_sym("i64")),
        sexp(al_sym("pb"), al_sym("i64")),
        sexp(al_sym("nb"), al_sym("i64")),
        sexp(al_sym("out"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ca"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
          sexp(al_sym("cb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb"))),
          sexp(al_sym("k"), al_sym("i64"), al_sym("nb")),
          sexp(
            al_sym("s0"),
            al_sym("f64"),
            sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("out")), int64_t{0})
          ),
          sexp(
            al_sym("s1"),
            al_sym("f64"),
            sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("out")), int64_t{8})
          ),
          sexp(
            al_sym("s2"),
            al_sym("f64"),
            sexp(
              al_sym("load"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("out")),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("s3"),
            al_sym("f64"),
            sexp(
              al_sym("load"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("out")),
              int64_t{24}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("k"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("s0"),
            sexp(
              al_sym("fma"),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("ca"), int64_t{0})),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("cb"), int64_t{0})),
              al_sym("s0")
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("s1"),
            sexp(
              al_sym("fma"),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("ca"), int64_t{4})),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("cb"), int64_t{4})),
              al_sym("s1")
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("s2"),
            sexp(
              al_sym("fma"),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("ca"), int64_t{8})),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("cb"), int64_t{8})),
              al_sym("s2")
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("s3"),
            sexp(
              al_sym("fma"),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("ca"), int64_t{12})),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("cb"), int64_t{12})),
              al_sym("s3")
            )
          ),
          sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{64})),
          sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{64})),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("o"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out")))),
          sexp(al_sym("store"), al_sym("f64"), al_sym("o"), int64_t{0}, al_sym("s0")),
          sexp(al_sym("store"), al_sym("f64"), al_sym("o"), int64_t{8}, al_sym("s1")),
          sexp(al_sym("store"), al_sym("f64"), al_sym("o"), int64_t{16}, al_sym("s2")),
          sexp(al_sym("store"), al_sym("f64"), al_sym("o"), int64_t{24}, al_sym("s3"))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_red_tiled",
      sexp(
        sexp(al_sym("ca"), al_sym("i64")),
        sexp(al_sym("cb"), al_sym("i64")),
        sexp(al_sym("nb"), al_sym("i64")),
        sexp(al_sym("dot"), al_sym("i64")),
        sexp(al_sym("yi"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("yi"))),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
          sexp(true, al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), int64_t{16}),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            al_sym("y"),
            al_sym("j"),
            int64_t{8},
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), true, al_sym("nb")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tb"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), sexp(al_sym("-"), al_sym("nb"), true), int64_t{128}),
                  sexp(al_sym("-"), al_sym("nb"), true),
                  int64_t{128}
                )
              ),
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("shl"), true, int64_t{6}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("dot"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_f32_dot4_lanes",
                  sexp(al_sym("+"), al_sym("ca"), al_sym("off")),
                  sexp(al_sym("+"), al_sym("cb"), al_sym("off")),
                  al_sym("tb"),
                  al_sym("yi")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_f32_dot4_lanes",
                  sexp(al_sym("+"), al_sym("ca"), sexp(al_sym("+"), al_sym("off"), int64_t{16})),
                  sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("+"), al_sym("off"), int64_t{16})),
                  al_sym("tb"),
                  sexp(al_sym("+"), al_sym("yi"), int64_t{32})
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_f32_dot4_lanes",
                  sexp(al_sym("+"), al_sym("ca"), sexp(al_sym("+"), al_sym("off"), int64_t{32})),
                  sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("+"), al_sym("off"), int64_t{32})),
                  al_sym("tb"),
                  sexp(al_sym("+"), al_sym("yi"), int64_t{64})
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_f32_dot4_lanes",
                  sexp(al_sym("+"), al_sym("ca"), sexp(al_sym("+"), al_sym("off"), int64_t{48})),
                  sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("+"), al_sym("off"), int64_t{48})),
                  al_sym("tb"),
                  sexp(al_sym("+"), al_sym("yi"), int64_t{96})
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_f32_sum4_lanes",
                  sexp(al_sym("+"), al_sym("ca"), al_sym("off")),
                  al_sym("tb"),
                  al_sym("yi")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_f32_sum4_lanes",
                  sexp(al_sym("+"), al_sym("ca"), sexp(al_sym("+"), al_sym("off"), int64_t{16})),
                  al_sym("tb"),
                  sexp(al_sym("+"), al_sym("yi"), int64_t{32})
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_f32_sum4_lanes",
                  sexp(al_sym("+"), al_sym("ca"), sexp(al_sym("+"), al_sym("off"), int64_t{32})),
                  al_sym("tb"),
                  sexp(al_sym("+"), al_sym("yi"), int64_t{64})
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_f32_sum4_lanes",
                  sexp(al_sym("+"), al_sym("ca"), sexp(al_sym("+"), al_sym("off"), int64_t{48})),
                  al_sym("tb"),
                  sexp(al_sym("+"), al_sym("yi"), int64_t{96})
                )
              )
            ),
            sexp(al_sym("set!"), true, sexp(al_sym("+"), true, al_sym("tb")))
          )
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Part 12 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_w1d_f32_red_chunk`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_12() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_red_chunk",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("start"), al_sym("i64")),
        sexp(al_sym("m"), al_sym("i64")),
        sexp(al_sym("has_avx"), al_sym("i64")),
        sexp(al_sym("dot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ca"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5}),
                    int64_t{16}
                  ),
                  sexp(al_sym("shl"), al_sym("start"), int64_t{2})
                )
              ),
              sexp(
                al_sym("cb"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5}),
                    int64_t{16}
                  ),
                  sexp(al_sym("shl"), al_sym("start"), int64_t{2})
                )
              ),
              sexp(
                al_sym("avx"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("avx"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("m"), int64_t{8}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("dot"), int64_t{0}),
                    sexp(al_sym("tailcall"), "rt_w1x_f32_dot_avx", al_sym("ca"), al_sym("cb"), al_sym("m"))
                  ),
                  sexp(al_sym("tailcall"), "rt_w1x_f32_sum_avx", al_sym("ca"), al_sym("m"))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ca"))),
                sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cb"))),
                sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("dot"), int64_t{0}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("acc"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("acc"),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                )
              ),
              sexp(al_sym("ret"), al_sym("acc"))
            )
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ca"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5}),
                    int64_t{16}
                  ),
                  sexp(al_sym("shl"), al_sym("start"), int64_t{2})
                )
              ),
              sexp(
                al_sym("cb"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5}),
                    int64_t{16}
                  ),
                  sexp(al_sym("shl"), al_sym("start"), int64_t{2})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("has_avx"), int64_t{0}),
                sexp(al_sym(">="), al_sym("m"), int64_t{8})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("dot"), int64_t{0}),
                  sexp(al_sym("tailcall"), "rt_w1x_f32_dot_avx", al_sym("ca"), al_sym("cb"), al_sym("m"))
                ),
                sexp(al_sym("tailcall"), "rt_w1x_f32_sum_avx", al_sym("ca"), al_sym("m"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ca"))),
                sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cb"))),
                sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("dot"), int64_t{0}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("acc"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("acc"),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                )
              ),
              sexp(al_sym("ret"), al_sym("acc"))
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ca"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5}),
                    int64_t{16}
                  ),
                  sexp(al_sym("shl"), al_sym("start"), int64_t{2})
                )
              ),
              sexp(
                al_sym("cb"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5}),
                    int64_t{16}
                  ),
                  sexp(al_sym("shl"), al_sym("start"), int64_t{2})
                )
              ),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("has_avx"), int64_t{0}),
                sexp(al_sym(">="), al_sym("m"), int64_t{8})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("ys"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
                  sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("m"), int64_t{4}))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_f32_red_tiled",
                  al_sym("ca"),
                  al_sym("cb"),
                  al_sym("nb"),
                  al_sym("dot"),
                  sexp(al_sym("ptr->i64"), al_sym("ys"))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pa"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("ca"), sexp(al_sym("shl"), al_sym("k"), int64_t{2}))
                      )
                    ),
                    sexp(
                      al_sym("pb"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("shl"), al_sym("k"), int64_t{2}))
                      )
                    ),
                    sexp(
                      al_sym("y0"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{0}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{32})
                      )
                    ),
                    sexp(
                      al_sym("y1"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{8}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{40})
                      )
                    ),
                    sexp(
                      al_sym("y2"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{16}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{48})
                      )
                    ),
                    sexp(
                      al_sym("y3"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{24}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{56})
                      )
                    ),
                    sexp(
                      al_sym("z0"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{64}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{96})
                      )
                    ),
                    sexp(
                      al_sym("z1"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{72}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{104})
                      )
                    ),
                    sexp(
                      al_sym("z2"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{80}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{112})
                      )
                    ),
                    sexp(
                      al_sym("z3"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{88}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{120})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("y0"), sexp(al_sym("fadd"), al_sym("y0"), al_sym("z0"))),
                  sexp(al_sym("set!"), al_sym("y1"), sexp(al_sym("fadd"), al_sym("y1"), al_sym("z1"))),
                  sexp(al_sym("set!"), al_sym("y2"), sexp(al_sym("fadd"), al_sym("y2"), al_sym("z2"))),
                  sexp(al_sym("set!"), al_sym("y3"), sexp(al_sym("fadd"), al_sym("y3"), al_sym("z3"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("dot"), int64_t{0}),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
                      sexp(
                        al_sym("set!"),
                        al_sym("y0"),
                        sexp(
                          al_sym("fma"),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0})),
                          al_sym("y0")
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("y1"),
                        sexp(
                          al_sym("fma"),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{4})),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{4})),
                          al_sym("y1")
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("y2"),
                        sexp(
                          al_sym("fma"),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{8})),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{8})),
                          al_sym("y2")
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("y3"),
                        sexp(
                          al_sym("fma"),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{12})),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{12})),
                          al_sym("y3")
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{16})),
                      sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{16})),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
                      sexp(
                        al_sym("set!"),
                        al_sym("y0"),
                        sexp(
                          al_sym("fadd"),
                          al_sym("y0"),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0}))
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("y1"),
                        sexp(
                          al_sym("fadd"),
                          al_sym("y1"),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{4}))
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("y2"),
                        sexp(
                          al_sym("fadd"),
                          al_sym("y2"),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{8}))
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("y3"),
                        sexp(
                          al_sym("fadd"),
                          al_sym("y3"),
                          sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{12}))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{16})),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("fadd"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("fadd"), sexp(al_sym("fadd"), al_sym("acc"), al_sym("y0")), al_sym("y1")),
                        al_sym("y2")
                      ),
                      al_sym("y3")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr->i64"), al_sym("pa"))),
                  sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr->i64"), al_sym("pb")))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ca"))),
                sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cb")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("dot"), int64_t{0}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("acc"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("acc"),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        )
      )
    )
  );
}

/// Part 13 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_b_f32_vec_sum` .. `rt_b_f32_vec_scale` (5 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_13() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f32_vec_sum",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f32v", al_sym("w")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{88}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_not_f32v", al_sym("w")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
              ),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), al_sym("n"), int64_t{1})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("has_avx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("n"), int64_t{32768}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("ch"),
                      al_sym("i64"),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("n"), int64_t{2}), int64_t{-16})
                    ),
                    sexp(
                      al_sym("c0"),
                      al_sym("f64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_f32_red_chunk",
                        al_sym("v"),
                        al_sym("v"),
                        int64_t{0},
                        al_sym("ch"),
                        al_sym("has_avx"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("c1"),
                      al_sym("f64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_f32_red_chunk",
                        al_sym("v"),
                        al_sym("v"),
                        al_sym("ch"),
                        al_sym("ch"),
                        al_sym("has_avx"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("c2"),
                      al_sym("f64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_f32_red_chunk",
                        al_sym("v"),
                        al_sym("v"),
                        sexp(al_sym("*"), al_sym("ch"), int64_t{2}),
                        al_sym("ch"),
                        al_sym("has_avx"),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("s3"), al_sym("i64"), sexp(al_sym("*"), al_sym("ch"), int64_t{3})),
                    sexp(
                      al_sym("c3"),
                      al_sym("f64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_f32_red_chunk",
                        al_sym("v"),
                        al_sym("v"),
                        al_sym("s3"),
                        sexp(al_sym("-"), al_sym("n"), al_sym("s3")),
                        al_sym("has_avx"),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("fadd"), al_sym("c0"), al_sym("c1")),
                      sexp(al_sym("fadd"), al_sym("c2"), al_sym("c3"))
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_f32_red_chunk",
                    al_sym("v"),
                    al_sym("v"),
                    int64_t{0},
                    al_sym("n"),
                    al_sym("has_avx"),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_f64_box", al_sym("acc"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_add_lanes",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("pa"), al_sym("i64")),
        sexp(al_sym("pb"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("res"), al_sym("val"))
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
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_f32_add_sse",
              al_sym("dp"),
              al_sym("pa"),
              al_sym("pb"),
              al_sym("n"),
              al_sym("res")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f32_add_avx",
            al_sym("dp"),
            al_sym("pa"),
            al_sym("pb"),
            al_sym("n"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f32_add_sse",
            al_sym("dp"),
            al_sym("pa"),
            al_sym("pb"),
            al_sym("n"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
              sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
              sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb"))),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{2}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f32"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("f32-add"),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("y"), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f32"),
                al_sym("d"),
                int64_t{4},
                sexp(
                  al_sym("f32-add"),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{4}),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("y"), int64_t{4})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f32"),
                al_sym("d"),
                int64_t{8},
                sexp(
                  al_sym("f32-add"),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{8}),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("y"), int64_t{8})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f32"),
                al_sym("d"),
                int64_t{12},
                sexp(
                  al_sym("f32-add"),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{12}),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("y"), int64_t{12})
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("n"), int64_t{3})),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f32"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("f32-add"),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("y"), int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_vec_add_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("na"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("a"))),
              int64_t{3}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            al_sym("na"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_f32add_len"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), al_sym("na"), int64_t{1})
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
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("na"), int64_t{2})),
                  int64_t{7}
                ),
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
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{88})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("na")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("na"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_f32_add_lanes",
            sexp(al_sym("+"), al_sym("p"), int64_t{16}),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{11}),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{11}),
            al_sym("na"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f32_vec_add",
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
          al_sym("let"),
          sexp(
            sexp(
              al_sym("na"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                al_sym("na"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
              ),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(al_sym("tailcall"), "rt_w1d_f32_vec_add_slow", al_sym("a"), al_sym("b"))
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
                    sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("na"), int64_t{2})),
                    int64_t{7}
                  ),
                  int64_t{-8}
                )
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
              sexp(al_sym("tailcall"), "rt_w1d_f32_vec_add_slow", al_sym("a"), al_sym("b"))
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
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{88})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("na")),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("na"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("pp"),
                  sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_f32_add_lanes",
              sexp(al_sym("+"), al_sym("cur"), int64_t{16}),
              sexp(al_sym("+"), al_sym("wa"), int64_t{11}),
              sexp(al_sym("+"), al_sym("wb"), int64_t{11}),
              al_sym("na"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_scale_lanes",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("pv"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("sc64"), al_sym("f64")),
        sexp(al_sym("res"), al_sym("val"))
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
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_f32_scale_sse",
              al_sym("dp"),
              al_sym("pv"),
              al_sym("n"),
              al_sym("sc64"),
              al_sym("res")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f32_scale_avx",
            al_sym("dp"),
            al_sym("pv"),
            al_sym("n"),
            al_sym("sc64"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_f32_scale_sse",
            al_sym("dp"),
            al_sym("pv"),
            al_sym("n"),
            al_sym("sc64"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
              sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pv"))),
              sexp(al_sym("sc"), al_sym("f32"), sexp(al_sym("f64->f32"), al_sym("sc64"))),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{2}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f32"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("f32-mul"),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{0}),
                  al_sym("sc")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f32"),
                al_sym("d"),
                int64_t{4},
                sexp(
                  al_sym("f32-mul"),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{4}),
                  al_sym("sc")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f32"),
                al_sym("d"),
                int64_t{8},
                sexp(
                  al_sym("f32-mul"),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{8}),
                  al_sym("sc")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f32"),
                al_sym("d"),
                int64_t{12},
                sexp(
                  al_sym("f32-mul"),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{12}),
                  al_sym("sc")
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("n"), int64_t{3})),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f32"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("f32-mul"),
                  sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{0}),
                  al_sym("sc")
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_vec_scale_slow",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sc"),
            al_sym("f32"),
            sexp(al_sym("bits->f32"), sexp(al_sym("call"), "rt_w1d_val_to_f32_bits", al_sym("s")))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{2})),
                int64_t{7}
              ),
              int64_t{-8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), al_sym("n"), int64_t{1})
          )
        ),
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
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{88})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_f32_scale_lanes",
            sexp(al_sym("+"), al_sym("p"), int64_t{16}),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11}),
            al_sym("n"),
            sexp(al_sym("f32->f64"), al_sym("sc")),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f32_vec_scale",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))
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
              int64_t{88}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f32v_val", al_sym("wv"))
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
              int64_t{216}
            ),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_f32_vec_scale_slow", al_sym("v"), al_sym("s"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{3})
            ),
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{2})),
                  int64_t{7}
                ),
                int64_t{-8}
              )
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
            sexp(al_sym("tailcall"), "rt_w1d_f32_vec_scale_slow", al_sym("v"), al_sym("s"))
          ),
          sexp(al_sym("hp-set"), al_sym("nxt")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
              sexp(
                al_sym("sc64"),
                al_sym("f64"),
                sexp(
                  al_sym("f32->f64"),
                  sexp(
                    al_sym("f64->f32"),
                    sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{3})
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{88})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_f32_scale_lanes",
              sexp(al_sym("+"), al_sym("cur"), int64_t{16}),
              sexp(al_sym("+"), al_sym("wv"), int64_t{11}),
              al_sym("n"),
              al_sym("sc64"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
            )
          )
        )
      )
    )
  );
}

/// Part 14 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_b_f32_vec_dot` .. `rt_b_i32_vec_from_list` (6 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_14() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f32_vec_dot",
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
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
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
              int64_t{88}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f32v", al_sym("wa")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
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
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{88}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f32v", al_sym("wb")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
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
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("nb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("na"), al_sym("nb")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), al_sym("na"), int64_t{1})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("has_avx"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("na"), int64_t{32768}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ch"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("na"), int64_t{2}), int64_t{-16})
                  ),
                  sexp(
                    al_sym("c0"),
                    al_sym("f64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_f32_red_chunk",
                      al_sym("a"),
                      al_sym("b"),
                      int64_t{0},
                      al_sym("ch"),
                      al_sym("has_avx"),
                      int64_t{1}
                    )
                  ),
                  sexp(
                    al_sym("c1"),
                    al_sym("f64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_f32_red_chunk",
                      al_sym("a"),
                      al_sym("b"),
                      al_sym("ch"),
                      al_sym("ch"),
                      al_sym("has_avx"),
                      int64_t{1}
                    )
                  ),
                  sexp(
                    al_sym("c2"),
                    al_sym("f64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_f32_red_chunk",
                      al_sym("a"),
                      al_sym("b"),
                      sexp(al_sym("*"), al_sym("ch"), int64_t{2}),
                      al_sym("ch"),
                      al_sym("has_avx"),
                      int64_t{1}
                    )
                  ),
                  sexp(al_sym("s3"), al_sym("i64"), sexp(al_sym("*"), al_sym("ch"), int64_t{3})),
                  sexp(
                    al_sym("c3"),
                    al_sym("f64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_f32_red_chunk",
                      al_sym("a"),
                      al_sym("b"),
                      al_sym("s3"),
                      sexp(al_sym("-"), al_sym("na"), al_sym("s3")),
                      al_sym("has_avx"),
                      int64_t{1}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(
                    al_sym("fadd"),
                    sexp(al_sym("fadd"), al_sym("c0"), al_sym("c1")),
                    sexp(al_sym("fadd"), al_sym("c2"), al_sym("c3"))
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_f32_red_chunk",
                  al_sym("a"),
                  al_sym("b"),
                  int64_t{0},
                  al_sym("na"),
                  al_sym("has_avx"),
                  int64_t{1}
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_f64_box", al_sym("acc"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i32_vecp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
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
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{184}
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_len",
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
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("vp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0}),
                int64_t{248}
              ),
              int64_t{184}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("w"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{8}),
                int64_t{3}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_i32_vec_make_slow",
      sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("init"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), al_sym("n"), int64_t{1})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("u32"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("call"), "rt_w1d_val_to_i32", al_sym("init")),
              int64_t{4294967295LL}
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{2})),
                int64_t{7}
              ),
              int64_t{-8}
            )
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{1}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{184})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("n"), int64_t{1}), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("nw"), int64_t{3})),
            al_sym("u32")
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1x_fill64",
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
          al_sym("nw"),
          sexp(al_sym("or"), al_sym("u32"), sexp(al_sym("shl"), al_sym("u32"), int64_t{32})),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_make",
      sexp(sexp(al_sym("n_v"), al_sym("val")), sexp(al_sym("init"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("n"), int64_t{134217724}),
            sexp(al_sym("tailcall"), "rt_w1d_err_vsz_val", int64_t{134217724})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("init")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_i32_vec_make_slow",
                al_sym("n"),
                sexp(al_sym("i64->val"), al_sym("wi"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{6}),
                sexp(al_sym("tailcall"), "rt_w1d_err_i32_rng_val"),
                sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("iv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("iv"), int64_t{-2147483648}),
                  sexp(al_sym(">"), al_sym("iv"), int64_t{2147483647})
                ),
                sexp(al_sym("tailcall"), "rt_w1d_err_i32_rng_val")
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
                        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{2})),
                        int64_t{7}
                      ),
                      int64_t{-8}
                    )
                  ),
                  sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                  sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                  sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                    sexp(al_sym("u>"), al_sym("nxt"), al_sym("lim"))
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_i32_vec_make_slow",
                    al_sym("n"),
                    sexp(al_sym("i64->val"), al_sym("wi"))
                  )
                ),
                sexp(al_sym("hp-set"), al_sym("nxt")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
                    sexp(
                      al_sym("u32"),
                      al_sym("i64"),
                      sexp(al_sym("and"), al_sym("iv"), int64_t{4294967295LL})
                    ),
                    sexp(
                      al_sym("w64"),
                      al_sym("i64"),
                      sexp(al_sym("or"), al_sym("u32"), sexp(al_sym("shl"), al_sym("u32"), int64_t{32}))
                    ),
                    sexp(
                      al_sym("dp"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
                    ),
                    sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    int64_t{0},
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{184})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("n"), int64_t{1}), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      sexp(al_sym("shl"), al_sym("nw"), int64_t{3}),
                      al_sym("u32")
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("nw"), int64_t{24}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1x_fill64",
                      al_sym("dp"),
                      al_sym("nw"),
                      al_sym("w64"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("q"), al_sym("i64"), al_sym("nw"))),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym(">="), al_sym("q"), int64_t{4}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w64")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("w64")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("w64")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("w64")),
                      sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
                      sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("-"), al_sym("q"), int64_t{4}))
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym(">"), al_sym("q"), int64_t{0}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w64")),
                      sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
                      sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("-"), al_sym("q"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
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
      "rt_b_i32_vec_from_list",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("lst")),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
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
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{134217724}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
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
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{4})),
                  int64_t{7}
                ),
                int64_t{-8}
              )
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
            sexp(al_sym("c2"), al_sym("val"), al_sym("lst")),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{184})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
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
                  al_sym("iv"),
                  al_sym("i32"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call"), "rt_w1d_val_to_i32", al_sym("el"))
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                al_sym("i"),
                int64_t{4},
                int64_t{16},
                al_sym("iv")
              ),
              sexp(al_sym("set!"), al_sym("c2"), al_sym("tl")),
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
  );
}

/// Part 15 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_b_i32_vec_ref` .. `rt_fbip_i32_vec_set` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_15() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_ref",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ov"), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ov"), int64_t{3})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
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
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("ov"), al_sym("i"), int64_t{4}, int64_t{11})
                    ),
                    int64_t{3}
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
      "rt_w1d_i32_vec_set_slow",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("iv"), al_sym("i32"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
              ),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}), int64_t{1})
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
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{2})),
                  int64_t{7}
                ),
                int64_t{-8}
              )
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{8})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{8})),
            sexp(al_sym("-"), al_sym("totb"), int64_t{8})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{184})
          ),
          sexp(
            al_sym("storex"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            al_sym("i"),
            int64_t{4},
            int64_t{16},
            al_sym("iv")
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{184}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v")))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{6}),
                    sexp(al_sym("tailcall"), "rt_w1d_err_i32_rng_val"),
                    sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("iv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wv"), int64_t{3}))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("sext"), al_sym("i64"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("iv"))),
                      al_sym("iv")
                    ),
                    sexp(al_sym("tailcall"), "rt_w1d_err_i32_rng_val")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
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
                              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{2})),
                              int64_t{7}
                            ),
                            int64_t{-8}
                          )
                        ),
                        sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                        sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                        sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u>="), al_sym("nxt"), al_sym("cur")),
                          sexp(al_sym("u<="), al_sym("nxt"), al_sym("lim"))
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("hp-set"), al_sym("nxt")),
                          sexp(
                            al_sym("memcpy"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{8})),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{8})),
                            sexp(al_sym("-"), al_sym("totb"), int64_t{8})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{0},
                            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{184})
                          ),
                          sexp(
                            al_sym("storex"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            al_sym("i"),
                            int64_t{4},
                            int64_t{16},
                            sexp(al_sym("trunc"), al_sym("i32"), al_sym("iv"))
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_i32_vec_set_slow",
                    al_sym("v"),
                    al_sym("i"),
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("iv"))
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
      "rt_fbip_i32_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("tailcall"),
          "rt_b_i32_vec_set",
          al_sym("v"),
          al_sym("idx"),
          al_sym("val_v")
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{184}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("ns"), al_sym("ab")),
                  al_sym("ab"),
                  al_sym("ns")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("ov"), al_sym("lo")),
                  sexp(al_sym("u>="), al_sym("ov"), al_sym("ne"))
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("ab"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                  ),
                  sexp(al_sym("u<"), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                  sexp(al_sym("u>="), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_b_i32_vec_set",
                al_sym("v"),
                al_sym("idx"),
                al_sym("val_v")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                  ),
                  sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v")))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{6}),
                      sexp(al_sym("tailcall"), "rt_w1d_err_i32_rng_val"),
                      sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("iv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wv"), int64_t{3}))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("sext"), al_sym("i64"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("iv"))),
                        al_sym("iv")
                      ),
                      sexp(al_sym("tailcall"), "rt_w1d_err_i32_rng_val")
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("ov")),
                      al_sym("i"),
                      int64_t{4},
                      int64_t{16},
                      sexp(al_sym("trunc"), al_sym("i32"), al_sym("iv"))
                    ),
                    sexp(al_sym("ret"), al_sym("v"))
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

/// Part 16 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_w1d_i32_sum_lanes` .. `rt_b_i32_vec_add` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_16() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_i32_sum_lanes",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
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
            sexp(al_sym("tailcall"), "rt_w1x_i32_sum_avx", al_sym("p"), al_sym("n"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("c"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("n4"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{-4})),
              sexp(al_sym("s"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n4")),
              sexp(
                al_sym("set!"),
                al_sym("s"),
                sexp(
                  al_sym("+"),
                  al_sym("s"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("c"), al_sym("i"), int64_t{4}, int64_t{0})
                      ),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("c"), al_sym("i"), int64_t{4}, int64_t{4})
                      )
                    ),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("c"), al_sym("i"), int64_t{4}, int64_t{8})
                      ),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("c"), al_sym("i"), int64_t{4}, int64_t{12})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{4}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("set!"),
                al_sym("s"),
                sexp(
                  al_sym("+"),
                  al_sym("s"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("c"), al_sym("i"), int64_t{4}, int64_t{0})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("s"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(al_sym("tailcall"), "rt_w1x_i32_sum_avx", al_sym("p"), al_sym("n"))
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("c"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("n4"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{-4})),
              sexp(al_sym("s"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n4")),
              sexp(
                al_sym("set!"),
                al_sym("s"),
                sexp(
                  al_sym("+"),
                  al_sym("s"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("c"), al_sym("i"), int64_t{4}, int64_t{0})
                      ),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("c"), al_sym("i"), int64_t{4}, int64_t{4})
                      )
                    ),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("c"), al_sym("i"), int64_t{4}, int64_t{8})
                      ),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("c"), al_sym("i"), int64_t{4}, int64_t{12})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{4}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("set!"),
                al_sym("s"),
                sexp(
                  al_sym("+"),
                  al_sym("s"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("c"), al_sym("i"), int64_t{4}, int64_t{0})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("s"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_sum",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i32v", al_sym("w")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{184}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_not_i32v", al_sym("w")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), al_sym("n"), int64_t{1})
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_i64_to_val",
              sexp(
                al_sym("call"),
                "rt_w1d_i32_sum_lanes",
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11}),
                al_sym("n")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_i32_add_lanes",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("pa"), al_sym("i64")),
        sexp(al_sym("pb"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("res"), al_sym("val"))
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
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_i32_add_sse",
              al_sym("dp"),
              al_sym("pa"),
              al_sym("pb"),
              al_sym("n"),
              al_sym("res")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_i32_add_avx",
            al_sym("dp"),
            al_sym("pa"),
            al_sym("pb"),
            al_sym("n"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("tailcall"),
            "rt_w1x_i32_add_sse",
            al_sym("dp"),
            al_sym("pa"),
            al_sym("pb"),
            al_sym("n"),
            al_sym("res")
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
              sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
              sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb"))),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("n2"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{-2}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n2")),
              sexp(
                al_sym("storex"),
                al_sym("i32"),
                al_sym("d"),
                al_sym("i"),
                int64_t{4},
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{0})
                    ),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{0})
                    )
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("i32"),
                al_sym("d"),
                al_sym("i"),
                int64_t{4},
                int64_t{4},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{4})
                    ),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{4})
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{2}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("storex"),
                al_sym("i32"),
                al_sym("d"),
                al_sym("i"),
                int64_t{4},
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{0})
                    ),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{0})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_i32_vec_add_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("na"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("a"))),
              int64_t{3}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            al_sym("na"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_i32add_len"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), al_sym("na"), int64_t{1})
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
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("na"), int64_t{2})),
                  int64_t{7}
                ),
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
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("na")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("na"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_i32_add_lanes",
            sexp(al_sym("+"), al_sym("p"), int64_t{16}),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{11}),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{11}),
            al_sym("na"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_add",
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
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("wa"))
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
              int64_t{184}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("wb"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("na"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                al_sym("na"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
              ),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(al_sym("tailcall"), "rt_w1d_i32_vec_add_slow", al_sym("a"), al_sym("b"))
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
                    sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("na"), int64_t{2})),
                    int64_t{7}
                  ),
                  int64_t{-8}
                )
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
              sexp(al_sym("tailcall"), "rt_w1d_i32_vec_add_slow", al_sym("a"), al_sym("b"))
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
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{184})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("na")),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("na"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("pp"),
                  sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_i32_add_lanes",
              sexp(al_sym("+"), al_sym("cur"), int64_t{16}),
              sexp(al_sym("+"), al_sym("wa"), int64_t{11}),
              sexp(al_sym("+"), al_sym("wb"), int64_t{11}),
              al_sym("na"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
            )
          )
        )
      )
    )
  );
}

/// Part 17 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_w1d_i32_dot_lanes` .. `rt_b_i32_vec_dot` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_17() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_i32_dot_lanes",
      sexp(
        sexp(al_sym("pa"), al_sym("i64")),
        sexp(al_sym("pb"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
          sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("n8"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{-8})),
          sexp(al_sym("sh"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("sl"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("rsum"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n8")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("q"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{0})
                  ),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{0})
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("q"),
              sexp(al_sym("+"), al_sym("q"), sexp(al_sym("sar"), al_sym("p"), int64_t{3}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("rsum"),
              sexp(al_sym("+"), al_sym("rsum"), sexp(al_sym("and"), al_sym("p"), int64_t{7}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("p"),
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{4})
                ),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{4})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("q"),
              sexp(al_sym("+"), al_sym("q"), sexp(al_sym("sar"), al_sym("p"), int64_t{3}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("rsum"),
              sexp(al_sym("+"), al_sym("rsum"), sexp(al_sym("and"), al_sym("p"), int64_t{7}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("p"),
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{8})
                ),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{8})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("q"),
              sexp(al_sym("+"), al_sym("q"), sexp(al_sym("sar"), al_sym("p"), int64_t{3}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("rsum"),
              sexp(al_sym("+"), al_sym("rsum"), sexp(al_sym("and"), al_sym("p"), int64_t{7}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("p"),
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{12})
                ),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{12})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("q"),
              sexp(al_sym("+"), al_sym("q"), sexp(al_sym("sar"), al_sym("p"), int64_t{3}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("rsum"),
              sexp(al_sym("+"), al_sym("rsum"), sexp(al_sym("and"), al_sym("p"), int64_t{7}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("p"),
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{16})
                ),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{16})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("q"),
              sexp(al_sym("+"), al_sym("q"), sexp(al_sym("sar"), al_sym("p"), int64_t{3}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("rsum"),
              sexp(al_sym("+"), al_sym("rsum"), sexp(al_sym("and"), al_sym("p"), int64_t{7}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("p"),
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{20})
                ),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{20})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("q"),
              sexp(al_sym("+"), al_sym("q"), sexp(al_sym("sar"), al_sym("p"), int64_t{3}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("rsum"),
              sexp(al_sym("+"), al_sym("rsum"), sexp(al_sym("and"), al_sym("p"), int64_t{7}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("p"),
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{24})
                ),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{24})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("q"),
              sexp(al_sym("+"), al_sym("q"), sexp(al_sym("sar"), al_sym("p"), int64_t{3}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("rsum"),
              sexp(al_sym("+"), al_sym("rsum"), sexp(al_sym("and"), al_sym("p"), int64_t{7}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("p"),
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{28})
                ),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{28})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("q"),
              sexp(al_sym("+"), al_sym("q"), sexp(al_sym("sar"), al_sym("p"), int64_t{3}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("rsum"),
              sexp(al_sym("+"), al_sym("rsum"), sexp(al_sym("and"), al_sym("p"), int64_t{7}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("sh"),
              sexp(al_sym("+"), al_sym("sh"), sexp(al_sym("sar"), al_sym("q"), int64_t{29}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("sl"),
              sexp(
                al_sym("+"),
                al_sym("sl"),
                sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("q"), int64_t{536870911}), int64_t{3})
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("qt"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("*"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("x"), al_sym("i"), int64_t{4}, int64_t{0})
                    ),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("y"), al_sym("i"), int64_t{4}, int64_t{0})
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("qt"),
                sexp(al_sym("+"), al_sym("qt"), sexp(al_sym("sar"), al_sym("p"), int64_t{3}))
              ),
              sexp(
                al_sym("set!"),
                al_sym("rsum"),
                sexp(al_sym("+"), al_sym("rsum"), sexp(al_sym("and"), al_sym("p"), int64_t{7}))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("set!"),
            al_sym("sh"),
            sexp(al_sym("+"), al_sym("sh"), sexp(al_sym("sar"), al_sym("qt"), int64_t{29}))
          ),
          sexp(
            al_sym("set!"),
            al_sym("sl"),
            sexp(
              al_sym("+"),
              al_sym("sl"),
              sexp(
                al_sym("+"),
                sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("qt"), int64_t{536870911}), int64_t{3}),
                al_sym("rsum")
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("sh"), al_sym("sl"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_dot",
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
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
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
              int64_t{184}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i32v", al_sym("wa")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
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
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i32v", al_sym("wb")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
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
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("nb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("na"), al_sym("nb")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), al_sym("na"), int64_t{1})
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("sh"), al_sym("i64")), sexp(al_sym("sl"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_w1d_i32_dot_lanes",
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{11}),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{11}),
              al_sym("na")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("lo"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("sh"), int64_t{32}), al_sym("sl"))
                ),
                sexp(
                  al_sym("hi"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("sar"), al_sym("sh"), int64_t{32}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("lo"), al_sym("sl")),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1d_i128_to_val", al_sym("lo"), al_sym("hi"))
            )
          )
        )
      )
    )
  );
}

/// Part 18 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_b_u8_vecp` .. `rt_b_u8_vec_ref` (6 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_18() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_u8_vecp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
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
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{248}
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_len",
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
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("vp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0}),
                int64_t{248}
              ),
              int64_t{248}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{8}),
                int64_t{3}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_u8_vec_make_slow",
      sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("init"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{3}), int64_t{1})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("bv"),
            al_sym("i8"),
            sexp(
              al_sym("trunc"),
              al_sym("i8"),
              sexp(al_sym("call"), "rt_w1d_val_to_u8", al_sym("init"))
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("n")), int64_t{7}),
              int64_t{-8}
            )
          ),
          sexp(
            al_sym("ap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("n"), int64_t{256}),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("p0"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_alloc",
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ap"), int64_t{0}),
                sexp(al_sym("+"), al_sym("totb"), int64_t{40}),
                al_sym("totb")
              )
            )
          ),
          sexp(
            al_sym("r32"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ap"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("p0"), int64_t{7}), int64_t{0})
              ),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("p0"), int64_t{16}), int64_t{31}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("pad"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("r32"), int64_t{0}),
              int64_t{0},
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("r32"), int64_t{24}),
                int64_t{40},
                sexp(al_sym("-"), int64_t{32}, al_sym("r32"))
              )
            )
          ),
          sexp(
            al_sym("tail"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ap"), int64_t{0}),
              sexp(al_sym("-"), int64_t{40}, al_sym("pad")),
              int64_t{0}
            )
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("+"), al_sym("p0"), al_sym("pad"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("pad"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("fp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p0")))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("fp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("pad"), int64_t{8}), int64_t{248})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("fp"), int64_t{8}, int64_t{0})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{248})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tail"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("totb")))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("tp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("tail"), int64_t{8}), int64_t{248})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{8}, int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("w64"),
                al_sym("i64"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("zext"), al_sym("i64"), al_sym("bv")),
                  int64_t{72340172838076673LL}
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
              ),
              sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{3})),
              sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{7}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rem"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("dp"),
                sexp(al_sym("shl"), al_sym("nw"), int64_t{3}),
                sexp(
                  al_sym("and"),
                  al_sym("w64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("shl"), al_sym("rem"), int64_t{3})),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("nw"), int64_t{24}),
              sexp(
                al_sym("tailcall"),
                "rt_w1x_fill64",
                al_sym("dp"),
                al_sym("nw"),
                al_sym("w64"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
              )
            ),
            sexp(al_sym("memset"), al_sym("dp"), al_sym("bv"), al_sym("n"))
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
      "rt_b_u8_vec_make",
      sexp(sexp(al_sym("n_v"), al_sym("val")), sexp(al_sym("init"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456}),
            sexp(al_sym("tailcall"), "rt_w1d_err_vsz_val", int64_t{268435456})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("init")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_u8_vec_make_slow",
                al_sym("n"),
                sexp(al_sym("i64->val"), al_sym("wi"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{6}),
                sexp(al_sym("tailcall"), "rt_w1d_err_u8_rng_val"),
                sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("bv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("bv"), int64_t{255}),
                sexp(al_sym("tailcall"), "rt_w1d_err_u8_rng_val")
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("totb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("n")), int64_t{7}),
                      int64_t{-8}
                    )
                  ),
                  sexp(al_sym("cur0"), al_sym("i64"), sexp(al_sym("hp-get"))),
                  sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                  sexp(
                    al_sym("r32"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">="), al_sym("n"), int64_t{256}),
                        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur0"), int64_t{7}), int64_t{0})
                      ),
                      sexp(al_sym("and"), sexp(al_sym("+"), al_sym("cur0"), int64_t{16}), int64_t{31}),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("pad"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("r32"), int64_t{0}),
                      int64_t{0},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("r32"), int64_t{24}),
                        int64_t{40},
                        sexp(al_sym("-"), int64_t{32}, al_sym("r32"))
                      )
                    )
                  ),
                  sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur0"), al_sym("pad"))),
                  sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), al_sym("cur"), al_sym("cur0")),
                    sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                    sexp(al_sym("u>"), al_sym("nxt"), al_sym("lim"))
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_u8_vec_make_slow",
                    al_sym("n"),
                    sexp(al_sym("i64->val"), al_sym("wi"))
                  )
                ),
                sexp(al_sym("hp-set"), al_sym("nxt")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("pad"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("fp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur0")))),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("fp"),
                      int64_t{0},
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("pad"), int64_t{8}), int64_t{248})
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fp"), int64_t{8}, int64_t{0})
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    int64_t{0},
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{248})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("w64"),
                          al_sym("i64"),
                          sexp(al_sym("*"), al_sym("bv"), int64_t{72340172838076673LL})
                        ),
                        sexp(
                          al_sym("dp"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
                        ),
                        sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{3})),
                        sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{7}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("rem"), int64_t{0}),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("dp"),
                          sexp(al_sym("shl"), al_sym("nw"), int64_t{3}),
                          sexp(
                            al_sym("and"),
                            al_sym("w64"),
                            sexp(
                              al_sym("-"),
                              sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("shl"), al_sym("rem"), int64_t{3})),
                              int64_t{1}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">="), al_sym("nw"), int64_t{24}),
                        sexp(
                          al_sym("tailcall"),
                          "rt_w1x_fill64",
                          al_sym("dp"),
                          al_sym("nw"),
                          al_sym("w64"),
                          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("q"), al_sym("i64"), al_sym("nw"))),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym(">="), al_sym("q"), int64_t{4}),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w64")),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("w64")),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("w64")),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("w64")),
                          sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
                          sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("-"), al_sym("q"), int64_t{4}))
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym(">"), al_sym("q"), int64_t{0}),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w64")),
                          sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
                          sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("-"), al_sym("q"), int64_t{1}))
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
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_from_list",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("lst")),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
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
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{268435456}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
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
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("n")), int64_t{7}),
                int64_t{-8}
              )
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
            sexp(al_sym("c2"), al_sym("val"), al_sym("lst")),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{248})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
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
                  al_sym("bv"),
                  al_sym("i8"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i8"),
                    sexp(al_sym("call"), "rt_w1d_val_to_u8", al_sym("el"))
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                al_sym("i"),
                int64_t{1},
                int64_t{16},
                al_sym("bv")
              ),
              sexp(al_sym("set!"), al_sym("c2"), al_sym("tl")),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_ref",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ov"), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ov"), int64_t{3})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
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
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i8"), al_sym("ov"), al_sym("i"), int64_t{1}, int64_t{11})
                    ),
                    int64_t{3}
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

/// Part 19 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_w1d_u8_vec_set_slow` .. `rt_fbip_u8_vec_copy_str` (6 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_19() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_u8_vec_set_slow",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("bv"), al_sym("i8"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
              ),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}), int64_t{1})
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
                sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("n")), int64_t{7}),
                int64_t{-8}
              )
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{8})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{8})),
            sexp(al_sym("-"), al_sym("totb"), int64_t{8})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{248})
          ),
          sexp(
            al_sym("storex"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            al_sym("i"),
            int64_t{1},
            int64_t{16},
            al_sym("bv")
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{248}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v")))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{6}),
                    sexp(al_sym("tailcall"), "rt_w1d_err_u8_rng_val"),
                    sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("bv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wv"), int64_t{3}))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("bv"), int64_t{255}),
                    sexp(al_sym("tailcall"), "rt_w1d_err_u8_rng_val")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("totb"),
                          al_sym("i64"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("n")), int64_t{7}),
                            int64_t{-8}
                          )
                        ),
                        sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                        sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                        sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u>="), al_sym("nxt"), al_sym("cur")),
                          sexp(al_sym("u<="), al_sym("nxt"), al_sym("lim"))
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("hp-set"), al_sym("nxt")),
                          sexp(
                            al_sym("memcpy"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{8})),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{8})),
                            sexp(al_sym("-"), al_sym("totb"), int64_t{8})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{0},
                            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{248})
                          ),
                          sexp(
                            al_sym("storex"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            al_sym("i"),
                            int64_t{1},
                            int64_t{16},
                            sexp(al_sym("trunc"), al_sym("i8"), al_sym("bv"))
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_u8_vec_set_slow",
                    al_sym("v"),
                    al_sym("i"),
                    sexp(al_sym("trunc"), al_sym("i8"), al_sym("bv"))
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
      "rt_fbip_u8_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_b_u8_vec_set", al_sym("v"), al_sym("idx"), al_sym("val_v"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{248}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("ns"), al_sym("ab")),
                  al_sym("ab"),
                  al_sym("ns")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("ov"), al_sym("lo")),
                  sexp(al_sym("u>="), al_sym("ov"), al_sym("ne"))
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("ab"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                  ),
                  sexp(al_sym("u<"), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                  sexp(al_sym("u>="), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                )
              ),
              sexp(al_sym("tailcall"), "rt_b_u8_vec_set", al_sym("v"), al_sym("idx"), al_sym("val_v"))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                  ),
                  sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v")))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{6}),
                      sexp(al_sym("tailcall"), "rt_w1d_err_u8_rng_val"),
                      sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("bv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wv"), int64_t{3}))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>"), al_sym("bv"), int64_t{255}),
                      sexp(al_sym("tailcall"), "rt_w1d_err_u8_rng_val")
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("ov")),
                      al_sym("i"),
                      int64_t{1},
                      int64_t{16},
                      sexp(al_sym("trunc"), al_sym("i8"), al_sym("bv"))
                    ),
                    sexp(al_sym("ret"), al_sym("v"))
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
      "rt_w1d_u8_copy_str_alloc",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("len"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("total"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("len"), int64_t{23}), int64_t{-8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("total"), int64_t{6}))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("total"))),
            sexp(
              al_sym("src"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{8})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src"), int64_t{8})),
            sexp(al_sym("-"), al_sym("total"), int64_t{8})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("obj")),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("total"), int64_t{8}), int64_t{248})
          ),
          sexp(
            al_sym("memcpy"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("obj"), int64_t{16}), al_sym("i"))
            ),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14})
            ),
            al_sym("n")
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_u8_copy_str",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("affine"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("vw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("vw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("vw")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("vw"))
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
            sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("len"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("vw")), int64_t{3})
            ),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("i"), al_sym("len")),
              sexp(al_sym("u>"), al_sym("n"), sexp(al_sym("-"), al_sym("len"), al_sym("i")))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("vw")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("affine"), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_u8_copy_str_alloc",
              sexp(al_sym("i64->val"), al_sym("vw")),
              al_sym("i"),
              sexp(al_sym("i64->val"), al_sym("ws")),
              al_sym("n")
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("vw"), int64_t{5})),
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("ns"), al_sym("ab")),
                  al_sym("ab"),
                  al_sym("ns")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("obj"), al_sym("lo")),
                  sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("ab"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                  ),
                  sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                  sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_u8_copy_str_alloc",
                sexp(al_sym("i64->val"), al_sym("vw")),
                al_sym("i"),
                sexp(al_sym("i64->val"), al_sym("ws")),
                al_sym("n")
              )
            )
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("x86-64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("n"), int64_t{64}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1f_u8_copy_short",
                  sexp(al_sym("i64->val"), al_sym("vw")),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("vw"), int64_t{11}), al_sym("i")),
                  sexp(al_sym("+"), al_sym("ws"), int64_t{14}),
                  al_sym("n")
                )
              )
            ),
            sexp(al_sym("portable"), sexp(al_sym("progn")))
          ),
          sexp(
            al_sym("memcpy"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("vw"), int64_t{11}), al_sym("i"))
            ),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14})),
            al_sym("n")
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("vw")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_copy_str",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_u8_copy_str",
        al_sym("v"),
        al_sym("off"),
        al_sym("s"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_u8_vec_copy_str",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_u8_copy_str",
        al_sym("v"),
        al_sym("off"),
        al_sym("s"),
        int64_t{1}
      )
    )
  );
}

/// Part 20 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
/// `rt_w1d_u8_sum_lanes` .. `rt_w1d_u8_vec_find_full` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_part_20() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_u8_sum_lanes",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("c"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(
            al_sym("m0f"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              int64_t{71777214294589695LL},
              sexp(al_sym("and"), al_sym("n"), int64_t{0})
            )
          ),
          sexp(al_sym("nq"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{5})),
          sexp(al_sym("tot"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("nq"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("blk"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("nq"), int64_t{64}),
                  al_sym("nq"),
                  int64_t{64}
                )
              ),
              sexp(al_sym("ln0"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("ln1"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("nq"), sexp(al_sym("-"), al_sym("nq"), al_sym("blk"))),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("blk"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("ln0"),
                  sexp(
                    al_sym("+"),
                    al_sym("ln0"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("and"), al_sym("w"), al_sym("m0f")),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{8}), al_sym("m0f"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("ln0"),
                  sexp(
                    al_sym("+"),
                    al_sym("ln0"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("and"), al_sym("w"), al_sym("m0f")),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{8}), al_sym("m0f"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{16})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("ln1"),
                  sexp(
                    al_sym("+"),
                    al_sym("ln1"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("and"), al_sym("w"), al_sym("m0f")),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{8}), al_sym("m0f"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{24})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("ln1"),
                  sexp(
                    al_sym("+"),
                    al_sym("ln1"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("and"), al_sym("w"), al_sym("m0f")),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{8}), al_sym("m0f"))
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("blk"), sexp(al_sym("-"), al_sym("blk"), int64_t{1}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("a0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("and"), al_sym("ln0"), int64_t{281470681808895LL}),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), al_sym("ln0"), int64_t{16}),
                      int64_t{281470681808895LL}
                    )
                  )
                ),
                sexp(
                  al_sym("a1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("and"), al_sym("ln1"), int64_t{281470681808895LL}),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), al_sym("ln1"), int64_t{16}),
                      int64_t{281470681808895LL}
                    )
                  )
                ),
                sexp(al_sym("aa"), al_sym("i64"), sexp(al_sym("+"), al_sym("a0"), al_sym("a1")))
              ),
              sexp(
                al_sym("set!"),
                al_sym("tot"),
                sexp(
                  al_sym("+"),
                  al_sym("tot"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("and"), al_sym("aa"), int64_t{4294967295LL}),
                    sexp(al_sym("shr"), al_sym("aa"), int64_t{32})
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
              al_sym("nw"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("n"), int64_t{3}), int64_t{3})
            ),
            sexp(al_sym("ln"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("nw"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{0})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("ln"),
                sexp(
                  al_sym("+"),
                  al_sym("ln"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("and"), al_sym("w"), al_sym("m0f")),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{8}), al_sym("m0f"))
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{8})),
            sexp(al_sym("set!"), al_sym("nw"), sexp(al_sym("-"), al_sym("nw"), int64_t{1}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("l2"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("and"), al_sym("ln"), int64_t{281470681808895LL}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("shr"), al_sym("ln"), int64_t{16}),
                    int64_t{281470681808895LL}
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("tot"),
              sexp(
                al_sym("+"),
                al_sym("tot"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("and"), al_sym("l2"), int64_t{4294967295LL}),
                  sexp(al_sym("shr"), al_sym("l2"), int64_t{32})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{7}))),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("r"), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("tot"),
              sexp(
                al_sym("+"),
                al_sym("tot"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("c"), int64_t{0})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{1})),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("-"), al_sym("r"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("tot"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_u8_vec_sum_sb",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
              int64_t{3}
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{3}), int64_t{1})
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u8_sum_lanes",
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11}),
          al_sym("n")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_sum",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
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
              int64_t{248}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_u8_vec_sum_sb", al_sym("v"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u8_sum_lanes",
          sexp(al_sym("+"), al_sym("w"), int64_t{11}),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{3})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_find",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("bv"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("bv"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_u8_vec_find_full",
            al_sym("v"),
            al_sym("bv"),
            al_sym("start")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
            sexp(al_sym("target"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3})),
            sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ws"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                  int64_t{248}
                ),
                int64_t{248}
              ),
              sexp(al_sym("u>"), al_sym("target"), int64_t{255})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_u8_vec_find_full",
              al_sym("v"),
              al_sym("bv"),
              al_sym("start")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("si"), int64_t{0}),
                sexp(al_sym(">"), al_sym("si"), al_sym("n"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_u8_vec_find_full",
                al_sym("v"),
                al_sym("bv"),
                al_sym("start")
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_find_byte_words",
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{16})),
              al_sym("si"),
              al_sym("n"),
              al_sym("target")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_u8_vec_find_full",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("bv"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val"))
      ),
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
            sexp(al_sym("call-void"), "rt_err_not_u8v", al_sym("w")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{248}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_not_u8v", al_sym("w")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("target"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1d_val_to_u8", al_sym("bv"))
              ),
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{0}),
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
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                    ),
                    int64_t{8}
                  )
                ),
                sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ws"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("si"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("si"), al_sym("n"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_prim_oob"),
                  sexp(al_sym("ret"), sexp(nullptr))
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
                    sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("n"), al_sym("si")), int64_t{3}),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("idx"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_find_byte_raw",
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5}),
                        int64_t{16}
                      ),
                      al_sym("n"),
                      al_sym("si"),
                      al_sym("target")
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Branchless 8-way bitmask+ctz range-filter & scatter-add/histogram kernels over packed vectors (pure, portable).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_filter() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_i32_filter_write",
      sexp(
        sexp(al_sym("vp"), al_sym("ptr")),
        sexp(al_sym("dst"), al_sym("ptr")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64")),
        sexp(al_sym("min_v"), al_sym("i64")),
        sexp(al_sym("span"), al_sym("i64")),
        sexp(al_sym("k_lim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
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
            sexp(
              al_sym("tailcall"),
              "rt_w1x_i32_filter_write_avx",
              al_sym("vp"),
              al_sym("dst"),
              al_sym("lo"),
              al_sym("hi"),
              al_sym("min_v"),
              sexp(al_sym("+"), al_sym("min_v"), al_sym("span")),
              al_sym("k_lim")
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), al_sym("lo")),
          sexp(al_sym("lim4"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), int64_t{3})),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("lim4")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("m0"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("u<="),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{0})
                      ),
                      al_sym("min_v")
                    ),
                    al_sym("span")
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("m1"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("u<="),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{4})
                      ),
                      al_sym("min_v")
                    ),
                    al_sym("span")
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("m2"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("u<="),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{8})
                      ),
                      al_sym("min_v")
                    ),
                    al_sym("span")
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("m3"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("u<="),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{12})
                      ),
                      al_sym("min_v")
                    ),
                    al_sym("span")
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("k_lim")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("storex"),
                  al_sym("i32"),
                  al_sym("dst"),
                  al_sym("k"),
                  int64_t{4},
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), al_sym("m0"))),
                sexp(
                  al_sym("storex"),
                  al_sym("i32"),
                  al_sym("dst"),
                  al_sym("k"),
                  int64_t{4},
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), al_sym("m1"))),
                sexp(
                  al_sym("storex"),
                  al_sym("i32"),
                  al_sym("dst"),
                  al_sym("k"),
                  int64_t{4},
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("i"), int64_t{2}))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), al_sym("m2"))),
                sexp(
                  al_sym("storex"),
                  al_sym("i32"),
                  al_sym("dst"),
                  al_sym("k"),
                  int64_t{4},
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("i"), int64_t{3}))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), al_sym("m3")))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("storex"),
                      al_sym("i32"),
                      al_sym("dst"),
                      al_sym("k"),
                      int64_t{4},
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), al_sym("i"))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m1"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("storex"),
                      al_sym("i32"),
                      al_sym("dst"),
                      al_sym("k"),
                      int64_t{4},
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m2"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("storex"),
                      al_sym("i32"),
                      al_sym("dst"),
                      al_sym("k"),
                      int64_t{4},
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("i"), int64_t{2}))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m3"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("storex"),
                      al_sym("i32"),
                      al_sym("dst"),
                      al_sym("k"),
                      int64_t{4},
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("i"), int64_t{3}))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{4}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("u<="),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{0})
                ),
                al_sym("min_v")
              ),
              al_sym("span")
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("storex"),
                al_sym("i32"),
                al_sym("dst"),
                al_sym("k"),
                int64_t{4},
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("i"))
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("k"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_i32_filter_count",
      sexp(
        sexp(al_sym("vp"), al_sym("ptr")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64")),
        sexp(al_sym("min_v"), al_sym("i64")),
        sexp(al_sym("span"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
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
            sexp(
              al_sym("tailcall"),
              "rt_w1x_i32_filter_count_avx",
              al_sym("vp"),
              al_sym("lo"),
              al_sym("hi"),
              al_sym("min_v"),
              sexp(al_sym("+"), al_sym("min_v"), al_sym("span"))
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), al_sym("lo")),
          sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), int64_t{7})),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("lim8")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("u<="),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{0})
                        ),
                        al_sym("min_v")
                      ),
                      al_sym("span")
                    ),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("u<="),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{4})
                        ),
                        al_sym("min_v")
                      ),
                      al_sym("span")
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("c1"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("u<="),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{8})
                        ),
                        al_sym("min_v")
                      ),
                      al_sym("span")
                    ),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("u<="),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{12})
                        ),
                        al_sym("min_v")
                      ),
                      al_sym("span")
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("c2"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("u<="),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{16})
                        ),
                        al_sym("min_v")
                      ),
                      al_sym("span")
                    ),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("u<="),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{20})
                        ),
                        al_sym("min_v")
                      ),
                      al_sym("span")
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("c3"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("u<="),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{24})
                        ),
                        al_sym("min_v")
                      ),
                      al_sym("span")
                    ),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("u<="),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{28})
                        ),
                        al_sym("min_v")
                      ),
                      al_sym("span")
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("k"),
              sexp(
                al_sym("+"),
                al_sym("k"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("c0"), al_sym("c1")),
                  sexp(al_sym("+"), al_sym("c2"), al_sym("c3"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d0"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("k"),
              sexp(
                al_sym("+"),
                al_sym("k"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<="), sexp(al_sym("-"), al_sym("d0"), al_sym("min_v")), al_sym("span")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), al_sym("k"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_filter_range",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("lo_v"), al_sym("val")),
        sexp(al_sym("hi_v"), al_sym("val")),
        sexp(al_sym("min_val"), al_sym("val")),
        sexp(al_sym("max_val"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("wv"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{184}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("wv"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wlo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lo_v"))),
            sexp(al_sym("whi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hi_v"))),
            sexp(al_sym("wmn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("min_val"))),
            sexp(al_sym("wmx"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("max_val")))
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
              al_sym("let"),
              sexp(sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")))),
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
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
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
                  sexp(al_sym("<="), al_sym("cnt"), int64_t{4096}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("sbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16416})),
                      sexp(al_sym("sbuf_i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("sbuf"))),
                      sexp(
                        al_sym("k"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_i32_filter_write",
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11})
                          ),
                          al_sym("sbuf"),
                          al_sym("lo"),
                          al_sym("hi"),
                          al_sym("mn"),
                          al_sym("span"),
                          int64_t{4104}
                        )
                      ),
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
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("k"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_i32_filter_count",
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11})
                          ),
                          al_sym("lo"),
                          al_sym("hi"),
                          al_sym("mn"),
                          al_sym("span")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("k"), int64_t{0}),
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
                              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("k"), int64_t{2})),
                              int64_t{7}
                            ),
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
                        sexp(
                          sexp(
                            al_sym("_k2"),
                            al_sym("i64"),
                            sexp(
                              al_sym("call"),
                              "rt_w1d_i32_filter_write",
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11})
                              ),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
                              al_sym("lo"),
                              al_sym("hi"),
                              al_sym("mn"),
                              al_sym("span"),
                              al_sym("k")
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
          )
        )
      )
    )
  );
}

/// Selection-vector f64 filter, dense i32 histogram, and f64 scatter-add routines (pure, portable).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_scatter() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_filter_sel",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("sel"), al_sym("val")),
        sexp(al_sym("op_v"), al_sym("val")),
        sexp(al_sym("lo_v"), al_sym("val")),
        sexp(al_sym("hi_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sel"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("op_v")))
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
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("op"), int64_t{0}),
              sexp(al_sym(">"), al_sym("op"), int64_t{2})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("lo"),
                al_sym("f64"),
                sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("lo_v"))
              ),
              sexp(
                al_sym("hi"),
                al_sym("f64"),
                sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("hi_v"))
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
                al_sym("sn"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("sel"))),
                  int64_t{3}
                )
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
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sn"), int64_t{0}),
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
                  sexp(al_sym("lim4"), al_sym("i64"), sexp(al_sym("-"), al_sym("sn"), int64_t{3})),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("j"), al_sym("lim4")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("r0"),
                            al_sym("i64"),
                            sexp(
                              al_sym("sext"),
                              al_sym("i64"),
                              sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("j"), int64_t{4}, int64_t{0})
                            )
                          ),
                          sexp(
                            al_sym("r1"),
                            al_sym("i64"),
                            sexp(
                              al_sym("sext"),
                              al_sym("i64"),
                              sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("j"), int64_t{4}, int64_t{4})
                            )
                          ),
                          sexp(
                            al_sym("r2"),
                            al_sym("i64"),
                            sexp(
                              al_sym("sext"),
                              al_sym("i64"),
                              sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("j"), int64_t{4}, int64_t{8})
                            )
                          ),
                          sexp(
                            al_sym("r3"),
                            al_sym("i64"),
                            sexp(
                              al_sym("sext"),
                              al_sym("i64"),
                              sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("j"), int64_t{4}, int64_t{12})
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("u>="), al_sym("r0"), al_sym("vn")),
                            sexp(al_sym("u>="), al_sym("r1"), al_sym("vn")),
                            sexp(al_sym("u>="), al_sym("r2"), al_sym("vn")),
                            sexp(al_sym("u>="), al_sym("r3"), al_sym("vn"))
                          ),
                          sexp(al_sym("tailcall"), "rt_prim_oob_val")
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("x0"),
                              al_sym("f64"),
                              sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r0"), int64_t{8}, int64_t{0})
                            ),
                            sexp(
                              al_sym("x1"),
                              al_sym("f64"),
                              sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r1"), int64_t{8}, int64_t{0})
                            ),
                            sexp(
                              al_sym("x2"),
                              al_sym("f64"),
                              sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r2"), int64_t{8}, int64_t{0})
                            ),
                            sexp(
                              al_sym("x3"),
                              al_sym("f64"),
                              sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r3"), int64_t{8}, int64_t{0})
                            )
                          ),
                          sexp(
                            al_sym("storex"),
                            al_sym("i32"),
                            al_sym("sbuf"),
                            al_sym("k"),
                            int64_t{4},
                            int64_t{0},
                            sexp(al_sym("trunc"), al_sym("i32"), al_sym("r0"))
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("k"),
                            sexp(
                              al_sym("+"),
                              al_sym("k"),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f>="), al_sym("x0"), al_sym("lo")),
                                  int64_t{1},
                                  int64_t{0}
                                ),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f<="), al_sym("x0"), al_sym("hi")),
                                  int64_t{1},
                                  int64_t{0}
                                )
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
                            sexp(al_sym("trunc"), al_sym("i32"), al_sym("r1"))
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("k"),
                            sexp(
                              al_sym("+"),
                              al_sym("k"),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f>="), al_sym("x1"), al_sym("lo")),
                                  int64_t{1},
                                  int64_t{0}
                                ),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f<="), al_sym("x1"), al_sym("hi")),
                                  int64_t{1},
                                  int64_t{0}
                                )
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
                            sexp(al_sym("trunc"), al_sym("i32"), al_sym("r2"))
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("k"),
                            sexp(
                              al_sym("+"),
                              al_sym("k"),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f>="), al_sym("x2"), al_sym("lo")),
                                  int64_t{1},
                                  int64_t{0}
                                ),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f<="), al_sym("x2"), al_sym("hi")),
                                  int64_t{1},
                                  int64_t{0}
                                )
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
                            sexp(al_sym("trunc"), al_sym("i32"), al_sym("r3"))
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("k"),
                            sexp(
                              al_sym("+"),
                              al_sym("k"),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f>="), al_sym("x3"), al_sym("lo")),
                                  int64_t{1},
                                  int64_t{0}
                                ),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f<="), al_sym("x3"), al_sym("hi")),
                                  int64_t{1},
                                  int64_t{0}
                                )
                              )
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{4}))
                        )
                      )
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
                              al_sym("f64"),
                              sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r"), int64_t{8}, int64_t{0})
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
                                al_sym("and"),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f>="), al_sym("x"), al_sym("lo")),
                                  int64_t{1},
                                  int64_t{0}
                                ),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f<="), al_sym("x"), al_sym("hi")),
                                  int64_t{1},
                                  int64_t{0}
                                )
                              )
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{1}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("j"), al_sym("lim4")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("r0"),
                              al_sym("i64"),
                              sexp(
                                al_sym("sext"),
                                al_sym("i64"),
                                sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("j"), int64_t{4}, int64_t{0})
                              )
                            ),
                            sexp(
                              al_sym("r1"),
                              al_sym("i64"),
                              sexp(
                                al_sym("sext"),
                                al_sym("i64"),
                                sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("j"), int64_t{4}, int64_t{4})
                              )
                            ),
                            sexp(
                              al_sym("r2"),
                              al_sym("i64"),
                              sexp(
                                al_sym("sext"),
                                al_sym("i64"),
                                sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("j"), int64_t{4}, int64_t{8})
                              )
                            ),
                            sexp(
                              al_sym("r3"),
                              al_sym("i64"),
                              sexp(
                                al_sym("sext"),
                                al_sym("i64"),
                                sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("j"), int64_t{4}, int64_t{12})
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("u>="), al_sym("r0"), al_sym("vn")),
                              sexp(al_sym("u>="), al_sym("r1"), al_sym("vn")),
                              sexp(al_sym("u>="), al_sym("r2"), al_sym("vn")),
                              sexp(al_sym("u>="), al_sym("r3"), al_sym("vn"))
                            ),
                            sexp(al_sym("tailcall"), "rt_prim_oob_val")
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("x0"),
                                al_sym("f64"),
                                sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r0"), int64_t{8}, int64_t{0})
                              ),
                              sexp(
                                al_sym("x1"),
                                al_sym("f64"),
                                sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r1"), int64_t{8}, int64_t{0})
                              ),
                              sexp(
                                al_sym("x2"),
                                al_sym("f64"),
                                sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r2"), int64_t{8}, int64_t{0})
                              ),
                              sexp(
                                al_sym("x3"),
                                al_sym("f64"),
                                sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r3"), int64_t{8}, int64_t{0})
                              )
                            ),
                            sexp(
                              al_sym("storex"),
                              al_sym("i32"),
                              al_sym("sbuf"),
                              al_sym("k"),
                              int64_t{4},
                              int64_t{0},
                              sexp(al_sym("trunc"), al_sym("i32"), al_sym("r0"))
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("k"),
                              sexp(
                                al_sym("+"),
                                al_sym("k"),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f<"), al_sym("x0"), al_sym("hi")),
                                  int64_t{1},
                                  int64_t{0}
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
                              sexp(al_sym("trunc"), al_sym("i32"), al_sym("r1"))
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("k"),
                              sexp(
                                al_sym("+"),
                                al_sym("k"),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f<"), al_sym("x1"), al_sym("hi")),
                                  int64_t{1},
                                  int64_t{0}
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
                              sexp(al_sym("trunc"), al_sym("i32"), al_sym("r2"))
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("k"),
                              sexp(
                                al_sym("+"),
                                al_sym("k"),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f<"), al_sym("x2"), al_sym("hi")),
                                  int64_t{1},
                                  int64_t{0}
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
                              sexp(al_sym("trunc"), al_sym("i32"), al_sym("r3"))
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("k"),
                              sexp(
                                al_sym("+"),
                                al_sym("k"),
                                sexp(
                                  al_sym("select"),
                                  sexp(al_sym("f<"), al_sym("x3"), al_sym("hi")),
                                  int64_t{1},
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{4}))
                          )
                        )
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
                                al_sym("f64"),
                                sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r"), int64_t{8}, int64_t{0})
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
                                  sexp(al_sym("f<"), al_sym("x"), al_sym("hi")),
                                  int64_t{1},
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                          )
                        )
                      )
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
                              al_sym("f64"),
                              sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r"), int64_t{8}, int64_t{0})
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
                                sexp(al_sym("f>"), al_sym("x"), al_sym("lo")),
                                int64_t{1},
                                int64_t{0}
                              )
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                        )
                      )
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
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("x"),
                        al_sym("f64"),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp0"), al_sym("r"), int64_t{8}, int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("k_tot"),
                      sexp(
                        al_sym("+"),
                        al_sym("k_tot"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("op"), int64_t{0}),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f>="), al_sym("x"), al_sym("lo")),
                              int64_t{1},
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f<="), al_sym("x"), al_sym("hi")),
                              int64_t{1},
                              int64_t{0}
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("op"), int64_t{1}),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f<"), al_sym("x"), al_sym("hi")),
                              int64_t{1},
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f>"), al_sym("x"), al_sym("lo")),
                              int64_t{1},
                              int64_t{0}
                            )
                          )
                        )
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
                        al_sym("f64"),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("r"), int64_t{8}, int64_t{0})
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
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("op"), int64_t{0}),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f>="), al_sym("x"), al_sym("lo")),
                              int64_t{1},
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f<="), al_sym("x"), al_sym("hi")),
                              int64_t{1},
                              int64_t{0}
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("op"), int64_t{1}),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f<"), al_sym("x"), al_sym("hi")),
                              int64_t{1},
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f>"), al_sym("x"), al_sym("lo")),
                              int64_t{1},
                              int64_t{0}
                            )
                          )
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
  );
}

/// Dense i32 histogram and single-column f64 scatter-add routines (pure, portable).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_hist() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_hist",
      sexp(
        sexp(al_sym("idx"), al_sym("val")),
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
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{3})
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
              sexp(al_sym(">"), al_sym("hi"), al_sym("n")),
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
                sexp(al_sym("shr"), al_sym("nb"), int64_t{3})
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
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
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
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{136})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("nb")),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nb"), int64_t{0}),
              sexp(
                al_sym("memset"),
                al_sym("dp"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                sexp(al_sym("shl"), al_sym("nb"), int64_t{3})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ip"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("idx")), int64_t{11})
                  )
                ),
                sexp(al_sym("i"), al_sym("i64"), al_sym("lo")),
                sexp(al_sym("lim4"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), int64_t{3}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("lim4")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("g0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("ip"), al_sym("i"), int64_t{4}, int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("g1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("ip"), al_sym("i"), int64_t{4}, int64_t{4})
                      )
                    ),
                    sexp(
                      al_sym("g2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("ip"), al_sym("i"), int64_t{4}, int64_t{8})
                      )
                    ),
                    sexp(
                      al_sym("g3"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("ip"), al_sym("i"), int64_t{4}, int64_t{12})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("g0"), al_sym("nb")),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      al_sym("dp"),
                      al_sym("g0"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("loadx"), al_sym("i64"), al_sym("dp"), al_sym("g0"), int64_t{8}, int64_t{0}),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("g1"), al_sym("nb")),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      al_sym("dp"),
                      al_sym("g1"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("loadx"), al_sym("i64"), al_sym("dp"), al_sym("g1"), int64_t{8}, int64_t{0}),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("g2"), al_sym("nb")),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      al_sym("dp"),
                      al_sym("g2"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("loadx"), al_sym("i64"), al_sym("dp"), al_sym("g2"), int64_t{8}, int64_t{0}),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("g3"), al_sym("nb")),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      al_sym("dp"),
                      al_sym("g3"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("loadx"), al_sym("i64"), al_sym("dp"), al_sym("g3"), int64_t{8}, int64_t{0}),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{4}))
                )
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
                      al_sym("storex"),
                      al_sym("i64"),
                      al_sym("dp"),
                      al_sym("g"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("loadx"), al_sym("i64"), al_sym("dp"), al_sym("g"), int64_t{8}, int64_t{0}),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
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
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_scatter_add",
      sexp(
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("vals"), al_sym("val")),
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
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("vals"))),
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
              al_sym("nv"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{3})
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
              sexp(al_sym(">"), al_sym("hi"), al_sym("nv")),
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
                sexp(al_sym("shr"), al_sym("nb"), int64_t{3})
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
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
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
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("nb")),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nb"), int64_t{0}),
              sexp(
                al_sym("memset"),
                al_sym("dp"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                sexp(al_sym("shl"), al_sym("nb"), int64_t{3})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ip"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("idx")), int64_t{11})
                  )
                ),
                sexp(
                  al_sym("vp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("vals")), int64_t{11})
                  )
                ),
                sexp(al_sym("i"), al_sym("i64"), al_sym("lo")),
                sexp(al_sym("lim4"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), int64_t{3}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("lim4")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("g0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("ip"), al_sym("i"), int64_t{4}, int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("g1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("ip"), al_sym("i"), int64_t{4}, int64_t{4})
                      )
                    ),
                    sexp(
                      al_sym("g2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("ip"), al_sym("i"), int64_t{4}, int64_t{8})
                      )
                    ),
                    sexp(
                      al_sym("g3"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("ip"), al_sym("i"), int64_t{4}, int64_t{12})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("g0"), al_sym("nb")),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("dp"),
                      al_sym("g0"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("dp"), al_sym("g0"), int64_t{8}, int64_t{0}),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("i"), int64_t{8}, int64_t{0})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("g1"), al_sym("nb")),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("dp"),
                      al_sym("g1"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("dp"), al_sym("g1"), int64_t{8}, int64_t{0}),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("i"), int64_t{8}, int64_t{8})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("g2"), al_sym("nb")),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("dp"),
                      al_sym("g2"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("dp"), al_sym("g2"), int64_t{8}, int64_t{0}),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("i"), int64_t{8}, int64_t{16})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("g3"), al_sym("nb")),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("dp"),
                      al_sym("g3"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("dp"), al_sym("g3"), int64_t{8}, int64_t{0}),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("i"), int64_t{8}, int64_t{24})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{4}))
                )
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
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("dp"),
                      al_sym("g"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("dp"), al_sym("g"), int64_t{8}, int64_t{0}),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("i"), int64_t{8}, int64_t{0})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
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
  );
}

/// General-purpose 8-way radix hash partitioner for i64 keys + f64 payloads (pure, GC-safe, 1-mul Fibonacci hash).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_radix() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_radix_part8",
      sexp(
        sexp(al_sym("keys"), al_sym("val")),
        sexp(al_sym("vals"), al_sym("val")),
        sexp(al_sym("lo_v"), al_sym("val")),
        sexp(al_sym("hi_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("keys"))),
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("vals"))),
          sexp(al_sym("wlo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lo_v"))),
          sexp(al_sym("whi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hi_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("wk"))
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
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wlo"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("whi"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nk"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{3})
            ),
            sexp(
              al_sym("nv"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{3})
            ),
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wlo"), int64_t{3})),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("whi"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
              sexp(al_sym("<"), al_sym("hi"), al_sym("lo")),
              sexp(al_sym(">"), al_sym("hi"), al_sym("nk")),
              sexp(al_sym(">"), al_sym("hi"), al_sym("nv")),
              sexp(al_sym(">"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")), int64_t{8388608})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("n"), int64_t{4}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cnts_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{64}))
                ),
                sexp(
                  al_sym("cur_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{64}))
                )
              ),
              sexp(
                al_sym("memset"),
                sexp(al_sym("i64->ptr"), al_sym("cnts_i")),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                int64_t{64}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("kp0"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("keys")), int64_t{11})
                    )
                  ),
                  sexp(al_sym("cnts0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cnts_i"))),
                  sexp(al_sym("i"), al_sym("i64"), al_sym("lo")),
                  sexp(al_sym("lim2"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("lim2")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("k0"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i64"), al_sym("kp0"), al_sym("i"), int64_t{8}, int64_t{0})
                      ),
                      sexp(
                        al_sym("k1"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i64"), al_sym("kp0"), al_sym("i"), int64_t{8}, int64_t{8})
                      ),
                      sexp(
                        al_sym("b0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("*"),
                            sexp(al_sym("xor"), al_sym("k0"), sexp(al_sym("shr"), al_sym("k0"), int64_t{32})),
                            int64_t{-7046029254386353131LL}
                          ),
                          int64_t{61}
                        )
                      ),
                      sexp(
                        al_sym("b1"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("*"),
                            sexp(al_sym("xor"), al_sym("k1"), sexp(al_sym("shr"), al_sym("k1"), int64_t{32})),
                            int64_t{-7046029254386353131LL}
                          ),
                          int64_t{61}
                        )
                      )
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      al_sym("cnts0"),
                      al_sym("b0"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          al_sym("cnts0"),
                          al_sym("b0"),
                          int64_t{8},
                          int64_t{0}
                        ),
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      al_sym("cnts0"),
                      al_sym("b1"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          al_sym("cnts0"),
                          al_sym("b1"),
                          int64_t{8},
                          int64_t{0}
                        ),
                        int64_t{1}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{2}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("k"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i64"), al_sym("kp0"), al_sym("i"), int64_t{8}, int64_t{0})
                      ),
                      sexp(
                        al_sym("b"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("*"),
                            sexp(al_sym("xor"), al_sym("k"), sexp(al_sym("shr"), al_sym("k"), int64_t{32})),
                            int64_t{-7046029254386353131LL}
                          ),
                          int64_t{61}
                        )
                      )
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      al_sym("cnts0"),
                      al_sym("b"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          al_sym("cnts0"),
                          al_sym("b"),
                          int64_t{8},
                          int64_t{0}
                        ),
                        int64_t{1}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("po"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{88})),
                  sexp(al_sym("ppo"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("po")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ppo"),
                  int64_t{0},
                  sexp(al_sym("or"), sexp(al_sym("shl"), int64_t{88}, int64_t{8}), int64_t{136})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ppo"), int64_t{8}, int64_t{9}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("offs_v"),
                      al_sym("val"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("po"), int64_t{5}))
                    ),
                    sexp(
                      al_sym("tot_b"),
                      al_sym("i64"),
                      sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("acc"), al_sym("i64"), int64_t{0}),
                      sexp(al_sym("cnts1"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cnts_i"))),
                      sexp(al_sym("cur1"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_i"))),
                      sexp(al_sym("b"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("b"), int64_t{8}),
                      sexp(
                        al_sym("storex"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("po"), int64_t{16})),
                        al_sym("b"),
                        int64_t{8},
                        int64_t{0},
                        al_sym("acc")
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("i64"),
                        al_sym("cur1"),
                        al_sym("b"),
                        int64_t{8},
                        int64_t{0},
                        al_sym("acc")
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("acc"),
                        sexp(
                          al_sym("+"),
                          al_sym("acc"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            al_sym("cnts1"),
                            al_sym("b"),
                            int64_t{8},
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("po"), int64_t{16})),
                      int64_t{64},
                      al_sym("acc")
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("pk"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("tot_b"))),
                      sexp(al_sym("ppk"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pk")))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("ppk"),
                      int64_t{0},
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("tot_b"), int64_t{8}), int64_t{136})
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("ppk"), int64_t{8}, al_sym("n")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("pks_v"),
                          al_sym("val"),
                          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("pk"), int64_t{5}))
                        )
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("pv"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("tot_b"))),
                          sexp(al_sym("ppv"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pv")))
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("ppv"),
                          int64_t{0},
                          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("tot_b"), int64_t{8}), int64_t{56})
                        ),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("ppv"), int64_t{8}, al_sym("n")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("pvs_v"),
                              al_sym("val"),
                              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("pv"), int64_t{5}))
                            )
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("kp"),
                                al_sym("ptr"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("keys")), int64_t{11})
                                )
                              ),
                              sexp(
                                al_sym("vp"),
                                al_sym("ptr"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("vals")), int64_t{11})
                                )
                              ),
                              sexp(
                                al_sym("dk"),
                                al_sym("ptr"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("pks_v")), int64_t{11})
                                )
                              ),
                              sexp(
                                al_sym("dv"),
                                al_sym("ptr"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("pvs_v")), int64_t{11})
                                )
                              ),
                              sexp(al_sym("cur2"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_i"))),
                              sexp(al_sym("i"), al_sym("i64"), al_sym("lo")),
                              sexp(al_sym("lim2"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), int64_t{1}))
                            ),
                            sexp(
                              al_sym("while"),
                              sexp(al_sym("<"), al_sym("i"), al_sym("lim2")),
                              sexp(
                                al_sym("let*"),
                                sexp(
                                  sexp(
                                    al_sym("k0"),
                                    al_sym("i64"),
                                    sexp(al_sym("loadx"), al_sym("i64"), al_sym("kp"), al_sym("i"), int64_t{8}, int64_t{0})
                                  ),
                                  sexp(
                                    al_sym("k1"),
                                    al_sym("i64"),
                                    sexp(al_sym("loadx"), al_sym("i64"), al_sym("kp"), al_sym("i"), int64_t{8}, int64_t{8})
                                  ),
                                  sexp(
                                    al_sym("v0"),
                                    al_sym("f64"),
                                    sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("i"), int64_t{8}, int64_t{0})
                                  ),
                                  sexp(
                                    al_sym("v1"),
                                    al_sym("f64"),
                                    sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("i"), int64_t{8}, int64_t{8})
                                  ),
                                  sexp(
                                    al_sym("b0"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("shr"),
                                      sexp(
                                        al_sym("*"),
                                        sexp(al_sym("xor"), al_sym("k0"), sexp(al_sym("shr"), al_sym("k0"), int64_t{32})),
                                        int64_t{-7046029254386353131LL}
                                      ),
                                      int64_t{61}
                                    )
                                  ),
                                  sexp(
                                    al_sym("b1"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("shr"),
                                      sexp(
                                        al_sym("*"),
                                        sexp(al_sym("xor"), al_sym("k1"), sexp(al_sym("shr"), al_sym("k1"), int64_t{32})),
                                        int64_t{-7046029254386353131LL}
                                      ),
                                      int64_t{61}
                                    )
                                  ),
                                  sexp(
                                    al_sym("p0"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("loadx"),
                                      al_sym("i64"),
                                      al_sym("cur2"),
                                      al_sym("b0"),
                                      int64_t{8},
                                      int64_t{0}
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("storex"),
                                  al_sym("i64"),
                                  al_sym("cur2"),
                                  al_sym("b0"),
                                  int64_t{8},
                                  int64_t{0},
                                  sexp(al_sym("+"), al_sym("p0"), int64_t{1})
                                ),
                                sexp(
                                  al_sym("storex"),
                                  al_sym("i64"),
                                  al_sym("dk"),
                                  al_sym("p0"),
                                  int64_t{8},
                                  int64_t{0},
                                  al_sym("k0")
                                ),
                                sexp(
                                  al_sym("storex"),
                                  al_sym("f64"),
                                  al_sym("dv"),
                                  al_sym("p0"),
                                  int64_t{8},
                                  int64_t{0},
                                  al_sym("v0")
                                ),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("p1"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i64"),
                                        al_sym("cur2"),
                                        al_sym("b1"),
                                        int64_t{8},
                                        int64_t{0}
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("storex"),
                                    al_sym("i64"),
                                    al_sym("cur2"),
                                    al_sym("b1"),
                                    int64_t{8},
                                    int64_t{0},
                                    sexp(al_sym("+"), al_sym("p1"), int64_t{1})
                                  ),
                                  sexp(
                                    al_sym("storex"),
                                    al_sym("i64"),
                                    al_sym("dk"),
                                    al_sym("p1"),
                                    int64_t{8},
                                    int64_t{0},
                                    al_sym("k1")
                                  ),
                                  sexp(
                                    al_sym("storex"),
                                    al_sym("f64"),
                                    al_sym("dv"),
                                    al_sym("p1"),
                                    int64_t{8},
                                    int64_t{0},
                                    al_sym("v1")
                                  )
                                ),
                                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{2}))
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
                              sexp(
                                al_sym("let*"),
                                sexp(
                                  sexp(
                                    al_sym("k"),
                                    al_sym("i64"),
                                    sexp(al_sym("loadx"), al_sym("i64"), al_sym("kp"), al_sym("i"), int64_t{8}, int64_t{0})
                                  ),
                                  sexp(
                                    al_sym("b"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("shr"),
                                      sexp(
                                        al_sym("*"),
                                        sexp(al_sym("xor"), al_sym("k"), sexp(al_sym("shr"), al_sym("k"), int64_t{32})),
                                        int64_t{-7046029254386353131LL}
                                      ),
                                      int64_t{61}
                                    )
                                  ),
                                  sexp(
                                    al_sym("pos"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("loadx"),
                                      al_sym("i64"),
                                      al_sym("cur2"),
                                      al_sym("b"),
                                      int64_t{8},
                                      int64_t{0}
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("storex"),
                                  al_sym("i64"),
                                  al_sym("cur2"),
                                  al_sym("b"),
                                  int64_t{8},
                                  int64_t{0},
                                  sexp(al_sym("+"), al_sym("pos"), int64_t{1})
                                ),
                                sexp(
                                  al_sym("storex"),
                                  al_sym("i64"),
                                  al_sym("dk"),
                                  al_sym("pos"),
                                  int64_t{8},
                                  int64_t{0},
                                  al_sym("k")
                                ),
                                sexp(
                                  al_sym("storex"),
                                  al_sym("f64"),
                                  al_sym("dv"),
                                  al_sym("pos"),
                                  int64_t{8},
                                  int64_t{0},
                                  sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("i"), int64_t{8}, int64_t{0})
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("tail_v"),
                                al_sym("val"),
                                sexp(al_sym("call"), "rt_b_cons", al_sym("pks_v"), al_sym("pvs_v"))
                              )
                            ),
                            sexp(
                              al_sym("ret"),
                              sexp(al_sym("call"), "rt_b_cons", al_sym("offs_v"), al_sym("tail_v"))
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
      )
    )
  );
}

/// General-purpose conditional 2-column dense key packer, open-addressing hash-sum, and count-distinct-sel.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_hash() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_pack_cond",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("sh_v"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val")),
        sexp(al_sym("lo_v"), al_sym("val")),
        sexp(al_sym("hi_v"), al_sym("val")),
        sexp(al_sym("disc_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cv")))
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
              int64_t{184}
            ),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            ),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wc"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wc")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("wa"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wsh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sh_v"))),
            sexp(al_sym("wlo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lo_v"))),
            sexp(al_sym("whi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hi_v"))),
            sexp(al_sym("wds"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("disc_v")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wsh"), int64_t{7}), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wlo"), int64_t{7}), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("whi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wds"), int64_t{7}), int64_t{0})
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
              ),
              sexp(
                al_sym("nb"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
              ),
              sexp(
                al_sym("nc"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wc")), int64_t{3})
              ),
              sexp(al_sym("sh"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wsh"), int64_t{3})),
              sexp(al_sym("mn"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wlo"), int64_t{3})),
              sexp(al_sym("mx"), al_sym("i64"), sexp(al_sym("sar"), al_sym("whi"), int64_t{3})),
              sexp(al_sym("disc"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wds"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("n"), al_sym("nb")),
                sexp(al_sym("!="), al_sym("n"), al_sym("nc")),
                sexp(al_sym("<"), al_sym("sh"), int64_t{0}),
                sexp(al_sym(">"), al_sym("sh"), int64_t{30}),
                sexp(al_sym(">"), al_sym("mn"), al_sym("mx")),
                sexp(al_sym("<"), al_sym("disc"), int64_t{-2147483648}),
                sexp(al_sym(">"), al_sym("disc"), int64_t{2147483647})
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("n"), int64_t{5}))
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
                      sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{2})),
                      int64_t{7}
                    ),
                    int64_t{-8}
                  )
                ),
                sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
                sexp(
                  al_sym("ap"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{11})
                  )
                ),
                sexp(
                  al_sym("bp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{11})
                  )
                ),
                sexp(
                  al_sym("cp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("cv")), int64_t{11})
                  )
                ),
                sexp(
                  al_sym("dp"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
                ),
                sexp(al_sym("span"), al_sym("i64"), sexp(al_sym("-"), al_sym("mx"), al_sym("mn"))),
                sexp(
                  al_sym("bmask"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("shl"), int64_t{1}, al_sym("sh")), int64_t{1})
                ),
                sexp(
                  al_sym("alim"),
                  al_sym("i64"),
                  sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("-"), int64_t{31}, al_sym("sh")))
                ),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{184})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("n"), int64_t{0}),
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
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("c"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("cp"), al_sym("i"), int64_t{4}, int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("av"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("ap"), al_sym("i"), int64_t{4}, int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("bv"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("bp"), al_sym("i"), int64_t{4}, int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("in_r"),
                      al_sym("i64"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<="), sexp(al_sym("-"), al_sym("c"), al_sym("mn")), al_sym("span")),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("in_r"), int64_t{0}),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("u>="), al_sym("av"), al_sym("alim")),
                        sexp(al_sym("u>"), al_sym("bv"), al_sym("bmask"))
                      )
                    ),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("pk"),
                        al_sym("i64"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("shl"), al_sym("av"), al_sym("sh")),
                          sexp(al_sym("and"), al_sym("bv"), al_sym("bmask"))
                        )
                      ),
                      sexp(
                        al_sym("outv"),
                        al_sym("i64"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("!="), al_sym("in_r"), int64_t{0}),
                          al_sym("pk"),
                          al_sym("disc")
                        )
                      )
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("i32"),
                      al_sym("dp"),
                      al_sym("i"),
                      int64_t{4},
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), al_sym("outv"))
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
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
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_cdist_run",
      sexp(
        sexp(al_sym("kp"), al_sym("ptr")),
        sexp(al_sym("sp"), al_sym("ptr")),
        sexp(al_sym("hkp"), al_sym("ptr")),
        sexp(al_sym("j_in"), al_sym("i64")),
        sexp(al_sym("ctx"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("j"), al_sym("i64"), al_sym("j_in")),
          sexp(
            al_sym("nk"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{0})
          ),
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{8})
          ),
          sexp(
            al_sym("mask"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{16})
          ),
          sexp(
            al_sym("salt"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{24})
          ),
          sexp(
            al_sym("used"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{32})
          ),
          sexp(
            al_sym("lim"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mask"), int64_t{33554431}),
              sexp(al_sym("+"), al_sym("mask"), int64_t{2}),
              sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("mask"), int64_t{1}), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("ns")),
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
              sexp(al_sym("u>="), al_sym("r"), al_sym("nk")),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("k"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i64"), al_sym("kp"), al_sym("r"), int64_t{8}, int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("k"), int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{40}, int64_t{1}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("x0"), al_sym("i64"), sexp(al_sym("xor"), al_sym("k"), al_sym("salt"))),
                    sexp(
                      al_sym("h"),
                      al_sym("i64"),
                      sexp(
                        al_sym("*"),
                        sexp(al_sym("xor"), al_sym("x0"), sexp(al_sym("shr"), al_sym("x0"), int64_t{32})),
                        int64_t{-7046029254386353131LL}
                      )
                    ),
                    sexp(
                      al_sym("s"),
                      al_sym("i64"),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("h"), int64_t{32}), al_sym("mask"))
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("=="), int64_t{0}, int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ek"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i64"), al_sym("hkp"), al_sym("s"), int64_t{8}, int64_t{0})
                        )
                      ),
                      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ek"), al_sym("k")), sexp(al_sym("break"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("ek"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("storex"),
                            al_sym("i64"),
                            al_sym("hkp"),
                            al_sym("s"),
                            int64_t{8},
                            int64_t{0},
                            al_sym("k")
                          ),
                          sexp(al_sym("set!"), al_sym("used"), sexp(al_sym("+"), al_sym("used"), int64_t{1})),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">="), al_sym("used"), al_sym("lim")),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, al_sym("used")),
                              sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                            )
                          ),
                          sexp(al_sym("break"))
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("s"),
                        sexp(al_sym("and"), sexp(al_sym("+"), al_sym("s"), int64_t{1}), al_sym("mask"))
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, al_sym("used")),
        sexp(al_sym("ret"), al_sym("j"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_count_distinct_sel",
      sexp(sexp(al_sym("keys"), al_sym("val")), sexp(al_sym("sel"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("keys"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sel")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("wk"))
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
              al_sym("nk"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{3})
            ),
            sexp(
              al_sym("ns"),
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
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("ns"), int64_t{4}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ns"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cap"), al_sym("i64"), int64_t{1024}),
              sexp(
                al_sym("cmax"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("ns"), int64_t{262144}),
                  int64_t{1048576},
                  int64_t{8192}
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("cap"), al_sym("cmax")),
                sexp(al_sym("<"), al_sym("cap"), sexp(al_sym("+"), al_sym("ns"), al_sym("ns")))
              ),
              sexp(al_sym("set!"), al_sym("cap"), sexp(al_sym("shl"), al_sym("cap"), int64_t{1}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hk"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_b_i64_vec_make",
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cap"), int64_t{3})),
                    sexp(al_sym("fix-word"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("ctx_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
                ),
                sexp(al_sym("salt"), al_sym("i64"), al_sym("ctx_i")),
                sexp(al_sym("used"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("j"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                int64_t{0},
                al_sym("nk")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                int64_t{8},
                al_sym("ns")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                int64_t{24},
                al_sym("salt")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                int64_t{32},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                int64_t{40},
                int64_t{0}
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), al_sym("ns")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                  int64_t{16},
                  sexp(al_sym("-"), al_sym("cap"), int64_t{1})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("j"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_cdist_run",
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("keys")), int64_t{11})
                    ),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("sel")), int64_t{11})
                    ),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("hk")), int64_t{11})
                    ),
                    al_sym("j"),
                    sexp(al_sym("i64->ptr"), al_sym("ctx_i"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("j"), int64_t{0}),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("used"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                    int64_t{32}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<"), al_sym("j"), al_sym("ns")),
                    sexp(al_sym("<"), al_sym("cap"), int64_t{33554432}),
                    sexp(al_sym(">="), sexp(al_sym("shl"), al_sym("used"), int64_t{1}), al_sym("cap"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ncap"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("<"), al_sym("cap"), int64_t{16777216}),
                            sexp(
                              al_sym(">"),
                              sexp(al_sym("udiv"), sexp(al_sym("*"), al_sym("used"), al_sym("ns")), al_sym("j")),
                              al_sym("cap")
                            )
                          ),
                          sexp(al_sym("shl"), al_sym("cap"), int64_t{2}),
                          sexp(al_sym("shl"), al_sym("cap"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_sb_charge",
                        sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("ncap"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("nmask"), al_sym("i64"), sexp(al_sym("-"), al_sym("ncap"), int64_t{1})),
                        sexp(
                          al_sym("nhk"),
                          al_sym("val"),
                          sexp(
                            al_sym("call"),
                            "rt_b_i64_vec_make",
                            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("ncap"), int64_t{3})),
                            sexp(al_sym("fix-word"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("nhkp"),
                          al_sym("ptr"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("nhk")), int64_t{11})
                          )
                        ),
                        sexp(
                          al_sym("ohkp"),
                          al_sym("ptr"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("hk")), int64_t{11})
                          )
                        ),
                        sexp(al_sym("p"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("p"), al_sym("cap")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("ek"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i64"),
                                al_sym("ohkp"),
                                al_sym("p"),
                                int64_t{8},
                                int64_t{0}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("ek"), int64_t{0}),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(al_sym("ex0"), al_sym("i64"), sexp(al_sym("xor"), al_sym("ek"), al_sym("salt"))),
                                sexp(
                                  al_sym("eh"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("*"),
                                    sexp(al_sym("xor"), al_sym("ex0"), sexp(al_sym("shr"), al_sym("ex0"), int64_t{32})),
                                    int64_t{-7046029254386353131LL}
                                  )
                                ),
                                sexp(
                                  al_sym("es"),
                                  al_sym("i64"),
                                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("eh"), int64_t{32}), al_sym("nmask"))
                                )
                              ),
                              sexp(
                                al_sym("while"),
                                sexp(
                                  al_sym("!="),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("i64"),
                                    al_sym("nhkp"),
                                    al_sym("es"),
                                    int64_t{8},
                                    int64_t{0}
                                  ),
                                  int64_t{0}
                                ),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("es"),
                                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("es"), int64_t{1}), al_sym("nmask"))
                                )
                              ),
                              sexp(
                                al_sym("storex"),
                                al_sym("i64"),
                                al_sym("nhkp"),
                                al_sym("es"),
                                int64_t{8},
                                int64_t{0},
                                al_sym("ek")
                              )
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
                      ),
                      sexp(al_sym("set!"), al_sym("hk"), al_sym("nhk")),
                      sexp(al_sym("set!"), al_sym("cap"), al_sym("ncap"))
                    )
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
                      al_sym("used"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                        int64_t{40}
                      )
                    ),
                    int64_t{3}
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

/// General-purpose dynamic open-addressing i64-key -> f64-sum hash aggregate (pure, GC-safe).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_hash_sum() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hash_sum_run",
      sexp(
        sexp(al_sym("kp"), al_sym("ptr")),
        sexp(al_sym("vp"), al_sym("ptr")),
        sexp(al_sym("hkp"), al_sym("ptr")),
        sexp(al_sym("hsp"), al_sym("ptr")),
        sexp(al_sym("i_in"), al_sym("i64")),
        sexp(al_sym("ctx"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), al_sym("i_in")),
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{0})
          ),
          sexp(
            al_sym("mask"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{8})
          ),
          sexp(
            al_sym("salt"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{16})
          ),
          sexp(
            al_sym("used"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{24})
          ),
          sexp(
            al_sym("lim"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mask"), int64_t{33554431}),
              sexp(al_sym("+"), al_sym("mask"), int64_t{2}),
              sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("mask"), int64_t{1}), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(al_sym("loadx"), al_sym("i64"), al_sym("kp"), al_sym("i"), int64_t{8}, int64_t{0})
              ),
              sexp(
                al_sym("xv"),
                al_sym("f64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("vp"), al_sym("i"), int64_t{8}, int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{32}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, int64_t{1}),
                  sexp(al_sym("store"), al_sym("f64"), al_sym("ctx"), int64_t{40}, al_sym("xv"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("f64"),
                  al_sym("ctx"),
                  int64_t{40},
                  sexp(
                    al_sym("fadd"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("ctx"), int64_t{40}),
                    al_sym("xv")
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("x0"), al_sym("i64"), sexp(al_sym("xor"), al_sym("k"), al_sym("salt"))),
                  sexp(
                    al_sym("h"),
                    al_sym("i64"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("xor"), al_sym("x0"), sexp(al_sym("shr"), al_sym("x0"), int64_t{32})),
                      int64_t{-7046029254386353131LL}
                    )
                  ),
                  sexp(
                    al_sym("s"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("h"), int64_t{32}), al_sym("mask"))
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), int64_t{0}, int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ek"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i64"), al_sym("hkp"), al_sym("s"), int64_t{8}, int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("ek"), al_sym("k")),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("storex"),
                          al_sym("f64"),
                          al_sym("hsp"),
                          al_sym("s"),
                          int64_t{8},
                          int64_t{0},
                          sexp(
                            al_sym("fadd"),
                            sexp(al_sym("loadx"), al_sym("f64"), al_sym("hsp"), al_sym("s"), int64_t{8}, int64_t{0}),
                            al_sym("xv")
                          )
                        ),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("ek"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("storex"),
                          al_sym("i64"),
                          al_sym("hkp"),
                          al_sym("s"),
                          int64_t{8},
                          int64_t{0},
                          al_sym("k")
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("f64"),
                          al_sym("hsp"),
                          al_sym("s"),
                          int64_t{8},
                          int64_t{0},
                          al_sym("xv")
                        ),
                        sexp(al_sym("set!"), al_sym("used"), sexp(al_sym("+"), al_sym("used"), int64_t{1})),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">="), al_sym("used"), al_sym("lim")),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, al_sym("used")),
                            sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                          )
                        ),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("s"),
                      sexp(al_sym("and"), sexp(al_sym("+"), al_sym("s"), int64_t{1}), al_sym("mask"))
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, al_sym("used")),
        sexp(al_sym("ret"), al_sym("i"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_hash_sum",
      sexp(
        sexp(al_sym("keys"), al_sym("val")),
        sexp(al_sym("vals"), al_sym("val")),
        sexp(al_sym("lo_v"), al_sym("val")),
        sexp(al_sym("hi_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("keys"))),
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("vals"))),
          sexp(al_sym("wlo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lo_v"))),
          sexp(al_sym("whi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hi_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("wk"))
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
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wlo"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("whi"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nk"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{3})
            ),
            sexp(
              al_sym("nv"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{3})
            ),
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wlo"), int64_t{3})),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("whi"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
              sexp(al_sym("<"), al_sym("hi"), al_sym("lo")),
              sexp(al_sym(">"), al_sym("hi"), al_sym("nk")),
              sexp(al_sym(">"), al_sym("hi"), al_sym("nv"))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("n"), int64_t{4}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("cap"), al_sym("i64"), int64_t{1024}),
                sexp(
                  al_sym("cmax"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("n"), int64_t{262144}),
                    int64_t{524288},
                    int64_t{8192}
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("cap"), al_sym("cmax")),
                  sexp(al_sym("<"), al_sym("cap"), al_sym("n"))
                ),
                sexp(al_sym("set!"), al_sym("cap"), sexp(al_sym("shl"), al_sym("cap"), int64_t{1}))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("hk"),
                    al_sym("val"),
                    sexp(
                      al_sym("call"),
                      "rt_b_i64_vec_make",
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cap"), int64_t{3})),
                      sexp(al_sym("fix-word"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("htot"),
                    al_sym("i64"),
                    sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("cap"), int64_t{3}))
                  ),
                  sexp(al_sym("hsp0"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("htot")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("hsp0")),
                  int64_t{0},
                  sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("htot"), int64_t{8}), int64_t{56})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("hsp0")),
                  int64_t{8},
                  al_sym("cap")
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("hs"),
                      al_sym("val"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hsp0"), int64_t{5}))
                    ),
                    sexp(
                      al_sym("ctx_i"),
                      al_sym("i64"),
                      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
                    ),
                    sexp(al_sym("salt"), al_sym("i64"), al_sym("ctx_i")),
                    sexp(al_sym("used"), al_sym("i64"), int64_t{0}),
                    sexp(al_sym("i"), al_sym("i64"), al_sym("lo"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                    int64_t{0},
                    al_sym("hi")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                    int64_t{16},
                    al_sym("salt")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                    int64_t{24},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                    int64_t{32},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("f64"),
                    sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                    int64_t{40},
                    sexp(al_sym("bits->f64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                      int64_t{8},
                      sexp(al_sym("-"), al_sym("cap"), int64_t{1})
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("i"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_hash_sum_run",
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("keys")), int64_t{11})
                        ),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("vals")), int64_t{11})
                        ),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("hk")), int64_t{11})
                        ),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("hs")), int64_t{11})
                        ),
                        al_sym("i"),
                        sexp(al_sym("i64->ptr"), al_sym("ctx_i"))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("used"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                        int64_t{24}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
                        sexp(al_sym("<"), al_sym("cap"), int64_t{33554432}),
                        sexp(al_sym(">="), sexp(al_sym("shl"), al_sym("used"), int64_t{1}), al_sym("cap"))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("ncap"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("<"), al_sym("cap"), int64_t{16777216}),
                                sexp(
                                  al_sym(">"),
                                  sexp(
                                    al_sym("udiv"),
                                    sexp(al_sym("*"), al_sym("used"), al_sym("n")),
                                    sexp(al_sym("-"), al_sym("i"), al_sym("lo"))
                                  ),
                                  al_sym("cap")
                                )
                              ),
                              sexp(al_sym("shl"), al_sym("cap"), int64_t{2}),
                              sexp(al_sym("shl"), al_sym("cap"), int64_t{1})
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                          sexp(
                            al_sym("call-void"),
                            "rt_w1d_sb_charge",
                            sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("ncap"), int64_t{3}))
                          )
                        ),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(al_sym("nmask"), al_sym("i64"), sexp(al_sym("-"), al_sym("ncap"), int64_t{1})),
                            sexp(
                              al_sym("nhk"),
                              al_sym("val"),
                              sexp(
                                al_sym("call"),
                                "rt_b_i64_vec_make",
                                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("ncap"), int64_t{3})),
                                sexp(al_sym("fix-word"), int64_t{0})
                              )
                            ),
                            sexp(
                              al_sym("ntot"),
                              al_sym("i64"),
                              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("ncap"), int64_t{3}))
                            ),
                            sexp(al_sym("np0"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("ntot")))
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("np0")),
                            int64_t{0},
                            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("ntot"), int64_t{8}), int64_t{56})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("np0")),
                            int64_t{8},
                            al_sym("ncap")
                          ),
                          sexp(
                            al_sym("let*"),
                            sexp(
                              sexp(
                                al_sym("nhs"),
                                al_sym("val"),
                                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("np0"), int64_t{5}))
                              ),
                              sexp(
                                al_sym("nhkp"),
                                al_sym("ptr"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("nhk")), int64_t{11})
                                )
                              ),
                              sexp(
                                al_sym("nhsp"),
                                al_sym("ptr"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("nhs")), int64_t{11})
                                )
                              ),
                              sexp(
                                al_sym("ohkp"),
                                al_sym("ptr"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("hk")), int64_t{11})
                                )
                              ),
                              sexp(
                                al_sym("ohsp"),
                                al_sym("ptr"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("hs")), int64_t{11})
                                )
                              ),
                              sexp(al_sym("p"), al_sym("i64"), int64_t{0})
                            ),
                            sexp(
                              al_sym("while"),
                              sexp(al_sym("<"), al_sym("p"), al_sym("cap")),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("ek"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("loadx"),
                                      al_sym("i64"),
                                      al_sym("ohkp"),
                                      al_sym("p"),
                                      int64_t{8},
                                      int64_t{0}
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("!="), al_sym("ek"), int64_t{0}),
                                  sexp(
                                    al_sym("let*"),
                                    sexp(
                                      sexp(
                                        al_sym("ev"),
                                        al_sym("f64"),
                                        sexp(
                                          al_sym("loadx"),
                                          al_sym("f64"),
                                          al_sym("ohsp"),
                                          al_sym("p"),
                                          int64_t{8},
                                          int64_t{0}
                                        )
                                      ),
                                      sexp(al_sym("ex0"), al_sym("i64"), sexp(al_sym("xor"), al_sym("ek"), al_sym("salt"))),
                                      sexp(
                                        al_sym("eh"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("*"),
                                          sexp(al_sym("xor"), al_sym("ex0"), sexp(al_sym("shr"), al_sym("ex0"), int64_t{32})),
                                          int64_t{-7046029254386353131LL}
                                        )
                                      ),
                                      sexp(
                                        al_sym("es"),
                                        al_sym("i64"),
                                        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("eh"), int64_t{32}), al_sym("nmask"))
                                      )
                                    ),
                                    sexp(
                                      al_sym("while"),
                                      sexp(
                                        al_sym("!="),
                                        sexp(
                                          al_sym("loadx"),
                                          al_sym("i64"),
                                          al_sym("nhkp"),
                                          al_sym("es"),
                                          int64_t{8},
                                          int64_t{0}
                                        ),
                                        int64_t{0}
                                      ),
                                      sexp(
                                        al_sym("set!"),
                                        al_sym("es"),
                                        sexp(al_sym("and"), sexp(al_sym("+"), al_sym("es"), int64_t{1}), al_sym("nmask"))
                                      )
                                    ),
                                    sexp(
                                      al_sym("storex"),
                                      al_sym("i64"),
                                      al_sym("nhkp"),
                                      al_sym("es"),
                                      int64_t{8},
                                      int64_t{0},
                                      al_sym("ek")
                                    ),
                                    sexp(
                                      al_sym("storex"),
                                      al_sym("f64"),
                                      al_sym("nhsp"),
                                      al_sym("es"),
                                      int64_t{8},
                                      int64_t{0},
                                      al_sym("ev")
                                    )
                                  )
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
                            ),
                            sexp(al_sym("set!"), al_sym("hk"), al_sym("nhk")),
                            sexp(al_sym("set!"), al_sym("hs"), al_sym("nhs")),
                            sexp(al_sym("set!"), al_sym("cap"), al_sym("ncap"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("hz"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                          int64_t{32}
                        )
                      ),
                      sexp(al_sym("total"), al_sym("i64"), sexp(al_sym("+"), al_sym("used"), al_sym("hz"))),
                      sexp(
                        al_sym("otot"),
                        al_sym("i64"),
                        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("total"), int64_t{3}))
                      ),
                      sexp(al_sym("okp0"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("otot")))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("okp0")),
                      int64_t{0},
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("otot"), int64_t{8}), int64_t{136})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("okp0")),
                      int64_t{8},
                      al_sym("total")
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("ok"),
                          al_sym("val"),
                          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("okp0"), int64_t{5}))
                        ),
                        sexp(al_sym("osp0"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("otot")))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("osp0")),
                        int64_t{0},
                        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("otot"), int64_t{8}), int64_t{56})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("osp0")),
                        int64_t{8},
                        al_sym("total")
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("os"),
                            al_sym("val"),
                            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("osp0"), int64_t{5}))
                          ),
                          sexp(
                            al_sym("okp"),
                            al_sym("ptr"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("ok")), int64_t{11})
                            )
                          ),
                          sexp(
                            al_sym("osp"),
                            al_sym("ptr"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("os")), int64_t{11})
                            )
                          ),
                          sexp(
                            al_sym("fhkp"),
                            al_sym("ptr"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("hk")), int64_t{11})
                            )
                          ),
                          sexp(
                            al_sym("fhsp"),
                            al_sym("ptr"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("hs")), int64_t{11})
                            )
                          ),
                          sexp(al_sym("p"), al_sym("i64"), int64_t{0}),
                          sexp(al_sym("dst"), al_sym("i64"), int64_t{0})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("hz"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("storex"),
                              al_sym("i64"),
                              al_sym("okp"),
                              int64_t{0},
                              int64_t{8},
                              int64_t{0},
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("storex"),
                              al_sym("f64"),
                              al_sym("osp"),
                              int64_t{0},
                              int64_t{8},
                              int64_t{0},
                              sexp(
                                al_sym("load"),
                                al_sym("f64"),
                                sexp(al_sym("i64->ptr"), al_sym("ctx_i")),
                                int64_t{40}
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("dst"), int64_t{1})
                          )
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("p"), al_sym("cap")),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("ek"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("i64"),
                                  al_sym("fhkp"),
                                  al_sym("p"),
                                  int64_t{8},
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("ek"), int64_t{0}),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("storex"),
                                  al_sym("i64"),
                                  al_sym("okp"),
                                  al_sym("dst"),
                                  int64_t{8},
                                  int64_t{0},
                                  al_sym("ek")
                                ),
                                sexp(
                                  al_sym("storex"),
                                  al_sym("f64"),
                                  al_sym("osp"),
                                  al_sym("dst"),
                                  int64_t{8},
                                  int64_t{0},
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("f64"),
                                    al_sym("fhsp"),
                                    al_sym("p"),
                                    int64_t{8},
                                    int64_t{0}
                                  )
                                ),
                                sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("+"), al_sym("dst"), int64_t{1}))
                              )
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
                        ),
                        sexp(al_sym("ret"), sexp(al_sym("call"), "rt_b_cons", al_sym("ok"), al_sym("os")))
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
  );
}

/// f64-vec-make, the f64 twin of f32-vec-make: a fast bump-allocated fill and an exact slow path.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_f64_make() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f64_vec_make_slow",
      sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("init"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}), int64_t{1})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("bits"),
            al_sym("i64"),
            sexp(al_sym("f64->bits"), sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("init")))
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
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
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("bits"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("memset"),
              al_sym("dp"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              sexp(al_sym("shl"), al_sym("n"), int64_t{3})
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1x_fill64",
          al_sym("dp"),
          al_sym("n"),
          al_sym("bits"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_make",
      sexp(sexp(al_sym("n_v"), al_sym("val")), sexp(al_sym("init"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("n"), int64_t{33554432}),
            sexp(al_sym("tailcall"), "rt_w1d_err_vsz_val", int64_t{33554432})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("tailcall"), "rt_w1d_f64_vec_make_slow", al_sym("n"), al_sym("init"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("init"))),
              sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("wi"), int64_t{7})),
              sexp(al_sym("bits"), al_sym("i64"), int64_t{0})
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
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{216}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("bits"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{3})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("bits"),
                  sexp(
                    al_sym("f64->bits"),
                    sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_f64_vec_make_slow",
                  al_sym("n"),
                  sexp(al_sym("i64->val"), al_sym("wi"))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("totb"),
                  al_sym("i64"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>="), al_sym("totb"), int64_t{1048576}),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{2})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sp"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1s_worker_slab_alloc",
                        al_sym("totb"),
                        int64_t{56},
                        al_sym("n")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("sp"), int64_t{0}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1x_fill64",
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sp"), int64_t{16})),
                      al_sym("n"),
                      al_sym("bits"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("sp"), int64_t{5}))
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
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
                    "rt_w1d_f64_vec_make_slow",
                    al_sym("n"),
                    sexp(al_sym("i64->val"), al_sym("wi"))
                  )
                ),
                sexp(al_sym("hp-set"), al_sym("nxt")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
                    sexp(
                      al_sym("dp"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    int64_t{0},
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("n"), int64_t{24}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1x_fill64",
                      al_sym("dp"),
                      al_sym("n"),
                      al_sym("bits"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("k"), al_sym("i64"), al_sym("n"))),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym(">="), al_sym("k"), int64_t{8}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("bits")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("bits")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("bits")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("bits")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{32}, al_sym("bits")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{40}, al_sym("bits")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{48}, al_sym("bits")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{56}, al_sym("bits")),
                      sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{64})),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{8}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("k"), int64_t{4}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("bits")),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("bits")),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("bits")),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("bits")),
                        sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{4}))
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("bits")),
                      sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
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

/// Returns Wave 1 Data packed typed vector routines (i64, f64, f32, i32, u8),
/// FBIP in-place mutators, and chunked arithmetic/reduction/dot/axpy kernels.
[[nodiscard]] AlVal xa_air_rt_w1d_pvec_routines() {
  return al_cons(xa_air_rt_w1d_find_byte_raw_routine(), xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_pvec_part_01(),
      xa_air_rt_w1d_pvec_part_02(),
      xa_air_rt_w1d_pvec_part_03(),
      xa_air_rt_w1d_pvec_part_04(),
      xa_air_rt_w1d_pvec_part_05(),
      xa_air_rt_w1d_pvec_part_06(),
      xa_air_rt_w1d_pvec_part_07(),
      xa_air_rt_w1d_pvec_part_08(),
      xa_air_rt_w1d_pvec_part_09(),
      xa_air_rt_w1d_pvec_f64_make(),
      xa_air_rt_w1d_pvec_part_10(),
      xa_air_rt_w1d_pvec_part_11(),
      xa_air_rt_w1d_pvec_part_12(),
      xa_air_rt_w1d_pvec_part_13(),
      xa_air_rt_w1d_pvec_part_14(),
      xa_air_rt_w1d_pvec_part_15(),
      xa_air_rt_w1d_pvec_part_16(),
      xa_air_rt_w1d_pvec_part_17(),
      xa_air_rt_w1d_pvec_part_18(),
      xa_air_rt_w1d_pvec_part_19(),
      xa_air_rt_w1d_pvec_part_20(),
      xa_air_rt_w1d_pvec_filter(),
      xa_air_rt_w1d_pvec_scatter(),
      xa_air_rt_w1d_pvec_hist(),
      xa_air_rt_w1d_pvec_radix(),
      xa_air_rt_w1d_pvec_hash(),
      xa_air_rt_w1d_pvec_hash_sum()
    )
  ));
}

