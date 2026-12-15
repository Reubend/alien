// [Alien pure view (cpp) | 28 fns, 0 structs | 0 effectful]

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

/// Part 17 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_root_split` .. `rt_w1d_map_put_root_ins` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_17() {
  return sexp(sexp(al_sym("routine"), "rt_w1d_map_put_root_split", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("h"), al_sym("i64")),
    sexp(al_sym("sflag"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("slot_idx"),
      al_sym("i64"),
      sexp(al_sym("and"), al_sym("sflag"), int64_t{31})
    ),
    sexp(
      al_sym("fbip"),
      al_sym("i64"),
      sexp(al_sym("and"), al_sym("sflag"), int64_t{65536})
    ),
    sexp(
      al_sym("rw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("el"),
      al_sym("val"),
      sexp(
        al_sym("loadx"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("rw")),
        al_sym("slot_idx"),
        int64_t{8},
        int64_t{11}
      )
    ),
    sexp(
      al_sym("pkw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("el"))),
          int64_t{7}
        )
      )
    ),
    sexp(al_sym("ptg"), al_sym("i64"), sexp(al_sym("and"), al_sym("pkw"), int64_t{7})),
    sexp(al_sym("h0"), al_sym("i64"), int64_t{0})
  ), sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ptg"), int64_t{2}), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("plen"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("u>"), al_sym("plen"), int64_t{32})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("seed"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("sn"),
          al_sym("i64"),
          sexp(
            al_sym("*"),
            sexp(al_sym("xor"), al_sym("seed"), al_sym("plen")),
            int64_t{-1800455987208640293LL}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("plen"), int64_t{8}),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("plen"), int64_t{16}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{14}
                  ),
                  al_sym("seed")
                )
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("plen"),
                    int64_t{1},
                    int64_t{6}
                  ),
                  al_sym("sn")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h0"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a0"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{14}
                  ),
                  al_sym("seed")
                )
              ),
              sexp(
                al_sym("b0"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{22}
                  ),
                  al_sym("sn")
                )
              ),
              sexp(
                al_sym("h1"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("*"), al_sym("a0"), al_sym("b0")),
                  sexp(al_sym("umulh"), al_sym("a0"), al_sym("b0"))
                )
              ),
              sexp(
                al_sym("a1"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("plen"),
                    int64_t{1},
                    int64_t{-2}
                  ),
                  al_sym("h1")
                )
              ),
              sexp(
                al_sym("b1"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("plen"),
                    int64_t{1},
                    int64_t{6}
                  ),
                  al_sym("sn")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h0"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("*"), al_sym("a1"), al_sym("b1")),
                sexp(al_sym("umulh"), al_sym("a1"), al_sym("b1"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("plen"), int64_t{4}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("pkw")),
                      int64_t{14}
                    )
                  ),
                  al_sym("seed")
                )
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("pkw")),
                      al_sym("plen"),
                      int64_t{1},
                      int64_t{10}
                    )
                  ),
                  al_sym("sn")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h0"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("plen"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                    ),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), sexp(al_sym("shr"), al_sym("plen"), int64_t{1}), int64_t{1}, int64_t{14})
                        ),
                        int64_t{8}
                      ),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), al_sym("plen"), int64_t{1}, int64_t{13})
                        ),
                        int64_t{16}
                      )
                    )
                  )
                ),
                sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("xor"), al_sym("w"), al_sym("seed")))
              ),
              sexp(
                al_sym("set!"),
                al_sym("h0"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("*"), al_sym("a"), al_sym("sn")),
                  sexp(al_sym("umulh"), al_sym("a"), al_sym("sn"))
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h0"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("*"), al_sym("seed"), al_sym("sn")),
                sexp(al_sym("umulh"), al_sym("seed"), al_sym("sn"))
              )
            )
          )
        )
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("ptg"), int64_t{3}),
    sexp(
      al_sym("set!"),
      al_sym("h0"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("pkw")),
        int64_t{13}
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("ptg"), int64_t{0}),
        sexp(al_sym("=="), al_sym("ptg"), int64_t{7})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("seed"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
              int64_t{0}
            )
          ),
          sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("pkw"), al_sym("seed"))),
          sexp(
            al_sym("y"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
              int64_t{-4658895280553007687LL}
            )
          ),
          sexp(
            al_sym("z"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
              int64_t{-7723592293110705685LL}
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("h0"),
          sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        )
      )
    )
  )), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("i0"),
        al_sym("i64"),
        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("h0"), int64_t{5}), int64_t{31})
      ),
      sexp(
        al_sym("i1"),
        al_sym("i64"),
        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("h"), int64_t{5}), int64_t{31})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("i0"), al_sym("i1")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_fbip_map_put_root_split_do",
        al_sym("m"),
        al_sym("k"),
        al_sym("v"),
        al_sym("slot_idx"),
        sexp(al_sym("or"), al_sym("i0"), sexp(al_sym("shl"), al_sym("i1"), int64_t{8}))
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_map_put_root_split_do",
        al_sym("m"),
        al_sym("k"),
        al_sym("v"),
        al_sym("slot_idx"),
        sexp(al_sym("or"), al_sym("i0"), sexp(al_sym("shl"), al_sym("i1"), int64_t{8}))
      )
    )
  ))), sexp(al_sym("routine"), "rt_w1d_map_put_root_ins", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("slot_idx"), al_sym("i64")),
    sexp(al_sym("nbmap"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("rw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("need"),
      al_sym("i64"),
      sexp(
        al_sym("+"),
        sexp(
          al_sym("shr"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
          int64_t{8}
        ),
        int64_t{56}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("u>"),
      sexp(al_sym("+"), sexp(al_sym("hp-get")), al_sym("need")),
      sexp(al_sym("hl-get"))
    ),
    sexp(al_sym("tailcall"), "rt_w1d_map_put_slow", al_sym("m"), al_sym("k"), al_sym("v"))
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
  ), sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("cur"), al_sym("need"))), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{32}, al_sym("nbmap")), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("hn_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24})),
      sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hn_p"))),
      sexp(al_sym("new_totb"), al_sym("i64"), sexp(al_sym("-"), al_sym("need"), int64_t{48})),
      sexp(
        al_sym("pre_b"),
        al_sym("i64"),
        sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{3})
      ),
      sexp(
        al_sym("sp"),
        al_sym("ptr"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("rw"), int64_t{5}))
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      al_sym("dp"),
      int64_t{0},
      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("new_totb"), int64_t{8}), int64_t{232})
    ),
    sexp(
      al_sym("store"),
      al_sym("val"),
      al_sym("dp"),
      sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")),
      sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("np"),
          al_sym("ptr"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("hn_p"), al_sym("new_totb")))
        )
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{0}, int64_t{6312}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("np"),
        int64_t{8},
        sexp(
          al_sym("+"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
            int64_t{3}
          ),
          int64_t{1}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("val"),
        al_sym("np"),
        int64_t{16},
        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("hn_p"), int64_t{5}))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">"), al_sym("pre_b"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("pre_b"), int64_t{32}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("cd"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{16})),
            sexp(al_sym("cs"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16})),
            sexp(al_sym("rem"), al_sym("i64"), al_sym("pre_b"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("rem"), int64_t{32}),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{16}
              )
            ),
            sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("dp"),
            sexp(al_sym("-"), al_sym("pre_b"), int64_t{16}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("sp"),
              sexp(al_sym("-"), al_sym("pre_b"), int64_t{16})
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("dp"),
            al_sym("pre_b"),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("sp"),
              al_sym("pre_b")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("pre_b"), int64_t{16}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              al_sym("pre_b"),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                al_sym("pre_b")
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dp"),
            int64_t{16},
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("tail_b"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("-"), al_sym("new_totb"), int64_t{24}), al_sym("pre_b"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("tail_b"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("tail_b"), int64_t{32}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cd"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")))
              ),
              sexp(
                al_sym("cs"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")))
              ),
              sexp(al_sym("rem"), al_sym("i64"), al_sym("tail_b"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("rem"), int64_t{32}),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cd"),
                int64_t{0},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("cs"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cd"),
                int64_t{16},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("cs"),
                  int64_t{16}
                )
              ),
              sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              sexp(al_sym("-"), al_sym("new_totb"), int64_t{32}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("new_totb"), int64_t{40})
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              sexp(al_sym("-"), al_sym("new_totb"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("new_totb"), int64_t{24})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("tail_b"), int64_t{16}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cd"),
                  al_sym("ptr"),
                  sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")))
                ),
                sexp(
                  al_sym("cs"),
                  al_sym("ptr"),
                  sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")))
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cd"),
                int64_t{0},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("cs"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cd"),
                sexp(al_sym("-"), al_sym("tail_b"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("cs"),
                  sexp(al_sym("-"), al_sym("tail_b"), int64_t{16})
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dp"),
              sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("sp"),
                sexp(al_sym("+"), int64_t{16}, al_sym("pre_b"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("i64->val"),
        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("hn_p"), al_sym("new_totb")), int64_t{5})
      )
    )
  )))));
}

/// Part 18 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_root_upd` .. `rt_w1d_map_put_lvl2_upd` (3 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_18() {
  return sexp(sexp(al_sym("routine"), "rt_w1d_map_put_root_upd", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("slot_idx"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("rw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("totb"),
      al_sym("i64"),
      sexp(
        al_sym("shr"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
        int64_t{8}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("u>"),
      sexp(
        al_sym("+"),
        sexp(al_sym("hp-get")),
        sexp(al_sym("+"), al_sym("totb"), int64_t{48})
      ),
      sexp(al_sym("hl-get"))
    ),
    sexp(al_sym("tailcall"), "rt_w1d_map_put_slow", al_sym("m"), al_sym("k"), al_sym("v"))
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
      sexp(
        al_sym("nxt"),
        al_sym("i64"),
        sexp(al_sym("+"), al_sym("cur"), sexp(al_sym("+"), al_sym("totb"), int64_t{48}))
      ),
      sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
    ),
    sexp(al_sym("hp-set"), al_sym("nxt")),
    sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
    sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")),
    sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("hn_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24})),
        sexp(al_sym("cd"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hn_p"))),
        sexp(
          al_sym("cs"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                  int64_t{11}
                )
              ),
              int64_t{5}
            )
          )
        ),
        sexp(al_sym("mp_new"), al_sym("i64"), sexp(al_sym("+"), al_sym("hn_p"), al_sym("totb"))),
        sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("mp_new")))
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{0}, int64_t{6312}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("np"),
        int64_t{8},
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{3}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("val"),
        al_sym("np"),
        int64_t{16},
        sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hn_p"), int64_t{5}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("totb"), int64_t{64}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("end64"), al_sym("i64"), sexp(al_sym("-"), al_sym("mp_new"), int64_t{64}))),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            sexp(al_sym("i64->ptr"), al_sym("end64")),
            int64_t{0},
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cs"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{64})
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            sexp(al_sym("i64->ptr"), al_sym("end64")),
            int64_t{16},
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cs"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{48})
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            sexp(al_sym("i64->ptr"), al_sym("end64")),
            int64_t{32},
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cs"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{32})
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            sexp(al_sym("i64->ptr"), al_sym("end64")),
            int64_t{48},
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cs"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{16})
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), sexp(al_sym("ptr->i64"), al_sym("cd")), al_sym("end64")),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{32},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{32}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{48},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{48}
              )
            ),
            sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{64}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("totb"), int64_t{32}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{32}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                sexp(al_sym("-"), al_sym("totb"), int64_t{32})
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                sexp(al_sym("-"), al_sym("totb"), int64_t{16})
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                sexp(al_sym("-"), al_sym("totb"), int64_t{16})
              )
            )
          )
        )
      ),
      sexp(
        al_sym("storex"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("hn_p")),
        al_sym("slot_idx"),
        int64_t{8},
        int64_t{16},
        sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{1}))
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("mp_new"), int64_t{5}))
      )
    )
  ))), sexp(
    al_sym("routine"),
    "rt_w1d_map_put_child_slow",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("h"), al_sym("i64")),
      sexp(al_sym("r_slot"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("root"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
            ),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("el"),
          al_sym("val"),
          sexp(
            al_sym("loadx"),
            al_sym("val"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("root")), int64_t{5})
            ),
            al_sym("r_slot"),
            int64_t{8},
            int64_t{16}
          )
        )
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("nc"), al_sym("val")), sexp(al_sym("added"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_w1d_hnode_put",
          al_sym("el"),
          sexp(al_sym("shr"), al_sym("h"), int64_t{5}),
          int64_t{5},
          al_sym("k"),
          al_sym("v")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("val->i64"), al_sym("nc")),
            sexp(al_sym("val->i64"), al_sym("el"))
          ),
          sexp(al_sym("ret"), al_sym("m"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("root2"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
                ),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("nroot"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_w1d_hnode_replace",
                al_sym("root2"),
                al_sym("r_slot"),
                al_sym("nc")
              )
            ),
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
                ),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_map_alloc",
            sexp(al_sym("+"), al_sym("cnt"), al_sym("added")),
            al_sym("nroot")
          )
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_w1d_map_put_lvl2_upd", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("slots"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("rw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("cw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("loadx"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), al_sym("rw")),
          sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
          int64_t{8},
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("need"),
      al_sym("i64"),
      sexp(
        al_sym("+"),
        sexp(
          al_sym("+"),
          sexp(
            al_sym("shr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
            int64_t{8}
          ),
          sexp(
            al_sym("shr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{-5}),
            int64_t{8}
          )
        ),
        int64_t{48}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("u>"),
      sexp(al_sym("+"), sexp(al_sym("hp-get")), al_sym("need")),
      sexp(al_sym("hl-get"))
    ),
    sexp(al_sym("tailcall"), "rt_w1d_map_put_slow", al_sym("m"), al_sym("k"), al_sym("v"))
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
  ), sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("cur"), al_sym("need"))), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("ch_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24})),
      sexp(
        al_sym("c_src"),
        al_sym("i64"),
        sexp(
          al_sym("-"),
          sexp(
            al_sym("val->i64"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                    int64_t{11}
                  )
                )
              ),
              sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
              int64_t{8},
              int64_t{11}
            )
          ),
          int64_t{5}
        )
      ),
      sexp(
        al_sym("c_totb"),
        al_sym("i64"),
        sexp(
          al_sym("shr"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("c_src")),
            int64_t{0}
          ),
          int64_t{8}
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("cd"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ch_p"))),
        sexp(al_sym("cs"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("c_src")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("c_totb"), int64_t{32}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("rem"), al_sym("i64"), al_sym("c_totb"))),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("rem"), int64_t{32}),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{16}
              )
            ),
            sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            sexp(al_sym("i64->ptr"), al_sym("ch_p")),
            sexp(al_sym("-"), al_sym("c_totb"), int64_t{32}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(al_sym("i64->ptr"), al_sym("c_src")),
              sexp(al_sym("-"), al_sym("c_totb"), int64_t{32})
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            sexp(al_sym("i64->ptr"), al_sym("ch_p")),
            sexp(al_sym("-"), al_sym("c_totb"), int64_t{16}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(al_sym("i64->ptr"), al_sym("c_src")),
              sexp(al_sym("-"), al_sym("c_totb"), int64_t{16})
            )
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("cd"),
            int64_t{0},
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cs"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("cd"),
            sexp(al_sym("-"), al_sym("c_totb"), int64_t{16}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cs"),
              sexp(al_sym("-"), al_sym("c_totb"), int64_t{16})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("storex"),
      al_sym("val"),
      sexp(al_sym("i64->ptr"), al_sym("ch_p")),
      sexp(al_sym("shr"), al_sym("slots"), int64_t{8}),
      int64_t{8},
      int64_t{16},
      sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("ch_p"), int64_t{23}))
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("rt_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("ch_p"), al_sym("c_totb"))),
        sexp(
          al_sym("r_src"),
          al_sym("i64"),
          sexp(
            al_sym("-"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                int64_t{11}
              )
            ),
            int64_t{5}
          )
        ),
        sexp(
          al_sym("r_totb"),
          al_sym("i64"),
          sexp(
            al_sym("shr"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r_src")),
              int64_t{0}
            ),
            int64_t{8}
          )
        ),
        sexp(
          al_sym("mp_new"),
          al_sym("i64"),
          sexp(al_sym("+"), al_sym("rt_p"), al_sym("r_totb"))
        ),
        sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("mp_new")))
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{0}, int64_t{6312}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("np"),
        int64_t{8},
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{3}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("val"),
        al_sym("np"),
        int64_t{16},
        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("rt_p"), int64_t{5}))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rd"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rt_p"))),
          sexp(al_sym("rs"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("r_src")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("r_totb"), int64_t{32}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("end32"), al_sym("i64"), sexp(al_sym("-"), al_sym("mp_new"), int64_t{32}))),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(al_sym("i64->ptr"), al_sym("end32")),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                sexp(al_sym("-"), al_sym("r_totb"), int64_t{32})
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(al_sym("i64->ptr"), al_sym("end32")),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                sexp(al_sym("-"), al_sym("r_totb"), int64_t{16})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), sexp(al_sym("ptr->i64"), al_sym("rd")), al_sym("end32")),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rd"),
                int64_t{0},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("rs"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rd"),
                int64_t{16},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("rs"),
                  int64_t{16}
                )
              ),
              sexp(al_sym("set!"), al_sym("rd"), sexp(al_sym("ptr+"), al_sym("rd"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("rs"), sexp(al_sym("ptr+"), al_sym("rs"), int64_t{32}))
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("rd"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("rd"),
              sexp(al_sym("-"), al_sym("r_totb"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                sexp(al_sym("-"), al_sym("r_totb"), int64_t{16})
              )
            )
          )
        )
      ),
      sexp(
        al_sym("storex"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("rt_p")),
        sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
        int64_t{8},
        int64_t{16},
        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("ch_p"), int64_t{5}))
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("mp_new"), int64_t{5}))
      )
    )
  )))));
}

/// Part 19 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_lvl2_ins`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_19() {
  return sexp(sexp(al_sym("routine"), "rt_w1d_map_put_lvl2_ins", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("slots"), al_sym("i64")),
    sexp(al_sym("nbmap"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("rw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("cw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("loadx"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), al_sym("rw")),
          sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
          int64_t{8},
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("need"),
      al_sym("i64"),
      sexp(
        al_sym("+"),
        sexp(
          al_sym("+"),
          sexp(
            al_sym("shr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
            int64_t{8}
          ),
          sexp(
            al_sym("shr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{-5}),
            int64_t{8}
          )
        ),
        int64_t{56}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("u>"),
      sexp(al_sym("+"), sexp(al_sym("hp-get")), al_sym("need")),
      sexp(al_sym("hl-get"))
    ),
    sexp(al_sym("tailcall"), "rt_w1d_map_put_slow", al_sym("m"), al_sym("k"), al_sym("v"))
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
  ), sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("cur"), al_sym("need"))), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{32}, al_sym("nbmap")), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("ch_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24})),
      sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ch_p"))),
      sexp(
        al_sym("c_src"),
        al_sym("i64"),
        sexp(
          al_sym("-"),
          sexp(
            al_sym("val->i64"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                    int64_t{11}
                  )
                )
              ),
              sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
              int64_t{8},
              int64_t{11}
            )
          ),
          int64_t{5}
        )
      ),
      sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("c_src"))),
      sexp(
        al_sym("c_old"),
        al_sym("i64"),
        sexp(
          al_sym("shr"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
          int64_t{8}
        )
      ),
      sexp(
        al_sym("pre_b"),
        al_sym("i64"),
        sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("slots"), int64_t{8}), int64_t{3})
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      al_sym("dp"),
      int64_t{0},
      sexp(
        al_sym("or"),
        sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("c_old"), int64_t{8}), int64_t{8}),
        int64_t{232}
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("val"),
      al_sym("dp"),
      sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")),
      sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("ch_p"), int64_t{23}))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">"), al_sym("pre_b"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("pre_b"), int64_t{32}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("cd"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{16})),
            sexp(al_sym("cs"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16})),
            sexp(al_sym("rem"), al_sym("i64"), al_sym("pre_b"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("rem"), int64_t{32}),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{16}
              )
            ),
            sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("dp"),
            sexp(al_sym("-"), al_sym("pre_b"), int64_t{16}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("sp"),
              sexp(al_sym("-"), al_sym("pre_b"), int64_t{16})
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("dp"),
            al_sym("pre_b"),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("sp"),
              al_sym("pre_b")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("pre_b"), int64_t{16}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              al_sym("pre_b"),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                al_sym("pre_b")
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dp"),
            int64_t{16},
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("tail_b"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("-"), al_sym("c_old"), int64_t{16}), al_sym("pre_b"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("tail_b"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("tail_b"), int64_t{32}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cd"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")))
              ),
              sexp(
                al_sym("cs"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")))
              ),
              sexp(al_sym("rem"), al_sym("i64"), al_sym("tail_b"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("rem"), int64_t{32}),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cd"),
                int64_t{0},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("cs"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cd"),
                int64_t{16},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("cs"),
                  int64_t{16}
                )
              ),
              sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              sexp(al_sym("-"), al_sym("c_old"), int64_t{24}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("c_old"), int64_t{32})
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              sexp(al_sym("-"), al_sym("c_old"), int64_t{8}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("c_old"), int64_t{16})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("tail_b"), int64_t{16}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cd"),
                  al_sym("ptr"),
                  sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")))
                ),
                sexp(
                  al_sym("cs"),
                  al_sym("ptr"),
                  sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")))
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cd"),
                int64_t{0},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("cs"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cd"),
                sexp(al_sym("-"), al_sym("tail_b"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("cs"),
                  sexp(al_sym("-"), al_sym("tail_b"), int64_t{16})
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dp"),
              sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("sp"),
                sexp(al_sym("+"), int64_t{16}, al_sym("pre_b"))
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
          al_sym("rt_p"),
          al_sym("i64"),
          sexp(al_sym("+"), al_sym("ch_p"), sexp(al_sym("+"), al_sym("c_old"), int64_t{8}))
        ),
        sexp(
          al_sym("r_src"),
          al_sym("i64"),
          sexp(
            al_sym("-"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                int64_t{11}
              )
            ),
            int64_t{5}
          )
        ),
        sexp(
          al_sym("r_totb"),
          al_sym("i64"),
          sexp(
            al_sym("shr"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r_src")),
              int64_t{0}
            ),
            int64_t{8}
          )
        ),
        sexp(
          al_sym("mp_new"),
          al_sym("i64"),
          sexp(al_sym("+"), al_sym("rt_p"), al_sym("r_totb"))
        ),
        sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("mp_new")))
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{0}, int64_t{6312}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("np"),
        int64_t{8},
        sexp(
          al_sym("+"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
            int64_t{3}
          ),
          int64_t{1}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("val"),
        al_sym("np"),
        int64_t{16},
        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("rt_p"), int64_t{5}))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rd"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rt_p"))),
          sexp(al_sym("rs"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("r_src")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("r_totb"), int64_t{32}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("end32"), al_sym("i64"), sexp(al_sym("-"), al_sym("mp_new"), int64_t{32}))),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(al_sym("i64->ptr"), al_sym("end32")),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                sexp(al_sym("-"), al_sym("r_totb"), int64_t{32})
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(al_sym("i64->ptr"), al_sym("end32")),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                sexp(al_sym("-"), al_sym("r_totb"), int64_t{16})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), sexp(al_sym("ptr->i64"), al_sym("rd")), al_sym("end32")),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rd"),
                int64_t{0},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("rs"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rd"),
                int64_t{16},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("rs"),
                  int64_t{16}
                )
              ),
              sexp(al_sym("set!"), al_sym("rd"), sexp(al_sym("ptr+"), al_sym("rd"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("rs"), sexp(al_sym("ptr+"), al_sym("rs"), int64_t{32}))
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("rd"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("rd"),
              sexp(al_sym("-"), al_sym("r_totb"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                sexp(al_sym("-"), al_sym("r_totb"), int64_t{16})
              )
            )
          )
        )
      ),
      sexp(
        al_sym("storex"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("rt_p")),
        sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
        int64_t{8},
        int64_t{16},
        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("ch_p"), int64_t{5}))
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("mp_new"), int64_t{5}))
      )
    )
  )))));
}

/// Part 20 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_lvl2_split_do` .. `rt_w1d_map_put_lvl2_split` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_20() {
  return sexp(sexp(al_sym("routine"), "rt_w1d_map_put_lvl2_split_do", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("slots"), al_sym("i64")),
    sexp(al_sym("i01"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("rw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("cw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("loadx"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), al_sym("rw")),
          sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
          int64_t{8},
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("need"),
      al_sym("i64"),
      sexp(
        al_sym("+"),
        sexp(
          al_sym("+"),
          sexp(
            al_sym("shr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
            int64_t{8}
          ),
          sexp(
            al_sym("shr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{-5}),
            int64_t{8}
          )
        ),
        int64_t{80}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("u>"),
      sexp(al_sym("+"), sexp(al_sym("hp-get")), al_sym("need")),
      sexp(al_sym("hl-get"))
    ),
    sexp(al_sym("tailcall"), "rt_w1d_map_put_slow", al_sym("m"), al_sym("k"), al_sym("v"))
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
  ), sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("cur"), al_sym("need"))), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")), sexp(al_sym("let*"), sexp(
    sexp(al_sym("i0"), al_sym("i64"), sexp(al_sym("and"), al_sym("i01"), int64_t{31})),
    sexp(al_sym("i1"), al_sym("i64"), sexp(al_sym("shr"), al_sym("i01"), int64_t{8})),
    sexp(
      al_sym("bt"),
      al_sym("ptr"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
    ),
    sexp(
      al_sym("cbm"),
      al_sym("i64"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(al_sym("loadx"), al_sym("i32"), al_sym("bt"), al_sym("i0"), int64_t{4}, int64_t{0})
        ),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(al_sym("loadx"), al_sym("i32"), al_sym("bt"), al_sym("i1"), int64_t{4}, int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("r_src"),
      al_sym("i64"),
      sexp(
        al_sym("-"),
        sexp(
          al_sym("val->i64"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
            int64_t{11}
          )
        ),
        int64_t{5}
      )
    ),
    sexp(
      al_sym("c_src"),
      al_sym("i64"),
      sexp(
        al_sym("-"),
        sexp(
          al_sym("val->i64"),
          sexp(
            al_sym("loadx"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("r_src")),
            sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
            int64_t{8},
            int64_t{16}
          )
        ),
        int64_t{5}
      )
    ),
    sexp(
      al_sym("old_cel"),
      al_sym("val"),
      sexp(
        al_sym("loadx"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("c_src")),
        sexp(al_sym("shr"), al_sym("slots"), int64_t{8}),
        int64_t{8},
        int64_t{16}
      )
    ),
    sexp(
      al_sym("new_pr"),
      al_sym("val"),
      sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
    )
  ), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, int64_t{8424}), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{32}, al_sym("cbm")), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("i0"), al_sym("i1")),
    sexp(
      al_sym("progn"),
      sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{40}, al_sym("old_cel")),
      sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{48}, al_sym("new_pr"))
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{40}, al_sym("new_pr")),
      sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{48}, al_sym("old_cel"))
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("ch_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{56})),
      sexp(
        al_sym("c_totb"),
        al_sym("i64"),
        sexp(
          al_sym("shr"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("c_src")),
            int64_t{0}
          ),
          int64_t{8}
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("cd"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ch_p"))),
        sexp(al_sym("cs"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("c_src")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("c_totb"), int64_t{32}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("end32"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("ch_p"), sexp(al_sym("-"), al_sym("c_totb"), int64_t{32}))
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            sexp(al_sym("i64->ptr"), al_sym("end32")),
            int64_t{0},
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cs"),
              sexp(al_sym("-"), al_sym("c_totb"), int64_t{32})
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            sexp(al_sym("i64->ptr"), al_sym("end32")),
            int64_t{16},
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cs"),
              sexp(al_sym("-"), al_sym("c_totb"), int64_t{16})
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), sexp(al_sym("ptr->i64"), al_sym("cd")), al_sym("end32")),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cd"),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("cs"),
                int64_t{16}
              )
            ),
            sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{32}))
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("cd"),
            int64_t{0},
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cs"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("cd"),
            sexp(al_sym("-"), al_sym("c_totb"), int64_t{16}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("cs"),
              sexp(al_sym("-"), al_sym("c_totb"), int64_t{16})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("storex"),
      al_sym("val"),
      sexp(al_sym("i64->ptr"), al_sym("ch_p")),
      sexp(al_sym("shr"), al_sym("slots"), int64_t{8}),
      int64_t{8},
      int64_t{16},
      sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{29}))
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("rt_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("ch_p"), al_sym("c_totb"))),
        sexp(
          al_sym("r_totb"),
          al_sym("i64"),
          sexp(
            al_sym("shr"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r_src")),
              int64_t{0}
            ),
            int64_t{8}
          )
        ),
        sexp(
          al_sym("mp_new"),
          al_sym("i64"),
          sexp(al_sym("+"), al_sym("rt_p"), al_sym("r_totb"))
        ),
        sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("mp_new")))
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{0}, int64_t{6312}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("np"),
        int64_t{8},
        sexp(
          al_sym("+"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
            int64_t{3}
          ),
          int64_t{1}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("val"),
        al_sym("np"),
        int64_t{16},
        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("rt_p"), int64_t{5}))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rd"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rt_p"))),
          sexp(al_sym("rs"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("r_src")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("r_totb"), int64_t{32}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("end32"), al_sym("i64"), sexp(al_sym("-"), al_sym("mp_new"), int64_t{32}))),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(al_sym("i64->ptr"), al_sym("end32")),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                sexp(al_sym("-"), al_sym("r_totb"), int64_t{32})
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(al_sym("i64->ptr"), al_sym("end32")),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                sexp(al_sym("-"), al_sym("r_totb"), int64_t{16})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), sexp(al_sym("ptr->i64"), al_sym("rd")), al_sym("end32")),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rd"),
                int64_t{0},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("rs"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rd"),
                int64_t{16},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("rs"),
                  int64_t{16}
                )
              ),
              sexp(al_sym("set!"), al_sym("rd"), sexp(al_sym("ptr+"), al_sym("rd"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("rs"), sexp(al_sym("ptr+"), al_sym("rs"), int64_t{32}))
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("rd"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("rd"),
              sexp(al_sym("-"), al_sym("r_totb"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("rs"),
                sexp(al_sym("-"), al_sym("r_totb"), int64_t{16})
              )
            )
          )
        )
      ),
      sexp(
        al_sym("storex"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("rt_p")),
        sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
        int64_t{8},
        int64_t{16},
        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("ch_p"), int64_t{5}))
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("mp_new"), int64_t{5}))
      )
    )
  ))))), sexp(al_sym("routine"), "rt_w1d_map_put_lvl2_split", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("h"), al_sym("i64")),
    sexp(al_sym("sflag"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("r_slot"),
      al_sym("i64"),
      sexp(al_sym("and"), al_sym("sflag"), int64_t{255})
    ),
    sexp(
      al_sym("c_slot"),
      al_sym("i64"),
      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("sflag"), int64_t{8}), int64_t{255})
    ),
    sexp(
      al_sym("fbip"),
      al_sym("i64"),
      sexp(al_sym("and"), al_sym("sflag"), int64_t{65536})
    ),
    sexp(
      al_sym("rw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("cw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("loadx"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), al_sym("rw")),
          al_sym("r_slot"),
          int64_t{8},
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("cel"),
      al_sym("val"),
      sexp(
        al_sym("loadx"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("cw")),
        al_sym("c_slot"),
        int64_t{8},
        int64_t{11}
      )
    ),
    sexp(
      al_sym("pkw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("cel"))),
          int64_t{7}
        )
      )
    ),
    sexp(al_sym("ptg"), al_sym("i64"), sexp(al_sym("and"), al_sym("pkw"), int64_t{7})),
    sexp(al_sym("h0"), al_sym("i64"), int64_t{0})
  ), sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ptg"), int64_t{2}), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("plen"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("u>"), al_sym("plen"), int64_t{32})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_put_child_slow",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h"),
          al_sym("r_slot")
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("seed"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("sn"),
          al_sym("i64"),
          sexp(
            al_sym("*"),
            sexp(al_sym("xor"), al_sym("seed"), al_sym("plen")),
            int64_t{-1800455987208640293LL}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("plen"), int64_t{8}),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("plen"), int64_t{16}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{14}
                  ),
                  al_sym("seed")
                )
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("plen"),
                    int64_t{1},
                    int64_t{6}
                  ),
                  al_sym("sn")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h0"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a0"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{14}
                  ),
                  al_sym("seed")
                )
              ),
              sexp(
                al_sym("b0"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{22}
                  ),
                  al_sym("sn")
                )
              ),
              sexp(
                al_sym("h1"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("*"), al_sym("a0"), al_sym("b0")),
                  sexp(al_sym("umulh"), al_sym("a0"), al_sym("b0"))
                )
              ),
              sexp(
                al_sym("a1"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("plen"),
                    int64_t{1},
                    int64_t{-2}
                  ),
                  al_sym("h1")
                )
              ),
              sexp(
                al_sym("b1"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("plen"),
                    int64_t{1},
                    int64_t{6}
                  ),
                  al_sym("sn")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h0"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("*"), al_sym("a1"), al_sym("b1")),
                sexp(al_sym("umulh"), al_sym("a1"), al_sym("b1"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("plen"), int64_t{4}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("pkw")),
                      int64_t{14}
                    )
                  ),
                  al_sym("seed")
                )
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("pkw")),
                      al_sym("plen"),
                      int64_t{1},
                      int64_t{10}
                    )
                  ),
                  al_sym("sn")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h0"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("plen"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                    ),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), sexp(al_sym("shr"), al_sym("plen"), int64_t{1}), int64_t{1}, int64_t{14})
                        ),
                        int64_t{8}
                      ),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), al_sym("plen"), int64_t{1}, int64_t{13})
                        ),
                        int64_t{16}
                      )
                    )
                  )
                ),
                sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("xor"), al_sym("w"), al_sym("seed")))
              ),
              sexp(
                al_sym("set!"),
                al_sym("h0"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("*"), al_sym("a"), al_sym("sn")),
                  sexp(al_sym("umulh"), al_sym("a"), al_sym("sn"))
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h0"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("*"), al_sym("seed"), al_sym("sn")),
                sexp(al_sym("umulh"), al_sym("seed"), al_sym("sn"))
              )
            )
          )
        )
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("ptg"), int64_t{3}),
    sexp(
      al_sym("set!"),
      al_sym("h0"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("pkw")),
        int64_t{13}
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("ptg"), int64_t{0}),
        sexp(al_sym("=="), al_sym("ptg"), int64_t{7})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("seed"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
              int64_t{0}
            )
          ),
          sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("pkw"), al_sym("seed"))),
          sexp(
            al_sym("y"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
              int64_t{-4658895280553007687LL}
            )
          ),
          sexp(
            al_sym("z"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
              int64_t{-7723592293110705685LL}
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("h0"),
          sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_put_child_slow",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h"),
          al_sym("r_slot")
        )
      )
    )
  )), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("i0"),
        al_sym("i64"),
        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("h0"), int64_t{10}), int64_t{31})
      ),
      sexp(
        al_sym("i1"),
        al_sym("i64"),
        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("h"), int64_t{10}), int64_t{31})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("i0"), al_sym("i1")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_put_child_slow",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h"),
          al_sym("r_slot")
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_fbip_map_put_lvl2_split_do",
        al_sym("m"),
        al_sym("k"),
        al_sym("v"),
        sexp(al_sym("and"), al_sym("sflag"), int64_t{65535}),
        sexp(al_sym("or"), al_sym("i0"), sexp(al_sym("shl"), al_sym("i1"), int64_t{8}))
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_map_put_lvl2_split_do",
        al_sym("m"),
        al_sym("k"),
        al_sym("v"),
        sexp(al_sym("and"), al_sym("sflag"), int64_t{65535}),
        sexp(al_sym("or"), al_sym("i0"), sexp(al_sym("shl"), al_sym("i1"), int64_t{8}))
      )
    )
  ))));
}

/// Part 21 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_lvl2` .. `rt_w1d_map_put_str_lvl2` (6 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_21() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_w1d_map_put_lvl2",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("h"), al_sym("i64")),
      sexp(al_sym("r_slot"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("root"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
            int64_t{11}
          )
        ),
        sexp(
          al_sym("el"),
          al_sym("val"),
          sexp(
            al_sym("loadx"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("root"))),
            al_sym("r_slot"),
            int64_t{8},
            int64_t{11}
          )
        ),
        sexp(
          al_sym("cp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el")), int64_t{5})
          )
        ),
        sexp(
          al_sym("bm"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
        ),
        sexp(
          al_sym("bit"),
          al_sym("i64"),
          sexp(
            al_sym("shl"),
            int64_t{1},
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("h"), int64_t{5}), int64_t{31})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c_slot"),
              al_sym("i64"),
              sexp(
                al_sym("popcnt"),
                sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_map_put_lvl2_ins",
            al_sym("m"),
            al_sym("k"),
            al_sym("v"),
            sexp(al_sym("or"), al_sym("r_slot"), sexp(al_sym("shl"), al_sym("c_slot"), int64_t{8})),
            sexp(al_sym("or"), al_sym("bm"), al_sym("bit"))
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("c_slot"),
            al_sym("i64"),
            sexp(
              al_sym("popcnt"),
              sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("cel"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              al_sym("cp"),
              al_sym("c_slot"),
              int64_t{8},
              int64_t{16}
            )
          ),
          sexp(al_sym("cew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cel")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cew"), int64_t{4}), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cew")), int64_t{7})
              ),
              sexp(al_sym("val->i64"), al_sym("k"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("cew")),
                    int64_t{15}
                  )
                ),
                sexp(al_sym("val->i64"), al_sym("v"))
              ),
              sexp(al_sym("ret"), al_sym("m")),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_lvl2_upd",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                sexp(al_sym("or"), al_sym("r_slot"), sexp(al_sym("shl"), al_sym("c_slot"), int64_t{8}))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_put_lvl2_split",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("h"),
              sexp(al_sym("or"), al_sym("r_slot"), sexp(al_sym("shl"), al_sym("c_slot"), int64_t{8}))
            )
          )
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_map_put_child_slow",
        al_sym("m"),
        al_sym("k"),
        al_sym("v"),
        al_sym("h"),
        al_sym("r_slot")
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_w1d_map_put_empty_slow",
    sexp(
      sexp(al_sym("h"), al_sym("i64")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("pr"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_b_cons", al_sym("k"), al_sym("v"))
        ),
        sexp(
          al_sym("hn"),
          al_sym("val"),
          sexp(
            al_sym("call"),
            "rt_w1d_hnode_mk1",
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("loadx"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32"))),
                sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                int64_t{4},
                int64_t{0}
              )
            ),
            al_sym("pr")
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_w1d_map_alloc", int64_t{1}, al_sym("hn"))
    )
  ), sexp(
    al_sym("routine"),
    "rt_w1d_map_put_h",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("h"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("root"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
            ),
            int64_t{16}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_put_empty_slow",
          al_sym("h"),
          al_sym("k"),
          al_sym("v")
        )
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("nroot"), al_sym("val")), sexp(al_sym("added"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_w1d_hnode_put",
          al_sym("root"),
          al_sym("h"),
          int64_t{0},
          al_sym("k"),
          al_sym("v")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("val->i64"), al_sym("nroot")),
            sexp(al_sym("val->i64"), al_sym("root"))
          ),
          sexp(al_sym("ret"), al_sym("m"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
                ),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_map_alloc",
            sexp(al_sym("+"), al_sym("cnt"), al_sym("added")),
            al_sym("nroot")
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_w1d_map_put_slow",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("call"), "rt_val_hash", al_sym("k")))),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_map_put_h",
        al_sym("m"),
        al_sym("k"),
        al_sym("v"),
        al_sym("h")
      )
    )
  ), sexp(al_sym("routine"), "rt_w1d_map_put_str_leaf_lvl2", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("h"), al_sym("i64")),
    sexp(al_sym("sflag"), al_sym("i64")),
    sexp(al_sym("cel"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(al_sym("cew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cel"))),
    sexp(
      al_sym("pkw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cew")), int64_t{7})
      )
    ),
    sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
    sexp(
      al_sym("fbip"),
      al_sym("i64"),
      sexp(al_sym("and"), al_sym("sflag"), int64_t{65536})
    )
  ), sexp(al_sym("if"), sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("slen"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_map_put_lvl2_split",
      al_sym("m"),
      al_sym("k"),
      al_sym("v"),
      al_sym("h"),
      al_sym("sflag")
    )
  ), sexp(al_sym("if"), sexp(al_sym("u<="), al_sym("slen"), int64_t{32}), sexp(al_sym("progn"), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
      al_sym("slen")
    ),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_map_put_lvl2_split",
      al_sym("m"),
      al_sym("k"),
      al_sym("v"),
      al_sym("h"),
      al_sym("sflag")
    )
  ), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("eq"), al_sym("i64"), int64_t{0})),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("slen"), int64_t{16}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("pkw")),
                  int64_t{14}
                ),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
              ),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("pkw")),
                  al_sym("slen"),
                  int64_t{1},
                  int64_t{6}
                ),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("kw")),
                  al_sym("slen"),
                  int64_t{1},
                  int64_t{6}
                )
              )
            ),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("eq"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{14}
                  ),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                ),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{22}
                  ),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{22})
                )
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{-2}
                  ),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("kw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{-2}
                  )
                ),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{6}
                  ),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("kw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{6}
                  )
                )
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("set!"), al_sym("eq"), int64_t{1})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{14}
                  )
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                )
              ),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{10}
                  )
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("kw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{10}
                  )
                )
              )
            ),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("eq"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("slen"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                  )
                ),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), al_sym("slen"), int64_t{1}, int64_t{13})),
                    sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), al_sym("slen"), int64_t{1}, int64_t{13}))
                  ),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), sexp(al_sym("shr"), al_sym("slen"), int64_t{1}), int64_t{1}, int64_t{14})),
                    sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), sexp(al_sym("shr"), al_sym("slen"), int64_t{1}), int64_t{1}, int64_t{14}))
                  )
                )
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("set!"), al_sym("eq"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("eq"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("cew")),
                int64_t{15}
              )
            ),
            sexp(al_sym("val->i64"), al_sym("v"))
          ),
          sexp(al_sym("ret"), al_sym("m"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cel_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("cew"), int64_t{1})),
              sexp(
                al_sym("own_lo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{4})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), al_sym("cel_i"), al_sym("own_lo")),
                sexp(al_sym("u<"), al_sym("cel_i"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cel_i")),
                  int64_t{8},
                  al_sym("k")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cel_i")),
                  int64_t{16},
                  al_sym("v")
                ),
                sexp(al_sym("ret"), al_sym("m"))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_fbip_map_put_lvl2_upd",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              sexp(al_sym("and"), al_sym("sflag"), int64_t{65535})
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_put_lvl2_upd",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          sexp(al_sym("and"), al_sym("sflag"), int64_t{65535})
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_map_put_lvl2_split",
        al_sym("m"),
        al_sym("k"),
        al_sym("v"),
        al_sym("h"),
        al_sym("sflag")
      )
    )
  ))))), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_fbip_map_put_h",
      al_sym("m"),
      al_sym("k"),
      al_sym("v"),
      al_sym("h")
    ),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_map_put_child_slow",
      al_sym("m"),
      al_sym("k"),
      al_sym("v"),
      al_sym("h"),
      sexp(al_sym("and"), al_sym("sflag"), int64_t{255})
    )
  ))), sexp(
    al_sym("routine"),
    "rt_w1d_map_put_str_lvl2",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("h"), al_sym("i64")),
      sexp(al_sym("r_slot"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("root"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
            int64_t{11}
          )
        ),
        sexp(
          al_sym("el"),
          al_sym("val"),
          sexp(
            al_sym("loadx"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("root"))),
            al_sym("r_slot"),
            int64_t{8},
            int64_t{11}
          )
        ),
        sexp(
          al_sym("cp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el")), int64_t{5})
          )
        ),
        sexp(
          al_sym("bm"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
        ),
        sexp(
          al_sym("bit"),
          al_sym("i64"),
          sexp(
            al_sym("shl"),
            int64_t{1},
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("h"), int64_t{5}), int64_t{31})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c_slot"),
              al_sym("i64"),
              sexp(
                al_sym("popcnt"),
                sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_map_put_lvl2_ins",
            al_sym("m"),
            al_sym("k"),
            al_sym("v"),
            sexp(al_sym("or"), al_sym("r_slot"), sexp(al_sym("shl"), al_sym("c_slot"), int64_t{8})),
            sexp(al_sym("or"), al_sym("bm"), al_sym("bit"))
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("c_slot"),
            al_sym("i64"),
            sexp(
              al_sym("popcnt"),
              sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("cel"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              al_sym("cp"),
              al_sym("c_slot"),
              int64_t{8},
              int64_t{16}
            )
          ),
          sexp(al_sym("cew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cel")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cew"), int64_t{4}), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cew")), int64_t{7})
              ),
              sexp(al_sym("val->i64"), al_sym("k"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("cew")),
                    int64_t{15}
                  )
                ),
                sexp(al_sym("val->i64"), al_sym("v"))
              ),
              sexp(al_sym("ret"), al_sym("m")),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_lvl2_upd",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                sexp(al_sym("or"), al_sym("r_slot"), sexp(al_sym("shl"), al_sym("c_slot"), int64_t{8}))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_put_str_leaf_lvl2",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("h"),
              sexp(al_sym("or"), al_sym("r_slot"), sexp(al_sym("shl"), al_sym("c_slot"), int64_t{8})),
              al_sym("cel")
            )
          )
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_map_put_child_slow",
        al_sym("m"),
        al_sym("k"),
        al_sym("v"),
        al_sym("h"),
        al_sym("r_slot")
      )
    )
  ));
}

/// Part 22 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_str_leaf_root` .. `rt_w1d_map_put_str_mid` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_22() {
  return sexp(sexp(al_sym("routine"), "rt_w1d_map_put_str_leaf_root", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("h"), al_sym("i64")),
    sexp(al_sym("sflag"), al_sym("i64")),
    sexp(al_sym("el"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el"))),
    sexp(
      al_sym("pkw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
      )
    ),
    sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
    sexp(
      al_sym("fbip"),
      al_sym("i64"),
      sexp(al_sym("and"), al_sym("sflag"), int64_t{65536})
    )
  ), sexp(al_sym("if"), sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("slen"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_map_put_root_split",
      al_sym("m"),
      al_sym("k"),
      al_sym("v"),
      al_sym("h"),
      al_sym("sflag")
    )
  ), sexp(al_sym("if"), sexp(al_sym("u<="), al_sym("slen"), int64_t{32}), sexp(al_sym("progn"), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
      al_sym("slen")
    ),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_map_put_root_split",
      al_sym("m"),
      al_sym("k"),
      al_sym("v"),
      al_sym("h"),
      al_sym("sflag")
    )
  ), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("eq"), al_sym("i64"), int64_t{0})),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("slen"), int64_t{16}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("pkw")),
                  int64_t{14}
                ),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
              ),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("pkw")),
                  al_sym("slen"),
                  int64_t{1},
                  int64_t{6}
                ),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("kw")),
                  al_sym("slen"),
                  int64_t{1},
                  int64_t{6}
                )
              )
            ),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("eq"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{14}
                  ),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                ),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{22}
                  ),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{22})
                )
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{-2}
                  ),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("kw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{-2}
                  )
                ),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{6}
                  ),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("kw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{6}
                  )
                )
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("set!"), al_sym("eq"), int64_t{1})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    int64_t{14}
                  )
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                )
              ),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{10}
                  )
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("kw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{10}
                  )
                )
              )
            ),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("eq"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("slen"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                  )
                ),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), al_sym("slen"), int64_t{1}, int64_t{13})),
                    sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), al_sym("slen"), int64_t{1}, int64_t{13}))
                  ),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), sexp(al_sym("shr"), al_sym("slen"), int64_t{1}), int64_t{1}, int64_t{14})),
                    sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), sexp(al_sym("shr"), al_sym("slen"), int64_t{1}), int64_t{1}, int64_t{14}))
                  )
                )
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("set!"), al_sym("eq"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("eq"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("val->i64"),
              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
            ),
            sexp(al_sym("val->i64"), al_sym("v"))
          ),
          sexp(al_sym("ret"), al_sym("m"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("el_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("ew"), int64_t{1})),
              sexp(
                al_sym("own_lo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{4})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), al_sym("el_i"), al_sym("own_lo")),
                sexp(al_sym("u<"), al_sym("el_i"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("el_i")),
                  int64_t{8},
                  al_sym("k")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("el_i")),
                  int64_t{16},
                  al_sym("v")
                ),
                sexp(al_sym("ret"), al_sym("m"))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_fbip_map_put_root_upd",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              sexp(al_sym("and"), al_sym("sflag"), int64_t{31})
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_put_root_upd",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          sexp(al_sym("and"), al_sym("sflag"), int64_t{31})
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_map_put_root_split",
        al_sym("m"),
        al_sym("k"),
        al_sym("v"),
        al_sym("h"),
        al_sym("sflag")
      )
    )
  ))))), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("fbip"), int64_t{0}),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_fbip_map_put_h",
      al_sym("m"),
      al_sym("k"),
      al_sym("v"),
      al_sym("h")
    ),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_map_put_h",
      al_sym("m"),
      al_sym("k"),
      al_sym("v"),
      al_sym("h")
    )
  ))), sexp(
    al_sym("routine"),
    "rt_w1d_map_put_str_h",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("h"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("root"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
            int64_t{11}
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bt"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{72}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
              sexp(
                al_sym("progn"),
                sexp(al_sym("hp-set"), al_sym("nxt")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("p0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{0}, int64_t{6152}),
                  sexp(al_sym("store"), al_sym("val"), al_sym("p0"), int64_t{8}, al_sym("k")),
                  sexp(al_sym("store"), al_sym("val"), al_sym("p0"), int64_t{16}, al_sym("v")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{24}, int64_t{6376}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p0"),
                    int64_t{32},
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("p0"),
                    int64_t{40},
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{1}))
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{48}, int64_t{6312}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{56}, int64_t{1}),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("p0"),
                    int64_t{64},
                    sexp(
                      al_sym("i64->val"),
                      sexp(al_sym("or"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}), int64_t{5})
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("i64->val"),
                      sexp(al_sym("or"), sexp(al_sym("+"), al_sym("cur"), int64_t{48}), int64_t{5})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_put_empty_slow",
              al_sym("h"),
              al_sym("k"),
              al_sym("v")
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("root")), int64_t{5})
              )
            ),
            sexp(
              al_sym("bm"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
            ),
            sexp(
              al_sym("bit"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i32"),
                  al_sym("bt"),
                  sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                  int64_t{4},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("slot_idx"),
              al_sym("i64"),
              sexp(
                al_sym("popcnt"),
                sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_put_root_ins",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("slot_idx"),
              sexp(al_sym("or"), al_sym("bm"), al_sym("bit"))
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
                  al_sym("cp"),
                  al_sym("slot_idx"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_str_lvl2",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                al_sym("h"),
                al_sym("slot_idx")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                ),
                sexp(al_sym("val->i64"), al_sym("k"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("val->i64"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                  ),
                  sexp(al_sym("val->i64"), al_sym("v"))
                ),
                sexp(al_sym("ret"), al_sym("m")),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_put_root_upd",
                  al_sym("m"),
                  al_sym("k"),
                  al_sym("v"),
                  al_sym("slot_idx")
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_str_leaf_root",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                al_sym("h"),
                al_sym("slot_idx"),
                al_sym("el")
              )
            )
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_w1d_map_put_str_long",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
        sexp(
          al_sym("h"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_w1d_hash_bytes",
            sexp(al_sym("+"), al_sym("kw"), int64_t{14}),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
          )
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_map_put_str_h",
        al_sym("m"),
        al_sym("k"),
        al_sym("v"),
        al_sym("h")
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_w1d_map_put_str_mid",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("slen"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
        sexp(
          al_sym("seed"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("sn"),
          al_sym("i64"),
          sexp(
            al_sym("*"),
            sexp(al_sym("xor"), al_sym("seed"), al_sym("slen")),
            int64_t{-1800455987208640293LL}
          )
        ),
        sexp(
          al_sym("a0"),
          al_sym("i64"),
          sexp(
            al_sym("xor"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14}),
            al_sym("seed")
          )
        ),
        sexp(
          al_sym("b0"),
          al_sym("i64"),
          sexp(
            al_sym("xor"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{22}),
            al_sym("sn")
          )
        ),
        sexp(
          al_sym("h0"),
          al_sym("i64"),
          sexp(
            al_sym("xor"),
            sexp(al_sym("*"), al_sym("a0"), al_sym("b0")),
            sexp(al_sym("umulh"), al_sym("a0"), al_sym("b0"))
          )
        ),
        sexp(
          al_sym("a1"),
          al_sym("i64"),
          sexp(
            al_sym("xor"),
            sexp(
              al_sym("loadx"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("kw")),
              al_sym("slen"),
              int64_t{1},
              int64_t{-2}
            ),
            al_sym("h0")
          )
        ),
        sexp(
          al_sym("b1"),
          al_sym("i64"),
          sexp(
            al_sym("xor"),
            sexp(
              al_sym("loadx"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("kw")),
              al_sym("slen"),
              int64_t{1},
              int64_t{6}
            ),
            al_sym("sn")
          )
        ),
        sexp(
          al_sym("h"),
          al_sym("i64"),
          sexp(
            al_sym("xor"),
            sexp(al_sym("*"), al_sym("a1"), al_sym("b1")),
            sexp(al_sym("umulh"), al_sym("a1"), al_sym("b1"))
          )
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_map_put_str_h",
        al_sym("m"),
        al_sym("k"),
        al_sym("v"),
        al_sym("h")
      )
    )
  ));
}

/// Part 23 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_str` .. `rt_w1d_map_put_unchecked` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_23() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_w1d_map_put_str",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
      sexp(al_sym("tailcall"), "rt_w1d_map_put_slow", al_sym("m"), al_sym("k"), al_sym("v"))
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
        sexp(
          al_sym("slen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("slen"), int64_t{16}),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("slen"), int64_t{32}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_map_put_str_mid",
            al_sym("m"),
            al_sym("k"),
            al_sym("v"),
            al_sym("slen")
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_map_put_str_long",
            al_sym("m"),
            al_sym("k"),
            al_sym("v")
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("seed"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sn"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("seed"), al_sym("slen")),
              int64_t{-1800455987208640293LL}
            )
          ),
          sexp(al_sym("h"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14}),
                  al_sym("seed")
                )
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("kw")),
                    al_sym("slen"),
                    int64_t{1},
                    int64_t{6}
                  ),
                  al_sym("sn")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("a"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                    ),
                    al_sym("seed")
                  )
                ),
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                        al_sym("slen"),
                        int64_t{1},
                        int64_t{10}
                      )
                    ),
                    al_sym("sn")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("h"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                  sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                      ),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("kw")),
                              sexp(al_sym("shr"), al_sym("slen"), int64_t{1}),
                              int64_t{1},
                              int64_t{14}
                            )
                          ),
                          int64_t{8}
                        ),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("kw")),
                              al_sym("slen"),
                              int64_t{1},
                              int64_t{13}
                            )
                          ),
                          int64_t{16}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("xor"), al_sym("w"), al_sym("seed")))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a"), al_sym("sn")),
                    sexp(al_sym("umulh"), al_sym("a"), al_sym("sn"))
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("h"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("*"), al_sym("seed"), al_sym("sn")),
                  sexp(al_sym("umulh"), al_sym("seed"), al_sym("sn"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_put_str_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_w1d_map_put_unchecked", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("mp"),
        al_sym("ptr"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
        )
      ),
      sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
      sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw"), int64_t{7})),
      sexp(al_sym("h"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
      sexp(al_sym("tailcall"), "rt_w1d_map_put_str", al_sym("m"), al_sym("k"), al_sym("v"))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("root"),
          al_sym("val"),
          sexp(al_sym("load"), al_sym("val"), al_sym("mp"), int64_t{16})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("u<="),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("kw"), int64_t{1}), int64_t{7}),
          int64_t{1}
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("seed"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                int64_t{0}
              )
            ),
            sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("kw"), al_sym("seed"))),
            sexp(
              al_sym("y"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
                int64_t{-4658895280553007687LL}
              )
            ),
            sexp(
              al_sym("z"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
                int64_t{-7723592293110705685LL}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("h"),
            sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
          sexp(
            al_sym("set!"),
            al_sym("h"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{13})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_map_put_slow", al_sym("m"), al_sym("k"), al_sym("v"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bt"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{72}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
              sexp(
                al_sym("progn"),
                sexp(al_sym("hp-set"), al_sym("nxt")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("p0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{0}, int64_t{6152}),
                  sexp(al_sym("store"), al_sym("val"), al_sym("p0"), int64_t{8}, al_sym("k")),
                  sexp(al_sym("store"), al_sym("val"), al_sym("p0"), int64_t{16}, al_sym("v")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{24}, int64_t{6376}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p0"),
                    int64_t{32},
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("p0"),
                    int64_t{40},
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{1}))
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{48}, int64_t{6312}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{56}, int64_t{1}),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("p0"),
                    int64_t{64},
                    sexp(
                      al_sym("i64->val"),
                      sexp(al_sym("or"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}), int64_t{5})
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("i64->val"),
                      sexp(al_sym("or"), sexp(al_sym("+"), al_sym("cur"), int64_t{48}), int64_t{5})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_put_empty_slow",
              al_sym("h"),
              al_sym("k"),
              al_sym("v")
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("root")), int64_t{5})
              )
            ),
            sexp(
              al_sym("bm"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
            ),
            sexp(
              al_sym("bit"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i32"),
                  al_sym("bt"),
                  sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                  int64_t{4},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("slot_idx"),
              al_sym("i64"),
              sexp(
                al_sym("popcnt"),
                sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_put_root_ins",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("slot_idx"),
              sexp(al_sym("or"), al_sym("bm"), al_sym("bit"))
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
                  al_sym("cp"),
                  al_sym("slot_idx"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_lvl2",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                al_sym("h"),
                al_sym("slot_idx")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                ),
                al_sym("kw")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("val->i64"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                  ),
                  sexp(al_sym("val->i64"), al_sym("v"))
                ),
                sexp(al_sym("ret"), al_sym("m")),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_put_root_upd",
                  al_sym("m"),
                  al_sym("k"),
                  al_sym("v"),
                  al_sym("slot_idx")
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_root_split",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                al_sym("h"),
                al_sym("slot_idx")
              )
            )
          )
        )
      )
    )
  )));
}

/// Part 24 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_b_map_put`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_24() {
  return sexp(sexp(al_sym("routine"), "rt_b_map_put", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
    sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("mp"),
      al_sym("ptr"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{0}),
      int64_t{6312}
    ),
    sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
      sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw"), int64_t{7})),
      sexp(al_sym("h"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
      sexp(al_sym("tailcall"), "rt_w1d_map_put_str", al_sym("m"), al_sym("k"), al_sym("v"))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("root"),
          al_sym("val"),
          sexp(al_sym("load"), al_sym("val"), al_sym("mp"), int64_t{16})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("u<="),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("kw"), int64_t{1}), int64_t{7}),
          int64_t{1}
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("seed"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                int64_t{0}
              )
            ),
            sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("kw"), al_sym("seed"))),
            sexp(
              al_sym("y"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
                int64_t{-4658895280553007687LL}
              )
            ),
            sexp(
              al_sym("z"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
                int64_t{-7723592293110705685LL}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("h"),
            sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
          sexp(
            al_sym("set!"),
            al_sym("h"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{13})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_map_put_slow", al_sym("m"), al_sym("k"), al_sym("v"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bt"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{72}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
              sexp(
                al_sym("progn"),
                sexp(al_sym("hp-set"), al_sym("nxt")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("p0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{0}, int64_t{6152}),
                  sexp(al_sym("store"), al_sym("val"), al_sym("p0"), int64_t{8}, al_sym("k")),
                  sexp(al_sym("store"), al_sym("val"), al_sym("p0"), int64_t{16}, al_sym("v")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{24}, int64_t{6376}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p0"),
                    int64_t{32},
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("p0"),
                    int64_t{40},
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{1}))
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{48}, int64_t{6312}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{56}, int64_t{1}),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("p0"),
                    int64_t{64},
                    sexp(
                      al_sym("i64->val"),
                      sexp(al_sym("or"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}), int64_t{5})
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("i64->val"),
                      sexp(al_sym("or"), sexp(al_sym("+"), al_sym("cur"), int64_t{48}), int64_t{5})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_put_empty_slow",
              al_sym("h"),
              al_sym("k"),
              al_sym("v")
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("root")), int64_t{5})
              )
            ),
            sexp(
              al_sym("bm"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
            ),
            sexp(
              al_sym("bit"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i32"),
                  al_sym("bt"),
                  sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                  int64_t{4},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("slot_idx"),
              al_sym("i64"),
              sexp(
                al_sym("popcnt"),
                sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_put_root_ins",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("slot_idx"),
              sexp(al_sym("or"), al_sym("bm"), al_sym("bit"))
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
                  al_sym("cp"),
                  al_sym("slot_idx"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_lvl2",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                al_sym("h"),
                al_sym("slot_idx")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                ),
                al_sym("kw")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("val->i64"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                  ),
                  sexp(al_sym("val->i64"), al_sym("v"))
                ),
                sexp(al_sym("ret"), al_sym("m")),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_put_root_upd",
                  al_sym("m"),
                  al_sym("k"),
                  al_sym("v"),
                  al_sym("slot_idx")
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_root_split",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                al_sym("h"),
                al_sym("slot_idx")
              )
            )
          )
        )
      )
    )
  )))));
}

/// Cold collision-bucket helper for `rt_w1d_fbip_hnode_put` (depth 65), kept out of the hot trie-node frame.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_fbip_hnode_put_coll_form() {
  return sexp(
    al_sym("routine"),
    "rt_w1d_fbip_hnode_put_coll",
    sexp(
      sexp(al_sym("hn"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("own_lo"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val"), al_sym("i64")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("hdr"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("ns"),
          al_sym("i64"),
          sexp(
            al_sym("shr"),
            sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
            int64_t{3}
          )
        ),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("pr"),
              al_sym("val"),
              sexp(
                al_sym("loadx"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                ),
                al_sym("i"),
                int64_t{8},
                int64_t{16}
              )
            ),
            sexp(
              al_sym("pk"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                ),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_w1d_key_eq", al_sym("pk"), al_sym("k")),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pv"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                    ),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("val->i64"), al_sym("pv")),
                  sexp(al_sym("val->i64"), al_sym("v"))
                ),
                sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("ns0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                  sexp(al_sym("ab0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
                  sexp(al_sym("ne0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
                  sexp(
                    al_sym("lo0a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("ns0"), al_sym("ab0")),
                      al_sym("ab0"),
                      al_sym("ns0")
                    )
                  ),
                  sexp(
                    al_sym("lo0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("lo0a"), al_sym("own_lo")),
                      al_sym("own_lo"),
                      al_sym("lo0a")
                    )
                  ),
                  sexp(
                    al_sym("pr_i"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("pr_i"), al_sym("lo0")),
                    sexp(al_sym("u<"), al_sym("pr_i"), al_sym("ne0"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("val->i64"), al_sym("pk")),
                        sexp(al_sym("val->i64"), al_sym("k"))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("pr_i")),
                        int64_t{8},
                        al_sym("k")
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("pr_i")),
                      int64_t{16},
                      al_sym("v")
                    ),
                    sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("npr"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("k"), al_sym("v"))
                  ),
                  sexp(al_sym("ns1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                  sexp(al_sym("ab1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
                  sexp(al_sym("ne1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
                  sexp(
                    al_sym("lo1a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("ns1"), al_sym("ab1")),
                      al_sym("ab1"),
                      al_sym("ns1")
                    )
                  ),
                  sexp(
                    al_sym("lo1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("lo1a"), al_sym("own_lo")),
                      al_sym("own_lo"),
                      al_sym("lo1a")
                    )
                  ),
                  sexp(
                    al_sym("hn_i"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("hn_i"), al_sym("lo1")),
                    sexp(al_sym("u<"), al_sym("hn_i"), al_sym("ne1"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("storex"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("hn_i")),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{16},
                      al_sym("npr")
                    ),
                    sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nhn"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_w1d_hnode_replace", al_sym("hn"), al_sym("i"), al_sym("npr"))
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("nhn"), int64_t{0})
                )
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("nhn"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_w1d_hnode_insert_kv",
              al_sym("hn"),
              al_sym("ns"),
              int64_t{4294967296LL},
              al_sym("k"),
              al_sym("v")
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("nhn"), int64_t{1})
      )
    )
  );
}

/// Hot trie-node routine `rt_w1d_fbip_hnode_put` for depth >= 2 and non-owned FBIP updates (under 150 LOC cap).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_fbip_hnode_put_form() {
  return sexp(al_sym("routine"), "rt_w1d_fbip_hnode_put", sexp(
    sexp(al_sym("hn"), al_sym("val")),
    sexp(al_sym("h_rem"), al_sym("i64")),
    sexp(al_sym("depth"), al_sym("i64")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("own_lo"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val"), al_sym("i64")), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("bm"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
        ),
        int64_t{8}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_fbip_hnode_put_coll",
      al_sym("hn"),
      al_sym("k"),
      al_sym("v"),
      al_sym("own_lo")
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("bit"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(
          al_sym("loadx"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32"))),
          sexp(al_sym("and"), al_sym("h_rem"), int64_t{31}),
          int64_t{4},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("slot_idx"),
      al_sym("i64"),
      sexp(
        al_sym("popcnt"),
        sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("nhn"),
          al_sym("val"),
          sexp(
            al_sym("call"),
            "rt_w1d_hnode_insert_kv",
            al_sym("hn"),
            al_sym("slot_idx"),
            sexp(al_sym("or"), al_sym("bm"), al_sym("bit")),
            al_sym("k"),
            al_sym("v")
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("nhn"), int64_t{1})
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("el"),
      al_sym("val"),
      sexp(
        al_sym("loadx"),
        al_sym("val"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
        ),
        al_sym("slot_idx"),
        int64_t{8},
        int64_t{16}
      )
    ),
    sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
    sexp(
      al_sym("let-mv"),
      sexp(sexp(al_sym("nc"), al_sym("val")), sexp(al_sym("added"), al_sym("i64"))),
      sexp(
        al_sym("call"),
        "rt_w1d_fbip_hnode_put",
        al_sym("el"),
        sexp(al_sym("shr"), al_sym("h_rem"), int64_t{5}),
        sexp(al_sym("+"), al_sym("depth"), int64_t{5}),
        al_sym("k"),
        al_sym("v"),
        al_sym("own_lo")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("val->i64"), al_sym("nc")),
          sexp(al_sym("val->i64"), al_sym("el"))
        ),
        sexp(al_sym("ret"), al_sym("hn"), al_sym("added"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ns1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ab1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
          sexp(al_sym("ne1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(
            al_sym("lo1a"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("u<"), al_sym("ns1"), al_sym("ab1")),
              al_sym("ab1"),
              al_sym("ns1")
            )
          ),
          sexp(
            al_sym("lo1"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("u<"), al_sym("lo1a"), al_sym("own_lo")),
              al_sym("own_lo"),
              al_sym("lo1a")
            )
          ),
          sexp(
            al_sym("hn_i"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("hn_i"), al_sym("lo1")),
            sexp(al_sym("u<"), al_sym("hn_i"), al_sym("ne1"))
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("hn_i")),
              al_sym("slot_idx"),
              int64_t{8},
              int64_t{16},
              al_sym("nc")
            ),
            sexp(al_sym("ret"), al_sym("hn"), al_sym("added"))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("nhn"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_w1d_hnode_replace",
              al_sym("hn"),
              al_sym("slot_idx"),
              al_sym("nc")
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("nhn"), al_sym("added"))
      )
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("pk"),
        al_sym("val"),
        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
      ),
      sexp(al_sym("pkw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pk"))),
      sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
      sexp(al_sym("ktg"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw"), int64_t{7})),
      sexp(al_sym("matched"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("h_old"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("have_h"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("ktg"), int64_t{3}),
        sexp(al_sym("=="), al_sym("ktg"), int64_t{0}),
        sexp(al_sym("=="), al_sym("ktg"), int64_t{7})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
        sexp(al_sym("set!"), al_sym("matched"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("ktg"), int64_t{2}),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
          sexp(al_sym("set!"), al_sym("matched"), int64_t{1}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("kl"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
                  al_sym("kl")
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("matched"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_eq_bytes_raw",
                    sexp(al_sym("+"), al_sym("pkw"), int64_t{14}),
                    al_sym("kl"),
                    sexp(al_sym("+"), al_sym("kw"), int64_t{14}),
                    al_sym("kl")
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("matched"),
          sexp(
            al_sym("call"),
            "rt_w1d_key_eq_rem",
            al_sym("pk"),
            al_sym("k"),
            int64_t{1025},
            int64_t{-1}
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("matched"), int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pv"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el")), int64_t{1})
              ),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("val->i64"), al_sym("pv")),
            sexp(al_sym("val->i64"), al_sym("v"))
          ),
          sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ns0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
            sexp(al_sym("ab0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
            sexp(al_sym("ne0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
            sexp(
              al_sym("lo0a"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("ns0"), al_sym("ab0")),
                al_sym("ab0"),
                al_sym("ns0")
              )
            ),
            sexp(
              al_sym("lo0"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("lo0a"), al_sym("own_lo")),
                al_sym("own_lo"),
                al_sym("lo0a")
              )
            ),
            sexp(
              al_sym("el_i"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el")), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("el_i"), al_sym("lo0")),
              sexp(al_sym("u<"), al_sym("el_i"), al_sym("ne0"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("val->i64"), al_sym("pk")),
                  sexp(al_sym("val->i64"), al_sym("k"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("el_i")),
                  int64_t{8},
                  al_sym("k")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("el_i")),
                int64_t{16},
                al_sym("v")
              ),
              sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("npr"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("k"), al_sym("v"))
            ),
            sexp(al_sym("ns1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
            sexp(al_sym("ab1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
            sexp(al_sym("ne1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
            sexp(
              al_sym("lo1a"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("ns1"), al_sym("ab1")),
                al_sym("ab1"),
                al_sym("ns1")
              )
            ),
            sexp(
              al_sym("lo1"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("lo1a"), al_sym("own_lo")),
                al_sym("own_lo"),
                al_sym("lo1a")
              )
            ),
            sexp(
              al_sym("hn_i"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("hn_i"), al_sym("lo1")),
              sexp(al_sym("u<"), al_sym("hn_i"), al_sym("ne1"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("hn_i")),
                al_sym("slot_idx"),
                int64_t{8},
                int64_t{16},
                al_sym("npr")
              ),
              sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nhn"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_hnode_replace",
                  al_sym("hn"),
                  al_sym("slot_idx"),
                  al_sym("npr")
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("nhn"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("matched"), int64_t{2}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("set!"), al_sym("h_old"), sexp(al_sym("call"), "rt_val_hash", al_sym("pk"))),
        sexp(al_sym("set!"), al_sym("have_h"), int64_t{1}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("depth"), int64_t{64}),
              sexp(al_sym("shr"), al_sym("h_old"), al_sym("depth")),
              int64_t{0}
            ),
            al_sym("h_rem")
          ),
          sexp(al_sym("call-void"), "rt_err_depth")
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("npr"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_b_cons", al_sym("k"), al_sym("v"))
        ),
        sexp(
          al_sym("pk2"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("el"))),
            int64_t{7}
          )
        ),
        sexp(al_sym("pk2w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pk2"))),
        sexp(al_sym("pk2t"), al_sym("i64"), sexp(al_sym("and"), al_sym("pk2w"), int64_t{7})),
        sexp(al_sym("h0"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("have_h"), int64_t{0}),
        sexp(al_sym("set!"), al_sym("h0"), al_sym("h_old")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("pk2t"), int64_t{3}),
          sexp(
            al_sym("set!"),
            al_sym("h0"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pk2w")),
              int64_t{13}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("pk2t"), int64_t{0}),
              sexp(al_sym("=="), al_sym("pk2t"), int64_t{7})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("seed"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("pk2w"), al_sym("seed"))),
                sexp(
                  al_sym("y"),
                  al_sym("i64"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
                    int64_t{-4658895280553007687LL}
                  )
                ),
                sexp(
                  al_sym("z"),
                  al_sym("i64"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
                    int64_t{-7723592293110705685LL}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("h0"),
                sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pk2t"), int64_t{2}),
              sexp(
                al_sym("set!"),
                al_sym("h0"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_hash_bytes_raw",
                  sexp(al_sym("+"), al_sym("pk2w"), int64_t{14}),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pk2w")),
                    int64_t{6}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("h0"), sexp(al_sym("call"), "rt_val_hash", al_sym("pk2")))
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ndepth"), al_sym("i64"), sexp(al_sym("+"), al_sym("depth"), int64_t{5})),
          sexp(
            al_sym("h0_next"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("ndepth"), int64_t{64}),
              sexp(al_sym("shr"), al_sym("h0"), al_sym("ndepth")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sub"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_w1d_hnode_merge2",
              al_sym("el"),
              al_sym("npr"),
              al_sym("h0_next"),
              sexp(al_sym("shr"), al_sym("h_rem"), int64_t{5}),
              al_sym("ndepth")
            )
          ),
          sexp(al_sym("ns1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ab1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
          sexp(al_sym("ne1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(
            al_sym("lo1a"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("u<"), al_sym("ns1"), al_sym("ab1")),
              al_sym("ab1"),
              al_sym("ns1")
            )
          ),
          sexp(
            al_sym("lo1"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("u<"), al_sym("lo1a"), al_sym("own_lo")),
              al_sym("own_lo"),
              al_sym("lo1a")
            )
          ),
          sexp(
            al_sym("hn_i"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("hn_i"), al_sym("lo1")),
            sexp(al_sym("u<"), al_sym("hn_i"), al_sym("ne1"))
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("hn_i")),
              al_sym("slot_idx"),
              int64_t{8},
              int64_t{16},
              al_sym("sub")
            ),
            sexp(al_sym("ret"), al_sym("hn"), int64_t{1})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nhn"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_w1d_hnode_replace",
                al_sym("hn"),
                al_sym("slot_idx"),
                al_sym("sub")
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("nhn"), int64_t{1})
        )
      )
    )
  )))));
}

/// Part 25a of the Group B HAMT map routine bundle: frameless FBIP single-bump root insert/update/split helpers.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_25a() {
  return sexp(sexp(al_sym("routine"), "rt_w1d_fbip_map_put_root_ins", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("slot_idx"), al_sym("i64")),
    sexp(al_sym("nbmap"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("rw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("need"),
      al_sym("i64"),
      sexp(
        al_sym("+"),
        sexp(
          al_sym("shr"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
          int64_t{8}
        ),
        int64_t{32}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("u>"),
      sexp(al_sym("+"), sexp(al_sym("hp-get")), al_sym("need")),
      sexp(al_sym("hl-get"))
    ),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_fbip_map_put_slow",
      al_sym("m"),
      al_sym("k"),
      al_sym("v")
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
  ), sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("cur"), al_sym("need"))), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{32}, al_sym("nbmap")), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("hn_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24})),
      sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hn_p"))),
      sexp(al_sym("new_totb"), al_sym("i64"), sexp(al_sym("-"), al_sym("need"), int64_t{24})),
      sexp(
        al_sym("pre_b"),
        al_sym("i64"),
        sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{3})
      ),
      sexp(
        al_sym("sp"),
        al_sym("ptr"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("rw"), int64_t{5}))
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      al_sym("dp"),
      int64_t{0},
      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("new_totb"), int64_t{8}), int64_t{232})
    ),
    sexp(
      al_sym("store"),
      al_sym("val"),
      al_sym("dp"),
      sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")),
      sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("mp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("mp"),
        int64_t{8},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{8}),
          int64_t{1}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("val"),
        al_sym("mp"),
        int64_t{16},
        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("hn_p"), int64_t{5}))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">"), al_sym("pre_b"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("pre_b"), int64_t{32}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{16})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("off"), sexp(al_sym("-"), al_sym("pre_b"), int64_t{16})),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              al_sym("off"),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                al_sym("off")
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              sexp(al_sym("+"), al_sym("off"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                sexp(al_sym("+"), al_sym("off"), int64_t{16})
              )
            ),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{32}))
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("dp"),
            sexp(al_sym("-"), al_sym("pre_b"), int64_t{16}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("sp"),
              sexp(al_sym("-"), al_sym("pre_b"), int64_t{16})
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("dp"),
            al_sym("pre_b"),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("sp"),
              al_sym("pre_b")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("pre_b"), int64_t{16}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              int64_t{16},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              al_sym("pre_b"),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                al_sym("pre_b")
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dp"),
            int64_t{16},
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("tail_b"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("-"), al_sym("new_totb"), int64_t{24}), al_sym("pre_b"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("tail_b"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("dt"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")))
            ),
            sexp(
              al_sym("st"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("tail_b"), int64_t{32}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("off"), sexp(al_sym("-"), al_sym("tail_b"), int64_t{32})),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dt"),
                  al_sym("off"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("st"),
                    al_sym("off")
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dt"),
                  sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("st"),
                    sexp(al_sym("+"), al_sym("off"), int64_t{16})
                  )
                ),
                sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{32}))
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("dt"),
                sexp(al_sym("-"), al_sym("tail_b"), int64_t{32}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("st"),
                  sexp(al_sym("-"), al_sym("tail_b"), int64_t{32})
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("dt"),
                sexp(al_sym("-"), al_sym("tail_b"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("st"),
                  sexp(al_sym("-"), al_sym("tail_b"), int64_t{16})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("tail_b"), int64_t{16}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dt"),
                  int64_t{0},
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("st"),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dt"),
                  sexp(al_sym("-"), al_sym("tail_b"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("st"),
                    sexp(al_sym("-"), al_sym("tail_b"), int64_t{16})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("dt"),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
              )
            )
          )
        )
      )
    ),
    sexp(al_sym("ret"), al_sym("m"))
  )))), sexp(
    al_sym("routine"),
    "rt_w1d_fbip_map_put_root_upd",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("slot_idx"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("r_src"),
          al_sym("i64"),
          sexp(
            al_sym("-"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                int64_t{11}
              )
            ),
            int64_t{5}
          )
        ),
        sexp(
          al_sym("own_lo"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{4})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("u<"), al_sym("r_src"), al_sym("own_lo")),
          sexp(al_sym("u>="), al_sym("r_src"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_slow",
          al_sym("m"),
          al_sym("k"),
          al_sym("v")
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_fbip_map_put_slow",
            al_sym("m"),
            al_sym("k"),
            al_sym("v")
          )
        ),
        sexp(al_sym("hp-set"), al_sym("nxt")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")),
          sexp(
            al_sym("storex"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("r_src")),
            al_sym("slot_idx"),
            int64_t{8},
            int64_t{16},
            sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("m"))
        )
      )
    )
  ));
}

/// Part 25b of the Group B HAMT map routine bundle: frameless FBIP root/lvl2 split and lvl2 insert helpers.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_25b() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_w1d_fbip_map_put_root_split_do",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("slot_idx"), al_sym("i64")),
      sexp(al_sym("i01"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("r_src"),
          al_sym("i64"),
          sexp(
            al_sym("-"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                int64_t{11}
              )
            ),
            int64_t{5}
          )
        ),
        sexp(
          al_sym("own_lo"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{4})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("u<"), al_sym("r_src"), al_sym("own_lo")),
          sexp(al_sym("u>="), al_sym("r_src"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_slow",
          al_sym("m"),
          al_sym("k"),
          al_sym("v")
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{56}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_fbip_map_put_slow",
            al_sym("m"),
            al_sym("k"),
            al_sym("v")
          )
        ),
        sexp(al_sym("hp-set"), al_sym("nxt")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, int64_t{8424}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("i0"), al_sym("i64"), sexp(al_sym("and"), al_sym("i01"), int64_t{31})),
              sexp(al_sym("i1"), al_sym("i64"), sexp(al_sym("shr"), al_sym("i01"), int64_t{8})),
              sexp(
                al_sym("bt"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{32},
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("bt"), al_sym("i0"), int64_t{4}, int64_t{0})
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("bt"), al_sym("i1"), int64_t{4}, int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("old_el"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("r_src")),
                    al_sym("slot_idx"),
                    int64_t{8},
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("i0"), al_sym("i1")),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{40}, al_sym("old_el")),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("pp"),
                    int64_t{48},
                    sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("pp"),
                    int64_t{40},
                    sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
                  ),
                  sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{48}, al_sym("old_el"))
                )
              )
            )
          ),
          sexp(
            al_sym("storex"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("r_src")),
            al_sym("slot_idx"),
            int64_t{8},
            int64_t{16},
            sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{29}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
            int64_t{3},
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                int64_t{3}
              ),
              int64_t{1}
            )
          ),
          sexp(al_sym("ret"), al_sym("m"))
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_w1d_fbip_map_put_lvl2_ins", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("slots"), al_sym("i64")),
    sexp(al_sym("nbmap"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("rw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("cw"),
      al_sym("i64"),
      sexp(
        al_sym("val->i64"),
        sexp(
          al_sym("loadx"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), al_sym("rw")),
          sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
          int64_t{8},
          int64_t{11}
        )
      )
    ),
    sexp(
      al_sym("need"),
      al_sym("i64"),
      sexp(
        al_sym("+"),
        sexp(
          al_sym("shr"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{-5}),
          int64_t{8}
        ),
        int64_t{32}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("u>"),
      sexp(al_sym("+"), sexp(al_sym("hp-get")), al_sym("need")),
      sexp(al_sym("hl-get"))
    ),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_fbip_map_put_slow",
      al_sym("m"),
      al_sym("k"),
      al_sym("v")
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
  ), sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("cur"), al_sym("need"))), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")), sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")), sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{32}, al_sym("nbmap")), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("ch_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24})),
      sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ch_p"))),
      sexp(al_sym("new_totb"), al_sym("i64"), sexp(al_sym("-"), al_sym("need"), int64_t{24})),
      sexp(
        al_sym("r_src"),
        al_sym("i64"),
        sexp(
          al_sym("-"),
          sexp(
            al_sym("val->i64"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
              int64_t{11}
            )
          ),
          int64_t{5}
        )
      ),
      sexp(
        al_sym("sp"),
        al_sym("ptr"),
        sexp(
          al_sym("i64->ptr"),
          sexp(
            al_sym("-"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("loadx"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("r_src")),
                sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
                int64_t{8},
                int64_t{16}
              )
            ),
            int64_t{5}
          )
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      al_sym("dp"),
      int64_t{0},
      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("new_totb"), int64_t{8}), int64_t{232})
    ),
    sexp(
      al_sym("storex"),
      al_sym("val"),
      sexp(al_sym("i64->ptr"), al_sym("r_src")),
      sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
      int64_t{8},
      int64_t{16},
      sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("ch_p"), int64_t{5}))
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
      int64_t{3},
      sexp(
        al_sym("+"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
          int64_t{3}
        ),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("pre_b"),
          al_sym("i64"),
          sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("slots"), int64_t{8}), int64_t{3})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("val"),
        al_sym("dp"),
        sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")),
        sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("ch_p"), int64_t{23}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("pre_b"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("pre_b"), int64_t{32}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{16})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("off"), sexp(al_sym("-"), al_sym("pre_b"), int64_t{16})),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("dp"),
                al_sym("off"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("sp"),
                  al_sym("off")
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("dp"),
                sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("sp"),
                  sexp(al_sym("+"), al_sym("off"), int64_t{16})
                )
              ),
              sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{32}))
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              sexp(al_sym("-"), al_sym("pre_b"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("pre_b"), int64_t{16})
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              al_sym("pre_b"),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                al_sym("pre_b")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("pre_b"), int64_t{16}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("dp"),
                int64_t{16},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("sp"),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("dp"),
                al_sym("pre_b"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("sp"),
                  al_sym("pre_b")
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dp"),
              int64_t{16},
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tail_b"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("-"), al_sym("new_totb"), int64_t{24}), al_sym("pre_b"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("tail_b"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dt"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")))
              ),
              sexp(
                al_sym("st"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("tail_b"), int64_t{32}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("off"), sexp(al_sym("-"), al_sym("tail_b"), int64_t{32})),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dt"),
                    al_sym("off"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("st"),
                      al_sym("off")
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dt"),
                    sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("st"),
                      sexp(al_sym("+"), al_sym("off"), int64_t{16})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{32}))
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dt"),
                  sexp(al_sym("-"), al_sym("tail_b"), int64_t{32}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("st"),
                    sexp(al_sym("-"), al_sym("tail_b"), int64_t{32})
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dt"),
                  sexp(al_sym("-"), al_sym("tail_b"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("st"),
                    sexp(al_sym("-"), al_sym("tail_b"), int64_t{16})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("tail_b"), int64_t{16}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dt"),
                    int64_t{0},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("st"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dt"),
                    sexp(al_sym("-"), al_sym("tail_b"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("st"),
                      sexp(al_sym("-"), al_sym("tail_b"), int64_t{16})
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dt"),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
                )
              )
            )
          )
        )
      )
    ),
    sexp(al_sym("ret"), al_sym("m"))
  )))));
}

/// Part 25c of the Group B HAMT map routine bundle: frameless FBIP lvl2 split-do & lvl2 probes.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_25c() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_map_put_lvl2_split_do",
      sexp(
        sexp(al_sym("m"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("slots"), al_sym("i64")),
        sexp(al_sym("i01"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("rw"),
            al_sym("i64"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                int64_t{11}
              )
            )
          ),
          sexp(
            al_sym("c_src"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("rw")),
                  sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
                  int64_t{8},
                  int64_t{11}
                )
              ),
              int64_t{5}
            )
          ),
          sexp(
            al_sym("own_lo"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{4})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("c_src"), al_sym("own_lo")),
            sexp(al_sym("u>="), al_sym("c_src"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_fbip_map_put_slow",
            al_sym("m"),
            al_sym("k"),
            al_sym("v")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{56}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_fbip_map_put_slow",
              al_sym("m"),
              al_sym("k"),
              al_sym("v")
            )
          ),
          sexp(al_sym("hp-set"), al_sym("nxt")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
            sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")),
            sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, int64_t{8424}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("i0"), al_sym("i64"), sexp(al_sym("and"), al_sym("i01"), int64_t{31})),
                sexp(al_sym("i1"), al_sym("i64"), sexp(al_sym("shr"), al_sym("i01"), int64_t{8})),
                sexp(
                  al_sym("bt"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{32},
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("bt"), al_sym("i0"), int64_t{4}, int64_t{0})
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("bt"), al_sym("i1"), int64_t{4}, int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("c_slot"), al_sym("i64"), sexp(al_sym("shr"), al_sym("slots"), int64_t{8})),
                  sexp(
                    al_sym("old_cel"),
                    al_sym("val"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("c_src")),
                      al_sym("c_slot"),
                      int64_t{8},
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("i0"), al_sym("i1")),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{40}, al_sym("old_cel")),
                    sexp(
                      al_sym("store"),
                      al_sym("val"),
                      al_sym("pp"),
                      int64_t{48},
                      sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("val"),
                      al_sym("pp"),
                      int64_t{40},
                      sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
                    ),
                    sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{48}, al_sym("old_cel"))
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("c_src")),
                  al_sym("c_slot"),
                  int64_t{8},
                  int64_t{16},
                  sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{29}))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
              int64_t{3},
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                  int64_t{3}
                ),
                int64_t{1}
              )
            ),
            sexp(al_sym("ret"), al_sym("m"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_map_put_lvl2_upd",
      sexp(
        sexp(al_sym("m"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("slots"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("rw"),
            al_sym("i64"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                int64_t{11}
              )
            )
          ),
          sexp(
            al_sym("c_src"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("rw")),
                  sexp(al_sym("and"), al_sym("slots"), int64_t{255}),
                  int64_t{8},
                  int64_t{11}
                )
              ),
              int64_t{5}
            )
          ),
          sexp(
            al_sym("own_lo"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{4})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("c_src"), al_sym("own_lo")),
            sexp(al_sym("u>="), al_sym("c_src"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_fbip_map_put_slow",
            al_sym("m"),
            al_sym("k"),
            al_sym("v")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_fbip_map_put_slow",
              al_sym("m"),
              al_sym("k"),
              al_sym("v")
            )
          ),
          sexp(al_sym("hp-set"), al_sym("nxt")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
            sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")),
            sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("c_src")),
              sexp(al_sym("shr"), al_sym("slots"), int64_t{8}),
              int64_t{8},
              int64_t{16},
              sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("m"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_map_put_lvl2",
      sexp(
        sexp(al_sym("m"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("r_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("c_src"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                        int64_t{11}
                      )
                    )
                  ),
                  al_sym("r_slot"),
                  int64_t{8},
                  int64_t{11}
                )
              ),
              int64_t{5}
            )
          ),
          sexp(
            al_sym("bm"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("c_src")),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("bit"),
            al_sym("i64"),
            sexp(
              al_sym("shl"),
              int64_t{1},
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("h"), int64_t{5}), int64_t{31})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("r_src"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                      int64_t{11}
                    )
                  ),
                  int64_t{5}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("u>="),
                  al_sym("r_src"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{4})
                ),
                sexp(al_sym("u<"), al_sym("r_src"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_fbip_map_put_lvl2_ins",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                sexp(
                  al_sym("or"),
                  al_sym("r_slot"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("popcnt"),
                      sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                    ),
                    int64_t{8}
                  )
                ),
                sexp(al_sym("or"), al_sym("bm"), al_sym("bit"))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_fbip_map_put_h",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("h")
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("c_slot"),
              al_sym("i64"),
              sexp(
                al_sym("popcnt"),
                sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("cel"),
              al_sym("val"),
              sexp(
                al_sym("loadx"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("c_src")),
                al_sym("c_slot"),
                int64_t{8},
                int64_t{16}
              )
            ),
            sexp(al_sym("cew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cel")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cew"), int64_t{4}), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cew")), int64_t{7})
                ),
                sexp(al_sym("val->i64"), al_sym("k"))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("cew")),
                        int64_t{15}
                      )
                    ),
                    sexp(al_sym("val->i64"), al_sym("v"))
                  ),
                  sexp(al_sym("ret"), al_sym("m"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("cel_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("cew"), int64_t{1}))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("u>="),
                        al_sym("cel_i"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{4})
                      ),
                      sexp(al_sym("u<"), al_sym("cel_i"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("cel_i")),
                        int64_t{16},
                        al_sym("v")
                      ),
                      sexp(al_sym("ret"), al_sym("m"))
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_fbip_map_put_lvl2_upd",
                    al_sym("m"),
                    al_sym("k"),
                    al_sym("v"),
                    sexp(al_sym("or"), al_sym("r_slot"), sexp(al_sym("shl"), al_sym("c_slot"), int64_t{8}))
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_lvl2_split",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                al_sym("h"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("or"), al_sym("r_slot"), sexp(al_sym("shl"), al_sym("c_slot"), int64_t{8})),
                  int64_t{65536}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_map_put_str_lvl2",
      sexp(
        sexp(al_sym("m"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("r_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("c_src"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                        int64_t{11}
                      )
                    )
                  ),
                  al_sym("r_slot"),
                  int64_t{8},
                  int64_t{11}
                )
              ),
              int64_t{5}
            )
          ),
          sexp(
            al_sym("bm"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("c_src")),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("bit"),
            al_sym("i64"),
            sexp(
              al_sym("shl"),
              int64_t{1},
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("h"), int64_t{5}), int64_t{31})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("r_src"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                      int64_t{11}
                    )
                  ),
                  int64_t{5}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("u>="),
                  al_sym("r_src"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{4})
                ),
                sexp(al_sym("u<"), al_sym("r_src"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_fbip_map_put_lvl2_ins",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                sexp(
                  al_sym("or"),
                  al_sym("r_slot"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("popcnt"),
                      sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                    ),
                    int64_t{8}
                  )
                ),
                sexp(al_sym("or"), al_sym("bm"), al_sym("bit"))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_fbip_map_put_h",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("h")
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("c_slot"),
              al_sym("i64"),
              sexp(
                al_sym("popcnt"),
                sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("cel"),
              al_sym("val"),
              sexp(
                al_sym("loadx"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("c_src")),
                al_sym("c_slot"),
                int64_t{8},
                int64_t{16}
              )
            ),
            sexp(al_sym("cew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cel")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cew"), int64_t{4}), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cew")), int64_t{7})
                ),
                sexp(al_sym("val->i64"), al_sym("k"))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("cew")),
                        int64_t{15}
                      )
                    ),
                    sexp(al_sym("val->i64"), al_sym("v"))
                  ),
                  sexp(al_sym("ret"), al_sym("m"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("cel_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("cew"), int64_t{1}))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("u>="),
                        al_sym("cel_i"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{4})
                      ),
                      sexp(al_sym("u<"), al_sym("cel_i"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("cel_i")),
                        int64_t{16},
                        al_sym("v")
                      ),
                      sexp(al_sym("ret"), al_sym("m"))
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_fbip_map_put_lvl2_upd",
                    al_sym("m"),
                    al_sym("k"),
                    al_sym("v"),
                    sexp(al_sym("or"), al_sym("r_slot"), sexp(al_sym("shl"), al_sym("c_slot"), int64_t{8}))
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_str_leaf_lvl2",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                al_sym("h"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("or"), al_sym("r_slot"), sexp(al_sym("shl"), al_sym("c_slot"), int64_t{8})),
                  int64_t{65536}
                ),
                al_sym("cel")
              )
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        )
      )
    )
  );
}

/// Part 25 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_fbip_map_put_h` .. `rt_w1d_fbip_map_put_str_long` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_25() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_map_put_h",
      sexp(
        sexp(al_sym("m"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("h"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("root"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
              ),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("pr"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("k"), al_sym("v"))
              ),
              sexp(
                al_sym("hn"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_hnode_mk1",
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32"))),
                      sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                      int64_t{4},
                      int64_t{0}
                    )
                  ),
                  al_sym("pr")
                )
              ),
              sexp(al_sym("ns1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ab1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(al_sym("ne1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(
                al_sym("lo1"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("ns1"), al_sym("ab1")),
                  al_sym("ab1"),
                  al_sym("ns1")
                )
              ),
              sexp(
                al_sym("m_i"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), al_sym("m_i"), al_sym("lo1")),
                sexp(al_sym("u<"), al_sym("m_i"), al_sym("ne1"))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("m_i")),
                  int64_t{8},
                  int64_t{1}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("m_i")),
                  int64_t{16},
                  al_sym("hn")
                ),
                sexp(al_sym("ret"), al_sym("m"))
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1d_map_alloc", int64_t{1}, al_sym("hn"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("own_lo"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5}),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("nroot"), al_sym("val")), sexp(al_sym("added"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_w1d_fbip_hnode_put",
              al_sym("root"),
              al_sym("h"),
              int64_t{0},
              al_sym("k"),
              al_sym("v"),
              al_sym("own_lo")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("val->i64"), al_sym("nroot")),
                  sexp(al_sym("val->i64"), al_sym("root"))
                ),
                sexp(al_sym("=="), al_sym("added"), int64_t{0})
              ),
              sexp(al_sym("ret"), al_sym("m"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("m_i"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
                ),
                sexp(
                  al_sym("cnt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m_i")), int64_t{8})
                ),
                sexp(al_sym("ns1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                sexp(al_sym("ab1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
                sexp(al_sym("ne1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
                sexp(
                  al_sym("lo1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("ns1"), al_sym("ab1")),
                    al_sym("ab1"),
                    al_sym("ns1")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>="), al_sym("m_i"), al_sym("lo1")),
                  sexp(al_sym("u<"), al_sym("m_i"), al_sym("ne1"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("m_i")),
                    int64_t{8},
                    sexp(al_sym("+"), al_sym("cnt"), al_sym("added"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("m_i")),
                    int64_t{16},
                    al_sym("nroot")
                  ),
                  sexp(al_sym("ret"), al_sym("m"))
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_alloc",
                sexp(al_sym("+"), al_sym("cnt"), al_sym("added")),
                al_sym("nroot")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_map_put_slow",
      sexp(
        sexp(al_sym("m"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("call"), "rt_val_hash", al_sym("k")))),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_map_put_str_h",
      sexp(
        sexp(al_sym("m"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("h"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("root"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
              int64_t{11}
            )
          ),
          sexp(
            al_sym("bt"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{48}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
              sexp(
                al_sym("progn"),
                sexp(al_sym("hp-set"), al_sym("nxt")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("p0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
                    sexp(
                      al_sym("mp"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
                      )
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{0}, int64_t{6152}),
                  sexp(al_sym("store"), al_sym("val"), al_sym("p0"), int64_t{8}, al_sym("k")),
                  sexp(al_sym("store"), al_sym("val"), al_sym("p0"), int64_t{16}, al_sym("v")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{24}, int64_t{6376}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p0"),
                    int64_t{32},
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("p0"),
                    int64_t{40},
                    sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{8}, int64_t{1}),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("mp"),
                    int64_t{16},
                    sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{29}))
                  ),
                  sexp(al_sym("ret"), al_sym("m"))
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_fbip_map_put_h",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("h")
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("root")), int64_t{5})
              )
            ),
            sexp(
              al_sym("bm"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
            ),
            sexp(
              al_sym("bit"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i32"),
                  al_sym("bt"),
                  sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                  int64_t{4},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("slot_idx"),
              al_sym("i64"),
              sexp(
                al_sym("popcnt"),
                sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_fbip_map_put_root_ins",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("slot_idx"),
              sexp(al_sym("or"), al_sym("bm"), al_sym("bit"))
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
                  al_sym("cp"),
                  al_sym("slot_idx"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_fbip_map_put_str_lvl2",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                al_sym("h"),
                al_sym("slot_idx")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                ),
                sexp(al_sym("val->i64"), al_sym("k"))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("val->i64"),
                      sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                    ),
                    sexp(al_sym("val->i64"), al_sym("v"))
                  ),
                  sexp(al_sym("ret"), al_sym("m"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("el_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("ew"), int64_t{1})),
                    sexp(
                      al_sym("own_lo"),
                      al_sym("i64"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{4})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("u>="), al_sym("el_i"), al_sym("own_lo")),
                      sexp(al_sym("u<"), al_sym("el_i"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("el_i")),
                        int64_t{16},
                        al_sym("v")
                      ),
                      sexp(al_sym("ret"), al_sym("m"))
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_fbip_map_put_root_upd",
                    al_sym("m"),
                    al_sym("k"),
                    al_sym("v"),
                    al_sym("slot_idx")
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_str_leaf_root",
                al_sym("m"),
                al_sym("k"),
                al_sym("v"),
                al_sym("h"),
                sexp(al_sym("or"), al_sym("slot_idx"), int64_t{65536}),
                al_sym("el")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_map_put_str_long",
      sexp(
        sexp(al_sym("m"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_hash_bytes_raw",
              sexp(al_sym("+"), al_sym("kw"), int64_t{14}),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_str_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        )
      )
    )
  );
}

/// Part 26a of the Group B HAMT map routine bundle: `rt_w1d_fbip_map_put_str_mid` and `rt_w1d_fbip_map_put_str`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_26a() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_map_put_str_mid",
      sexp(
        sexp(al_sym("m"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("slen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
          sexp(
            al_sym("seed"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sn"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("seed"), al_sym("slen")),
              int64_t{-1800455987208640293LL}
            )
          ),
          sexp(
            al_sym("a0"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14}),
              al_sym("seed")
            )
          ),
          sexp(
            al_sym("b0"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{22}),
              al_sym("sn")
            )
          ),
          sexp(
            al_sym("h0"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("*"), al_sym("a0"), al_sym("b0")),
              sexp(al_sym("umulh"), al_sym("a0"), al_sym("b0"))
            )
          ),
          sexp(
            al_sym("a1"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("kw")),
                al_sym("slen"),
                int64_t{1},
                int64_t{-2}
              ),
              al_sym("h0")
            )
          ),
          sexp(
            al_sym("b1"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("kw")),
                al_sym("slen"),
                int64_t{1},
                int64_t{6}
              ),
              al_sym("sn")
            )
          ),
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("*"), al_sym("a1"), al_sym("b1")),
              sexp(al_sym("umulh"), al_sym("a1"), al_sym("b1"))
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_str_h",
          al_sym("m"),
          al_sym("k"),
          al_sym("v"),
          al_sym("h")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_map_put_str",
      sexp(
        sexp(al_sym("m"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("slen"), int64_t{16}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("slen"), int64_t{32}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_fbip_map_put_str_mid",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("slen")
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_fbip_map_put_str_long",
              al_sym("m"),
              al_sym("k"),
              al_sym("v")
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("seed"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("sn"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("seed"), al_sym("slen")),
                int64_t{-1800455987208640293LL}
              )
            ),
            sexp(al_sym("h"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("a"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14}),
                    al_sym("seed")
                  )
                ),
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("kw")),
                      al_sym("slen"),
                      int64_t{1},
                      int64_t{6}
                    ),
                    al_sym("sn")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("h"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                  sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                      ),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{10}
                        )
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                    sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("w"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                        ),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                sexp(al_sym("shr"), al_sym("slen"), int64_t{1}),
                                int64_t{1},
                                int64_t{14}
                              )
                            ),
                            int64_t{8}
                          ),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                al_sym("slen"),
                                int64_t{1},
                                int64_t{13}
                              )
                            ),
                            int64_t{16}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("xor"), al_sym("w"), al_sym("seed")))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("h"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("*"), al_sym("a"), al_sym("sn")),
                      sexp(al_sym("umulh"), al_sym("a"), al_sym("sn"))
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("seed"), al_sym("sn")),
                    sexp(al_sym("umulh"), al_sym("seed"), al_sym("sn"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_fbip_map_put_str_h",
            al_sym("m"),
            al_sym("k"),
            al_sym("v"),
            al_sym("h")
          )
        )
      )
    )
  );
}

/// Part 26 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_fbip_map_put`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_26() {
  return sexp(sexp(al_sym("routine"), "rt_fbip_map_put", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("k"), al_sym("val")),
    sexp(al_sym("v"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
    sexp(al_sym("tailcall"), "rt_b_map_put", al_sym("m"), al_sym("k"), al_sym("v"))
  ), sexp(al_sym("let"), sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
    sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
      int64_t{6312}
    ),
    sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
  ), sexp(
    al_sym("let*"),
    sexp(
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
        al_sym("or"),
        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("w"), int64_t{5}), al_sym("lo")),
        sexp(
          al_sym("u>="),
          sexp(al_sym("-"), al_sym("w"), int64_t{5}),
          sexp(al_sym("tc-load"), al_sym("nursery-end"))
        )
      ),
      sexp(al_sym("tailcall"), "rt_b_map_put", al_sym("m"), al_sym("k"), al_sym("v"))
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
    sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw"), int64_t{7})),
    sexp(al_sym("h"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
    sexp(
      al_sym("tailcall"),
      "rt_w1d_fbip_map_put_str",
      al_sym("m"),
      al_sym("k"),
      al_sym("v")
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("root"),
        al_sym("val"),
        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{11})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
      sexp(
        al_sym("set!"),
        al_sym("h"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{13})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("u<="),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("kw"), int64_t{1}), int64_t{7}),
          int64_t{1}
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("seed"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                int64_t{0}
              )
            ),
            sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("kw"), al_sym("seed"))),
            sexp(
              al_sym("y"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
                int64_t{-4658895280553007687LL}
              )
            ),
            sexp(
              al_sym("z"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
                int64_t{-7723592293110705685LL}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("h"),
            sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_fbip_map_put_slow",
          al_sym("m"),
          al_sym("k"),
          al_sym("v")
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("bt"),
          al_sym("ptr"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{48}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
            sexp(
              al_sym("progn"),
              sexp(al_sym("hp-set"), al_sym("nxt")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("p0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
                sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{0}, int64_t{6152}),
                sexp(al_sym("store"), al_sym("val"), al_sym("p0"), int64_t{8}, al_sym("k")),
                sexp(al_sym("store"), al_sym("val"), al_sym("p0"), int64_t{16}, al_sym("v")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("p0"), int64_t{24}, int64_t{6376}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("p0"),
                  int64_t{32},
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      al_sym("bt"),
                      sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                      int64_t{4},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("p0"),
                  int64_t{40},
                  sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{3},
                  int64_t{1}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{11},
                  sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{29}))
                ),
                sexp(al_sym("ret"), al_sym("m"))
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_fbip_map_put_h",
            al_sym("m"),
            al_sym("k"),
            al_sym("v"),
            al_sym("h")
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("root")), int64_t{5})
            )
          ),
          sexp(
            al_sym("bm"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          ),
          sexp(
            al_sym("bit"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("loadx"),
                al_sym("i32"),
                al_sym("bt"),
                sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                int64_t{4},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("slot_idx"),
            al_sym("i64"),
            sexp(
              al_sym("popcnt"),
              sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_fbip_map_put_root_ins",
            al_sym("m"),
            al_sym("k"),
            al_sym("v"),
            al_sym("slot_idx"),
            sexp(al_sym("or"), al_sym("bm"), al_sym("bit"))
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
                al_sym("cp"),
                al_sym("slot_idx"),
                int64_t{8},
                int64_t{16}
              )
            ),
            sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_fbip_map_put_lvl2",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("h"),
              al_sym("slot_idx")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
              ),
              al_sym("kw")
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("val->i64"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                  ),
                  sexp(al_sym("val->i64"), al_sym("v"))
                ),
                sexp(al_sym("ret"), al_sym("m"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("el_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("ew"), int64_t{1})),
                  sexp(al_sym("own_lo"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{4}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("el_i"), al_sym("own_lo")),
                    sexp(al_sym("u<"), al_sym("el_i"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("el_i")),
                      int64_t{16},
                      al_sym("v")
                    ),
                    sexp(al_sym("ret"), al_sym("m"))
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_fbip_map_put_root_upd",
                  al_sym("m"),
                  al_sym("k"),
                  al_sym("v"),
                  al_sym("slot_idx")
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_put_root_split",
              al_sym("m"),
              al_sym("k"),
              al_sym("v"),
              al_sym("h"),
              sexp(al_sym("or"), al_sym("slot_idx"), int64_t{65536})
            )
          )
        )
      )
    )
  )))));
}

/// Part 27 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_hnode_del` .. `rt_b_map_del` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_27() {
  return sexp(sexp(al_sym("routine"), "rt_w1d_hnode_del", sexp(
    sexp(al_sym("hn"), al_sym("val")),
    sexp(al_sym("h_rem"), al_sym("i64")),
    sexp(al_sym("depth"), al_sym("i64")),
    sexp(al_sym("k"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val"), al_sym("i64")), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("bm"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
        ),
        int64_t{8}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("hdr"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("ns"),
          al_sym("i64"),
          sexp(
            al_sym("shr"),
            sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
            int64_t{3}
          )
        ),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("pr"),
              al_sym("val"),
              sexp(
                al_sym("loadx"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                ),
                al_sym("i"),
                int64_t{8},
                int64_t{16}
              )
            ),
            sexp(
              al_sym("pk"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                ),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_w1d_key_eq", al_sym("pk"), al_sym("k")),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("ns"), int64_t{1}),
                sexp(al_sym("ret"), sexp(nullptr), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ns"), int64_t{2}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("other_idx"),
                      al_sym("i64"),
                      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("i"), int64_t{0}), int64_t{1}, int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                      ),
                      al_sym("other_idx"),
                      int64_t{8},
                      int64_t{16}
                    ),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nhn"),
                    al_sym("val"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_hnode_remove",
                      al_sym("hn"),
                      al_sym("i"),
                      int64_t{4294967296LL}
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("nhn"), int64_t{1})
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("bit"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(
          al_sym("loadx"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32"))),
          sexp(al_sym("and"), al_sym("h_rem"), int64_t{31}),
          int64_t{4},
          int64_t{0}
        )
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
    sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("slot_idx"),
        al_sym("i64"),
        sexp(
          al_sym("popcnt"),
          sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("hdr"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("ns"),
        al_sym("i64"),
        sexp(
          al_sym("shr"),
          sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
          int64_t{3}
        )
      ),
      sexp(
        al_sym("el"),
        al_sym("val"),
        sexp(
          al_sym("loadx"),
          al_sym("val"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
          ),
          al_sym("slot_idx"),
          int64_t{8},
          int64_t{16}
        )
      ),
      sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("pk"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
          ),
          sexp(al_sym("pkw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pk"))),
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
          sexp(al_sym("ktg"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw"), int64_t{7})),
          sexp(al_sym("matched"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("ktg"), int64_t{3}),
            sexp(al_sym("=="), al_sym("ktg"), int64_t{0}),
            sexp(al_sym("=="), al_sym("ktg"), int64_t{7})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
            sexp(al_sym("set!"), al_sym("matched"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("ktg"), int64_t{2}),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
              sexp(al_sym("set!"), al_sym("matched"), int64_t{1}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("kl"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
                      al_sym("kl")
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("matched"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_eq_bytes_raw",
                        sexp(al_sym("+"), al_sym("pkw"), int64_t{14}),
                        al_sym("kl"),
                        sexp(al_sym("+"), al_sym("kw"), int64_t{14}),
                        al_sym("kl")
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("matched"),
              sexp(
                al_sym("call"),
                "rt_w1d_key_eq_rem",
                al_sym("pk"),
                al_sym("k"),
                int64_t{1025},
                int64_t{-1}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("matched"), int64_t{1}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("ns"), int64_t{1}),
              sexp(al_sym("ret"), sexp(nullptr), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ns"), int64_t{2}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("other_idx"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("slot_idx"), int64_t{0}),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("rem"),
                    al_sym("val"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                      ),
                      al_sym("other_idx"),
                      int64_t{8},
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("rem")), int64_t{7}),
                    int64_t{1}
                  ),
                  sexp(al_sym("ret"), al_sym("rem"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nhn"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_hnode_remove",
                    al_sym("hn"),
                    al_sym("slot_idx"),
                    sexp(al_sym("xor"), al_sym("bm"), al_sym("bit"))
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("nhn"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("matched"), int64_t{2}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("depth"), int64_t{64}),
                sexp(al_sym("shr"), sexp(al_sym("call"), "rt_val_hash", al_sym("pk")), al_sym("depth")),
                int64_t{0}
              ),
              al_sym("h_rem")
            ),
            sexp(al_sym("call-void"), "rt_err_depth")
          )
        ),
        sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
      )
    ),
    sexp(
      al_sym("let-mv"),
      sexp(sexp(al_sym("nc"), al_sym("val")), sexp(al_sym("deld"), al_sym("i64"))),
      sexp(
        al_sym("call"),
        "rt_w1d_hnode_del",
        al_sym("el"),
        sexp(al_sym("shr"), al_sym("h_rem"), int64_t{5}),
        sexp(al_sym("+"), al_sym("depth"), int64_t{5}),
        al_sym("k")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("deld"), int64_t{0}),
        sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("nc")), int64_t{7}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("ns"), int64_t{1}),
            sexp(al_sym("ret"), sexp(nullptr), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ns"), int64_t{2}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("other_idx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("slot_idx"), int64_t{0}),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("rem"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                    ),
                    al_sym("other_idx"),
                    int64_t{8},
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("rem")), int64_t{7}),
                  int64_t{1}
                ),
                sexp(al_sym("ret"), al_sym("rem"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nhn"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_hnode_remove",
                  al_sym("hn"),
                  al_sym("slot_idx"),
                  sexp(al_sym("xor"), al_sym("bm"), al_sym("bit"))
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("nhn"), int64_t{1})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("ns"), int64_t{1}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("nc")), int64_t{7}),
            int64_t{1}
          )
        ),
        sexp(al_sym("ret"), al_sym("nc"), int64_t{1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("nhn"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_w1d_hnode_replace",
              al_sym("hn"),
              al_sym("slot_idx"),
              al_sym("nc")
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("nhn"), int64_t{1})
      )
    )
  )))), sexp(
    al_sym("routine"),
    "rt_w1d_map_del_h",
    sexp(
      sexp(al_sym("m"), al_sym("val")),
      sexp(al_sym("h"), al_sym("i64")),
      sexp(al_sym("k"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("root"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
            ),
            int64_t{16}
          )
        )
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("nroot"), al_sym("val")), sexp(al_sym("deld"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_w1d_hnode_del",
          al_sym("root"),
          al_sym("h"),
          int64_t{0},
          al_sym("k")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("deld"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("m"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("nroot")), int64_t{7}),
          sexp(al_sym("tailcall"), "rt_b_make_map")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("nroot")), int64_t{7}),
            int64_t{1}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hk"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_val_hash",
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nroot")), int64_t{1})
                    ),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("wrapped"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_hnode_mk1",
                  sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("hk"), int64_t{31})),
                  al_sym("nroot")
                )
              ),
              sexp(
                al_sym("cnt"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
                  ),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_alloc",
              sexp(al_sym("-"), al_sym("cnt"), int64_t{1}),
              al_sym("wrapped")
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
                ),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_map_alloc",
            sexp(al_sym("-"), al_sym("cnt"), int64_t{1}),
            al_sym("nroot")
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_w1d_map_del_slow",
    sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("call"), "rt_val_hash", al_sym("k")))),
      sexp(al_sym("tailcall"), "rt_w1d_map_del_h", al_sym("m"), al_sym("h"), al_sym("k"))
    )
  ), sexp(al_sym("routine"), "rt_b_map_del", sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
    sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("mp"),
      al_sym("ptr"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{0}),
      int64_t{6312}
    ),
    sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("root"),
      al_sym("val"),
      sexp(al_sym("load"), al_sym("val"), al_sym("mp"), int64_t{16})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
    sexp(al_sym("ret"), al_sym("m"))
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
      sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw"), int64_t{7})),
      sexp(al_sym("h"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
      sexp(
        al_sym("set!"),
        al_sym("h"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{13})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(al_sym("=="), al_sym("tg"), int64_t{7})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("seed"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                int64_t{0}
              )
            ),
            sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("kw"), al_sym("seed"))),
            sexp(
              al_sym("y"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
                int64_t{-4658895280553007687LL}
              )
            ),
            sexp(
              al_sym("z"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
                int64_t{-7723592293110705685LL}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("h"),
            sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("slen"), int64_t{16}),
              sexp(al_sym("tailcall"), "rt_w1d_map_del_slow", al_sym("m"), al_sym("k"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("seed"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("sn"),
                  al_sym("i64"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("xor"), al_sym("seed"), al_sym("slen")),
                    int64_t{-1800455987208640293LL}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("a"),
                      al_sym("i64"),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14}),
                        al_sym("seed")
                      )
                    ),
                    sexp(
                      al_sym("b"),
                      al_sym("i64"),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("loadx"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), al_sym("slen"), int64_t{1}, int64_t{6}),
                        al_sym("sn")
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("h"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                      sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("a"),
                        al_sym("i64"),
                        sexp(al_sym("xor"), sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})), al_sym("seed"))
                      ),
                      sexp(
                        al_sym("b"),
                        al_sym("i64"),
                        sexp(al_sym("xor"), sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("loadx"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), al_sym("slen"), int64_t{1}, int64_t{10})), al_sym("sn"))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("h"),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                        sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("or"), sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})), sexp(al_sym("or"), sexp(al_sym("shl"), sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), sexp(al_sym("shr"), al_sym("slen"), int64_t{1}), int64_t{1}, int64_t{14})), int64_t{8}), sexp(al_sym("shl"), sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("loadx"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), al_sym("slen"), int64_t{1}, int64_t{13})), int64_t{16})))),
                        sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("xor"), al_sym("wv"), al_sym("seed")))
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("h"),
                        sexp(al_sym("xor"), sexp(al_sym("*"), al_sym("a"), al_sym("sn")), sexp(al_sym("umulh"), al_sym("a"), al_sym("sn")))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("h"),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("*"), al_sym("seed"), al_sym("sn")),
                        sexp(al_sym("umulh"), al_sym("seed"), al_sym("sn"))
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_map_del_slow", al_sym("m"), al_sym("k"))
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("cp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("root")), int64_t{5})
          )
        ),
        sexp(
          al_sym("bm"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
        ),
        sexp(
          al_sym("bit"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("loadx"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32"))),
              sexp(al_sym("and"), al_sym("h"), int64_t{31}),
              int64_t{4},
              int64_t{0}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
        sexp(al_sym("ret"), al_sym("m"))
      ),
      sexp(al_sym("tailcall"), "rt_w1d_map_del_h", al_sym("m"), al_sym("h"), al_sym("k"))
    )
  ))))));
}

/// Part 28 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_key_rank` .. `rt_w1d_cmp_f64` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_28() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_key_rank",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
            sexp(al_sym("=="), al_sym("tg"), int64_t{6})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(al_sym("ret"), int64_t{2})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
          sexp(al_sym("ret"), int64_t{3})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("w"), int64_t{7}),
          sexp(al_sym("ret"), int64_t{4})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
          sexp(al_sym("ret"), int64_t{5})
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
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{152})
              ),
              sexp(al_sym("ret"), int64_t{6})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
              sexp(al_sym("ret"), int64_t{7})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
              sexp(al_sym("ret"), int64_t{8})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
              sexp(al_sym("ret"), int64_t{9})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
              sexp(al_sym("ret"), int64_t{11})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
              sexp(al_sym("ret"), int64_t{12})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
              sexp(al_sym("ret"), int64_t{13})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
              sexp(al_sym("ret"), int64_t{14})
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{10})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_cmp_i64",
      sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("a"), al_sym("b")),
          int64_t{-1},
          sexp(al_sym("if"), sexp(al_sym(">"), al_sym("a"), al_sym("b")), int64_t{1}, int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_cmp_num",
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
            sexp(al_sym("=="), al_sym("ta"), int64_t{0}),
            sexp(al_sym("=="), al_sym("tb"), int64_t{0})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_cmp_i64",
            sexp(al_sym("sar"), al_sym("wa"), int64_t{3}),
            sexp(al_sym("sar"), al_sym("wb"), int64_t{3})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sa"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ta"), int64_t{0}),
                sexp(al_sym("if"), sexp(al_sym("<"), al_sym("wa"), int64_t{0}), int64_t{-1}, int64_t{1}),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{6})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("sb"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tb"), int64_t{0}),
                sexp(al_sym("if"), sexp(al_sym("<"), al_sym("wb"), int64_t{0}), int64_t{-1}, int64_t{1}),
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
            sexp(al_sym("<"), al_sym("sa"), al_sym("sb")),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("sa"), al_sym("sb")),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ta"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("if"), sexp(al_sym(">"), al_sym("sa"), int64_t{0}), int64_t{-1}, int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tb"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("if"), sexp(al_sym(">"), al_sym("sa"), int64_t{0}), int64_t{1}, int64_t{-1})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("pa"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{6}))
              ),
              sexp(
                al_sym("pb"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{6}))
              ),
              sexp(
                al_sym("la"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pa"), int64_t{16})
              ),
              sexp(
                al_sym("lb"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pb"), int64_t{16})
              ),
              sexp(al_sym("mag_cmp"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
              sexp(al_sym("set!"), al_sym("mag_cmp"), int64_t{-1}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("la"), al_sym("lb")),
                sexp(al_sym("set!"), al_sym("mag_cmp"), int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("-"), al_sym("la"), int64_t{1}))),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym(">="), al_sym("i"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("da"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("loadx"), al_sym("i32"), al_sym("pa"), al_sym("i"), int64_t{4}, int64_t{24})
                          )
                        ),
                        sexp(
                          al_sym("db"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("loadx"), al_sym("i32"), al_sym("pb"), al_sym("i"), int64_t{4}, int64_t{24})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<"), al_sym("da"), al_sym("db")),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("mag_cmp"), int64_t{-1}),
                          sexp(al_sym("break"))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), al_sym("da"), al_sym("db")),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("mag_cmp"), int64_t{1}),
                          sexp(al_sym("break"))
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("sa"), int64_t{0}),
                sexp(al_sym("-"), int64_t{0}, al_sym("mag_cmp")),
                al_sym("mag_cmp")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_cmp_f64",
      sexp(sexp(al_sym("a"), al_sym("f64")), sexp(al_sym("b"), al_sym("f64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("f<"), al_sym("a"), al_sym("b")),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("f>"), al_sym("a"), al_sym("b")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("f=="), al_sym("a"), al_sym("b")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ba"), al_sym("i64"), sexp(al_sym("f64->bits"), al_sym("a"))),
            sexp(al_sym("bb"), al_sym("i64"), sexp(al_sym("f64->bits"), al_sym("b")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("ba"), al_sym("bb")),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("ba"), al_sym("bb")),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("f-ord"), al_sym("a"), al_sym("a")),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("f-ord"), al_sym("b"), al_sym("b")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(al_sym("ret"), int64_t{0})
    )
  );
}

/// Part 29 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_cmp_str` .. `rt_w1d_key_cache_sync` (9 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_29() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_cmp_str",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("oa"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{2})
          ),
          sexp(
            al_sym("ob"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{2})
          ),
          sexp(
            al_sym("la"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oa")), int64_t{8})
          ),
          sexp(
            al_sym("lb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ob")), int64_t{8})
          ),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
              al_sym("la"),
              al_sym("lb")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym(">="), al_sym("m"), int64_t{64})
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("shr"), al_sym("m"), int64_t{6})
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_cmp_bytes",
          sexp(al_sym("+"), al_sym("oa"), int64_t{16}),
          al_sym("la"),
          sexp(al_sym("+"), al_sym("ob"), int64_t{16}),
          al_sym("lb")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_key_cmp_push",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("index"), al_sym("i64")),
        sexp(al_sym("pending"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("val->i64"), al_sym("a")),
          sexp(al_sym("val->i64"), al_sym("b"))
        ),
        sexp(al_sym("ret"), al_sym("pending"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("pair"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_cons", al_sym("a"), al_sym("b"))
          ),
          sexp(
            al_sym("entry"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_b_cons",
              al_sym("pair"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("index"), int64_t{3}))
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_b_cons", al_sym("entry"), al_sym("pending"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_key_cmp_map_push",
      sexp(
        sexp(al_sym("maps"), al_sym("val")),
        sexp(al_sym("ka"), al_sym("val")),
        sexp(al_sym("kb"), al_sym("val")),
        sexp(al_sym("pending"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("ka")), int64_t{7}),
        sexp(al_sym("ret"), al_sym("pending"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("keys"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_cons", al_sym("ka"), al_sym("kb"))
          ),
          sexp(
            al_sym("payload"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_cons", al_sym("maps"), al_sym("keys"))
          ),
          sexp(
            al_sym("entry"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_b_cons",
              al_sym("payload"),
              sexp(al_sym("fix-word"), int64_t{-8})
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_b_cons", al_sym("entry"), al_sym("pending"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_key_cache_new",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cache"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w1d_alloc_nil_vec", int64_t{4})
          ),
          sexp(
            al_sym("table"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w1d_alloc_nil_vec", int64_t{8})
          ),
          sexp(
            al_sym("meta"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cache")), int64_t{5})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("meta")),
          int64_t{24},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("meta")),
          int64_t{40},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_key_store",
          sexp(al_sym("+"), al_sym("meta"), int64_t{16}),
          al_sym("table")
        ),
        sexp(al_sym("call-void"), "rt_w1d_key_cache_reindex", al_sym("cache"), al_sym("table")),
        sexp(al_sym("ret"), al_sym("cache"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_key_store",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_rem_slot",
        al_sym("addr"),
        sexp(al_sym("val->i64"), al_sym("v"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_key_bucket",
      sexp(sexp(al_sym("table"), al_sym("val")), sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("word"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{3})
          ),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("table")), int64_t{5})
          ),
          sexp(
            al_sym("mask"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{8}),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("slot"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("word"), sexp(al_sym("shr"), al_sym("word"), int64_t{17})),
                int64_t{-7046029254386353131LL}
              ),
              al_sym("mask")
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("+"),
            al_sym("p"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("slot"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_key_bucket_insert",
      sexp(sexp(al_sym("table"), al_sym("val")), sexp(al_sym("record"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("record")), int64_t{5})
          ),
          sexp(
            al_sym("v"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{16})
          ),
          sexp(
            al_sym("bucket"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_key_bucket", al_sym("table"), al_sym("v"))
          ),
          sexp(
            al_sym("next"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("bucket")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_key_store",
          sexp(al_sym("+"), al_sym("p"), int64_t{32}),
          al_sym("next")
        ),
        sexp(al_sym("call-void"), "rt_w1d_key_store", al_sym("bucket"), al_sym("record"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_key_cache_reindex",
      sexp(sexp(al_sym("cache"), al_sym("val")), sexp(al_sym("table"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("tp"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("table")), int64_t{5})
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tp")), int64_t{8})
          ),
          sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("-"), al_sym("cap"), int64_t{1})),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cache")), int64_t{5})
          ),
          sexp(
            al_sym("count"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{24}),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("cur"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{40})
          ),
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("tc-load"), al_sym("nursery-end")), al_sym("ns"))
          ),
          sexp(al_sym("adepth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth"))),
          sexp(
            al_sym("tbl_in_nurs"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("adepth"), int64_t{0}),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tp"), al_sym("ns")), al_sym("nsz"))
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
              sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("cap"), al_sym("count")), int64_t{6})
            )
          )
        ),
        sexp(
          al_sym("memset"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tp"), int64_t{16})),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
          sexp(al_sym("shl"), al_sym("cap"), int64_t{3})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{32},
          sexp(
            al_sym("shl"),
            sexp(
              al_sym("+"),
              sexp(al_sym("tc-load"), al_sym("gc-major-cnt")),
              sexp(al_sym("tc-load"), al_sym("gc-minor-cnt"))
            ),
            int64_t{3}
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cur"))),
              sexp(al_sym("cp"), al_sym("i64"), sexp(al_sym("-"), al_sym("cw"), int64_t{5})),
              sexp(
                al_sym("vw"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{16})
              ),
              sexp(al_sym("word"), al_sym("i64"), sexp(al_sym("shr"), al_sym("vw"), int64_t{3})),
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("xor"), al_sym("word"), sexp(al_sym("shr"), al_sym("word"), int64_t{17})),
                    int64_t{-7046029254386353131LL}
                  ),
                  al_sym("mask")
                )
              ),
              sexp(
                al_sym("bucket"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("tp"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("slot"), int64_t{3}))
                )
              ),
              sexp(
                al_sym("next"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("bucket")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("next")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("adepth"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("cp"), al_sym("ns")), al_sym("nsz")),
                  sexp(al_sym("=="), al_sym("nw"), int64_t{0}),
                  sexp(
                    al_sym("u>="),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("nw"), int64_t{5}), al_sym("ns")),
                    al_sym("nsz")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("cp")),
                int64_t{32},
                al_sym("next")
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(al_sym("+"), al_sym("cp"), int64_t{32}),
                al_sym("nw")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                al_sym("tbl_in_nurs"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("adepth"), int64_t{0}),
                  sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("cp"), al_sym("ns")), al_sym("nsz"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("bucket")),
                int64_t{0},
                al_sym("cur")
              ),
              sexp(al_sym("call-void"), "rt_rem_slot", al_sym("bucket"), al_sym("cw"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{40})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_key_cache_sync",
      sexp(sexp(al_sym("cache"), al_sym("val")), sexp(al_sym("table"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cache")), int64_t{5})
            ),
            int64_t{32}
          ),
          sexp(
            al_sym("shl"),
            sexp(
              al_sym("+"),
              sexp(al_sym("tc-load"), al_sym("gc-major-cnt")),
              sexp(al_sym("tc-load"), al_sym("gc-minor-cnt"))
            ),
            int64_t{3}
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_key_cache_reindex", al_sym("cache"), al_sym("table"))
      )
    )
  );
}

/// Part 30 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_key_cache_visit` .. `rt_w1d_key_prepare_push` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_30() {
  return sexp(sexp(al_sym("routine"), "rt_w1d_key_cache_visit", sexp(sexp(al_sym("cache"), al_sym("val")), sexp(al_sym("v"), al_sym("val"))), al_sym("->"), sexp(al_sym("val"), al_sym("i64")), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("mp0"),
        al_sym("i64"),
        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cache")), int64_t{5})
      ),
      sexp(
        al_sym("table"),
        al_sym("val"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), al_sym("mp0")),
          int64_t{16}
        )
      ),
      sexp(
        al_sym("epoch"),
        al_sym("i64"),
        sexp(
          al_sym("shl"),
          sexp(
            al_sym("+"),
            sexp(al_sym("tc-load"), al_sym("gc-major-cnt")),
            sexp(al_sym("tc-load"), al_sym("gc-minor-cnt"))
          ),
          int64_t{3}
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
          sexp(al_sym("i64->ptr"), al_sym("mp0")),
          int64_t{32}
        ),
        al_sym("epoch")
      ),
      sexp(al_sym("call-void"), "rt_w1d_key_cache_reindex", al_sym("cache"), al_sym("table"))
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("tp0"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("table")), int64_t{5})
        ),
        sexp(
          al_sym("cap0"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tp0")), int64_t{8})
        ),
        sexp(
          al_sym("word0"),
          al_sym("i64"),
          sexp(al_sym("shr"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{3})
        ),
        sexp(
          al_sym("slot0"),
          al_sym("i64"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("word0"), sexp(al_sym("shr"), al_sym("word0"), int64_t{17})),
              int64_t{-7046029254386353131LL}
            ),
            sexp(al_sym("-"), al_sym("cap0"), int64_t{1})
          )
        ),
        sexp(
          al_sym("bucket0"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            al_sym("tp0"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("slot0"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("cur"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("bucket0")),
            int64_t{0}
          )
        ),
        sexp(al_sym("steps"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{5})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{16}),
              sexp(al_sym("val->i64"), al_sym("v"))
            ),
            sexp(al_sym("ret"), al_sym("cur"), int64_t{0})
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(al_sym("load"), al_sym("val"), al_sym("p"), int64_t{32})
          )
        ),
        sexp(al_sym("set!"), al_sym("steps"), sexp(al_sym("+"), al_sym("steps"), int64_t{1})),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("steps"), int64_t{64}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
            ),
            sexp(al_sym("set!"), al_sym("steps"), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("count0"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("mp0")),
                int64_t{24}
              ),
              int64_t{3}
            )
          ),
          sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{48}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("count0"), al_sym("cap0")),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
            sexp(al_sym("u>="), al_sym("nxt"), al_sym("hp0")),
            sexp(al_sym("u<="), al_sym("nxt"), al_sym("lim"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("rp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0"))),
                sexp(
                  al_sym("record"),
                  al_sym("val"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp0"), int64_t{5}))
                ),
                sexp(
                  al_sym("head"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("mp0")),
                    int64_t{40}
                  )
                ),
                sexp(
                  al_sym("bnext"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("bucket0")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                sexp(
                  al_sym("nsz"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("tc-load"), al_sym("nursery-end")), al_sym("ns"))
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{0}, int64_t{12392}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{8}, int64_t{4}),
              sexp(al_sym("store"), al_sym("val"), al_sym("rp"), int64_t{16}, al_sym("v")),
              sexp(al_sym("store"), al_sym("val"), al_sym("rp"), int64_t{24}, sexp(nullptr)),
              sexp(al_sym("store"), al_sym("val"), al_sym("rp"), int64_t{32}, al_sym("bnext")),
              sexp(al_sym("store"), al_sym("val"), al_sym("rp"), int64_t{40}, al_sym("head")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("mp0")),
                int64_t{24},
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("count0"), int64_t{1}), int64_t{3})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("mp0"), al_sym("ns")), al_sym("nsz")),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("mp0")),
                  int64_t{40},
                  al_sym("record")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(al_sym("+"), al_sym("mp0"), int64_t{40}),
                  sexp(al_sym("val->i64"), al_sym("record"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tp0"), al_sym("ns")), al_sym("nsz")),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("bucket0")),
                  int64_t{0},
                  al_sym("record")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  al_sym("bucket0"),
                  sexp(al_sym("val->i64"), al_sym("record"))
                )
              ),
              sexp(al_sym("ret"), al_sym("record"), int64_t{1})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("record"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_w1d_alloc_nil_vec", int64_t{4})
        ),
        sexp(
          al_sym("count"),
          al_sym("i64"),
          sexp(
            al_sym("shr"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cache")), int64_t{5})
              ),
              int64_t{24}
            ),
            int64_t{3}
          )
        ),
        sexp(
          al_sym("cap"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("table")), int64_t{5})
            ),
            int64_t{8}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("count"), al_sym("cap")),
          sexp(al_sym("<"), al_sym("cap"), int64_t{16777216})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ncap"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("cap"), int64_t{4194304}),
                sexp(al_sym("shl"), al_sym("cap"), int64_t{2}),
                int64_t{16777216}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("ncap"), int64_t{6}))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("table"),
            sexp(al_sym("call"), "rt_w1d_alloc_nil_vec", al_sym("ncap"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_key_store",
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cache")), int64_t{5}),
              int64_t{16}
            ),
            al_sym("table")
          ),
          sexp(al_sym("call-void"), "rt_w1d_key_cache_reindex", al_sym("cache"), al_sym("table"))
        ),
        sexp(al_sym("call-void"), "rt_w1d_key_cache_sync", al_sym("cache"), al_sym("table"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("mp"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cache")), int64_t{5})
          ),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("record")), int64_t{5})
          ),
          sexp(
            al_sym("head"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("mp")), int64_t{40})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("mp")),
          int64_t{24},
          sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("count"), int64_t{1}), int64_t{3})
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_key_store",
          sexp(al_sym("+"), al_sym("p"), int64_t{16}),
          al_sym("v")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_key_store",
          sexp(al_sym("+"), al_sym("p"), int64_t{40}),
          al_sym("head")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_key_store",
          sexp(al_sym("+"), al_sym("mp"), int64_t{40}),
          al_sym("record")
        ),
        sexp(al_sym("call-void"), "rt_w1d_key_bucket_insert", al_sym("table"), al_sym("record"))
      ),
      sexp(al_sym("ret"), al_sym("record"), int64_t{1})
    )
  )), sexp(
    al_sym("routine"),
    "rt_w1d_key_prepare_push",
    sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("pending"), al_sym("val"))),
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
        sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
        sexp(al_sym("tailcall"), "rt_b_cons", al_sym("v"), al_sym("pending"))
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
              sexp(al_sym("=="), al_sym("sub"), int64_t{168})
            ),
            sexp(al_sym("tailcall"), "rt_b_cons", al_sym("v"), al_sym("pending"))
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("pending"))
    )
  ));
}

/// Part 31 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_key_prepare`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_31() {
  return sexp(sexp(al_sym("routine"), "rt_w1d_key_prepare", sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("cache"), al_sym("val"))), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("let-mv"), sexp(sexp(al_sym("root"), al_sym("val")), sexp(al_sym("fresh"), al_sym("i64"))), sexp(al_sym("call"), "rt_w1d_key_cache_visit", al_sym("cache"), al_sym("m")), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("fresh"), int64_t{0}),
    sexp(al_sym("ret"), al_sym("root"))
  ), sexp(al_sym("let"), sexp(
    sexp(al_sym("pending"), al_sym("val"), sexp(nullptr)),
    sexp(al_sym("cur"), al_sym("val"), al_sym("m")),
    sexp(al_sym("has_cur"), al_sym("i64"), int64_t{1}),
    sexp(al_sym("is_root"), al_sym("i64"), int64_t{1})
  ), sexp(al_sym("while"), sexp(
    al_sym("or"),
    sexp(al_sym("!="), al_sym("has_cur"), int64_t{0}),
    sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("pending")), int64_t{7})
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
    sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("has_cur"), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("top"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pending")), int64_t{1})
            ),
            int64_t{8}
          )
        )
      ),
      sexp(
        al_sym("set!"),
        al_sym("pending"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pending")), int64_t{1})
          ),
          int64_t{16}
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("top")), int64_t{8}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("record"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pending")), int64_t{1})
                ),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("p1"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pending")), int64_t{1})
                ),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("raw"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("p1")), int64_t{1})
                ),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("pending"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("p1")), int64_t{1})
              ),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("map_val"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("record")), int64_t{5})
                  ),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("map_val")), int64_t{5})
                  ),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("sorted"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w1d_sort_keys", al_sym("raw"), al_sym("n"), al_sym("cache"))
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_key_store",
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("record")), int64_t{5}),
                int64_t{24}
              ),
              al_sym("sorted")
            )
          ),
          sexp(al_sym("continue"))
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("cur"), al_sym("top")),
          sexp(al_sym("set!"), al_sym("has_cur"), int64_t{1})
        )
      )
    )
  ), sexp(al_sym("set!"), al_sym("has_cur"), int64_t{0}), sexp(al_sym("let"), sexp(sexp(al_sym("memo"), al_sym("val"), al_sym("root"))), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("is_root"), int64_t{0}),
    sexp(
      al_sym("let-mv"),
      sexp(sexp(al_sym("record"), al_sym("val")), sexp(al_sym("added"), al_sym("i64"))),
      sexp(al_sym("call"), "rt_w1d_key_cache_visit", al_sym("cache"), al_sym("cur")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("added"), int64_t{0}),
        sexp(al_sym("continue"))
      ),
      sexp(al_sym("set!"), al_sym("memo"), al_sym("record"))
    ),
    sexp(al_sym("set!"), al_sym("is_root"), int64_t{0})
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cur"))),
    sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("cw"), int64_t{7}))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("a"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cw"), int64_t{1})),
            int64_t{8}
          )
        ),
        sexp(
          al_sym("b"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cw"), int64_t{1})),
            int64_t{16}
          )
        ),
        sexp(al_sym("aw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
        sexp(al_sym("atg"), al_sym("i64"), sexp(al_sym("and"), al_sym("aw"), int64_t{7})),
        sexp(al_sym("bw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
        sexp(al_sym("btg"), al_sym("i64"), sexp(al_sym("and"), al_sym("bw"), int64_t{7})),
        sexp(al_sym("a_cont"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("b_cont"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("atg"), int64_t{1}),
        sexp(al_sym("set!"), al_sym("a_cont"), int64_t{1}),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("atg"), int64_t{5}),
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
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("aw"), int64_t{5})),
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
                sexp(al_sym("=="), al_sym("sub"), int64_t{168})
              ),
              sexp(al_sym("set!"), al_sym("a_cont"), int64_t{1})
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("btg"), int64_t{1}),
        sexp(al_sym("set!"), al_sym("b_cont"), int64_t{1}),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("btg"), int64_t{5}),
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
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("bw"), int64_t{5})),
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
                sexp(al_sym("=="), al_sym("sub"), int64_t{168})
              ),
              sexp(al_sym("set!"), al_sym("b_cont"), int64_t{1})
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("a_cont"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("b_cont"), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("pending"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("b"), al_sym("pending"))
            )
          ),
          sexp(al_sym("set!"), al_sym("cur"), al_sym("a")),
          sexp(al_sym("set!"), al_sym("has_cur"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("b_cont"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("b")),
            sexp(al_sym("set!"), al_sym("has_cur"), int64_t{1})
          )
        )
      )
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cw"), int64_t{5})),
            int64_t{0}
          ),
          int64_t{248}
        ),
        int64_t{104}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("vnode"), al_sym("val"), al_sym("cur")),
          sexp(
            al_sym("i"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cw"), int64_t{5})),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("i"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1})),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("item"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("vnode")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("iw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("item"))),
              sexp(al_sym("itg"), al_sym("i64"), sexp(al_sym("and"), al_sym("iw"), int64_t{7})),
              sexp(al_sym("ic"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("itg"), int64_t{1}),
              sexp(al_sym("set!"), al_sym("ic"), int64_t{1}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("itg"), int64_t{5}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("iw"), int64_t{5})), int64_t{0}), int64_t{248}))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("or"), sexp(al_sym("=="), al_sym("sub"), int64_t{104}), sexp(al_sym("=="), al_sym("sub"), int64_t{168})),
                    sexp(al_sym("set!"), al_sym("ic"), int64_t{1})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ic"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("has_cur"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("item")),
                  sexp(al_sym("set!"), al_sym("has_cur"), int64_t{1})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("pending"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("cur"), al_sym("pending"))
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("item"))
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
            al_sym("raw"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w1d_map_keys_raw", al_sym("cur"))
          ),
          sexp(al_sym("mcur"), al_sym("val"), al_sym("raw")),
          sexp(al_sym("mval"), al_sym("val"), al_sym("cur"))
        ),
        sexp(
          al_sym("set!"),
          al_sym("pending"),
          sexp(al_sym("call"), "rt_b_cons", al_sym("raw"), al_sym("pending"))
        ),
        sexp(
          al_sym("set!"),
          al_sym("pending"),
          sexp(al_sym("call"), "rt_b_cons", al_sym("memo"), al_sym("pending"))
        ),
        sexp(
          al_sym("set!"),
          al_sym("pending"),
          sexp(
            al_sym("call"),
            "rt_b_cons",
            sexp(al_sym("fix-word"), int64_t{8}),
            al_sym("pending")
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("mcur")), int64_t{7}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("k"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("mcur")), int64_t{1})
                  ),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("value"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_map_get_raw", al_sym("mval"), al_sym("k"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("pending"),
              sexp(al_sym("call"), "rt_w1d_key_prepare_push", al_sym("value"), al_sym("pending"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("pending"),
              sexp(al_sym("call"), "rt_w1d_key_prepare_push", al_sym("k"), al_sym("pending"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("mcur"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("mcur")), int64_t{1})
                ),
                int64_t{16}
              )
            )
          )
        )
      )
    )
  )))), sexp(al_sym("ret"), al_sym("root"))))));
}

/// Part 32 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_key_cmp` .. `rt_w1d_key_cmp_charge` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_32() {
  return sexp(sexp(al_sym("routine"), "rt_w1d_key_cmp", sexp(
    sexp(al_sym("a"), al_sym("val")),
    sexp(al_sym("b"), al_sym("val")),
    sexp(al_sym("initial"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("let"), sexp(
    sexp(al_sym("left"), al_sym("val"), al_sym("a")),
    sexp(al_sym("right"), al_sym("val"), al_sym("b")),
    sexp(al_sym("pending"), al_sym("val"), sexp(nullptr)),
    sexp(al_sym("cache"), al_sym("val"), al_sym("initial"))
  ), sexp(al_sym("while"), sexp(al_sym("=="), int64_t{1}, int64_t{1}), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
    sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
  ), sexp(al_sym("if"), sexp(
    al_sym("!="),
    sexp(al_sym("val->i64"), al_sym("left")),
    sexp(al_sym("val->i64"), al_sym("right"))
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("ra"),
        al_sym("i64"),
        sexp(al_sym("call"), "rt_w1d_key_rank", al_sym("left"))
      ),
      sexp(
        al_sym("rb"),
        al_sym("i64"),
        sexp(al_sym("call"), "rt_w1d_key_rank", al_sym("right"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("ra"), al_sym("rb")),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">"), al_sym("ra"), al_sym("rb")),
      sexp(al_sym("ret"), int64_t{1})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{5}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lt"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("left")), int64_t{1})
              ),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("rt"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("right")), int64_t{1})
              ),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("lh"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("left")), int64_t{1})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("rh"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("right")), int64_t{1})
              ),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("val->i64"), al_sym("lh")),
            sexp(al_sym("val->i64"), al_sym("rh"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("left"), al_sym("lt")),
            sexp(al_sym("set!"), al_sym("right"), al_sym("rt"))
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("pending"),
              sexp(
                al_sym("call"),
                "rt_w1d_key_cmp_push",
                al_sym("lt"),
                al_sym("rt"),
                int64_t{0},
                al_sym("pending")
              )
            ),
            sexp(al_sym("set!"), al_sym("left"), al_sym("lh")),
            sexp(al_sym("set!"), al_sym("right"), al_sym("rh"))
          )
        ),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("ra"), int64_t{6}),
        sexp(al_sym("=="), al_sym("ra"), int64_t{7})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("la"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ra"), int64_t{6}),
              sexp(
                al_sym("sar"),
                sexp(al_sym("val->i64"), sexp(al_sym("call"), "rt_b_vec_len", al_sym("left"))),
                int64_t{3}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("left")), int64_t{5})
                ),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("lb"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ra"), int64_t{6}),
              sexp(
                al_sym("sar"),
                sexp(al_sym("val->i64"), sexp(al_sym("call"), "rt_b_vec_len", al_sym("right"))),
                int64_t{3}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("right")), int64_t{5})
                ),
                int64_t{8}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("la"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ra"), int64_t{6}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("la"), int64_t{1}),
                sexp(
                  al_sym("set!"),
                  al_sym("pending"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_key_cmp_push",
                    al_sym("left"),
                    al_sym("right"),
                    int64_t{1},
                    al_sym("pending")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("left"),
                sexp(
                  al_sym("call"),
                  "rt_b_vec_ref",
                  al_sym("left"),
                  sexp(al_sym("fix-word"), int64_t{0})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("right"),
                sexp(
                  al_sym("call"),
                  "rt_b_vec_ref",
                  al_sym("right"),
                  sexp(al_sym("fix-word"), int64_t{0})
                )
              ),
              sexp(al_sym("continue"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("ka"), al_sym("val"), sexp(nullptr)),
                sexp(al_sym("kb"), al_sym("val"), sexp(nullptr))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("la"), int64_t{1}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("ka"),
                    sexp(al_sym("call"), "rt_w1d_map_keys_raw", al_sym("left"))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("kb"),
                    sexp(al_sym("call"), "rt_w1d_map_keys_raw", al_sym("right"))
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("cache")), int64_t{7}),
                    sexp(al_sym("set!"), al_sym("cache"), sexp(al_sym("call"), "rt_w1d_key_cache_new"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("a_record"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_w1d_key_prepare", al_sym("left"), al_sym("cache"))
                      ),
                      sexp(
                        al_sym("b_record"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_w1d_key_prepare", al_sym("right"), al_sym("cache"))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("ka"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a_record")), int64_t{5})),
                        int64_t{24}
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("kb"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b_record")), int64_t{5})),
                        int64_t{24}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("maps"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("left"), al_sym("right"))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("pending"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_key_cmp_map_push",
                    al_sym("maps"),
                    al_sym("ka"),
                    al_sym("kb"),
                    al_sym("pending")
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("left"), al_sym("ka")),
              sexp(al_sym("set!"), al_sym("right"), al_sym("kb")),
              sexp(al_sym("continue"))
            )
          )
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
              "rt_w1d_key_cmp_atom",
              al_sym("left"),
              al_sym("right"),
              al_sym("ra")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("c"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    )
  )), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("pending")), int64_t{7}),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("p"),
        al_sym("ptr"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pending")), int64_t{1})
        )
      ),
      sexp(
        al_sym("item"),
        al_sym("val"),
        sexp(al_sym("load"), al_sym("val"), al_sym("p"), int64_t{8})
      ),
      sexp(
        al_sym("ip"),
        al_sym("ptr"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("item")), int64_t{1})
        )
      ),
      sexp(
        al_sym("pair"),
        al_sym("val"),
        sexp(al_sym("load"), al_sym("val"), al_sym("ip"), int64_t{8})
      ),
      sexp(
        al_sym("index"),
        al_sym("i64"),
        sexp(
          al_sym("sar"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("ip"), int64_t{16}),
          int64_t{3}
        )
      ),
      sexp(
        al_sym("values_ptr"),
        al_sym("ptr"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pair")), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("set!"),
      al_sym("pending"),
      sexp(al_sym("load"), al_sym("val"), al_sym("p"), int64_t{16})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("index"), int64_t{0}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("maps"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("values_ptr"), int64_t{8})
          ),
          sexp(
            al_sym("keys"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("values_ptr"), int64_t{16})
          ),
          sexp(
            al_sym("kp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("keys")), int64_t{1})
            )
          ),
          sexp(
            al_sym("ka"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("kp"), int64_t{8})
          ),
          sexp(
            al_sym("kb"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("kp"), int64_t{16})
          ),
          sexp(
            al_sym("ap"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ka")), int64_t{1})
            )
          ),
          sexp(
            al_sym("bp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("kb")), int64_t{1})
            )
          ),
          sexp(
            al_sym("k_a"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("ap"), int64_t{8})
          ),
          sexp(
            al_sym("k_b"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("bp"), int64_t{8})
          ),
          sexp(
            al_sym("next_a"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("ap"), int64_t{16})
          ),
          sexp(
            al_sym("next_b"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("bp"), int64_t{16})
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("left"),
          sexp(
            al_sym("call"),
            "rt_b_map_get_raw",
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("maps")), int64_t{1})
              ),
              int64_t{8}
            ),
            al_sym("k_a")
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("right"),
          sexp(
            al_sym("call"),
            "rt_b_map_get_raw",
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("maps")), int64_t{1})
              ),
              int64_t{16}
            ),
            al_sym("k_b")
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("pending"),
          sexp(
            al_sym("call"),
            "rt_w1d_key_cmp_map_push",
            al_sym("maps"),
            al_sym("next_a"),
            al_sym("next_b"),
            al_sym("pending")
          )
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("left"),
          sexp(al_sym("load"), al_sym("val"), al_sym("values_ptr"), int64_t{8})
        ),
        sexp(
          al_sym("set!"),
          al_sym("right"),
          sexp(al_sym("load"), al_sym("val"), al_sym("values_ptr"), int64_t{16})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("index"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("val->i64"), sexp(al_sym("call"), "rt_b_vec_len", al_sym("left"))),
                  int64_t{3}
                )
              ),
              sexp(
                al_sym("idx"),
                al_sym("val"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("index"), int64_t{3}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), sexp(al_sym("+"), al_sym("index"), int64_t{1}), al_sym("n")),
              sexp(
                al_sym("set!"),
                al_sym("pending"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_key_cmp_push",
                  al_sym("left"),
                  al_sym("right"),
                  sexp(al_sym("+"), al_sym("index"), int64_t{1}),
                  al_sym("pending")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("left"),
              sexp(al_sym("call"), "rt_b_vec_ref", al_sym("left"), al_sym("idx"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("right"),
              sexp(al_sym("call"), "rt_b_vec_ref", al_sym("right"), al_sym("idx"))
            )
          )
        )
      )
    )
  )), sexp(al_sym("ret"), int64_t{0}))), sexp(
    al_sym("routine"),
    "rt_w1d_key_cmp_charge",
    sexp(
      sexp(al_sym("a"), al_sym("val")),
      sexp(al_sym("b"), al_sym("val")),
      sexp(al_sym("ra"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
        sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
        sexp(al_sym("sh"), al_sym("i64"), int64_t{-1}),
        sexp(al_sym("m"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("ra"), int64_t{0}),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{6}),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{6})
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
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              al_sym("na"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{6})),
                int64_t{16}
              )
            ),
            sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("shl"), al_sym("na"), int64_t{2}))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("ra"), int64_t{8}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("la"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                int64_t{24}
              )
            ),
            sexp(
              al_sym("lb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("m"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
              al_sym("la"),
              al_sym("lb")
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("ra"), int64_t{9}),
          sexp(al_sym("=="), al_sym("ra"), int64_t{11})
        ),
        sexp(al_sym("set!"), al_sym("sh"), int64_t{3})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("ra"), int64_t{12}),
          sexp(al_sym("=="), al_sym("ra"), int64_t{13})
        ),
        sexp(al_sym("set!"), al_sym("sh"), int64_t{2})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("ra"), int64_t{14}),
        sexp(al_sym("set!"), al_sym("sh"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("sh"), int64_t{0}),
        sexp(
          al_sym("let"),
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
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              al_sym("na"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                int64_t{8}
              )
            ),
            sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("shl"), al_sym("na"), al_sym("sh")))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("m"), int64_t{64}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("shr"), al_sym("m"), int64_t{6})
        )
      ),
      sexp(al_sym("ret"))
    )
  ));
}

/// Part 33 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_key_cmp_atom` .. `rt_w1d_alloc_nil_vec` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_33() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_w1d_key_cmp_atom",
    sexp(
      sexp(al_sym("a"), al_sym("val")),
      sexp(al_sym("b"), al_sym("val")),
      sexp(al_sym("ra"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("ra"), int64_t{0}),
          sexp(al_sym(">="), al_sym("ra"), int64_t{8})
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1d_key_cmp_charge",
        al_sym("a"),
        al_sym("b"),
        al_sym("ra")
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{0}),
      sexp(al_sym("tailcall"), "rt_w1d_cmp_num", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fa"),
            al_sym("f64"),
            sexp(
              al_sym("load"),
              al_sym("f64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("fb"),
            al_sym("f64"),
            sexp(
              al_sym("load"),
              al_sym("f64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5})
              ),
              int64_t{8}
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_cmp_f64", al_sym("fa"), al_sym("fb"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{2}),
      sexp(al_sym("tailcall"), "rt_w1d_cmp_str", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{3}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sa"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("a"))),
              int64_t{5}
            )
          ),
          sexp(
            al_sym("sb"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
              int64_t{5}
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_cmp_str", al_sym("sa"), al_sym("sb"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{4}),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{8}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("oa"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
            )
          ),
          sexp(
            al_sym("ob"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5})
            )
          ),
          sexp(
            al_sym("sa"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("oa"), int64_t{8})
          ),
          sexp(
            al_sym("sb"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("ob"), int64_t{8})
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_cmp_bytes",
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sa")), int64_t{2}),
            sexp(
              al_sym("+"),
              int64_t{16},
              sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{16})
            )
          ),
          sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{24}),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sb")), int64_t{2}),
            sexp(
              al_sym("+"),
              int64_t{16},
              sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{16})
            )
          ),
          sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{24})
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{9}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("oa"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
            )
          ),
          sexp(
            al_sym("ob"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5})
            )
          ),
          sexp(
            al_sym("la"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{8})
          ),
          sexp(
            al_sym("lb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("la")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("va"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i64"), al_sym("oa"), al_sym("i"), int64_t{8}, int64_t{16})
                ),
                sexp(
                  al_sym("vb"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i64"), al_sym("ob"), al_sym("i"), int64_t{8}, int64_t{16})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("va"), al_sym("vb")),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("va"), al_sym("vb")),
                sexp(al_sym("ret"), int64_t{1})
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{11}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("oa"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
            )
          ),
          sexp(
            al_sym("ob"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5})
            )
          ),
          sexp(
            al_sym("la"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{8})
          ),
          sexp(
            al_sym("lb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("la")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("fa"),
                  al_sym("f64"),
                  sexp(al_sym("loadx"), al_sym("f64"), al_sym("oa"), al_sym("i"), int64_t{8}, int64_t{16})
                ),
                sexp(
                  al_sym("fb"),
                  al_sym("f64"),
                  sexp(al_sym("loadx"), al_sym("f64"), al_sym("ob"), al_sym("i"), int64_t{8}, int64_t{16})
                ),
                sexp(
                  al_sym("cf"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1d_cmp_f64", al_sym("fa"), al_sym("fb"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("cf"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("cf"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{12}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("oa"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
            )
          ),
          sexp(
            al_sym("ob"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5})
            )
          ),
          sexp(
            al_sym("la"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{8})
          ),
          sexp(
            al_sym("lb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("la")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("fa"),
                  al_sym("f64"),
                  sexp(
                    al_sym("f32->f64"),
                    sexp(al_sym("loadx"), al_sym("f32"), al_sym("oa"), al_sym("i"), int64_t{4}, int64_t{16})
                  )
                ),
                sexp(
                  al_sym("fb"),
                  al_sym("f64"),
                  sexp(
                    al_sym("f32->f64"),
                    sexp(al_sym("loadx"), al_sym("f32"), al_sym("ob"), al_sym("i"), int64_t{4}, int64_t{16})
                  )
                ),
                sexp(
                  al_sym("cf"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1d_cmp_f64", al_sym("fa"), al_sym("fb"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("cf"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("cf"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{13}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("oa"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
            )
          ),
          sexp(
            al_sym("ob"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5})
            )
          ),
          sexp(
            al_sym("la"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{8})
          ),
          sexp(
            al_sym("lb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("la")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("va"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("oa"), al_sym("i"), int64_t{4}, int64_t{16})
                  )
                ),
                sexp(
                  al_sym("vb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("ob"), al_sym("i"), int64_t{4}, int64_t{16})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("va"), al_sym("vb")),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("va"), al_sym("vb")),
                sexp(al_sym("ret"), int64_t{1})
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{14}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("oa"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
            )
          ),
          sexp(
            al_sym("ob"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5})
            )
          ),
          sexp(
            al_sym("la"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{8})
          ),
          sexp(
            al_sym("lb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("la")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("va"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i8"), al_sym("oa"), al_sym("i"), int64_t{1}, int64_t{16})
                  )
                ),
                sexp(
                  al_sym("vb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i8"), al_sym("ob"), al_sym("i"), int64_t{1}, int64_t{16})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("va"), al_sym("vb")),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("va"), al_sym("vb")),
                sexp(al_sym("ret"), int64_t{1})
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("sa"), al_sym("val"), sexp(al_sym("call"), "rt_b_str", al_sym("a"))),
        sexp(al_sym("sb"), al_sym("val"), sexp(al_sym("call"), "rt_b_str", al_sym("b")))
      ),
      sexp(al_sym("tailcall"), "rt_w1d_cmp_str", al_sym("sa"), al_sym("sb"))
    )
  ), sexp(
    al_sym("routine"),
    "rt_w1d_alloc_nil_vec",
    sexp(sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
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
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("pp"),
        int64_t{0},
        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("n")),
        sexp(
          al_sym("storex"),
          al_sym("val"),
          al_sym("pp"),
          al_sym("i"),
          int64_t{8},
          int64_t{16},
          sexp(nullptr)
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
      )
    )
  ));
}

/// Part 34a of the Group B HAMT map routine bundle: `rt_w1d_hnode_fill_keys`, `rt_w1d_sort_keys_vec`, `rt_w1d_sort_keys`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_34a() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_w1d_hnode_fill_keys",
    sexp(
      sexp(al_sym("hn"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("idx"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("hp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
          )
        ),
        sexp(
          al_sym("ns"),
          al_sym("i64"),
          sexp(
            al_sym("shr"),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("hp"), int64_t{0}),
                int64_t{8}
              ),
              int64_t{16}
            ),
            int64_t{3}
          )
        ),
        sexp(
          al_sym("dp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{5})
          )
        ),
        sexp(
          al_sym("lim"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{8})
        ),
        sexp(al_sym("pos"), al_sym("i64"), al_sym("idx")),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("el"),
              al_sym("val"),
              sexp(al_sym("loadx"), al_sym("val"), al_sym("hp"), al_sym("i"), int64_t{8}, int64_t{16})
            ),
            sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("lim")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("storex"),
                  al_sym("val"),
                  al_sym("dp"),
                  al_sym("pos"),
                  int64_t{8},
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("pos"),
              sexp(
                al_sym("call"),
                "rt_w1d_hnode_fill_keys",
                al_sym("el"),
                al_sym("dst"),
                al_sym("pos")
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("pos"))
    )
  ), sexp(al_sym("routine"), "rt_w1d_sort_keys_vec", sexp(
    sexp(al_sym("v0"), al_sym("val")),
    sexp(al_sym("v1"), al_sym("val")),
    sexp(al_sym("n"), al_sym("i64")),
    sexp(al_sym("cache"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("let"), sexp(
    sexp(al_sym("src"), al_sym("val"), al_sym("v0")),
    sexp(al_sym("dst"), al_sym("val"), al_sym("v1")),
    sexp(al_sym("width"), al_sym("i64"), int64_t{1}),
    sexp(
      al_sym("is_sb"),
      al_sym("b1"),
      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
    )
  ), sexp(al_sym("while"), sexp(al_sym("<"), al_sym("width"), al_sym("n")), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("lo"), al_sym("i64"), int64_t{0})),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("lo"), al_sym("n")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("mid"), al_sym("i64"), sexp(al_sym("+"), al_sym("lo"), al_sym("width"))),
          sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("+"), al_sym("mid"), al_sym("width")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("mid"), al_sym("n")),
          sexp(al_sym("set!"), al_sym("mid"), al_sym("n"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("hi"), al_sym("n")),
          sexp(al_sym("set!"), al_sym("hi"), al_sym("n"))
        ),
        sexp(
          al_sym("if"),
          al_sym("is_sb"),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("-"), al_sym("hi"), al_sym("lo"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("il"), al_sym("i64"), al_sym("lo")),
            sexp(al_sym("ir"), al_sym("i64"), al_sym("mid")),
            sexp(al_sym("ok"), al_sym("i64"), al_sym("lo"))
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("il"), al_sym("mid")),
              sexp(al_sym("<"), al_sym("ir"), al_sym("hi"))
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
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{5})
                    ),
                    al_sym("il"),
                    int64_t{8},
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("er"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{5})
                    ),
                    al_sym("ir"),
                    int64_t{8},
                    int64_t{16}
                  )
                ),
                sexp(al_sym("wl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el"))),
                sexp(al_sym("wr"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("er"))),
                sexp(al_sym("c"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                al_sym("is_sb"),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(al_sym("call"), "rt_w1d_key_cmp", al_sym("el"), al_sym("er"), al_sym("cache"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wl"), al_sym("wr")), int64_t{7}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("c"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<="), al_sym("wl"), al_sym("wr")),
                      int64_t{0},
                      int64_t{1}
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wl"), int64_t{7}), int64_t{2}),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wr"), int64_t{7}), int64_t{2})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("wl"), al_sym("wr")),
                      sexp(
                        al_sym("set!"),
                        al_sym("c"),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_cmp_bytes",
                          sexp(al_sym("+"), al_sym("wl"), int64_t{14}),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wl")), int64_t{6}),
                          sexp(al_sym("+"), al_sym("wr"), int64_t{14}),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wr")), int64_t{6})
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("c"),
                      sexp(al_sym("call"), "rt_w1d_key_cmp", al_sym("el"), al_sym("er"), al_sym("cache"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("c"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("storex"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{5})
                    ),
                    al_sym("ok"),
                    int64_t{8},
                    int64_t{16},
                    al_sym("el")
                  ),
                  sexp(al_sym("set!"), al_sym("il"), sexp(al_sym("+"), al_sym("il"), int64_t{1}))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("storex"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{5})
                    ),
                    al_sym("ok"),
                    int64_t{8},
                    int64_t{16},
                    al_sym("er")
                  ),
                  sexp(al_sym("set!"), al_sym("ir"), sexp(al_sym("+"), al_sym("ir"), int64_t{1}))
                )
              ),
              sexp(al_sym("set!"), al_sym("ok"), sexp(al_sym("+"), al_sym("ok"), int64_t{1}))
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
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{5})
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{5})
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("il"), al_sym("mid")),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                al_sym("dp"),
                al_sym("ok"),
                int64_t{8},
                int64_t{16},
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  al_sym("sp"),
                  al_sym("il"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("set!"), al_sym("il"), sexp(al_sym("+"), al_sym("il"), int64_t{1})),
              sexp(al_sym("set!"), al_sym("ok"), sexp(al_sym("+"), al_sym("ok"), int64_t{1}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("ir"), al_sym("hi")),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                al_sym("dp"),
                al_sym("ok"),
                int64_t{8},
                int64_t{16},
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  al_sym("sp"),
                  al_sym("ir"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("set!"), al_sym("ir"), sexp(al_sym("+"), al_sym("ir"), int64_t{1})),
              sexp(al_sym("set!"), al_sym("ok"), sexp(al_sym("+"), al_sym("ok"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("lo"),
          sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("width"), int64_t{1}))
        )
      )
    )
  ), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("tmp"), al_sym("val"), al_sym("src"))),
    sexp(al_sym("set!"), al_sym("src"), al_sym("dst")),
    sexp(al_sym("set!"), al_sym("dst"), al_sym("tmp"))
  ), sexp(al_sym("set!"), al_sym("width"), sexp(al_sym("shl"), al_sym("width"), int64_t{1}))), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("totc"),
        al_sym("i64"),
        sexp(
          al_sym("+"),
          sexp(al_sym("shl"), al_sym("n"), int64_t{4}),
          sexp(al_sym("shl"), al_sym("n"), int64_t{3})
        )
      ),
      sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
      sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totc")))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
      sexp(
        al_sym("progn"),
        sexp(al_sym("hp-set"), al_sym("nxt")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{5})
              )
            ),
            sexp(al_sym("out"), al_sym("val"), sexp(nullptr)),
            sexp(al_sym("p"), al_sym("i64"), al_sym("cur")),
            sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{1}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">="), al_sym("j"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{0}, int64_t{6152}),
              sexp(
                al_sym("store"),
                al_sym("val"),
                al_sym("cp"),
                int64_t{8},
                sexp(al_sym("loadx"), al_sym("val"), al_sym("sp"), al_sym("j"), int64_t{8}, int64_t{16})
              ),
              sexp(al_sym("store"), al_sym("val"), al_sym("cp"), int64_t{16}, al_sym("out")),
              sexp(
                al_sym("set!"),
                al_sym("out"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{1}))
              ),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{24})),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{1}))
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("out"), al_sym("val"), sexp(nullptr)),
        sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{1}))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym(">="), al_sym("j"), int64_t{0}),
        sexp(
          al_sym("set!"),
          al_sym("out"),
          sexp(
            al_sym("call"),
            "rt_b_cons",
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{5})
              ),
              al_sym("j"),
              int64_t{8},
              int64_t{16}
            ),
            al_sym("out")
          )
        ),
        sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("out"))
    )
  ))), sexp(
    al_sym("routine"),
    "rt_w1d_sort_keys",
    sexp(
      sexp(al_sym("ks"), al_sym("val")),
      sexp(al_sym("n"), al_sym("i64")),
      sexp(al_sym("cache"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("if"),
      sexp(al_sym("<="), al_sym("n"), int64_t{1}),
      sexp(al_sym("ret"), al_sym("ks"))
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("v0"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_w1d_alloc_nil_vec", al_sym("n"))
        ),
        sexp(
          al_sym("v1"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_w1d_alloc_nil_vec", al_sym("n"))
        ),
        sexp(al_sym("cur"), al_sym("val"), al_sym("ks")),
        sexp(al_sym("idx"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("idx"), al_sym("n")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("k"),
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
          sexp(
            al_sym("storex"),
            al_sym("val"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v0")), int64_t{5})
            ),
            al_sym("idx"),
            int64_t{8},
            int64_t{16},
            al_sym("k")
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
          ),
          sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_sort_keys_vec",
        al_sym("v0"),
        al_sym("v1"),
        al_sym("n"),
        al_sym("cache")
      )
    )
  ));
}

/// Part 34 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_hnode_keys` .. `rt_w1d_hnode_merge_into` (6 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_34() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_keys",
      sexp(sexp(al_sym("hn"), al_sym("val")), sexp(al_sym("acc"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                    ),
                    int64_t{0}
                  ),
                  int64_t{8}
                ),
                int64_t{16}
              ),
              int64_t{3}
            )
          ),
          sexp(al_sym("cur"), al_sym("val"), al_sym("acc")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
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
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("k"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{1})),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("cur"),
                  sexp(al_sym("call"), "rt_b_cons", al_sym("k"), al_sym("cur"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(al_sym("call"), "rt_w1d_hnode_keys", al_sym("el"), al_sym("cur"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("cur"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_keys_raw",
      sexp(sexp(al_sym("m"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("root"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
              ),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(al_sym("tailcall"), "rt_w1d_hnode_keys", al_sym("root"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_map_keys",
      sexp(sexp(al_sym("m"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_map"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
            int64_t{6312}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_map"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("cnt"), int64_t{1}),
            sexp(al_sym("tailcall"), "rt_w1d_map_keys_raw", al_sym("m"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("v0"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w1d_alloc_nil_vec", al_sym("cnt"))
              ),
              sexp(
                al_sym("v1"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w1d_alloc_nil_vec", al_sym("cnt"))
              ),
              sexp(
                al_sym("root"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("m")), int64_t{5})
                  ),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("_n"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1d_hnode_fill_keys", al_sym("root"), al_sym("v0"), int64_t{0})
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_sort_keys_vec",
              al_sym("v0"),
              al_sym("v1"),
              al_sym("cnt"),
              sexp(nullptr)
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_map_new",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("argc"), int64_t{1}), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_map_odd")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
          sexp(al_sym("acc"), al_sym("val"), sexp(al_sym("call"), "rt_b_make_map")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("k"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("av")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("v"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("av")),
                  sexp(al_sym("+"), al_sym("i"), int64_t{1}),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("call"), "rt_fbip_map_put", al_sym("acc"), al_sym("k"), al_sym("v"))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{2}))
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_map_from_pairs",
      sexp(sexp(al_sym("pairs"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("pairs")),
          sexp(al_sym("acc"), al_sym("val"), sexp(al_sym("call"), "rt_b_make_map"))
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
              sexp(
                al_sym("cp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                )
              ),
              sexp(
                al_sym("pr"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{8})
              ),
              sexp(
                al_sym("tl"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{16})
              ),
              sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pr")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{1}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_pair"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pk"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("pw"), int64_t{1})),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("pv"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("pw"), int64_t{1})),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("call"), "rt_fbip_map_put", al_sym("acc"), al_sym("pk"), al_sym("pv"))
              ),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("tl"))
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_merge_into",
      sexp(sexp(al_sym("hn"), al_sym("val")), sexp(al_sym("m"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                    ),
                    int64_t{0}
                  ),
                  int64_t{8}
                ),
                int64_t{16}
              ),
              int64_t{3}
            )
          ),
          sexp(al_sym("acc"), al_sym("val"), al_sym("m")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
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
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("pk"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                  ),
                  sexp(
                    al_sym("pv"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(al_sym("call"), "rt_fbip_map_put", al_sym("acc"), al_sym("pk"), al_sym("pv"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("call"), "rt_w1d_hnode_merge_into", al_sym("el"), al_sym("acc"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    )
  );
}

/// Part 35 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_b_map_merge` .. `rt_map_get_str_range` (3 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_35() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_b_map_merge",
    sexp(sexp(al_sym("m1"), al_sym("val")), sexp(al_sym("m2"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("w1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m1"))),
        sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m2")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w1"), int64_t{7}), int64_t{5}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_map"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w1")), int64_t{-5}),
          int64_t{6312}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_map"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w2"), int64_t{7}), int64_t{5}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_map"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w2")), int64_t{-5}),
          int64_t{6312}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_map"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("r1"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("w1")), int64_t{11})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("r1")), int64_t{7}),
          sexp(al_sym("ret"), al_sym("m2"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("r2"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m2"))),
                int64_t{11}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("r2")), int64_t{7}),
            sexp(al_sym("ret"), al_sym("m1"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cnt1"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m1"))),
                  int64_t{3}
                )
              ),
              sexp(
                al_sym("acc"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w1d_map_alloc", al_sym("cnt1"), al_sym("r1"))
              ),
              sexp(
                al_sym("r2b"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m2"))),
                  int64_t{11}
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1d_hnode_merge_into", al_sym("r2b"), al_sym("acc"))
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_w1d_slice_eq_range",
    sexp(
      sexp(al_sym("sl"), al_sym("val")),
      sexp(al_sym("b2"), al_sym("i64")),
      sexp(al_sym("len2"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sl")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{5}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{5}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
              int64_t{248}
            ),
            int64_t{200}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24}),
            al_sym("len2")
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("bstr"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
            ),
            sexp(
              al_sym("off"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
            ),
            sexp(
              al_sym("b1"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2}),
                  int64_t{16}
                ),
                al_sym("off")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("b1"), al_sym("b2")),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_eq_bytes_raw",
            al_sym("b1"),
            al_sym("len2"),
            al_sym("b2"),
            al_sym("len2")
          )
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_map_get_str_range", sexp(
    sexp(al_sym("m"), al_sym("val")),
    sexp(al_sym("s"), al_sym("val")),
    sexp(al_sym("i"), al_sym("val")),
    sexp(al_sym("j"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(
    sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("i"))),
    sexp(al_sym("wj"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("j")))
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wj"), int64_t{7}), int64_t{0})
    ),
    sexp(al_sym("tailcall"), "rt_prim_oob_val")
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
    sexp(al_sym("sj"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wj"), int64_t{3})),
    sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
    sexp(al_sym("ts"), al_sym("i64"), sexp(al_sym("and"), al_sym("ws"), int64_t{7})),
    sexp(al_sym("base"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("slen"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("ts"), int64_t{2}),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("-"), al_sym("ws"), int64_t{2}))),
      sexp(
        al_sym("set!"),
        al_sym("slen"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
      ),
      sexp(al_sym("set!"), al_sym("base"), sexp(al_sym("+"), al_sym("os"), int64_t{16}))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("ts"), int64_t{5}),
        sexp(
          al_sym("=="),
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
          int64_t{200}
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5}))
          ),
          sexp(
            al_sym("bstr"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("slen"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
        ),
        sexp(
          al_sym("set!"),
          al_sym("base"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2}),
              int64_t{16}
            ),
            al_sym("off")
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("<"), al_sym("si"), int64_t{0}),
      sexp(al_sym(">"), al_sym("si"), al_sym("sj")),
      sexp(al_sym(">"), al_sym("sj"), al_sym("slen"))
    ),
    sexp(al_sym("tailcall"), "rt_prim_oob_val")
  ), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{5}),
      sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wm"), int64_t{5})),
            int64_t{0}
          ),
          int64_t{248}
        ),
        int64_t{168}
      ),
      sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("cur"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wm"), int64_t{5})),
            int64_t{16}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rptr"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("si"))),
          sexp(al_sym("rlen"), al_sym("i64"), sexp(al_sym("-"), al_sym("sj"), al_sym("si"))),
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_hash_bytes", al_sym("rptr"), al_sym("rlen"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_sb_fuel_chk"),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{5})
                )
              ),
              sexp(
                al_sym("bm"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("hdr"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
                  ),
                  sexp(
                    al_sym("ns"),
                    al_sym("i64"),
                    sexp(
                      al_sym("shr"),
                      sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
                      int64_t{3}
                    )
                  ),
                  sexp(al_sym("idx"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("idx"), al_sym("ns")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("pr"),
                        al_sym("val"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          al_sym("cp"),
                          al_sym("idx"),
                          int64_t{8},
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("pk"),
                        al_sym("val"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})),
                          int64_t{8}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_slice_eq_range",
                          al_sym("pk"),
                          al_sym("rptr"),
                          al_sym("rlen")
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})),
                          int64_t{16}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bit"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32"))),
                      sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                      int64_t{4},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                sexp(al_sym("ret"), sexp(nullptr))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("slot_idx"),
                    al_sym("i64"),
                    sexp(
                      al_sym("popcnt"),
                      sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("el"),
                    al_sym("val"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      al_sym("cp"),
                      al_sym("slot_idx"),
                      int64_t{8},
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{1}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("pk"),
                        al_sym("val"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{1})),
                          int64_t{8}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_slice_eq_range",
                          al_sym("pk"),
                          al_sym("rptr"),
                          al_sym("rlen")
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{1})),
                          int64_t{16}
                        )
                      ),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("el")),
                sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5}))
              )
            )
          )
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  )))));
}

/// Part 36 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_hnode_fold` and `rt_b_map_fold` (unordered zero-allocation HAMT traversal).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_36() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_fold",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("fn"), al_sym("val")),
        sexp(al_sym("acc"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                    ),
                    int64_t{0}
                  ),
                  int64_t{8}
                ),
                int64_t{16}
              ),
              int64_t{3}
            )
          ),
          sexp(al_sym("cur"), al_sym("val"), al_sym("acc")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), al_sym("ns"), int64_t{1})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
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
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{1}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("pp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("k"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{8})
                  ),
                  sexp(
                    al_sym("v"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{16})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("cur"),
                  sexp(al_sym("call-clo"), al_sym("fn"), al_sym("cur"), al_sym("k"), al_sym("v"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(al_sym("call"), "rt_w1d_hnode_fold", al_sym("el"), al_sym("fn"), al_sym("cur"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("cur"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_map_fold",
      sexp(
        sexp(al_sym("fn"), al_sym("val")),
        sexp(al_sym("init"), al_sym("val")),
        sexp(al_sym("m"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fn")), int64_t{7}),
          int64_t{4}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_notfn"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_map"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("mp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wm"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{0}),
                int64_t{248}
              ),
              int64_t{168}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_not_map"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("root"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("mp"), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
              sexp(al_sym("ret"), al_sym("init"))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_hnode_fold",
              al_sym("root"),
              al_sym("fn"),
              al_sym("init")
            )
          )
        )
      )
    )
  );
}

/// Returns Wave 1 Data persistent 32-way HAMT map routines, structural hashing,
/// FBIP in-place map updates, and total-order key sorting/range-lookup primitives.
[[nodiscard]] AlVal xa_air_rt_w1d_map_routines() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_hamt_a_routines(),
      xa_air_rt_w1d_hamt_part_17(),
      xa_air_rt_w1d_hamt_part_18(),
      xa_air_rt_w1d_hamt_part_19(),
      xa_air_rt_w1d_hamt_part_20(),
      xa_air_rt_w1d_hamt_part_21(),
      xa_air_rt_w1d_hamt_part_22(),
      xa_air_rt_w1d_hamt_part_23(),
      xa_air_rt_w1d_hamt_part_24(),
      al_list(xa_air_rt_w1d_fbip_hnode_put_coll_form(), xa_air_rt_w1d_fbip_hnode_put_form()),
      xa_air_rt_w1d_hamt_part_25a(),
      xa_air_rt_w1d_hamt_part_25b(),
      xa_air_rt_w1d_hamt_part_25c(),
      xa_air_rt_w1d_hamt_part_25(),
      xa_air_rt_w1d_hamt_part_26a(),
      xa_air_rt_w1d_hamt_part_26(),
      xa_air_rt_w1d_hamt_part_27(),
      xa_air_rt_w1d_hamt_part_28(),
      al_list(xa_air_rt_w1d_cmp_bytes_routine(), xa_air_rt_w1d_eq_bytes_raw_routine()),
      xa_air_rt_w1d_hamt_part_29(),
      xa_air_rt_w1d_hamt_part_30(),
      xa_air_rt_w1d_hamt_part_31(),
      xa_air_rt_w1d_hamt_part_32(),
      xa_air_rt_w1d_hamt_part_33(),
      xa_air_rt_w1d_hamt_part_34a(),
      xa_air_rt_w1d_hamt_part_34(),
      xa_air_rt_w1d_hamt_part_35(),
      xa_air_rt_w1d_hamt_part_36()
    )
  );
}

